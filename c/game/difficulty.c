#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $070E  load this board's difficulty row */
void j_070e(Board *b)
{
	switch (PC) {
		AT(0x070E,  4)    A = B;
		AT(0x070F,  4)    F = logic_flags(A) | HALF;
		AT(0x0710,  7)    if (relative_branch(b, 0x0716, !(F & ZERO))) goto L0716;
		AT(0x0712, 16)    HL = load_pair(b, DIFFICULTY_PTR_LO);
		AT(0x0715,  7)    A = mem_read(b, HL);
	L0716:
		INDEX(0x0716, 14) IX = DIFFICULTY_ROWS;
		AT(0x071A,  4)    B = A;
		AT(0x071B,  4)    A = add8(b, A, A, 0);
		AT(0x071C,  4)    A = add8(b, A, A, 0);
		AT(0x071D,  4)    A = add8(b, A, B, 0);
		AT(0x071E,  4)    A = add8(b, A, B, 0);
		AT(0x071F,  4)    E = A;
		AT(0x0720,  7)    D = 0x00;
		INDEX(0x0722, 15) IX = add16(b, IX, DE);
		INDEX(0x0724, 19) WZ = (uint16_t)(IX + 0); A = mem_read(b, WZ);
		AT(0x0727,  4)    A = add8(b, A, A, 0);
		AT(0x0728,  4)    B = A;
		AT(0x0729,  4)    A = add8(b, A, A, 0);
		AT(0x072A,  4)    A = add8(b, A, A, 0);
		AT(0x072B,  4)    C = A;
		AT(0x072C,  4)    A = add8(b, A, A, 0);
		AT(0x072D,  4)    A = add8(b, A, A, 0);
		AT(0x072E,  4)    A = add8(b, A, C, 0);
		AT(0x072F,  4)    A = add8(b, A, B, 0);
		AT(0x0730,  4)    E = A;
		AT(0x0731,  7)    D = 0x00;
		AT(0x0733, 10)    HL = 0x330F;
		AT(0x0736, 11)    HL = add16(b, HL, DE);
		AT(0x0737, 17)    if (!invoke(j_0814, 0x073A)) return;
		INDEX(0x073A, 19) WZ = (uint16_t)(IX + 1); A = mem_read(b, WZ);
		AT(0x073D, 13)    store_byte(b, 0x4DB0, A);
		INDEX(0x0740, 19) WZ = (uint16_t)(IX + 2); A = mem_read(b, WZ);
		AT(0x0743,  4)    B = A;
		AT(0x0744,  4)    A = add8(b, A, A, 0);
		AT(0x0745,  4)    A = add8(b, A, B, 0);
		AT(0x0746,  4)    E = A;
		AT(0x0747,  7)    D = 0x00;
		AT(0x0749, 10)    HL = 0x0843;
		AT(0x074C, 11)    HL = add16(b, HL, DE);
		AT(0x074D, 17)    if (!invoke(j_083a, 0x0750)) return;
		INDEX(0x0750, 19) WZ = (uint16_t)(IX + 3); A = mem_read(b, WZ);
		AT(0x0753,  4)    A = add8(b, A, A, 0);
		AT(0x0754,  4)    E = A;
		AT(0x0755,  7)    D = 0x00;
		INDEX(0x0757, 14) IY = 0x084F;
		INDEX(0x075B, 15) IY = add16(b, IY, DE);
		INDEX(0x075D, 19) WZ = (uint16_t)(IY + 0); L = mem_read(b, WZ);
		INDEX(0x0760, 19) WZ = (uint16_t)(IY + 1); H = mem_read(b, WZ);
		AT(0x0763, 16)    store_pair(b, ELROY1_PILL_THRESHOLD, HL);
		INDEX(0x0766, 19) WZ = (uint16_t)(IX + 4); A = mem_read(b, WZ);
		AT(0x0769,  4)    A = add8(b, A, A, 0);
		AT(0x076A,  4)    E = A;
		AT(0x076B,  7)    D = 0x00;
		INDEX(0x076D, 14) IY = 0x0861;
		INDEX(0x0771, 15) IY = add16(b, IY, DE);
		INDEX(0x0773, 19) WZ = (uint16_t)(IY + 0); L = mem_read(b, WZ);
		INDEX(0x0776, 19) WZ = (uint16_t)(IY + 1); H = mem_read(b, WZ);
		AT(0x0779, 16)    store_pair(b, FRIGHTENED_TIME_LO, HL);
		INDEX(0x077C, 19) WZ = (uint16_t)(IX + 5); A = mem_read(b, WZ);
		AT(0x077F,  4)    A = add8(b, A, A, 0);
		AT(0x0780,  4)    E = A;
		AT(0x0781,  7)    D = 0x00;
		INDEX(0x0783, 14) IY = 0x0873;
		INDEX(0x0787, 15) IY = add16(b, IY, DE);
		INDEX(0x0789, 19) WZ = (uint16_t)(IY + 0); L = mem_read(b, WZ);
		INDEX(0x078C, 19) WZ = (uint16_t)(IY + 1); H = mem_read(b, WZ);
		AT(0x078F, 16)    store_pair(b, GHOST_LEAVE_HOME_UNITS_LO, HL);
		AT(0x0792, 17)    if (!invoke(j_2bea, 0x0795)) return;
		AT(0x0795, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0814  copy the speed-pattern rows into work RAM */
void j_0814(Board *b)
{
	switch (PC) {
		AT(0x0814, 10)    DE = SPEED_PAT_PAC_NORMAL;
		AT(0x0817, 10)    BC = 0x001C;
		do {
			EXT(0x081A, 16)
		} while (transfer(b, 0x081A, 1));
		AT(0x081C, 10)    BC = 0x000C;
		AT(0x081F,  4)    F = logic_flags(A) | HALF;
		EXT(0x0820, 15)   HL = wide_carry(b, BC, 1);
		do {
			EXT(0x0822, 16)
		} while (transfer(b, 0x0822, 1));
		AT(0x0824, 10)    BC = 0x000C;
		AT(0x0827,  4)    F = logic_flags(A) | HALF;
		EXT(0x0828, 15)   HL = wide_carry(b, BC, 1);
		do {
			EXT(0x082A, 16)
		} while (transfer(b, 0x082A, 1));
		AT(0x082C, 10)    BC = 0x000C;
		AT(0x082F,  4)    F = logic_flags(A) | HALF;
		EXT(0x0830, 15)   HL = wide_carry(b, BC, 1);
		do {
			EXT(0x0832, 16)
		} while (transfer(b, 0x0832, 1));
		AT(0x0834, 10)    BC = 0x000E;
		do {
			EXT(0x0837, 16)
		} while (transfer(b, 0x0837, 1));
		AT(0x0839, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $083A  copy three difficulty bytes to the ghost leave-home limits */
void j_083a(Board *b)
{
	switch (PC) {
		AT(0x083A, 10)    DE = PINK_EXIT_LIMIT;
		AT(0x083D, 10)    BC = 0x0003;
		do {
			EXT(0x0840, 16)
		} while (transfer(b, 0x0840, 1));
		AT(0x0842, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
