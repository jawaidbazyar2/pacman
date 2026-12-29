"""Emit one resumable C function at a time from the Pac-Man control-flow map."""
from pathlib import Path
from flow import ROM, TABLES, successors

HERE = Path(__file__).parent


def catalog(filename):
    return {int(s[:4], 16): s[5:] for s in (HERE/filename).read_text().splitlines()}

NAMES = catalog('labels.txt')
RAM = catalog('ram.txt')
RAM.update({0x0219: 'CLOCK_LIMITS', 0x0796: 'DIFFICULTY_ROWS', 0x0efd: 'FRUIT_TABLE',
            0x2b17:'SCORE_TABLE', 0x36a5:'MESSAGE_TABLE', 0x3b08:'FRUIT_ICONS',
            0x4000:'TILE_RAM', 0x4400:'COLOR_RAM', 0x4fc0:'STACK_TOP',
            0x5045:'VOICE1_WAVE', 0x504a:'VOICE2_WAVE', 0x504f:'VOICE3_WAVE',
            0x5050:'VOICE_FREQUENCIES', 0x4ff0:'SPRITES', 0x5000:'IRQ_MASK', 0x5001:'SOUND_ENABLE',
            0x5003:'FLIP_SCREEN', 0x5004:'P1_LAMP', 0x5005:'P2_LAMP',
            0x5006:'COIN_LOCKOUT', 0x5007:'COIN_COUNTER_OUT', 0x5040:'SOUND_REGS',
            0x5060:'SPRITE_POSITIONS', 0x50c0:'WATCHDOG'})
INPUTS = {0x5000: 'IN0', 0x5040: 'IN1', 0x5080: 'DSW1'}
MODULES = {
    0x0000:'restart', 0x008d:'vblank', 0x01dc:'timers', 0x0267:'coin',
    0x039d:'attract', 0x05e5:'start', 0x06be:'level', 0x070e:'difficulty',
    0x0879:'level', 0x0ac3:'house', 0x0e23:'timers', 0x0ead:'fruit',
    0x1017:'play', 0x1066:'ghost_state', 0x1291:'death', 0x1376:'house',
    0x141f:'sprite', 0x171d:'collision', 0x1806:'movement', 0x1b08:'ghost_move',
    0x2000:'coordinates', 0x2069:'house', 0x2108:'intermission', 0x230b:'boot',
    0x238d:'tasks', 0x23ed:'maze', 0x26b2:'settings', 0x2730:'targeting',
    0x2a35:'maze', 0x2a5a:'score', 0x2b4a:'hud', 0x2c44:'score',
    0x2c5e:'text', 0x2cc1:'sound', 0x3000:'selftest'
}


def module(entry):
    return MODULES[max(x for x in MODULES if x <= entry)]


def number(x, size=2):
    return f'0x{x:0{size}X}'


def address(x, read=False):
    if read and x in INPUTS:
        return INPUTS[x]
    return RAM.get(x, number(x, 4))


def loc(arg, read=False):
    s = arg[1:-1]
    if s.isdecimal():
        return address(int(s), read)
    if '+' in s:
        return 'WZ'
    return s.upper()


def memory(arg):
    return isinstance(arg, str) and arg.startswith('(')


def value(arg):
    if type(arg) == int:
        return number(arg)
    if memory(arg):
        return f'mem_read(b, {loc(arg,True)})'
    return arg.upper()


def store(dst, rhs):
    if memory(dst):
        return f'mem_write(b, {loc(dst)}, {rhs});'
    return f'{value(dst)} = {rhs};'


def load(t):
    dst, src = t.args
    if dst == 'i':
        return 'b->cpu.i = A;'
    if memory(src):
        addr = loc(src, True)
        if src[1:-1].isdigit() or src in ('(bc)', '(de)'):
            fn = 'load_pair' if len(dst) == 2 else 'load_byte'
            return store(dst, f'{fn}(b, {addr})')
    if memory(dst) and (dst[1:-1].isdigit() or dst in ('(bc)', '(de)')):
        addr = loc(dst)
        fn = 'store_byte' if src == 'a' else 'store_pair'
        return f'{fn}(b, {addr}, {value(src)});'
    if type(src) == int and len(dst) == 2:
        return store(dst, address(src))
    return store(dst, value(src))


