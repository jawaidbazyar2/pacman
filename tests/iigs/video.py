"""Reference SHR compositor. Reads original game state and the pen sheets,
independently of the IIgs dirty log, compiled sprite code and tile atlas."""
from functools import lru_cache
from pathlib import Path

from sheets import CLEAN_SPRITES_PPM, CLEAN_TILES_PPM, read_contact_sheet

ROOT = Path(__file__).resolve().parents[2]
TILES = read_contact_sheet(ROOT/'assets'/CLEAN_TILES_PPM, 256, 16, 6, 6)
SPRITES = read_contact_sheet(ROOT/'assets'/CLEAN_SPRITES_PPM, 64, 8, 14, 12)
DEATH = [line.split() for line in (ROOT/'assets/death_poses.txt').read_text().splitlines()[1:]]
PROM = (ROOT/'pacman/82s126.4a').read_bytes()
ROM = (ROOT/'build/pacman.bin').read_bytes()


def check_fruit_scores():
    # Expected 3x5 silhouettes in screen order (one three-bit mask per row).
    # Read the arcade messages to find the actual cell boundaries, including
    # the blank preceding 1000 and the shared zeroes in the other awards.
    digits = {'0': (7,5,5,5,7), '1': (1,3,1,1,1), '2': (7,1,7,4,7),
              '3': (7,1,3,1,7), '5': (7,4,7,1,7), '7': (7,1,2,2,2)}
    expected = {0x40: TILES[0x40]}
    values = ('100', '300', '500', '700', '1000', '2000', '3000', '5000')
    for msg, value in enumerate(values, 0x1b):
        addr = 0x36a5 + 2*msg
        ptr = int.from_bytes(ROM[addr:addr+2], 'little')
        pos = int.from_bytes(ROM[ptr:ptr+2], 'little')
        codes = ROM[ptr+2:ROM.index(b'/', ptr+2)]
        strip = [[0]*24 for _ in range(6)]
        for i, digit in enumerate(value):
            x = (7 if len(value) == 3 else 5) + 4*i
            for y, bits in enumerate(digits[digit]):
                strip[y][x:x+3] = [3 if bits & mask else 0 for mask in (4,2,1)]
        x = 6*((0x232-pos)//32)
        for code in codes:
            cell = [row[x:x+6] for row in strip]
            if expected.setdefault(code, cell) != cell:
                raise ValueError(f'conflicting score tile ${code:02X} in {value}')
            x += 6
    # Check all eight awards even when a replay never reaches the later fruit.
    compiled = (ROOT/'build/gfx/tiles6.bin').read_bytes()
    for code in range(0x81, 0x8f):
        if compiled[18*code:18*(code+1)] != b''.join(map(packed, expected[code])):
            raise ValueError(f'incorrect fruit score artwork in tile ${code:02X}')
        TILES[code] = expected[code]


def reference_palette(flash):
    # The eight 3-bit resistor levels and four 2-bit levels, reduced to
    # their top nibbles as in lift/video.c. Read the original PROM directly.
    rg = (0, 2, 4, 6, 9, 11, 13, 15)
    blue = (0, 5, 10, 15)
    colors = bytearray((ROOT/'pacman/82s123.7f').read_bytes()[:16])
    colors[4] = colors[PROM[(31 if flash else 16)*4+3]]
    palette = bytearray()
    for color in colors:
        palette.extend((rg[(color >> 3) & 7] << 4 | blue[color >> 6], rg[color & 7]))
    palette[16:18] = b'\x90\x09'  # $990 and $DD0 on the player rim
    palette[20:22] = b'\xd0\x0d'
    return bytes(palette)


PALETTES = (reference_palette(False), reference_palette(True))


def packed(row):
    return bytes((a << 4) | b for a, b in zip(row[::2], row[1::2]))


check_fruit_scores()


@lru_cache(None)
def tile(code, bank):
    if bank is None:
        pens = [0, 15, 15, 15]
    else:
        pens = list(PROM[bank*4:bank*4+4])
        if code >= 192 and bank in (16, 26, 27, 31):
            pens[3] = 4
    return [packed([pens[p] for p in row]) for row in TILES[code]]


def player_outline(cell):
    # Check the compiled corners independently, by distance from the center
    # in half-pixels. A radius of 10 cuts through the three outer rings.
    result = [row[:] for row in cell]
    for y in range(1, 11):
        for x in range(2, 12):
            dx, dy = 2*x - 13, 2*y - 11
            d2 = dx*dx + dy*dy
            if d2 not in (90, 98, 106):
                continue
            across = cell[y][x - 1 if dx > 0 else x + 1]
            along = cell[y - 1 if dy > 0 else y + 1][x]
            if cell[y][x] or (across and along):
                result[y][x] = 1 if d2 > 100 else 2
    return result


# Expected top halves in screen order, independent of the build's coverage
# calculation. The bottom halves mirror these across the horizontal seam.
#       Wide open                 Half open                 Closed
GIANT = (
    "........:+####+:........  ........:+####+:........  ........:+####+:........",
    "......+##########+......  ......+##########+......  ......+##########+......",
    "....:#############:.....  ....:##############:....  ....:##############:....",
    "...:#############:......  ...:################:...  ...:################:...",
    "..:#############:.......  ..:##################:..  ..:##################:..",
    "..#############:........  ..####################..  ..####################..",
    ".+############:.........  .+####################:.  .+####################+.",
    ".############:..........  .##################+:...  .######################.",
    ":###########:...........  :################+......  :######################:",
    "+##########:............  +#############+:........  +######################+",
    "##########:.............  ############+:..........  ########################",
    "#########:..............  ##########:.............  ########################",
)


def giant_quarter(code):
    pose, corner = divmod(code - 0x10, 4)
    x = (corner & 1) * 12
    rows = GIANT if corner < 2 else GIANT[::-1]
    return [[0] + [".#:+".index(c) for c in row.split()[pose][x:x+12]] + [0]
            for row in rows]


@lru_cache(None)
def sprite(code, bank, odd):
    image = SPRITES[code & 63]
    pens = PROM[4*bank:4*bank+4]
    if bank == 9 and (code & 63) in (44, 45, 46, 47, 48):
        image = player_outline(image)
        pens = (0, 8, 10, 9)
    elif bank == 9 and 52 <= (code & 63) <= 62:
        image = ['..' + row[(code & 63) - 52] + '..' for row in DEATH]
        pens = {'.': 0, ':': 8, '+': 10, '#': 9}
    elif bank == 22 and 16 <= code < 28:
        image = giant_quarter(code)
        pens = (0, 9, 8, 10)
    if code & 64:
        image = image[::-1]
    rows = []
    for source in image:
        if code & 128:
            source = source[::-1]
        row = [0]*odd + [pens[p] for p in source]
        assert not row[14:] or not any(row[14:])
        bits = int.from_bytes(packed(row), 'big')
        mask = int.from_bytes(packed([0 if p else 15 for p in row]), 'big')
        rows.append((bits, mask))
    return rows


def overlay(buf, x, y, code, bank):
    pos = y*160 + x//2
    for bits, mask in sprite(code, bank, x & 1):
        back = int.from_bytes(buf[pos:pos+7], 'big')
        buf[pos:pos+7] = ((back & mask) | bits).to_bytes(7, 'big')
        pos += 160


def stamp(buf, x, y, code, bank=None):
    pos = y*160 + x//2
    for row in tile(code, bank):
        buf[pos:pos+3] = row
        pos += 160


def text(buf, x, y, string):
    for ch in string:
        stamp(buf, x, y, 64 if ch == ' ' else ord(ch))
        x += 6


def score(buf, x, y, raw):
    digits = raw[::-1].hex()
    for i, digit in enumerate(digits[:-2].lstrip('0').rjust(4) + digits[-2:]):
        stamp(buf, x+6*i, y, 64 if digit == ' ' else int(digit, 16))


class Video:
    def __init__(self):
        self.base = bytearray(32000)
        self.tiles = b''
        self.banks = b''
        self.hud = None
        self.last_y = [0]*6

    def playfield(self, rec):
        codes = rec[84+64:84+960]
        banks = rec[1108+64:1108+960]
        if codes != self.tiles or banks != self.banks:
            for i, (code, bank) in enumerate(zip(codes, banks)):
                col, row = divmod(i, 32)
                if row and (not self.tiles or code != self.tiles[i] or bank != self.banks[i]):
                    if 0xb0 <= code <= 0xb5:
                        code = 0x40  # Leave the portrait area blank for the sprite below.
                    stamp(self.base, 238-6*col, 1+6*row, code, bank & 31)
            # Check the six assembled tiles against one ordinary, unsplit
            # right-facing ghost at each name. The first top left is $4324.
            for ghost in range(4):
                first = 0x4324 - 0x4040 + 3*ghost
                if codes[first] == 0xb0:
                    overlay(self.base, 99, 27+18*ghost, 0x20, banks[first] & 31)
            self.tiles, self.banks = codes, banks

    def panels(self, work, rec):
        # BCD scores, displayed spares, level, credits and two-player mode.
        state = work[0x280:0x28b], work[0x215], work[0x213], work[0x26e], work[0x270]
        p1 = work[0x200] != 3 or rec[84+0x3d8] != 64
        p2 = work[0x200] != 3 or rec[84+0x3c5] != 64
        if self.hud == (state, p1, p2):
            return
        self.hud = state, p1, p2
        scores, lives, level, credits, two = state
        for y in range(64):
            start = y*160
            self.base[start:start+36] = bytes(36)
            self.base[start+124:start+160] = bytes(36)
        if p1:
            text(self.base, 8, 4, '1UP')
        score(self.base, 8, 12, scores[:3])
        if two:
            if p2:
                text(self.base, 8, 20, '2UP')
            score(self.base, 8, 28, scores[4:7])
        text(self.base, 248, 4, 'HIGH SCORE')
        score(self.base, 248, 12, scores[8:11])
        for i in range(min(lives, 4)):
            overlay(self.base, 8+14*i, 40, 0xae, 9)
        text(self.base, 8, 58, 'FREE PLAY' if credits == 255 else f'CREDIT {credits:2X}')
        count = min(level + 1, 19)
        for i, j in enumerate(range(max(0, count-7), count)):
            off = 0xefd + 3*j
            overlay(self.base, 294 - 14*(i%4), 28 + 12*(i//4), ROM[off], ROM[off+1])

    def compose(self, rec):
        self.playfield(rec)
        work = rec[2132:3156]
        self.panels(work, rec)
        out = self.base.copy()
        order = sorted(range(6), key=self.last_y.__getitem__)
        # When place_actors has just run, even P2 has upright poses.
        flipped = rec[45] & 1 and work[2] & 0xc0
        for i in order:
            off = 0x100 + 2*i if i < 5 else 0x1d2
            ay, ax = work[off:off+2]
            x, y = 249 - (3*ax+3)//4, (3*ay)//4 - 5
            self.last_y[i] = y if ay >= 8 else 189
            code, bank = work[2+2*i:4+2*i]
            if 72 <= x < 240 and 0 <= y < 189:
                overlay(out, x, y, code ^ (0xc0 if flipped else 0), bank & 31)
        return out, PALETTES[(self.banks[1] & 31) == 31]

    def diff(self, rec, pixels, palette):
        expected, pal = self.compose(rec)
        if pixels != expected:
            i = next(i for i,v in enumerate(pixels) if expected[i] != v)
            return f'SHR at x={2*(i%160)} y={i//160} expected {expected[i]:02X} got {pixels[i]:02X}'
        if palette != pal:
            return f'palette expected {pal.hex()} got {palette.hex()}'
        return ''
