#!/usr/bin/env python3
"""Compile Pac-Man's production artwork into IIgs tiles and masked blits."""
from pathlib import Path
import struct

from blit_emit import check_equivalence, emit_blit
from sheets import (CLEAN_SPRITES_PPM, CLEAN_TILES_PPM, mask_from_pens, pack_4bpp_rows,
                    read_contact_sheet, read_sprite_sheet, shift_odd_cell)

OUT = Path("build/gfx")
ART = Path("assets")
PROM = Path("pacman")
# Color PROM slot 4 is black and unused. Reserve it for the flashing wall
# outline. The pupils and frightened ghosts retain their own blue pen.
WALL = 4
# Two unused SHR slots shade both sizes of Pac-Man.
PAC_DIM, PAC_LIGHT = 8, 10
MAZE_BANKS = (0x10, 0x1a, 0x1b, 0x1f)


def shr(c):
    r = sum(w for i, w in enumerate((33, 71, 151)) if c & (1 << i))
    g = sum(w for i, w in enumerate((33, 71, 151)) if c & (8 << i))
    b = (81 if c & 64 else 0) + (174 if c & 128 else 0)
    return ((r >> 4) << 8) | (g & 0xf0) | (b >> 4)


def palette(colors, lookup):
    words = list(map(shr, colors[:16]))
    for slot in (WALL, PAC_DIM, PAC_LIGHT):
        if any(slot in bank for bank in lookup):
            raise ValueError(f'SHR slot {slot} is in use by the color PROM')
    words[WALL] = words[lookup[0x10][3]]
    words[PAC_DIM], words[PAC_LIGHT] = 0x990, 0xdd0
    flash = words[lookup[0x1f][3]]
    (OUT/'palette.bin').write_bytes(struct.pack('<16H', *words))
    asm = ['PalTable']
    for i in range(0,16,4):
        asm.append('\tdw\t' + ','.join('$%04X' % w for w in words[i:i+4]))
    asm.extend(['WALL_COLOR\tequ\t$%04X' % words[WALL], 'FLASH_COLOR\tequ\t$%04X' % flash])
    (OUT/'palette_data.s').write_text('\n'.join(asm)+'\n')


def portrait_tiles(ghost):
    """Split the right-facing ghost into the six tiles written by $05BF."""
    # In the arcade ROMs, $B0..$B5 reproduce sprite $20 with three rows
    # of top padding. At 3/4 scale that puts the 12x12 art two rows down
    # in a 12x18 rectangle. Drop the sprite cell's transparent side pads.
    if any(row[0] or row[-1] for row in ghost):
        raise ValueError('Ghost $20 needs a transparent column on each side')
    portrait = [[0]*12]*2 + [row[1:-1] for row in ghost] + [[0]*12]*4
    return [[row[x:x+6] for row in portrait[y:y+6]]
            for y in (0, 6, 12) for x in (0, 6)]


def fruit_score_tiles():
    """Fit the fruit awards into the cells used by arcade messages $1B–$22."""
    # Draw each number across tile boundaries. A one-pixel gap keeps the
    # zeroes separate, even where two digits share the same 6x6 cell.
    digits = {
        '0': ('###', '#.#', '#.#', '#.#', '###'),
        '1': ('.#', '##', '.#', '.#', '.#'),
        '2': ('###', '..#', '###', '#..', '###'),
        '3': ('###', '..#', '.##', '..#', '###'),
        '5': ('###', '#..', '###', '..#', '###'),
        '7': ('###', '..#', '.#.', '.#.', '.#.'),
    }

    def cells(value):
        shapes = [digits[d] for d in value]
        right = 12 if len(value) == 3 else 20
        rows = ['.'.join(row).rjust(right, '.').ljust(24, '.') for row in zip(*shapes)]
        rows.append('.' * 24)
        return [[[3 if p == '#' else 0 for p in row[x:x+6]] for row in rows]
                for x in range(0, 24, 6)]

    # $81–84 share the last cell $85. $86 follows a blank, then
    # $87–8C are three leading pairs. All four-digit scores end in $8D–8E.
    low = [cells(value) for value in ('100', '300', '500', '700')]
    high = [cells(value) for value in ('1000', '2000', '3000', '5000')]
    return ([image[0] for image in low] + [low[0][1], high[0][1]]
            + [tile for image in high[1:] for tile in image[:2]] + high[0][2:])


def tile_set(tiles, lookup):
    """Deduplicate resolved 6x6 tiles. 16-bit table index = 2*(bank*256+code)."""
    offsets = {}
    table = bytearray()
    for bank, colors in enumerate(lookup):
        for code, tile in enumerate(tiles):
            pens = colors
            if bank in MAZE_BANKS and code >= 0xc0:
                # The tunnel and no-turn strips must flash with the walls.
                pens = (*pens[:3], WALL)
            image = pack_4bpp_rows([[pens[v] for v in row] for row in tile])
            off = offsets.setdefault(image, len(offsets)*18)
            table.extend(struct.pack('<H', off))
    return table, b''.join(offsets)


def read_fruits(rom):
    """The 21 entries are (sprite code, color, score index) at $0EFD."""
    return [tuple(rom[i:i+2]) for i in range(0xefd, 0xefd + 3*21, 3)]


