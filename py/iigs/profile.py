#!/usr/bin/env python3
"""Measure Pac-Man on an emulated IIgs using the video scanner clock."""
from __future__ import annotations

import argparse
import collections
import struct
import time
from pathlib import Path

from gs2debug import BP_ACCESS_W, BP_ACCESS_RW, BP_KIND_EXEC, BP_KIND_IO, MEM_MAIN
from gs2debug.keys import SCANCODE_1, SCANCODE_2, SCANCODE_5, SCANCODE_SPACE

from gs2 import (GAME, HOST, IIGS, IO_PTR, NTSC_TICKS, Session, board_diff, doc_diff,
                 emulator, ensoniq_state, inject, load, snapshot)

COLORS = {0: 'VBL wait', 1: 'sound + keys', 3: 'erase', 5: 'tile changes',
          6: 'publish', 7: 'copy', 9: 'game tick', 11: 'HUD', 12: 'draw',
          13: 'sort', 14: 'tiles', 15: 'paused'}
TICKS_PER_SEC = 14318180


def symbols(kind, segment):
    table = {}
    for line in next((IIGS/'stage'/kind/segment).glob('*_Symbols.txt')).read_text().splitlines():
        row = line.split(';')
        if row[0] == 'Main' and row[5] and not row[5].startswith(('ozunid', '_')):
            table[row[5]] = int(row[4].split('/')[1], 16)
    return table


def reg(c, offset):
    return c.read_mem(MEM_MAIN, 0xe00000+offset, 1)[0]


def motor_on(c):
    # Read IWM status with Q7 low and Q6 high. Leave both low. None of
    # the four reads addresses a motor or phase switch.
    reg(c, 0xc0ee)
    reg(c, 0xc0ed)
    status = reg(c, 0xc0ee)
    reg(c, 0xc0ec)
    return bool(status & 0x20)


def pc(event):
    # IO and raster stops describe the instruction that crossed the edge.
    return event.trace[15] << 16 | int.from_bytes(event.trace[16:18], 'little')


def advance(c, guard=None, timeout=25):
    c.continue_()
    try:
        event = c.wait_stopped(timeout=timeout)
    except TimeoutError:
        c.pause()
        event = c.wait_stopped()
        raise SystemExit(f'GSSquared timed out at ${event.pc:06X}')
    if event.bp_id == guard:
        raise SystemExit(f'5.25 motor switch accessed at ${pc(event):06X}')
    return event


