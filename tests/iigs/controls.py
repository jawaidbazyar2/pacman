#!/usr/bin/env python3
"""Exercise controls, sound and the GS/OS quit path on the actual boot disk."""
import argparse
from pathlib import Path
import sys
import time

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "py/iigs"))
from gs2debug import BP_KIND_EXEC, MEM_MAIN
from gs2debug.keys import (SCANCODE_A, SCANCODE_C, SCANCODE_D, SCANCODE_ESCAPE,
                           SCANCODE_LCTRL, SCANCODE_S, SCANCODE_UP, SCANCODE_W,
                           KMOD_LCTRL)
from gs2 import IIGS, emulator, ensoniq_state, snapshot
from profile import Profile, reg, motor_on
from video import text


def check(c, args):
    gs = Profile(c, args)
    gs.play()

    def game(off, n=1):
        return c.read_mem(MEM_MAIN, gs.game+off, n)

    def volume():
        blob = ensoniq_state(c)
        return [blob[21+k*24] for k in range(3)]

    def check_pause_label(paused):
        # Compare both rows of the left gutter against the reference font.
        expected = bytearray(14*160)
        credits = game(0x4e6e)[0]
        text(expected, 8, 0, 'FREE PLAY' if credits == 255 else f'CREDIT {credits:2X}')
        if paused:
            text(expected, 8, 8, 'PAUSED')
        screen = c.read_mem(MEM_MAIN, 0xe12000+58*160, len(expected))
        for row in range(0, len(expected), 160):
            if screen[row:row+36] != expected[row:row+36]:
                raise SystemExit(f'credit or pause label mismatch at y={58+row//160}, paused={paused}')

    def pause_cpu():
        c.pause()
        ev = c.wait_stopped()
        if ev.bp_id == gs.guard:
            raise SystemExit('disk motor switch hit')

    def modified(mod, mask, key):
        c.key_down(mod, mask)
        time.sleep(0.04)
        c.tap_key(ord(key)-ord('A')+4, mask, hold_s=0.12)
        c.key_up(mod)
        time.sleep(0.16)

    if game(0x4e70) != b'\1':
        raise SystemExit('2-player start failed')
    check_pause_label(False)
    c.continue_()
    c.tap_key(SCANCODE_ESCAPE, hold_s=0.1)
    time.sleep(0.15)
    pause_cpu()
    paused = game(0x4c00, 0x400)
    if any(volume()):
        raise SystemExit('Esc left the DOC audible')
    c.continue_()
    time.sleep(0.3)
    pause_cpu()
    if paused != game(0x4c00, 0x400):
        raise SystemExit('game advanced while paused')
    check_pause_label(True)
    snapshot(c, IIGS/'paused.png')
    c.continue_()
    c.tap_key(SCANCODE_ESCAPE, hold_s=0.1)
    time.sleep(0.15)
    pause_cpu()
    if paused == game(0x4c00, 0x400) or not any(volume()):
        raise SystemExit('Esc did not restore gameplay and sound')
    check_pause_label(False)
    print('Two-player start, Esc freeze, PAUSED label, mute and resume passed')

    # Main-row 2 was start. Keypad 2 must steer without pressing start.
    for key, bits in [(SCANCODE_UP, 1), (SCANCODE_W, 1), (SCANCODE_A, 2),
                      (SCANCODE_D, 4), (SCANCODE_S, 8), (90, 8),  # SDL_SCANCODE_KP_2
                      (SCANCODE_C, 0x20)]:
        c.key_down(key)
        gs.boundary(6)
        p0, p1 = game(0xf010, 2)
        c.key_up(key)
        if (p0 & 0x2f) != (0x2f ^ bits) or not p1 & 0x40:
            raise SystemExit(f'scancode {key} produced IN0={p0:02X} IN1={p1:02X}')
        gs.boundary(4)
    if game(0x4e6e)[0] != 1:
        raise SystemExit('C did not add a credit')
    print('Arrow, WASD, keypad 2 and C passed')
    c.continue_()
    modified(SCANCODE_LCTRL, KMOD_LCTRL, 'S')
    pause_cpu()
    state = game(0x4e04)[0]
    if state == 3 or any(volume()):
        raise SystemExit(f'Ctrl-S failed, level state {state}, volumes {volume()}')
    gs.boundary(300)
    if game(0x4e13) != b'\1':
        raise SystemExit(f'expected strawberry board, got {game(0x4e13)[0]+1}')
    print('Ctrl-S rack test passed')
    snapshot(c, IIGS/'second-board.png')

    quit_addr = gs.base+gs.host['QuitGSOS']
    c.bp_set(kind=BP_KIND_EXEC, address=quit_addr)
    c.continue_()
    modified(227, 0x400, 'Q')  # left GUI, the default Open Apple on macOS
    try:
        ev = c.wait_stopped(timeout=2)
    except TimeoutError:
        c.pause()
        ev = c.wait_stopped()
    if ev.pc != quit_addr:
        raise SystemExit(f'expected QuitGSOS, stopped at {ev.pc:06X}')
    for label, offset in [('SavedSpeed',0xc036), ('SavedLangSel',0xc02b),
                          ('SavedShadow',0xc035), ('SavedVideo',0xc029), ('SavedBorder',0xc034)]:
        expected = c.read_mem(MEM_MAIN, gs.base+gs.host[label], 1)[0]
        actual = reg(c, offset) & (15 if offset == 0xc034 else 255)
        if expected != actual:
            raise SystemExit(f'{label} expected {expected:02X} got {actual:02X}')
        print(f'{label} restored {actual:02X}')
    if any(volume()) or motor_on(c):
        raise SystemExit('sound or motor left on at exit')
    print('Open Apple-Q reached GS/OS quit with sound and motor off')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--gs2', required=True, type=Path)
    p.set_defaults(direct=False, two=True, session=None)
    args = p.parse_args()
    with emulator(args.gs2, IIGS/'PacMan.2mg', 1, offscreen=True) as c:
        check(c, args)
