#!/usr/bin/env python3
"""Exercise the unchanged fixed-address IIgs images on the fast GSSquared CPU."""
from __future__ import annotations
import argparse
import ctypes as c
from pathlib import Path
import sys
import time

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "py/iigs"))
from gs2 import (CHECK_MODE, DOC_E1, DOC_WAVE_ADDR, GAME, IIGS, IMAGES, IO_PTR, OFF_WORK,
                 RESOLUTION, STREAM, TABLE_SIZE_CODE, WAVE_PROM,
                 Session, board_diff, doc_expected, doc_samples, shr_to_png)

from video import Video

lib = c.CDLL(str(IIGS / 'testbus.so'))
for func in (lib.start_test, lib.doc_regs, lib.doc_waves):
    func.restype = c.c_void_p
lib.test_cycles.restype = c.c_uint64


def save(base, path):
    path.write_bytes(shr_to_png(c.string_at(base + 0x12000, 32000),
                                c.string_at(base + 0x19e00, 32)))


def play(s, snaps, irqs=False):
    start = time.monotonic()
    base = lib.start_test()
    doc = lib.doc_regs()
    # Require the host to initialize the SHR pixels, SCBs and palette,
    # and the sprite backing strip independently of the boot screen.
    c.memset(base + 0x12000, 0xa5, 0x7e20)
    c.memset(base + 0x42000, 0x5a, 18000)
    for addr, path in IMAGES:
        data = path.read_bytes()
        c.memmove(base + addr, data, len(data))
    c.memmove(base + CHECK_MODE, b'\1', 1)
    c.memmove(base + GAME + 0xf012, bytes((s.dsw1, 1)), 2)
    c.memmove(base + IO_PTR, STREAM.to_bytes(3, 'little'), 3)
    if STREAM + len(s.stream) > lib.ram_size():
        raise ValueError('input stream exceeds the test MMU')
    c.memmove(base + STREAM, bytes(s.stream), len(s.stream))
    video = Video()
    audible = 0
    peak = (0, 0)
    previous = lib.test_cycles()
    stats = ['frame\tmode\tlevel_state\tboard\tdirty_cells\tzero_wait_cycles']
    for i, end in enumerate(s.ends):
        def fail(msg):
            save(base, IIGS / f'{s.name}-{i}-error.png')
            raise SystemExit(f'{s.name} frame {i} {msg}')
        if i == 1 and irqs:
            lib.enable_test_irqs()
        if not lib.run_frame():
            fail('host stopped or failed to select fast NTSC SHR with the motor off')
        now = lib.test_cycles()
        rec = s.record(i)
        mode = OFF_WORK + 0x200
        stats.append(f'{i}\t{rec[mode]}\t{rec[mode+4]}\t{rec[mode+0x13]+1}\t'
                     f'{lib.test_dirty_cells()}\t{now-previous}')
        if s.active(i):
            peak = max(peak, (now - previous, i))
        previous = now
        if not i:
            waves = doc_samples(WAVE_PROM.read_bytes())
            if c.string_at(lib.doc_waves()+DOC_WAVE_ADDR, len(waves)) != waves:
                fail('DOC wave RAM')
        ptr = int.from_bytes(c.string_at(base + IO_PTR, 3), 'little')
        if ptr != end:
            fail(f'expected input position {end:06X} got {ptr:06X}')
        err = board_diff(rec, c.string_at(base + GAME + 0x4000, 0x10c2))
        if err:
            fail(err)
        err = video.diff(rec, c.string_at(base+0x12000, 32000), c.string_at(base+0x19e00, 32))
        if err:
            fail(err)
        if c.string_at(base + 0x19d00, 200) != bytes(200):
            fail('SHR scanline control bytes')
        regs = c.string_at(doc, 256)
        if regs[0xe1] != DOC_E1 or regs[0xa0:0xa4] != bytes((0, 0, 0, 1)):
            fail('DOC oscillator count or control registers')
        if regs[0xc0:0xc3] != bytes([TABLE_SIZE_CODE << 3 | RESOLUTION])*3:
            fail('DOC table size or resolution')
        for k, want in enumerate(doc_expected(rec)):
            got = regs[k] | regs[32+k] << 8, regs[64+k], regs[128+k] << 8
            if got != want:
                fail(f'DOC voice {k} expected {want} got {got}')
        audible += any(regs[64:67])
        if i in snaps:
            save(base, IIGS / f'cpu-{s.name}-{i}.png')
    if irqs:
        print(f'{s.name} checked registers across {lib.test_irq_count()} scan-line IRQs')
    else:
        (IIGS / f'{s.name}-cycles.tsv').write_text('\n'.join(stats)+'\n')
    budget = f'   active peak {peak[0]} zero-wait cycles at frame {peak[1]}' if peak[0] else ''
    print(f'{s.name} passed   {len(s.ends)} frames   {audible} audible   '
          f'{time.monotonic()-start:.1f}s{budget}')
    return len(s.ends)


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--frames', type=int, default=0)
    p.add_argument('--irqs', action='store_true', help='interrupt game and renderer at varying PCs')
    p.add_argument('--snap', type=int, action='append', default=[])
    p.add_argument('sessions', nargs='+', type=Path)
    args = p.parse_args()
    n = sum(play(Session(path, args.frames), args.snap, args.irqs) for path in args.sessions)
    print(f'IIgs host CPU replay passed {n} frames, zero mismatches '
          '(inputs, board, SHR pixels and palette, DOC)')
