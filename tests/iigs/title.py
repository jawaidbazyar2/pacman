#!/usr/bin/env python3
"""Check the title in GSSquared on disk boot and direct host startup."""
import argparse
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'py/iigs'))
from gs2debug import MEM_MAIN
from gs2debug.keys import SCANCODE_ESCAPE, SCANCODE_5
from gs2 import BUILD, IIGS, NTSC_TICKS, emulator, ensoniq_state, snapshot
from profile import Profile, TICKS_PER_SEC


class TitleCheck(Profile):
    def title(self):
        start = self.until_host('TitleWait')
        expected = (BUILD/'gfx/title.shr').read_bytes()[:0x7e20]
        for bank in (0x01, 0xe1):
            page = self.c.read_mem(MEM_MAIN, bank*65536+0x2000, len(expected))
            if page != expected:
                i = next(i for i, (a, b) in enumerate(zip(page, expected)) if a != b)
                raise SystemExit(f'bad title at ${bank:02X}/{0x2000+i:04X}: '
                                 f'got {page[i]:02X}, expected {expected[i]:02X}')
        doc = ensoniq_state(self.c)
        if any(doc[21+24*v] for v in range(3)):
            raise SystemExit('audible game voice on title')
        if self.args.key:
            self.c.key_down(self.args.key)
        else:
            snapshot(self.c, IIGS/'title.png')
        end = self.until_host('TitleDismiss')
        ticks = end.c14m - start.c14m
        refreshes = ticks / NTSC_TICKS
        if self.args.key:
            if not 0 < refreshes < 4:
                raise SystemExit(f'dismissal took {refreshes:.2f} frames')
        else:
            if abs(refreshes-600) > 0.05:
                raise SystemExit(f'title timed out after {refreshes:.3f} refreshes')
            (IIGS/'title-display.png').write_bytes(self.c.video_png())
        print(f'Title pixels, SCBs, palette and silence OK. '
              f'{refreshes:.3f} refreshes, {ticks/TICKS_PER_SEC:.4f} s')
        self.until_host('InitRowAddr')
        if any(self.c.read_mem(MEM_MAIN, 0xe12000, 32000)):
            raise SystemExit('title pixels left behind before drawing the HUD')


def check(args, key=None):
    args.key = key
    args.direct = key is not None
    disk = None if args.direct else IIGS/'PacMan.2mg'
    with emulator(args.gs2, disk, offscreen=True) as c:
        gs = TitleCheck(c, args)
        if gs.counter != 1:
            raise SystemExit('game did not start at frame one')
        if c.read_mem(MEM_MAIN, 0xe19e00, 32) != (BUILD/'gfx/palette.bin').read_bytes():
            raise SystemExit('game palette was not restored')
        # Keep the key down past the IIgs auto-repeat delay.
        gs.boundary(66 if key else 6)
        if key:
            if c.read_mem(MEM_MAIN, gs.game+0xf010, 2) != b'\xff\xff':
                raise SystemExit('held dismissal key reached the game inputs')
            c.key_up(key)
            gs.boundary(4)
        if c.read_mem(MEM_MAIN, gs.game+0x4e6e, 1) != b'\0':
            raise SystemExit('a dismissal key inserted a credit')
        print('Game running with original palette, no pause or stray credit')
        if key == SCANCODE_5:
            c.key_down(key)
            gs.boundary(6)
            c.key_up(key)
            gs.boundary(4)
            if c.read_mem(MEM_MAIN, gs.game+0x4e6e, 1) != b'\1':
                raise SystemExit('new press of 5 was suppressed after release')
            print('Fresh press of 5 inserted one credit')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--gs2', type=Path, required=True)
    p.set_defaults(session=None)
    args = p.parse_args()
    check(args, SCANCODE_5)
    check(args, SCANCODE_ESCAPE)
    check(args)
