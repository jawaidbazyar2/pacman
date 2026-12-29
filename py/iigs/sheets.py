"""SHR contact sheet and ROM cell utilities from the IIgs sprite toolchain."""

from __future__ import annotations
import struct
from pathlib import Path

NUM_TILES = 256
NUM_SPRITES = 64
TILE_SRC = 8
TILE_DST = 6
SPRITE_SRC = 16
SPRITE_ART = 12
SPRITE_CELL_W = 14  # 12 pixels of art, one transparent column on each side
SPRITE_CELL_H = 12
BYTES_PER_TILE_ROW = TILE_DST // 2  # 3
BYTES_PER_SPRITE_ROW = SPRITE_CELL_W // 2  # 7

# MAME pacman charlayout / spritelayout bit offsets
_TILE_XOFFS = (64, 65, 66, 67, 0, 1, 2, 3)
_TILE_YOFFS = (0, 8, 16, 24, 32, 40, 48, 56)
_SPR_XOFFS = (
    64, 65, 66, 67,
    128, 129, 130, 131,
    192, 193, 194, 195,
    0, 1, 2, 3,
)
_SPR_YOFFS = (
    0, 8, 16, 24, 32, 40, 48, 56,
    256, 264, 272, 280, 288, 296, 304, 312,
)

# Fallback pens if color PROMs missing (PPM only)
_FALLBACK_RGB = (
    (0, 0, 0),
    (255, 0, 0),
    (255, 255, 255),
    (255, 184, 0),
)


def _get_bit(data: bytes, bit_addr: int) -> int:
    return (data[bit_addr >> 3] >> (bit_addr & 7)) & 1


def decode_tile(rom: bytes, index: int) -> list[list[int]]:
    """Decode one 8x8 2bpp tile (pen 0–3) using MAME pacman charlayout."""
    if not 0 <= index < NUM_TILES:
        raise IndexError(index)
    base_bits = index * 16 * 8
    out = [[0] * TILE_SRC for _ in range(TILE_SRC)]
    for y in range(TILE_SRC):
        for x in range(TILE_SRC):
            b0 = base_bits + _TILE_YOFFS[y] + _TILE_XOFFS[x]
            b1 = b0 + 4
            out[y][x] = _get_bit(rom, b0) | (_get_bit(rom, b1) << 1)
    return out


def decode_sprite(rom: bytes, index: int) -> list[list[int]]:
    """Decode one 16x16 2bpp sprite (pen 0–3) using MAME pacman spritelayout."""
    if not 0 <= index < NUM_SPRITES:
        raise IndexError(index)
    base_bits = index * 64 * 8
    out = [[0] * SPRITE_SRC for _ in range(SPRITE_SRC)]
    for y in range(SPRITE_SRC):
        for x in range(SPRITE_SRC):
            b0 = base_bits + _SPR_YOFFS[y] + _SPR_XOFFS[x]
            b1 = b0 + 4
            out[y][x] = _get_bit(rom, b0) | (_get_bit(rom, b1) << 1)
    return out


def rot90_cw(img: list[list[int]]) -> list[list[int]]:
    """Rotate pen map 90° clockwise."""
    n = len(img)
    return [[img[n - 1 - x][y] for x in range(n)] for y in range(n)]


def row_xor3(img: list[list[int]]) -> list[list[int]]:
    """Swap rows within each 4-row half: out[i] = in[i ^ 3].

    Reverses bevel order inside each half without moving ink between halves,
    so two-tile-tall horizontal walls still meet (unlike a full V-flip).
    """
    n = len(img)
    return [img[i ^ 3][:] for i in range(n)]


def upright_tile(img: list[list[int]]) -> list[list[int]]:
    """Cabinet ROM → upright playfield tile.

    90° CW (MAME ROT90), then row XOR 3 so line map is
    0↔3, 1↔2, 4↔7, 5↔6. Do not full-V-flip: that packs horizontal walls
    into opposite halves and opens a black gap through DF/E5 runs.
    """
    return row_xor3(rot90_cw(img))


def upright_sprite(img: list[list[int]]) -> list[list[int]]:
    """Cabinet ROM → upright sprite (same CW + row XOR 3 as tiles)."""
    return upright_tile(img)


# Symmetric 8→6 source indices (i[k] + i[5-k] == 7) so xor-1 H-flips stay matched
# and both edge pixels of thin wall stems survive.
_TILE_SCALE_IDX = (0, 1, 3, 4, 6, 7)
# Symmetric 16→12 for sprites
_SPR_SCALE_IDX = (0, 1, 2, 3, 5, 6, 9, 10, 12, 13, 14, 15)


def subsample_symmetric(src: list[list[int]], idx: tuple[int, ...]) -> list[list[int]]:
    """Nearest subsample with a symmetric index list (preserves edge ink)."""
    return [[src[iy][ix] for ix in idx] for iy in idx]


def pad_sprite_14x12(art: list[list[int]]) -> list[list[int]]:
    """Center 12×12 art in a 14×12 cell (1 transparent column on each side).

    Left-aligning + 2 right pad columns made ghosts sit heavy on the right of
    a 6px path when the actor X was the tile origin.
    """
    if len(art) != SPRITE_ART or len(art[0]) != SPRITE_ART:
        raise ValueError("expected 12x12 art")
    return [[0] + list(row) + [0] for row in art]


