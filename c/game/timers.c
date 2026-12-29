#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $01DC  advance the sound counters and the frame timers */
void j_01dc(Board *b)
{
	switch (PC) {
		AT(0x01DC, 10)    HL = SOUND_COUNTER;
		AT(0x01DF, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x01E0,  6)    ++HL;
		AT(0x01E1, 11)    mem_write(b, HL, decrement(b, mem_read(b, HL)));
		AT(0x01E2,  6)    ++HL;
		AT(0x01E3, 10)    DE = CLOCK_LIMITS;
		AT(0x01E6, 10)    BC = 0x0401;
		do {
			AT(0x01E9, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
			AT(0x01EA,  7)    A = mem_read(b, HL);
			AT(0x01EB,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
			AT(0x01ED,  4)    swap16(&DE, &HL);
			AT(0x01EE,  7)    compare(b, mem_read(b, HL));
			AT(0x01EF,  7)    if (relative_branch(b, 0x0204, !(F & ZERO))) goto L0204;
			AT(0x01F1,  4)    C = increment(b, C);
			AT(0x01F2,  7)    A = load_byte(b, DE);
			AT(0x01F3,  7)    A = add8(b, A, 0x10, 0);
			AT(0x01F5,  7)    A &= 0xF0; F = logic_flags(A) | HALF;
			AT(0x01F7,  7)    store_byte(b, DE, A);
			AT(0x01F8,  6)    ++HL;
			AT(0x01F9,  7)    compare(b, mem_read(b, HL));
			AT(0x01FA,  7)    if (relative_branch(b, 0x0204, !(F & ZERO))) goto L0204;
			AT(0x01FC,  4)    C = increment(b, C);
			AT(0x01FD,  4)    swap16(&DE, &HL);
			AT(0x01FE, 10)    mem_write(b, HL, 0x00);
			AT(0x0200,  6)    ++HL;
			AT(0x0201,  6)    ++DE;
			AT(0x0202,  8)    relative_branch(b, 0x01E9, --B);
		} while (B);
	L0204:
		AT(0x0204, 10)    HL = CLOCK_LIMIT_CHANGES;
		AT(0x0207,  7)    mem_write(b, HL, C);
		AT(0x0208,  4)    L = increment(b, L);
		AT(0x0209,  7)    A = mem_read(b, HL);
		AT(0x020A,  4)    A = add8(b, A, A, 0);
		AT(0x020B,  4)    A = add8(b, A, A, 0);
		AT(0x020C,  7)    A = add8(b, A, mem_read(b, HL), 0);
		AT(0x020D,  4)    A = increment(b, A);
		AT(0x020E,  7)    mem_write(b, HL, A);
		AT(0x020F,  4)    L = increment(b, L);
		AT(0x0210,  7)    A = mem_read(b, HL);
		AT(0x0211,  4)    A = add8(b, A, A, 0);
		AT(0x0212,  7)    A = add8(b, A, mem_read(b, HL), 0);
		AT(0x0213,  4)    A = add8(b, A, A, 0);
		AT(0x0214,  4)    A = add8(b, A, A, 0);
		AT(0x0215,  7)    A = add8(b, A, mem_read(b, HL), 0);
		AT(0x0216,  4)    A = increment(b, A);
		AT(0x0217,  7)    mem_write(b, HL, A);
		AT(0x0218, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0221  count down the timed tasks */
void j_0221(Board *b)
{
	switch (PC) {
		AT(0x0221, 10)    HL = TIMED_TASK_LIST;
		AT(0x0224, 13)    A = load_byte(b, CLOCK_LIMIT_CHANGES);
		AT(0x0227,  4)    C = A;
		AT(0x0228,  7)    B = 0x10;
		PC = j_022a_addr; return;
	default: missing_routine(b);
	}
}

/* $022A  test the next timer against this tick's clock limit changes */
void j_022a(Board *b)
{
	switch (PC) {
		AT(0x022A,  7)    A = mem_read(b, HL);
		AT(0x022B,  4)    F = logic_flags(A) | HALF;
		AT(0x022C,  7)    if (relative_branch(b, 0x025D, F & ZERO)) { PC = j_025d_addr; return; }
		AT(0x022E,  7)    A &= 0xC0; F = logic_flags(A) | HALF;
		AT(0x0230,  4)    rotate_left(b, A >> 7);
		AT(0x0231,  4)    rotate_left(b, A >> 7);
		AT(0x0232,  4)    compare(b, C);
		AT(0x0233,  7)    if (relative_branch(b, 0x025D, !(F & CARRY))) { PC = j_025d_addr; return; }
		AT(0x0235, 11)    mem_write(b, HL, decrement(b, mem_read(b, HL)));
		AT(0x0236,  7)    A = mem_read(b, HL);
		AT(0x0237,  7)    A &= 0x3F; F = logic_flags(A) | HALF;
		AT(0x0239,  7)    if (relative_branch(b, 0x025D, !(F & ZERO))) { PC = j_025d_addr; return; }
		AT(0x023B,  7)    mem_write(b, HL, A);
		AT(0x023C, 11)    push(b, BC);
		AT(0x023D, 11)    push(b, HL);
		AT(0x023E,  4)    L = increment(b, L);
		AT(0x023F,  7)    A = mem_read(b, HL);
		AT(0x0240,  4)    L = increment(b, L);
		AT(0x0241,  7)    B = mem_read(b, HL);
		AT(0x0242, 10)    HL = 0x025B;
		AT(0x0245, 11)    push(b, HL);
		AT(0x0246, 11)    push(b, 0x0247); PC = WZ = 0x0020; return; /* 10 handlers */
	default: missing_routine(b);
	}
}

/* $025B  restore the timer walk after a scheduled call */
void j_025b(Board *b)
{
	switch (PC) {
		AT(0x025B, 10)    HL = pop(b);
		AT(0x025C, 10)    BC = pop(b);
		PC = j_025d_addr; return;
	default: missing_routine(b);
	}
}

/* $025D  move to the next three-byte timer */
void j_025d(Board *b)
{
	switch (PC) {
		AT(0x025D,  4)    L = increment(b, L);
		AT(0x025E,  4)    L = increment(b, L);
		AT(0x025F,  4)    L = increment(b, L);
		AT(0x0260,  8)    if (relative_branch(b, 0x022A, --B)) { PC = j_022a_addr; return; }
		AT(0x0262, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0263  timed task 6, erase READY */
void j_0263(Board *b)
{
	switch (PC) {
		AT(0x0263, 11)    if (!invoke_inline(j_0028, 0x0264, 2)) return; /* inline 0x1C, 0x86 */
		AT(0x0266, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0E23  advance the ghost animation every eighth call */
void j_0e23(Board *b)
{
	switch (PC) {
		AT(0x0E23, 10)    HL = FRAME_DIV8_COUNTER;
		AT(0x0E26, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0E27,  7)    A = 0x08;
		AT(0x0E29,  7)    compare(b, mem_read(b, HL));
		AT(0x0E2A,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0E2B, 10)    mem_write(b, HL, 0x00);
		AT(0x0E2D, 13)    A = load_byte(b, GHOST_ANIM_PHASE);
		AT(0x0E30,  7)    A ^= 0x01; F = logic_flags(A);
		AT(0x0E32, 13)    store_byte(b, GHOST_ANIM_PHASE, A);
		AT(0x0E35, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0E36  reverse the ghosts when the orientation timer matches */
void j_0e36(Board *b)
{
	switch (PC) {
		AT(0x0E36, 13)    A = load_byte(b, POWER_PILL_ACTIVE);
		AT(0x0E39,  4)    F = logic_flags(A) | HALF;
		AT(0x0E3A,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0E3B, 13)    A = load_byte(b, GHOST_ORIENT_INDEX);
		AT(0x0E3E,  7)    compare(b, 0x07);
		AT(0x0E40,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0E41,  4)    A = add8(b, A, A, 0);
		AT(0x0E42, 16)    HL = load_pair(b, GHOST_ORIENT_COUNTER_LO);
		AT(0x0E45,  6)    ++HL;
		AT(0x0E46, 16)    store_pair(b, GHOST_ORIENT_COUNTER_LO, HL);
		AT(0x0E49,  4)    E = A;
		AT(0x0E4A,  7)    D = 0x00;
		INDEX(0x0E4C, 14) IX = GHOST_ORIENT_TABLE;
		INDEX(0x0E50, 15) IX = add16(b, IX, DE);
		INDEX(0x0E52, 19) WZ = (uint16_t)(IX + 0); E = mem_read(b, WZ);
		INDEX(0x0E55, 19) WZ = (uint16_t)(IX + 1); D = mem_read(b, WZ);
		AT(0x0E58,  4)    F = logic_flags(A) | HALF;
		EXT(0x0E59, 15)   HL = wide_carry(b, DE, 1);
		AT(0x0E5B,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		EXT(0x0E5C,  8)   A = shift_right(b, A);
		AT(0x0E5E,  4)    A = increment(b, A);
		AT(0x0E5F, 13)    store_byte(b, GHOST_ORIENT_INDEX, A);
		AT(0x0E62, 10)    HL = 0x0101;
		AT(0x0E65, 16)    store_pair(b, RED_REVERSE_FLAG, HL);
		AT(0x0E68, 16)    store_pair(b, BLUE_REVERSE_FLAG, HL);
		AT(0x0E6B, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0E6C  pick the chase siren from the number of dots eaten */
void j_0e6c(Board *b)
{
	switch (PC) {
		AT(0x0E6C, 13)    A = load_byte(b, PAC_DEATH_ANIM);
		AT(0x0E6F,  4)    F = logic_flags(A) | HALF;
		AT(0x0E70,  7)    if (relative_branch(b, 0x0E77, F & ZERO)) goto L0E77;
		AT(0x0E72,  4)    A = 0; F = ZERO | PV;
		AT(0x0E73, 13)    store_byte(b, CH2_E_NUM, A);
		AT(0x0E76, 10)    PC = WZ = pop(b); return;
	L0E77:
		AT(0x0E77, 10)    HL = CH2_E_NUM;
		AT(0x0E7A,  7)    B = 0xE0;
		AT(0x0E7C, 13)    A = load_byte(b, DOTS_EATEN);
		AT(0x0E7F,  7)    compare(b, 0xE4);
		AT(0x0E81,  7)    if (relative_branch(b, 0x0E89, F & CARRY)) goto L0E89;
		AT(0x0E83,  4)    A = B;
		AT(0x0E84,  7)    A &= mem_read(b, HL); F = logic_flags(A) | HALF;
		EXT(0x0E85,  8)   A = A | 0x10;
		AT(0x0E87,  7)    mem_write(b, HL, A);
		AT(0x0E88, 10)    PC = WZ = pop(b); return;
	L0E89:
		AT(0x0E89,  7)    compare(b, 0xD4);
		AT(0x0E8B,  7)    if (relative_branch(b, 0x0E93, F & CARRY)) goto L0E93;
		AT(0x0E8D,  4)    A = B;
		AT(0x0E8E,  7)    A &= mem_read(b, HL); F = logic_flags(A) | HALF;
		EXT(0x0E8F,  8)   A = A | 0x08;
		AT(0x0E91,  7)    mem_write(b, HL, A);
		AT(0x0E92, 10)    PC = WZ = pop(b); return;
	L0E93:
		AT(0x0E93,  7)    compare(b, 0xB4);
		AT(0x0E95,  7)    if (relative_branch(b, 0x0E9D, F & CARRY)) goto L0E9D;
		AT(0x0E97,  4)    A = B;
		AT(0x0E98,  7)    A &= mem_read(b, HL); F = logic_flags(A) | HALF;
		EXT(0x0E99,  8)   A = A | 0x04;
		AT(0x0E9B,  7)    mem_write(b, HL, A);
		AT(0x0E9C, 10)    PC = WZ = pop(b); return;
	L0E9D:
		AT(0x0E9D,  7)    compare(b, 0x74);
		AT(0x0E9F,  7)    if (relative_branch(b, 0x0EA7, F & CARRY)) goto L0EA7;
		AT(0x0EA1,  4)    A = B;
		AT(0x0EA2,  7)    A &= mem_read(b, HL); F = logic_flags(A) | HALF;
		EXT(0x0EA3,  8)   A = A | 0x02;
		AT(0x0EA5,  7)    mem_write(b, HL, A);
		AT(0x0EA6, 10)    PC = WZ = pop(b); return;
	L0EA7:
		AT(0x0EA7,  4)    A = B;
		AT(0x0EA8,  7)    A &= mem_read(b, HL); F = logic_flags(A) | HALF;
		EXT(0x0EA9,  8)   A = A | 0x01;
		AT(0x0EAB,  7)    mem_write(b, HL, A);
		AT(0x0EAC, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
