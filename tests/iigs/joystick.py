#!/usr/bin/env python3
"""Exercise the real SHR interrupt vector, timer reads and input path in GSSquared."""
import argparse
from itertools import product
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'py/iigs'))
from gs2debug import (BP_ACCESS_R, BP_ACCESS_W, BP_KIND_EXEC, BP_KIND_IO,
                      MEM_ENSONIQ, MEM_MAIN, REG_A)
from gs2debug.keys import (KMOD_LCTRL, SCANCODE_DOWN, SCANCODE_J, SCANCODE_K,
                           SCANCODE_LCTRL, SCANCODE_Q, SCANCODE_UP)
from gs2 import IIGS, NTSC_TICKS, emulator, ensoniq_state
from profile import Profile, TICKS_PER_SEC, advance, motor_on, reg


def expect(label, got, want):
    if got != want:
        raise SystemExit(f'{label}: expected {want!r}, got {got!r}')


def sources(c):
    return reg(c, 0xc041) & 31, reg(c, 0xc027) & 0x54, reg(c, 0xc023) & 7


def doc_state(c):
    # Omit changing phase, sample byte and pending flags.
    blob = ensoniq_state(c)
    return (blob[4] & 0x60, blob[6:8], blob[9],
            [blob[i:i+6]+blob[i+8:i+14] for i in range(16, len(blob), 24)])


def check(c, args):
    def read(addr, count=1):
        return c.read_mem(MEM_MAIN, addr, count)

    def until(gs, **kw):
        bp = c.bp_set(**kw)
        event = advance(c, gs.guard)
        c.bp_clear(bp)
        expect('breakpoint', event.bp_id, bp)
        return event

    def before_init(gs):
        # The CPU is masked and the linear $E1 mapping is established.
        # Seed distinct SCB pages including nonzero scan flags. The boot
        # disk normally has just VBL and ADB data interrupts enabled.
        until(gs, kind=BP_KIND_IO, address=0xc029, access=BP_ACCESS_W)
        expect('startup I', c.get_regs()[13] & 4, 4)
        c.write_mem(MEM_MAIN, 0x019d00, bytes(range(256)))
        c.write_mem(MEM_MAIN, 0xe19d00, bytes(reversed(range(256))))
        fast, slow = read(0x019d00, 256), read(0xe19d00, 256)
        if args.seed_irqs:
            for addr, mask in ((0xc041, 0x1f), (0xc027, 0x54), (0xc023, 7)):
                c.write_mem(MEM_MAIN, 0xe00000+addr, bytes([mask]))
            # A silent timer on the last DOC row, outside the four
            # oscillators scanned during play. Keep its sample nonzero.
            c.write_mem(MEM_ENSONIQ, 0, b'\x80')
            c.write_mem(MEM_MAIN, 0xe0c03e, b'\xbf')
            c.write_mem(MEM_MAIN, 0xe0c03d, b'\x08')
            until(gs, kind=BP_KIND_EXEC, address=gs.base+gs.host['InstallIRQ'])
            expect('seeded interrupts', sources(c), (31, 0x54, 7))
            expect('seeded timer', doc_state(c)[3][31][4], 8)
        gs.original = read(0xe10010, 4), sources(c), doc_state(c), fast, slow

    gs = Profile(c, args, before_init=before_init)

    def port():
        return read(gs.game+0xf010)[0] & 15

    def mode(joy):
        expect('input mode', read(gs.base+gs.host['JoyMode'])[0], int(joy))
        expect('interrupts', sources(c), (0, 0, 2 if joy else 0))
        expect('CPU mask', c.get_regs()[13] & 4, 0 if joy else 4)
        scbs = bytearray(256)
        if joy:
            for line in (151, 160, 186):
                scbs[line] = 0x40
        expect('active SCBs', read(0xe19d00, 256), scbs)

    def switch(joy):
        key = SCANCODE_J if joy else SCANCODE_K
        c.key_down(SCANCODE_LCTRL, KMOD_LCTRL)
        gs.boundary(3)
        c.key_down(key, KMOD_LCTRL)
        gs.boundary(5)
        mode(joy)
        c.key_up(SCANCODE_LCTRL)
        gs.boundary(3)
        if not joy:
            expect('held ^K leaked an up arrow', port(), 15)
        c.key_up(key)
        gs.boundary(3)
        mode(joy)

    def arrows():
        for key, bits in ((SCANCODE_DOWN, 8), (SCANCODE_UP, 1)):
            c.key_down(key)
            gs.boundary(5)
            mode(False)
            expect('arrow', port(), 15 ^ bits)
            c.key_up(key)
            gs.boundary(4)

    expect('native JML', read(0xe10010, 4),
           b'\x5c'+(gs.base+gs.host['StickIRQ']).to_bytes(3, 'little'))
    expect('DOC IRQ enables', any(row[4] & 8 for row in doc_state(c)[3]), False)
    other = c.bp_set(kind=BP_KIND_EXEC, address=gs.base+gs.host['SavedIRQ'])
    mode(False)
    arrows()
    switch(True)
    # A keyboard direction must not override or combine with the joystick.
    c.key_down(SCANCODE_UP)
    gs.boundary(5)
    measure(gs, port)
    c.key_up(SCANCODE_UP)
    gs.boundary(4)
    switch(False)
    arrows()
    switch(True)
    print('Control-J/K, held commands, arrow aliases and mode isolation passed')

    # Insert credits and start with the joystick already selected.
    gs.play()
    start = gs.boundary(1)
    finish = gs.boundary(600)
    delta = finish.c14m - start.c14m
    expect('refreshes during 600 ticks', round(delta/NTSC_TICKS), 600)
    c.bp_clear(other)
    print(f'Joystick enabled, 600 active ticks at {600*TICKS_PER_SEC/delta:.3f} fps')

    # Quit directly from joystick mode. Check the SCBs before NEWVIDEO
    # changes the mapping, then the loader stack after returning to GS/OS.
    c.key_down(227, 0x400)  # Open Apple
    gs.boundary(3)
    c.key_down(SCANCODE_Q, 0x400)
    until(gs, kind=BP_KIND_IO, address=0xc035, access=BP_ACCESS_W)
    vector, enables, doc, fast, slow = gs.original
    expect('restored vector', read(0xe10010, 4), vector)
    expect('restored IRQ enables', sources(c), enables)
    restored = doc_state(c)
    expect('restored DOC control, address and count', restored[:3], doc[:3])
    for n, (actual, saved) in enumerate(zip(restored[3], doc[3])):
        expect(f'restored DOC oscillator {n}', actual.hex(), saved.hex())
    expect('restored bank 01 SCBs', read(0x019d00, 256), fast)
    expect('restored VGC SCBs', read(0xe19d00, 256), slow)
    until(gs, kind=BP_KIND_EXEC, address=gs.base+gs.host['QuitGSOS'])
    expect('loader stack', c.get_regs()[24:26], read(gs.base+gs.host['mySP'], 2))
    expect('disk motor', motor_on(c), False)
    target = int.from_bytes(vector[1:], 'little')
    print(f'Quit in joystick mode restored JML ${target:06X}, IRQ masks {enables}, SCBs, DOC and stack')


