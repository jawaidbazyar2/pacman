#ifndef PAC_MACHINE_H
#define PAC_MACHINE_H

#include "lift.h"

/* Register names are lvalues, so a byte write is visible to the pair
 * immediately. Only the phase-2 routine bodies and board use these names. */
#define PC (b->cpu.pc)
#define SP (b->cpu.sp)
#define WZ (b->cpu.wz)
#define IX (b->cpu.ix)
#define IY (b->cpu.iy)
#define AF (b->cpu.af.word)
#define BC (b->cpu.bc.word)
#define DE (b->cpu.de.word)
#define HL (b->cpu.hl.word)
#define A (b->cpu.af.hi)
#define F (b->cpu.af.lo)
#define B (b->cpu.bc.hi)
#define C (b->cpu.bc.lo)
#define D (b->cpu.de.hi)
#define E (b->cpu.de.lo)
#define H (b->cpu.hl.hi)
#define L (b->cpu.hl.lo)

enum { CARRY=1, NEG=2, PV=4, HALF=16, ZERO=64, SIGN=128, XY=0x28 };
static inline void refresh(Board *b, unsigned n)
{
	/* Pac-Man never writes R, so R7 stays at its power-on value, zero. */
	b->cpu.r = (uint8_t)((b->cpu.r + n) & 127);
}

static inline int interrupt_ready(const Board *b)
{
	return b->cpu.int_line && b->cpu.iff1 && !b->ei_delay && !b->prefix;
}

/* VBLANK can arrive partway through a long initialization or drawing loop.
 * AT is a time/continuation marker. On a normal call, control falls through
 * the markers as ordinary C. Only re-entry needs the initial switch. No
 * operation, operand or branch condition is decoded from program memory.
 * DD/FD can straddle a frame separately from the rest of the operation. */
static inline int charge(Board *b, uint16_t addr, int clocks, unsigned fetches, int index)
{
	if (b->cycles_left <= 0 || b->stop || interrupt_ready(b)) {
		PC = addr;
		return 0;
	}
	b->ei_delay = 0;
	if (index) {
		if (b->prefix) {
			b->prefix = 0;
			clocks -= 4;
			fetches--;
		} else if (b->cycles_left <= 4) {
			PC = addr;
			b->prefix = 1;
			b->cycles_left = 0;
			refresh(b, 1);
			return 0;
		}
	}
#ifdef MIXED
	executed[addr] = 1;
#endif
	refresh(b, fetches);
	b->cycles_left -= clocks;
	return 1;
}

#define AT(addr, t)   case addr: if (!charge(b, addr, t, 1, 0)) return;
#define EXT(addr, t)  case addr: if (!charge(b, addr, t, 2, 0)) return;
#define INDEX(addr,t) case addr: if (!charge(b, addr, t, 2, 1)) return;

/* Store instructions drive A onto the high half of WZ, with no carry. */
static inline uint16_t store_address(uint8_t a, uint16_t addr)
{
	return (uint16_t)((a << 8) | (uint8_t)(addr + 1));
}
static inline uint16_t read16(Board *b, uint16_t a)
{
	uint16_t lo = mem_read(b, a);
	return (uint16_t)(lo | (mem_read(b, (uint16_t)(a + 1)) << 8));
}

static inline void write16(Board *b, uint16_t a, uint16_t v)
{
	mem_write(b, a, (uint8_t)v);
	mem_write(b, (uint16_t)(a + 1), (uint8_t)(v >> 8));
}

/* Direct-address accesses leave a bus address in WZ. Accesses through
 * HL do not, so they use mem_read/mem_write directly. */
static inline uint8_t load_byte(Board *b, uint16_t addr)
{
	WZ = (uint16_t)(addr + 1);
	return mem_read(b, addr);
}

static inline uint16_t load_pair(Board *b, uint16_t addr)
{
	WZ = (uint16_t)(addr + 1);
	return read16(b, addr);
}

static inline void store_byte(Board *b, uint16_t addr, uint8_t v)
{
	WZ = store_address(v, addr);
	mem_write(b, addr, v);
}