def poses(fruits):
    """Pairs of arcade sprite code (including flips) and color bank."""
    yield from fruits
    for code in range(0x20,0x28):
        for color in (1,3,5,7,0x19,0x1d):
            yield code, color
    for code in (0x1c,0x1d):
        for color in (0x11,0x12):
            yield code, color
    for code in range(0x28,0x2c):  # eaten-ghost points
        yield code, 0x18
    for code in (0x2c,0x2d,0x2e,0x2f,0x30,0xac,0xae,0xb0,0x6d,0x6f):
        yield code, 9
    for code in range(0x34,0x3f):  # death
        yield code, 9
    for code in range(0x10,0x1d):  # giant Pac-Man
        yield code, 0x16
    for code in (0x32,0x33):       # torn sheet
        yield code, 0x1d
    for code in (8,9,12,13):       # patched sheet, bare ghost
        yield code, 1
    for code in (10,11):           # trailing costume
        yield code, 0x1e


def compile_sprites(sprites, lookup, rom):
    # The whole word at $4C02 etc. indexes this table. Zero skips the
    # blit. Identical results (such as eyes) share code.
    pose = bytearray(32 * 256)
    unique = {}
    fruits = read_fruits(rom)
    for code, bank in sorted(set(poses(fruits))):
        index = code & 63
        cell = sprites[index]
        if code & 0x80:
            cell = [row[::-1] for row in cell]
        if code & 0x40:
            cell = cell[::-1]
        pens = lookup[bank]
        if bank == 9 and (0x2c <= index <= 0x30 or 0x34 <= index <= 0x3e):
            pens = (0, PAC_DIM, PAC_LIGHT, pens[3])
        elif bank == 0x16 and 0x10 <= code < 0x1c:
            pens = (0, pens[1], PAC_DIM, PAC_LIGHT)
        art = [[pens[p] for p in row] for row in cell]
        packed = pack_4bpp_rows(art)
        uid, _ = unique.setdefault(packed, (len(unique)+1, art))
        pose[bank*256 + code] = uid
    lines = ['* Even/odd blits, Y = SHR byte offset, DBR = $01.',
             'SpriteBlitGo', '\tjmp\t(SpriteBlitTable,x)',
             'SpriteBlitTable', '\tda\tNoSprite,NoSprite']
    body = ['NoSprite','\trts']
    for uid, art in unique.values():
        lines.append(f'\tda\tBlit{uid}E,Blit{uid}O')
        for suffix, img in [('E', art), ('O', shift_odd_cell(art))]:
            pixels = pack_4bpp_rows(img)
            mask = pack_4bpp_rows(mask_from_pens(img))
            check_equivalence(pixels, mask)
            body += emit_blit(f'Blit{uid}{suffix}', pixels, mask)
    lines.append('FruitPoses')
    lines.append('\tdb\t' + ','.join(str(pose[bank*256+code]) for code,bank in fruits))
    lines.append(f'LIFE_POSE\tequ\t{pose[0x9ae]}')
    (OUT/'compiled_sprites.s').write_text('\n'.join(lines + body + ['\tmx\t%00','']))
    print(f'{len(unique)} sprite poses, {2*len(unique)} compiled blits')
    return pose


def main():
    OUT.mkdir(exist_ok=True, parents=True)
    tiles = read_contact_sheet(ART/CLEAN_TILES_PPM,256,16,6,6)
    sprites = read_sprite_sheet(ART/CLEAN_SPRITES_PPM)
    tiles[0x81:0x8f] = fruit_score_tiles()
    tiles[0xb0:0xb6] = portrait_tiles(sprites[0x20])
    colors = (PROM/'82s123.7f').read_bytes()
    banks = (PROM/'82s126.4a').read_bytes()
    rom = Path('build/pacman.bin').read_bytes()
    if (len(colors),len(banks),len(rom)) != (32,256,16384):
        raise ValueError('Incorrect Pac-Man ROM or PROM size')
    lookup = [tuple(p & 15 for p in banks[i:i+4]) for i in range(0,128,4)]
    palette(colors, lookup)
    offsets, atlas = tile_set(tiles, lookup)
    if atlas[:18] != bytes(18):
        raise ValueError('DrawCell expects a black tile at atlas offset 0')
    indices = compile_sprites(sprites, lookup, rom)
    # $0000 HUD glyphs, $0800 sprite lookup, $2800 tile offsets, $6800 atlas.
    glyphs = b''.join(pack_4bpp_rows(t) for t in tiles)
    hud = bytes((v & 0xf0 and 0xf0 or 0) | (v & 0x0f and 0x0f or 0) for v in glyphs[:96*18])
    image = hud.ljust(0x800, b"\0") + indices + offsets + atlas
    if len(image) > 65536:
        raise ValueError(f'Assets exceed bank by {len(image)-65536} bytes')
    (OUT/'tiles6.bin').write_bytes(glyphs)
    (OUT/'sprites14x12.bin').write_bytes(b''.join(pack_4bpp_rows(s) for s in sprites))
    (OUT/'assets.bin').write_bytes(image)
    print(f'{len(atlas)//18} distinct tile images, {len(image)} asset bytes')


if __name__ == '__main__':
    main()
