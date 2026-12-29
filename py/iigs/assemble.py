#!/usr/bin/env python3
"""Stage the tested 65816 sources for the fixed-address and GS/OS builds."""
from pathlib import Path
import argparse
import re
import shutil
import subprocess
import sys
import omf_fix_align

BUILD_ROOT = Path("build/iigs")
LOWER = Path("build/lower")
GFX = Path("build/gfx")


def assemble(cmd, work, link, filename, limit=None):
    target = work / filename
    target.unlink(missing_ok=True)
    result = subprocess.run([*cmd, link], cwd=work, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log = work/'merlin.log'
    log.write_bytes(result.stdout)
    if result.returncode or b'[Error]' in result.stdout or not target.is_file():
        sys.stderr.buffer.write(result.stdout[-1800:])
        raise SystemExit(f'Merlin32 failed. See {log}')
    size = target.stat().st_size
    if not size or (limit and size > limit):
        raise SystemExit(f'{target} size {size} exceeds its bank or is empty')
    print(f'{filename} {size:,} bytes')
    return target


def cell_offsets():
    """The arcade layout is column-major, right to left. Row 1 starts at Y=7."""
    lines = []
    for label, stride, right in [('CellScreen', 160, 119), ('CellBack', 90, 83)]:
        lines.append(label)
        for col in range(28):
            offsets = [(6*row+1)*stride + right - 3*col for row in range(32)]
            for start in (0, 16):
                lines.append('\tdw\t' + ','.join(map(str, offsets[start:start+16])))
    return '\n'.join(lines) + '\n'


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('kind', choices=('static', 'gsos'))
    p.add_argument('merlin', type=Path)
    p.add_argument('library', type=Path)
    p.add_argument('--profile', action='store_true', help='show frame phases on the border')
    args = p.parse_args()
    cmd = [str(args.merlin.resolve()), '-V', str(args.library.resolve())]
    gsos = args.kind == 'gsos'
    output = BUILD_ROOT/'profile' if args.profile else BUILD_ROOT
    stage = output/'stage'/args.kind
    game = stage/'game'
    host = stage/'host'
    for work in (game, host):
        work.mkdir(parents=True, exist_ok=True)
    for path in Path('lower').glob('*.s'):
        shutil.copyfile(path, game/path.name)
    shutil.copyfile('iigs/lower_io.s', game/'io.s')
    shutil.copyfile(LOWER/'entries.s', game/'entries.s')
    shutil.copyfile(LOWER/'asm/fields.s', game/'fields.s')
    if gsos:
        for f in (game/'all.s', game/'link.s'):
            text, n = re.subn(r'(?m)^\s*org\s+\$0000$', '\n\torg\t$A000', f.read_text())
            if n != 1:
                raise SystemExit(f'{f}: expected a single origin')
            f.write_text(text)
    code = assemble(cmd, game, 'link.s', 'lower.bin', 0x5000 if gsos else 0x10000)
    entries = (LOWER/'entries.s').read_text().split('\tjsr\t')[1:]
    tick = next(i for i,line in enumerate(entries) if line.split()[0]=='game_tick')
    image = code.read_bytes()
    if any(image[4*i:4*i+4:3] != b'\x20\x6b' for i in range(len(entries))):
        raise SystemExit('Invalid game entry table')
    (host/'cell_offsets.s').write_text(cell_offsets())
    (host/'entry_ids.s').write_text('LE_game_tick\tequ\t$%04X\n' % (4*tick))
    for path in Path('iigs').glob('*.s'):
        shutil.copyfile(path, host/path.name)
    for name in ('compiled_sprites.s', 'palette_data.s', 'wave_data.s'):
        shutil.copyfile(GFX/name, host/name)
    (host/'config.s').write_text(f'GSOS_PROD\tequ\t{int(not args.profile)}\n')
    if gsos:
        shutil.copyfile('build/pacman.bin', host/'pacman.bin')
        shutil.copyfile(code, host/'lower_a000.bin')
        shutil.copyfile(GFX/'assets.bin', host/'assets.bin')
        shutil.copyfile(GFX/'title.bin', host/'title.bin')
        sys16 = assemble(cmd, host, 'link_gsos_lower.s', 'PACMAN.SYS16')
        if omf_fix_align.main(['align', str(sys16), 'Game=0x10000']):
            raise SystemExit('Unable to align the game segment')
        (output/'gsos').mkdir(exist_ok=True)
        shutil.copyfile(sys16, output/'gsos'/sys16.name)
    else:
        main_bin = assemble(cmd, host, 'link_lower.s', 'lower_host.bin', 65536)
        if main_bin.read_bytes()[:5] != b'\x4c\x05\x00\x00\x60':
            raise SystemExit('Host entry, check flag or FrameDone address changed')
        shutil.copyfile(code, output/'lower_game.bin')
        shutil.copyfile(main_bin, output/main_bin.name)


if __name__ == '__main__':
    main()
