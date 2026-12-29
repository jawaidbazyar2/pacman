#!/usr/bin/env python3
"""Convert the original Cubeman listing to sjasmplus syntax.

Run from the project root with pacman.lst and pacman/pacman.6j available.
Output goes to build/imported.asm so local source edits are preserved.
"""
from pathlib import Path
import re

data = bytearray()
rows = {}
notes = {}
for line in Path('pacman.lst').read_text().splitlines():
    line = line.strip()
    a = len(data)
    if line.startswith(';') or not line:
        notes.setdefault(a, []).append(line)
        continue
    if not line[0].isdigit() and not re.match('^[a-f][0-9a-f]{3} ', line):
        continue
    _, h, *rest = line.split(None, 2)
    h = h.replace('28R29', '2829')
    # The packed score table has one misplaced nibble per line.
    if 0x2B17 <= a < 0x2B33:
        h = h[1:] + h[0]
    data.extend(bytes.fromhex(h))
    op, _, comment = ''.join(rest).partition(';')
    rows[a] = (op.strip(), comment.strip())
if len(data) != 0x4000:
    raise SystemExit('Expected a 16 KiB Pac-Man listing')
rom = Path('pacman/pacman.6j').read_bytes()
if len(rom) != 0x1000:
    raise SystemExit('Expected the 4 KiB pacman.6j')
data[0x3BC8:0x3D00] = rom[0x0BC8:0x0D00]
if data[0x3000:] != rom:
    raise SystemExit('Check listing and pacman.6j versions')
out = [
    '; Pac-Man Z80 program | sjasmplus',
    '; Adapted from http://cubeman.org/arcade-source/pacman.asm',
    '; Original addresses are shown in the right margin.',
    '        org     #0000',
]

# The instruction at $3AF4 spans three entries in the original disassembly.
rows[0x3AF4] = ('ld hl,#40a2', '')
del rows[0x3AF5], rows[0x3AF6]
rows[0x2AEC] = ('ld bc,#0304', '3 bytes, suppress up to 4 leading zeroes')
rows[0x2AF8] = ('ld bc,#0304', '')
rows[0x2AEF] = ('ld de,#4e82', '')
rows[0x2AFB] = ('ld de,#4e86', '')
rows[0x30F3] = ('ld b,#23', rows[0x30F3][1])
labels = {
    0: 'reset', 0x38: 'rst38', 0x8D: 'interrupt', 0x230B: 'startup_tests',
    0x2B17: 'score_table', 0x36A5: 'message_table',
    0x3AF4: 'draw_test_pattern', 0x3FFA: 'vectors',
}
tables = ((0x32F9, 0x36A5), (0x3713, 0x3AF4), (0x3B08, 0x3BC8),
          (0x3BC8, 0x3D00), (0x3D00, 0x3FFA))


def emit(a, op, c=''):
    if a in labels:
        out.extend(['', labels[a] + ':'])
    m, *args = op.split(None, 1)
    s = '        ' + m.ljust(8) + ''.join(args)
    out.append((s.ljust(40) if len(s) < 40 else s + '  ') + '; @%04X' % a + ('  ' + c if c else ''))

a = 0
while a < len(data):
    for n in notes.get(a, []):
        if n or out[-1]:
            out.append(n)
    if a == 0x3BC8:
        out.extend(['', '; Sound sequence data from the supplied pacman.6j, offsets $BC8-$CFF.'])
    if a == 0x3D00:
        out.extend(['', '; Additional text records'])
    if a in (0x1001, 0x2000, 0x3000):
        out.append('        assert  $ == #%04X' % a)
    end = next((y for x, y in tables if x <= a < y), None)
    if end:
        b = min(end, (a // 16 + 1) * 16)
        while b > a + 1 and any((k in notes for k in range(a + 1, b))):
            b -= 1
        if data[a] == 0:
            j = a + 1
            while j < end and data[j] == 0 and (j not in notes):
                j += 1
            if j - a >= 16:
                emit(a, 'defs %d,0' % (j - a))
                a = j
                continue
        emit(a, 'db ' + ','.join(('#%02X' % v for v in data[a:b])))
        a = b
        continue
    op, c = rows[a]
    b = a + 1
    while b < len(data) and b not in rows:
        b += 1
    if not op:
        if 0x36A5 <= a < 0x3713 or a in (0x3FFA, 0x3FFC):
            op = 'dw #%04X' % int.from_bytes(data[a:b], 'little')
        else:
            op = 'db ' + ','.join(('#%02X' % v for v in data[a:b]))
    if a >= 0x3FFE:
        op = 'db #%02X' % data[a]
    emit(a, op, c)
    a = b
out.append('        assert  $ == #4000')
Path('build').mkdir(exist_ok=True)
Path('build/imported.asm').write_text('\n'.join(out) + '\n')
