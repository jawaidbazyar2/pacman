"""Find callable Pac-Man routines, inline data and direct control flow.

The original linear disassembler read through the jump/task tables. Recover
instruction boundaries from reachable entries in the verified 16 KiB build.
All code discovery is offline. The running C game contains no decoder.
"""
from pathlib import Path
from collections import defaultdict
from dataclasses import dataclass
import argparse

ROM = Path("build/pacman.bin").read_bytes()
assert len(ROM) == 0x4000


def word(n):
    return ROM[n] | ROM[n + 1] << 8

# Number of little-endian pointers following each RST 20h.
TABLES = {
    0x246:10, 0x3cb:4, 0x3d7:2, 0x416:36, 0x5e8:5, 0x6c1:38, 0xa44:21,
    0x1097:3, 0x10a1:3, 0x10ab:4, 0x10b7:4, 0x1238:3, 0x1294:17,
    0x1513:4, 0x210b:7, 0x21a5:14, 0x229a:6, 0x23a7:32,
    0x23ee:2, 0x2d84:16, 0x2f01:16,
}


@dataclass
class Inst:
    pc: int
    size: int
    op: str
    args: tuple
    cost: int
    prefix: str = ''

    @property
    def after(self):
        return self.pc + self.size

    @property
    def target(self):
        return self.args[-1]

    @property
    def cond(self):
        if self.op == 'ret':
            return self.args[0] if self.args else None
        if self.op in ('jp', 'jr', 'call') and len(self.args) == 2:
            return self.args[0]
        return None

    def __str__(self):
        return f'{self.pc:04x}: {self.op} ' + ','.join(f'#{s:04x}' if type(s) == int else s for s in self.args)

REG = 'b c d e h l (hl) a'.split()
PAIR = 'bc de hl sp'.split()
CC = 'nz z nc c po pe p m'.split()
ALU = 'add adc sub sbc and xor or cp'.split()


def decode(pc):
    """Decode just the forms used as code, including entries inside data lines."""
    op = ROM[pc]
    pre = ''
    i = pc
    if op in (0xdd, 0xfd):
        pre = 'ix' if op == 0xdd else 'iy'
        i += 1
        op = ROM[i]
    n = ROM[i + 1]
    w = word(i + 1)
    x, y, z = op >> 6, (op >> 3) & 7, op & 7
    p, q = y >> 1, y & 1
    reg = REG.copy()
    pair = PAIR.copy()
    if pre:
        pair[2] = pre
        reg[6] = f'({pre}+{n})'

    def ins(size, cost, op, *args):
        return Inst(pc, size + i - pc, op, args, cost, pre)
    if op == 0xed:
        if n in (0x47, 0x5e, 0x44, 0xa0, 0xb0, 0xb1):
            return {0x47: ins(2, 9, 'ld', 'i', 'a'), 0x5e: ins(2, 8, 'im', 2),
                    0x44:ins(2, 8, 'neg'), 0xa0:ins(2, 16, 'ldi'),
                    0xb0:ins(2, 16, 'ldir'), 0xb1:ins(2, 16, 'cpir')}[n]
        if n & 0xc7 == 0x43:
            args = [f'({word(i+2)})', pair[(n >> 4) & 3]]
            return ins(4, 20, 'ld', *args[::-1 if n & 8 else 1])
        if n & 0xc7 == 0x42:
            return ins(2, 15, 'adc' if n & 8 else 'sbc', 'hl', pair[(n >> 4) & 3])
    elif op == 0xcb:
        cb = ROM[i + 2] if pre else n
        a, k, r = cb >> 6, (cb >> 3) & 7, cb & 7
        assert not pre or r == 6
        cost = (20 if a == 1 else 23) if pre else ((12 if a == 1 else 15) if r == 6 else 8)
        size = 3 if pre else 2
        if not a:
            return ins(size, cost, 'rlc rrc rl rr sla sra sll srl'.split()[k], reg[r])
        return ins(size, cost, ['', 'bit', 'res', 'set'][a], k, reg[r])
    elif x == 0:
        if z == 0:
            if y == 0:
                return ins(1, 4, 'nop')
            if y == 1:
                return ins(1, 4, 'ex', 'af', "af'")
            to = pc + 2 + (n if n < 128 else n - 256)
            if y == 2:
                return ins(2, 8, 'djnz', to)
            if y == 3:
                return ins(2, 12, 'jr', to)
            return ins(2, 7, 'jr', CC[y - 4], to)
        if z == 1:
            return ins(1, 15 if pre else 11, 'add', pair[2], pair[p]) if q else ins(3, 14 if pre else 10, 'ld', pair[p], w)
        if z == 2:
            args = [['(bc)', '(de)', f'({w})', f'({w})'][p], pair[2] if p == 2 else 'a']
            return ins(1 if p < 2 else 3, [7, 7, 20 if pre else 16, 13][p], 'ld', *args[::-1 if q else 1])
        if z == 3:
            return ins(1, 10 if pre else 6, 'dec' if q else 'inc', pair[p])
        if z in (4, 5):
            return ins(2 if pre else 1, 23 if pre else (11 if y == 6 else 4), 'dec' if z == 5 else 'inc', reg[y])
        if z == 6:
            return ins(3 if pre else 2, 19 if pre else (10 if y == 6 else 7), 'ld', reg[y], ROM[i + 2] if pre else n)
        if z == 7:
            return ins(1, 4, 'rlca rrca rla rra daa cpl scf ccf'.split()[y])
    elif x == 1:
        if op == 0x76:
            return ins(1, 4, 'halt')
        assert not pre or 6 in (y, z)
        return ins(2 if pre else 1, 19 if pre else (7 if 6 in (y, z) else 4), 'ld', reg[y], reg[z])
    elif x == 2:
        return ins(2 if pre else 1, 19 if pre else (7 if z == 6 else 4), ALU[y], reg[z])
    else:
        if z == 0:
            return ins(1, 5, 'ret', CC[y])
        if z == 1:
            if not q:
                return ins(1, 14 if pre else 10, 'pop', pair[p] if p != 3 else 'af')
            if p == 0:
                return ins(1, 10, 'ret')
            if p == 1:
                return ins(1, 4, 'exx')
            if p == 2:
                return ins(1, 4, 'jp', '(hl)')
            return ins(1, 6, 'ld', 'sp', 'hl')
        if z == 2:
            return ins(3, 10, 'jp', CC[y], w)
        if z == 3:
            if y == 0:
                return ins(3, 10, 'jp', w)
            if y == 2:
                return ins(2, 11, 'out', n)
            if y == 4:
                return ins(1, 19, 'ex', '(sp)', 'hl')
            if y == 5:
                return ins(1, 4, 'ex', 'de', 'hl')
            if y >= 6:
                return ins(1, 4, 'di' if y == 6 else 'ei')
        if z == 4:
            return ins(3, 10, 'call', CC[y], w)
        if z == 5:
            if not q:
                return ins(1, 15 if pre else 11, 'push', pair[p] if p != 3 else 'af')
            if p == 0:
                return ins(3, 17, 'call', w)
        if z == 6:
            return ins(2, 7, ALU[y], n)
        if z == 7:
            return ins(1, 11, 'rst', 8 * y)
    raise ValueError(f'unknown at {pc:04x}: {ROM[pc:pc+4].hex()}')