class Profile:
    def __init__(self, c, args, *, before_init=None):
        self.c = c
        self.args = args
        kind = 'static' if args.direct else 'gsos'
        config = IIGS/'stage'/kind/'host/config.s'
        self.colors = config.read_text().split()[-1] == '0'
        self.host = symbols(kind, 'host')
        self.lower = symbols(kind, 'game')
        self.session = None
        if args.direct:
            if args.session:
                self.session = Session(args.session, 0)
                if len(self.session.ends) > 65535:
                    raise SystemExit('the timing run must fit in the 16-bit frame counter')
                if not args.active and args.start + args.samples + args.frames + 3 >= len(self.session.ends):
                    raise SystemExit('recording too short for this timing window')
            print(f'ROM handoff LANGSEL={reg(c, 0xc02b):02X}, SPEED={reg(c, 0xc036):02X}, '
                  f'IWM motor {"on" if motor_on(c) else "off"}')
            self.start_direct()
            self.base = HOST
            self.code = 0x050000
            self.game = GAME
        else:
            # Find the loaded segment by its SHR store. No fixed GS/OS banks.
            bp = c.bp_set(kind=BP_KIND_IO, address=0xc02b, access=BP_ACCESS_W)
            for _ in range(16):
                store = pc(advance(c)) + 6
                if c.read_mem(MEM_MAIN, store, 8) == bytes.fromhex('8f29c0e08f50c0e0'):
                    break
            else:
                raise SystemExit('could not locate EnableSHR in the loaded host')
            c.bp_clear(bp)
            self.base = store - self.host['EnableSHR']
            self.code = self.game = c.read_mem(MEM_MAIN, self.base+self.host['GameCall']+3, 1)[0] << 16
        print(f'{kind} host ${self.base:06X}, game ${self.game:06X}')
        self.guard = c.bp_set(kind=BP_KIND_IO, address=0xc0e9, access=BP_ACCESS_RW)
        if before_init is not None:
            before_init(self)
        if self.session is None:
            self.title()
        self.first = self.boundary(1)
        self.check_video()

    def until_host(self, name):
        bp = self.c.bp_set(kind=BP_KIND_EXEC, address=self.base+self.host[name], domain=MEM_MAIN)
        event = advance(self.c, self.guard)
        self.c.bp_clear(bp)
        if event.bp_id != bp:
            raise SystemExit(f'expected {name}, stopped at ${event.pc:06X}')
        return event

    def title(self):
        # Live tests dismiss the card through the real keyboard path.
        self.until_host('TitleWait')
        self.c.key_down(SCANCODE_SPACE)
        self.until_host('TitleDismiss')
        self.c.key_up(SCANCODE_SPACE)

    def start_direct(self):
        inject(self.c, self.session)
        if self.session:
            load(self.c, GAME+0xf013, b'\2')

    def check_video(self):
        lang, speed = reg(self.c, 0xc02b), reg(self.c, 0xc036)
        print(f'LANGSEL={lang:02X}, SPEED={speed:02X}')
        if lang & 16 or not speed & 0x80:
            raise SystemExit('expected 60 Hz and fast CPU')

    def boundary(self, frames):
        if frames <= 0:
            raise ValueError('frame advance must be positive')
        bp = self.c.bp_set(kind=BP_KIND_EXEC, address=self.base+self.host['FrameDone'],
                           domain=MEM_MAIN, ignore_count=frames-1)
        ev = advance(self.c, self.guard, timeout=10+frames/18)
        self.c.bp_clear(bp)
        if ev.bp_id != bp:
            raise SystemExit(f'unexpected stop at ${ev.pc:06X}')
        self.counter, = struct.unpack_from('<H', ev.trace, 18)
        if self.session:
            i = self.counter - 1
            ptr = int.from_bytes(self.c.read_mem(MEM_MAIN, IO_PTR, 3), 'little')
            if i >= len(self.session.ends) or ptr != self.session.ends[i]:
                raise SystemExit(f'input stream mismatch at {i}')
            err = board_diff(self.session.record(i), self.c.read_mem(MEM_MAIN, GAME+0x4000, 0x10c2))
            err = err or doc_diff(self.session.record(i), ensoniq_state(self.c))
            if err:
                raise SystemExit(f'frame {i} {err}')
        return ev

    def play(self):
        if self.session:
            self.boundary(self.args.start)
        else:
            self.c.continue_()
            time.sleep(0.4)
            for _ in range(2 if self.args.two else 1):
                self.c.tap_key(SCANCODE_5, hold_s=0.12)
                time.sleep(0.3)
            self.c.tap_key(SCANCODE_2 if self.args.two else SCANCODE_1, hold_s=0.12)
            time.sleep(0.25)
            self.c.pause()
            event = self.c.wait_stopped()
            if event.bp_id == self.guard:
                raise SystemExit(f'motor accessed from ${pc(event):06X}')
            self.boundary(310)
        mode = self.c.read_mem(MEM_MAIN, self.game+0x4e00, 5)
        if not self.session and (mode[0],mode[4]) != (3,3):
            raise SystemExit(f'expected active game, got {mode.hex()}')
        print(f'frame {self.counter}, game mode {mode[0]}, level state {mode[4]}')
        if motor_on(self.c):
            raise SystemExit('IWM motor is running')
        snapshot(self.c, IIGS/'profile-start.png')

    def where(self, addr):
        for origin, table in ((self.base, self.host), (self.code, self.lower)):
            if (addr >> 16) == (origin >> 16):
                offset = addr - origin
                return max(((v,k) for k,v in table.items() if v <= offset), default=(0,'?'))[1]
        return f'${addr:06X}'

    def scan(self, filename='raster.tsv'):
        bp = self.c.bp_raster(self.args.line, self.args.slot)
        hist = collections.Counter()
        lines = ['c14m\tv\th\tpc\troutine']
        for _ in range(self.args.samples):
            e = advance(self.c, self.guard)
            name = self.where(pc(e))
            hist[name] += 1
            lines.append(f'{e.c14m}\t{e.v}\t{e.h}\t{pc(e):06X}\t{name}')
        self.c.bp_clear(bp)
        (IIGS/filename).write_text('\n'.join(lines)+'\n')
        print(f'line {self.args.line} slot {self.args.slot}', dict(hist))
        return hist

    def phases(self):
        bp = self.c.bp_set(kind=BP_KIND_IO, address=0xc034, access=BP_ACCESS_W)
        durations = collections.defaultdict(int)
        previous = None
        start = None
        for _ in range(60):
            ev = advance(self.c, self.guard)
            color = ev.value & 15
            if start is None and color == 9:
                start = ev.c14m
            if start is not None and previous is not None:
                durations[previous] += ev.c14m - last
                if color == 9 and ev.c14m != start:
                    break
            if start is not None:
                previous, last = color, ev.c14m
        self.c.bp_clear(bp)
        if 0 not in durations:
            raise SystemExit('missing VBL wait in border profile')
        lines = ['color\tphase\tc14m\tlines\tframe_fraction']
        for color, duration in durations.items():
            scanlines, fraction = duration/912, duration/NTSC_TICKS
            print(f'{COLORS[color]:14} {duration:7} ticks {scanlines:6.1f} lines {fraction:6.1%}')
            lines.append(f'{color}\t{COLORS[color]}\t{duration}\t{scanlines:.3f}\t{fraction:.5f}')
        (IIGS/'phases.tsv').write_text('\n'.join(lines)+'\n')

    def intervals(self):
        """Measure runs of consecutive game_mode=3, level_state=3 frames.
        Keep transitions and intermissions out of the active-play rate.
        Compare state, switch cursor and real DOC at every stop.
        """
        s = self.session
        lines = ['first_frame\tlast_frame\tticks\trefreshes\tc14m']
        first = None
        total = periods = 0
        for i in range(len(s.ends)+1):
            if i < len(s.ends) and s.active(i):
                if first is None:
                    first = i
                continue
            if first is None:
                continue
            count = i-first-1
            if count > 0:
                start = self.first if first == 0 else self.boundary(first + 1 - self.counter)
                finish = self.boundary(count)
                delta = finish.c14m-start.c14m
                elapsed = round(delta/NTSC_TICKS)
                total += count
                periods += elapsed
                print(f'{s.name}   {first}..{i-1}   {count} ticks   {elapsed} refreshes   '
                      f'{elapsed-count} missed')
                lines.append(f'{first}\t{i-1}\t{count}\t{elapsed}\t{delta}')
            first = None
        if self.counter < len(s.ends):
            self.boundary(len(s.ends)-self.counter)
        (IIGS/f'{s.name}-timing.tsv').write_text('\n'.join(lines)+'\n')
        if not total:
            raise SystemExit('no active play intervals found')
        print(f'Total active play {total} intervals in {periods} refreshes, {periods-total} missed')

    def sample(self):
        self.play()
        if self.args.samples:
            self.scan()
        if self.colors:
            self.phases()
        e1 = self.boundary(1)
        begin = self.counter
        wall = time.monotonic()
        e2 = self.boundary(self.args.frames)
        wall = time.monotonic() - wall
        count = (self.counter - begin) & 0xffff
        if count != self.args.frames:
            raise SystemExit(f'expected {self.args.frames} game ticks, got {count}')
        delta = e2.c14m - e1.c14m
        periods = round(delta / NTSC_TICKS)
        fps = TICKS_PER_SEC * count / delta
        print(f'{count} ticks ({begin+1}..{self.counter}), {periods} refreshes, '
              f'{periods-count} missed, {fps:.2f} game frames/s '
              f'({count/wall:.2f} per wall second including debug overhead)')
        kind = 'static' if self.args.direct else 'gsos'
        (IIGS/'timing.tsv').write_text(
            'host\tplatform\tstart_counter\tend_counter\tticks\trefreshes\tmissed\tc14m\tfps\twall_fps\n'
            f'{kind}\t{self.args.platform}\t{begin}\t{self.counter}\t{count}\t{periods}\t'
            f'{periods-count}\t{delta}\t{fps:.3f}\t{count/wall:.3f}\n')
        # This is the full scanner output, including the phase colors outside SHR.
        (IIGS/'display.png').write_bytes(self.c.video_png())

    def run(self):
        if self.args.active:
            self.intervals()
        elif not self.colors:
            self.sample()
        else:
            # At a debugger stop the snapshot view paints the whole border
            # with the last $C034 value. Keep the actual raster for the PNG.
            scanner = self.c.get_scanner()
            if scanner.available:
                self.c.set_scanner(True, dimming=False)
            try:
                self.sample()
            finally:
                if scanner.available:
                    self.c.set_scanner(scanner.enabled, dimming=scanner.dimming)
        if motor_on(self.c):
            raise SystemExit('floppy motor left on')
        print('No motor-on access during the game. IWM motor off.')
        snapshot(self.c, IIGS/'profile-end.png')


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--gs2', required=True, type=Path)
    p.add_argument('--direct', action='store_true', help='inject the fixed-address images')
    p.add_argument('--two', action='store_true', help='insert two credits and start two players')
    p.add_argument('--session', type=Path, help='recorded inputs for the direct build')
    p.add_argument('--active', action='store_true', help='time all active play in --session')
    p.add_argument('--start', type=int, default=500, help='skip to this recorded frame')
    p.add_argument('--samples', type=int, default=24)
    p.add_argument('--line', type=int, default=191, help='NTSC video scanner line 0..261')
    p.add_argument('--slot', type=int, default=63, help='horizontal scanner slot 0..64')
    p.add_argument('--frames', type=int, default=360)
    p.add_argument('--platform', type=int, default=5)
    args = p.parse_args()
    if args.frames <= 0 or args.frames >= 65536 or args.start <= 0 or args.samples < 0:
        p.error('use a positive frame count below 65536 and a nonnegative sample count')
    if not 0 <= args.line < 262 or not 0 <= args.slot < 65:
        p.error('scanner line must be 0..261 and slot must be 0..64')
    if args.session and (not args.direct or args.two):
        p.error('--session requires --direct and supplies its own start buttons')
    if args.active and not args.session:
        p.error('--active requires --session')
    disk = None if args.direct else IIGS/'PacMan.2mg'
    with emulator(args.gs2, disk, 1.5 if args.direct else 1, args.platform) as c:
        Profile(c, args).run()


if __name__ == '__main__':
    main()