static inline void store_pair(Board *b, uint16_t addr, uint16_t v)
{
	WZ = (uint16_t)(addr + 1);
	write16(b, addr, v);
}

static inline int relative_branch(Board *b, uint16_t addr, int taken)
{
	if (taken) {
		b->cycles_left -= 5;
		WZ = addr;
	}
	return taken;
}

static inline void push(Board *b, uint16_t v)
{
	mem_write(b, --SP, (uint8_t)(v >> 8));
	mem_write(b, --SP, (uint8_t)v);
}

static inline uint16_t pop(Board *b)
{
	uint16_t value = read16(b, SP);
	SP = (uint16_t)(SP + 2);
	return value;
}

static inline void swap16(uint16_t *x, uint16_t *y)
{
	uint16_t tmp = *x;
	*x = *y;
	*y = tmp;
}

/* The board stack is observable. A callee may pop its caller's return,
 * consume inline arguments, or yield to the next frame. Keep the native
 * call chain only on an ordinary return to the expected continuation. */
static inline int call_game(Board *b, Routine fn, uint16_t target, uint16_t ret, unsigned params)
{
	push(b, ret);
	PC = WZ = target;
	if (!fn)
		return 0;
	fn(b);
	return PC == ret + params && !b->stop && !b->mismatch;
}

/* Only the incremental test harness resolves calls through the currently
 * installed subset. The standalone program calls named C functions directly. */
#ifdef MIXED
#define CALLEE(fn) native[fn##_addr]
#else
#define CALLEE(fn) fn
#endif
#define invoke(fn, ret) call_game(b, CALLEE(fn), fn##_addr, ret, 0)
#define invoke_inline(fn, ret, n) call_game(b, CALLEE(fn), fn##_addr, ret, n)

static inline uint8_t szxy(uint8_t v)
{
	return (uint8_t)((v & (SIGN | XY)) | (v ? 0 : ZERO));
}

static inline uint8_t logic_flags(uint8_t v)
{
	uint8_t p = (uint8_t)(v ^ (v >> 4));
	p ^= p >> 2;
	p ^= p >> 1;
	return (uint8_t)(szxy(v) | ((p & 1) ? 0 : PV));
}

static inline uint8_t add8(Board *b, uint8_t x, uint8_t y, unsigned carry)
{
	unsigned sum = x + (unsigned)y + carry;
	uint8_t r = (uint8_t)sum;
	F = (uint8_t)(szxy(r) | ((x ^ y ^ r) & HALF) | (sum >> 8)
		| ((~(x ^ y) & (x ^ r) & SIGN) ? PV : 0));
	return r;
}

static inline uint8_t sub8(Board *b, uint8_t x, uint8_t y, unsigned borrow)
{
	unsigned diff = x - (unsigned)y - borrow;
	uint8_t r = (uint8_t)diff;
	F = (uint8_t)(szxy(r) | NEG | ((x ^ y ^ r) & HALF) | (diff > 255)
		| (((x ^ y) & (x ^ r) & SIGN) ? PV : 0));
	return r;
}

static inline void compare(Board *b, uint8_t v)
{
	sub8(b, A, v, 0);
	F = (uint8_t)((F & ~XY) | (v & XY));
}

static inline uint8_t increment(Board *b, uint8_t v)
{
	uint8_t r = (uint8_t)(v + 1);
	F = (uint8_t)(szxy(r) | (F & CARRY) | ((v ^ r) & HALF) | (v == 127 ? PV : 0));
	return r;
}

static inline uint8_t decrement(Board *b, uint8_t v)
{
	uint8_t r = (uint8_t)(v - 1);
	F = (uint8_t)(szxy(r) | NEG | (F & CARRY) | ((v ^ r) & HALF) | (v == 128 ? PV : 0));
	return r;
}

static inline uint16_t add16(Board *b, uint16_t x, uint16_t y)
{
	uint32_t sum = (uint32_t)x + y;
	WZ = (uint16_t)(x + 1);
	F = (uint8_t)((F & (SIGN | ZERO | PV)) | ((sum >> 8) & XY)
		| (((x ^ y ^ sum) >> 8) & HALF) | (sum >> 16));
	return (uint16_t)sum;
}

