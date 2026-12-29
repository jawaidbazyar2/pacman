#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $0EAD  advance or release the fruit */
void j_0ead(Board *b)
{
	switch (PC) {
		AT(0x0EAD, 13)    A = load_byte(b, PAC_DEATH_ANIM);
		AT(0x0EB0,  4)    F = logic_flags(A) | HALF;
		AT(0x0EB1,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0EB2, 13)    A = load_byte(b, FRUIT_POINTS);
		AT(0x0EB5,  4)    F = logic_flags(A) | HALF;
		AT(0x0EB6,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0EB7, 13)    A = load_byte(b, DOTS_EATEN);
		AT(0x0EBA,  7)    compare(b, 0x46);
		AT(0x0EBC,  7)    if (relative_branch(b, 0x0ECC, F & ZERO)) goto L0ECC;
		AT(0x0EBE,  7)    compare(b, 0xAA);
		AT(0x0EC0,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0EC1, 13)    A = load_byte(b, FRUIT2_RELEASED);
		AT(0x0EC4,  4)    F = logic_flags(A) | HALF;
		AT(0x0EC5,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0EC6, 10)    HL = FRUIT2_RELEASED;
		AT(0x0EC9, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0ECA, 12)    WZ = 0x0ED5; goto L0ED5;
	L0ECC:
		AT(0x0ECC, 13)    A = load_byte(b, FRUIT1_RELEASED);
		AT(0x0ECF,  4)    F = logic_flags(A) | HALF;
		AT(0x0ED0,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0ED1, 10)    HL = FRUIT1_RELEASED;
		AT(0x0ED4, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
	L0ED5:
		AT(0x0ED5, 10)    HL = 0x8094;
		AT(0x0ED8, 16)    store_pair(b, FRUIT_POS_LO, HL);
		AT(0x0EDB, 10)    HL = FRUIT_TABLE;
		AT(0x0EDE, 13)    A = load_byte(b, LEVEL_NUMBER);
		AT(0x0EE1,  7)    compare(b, 0x14);
		AT(0x0EE3,  7)    if (relative_branch(b, 0x0EE7, F & CARRY)) goto L0EE7;
		AT(0x0EE5,  7)    A = 0x14;
	L0EE7:
		AT(0x0EE7,  4)    B = A;
		AT(0x0EE8,  4)    A = add8(b, A, A, 0);
		AT(0x0EE9,  4)    A = add8(b, A, B, 0);
		AT(0x0EEA, 11)    if (!invoke(j_0010, 0x0EEB)) return;
		AT(0x0EEB, 13)    store_byte(b, SPR_FRUIT_CODE, A);
		AT(0x0EEE,  6)    ++HL;
		AT(0x0EEF,  7)    A = mem_read(b, HL);
		AT(0x0EF0, 13)    store_byte(b, SPR_FRUIT_COLOR, A);
		AT(0x0EF3,  6)    ++HL;
		AT(0x0EF4,  7)    A = mem_read(b, HL);
		AT(0x0EF5, 13)    store_byte(b, FRUIT_POINTS, A);
		AT(0x0EF8, 11)    if (!invoke_inline(j_0030, 0x0EF9, 3)) return; /* inline 0x8A, 0x04, 0x00 */
		AT(0x0EFC, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1000  clear the fruit position and value */
void j_1000(Board *b)
{
	switch (PC) {
		AT(0x1000,  4)    A = 0; F = ZERO | PV;
		AT(0x1001, 13)    store_byte(b, FRUIT_POINTS, A);
		PC = j_1004_addr; return;
	default: missing_routine(b);
	}
}

/* $1004  clear the fruit position */
void j_1004(Board *b)
{
	switch (PC) {
		AT(0x1004, 10)    HL = 0x0000;
		AT(0x1007, 16)    store_pair(b, FRUIT_POS_LO, HL);
		AT(0x100A, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $100B  timed task 5 */
void j_100b(Board *b)
{
	switch (PC) {
		AT(0x100B, 11)    if (!invoke_inline(j_0028, 0x100C, 2)) return; /* inline 0x1C, 0x9B */
		AT(0x100E, 13)    A = load_byte(b, GAME_MODE);
		AT(0x1011,  4)    A = decrement(b, A);
		AT(0x1012,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1013, 11)    if (!invoke_inline(j_0028, 0x1014, 2)) return; /* inline 0x1C, 0xA2 */
		AT(0x1016, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