def successors(t):
    """Return local flow edges and routine entries. RST 28/30 consume parameters."""
    o = t.op
    if o == 'rst':
        if t.target == 0x20:
            return [], [0x20] + [word(t.after + 2 * i) for i in range(TABLES[t.pc])]
        return [t.after + {0x28: 2, 0x30: 3}.get(t.target, 0)], [t.target]
    if o == 'call':
        return [t.after + (5 if t.target == 0x2bcd else 0)], [t.target]
    if o == 'ret' and not t.cond:
        return [], []
    if o in ('jr', 'jp', 'djnz'):
        if t.target == '(hl)':
            return [], []
        return ([t.after] if t.cond or o == 'djnz' else []) + [t.target], []
    return [t.after], []


def discover():
    # Reset, watchdog trap, IM 2 vectors, four synthetic return addresses,
    # and an otherwise unreferenced packed decimal helper.
    starts = {0, 0x38, word(0x3ffc), word(0x3ffa), 0x25b, 0x151c, 0x238d, 0x2d6c, 0x2c44}
    pending = list(starts)
    code = {}
    while pending:
        pc = pending.pop()
        if pc in code:
            continue
        if pc >= 0x4000:
            raise ValueError(f'{pc:04x} outside ROM')
        code[pc] = t = decode(pc)
        local, calls = successors(t)
        starts.update(calls)
        pending.extend(local + calls)
    assert not TABLES.keys() - code.keys()
    occupied = set()
    for pc, t in sorted(code.items()):
        assert pc not in occupied, f"overlapping instruction at {pc:04x}"
        occupied.update(range(pc, t.after))
    return code, starts

# Secondary entries reached via tail jumps or artificial return addresses.
TAILS = {
    0x022a, 0x025d, 0x0524, 0x09ea, 0x12d6, 0x14fe, 0x15b4, 0x2136, 0x22e4, 0x2b4a, 0x2c2e, 0x2d72, 0x2f30,
    0x0051, 0x0413, 0x052c, 0x0580, 0x070e, 0x08eb, 0x0a44, 0x1101,
    0x1277, 0x154b, 0x1763, 0x18e4, 0x1950, 0x1985, 0x1a19, 0x1ac9,
    0x1ad9, 0x1ae8, 0x1af8, 0x202d, 0x2130, 0x2237, 0x230b, 0x234b,
    0x2bfd, 0x2da5, 0x2dd7, 0x2df4, 0x2e1b, 0x2ee4, 0x2ee8, 0x2f34,
    0x3042, 0x30bd, 0x3174, 0x3188, 0x324a,
}


def partition():
    code, starts = discover()
    assert not TAILS - code.keys()
    starts |= TAILS
    groups = defaultdict(list)
    for pc in sorted(code):
        if pc in starts:
            entry = pc
        groups[entry].append(code[pc])
    return dict(groups)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sites", action="store_true", help="print every C continuation for the differential tests")
    args = parser.parse_args()
    groups = partition()
    if args.sites:
        for items in groups.values():
            for t in items:
                print(f"{t.pc:04X}")
    else:
        print(len(groups), "routines")
        print(sum(map(len, groups.values())), "instruction boundaries")
        print(sum(t.size for items in groups.values() for t in items), "code bytes")