static inline uint16_t wide_carry(Board *b, uint16_t y, int subtract)
{
	uint32_t x = HL;
	uint32_t rhs = (uint32_t)y + (F & CARRY);
	uint32_t r = subtract ? x - rhs : x + rhs;
	uint32_t overflow = (x ^ r) & (subtract ? (x ^ y) : ~(x ^ y));
	WZ = (uint16_t)(x + 1);
	F = (uint8_t)(((r >> 8) & (SIGN | XY)) | ((uint16_t)r ? 0 : ZERO)
		| (((x ^ y ^ r) >> 8) & HALF) | (overflow & 0x8000 ? PV : 0)
		| (subtract ? NEG : 0) | ((r >> 16) & 1));
	return (uint16_t)r;
}

/* Decimal adjust preserves the incoming subtraction bit and sticky carry. */
static inline void decimal_adjust(Board *b)
{
	uint8_t adjust = (F & HALF) || (A & 15) > 9 ? 6 : 0;
	int carry = (F & CARRY) || A > 0x99;
	if (carry)
		adjust |= 0x60;
	uint8_t r = (uint8_t)((F & NEG) ? A - adjust : A + adjust);
	F = (uint8_t)(logic_flags(r) | (F & NEG) | ((A ^ r) & HALF) | carry);
	A = r;
}

static inline void test_bit(Board *b, uint8_t value, uint8_t mask, uint8_t xy)
{
	F = (uint8_t)((F & CARRY) | HALF | (xy & XY) | (value & mask & SIGN)
		| ((value & mask) ? 0 : ZERO | PV));
}

static inline uint8_t shift_left(Board *b, uint8_t x, unsigned low)
{
	uint8_t r = (uint8_t)((unsigned)x * 2 + low);
	F = (uint8_t)(logic_flags(r) | (x >> 7));
	return r;
}

static inline uint8_t shift_right(Board *b, uint8_t x)
{
	uint8_t r = x >> 1;
	F = (uint8_t)(logic_flags(r) | (x & 1));
	return r;
}

static inline void rotate_left(Board *b, unsigned low)
{
	uint8_t old = A;
	A = (uint8_t)((unsigned)old * 2 + low);
	F = (uint8_t)((F & (SIGN | ZERO | PV)) | (A & XY) | (old >> 7));
}

static inline void rotate_right(Board *b, unsigned high)
{
	uint8_t old = A;
	A = (uint8_t)((old >> 1) | (high << 7));
	F = (uint8_t)((F & (SIGN | ZERO | PV)) | (A & XY) | (old & 1));
}

/* Block transfers and searches can span multiple frames. Each successful
 * repeat takes five extra clocks and leaves WZ pointing at the second byte. */
static inline uint8_t block_xy(uint8_t n)
{
	return (uint8_t)((n & 8) | ((n & 2) << 4));
}

static inline int transfer(Board *b, uint16_t addr, int repeat)
{
	uint8_t v = mem_read(b, HL++);
	mem_write(b, DE++, v);
	--BC;
	F &= SIGN | ZERO | CARRY;
	if (BC)
		F |= PV;
	if (repeat && BC) {
		F |= (addr >> 8) & XY;
		WZ = (uint16_t)(addr + 1);
		b->cycles_left -= 5;
		return 1;
	}
	F |= block_xy((uint8_t)(v + A));
	return 0;
}

static inline int search_byte(Board *b, uint16_t addr)
{
	uint8_t v = mem_read(b, HL++);
	uint8_t r = (uint8_t)(A - v);
	--BC;
	F = (uint8_t)((F & CARRY) | NEG | ((A ^ v ^ r) & HALF)
		| (r & SIGN) | (r ? 0 : ZERO) | (BC ? PV : 0));
	if (r && BC) {
		F |= (addr >> 8) & XY;
		WZ = (uint16_t)(addr + 1);
		b->cycles_left -= 5;
		return 1;
	}
	F |= block_xy((uint8_t)(r - ((F & HALF) >> 4)));
	++WZ;
	return 0;
}
#endif