def shift_odd_cell(img: list[list[int]]) -> list[list[int]]:
    """Nibble-shift a 14×12 cell one pixel right (odd-X form)."""
    return [[0] + row[:-1] for row in img]


def mask_from_pens(img: list[list[int]]) -> list[list[int]]:
    """Per-pixel mask: 0xF where pen != 0, else 0 (nibble-oriented for packing)."""
    return [[0xF if p else 0 for p in row] for row in img]


# Cleaned contact sheets: pen colors, zoom and gutter as contact_sheet() writes.
CLEAN_TILES_PPM = "tiles_6x6_clean.ppm"
CLEAN_SPRITES_PPM = "sprites_14x12_clean.ppm"
CLEAN_ZOOM = 4
CLEAN_PAD = 1
_CLEAN_RGB_TO_PEN = {rgb: p for p, rgb in enumerate(_FALLBACK_RGB)}


def read_ppm(path: Path) -> tuple[int, int, bytes]:
    """Binary P6 PPM (comments allowed, maxval 255) → (w, h, RGB bytes)."""
    data = path.read_bytes()
    fields: list[bytes] = []
    pos = 0
    while len(fields) < 4:
        while pos < len(data) and data[pos : pos + 1].isspace():
            pos += 1
        if data[pos : pos + 1] == b"#":
            pos = data.index(b"\n", pos) + 1
            continue
        end = pos
        while end < len(data) and not data[end : end + 1].isspace():
            end += 1
        fields.append(data[pos:end])
        pos = end
    if fields[0] != b"P6" or fields[3] != b"255":
        raise SystemExit(f"{path}: expected binary P6 PPM with maxval 255")
    w, h = int(fields[1]), int(fields[2])
    pix = data[pos + 1 :]
    if len(pix) < w * h * 3:
        raise SystemExit(f"{path}: truncated ({len(pix)} of {w * h * 3} pixel bytes)")
    return w, h, pix[: w * h * 3]


def read_contact_sheet(
    path: Path, count: int, cols: int, cell_w: int, cell_h: int
) -> list[list[list[int]]]:
    """Cells of a cleaned contact sheet as pen maps (arcade pens 0–3)."""
    w, h, pix = read_ppm(path)
    rows = (count + cols - 1) // cols
    want_w = (cols * cell_w + (cols + 1) * CLEAN_PAD) * CLEAN_ZOOM
    want_h = (rows * cell_h + (rows + 1) * CLEAN_PAD) * CLEAN_ZOOM
    if (w, h) != (want_w, want_h):
        raise SystemExit(f"{path}: expected {want_w}x{want_h}, got {w}x{h}")
    cells: list[list[list[int]]] = []
    for i in range(count):
        r, c = divmod(i, cols)
        y0 = CLEAN_PAD + r * (cell_h + CLEAN_PAD)
        x0 = CLEAN_PAD + c * (cell_w + CLEAN_PAD)
        img: list[list[int]] = []
        for y in range(cell_h):
            row: list[int] = []
            for x in range(cell_w):
                py0 = (y0 + y) * CLEAN_ZOOM
                px0 = (x0 + x) * CLEAN_ZOOM
                o = (py0 * w + px0) * 3
                rgb = pix[o : o + 3]
                for dy in range(CLEAN_ZOOM):
                    line = ((py0 + dy) * w + px0) * 3
                    if pix[line : line + CLEAN_ZOOM * 3] != rgb * CLEAN_ZOOM:
                        raise SystemExit(
                            f"{path}: cell {i:#04x} pixel ({x},{y}) is not a solid "
                            f"{CLEAN_ZOOM}x{CLEAN_ZOOM} block"
                        )
                pen = _CLEAN_RGB_TO_PEN.get(tuple(rgb))
                if pen is None:
                    raise SystemExit(
                        f"{path}: cell {i:#04x} pixel ({x},{y}) color {tuple(rgb)} "
                        f"is not one of {list(_FALLBACK_RGB)}"
                    )
                row.append(pen)
            img.append(row)
        cells.append(img)
    return cells


def giant_pacman_cells() -> list[list[list[int]]]:
    """Draw the three 24×24 poses, then split each into the four slots at $15E6."""
    # The 32×32 arcade art has a 90° bite and a roughly 45° bite. Measure
    # each jaw from its hinge in the scaled image. The closed jaw is off
    # the right edge. All three silhouettes share the same 12-pixel radius.
    samples = (0.125, 0.375, 0.625, 0.875)

    def pixel(x, y, hinge, slope):
        coverage = 0
        for oy in samples:
            dy = 12 - (y + oy)
            for ox in samples:
                px = x + ox
                if (px - 12)**2 + dy**2 <= 12**2 and px <= hinge + slope*dy:
                    coverage += 1
        # Bank $16 uses pen 1 for yellow. Reuse the two walking shades
        # for partial coverage at the rim and along the jaw.
        return 0 if coverage < 3 else 2 if coverage < 9 else 3 if coverage < 14 else 1

    cells = []
    for hinge, slope in ((8.5, 1), (9.25, 2.4), (24, 0)):
        top = [[pixel(x, y, hinge, slope) for x in range(24)] for y in range(12)]
        for half in (top, top[::-1]):
            for left in (0, 12):
                cells.append(pad_sprite_14x12([row[left:left+12] for row in half]))
    return cells