def math(t):
    o = t.op
    x = t.target
    v = value(x)
    if o in ('inc', 'dec'):
        if x in ['hl', 'bc', 'de', 'ix', 'iy', 'sp']:
            return ('++' if o == 'inc' else '--') + v + ';'
        return store(x, f'{o}rement(b, {v})')
    if o == 'add' and len(t.args) == 2:
        lhs = value(t.args[0])
        return f'{lhs} = add16(b, {lhs}, {v});'
    if o in ('adc', 'sbc') and len(t.args) == 2:
        return f'HL = wide_carry(b, {v}, {int(o=="sbc")});'
    if o in ('add', 'adc', 'sub', 'sbc'):
        fn = 'add8' if o in ('add', 'adc') else 'sub8'
        carry = 'F & CARRY' if o in ('adc', 'sbc') else '0'
        return f'A = {fn}(b, A, {v}, {carry});'
    if o == 'cp':
        return f'compare(b, {v});'
    if o in ('and', 'or', 'xor'):
        op = {'and': '&', 'or': '|', 'xor': '^'}[o]
        flags = ' | HALF' if o == 'and' else ''
        if v == 'A':
            if o == 'xor':
                return 'A = 0; F = ZERO | PV;'
            return f'F = logic_flags(A){flags};'
        return f'A {op}= {v}; F = logic_flags(A){flags};'
    if o == 'srl':
        return store(x, f'shift_right(b, {v})')
    if o in ('sla', 'rlc', 'rl'):
        low = {'sla': '0', 'rlc': v + ' >> 7', 'rl': 'F & CARRY'}[o]
        return store(x, f'shift_left(b, {v}, {low})')
    if o in ('res', 'set', 'bit'):
        mask = 1 << t.args[0]
        if o == 'bit':
            xy = '(uint8_t)(WZ >> 8)' if memory(x) else v
            return f'test_bit(b, {v}, {number(mask)}, {xy});'
        return store(x, v + (' | ' + number(mask) if o == 'set' else ' & ' + number(255 ^ mask)))
    raise ValueError(str(t))

SIMPLE = {
    'di':'b->cpu.iff1 = b->cpu.iff2 = 0;',
    'ei':'b->cpu.iff1 = b->cpu.iff2 = b->ei_delay = 1;',
    'im':'b->cpu.im = 2;',
    'ex':'swap16(&DE, &HL);',
    'exx':'swap16(&BC, &b->cpu.bc2); swap16(&DE, &b->cpu.de2); swap16(&HL, &b->cpu.hl2);',
    'cpl':'A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;',
    'scf':'F = (F & 0xC4) | (A & XY) | CARRY;',
    'ccf':'F = (F & 0xC4) | (A & XY) | ((F & CARRY) ? HALF : CARRY);',
    'rrca':'rotate_right(b, A & 1);', 'rlca':'rotate_left(b, A >> 7);',
    'rra':'rotate_right(b, F & CARRY);', 'rla':'rotate_left(b, F & CARRY);',
    'daa':'decimal_adjust(b);', 'neg':'A = sub8(b, 0, A, 0);',
    'out':'b->irq_vector = A; WZ = store_address(A, 0);',
}


def effect(t):
    if t.op in SIMPLE:
        return SIMPLE[t.op]
    if t.op == 'ld':
        return load(t)
    if t.op == 'pop':
        return store(t.target, 'pop(b)')
    if t.op == 'push':
        return f'push(b, {value(t.target)});'
    if t.op == 'ldi':
        return f'transfer(b, {number(t.pc,4)}, 0);'
    if t.op == 'halt':
        return f'b->halted = 1; PC = {number(t.after,4)}; return;'
    return math(t)

COND = {'nz': '!(F & ZERO)', 'z': 'F & ZERO', 'c': 'F & CARRY', 'nc': '!(F & CARRY)',
      'p':'!(F & SIGN)', 'm':'F & SIGN', 'pe':'F & PV', 'po':'!(F & PV)'}


