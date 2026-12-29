"""Build the test-only Z80/C bridge with a pre-fetch hook in a private copy."""
from pathlib import Path
import os
import subprocess

OUT = Path('build/c')
CC = [os.getenv('CC', 'cc'), '-O2', '-std=c11', '-Wall', '-Wextra', '-Werror', '-Ic', '-DMIXED']
LIB = ['-DZ80_STATIC', '-DZ80_WITH_EXECUTE', '-Ilift/third_party/Z80/API', '-Ilift/third_party/Zeta/API']


def compile_c(path, obj, flags=()):
    subprocess.run([*CC, *flags, '-c', str(path), '-o', str(obj)], check=True)


def bridge():
    OUT.mkdir(parents=True, exist_ok=True)
    src = Path('lift/third_party/Z80/sources/Z80.c').read_text()
    marker = '\t\tR++;\n\t\tself->cycles += insn_table[DATA[0] = FETCH_OPCODE(PC)](self);'
    cut = src.rindex(marker)
    assert cut > src.index('zusize z80_run(')
    hook = '\t\textern int enter_native(zuint16);\n\t\tif (enter_native(PC)) break;\n'
    path = OUT/'reference.c'
    path.write_text(src[:cut] + hook + src[cut:])
    objects = []
    for name in [path, Path('c/test/mixed.c'), Path('c/board.c'), Path('c/corpus.c')]:
        obj = OUT/(name.stem + '.o')
        compile_c(name, obj, LIB)
        objects.append(obj)
    return objects


def link(objs):
    subprocess.run([CC[0], *map(str, objs), '-o', str(OUT/'mixed')], check=True)


if __name__ == '__main__':
    objects = bridge()
    p = OUT/'empty.c'
    p.write_text('void install_routines(void) {}\n')
    compile_c(p, OUT/'empty.o')
    link(objects + [OUT/'empty.o'])
