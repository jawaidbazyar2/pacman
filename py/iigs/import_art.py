#!/usr/bin/env python3
"""Seed editable IIgs pen sheets from Pac-Man and fatdog's matching production art.

Use a separate destination for subsequent imports to protect manual edits.
The separate death_poses.txt artwork is maintained by hand.
"""
from pathlib import Path
import argparse
import sheets as gfx


def import_cells(ms, dest, sprite):
    if sprite:
        rom, stride = '5f', 64
        filename, cols = gfx.CLEAN_SPRITES_PPM, 8
        shared = gfx.read_contact_sheet(ms/'assets'/filename, 64, cols, 14, 12)
    else:
        rom, stride = '5e', 16
        filename, cols = gfx.CLEAN_TILES_PPM, 16
        shared = gfx.read_contact_sheet(ms/'assets'/filename, 256, cols, 6, 6)
    old = (ms/'mspacman'/rom).read_bytes()
    new = (Path('pacman')/('pacman.' + rom)).read_bytes()
    if len(old) != 4096 or len(new) != 4096:
        raise ValueError('Expected a pair of 4K graphics ROMs')
    cells, reused, touched, moved = [], [], [], []
    originals = [old[i:i+stride] for i in range(0, 4096, stride)]
    for i in range(len(shared)):
        source = new[i*stride:(i+1)*stride]
        if sprite:
            art = gfx.upright_sprite(gfx.decode_sprite(new, i))
            scaled = gfx.pad_sprite_14x12(gfx.subsample_symmetric(art, gfx._SPR_SCALE_IDX))
        else:
            art = gfx.upright_tile(gfx.decode_tile(new, i))
            scaled = gfx.subsample_symmetric(art, gfx._TILE_SCALE_IDX)
        if any(source) and source in originals:
            j = i if originals[i] == source else originals.index(source)
            reused.append(i)
            if scaled != shared[j]:
                touched.append(i)
            if i != j:
                moved.append(f'{j:02X}->{i:02X}')
            scaled = shared[j]
        cells.append(scaled)
    print(f'{filename}: {len(reused)} shared nonempty ROM cells, {len(touched)} hand edits')
    print('  Edited codes:', bytes(touched).hex(' '))
    print('  Relocated:', ', '.join(moved))
    gfx.write_ppm(dest/filename, gfx.contact_sheet(cells, gfx._FALLBACK_RGB, cols), gfx.CLEAN_ZOOM)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--ms', type=Path, default=Path.home()/'src/mspacman')
    p.add_argument('--out', type=Path, default=Path('build/gfx/import'))
    args = p.parse_args()
    for name in (gfx.CLEAN_TILES_PPM, gfx.CLEAN_SPRITES_PPM):
        if (args.out/name).exists():
            p.error(f'Already exists: {args.out/name}. Choose a new --out directory.')
    for sprite in (False, True):
        import_cells(args.ms, args.out, sprite)


if __name__ == '__main__':
    main()