def measure(gs, port):
    c = gs.c
    # Break immediately AFTER the actual paddle LDA. The debugger has
    # no gamepad injection, so supply only bit 7 of the returned value.
    # No edits to code, flags, IRQ state, joystick data or game RAM.
    bps = {a: c.bp_set(kind=BP_KIND_IO, address=a, access=BP_ACCESS_R)
           for a in (0xc070, 0xc064, 0xc065)}
    frame = c.bp_set(kind=BP_KIND_EXEC, address=gs.base+gs.host['FrameDone'])

    def stop(bp, line=None):
        event = advance(c, gs.guard)
        expect('I/O sequence', event.bp_id, bp)
        if line is not None:
            expect('scan line', event.v, line)
        return event

    times = {160: [], 186: []}
    expected = None
    for x, y in product((-1, 0, 1), repeat=2):
        strobe = stop(bps[0xc070], 151)
        if expected is not None:
            expect('steering port', port(), expected)
        for line in times:
            for address, axis in ((0xc064, x), (0xc065, y)):
                event = stop(bps[address], line)
                us = (event.c14m-strobe.c14m)*1e6/TICKS_PER_SEC
                target = 560 if line == 160 else 2240
                if abs(us-target) > 32:
                    raise SystemExit(f'line {line} paddle sample at {us:.1f} us')
                times[line].append(us)
                high = axis >= 0 if line == 160 else axis > 0
                a = int.from_bytes(c.get_regs()[18:20], 'little')
                c.set_regs(REG_A, a=(a & 0xff7f) | (high << 7))
        stop(frame)
        expected = 15 ^ (2, 0, 4)[x+1] ^ (1, 0, 8)[y+1]
    stop(bps[0xc070], 151)
    expect('last steering port', port(), expected)
    for bp in [*bps.values(), frame]:
        c.bp_clear(bp)
    print('All 9 stick positions passed with the up arrow held')
    for line, samples in times.items():
        print(f'Line {line}: {min(samples):.1f}–{max(samples):.1f} us after strobe')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--gs2', required=True, type=Path)
    parser.add_argument('--rom03', action='store_true')
    parser.add_argument('--seed-irqs', action='store_true',
                        help='start with all system IRQ enables set and a DOC timer armed')
    parser.set_defaults(direct=False, two=False, session=None)
    args = parser.parse_args()
    with emulator(args.gs2, IIGS/'PacMan.2mg', 1, platform=6 if args.rom03 else 5,
                  offscreen=True) as client:
        check(client, args)
