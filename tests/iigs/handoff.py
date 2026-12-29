"""Measure the cost of inheriting a spinning 5.25-inch drive from the ROM."""
import argparse
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'py/iigs'))
from gs2debug import BP_KIND_EXEC, MEM_MAIN, REG_PC
from gs2 import HOST, IIGS, NTSC_TICKS, emulator
from profile import Profile, TICKS_PER_SEC, advance, motor_on


class InheritedMotor(Profile):
    def start_direct(self):
        super().start_direct()
        # Negative control in an isolated, diskless emulator. Advance the
        # program counter past just LDA >MOTOROFF. Both trials set fast
        # mode and NTSC. No changes to the executable or disk images.
        addr = HOST + self.host['InitSHR'] + 3
        if self.c.read_mem(MEM_MAIN, addr, 4) != bytes.fromhex('af e8 c0 e0'):
            raise SystemExit('InitSHR motor-off instruction moved')
        bp = self.c.bp_set(kind=BP_KIND_EXEC, address=addr, domain=MEM_MAIN)
        ev = advance(self.c)
        self.c.bp_clear(bp)
        if ev.pc != addr:
            raise SystemExit(f'expected to stop at MOTOROFF, got {ev.pc:06X}')
        self.c.set_regs(REG_PC, pc=(addr + 4) & 0xffff)


def trial(c, args, cls, name):
    p = cls(c, args)
    begin = p.boundary(args.start)
    finish = p.boundary(args.frames)
    delta = finish.c14m - begin.c14m
    refreshes = round(delta / NTSC_TICKS)
    fps = TICKS_PER_SEC * args.frames / delta
    motor = motor_on(c)
    print(f'{name}   motor {"on" if motor else "off"}   {args.frames} ticks   '
          f'{refreshes} refreshes   {fps:.3f} frames/s')
    hist = p.scan(f'handoff-{name}-raster.tsv')
    c.bp_clear(p.guard)
    if cls is Profile and (motor or refreshes != args.frames):
        raise SystemExit('expected motor off and one tick per refresh')
    return f'{name}\t{int(motor)}\t{args.frames}\t{refreshes}\t{delta}\t{fps:.3f}\t{hist["WaitVBL"]}'


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--gs2', type=Path, required=True)
    p.set_defaults(direct=True, active=False, session=Path('build/idiom/reference/play1'),
                   start=501, frames=180, samples=32, line=191, slot=63)
    args = p.parse_args()
    lines = ['trial\tmotor\tticks\trefreshes\tc14m\tfps\twait_samples']
    with emulator(args.gs2) as c:
        if motor_on(c):
            lines.append(trial(c, args, InheritedMotor, 'inherited'))
        else:
            print('The ROM already released the motor. Skipping the negative control.')
        lines.append(trial(c, args, Profile, 'normal'))
    (IIGS/'handoff.tsv').write_text('\n'.join(lines)+'\n')


if __name__ == '__main__':
    main()