def branch(t, local):
    o = t.op
    cond = COND.get(t.cond)
    lead = ''
    if o == 'ret':
        stmt = 'PC = WZ = pop(b); return;'
        if cond:
            stmt = 'b->cycles_left -= 6; ' + stmt
    elif o in ('rst', 'call'):
        dest = number(t.target, 4)
        ret = number(t.after, 4)
        if o == 'rst' and t.target == 0x20:
            return f'push(b, {ret}); PC = WZ = {dest}; return; /* {TABLES[t.pc]} handlers */'
        nxt = number(successors(t)[0][0], 4)
        arg_bytes = int(nxt, 16) - t.after
        name = f'j_{t.target:04x}'
        call = f'invoke_inline({name}, {ret}, {arg_bytes})' if arg_bytes else f'invoke({name}, {ret})'
        stmt = f'if (!{call}) return;'
        if cond:
            lead = f'WZ = {dest}; '
            stmt = 'b->cycles_left -= 7; ' + stmt
        if nxt != ret:
            args = ', '.join(number(x) for x in ROM[t.after:int(nxt, 16)])
            stmt += f' /* inline {args} */'
    elif t.target == '(hl)':
        return 'PC = HL; return;'
    else:
        dest = number(t.target, 4)
        if o == 'djnz':
            cond = '--B'
        if o == 'jp' and cond:
            lead = f'WZ = {dest}; '
        stmt = '' if lead else f'WZ = {dest}; '
        if cond and o != 'jp':
            cond = f'relative_branch(b, {dest}, {cond})'
            stmt = ''
        stmt += f'goto L{t.target:04X};' if t.target in local else f'PC = j_{t.target:04x}_addr; return;'
    if cond and stmt.startswith('goto '):
        return f'{lead}if ({cond}) {stmt}'
    if cond:
        return f'{lead}if ({cond}) {{ {stmt} }}'
    return stmt


def body(entry, items):
    """A normal call enters once and falls through. A suspension resumes at
    its timing marker. Direct local edges use C control flow, never dispatch."""
    lines = [f'/* ${entry:04X}  {NAMES[entry]} */', f'void j_{entry:04x}(Board *b)', '{', '\tswitch (PC) {']
    local = {t.pc for t in items}
    loops = {t.target: t.pc for t in items if t.op == 'djnz' and t.target in local and t.target < t.pc}
    ends = {v: k for k, v in loops.items()}
    labels = {t.target for t in items if t.op in ('jp', 'jr', 'djnz') and t.target in local and t.pc not in ends}
    depth = 2
    for t in items:
        pc = t.pc
        pos = number(pc, 4)
        if pc in loops:
            lines.append('\t' * depth + 'do {')
            depth += 1
        if pc in labels:
            lines.append('\t' * (depth - 1) + f'L{pc:04X}:')
        mark = 'INDEX' if t.prefix else ('EXT' if ROM[pc] in (0xcb, 0xed) else 'AT')
        tick = f'{mark}({pos}, {t.cost:2d})'
        prefix = ''
        for arg in t.args:
            if memory(arg) and '+' in arg:
                base, off = arg[1:-1].split('+')
                prefix = f'WZ = (uint16_t)({base.upper()} + {off}); '
        if pc == 0x238d:
            prefix = 'b->stop = b->irq_seen && task_idle(b);\n' + '\t' * depth + ' ' * 18
        if pc in ends:
            stmt = f'relative_branch(b, {number(ends[pc],4)}, --B);'
        elif t.op in ('ldir', 'cpir'):
            fn = f'transfer(b, {pos}, 1)' if t.op == 'ldir' else f'search_byte(b, {pos})'
            lines.extend(['\t' * depth + 'do {', '\t' * (depth + 1) + tick, '\t' * depth + f'}} while ({fn});'])
            continue
        elif t.op in ('jp', 'jr', 'djnz', 'call', 'rst', 'ret'):
            stmt = branch(t, local)
        else:
            stmt = effect(t)
        lines.append('\t' * depth + tick.ljust(18) + prefix + stmt)
        if pc in ends:
            depth -= 1
            lines.append('\t' * depth + '} while (B);')
    assert depth == 2
    if items[-1].after in successors(items[-1])[0] or (items[-1].op in ('rst', 'call') and successors(items[-1])[0]):
        next_entry = successors(items[-1])[0][0]
        lines.append(f'\t\tPC = j_{next_entry:04x}_addr; return;')
    lines += ['\tdefault: missing_routine(b);', '\t}', '}', '']
    return '\n'.join(lines)


def order(groups):
    """Visit known callees before callers, leaving boot and VBLANK for last."""
    todo = set(groups)
    links = {}
    for a, items in groups.items():
        links[a] = set()
        for t in items:
            local, calls = successors(t)
            links[a].update(calls)
            links[a].update(n for n in local if n in groups)
        links[a].discard(a)
    while todo:
        ready = [a for a in todo if not links[a] & todo]
        a = min(ready or todo, key=lambda a:(a in (0, 0x8d, 0x230b, 0x234b, 0x238d, 0x3000), len(links[a] & todo), a))
        todo.remove(a)
        yield a