def death_cells(path: Path) -> list[list[list[int]]]:
    """Read the 11 death poses in the order selected by $1291."""
    lines = path.read_text().splitlines()
    labels = [f"${code:02X}" for code in range(0x34, 0x3f)]
    if not lines or lines[0].split() != labels:
        raise ValueError(f"{path}: expected sprite columns $34 through $3E")
    rows = [line.split() for line in lines[1:]]
    if len(rows) != SPRITE_CELL_H or any(len(row) != len(labels) for row in rows):
        raise ValueError(f"{path}: expected 12 rows of 11 poses")
    pens = {symbol: pen for pen, symbol in enumerate(".:+#")}
    cells = []
    for code, pose in zip(labels, zip(*rows)):
        if any(len(row) != 10 or not all(p in pens for p in row) for row in pose):
            raise ValueError(f"{path}: {code} needs ten pixels per row using . : + #")
        # Center on the walking sprite. The burst reaches the last row.
        cells.append([[0, 0] + [pens[p] for p in row] + [0, 0] for row in pose])
    return cells


def read_sprite_sheet(path: Path) -> list[list[list[int]]]:
    """Load the edited art and prepare both sizes of Pac-Man for the blitter."""
    cells = read_contact_sheet(path, NUM_SPRITES, 8, SPRITE_CELL_W, SPRITE_CELL_H)
    cells[0x10:0x1c] = giant_pacman_cells()
    cells[0x34:0x3f] = death_cells(path.with_name("death_poses.txt"))
    # Offsets into one corner of the disc, mirrored about (6.5, 5.5).
    # Pens 1 and 2 are partial yellow coverage, pen 3 stays full yellow.
    rim = ((2, 0, 1), (3, 0, 2), (1, 1, 2), (0, 2, 1), (0, 3, 2))
    for code in range(0x2c, 0x31):
        source = cells[code]
        rounded = [row[:] for row in source]
        for x0, dx in ((2, 1), (11, -1)):
            for y0, dy in ((1, 1), (10, -1)):
                for u, v, pen in rim:
                    x, y = x0 + u*dx, y0 + v*dy
                    # Fill a missing stair only between two inward neighbors.
                    # This leaves the mouth open even at the very tips.
                    if source[y][x] or (source[y][x+dx] and source[y+dy][x]):
                        rounded[y][x] = pen
        cells[code] = rounded
    return cells


def pack_4bpp_rows(img: list[list[int]]) -> bytes:
    """Pack rows as SHR 320 4bpp: high nibble = left pixel, low = right."""
    out = bytearray()
    for row in img:
        if len(row) % 2:
            raise ValueError("row width must be even for 4bpp packing")
        for i in range(0, len(row), 2):
            out.append(((row[i] & 0xF) << 4) | (row[i + 1] & 0xF))
    return bytes(out)


def pens_to_rgb_rows(
    img: list[list[int]],
    pen_rgb: list[tuple[int, int, int]],
) -> list[list[tuple[int, int, int]]]:
    return [[pen_rgb[p & 3] for p in row] for row in img]


def write_ppm(
    path: Path,
    pixels: list[list[tuple[int, int, int]]],
    zoom: int = 1,
) -> None:
    """Write binary P6 PPM (optionally nearest-neighbor zoomed)."""
    h = len(pixels)
    w = len(pixels[0]) if h else 0
    zw, zh = w * zoom, h * zoom
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("wb") as f:
        f.write(f"P6\n{zw} {zh}\n255\n".encode("ascii"))
        for y in range(zh):
            src_y = y // zoom
            row = pixels[src_y]
            for x in range(zw):
                f.write(struct.pack("BBB", *row[x // zoom]))


def contact_sheet(
    images: list[list[list[int]]],
    pen_rgb: list[tuple[int, int, int]],
    cols: int,
    pad: int = 1,
    pad_rgb: tuple[int, int, int] = (32, 32, 32),
) -> list[list[tuple[int, int, int]]]:
    """Pack images into a padded RGB contact sheet."""
    if not images:
        return []
    th = len(images[0])
    tw = len(images[0][0])
    rows = (len(images) + cols - 1) // cols
    sheet_w = cols * tw + (cols + 1) * pad
    sheet_h = rows * th + (rows + 1) * pad
    sheet = [[pad_rgb for _ in range(sheet_w)] for _ in range(sheet_h)]
    for i, img in enumerate(images):
        r, c = divmod(i, cols)
        y0 = pad + r * (th + pad)
        x0 = pad + c * (tw + pad)
        rgb = pens_to_rgb_rows(img, pen_rgb)
        for y in range(th):
            for x in range(tw):
                sheet[y0 + y][x0 + x] = rgb[y][x]
    return sheet


