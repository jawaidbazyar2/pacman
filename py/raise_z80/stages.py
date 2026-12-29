"""Raise exactly one routine, compile and replay the cumulative hybrid, repeat.

Default writes to build/c/raised. A failed compile or replay stops the series.
No sessions are created or changed here. Run from the repository root.
"""
import argparse
import hashlib
import subprocess
import sys
from collections import defaultdict
from pathlib import Path
from flow import partition
from emit import body, module, order, RAM, INPUTS, NAMES
from mixed import bridge, compile_c, link, OUT

PARTS = OUT/'parts'
OUTPUT = OUT/'raised'
HEADER = '#include "machine.h"\n#include "ram.h"\n#include "routines.h"\n\n'


def prepare(groups):
    PARTS.mkdir(parents=True, exist_ok=True)
    OUTPUT.mkdir(parents=True, exist_ok=True)
    enum = ['#ifndef PAC_RAM_H', '#define PAC_RAM_H', '',
          '/* Shared board addresses. Reads and writes can select different devices. */',
          'enum {']
    for addr, name in sorted([*RAM.items(), *INPUTS.items()]):
        enum.append(f'\t{name} = 0x{addr:04X},')
    enum += ['};', '#endif', '']
    (OUTPUT/'ram.h').write_text('\n'.join(enum))

    declarations = ['#ifndef PAC_ROUTINES_H', '#define PAC_ROUTINES_H', '#include "lift.h"', '']
    for a in sorted(groups):
        declarations.append(f'enum {{ j_{a:04x}_addr = 0x{a:04X} }}; void j_{a:04x}(Board *b);')
    declarations += ['#endif', '']
    (OUTPUT/'routines.h').write_text('\n'.join(declarations))


def bind(entry, items):
    return (f'\tfor (unsigned i = 0x{entry:04X}; i <= 0x{items[-1].pc:04X}; ++i)\n'
            f'\t\tnative[i] = j_{entry:04x};\n')


def write_modules(groups, converted):
    modules = defaultdict(list)
    disp = ['#include "routines.h"\n']
    for a in sorted(converted):
        modules[module(a)].append(converted[a])
    disp.append('\nvoid install_routines(void)\n{\n')
    for a in sorted(converted):
        disp.append(bind(a, groups[a]))
    disp.append('}\n')
    for name, routines in modules.items():
        (OUTPUT/(name + '.c')).write_text(HEADER + '\n'.join(routines))
    (OUTPUT/'dispatch.c').write_text(''.join(disp))


def fingerprint(dirs):
    result = []
    for d in dirs:
        for file in ('frames', 'inputs'):
            p = d/file
            with p.open('rb') as f:
                result.append(hashlib.file_digest(f, 'sha256').hexdigest() + '  ' + str(p))
    return '\n'.join(result) + '\n'


def replay(dirs):
    p = subprocess.run([str(OUT/'mixed'), *map(str, dirs)], stdout=subprocess.PIPE, text=True, check=True)
    total, remaining = map(int, p.stdout.split())
    return total, remaining


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('dirs', nargs='*', type=Path)
    parser.add_argument('--limit', type=int)
    args = parser.parse_args()
    dirs = args.dirs or sorted(p.parent for p in Path('corpus').glob('*/frames'))
    if not dirs:
        sys.exit('No recordings')
    groups = partition()
    prepare(groups)
    assert set(NAMES) == set(groups)
    objects = bridge()
    empty = OUT/'empty.c'
    empty.write_text('void install_routines(void) {}\n')
    compile_c(empty, OUT/'empty.o')
    objects.append(OUT/'empty.o')
    link(objects)
    sig = fingerprint(dirs)
    stamp = OUT/'stages.sha256'
    log = OUT/'stages.tsv'
    stamp.write_text(sig)
    total, base = replay(dirs)
    print(f'{len(dirs)} recordings, {total} frames, {base} original instructions', flush=True)
    converted = {}
    with log.open('w') as f:
        print('step\tentry\tmodule\tframes\tC_sites_hit\tC_sites\tZ80_instructions\tresult', file=f, flush=True)
        for step, a in enumerate(order(groups), 1):
            if args.limit and step > args.limit:
                break
            items = groups[a]
            src = PARTS/f'j_{a:04x}.c'
            obj = src.with_suffix('.o')
            definition = body(a, items)
            text = (HEADER + definition + '\n__attribute__((constructor)) static void register_routine(void)\n{\n'
                    + bind(a, items) + '}\n')
            print(f'{step:3}/{len(groups)} {a:04X} {module(a)}', end=' ', flush=True)
            src.write_text(text)
            compile_c(src, obj, ['-I' + str(OUTPUT)])
            link(objects + [obj])
            count, left = replay(dirs)
            if total != count:
                sys.exit('Frame count changed during validation.')
            visited = (OUT/'executed').read_bytes()
            hits = sum(visited[t.pc] for t in items)
            print(step, f'{a:04X}', module(a), total, hits, len(items), left, 'PASS', file=f, sep='\t', flush=True)
            print(f'PASS {hits}/{len(items)} sites, {left} interpreted', flush=True)
            converted[a] = definition
            objects.append(obj)
    if len(converted) == len(groups):
        if fingerprint(dirs) != sig:
            sys.exit('Recording changed during validation. Start a fresh series.')
        if left:
            sys.exit('Reference core still executing!')
        write_modules(groups, converted)
        print('All routines validated. Standalone sources in', OUTPUT)


if __name__ == '__main__':
    main()
