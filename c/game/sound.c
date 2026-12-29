#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $2CC1  update the three sound sequence channels */
void j_2cc1(Board *b)
{
	switch (PC) {
		AT(0x2CC1, 10)    HL = 0x3BC8;
		INDEX(0x2CC4, 14) IX = CH1_W_NUM;
		INDEX(0x2CC8, 14) IY = CH1_FREQ0;
		AT(0x2CCC, 17)    if (!invoke(j_2d44, 0x2CCF)) return;
		AT(0x2CCF,  4)    B = A;
		AT(0x2CD0, 13)    A = load_byte(b, CH1_W_NUM);
		AT(0x2CD3,  4)    F = logic_flags(A) | HALF;
		AT(0x2CD4,  7)    if (relative_branch(b, 0x2CDA, F & ZERO)) goto L2CDA;
		AT(0x2CD6,  4)    A = B;
		AT(0x2CD7, 13)    store_byte(b, CH1_VOL, A);
	L2CDA:
		AT(0x2CDA, 10)    HL = 0x3BCC;
		INDEX(0x2CDD, 14) IX = CH2_W_NUM;
		INDEX(0x2CE1, 14) IY = CH2_FREQ1;
		AT(0x2CE5, 17)    if (!invoke(j_2d44, 0x2CE8)) return;
		AT(0x2CE8,  4)    B = A;
		AT(0x2CE9, 13)    A = load_byte(b, CH2_W_NUM);
		AT(0x2CEC,  4)    F = logic_flags(A) | HALF;
		AT(0x2CED,  7)    if (relative_branch(b, 0x2CF3, F & ZERO)) goto L2CF3;
		AT(0x2CEF,  4)    A = B;
		AT(0x2CF0, 13)    store_byte(b, CH2_VOL, A);
	L2CF3:
		AT(0x2CF3, 10)    HL = 0x3BD0;
		INDEX(0x2CF6, 14) IX = CH3_W_NUM;
		INDEX(0x2CFA, 14) IY = CH3_FREQ1;
		AT(0x2CFE, 17)    if (!invoke(j_2d44, 0x2D01)) return;
		AT(0x2D01,  4)    B = A;
		AT(0x2D02, 13)    A = load_byte(b, CH3_W_NUM);
		AT(0x2D05,  4)    F = logic_flags(A) | HALF;
		AT(0x2D06,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x2D07,  4)    A = B;
		AT(0x2D08, 13)    store_byte(b, CH3_VOL, A);
		AT(0x2D0B, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2D0C  effects for all three voices */
void j_2d0c(Board *b)
{
	switch (PC) {
		AT(0x2D0C, 10)    HL = 0x3B30;
		INDEX(0x2D0F, 14) IX = CH1_E_NUM;
		INDEX(0x2D13, 14) IY = CH1_FREQ0;
		AT(0x2D17, 17)    if (!invoke(j_2dee, 0x2D1A)) return;
		AT(0x2D1A, 13)    store_byte(b, CH1_VOL, A);
		AT(0x2D1D, 10)    HL = 0x3B40;
		INDEX(0x2D20, 14) IX = CH2_E_NUM;
		INDEX(0x2D24, 14) IY = CH2_FREQ1;
		AT(0x2D28, 17)    if (!invoke(j_2dee, 0x2D2B)) return;
		AT(0x2D2B, 13)    store_byte(b, CH2_VOL, A);
		AT(0x2D2E, 10)    HL = 0x3B80;
		INDEX(0x2D31, 14) IX = CH3_E_NUM;
		INDEX(0x2D35, 14) IY = CH3_FREQ1;
		AT(0x2D39, 17)    if (!invoke(j_2dee, 0x2D3C)) return;
		AT(0x2D3C, 13)    store_byte(b, CH3_VOL, A);
		AT(0x2D3F,  4)    A = 0; F = ZERO | PV;
		AT(0x2D40, 13)    store_byte(b, CH1_FREQ4, A);
		AT(0x2D43, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2D44  one wave channel */
void j_2d44(Board *b)
{
	switch (PC) {
		INDEX(0x2D44, 19) WZ = (uint16_t)(IX + 0); A = mem_read(b, WZ);
		AT(0x2D47,  4)    F = logic_flags(A) | HALF;
		AT(0x2D48, 10)    WZ = 0x2DF4; if (F & ZERO) { PC = j_2df4_addr; return; }
		AT(0x2D4B,  4)    C = A;
		AT(0x2D4C,  7)    B = 0x08;
		AT(0x2D4E,  7)    E = 0x80;
		do {
			AT(0x2D50,  4)    A = E;
			AT(0x2D51,  4)    A &= C; F = logic_flags(A) | HALF;
			AT(0x2D52,  7)    if (relative_branch(b, 0x2D59, !(F & ZERO))) goto L2D59;
			EXT(0x2D54,  8)   E = shift_right(b, E);
			AT(0x2D56,  8)    relative_branch(b, 0x2D50, --B);
		} while (B);
		AT(0x2D58, 10)    PC = WZ = pop(b); return;
	L2D59:
		INDEX(0x2D59, 19) WZ = (uint16_t)(IX + 2); A = mem_read(b, WZ);
		AT(0x2D5C,  4)    A &= E; F = logic_flags(A) | HALF;
		AT(0x2D5D,  7)    if (relative_branch(b, 0x2D66, !(F & ZERO))) goto L2D66;
		INDEX(0x2D5F, 19) WZ = (uint16_t)(IX + 2); mem_write(b, WZ, E);
		AT(0x2D62,  4)    B = decrement(b, B);
		AT(0x2D63, 11)    if (!invoke(j_0018, 0x2D64)) return;
		AT(0x2D64, 12)    WZ = 0x2D72; PC = j_2d72_addr; return;
	L2D66:
		INDEX(0x2D66, 23) WZ = (uint16_t)(IX + 12); mem_write(b, WZ, decrement(b, mem_read(b, WZ)));
		AT(0x2D69, 10)    WZ = 0x2DD7; if (!(F & ZERO)) { PC = j_2dd7_addr; return; }
		PC = j_2d6c_addr; return;
	default: missing_routine(b);
	}
}

/* $2D6C  fetch the next sequence pointer */
void j_2d6c(Board *b)
{
	switch (PC) {
		INDEX(0x2D6C, 19) WZ = (uint16_t)(IX + 6); L = mem_read(b, WZ);
		INDEX(0x2D6F, 19) WZ = (uint16_t)(IX + 7); H = mem_read(b, WZ);
		PC = j_2d72_addr; return;
	default: missing_routine(b);
	}
}

/* $2D72  read a sequence byte and dispatch control codes */
void j_2d72(Board *b)
{
	switch (PC) {
		AT(0x2D72,  7)    A = mem_read(b, HL);
		AT(0x2D73,  6)    ++HL;
		INDEX(0x2D74, 19) WZ = (uint16_t)(IX + 6); mem_write(b, WZ, L);
		INDEX(0x2D77, 19) WZ = (uint16_t)(IX + 7); mem_write(b, WZ, H);
		AT(0x2D7A,  7)    compare(b, 0xF0);
		AT(0x2D7C,  7)    if (relative_branch(b, 0x2DA5, F & CARRY)) { PC = j_2da5_addr; return; }
		AT(0x2D7E, 10)    HL = 0x2D6C;
		AT(0x2D81, 11)    push(b, HL);
		AT(0x2D82,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		AT(0x2D84, 11)    push(b, 0x2D85); PC = WZ = 0x0020; return; /* 16 handlers */
	default: missing_routine(b);
	}
}

/* $2DA5  update note duration and frequency */
void j_2da5(Board *b)
{
	switch (PC) {
		AT(0x2DA5,  4)    B = A;
		AT(0x2DA6,  7)    A &= 0x1F; F = logic_flags(A) | HALF;
		AT(0x2DA8,  7)    if (relative_branch(b, 0x2DAD, F & ZERO)) goto L2DAD;
		INDEX(0x2DAA, 19) WZ = (uint16_t)(IX + 13); mem_write(b, WZ, B);
	L2DAD:
		INDEX(0x2DAD, 19) WZ = (uint16_t)(IX + 9); C = mem_read(b, WZ);
		INDEX(0x2DB0, 19) WZ = (uint16_t)(IX + 11); A = mem_read(b, WZ);
		AT(0x2DB3,  7)    A &= 0x08; F = logic_flags(A) | HALF;
		AT(0x2DB5,  7)    if (relative_branch(b, 0x2DB9, F & ZERO)) goto L2DB9;
		AT(0x2DB7,  7)    C = 0x00;
	L2DB9:
		INDEX(0x2DB9, 19) WZ = (uint16_t)(IX + 15); mem_write(b, WZ, C);
		AT(0x2DBC,  4)    A = B;
		AT(0x2DBD,  4)    rotate_left(b, A >> 7);
		AT(0x2DBE,  4)    rotate_left(b, A >> 7);
		AT(0x2DBF,  4)    rotate_left(b, A >> 7);
		AT(0x2DC0,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x2DC2, 10)    HL = 0x3BB0;
		AT(0x2DC5, 11)    if (!invoke(j_0010, 0x2DC6)) return;
		INDEX(0x2DC6, 19) WZ = (uint16_t)(IX + 12); mem_write(b, WZ, A);
		AT(0x2DC9,  4)    A = B;
		AT(0x2DCA,  7)    A &= 0x1F; F = logic_flags(A) | HALF;
		AT(0x2DCC,  7)    if (relative_branch(b, 0x2DD7, F & ZERO)) { PC = j_2dd7_addr; return; }
		AT(0x2DCE,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		AT(0x2DD0, 10)    HL = 0x3BB8;
		AT(0x2DD3, 11)    if (!invoke(j_0010, 0x2DD4)) return;
		INDEX(0x2DD4, 19) WZ = (uint16_t)(IX + 14); mem_write(b, WZ, A);
		PC = j_2dd7_addr; return;
	default: missing_routine(b);
	}
}

/* $2DD7  scale the wave's base frequency and return the volume in A */
void j_2dd7(Board *b)
{
	switch (PC) {
		INDEX(0x2DD7, 19) WZ = (uint16_t)(IX + 14); L = mem_read(b, WZ);
		AT(0x2DDA,  7)    H = 0x00;
		INDEX(0x2DDC, 19) WZ = (uint16_t)(IX + 13); A = mem_read(b, WZ);
		AT(0x2DDF,  7)    A &= 0x10; F = logic_flags(A) | HALF;
		AT(0x2DE1,  7)    if (relative_branch(b, 0x2DE5, F & ZERO)) goto L2DE5;
		AT(0x2DE3,  7)    A = 0x01;
	L2DE5:
		INDEX(0x2DE5, 19) WZ = (uint16_t)(IX + 4); A = add8(b, A, mem_read(b, WZ), 0);
		AT(0x2DE8, 10)    WZ = 0x2EE8; if (F & ZERO) { PC = j_2ee8_addr; return; }
		AT(0x2DEB, 10)    WZ = 0x2EE4; PC = j_2ee4_addr; return;
	default: missing_routine(b);
	}
}

/* $2DEE  one effect channel */
void j_2dee(Board *b)
{
	switch (PC) {
		INDEX(0x2DEE, 19) WZ = (uint16_t)(IX + 0); A = mem_read(b, WZ);
		AT(0x2DF1,  4)    F = logic_flags(A) | HALF;
		AT(0x2DF2,  7)    if (relative_branch(b, 0x2E1B, !(F & ZERO))) { PC = j_2e1b_addr; return; }
		PC = j_2df4_addr; return;
	default: missing_routine(b);
	}
}

/* $2DF4  silence the voice when its current bit is set */
void j_2df4(Board *b)
{
	switch (PC) {
		INDEX(0x2DF4, 19) WZ = (uint16_t)(IX + 2); A = mem_read(b, WZ);
		AT(0x2DF7,  4)    F = logic_flags(A) | HALF;
		AT(0x2DF8,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		INDEX(0x2DF9, 19) WZ = (uint16_t)(IX + 2); mem_write(b, WZ, 0x00);
		INDEX(0x2DFD, 19) WZ = (uint16_t)(IX + 13); mem_write(b, WZ, 0x00);
		INDEX(0x2E01, 19) WZ = (uint16_t)(IX + 14); mem_write(b, WZ, 0x00);
		INDEX(0x2E05, 19) WZ = (uint16_t)(IX + 15); mem_write(b, WZ, 0x00);
		INDEX(0x2E09, 19) WZ = (uint16_t)(IY + 0); mem_write(b, WZ, 0x00);
		INDEX(0x2E0D, 19) WZ = (uint16_t)(IY + 1); mem_write(b, WZ, 0x00);
		INDEX(0x2E11, 19) WZ = (uint16_t)(IY + 2); mem_write(b, WZ, 0x00);
		INDEX(0x2E15, 19) WZ = (uint16_t)(IY + 3); mem_write(b, WZ, 0x00);
		AT(0x2E19,  4)    A = 0; F = ZERO | PV;
		AT(0x2E1A, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2E1B  advance an active sound effect */
void j_2e1b(Board *b)
{
	switch (PC) {
		AT(0x2E1B,  4)    C = A;
		AT(0x2E1C,  7)    B = 0x08;
		AT(0x2E1E,  7)    E = 0x80;
		do {
			AT(0x2E20,  4)    A = E;
			AT(0x2E21,  4)    A &= C; F = logic_flags(A) | HALF;
			AT(0x2E22,  7)    if (relative_branch(b, 0x2E29, !(F & ZERO))) goto L2E29;
			EXT(0x2E24,  8)   E = shift_right(b, E);
			AT(0x2E26,  8)    relative_branch(b, 0x2E20, --B);
		} while (B);
		AT(0x2E28, 10)    PC = WZ = pop(b); return;
	L2E29:
		INDEX(0x2E29, 19) WZ = (uint16_t)(IX + 2); A = mem_read(b, WZ);
		AT(0x2E2C,  4)    A &= E; F = logic_flags(A) | HALF;
		AT(0x2E2D,  7)    if (relative_branch(b, 0x2E6E, !(F & ZERO))) goto L2E6E;
		INDEX(0x2E2F, 19) WZ = (uint16_t)(IX + 2); mem_write(b, WZ, E);
		AT(0x2E32,  4)    B = decrement(b, B);
		AT(0x2E33,  4)    A = B;
		AT(0x2E34,  4)    rotate_left(b, A >> 7);
		AT(0x2E35,  4)    rotate_left(b, A >> 7);
		AT(0x2E36,  4)    rotate_left(b, A >> 7);
		AT(0x2E37,  4)    C = A;
		AT(0x2E38,  7)    B = 0x00;
		AT(0x2E3A, 11)    push(b, HL);
		AT(0x2E3B, 11)    HL = add16(b, HL, BC);
		INDEX(0x2E3C, 15) push(b, IX);
		AT(0x2E3E, 10)    DE = pop(b);
		AT(0x2E3F,  6)    ++DE;
		AT(0x2E40,  6)    ++DE;
		AT(0x2E41,  6)    ++DE;
		AT(0x2E42, 10)    BC = 0x0008;
		do {
			EXT(0x2E45, 16)
		} while (transfer(b, 0x2E45, 1));
		AT(0x2E47, 10)    HL = pop(b);
		INDEX(0x2E48, 19) WZ = (uint16_t)(IX + 6); A = mem_read(b, WZ);
		AT(0x2E4B,  7)    A &= 0x7F; F = logic_flags(A) | HALF;
		INDEX(0x2E4D, 19) WZ = (uint16_t)(IX + 12); mem_write(b, WZ, A);
		INDEX(0x2E50, 19) WZ = (uint16_t)(IX + 4); A = mem_read(b, WZ);
		INDEX(0x2E53, 19) WZ = (uint16_t)(IX + 14); mem_write(b, WZ, A);
		INDEX(0x2E56, 19) WZ = (uint16_t)(IX + 9); A = mem_read(b, WZ);
		AT(0x2E59,  4)    B = A;
		AT(0x2E5A,  4)    rotate_right(b, A & 1);
		AT(0x2E5B,  4)    rotate_right(b, A & 1);
		AT(0x2E5C,  4)    rotate_right(b, A & 1);
		AT(0x2E5D,  4)    rotate_right(b, A & 1);
		AT(0x2E5E,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		INDEX(0x2E60, 19) WZ = (uint16_t)(IX + 11); mem_write(b, WZ, A);
		AT(0x2E63,  7)    A &= 0x08; F = logic_flags(A) | HALF;
		AT(0x2E65,  7)    if (relative_branch(b, 0x2E6E, !(F & ZERO))) goto L2E6E;
		INDEX(0x2E67, 19) WZ = (uint16_t)(IX + 15); mem_write(b, WZ, B);
		INDEX(0x2E6A, 19) WZ = (uint16_t)(IX + 13); mem_write(b, WZ, 0x00);
	L2E6E:
		INDEX(0x2E6E, 23) WZ = (uint16_t)(IX + 12); mem_write(b, WZ, decrement(b, mem_read(b, WZ)));
		AT(0x2E71,  7)    if (relative_branch(b, 0x2ECD, !(F & ZERO))) goto L2ECD;
		INDEX(0x2E73, 19) WZ = (uint16_t)(IX + 8); A = mem_read(b, WZ);
		AT(0x2E76,  4)    F = logic_flags(A) | HALF;
		AT(0x2E77,  7)    if (relative_branch(b, 0x2E89, F & ZERO)) goto L2E89;
		INDEX(0x2E79, 23) WZ = (uint16_t)(IX + 8); mem_write(b, WZ, decrement(b, mem_read(b, WZ)));
		AT(0x2E7C,  7)    if (relative_branch(b, 0x2E89, !(F & ZERO))) goto L2E89;
		AT(0x2E7E,  4)    A = E;
		AT(0x2E7F,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		INDEX(0x2E80, 19) WZ = (uint16_t)(IX + 0); A &= mem_read(b, WZ); F = logic_flags(A) | HALF;
		INDEX(0x2E83, 19) WZ = (uint16_t)(IX + 0); mem_write(b, WZ, A);
		AT(0x2E86, 10)    WZ = 0x2DEE; PC = j_2dee_addr; return;
	L2E89:
		INDEX(0x2E89, 19) WZ = (uint16_t)(IX + 6); A = mem_read(b, WZ);
		AT(0x2E8C,  7)    A &= 0x7F; F = logic_flags(A) | HALF;
		INDEX(0x2E8E, 19) WZ = (uint16_t)(IX + 12); mem_write(b, WZ, A);
		INDEX(0x2E91, 20) WZ = (uint16_t)(IX + 6); test_bit(b, mem_read(b, WZ), 0x80, (uint8_t)(WZ >> 8));
		AT(0x2E95,  7)    if (relative_branch(b, 0x2EAD, F & ZERO)) goto L2EAD;
		INDEX(0x2E97, 19) WZ = (uint16_t)(IX + 5); A = mem_read(b, WZ);
		EXT(0x2E9A,  8)   A = sub8(b, 0, A, 0);
		INDEX(0x2E9C, 19) WZ = (uint16_t)(IX + 5); mem_write(b, WZ, A);
		INDEX(0x2E9F, 20) WZ = (uint16_t)(IX + 13); test_bit(b, mem_read(b, WZ), 0x01, (uint8_t)(WZ >> 8));
		INDEX(0x2EA3, 23) WZ = (uint16_t)(IX + 13); mem_write(b, WZ, mem_read(b, WZ) | 0x01);
		AT(0x2EA7,  7)    if (relative_branch(b, 0x2ECD, F & ZERO)) goto L2ECD;
		INDEX(0x2EA9, 23) WZ = (uint16_t)(IX + 13); mem_write(b, WZ, mem_read(b, WZ) & 0xFE);
	L2EAD:
		INDEX(0x2EAD, 19) WZ = (uint16_t)(IX + 4); A = mem_read(b, WZ);
		INDEX(0x2EB0, 19) WZ = (uint16_t)(IX + 7); A = add8(b, A, mem_read(b, WZ), 0);
		INDEX(0x2EB3, 19) WZ = (uint16_t)(IX + 4); mem_write(b, WZ, A);
		INDEX(0x2EB6, 19) WZ = (uint16_t)(IX + 14); mem_write(b, WZ, A);
		INDEX(0x2EB9, 19) WZ = (uint16_t)(IX + 9); A = mem_read(b, WZ);
		INDEX(0x2EBC, 19) WZ = (uint16_t)(IX + 10); A = add8(b, A, mem_read(b, WZ), 0);
		INDEX(0x2EBF, 19) WZ = (uint16_t)(IX + 9); mem_write(b, WZ, A);
		AT(0x2EC2,  4)    B = A;
		INDEX(0x2EC3, 19) WZ = (uint16_t)(IX + 11); A = mem_read(b, WZ);
		AT(0x2EC6,  7)    A &= 0x08; F = logic_flags(A) | HALF;
		AT(0x2EC8,  7)    if (relative_branch(b, 0x2ECD, !(F & ZERO))) goto L2ECD;
		INDEX(0x2ECA, 19) WZ = (uint16_t)(IX + 15); mem_write(b, WZ, B);
	L2ECD:
		INDEX(0x2ECD, 19) WZ = (uint16_t)(IX + 14); A = mem_read(b, WZ);
		INDEX(0x2ED0, 19) WZ = (uint16_t)(IX + 5); A = add8(b, A, mem_read(b, WZ), 0);
		INDEX(0x2ED3, 19) WZ = (uint16_t)(IX + 14); mem_write(b, WZ, A);
		AT(0x2ED6,  4)    L = A;
		AT(0x2ED7,  7)    H = 0x00;
		INDEX(0x2ED9, 19) WZ = (uint16_t)(IX + 3); A = mem_read(b, WZ);
		AT(0x2EDC,  7)    A &= 0x70; F = logic_flags(A) | HALF;
		AT(0x2EDE,  7)    if (relative_branch(b, 0x2EE8, F & ZERO)) { PC = j_2ee8_addr; return; }
		AT(0x2EE0,  4)    rotate_right(b, A & 1);
		AT(0x2EE1,  4)    rotate_right(b, A & 1);
		AT(0x2EE2,  4)    rotate_right(b, A & 1);
		AT(0x2EE3,  4)    rotate_right(b, A & 1);
		PC = j_2ee4_addr; return;
	default: missing_routine(b);
	}
}

/* $2EE4  scale the effect frequency */
void j_2ee4(Board *b)
{
	switch (PC) {
		AT(0x2EE4,  4)    B = A;
		do {
			AT(0x2EE5, 11)    HL = add16(b, HL, HL);
			AT(0x2EE6,  8)    relative_branch(b, 0x2EE5, --B);
		} while (B);
		PC = j_2ee8_addr; return;
	default: missing_routine(b);
	}
}

/* $2EE8  unpack the frequency into four voice registers and choose an envelope */
void j_2ee8(Board *b)
{
	switch (PC) {
		INDEX(0x2EE8, 19) WZ = (uint16_t)(IY + 0); mem_write(b, WZ, L);
		AT(0x2EEB,  4)    A = L;
		AT(0x2EEC,  4)    rotate_right(b, A & 1);
		AT(0x2EED,  4)    rotate_right(b, A & 1);
		AT(0x2EEE,  4)    rotate_right(b, A & 1);
		AT(0x2EEF,  4)    rotate_right(b, A & 1);
		INDEX(0x2EF0, 19) WZ = (uint16_t)(IY + 1); mem_write(b, WZ, A);
		INDEX(0x2EF3, 19) WZ = (uint16_t)(IY + 2); mem_write(b, WZ, H);
		AT(0x2EF6,  4)    A = H;
		AT(0x2EF7,  4)    rotate_right(b, A & 1);
		AT(0x2EF8,  4)    rotate_right(b, A & 1);
		AT(0x2EF9,  4)    rotate_right(b, A & 1);
		AT(0x2EFA,  4)    rotate_right(b, A & 1);
		INDEX(0x2EFB, 19) WZ = (uint16_t)(IY + 3); mem_write(b, WZ, A);
		INDEX(0x2EFE, 19) WZ = (uint16_t)(IX + 11); A = mem_read(b, WZ);
		AT(0x2F01, 11)    push(b, 0x2F02); PC = WZ = 0x0020; return; /* 16 handlers */
	default: missing_routine(b);
	}
}

/* $2F22  read the voice volume */
void j_2f22(Board *b)
{
	switch (PC) {
		INDEX(0x2F22, 19) WZ = (uint16_t)(IX + 15); A = mem_read(b, WZ);
		AT(0x2F25, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F26  decay every frame */
void j_2f26(Board *b)
{
	switch (PC) {
		INDEX(0x2F26, 19) WZ = (uint16_t)(IX + 15); A = mem_read(b, WZ);
		AT(0x2F29, 12)    WZ = 0x2F34; PC = j_2f34_addr; return;
	default: missing_routine(b);
	}
}

/* $2F2B  decay every other frame */
void j_2f2b(Board *b)
{
	switch (PC) {
		AT(0x2F2B, 13)    A = load_byte(b, SOUND_COUNTER);
		AT(0x2F2E,  7)    A &= 0x01; F = logic_flags(A) | HALF;
		PC = j_2f30_addr; return;
	default: missing_routine(b);
	}
}

/* $2F30  check the selected envelope interval */
void j_2f30(Board *b)
{
	switch (PC) {
		INDEX(0x2F30, 19) WZ = (uint16_t)(IX + 15); A = mem_read(b, WZ);
		AT(0x2F33,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		PC = j_2f34_addr; return;
	default: missing_routine(b);
	}
}

/* $2F34  decrease volume until zero */
void j_2f34(Board *b)
{
	switch (PC) {
		AT(0x2F34,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		AT(0x2F36,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x2F37,  4)    A = decrement(b, A);
		INDEX(0x2F38, 19) WZ = (uint16_t)(IX + 15); mem_write(b, WZ, A);
		AT(0x2F3B, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F3C  decay every four frames */
void j_2f3c(Board *b)
{
	switch (PC) {
		AT(0x2F3C, 13)    A = load_byte(b, SOUND_COUNTER);
		AT(0x2F3F,  7)    A &= 0x03; F = logic_flags(A) | HALF;
		AT(0x2F41, 12)    WZ = 0x2F30; PC = j_2f30_addr; return;
	default: missing_routine(b);
	}
}

/* $2F43  decay every eight frames */
void j_2f43(Board *b)
{
	switch (PC) {
		AT(0x2F43, 13)    A = load_byte(b, SOUND_COUNTER);
		AT(0x2F46,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x2F48, 12)    WZ = 0x2F30; PC = j_2f30_addr; return;
	default: missing_routine(b);
	}
}

/* $2F4A  volume envelope state 5 */
void j_2f4a(Board *b)
{
	switch (PC) {
		AT(0x2F4A, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F4B  volume envelope state 6 */
void j_2f4b(Board *b)
{
	switch (PC) {
		AT(0x2F4B, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F4C  volume envelope state 7 */
void j_2f4c(Board *b)
{
	switch (PC) {
		AT(0x2F4C, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F4D  volume envelope state 8 */
void j_2f4d(Board *b)
{
	switch (PC) {
		AT(0x2F4D, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F4E  volume envelope state 9 */
void j_2f4e(Board *b)
{
	switch (PC) {
		AT(0x2F4E, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F4F  volume envelope state 10 */
void j_2f4f(Board *b)
{
	switch (PC) {
		AT(0x2F4F, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F50  volume envelope state 11 */
void j_2f50(Board *b)
{
	switch (PC) {
		AT(0x2F50, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F51  volume envelope state 12 */
void j_2f51(Board *b)
{
	switch (PC) {
		AT(0x2F51, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F52  volume envelope state 13 */
void j_2f52(Board *b)
{
	switch (PC) {
		AT(0x2F52, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F53  volume envelope state 14 */
void j_2f53(Board *b)
{
	switch (PC) {
		AT(0x2F53, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F54  volume envelope state 15 */
void j_2f54(Board *b)
{
	switch (PC) {
		AT(0x2F54, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F55  redirect the sequence pointer */
void j_2f55(Board *b)
{
	switch (PC) {
		INDEX(0x2F55, 19) WZ = (uint16_t)(IX + 6); L = mem_read(b, WZ);
		INDEX(0x2F58, 19) WZ = (uint16_t)(IX + 7); H = mem_read(b, WZ);
		AT(0x2F5B,  7)    A = mem_read(b, HL);
		INDEX(0x2F5C, 19) WZ = (uint16_t)(IX + 6); mem_write(b, WZ, A);
		AT(0x2F5F,  6)    ++HL;
		AT(0x2F60,  7)    A = mem_read(b, HL);
		INDEX(0x2F61, 19) WZ = (uint16_t)(IX + 7); mem_write(b, WZ, A);
		AT(0x2F64, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F65  select the voice waveform */
void j_2f65(Board *b)
{
	switch (PC) {
		INDEX(0x2F65, 19) WZ = (uint16_t)(IX + 6); L = mem_read(b, WZ);
		INDEX(0x2F68, 19) WZ = (uint16_t)(IX + 7); H = mem_read(b, WZ);
		AT(0x2F6B,  7)    A = mem_read(b, HL);
		AT(0x2F6C,  6)    ++HL;
		INDEX(0x2F6D, 19) WZ = (uint16_t)(IX + 6); mem_write(b, WZ, L);
		INDEX(0x2F70, 19) WZ = (uint16_t)(IX + 7); mem_write(b, WZ, H);
		INDEX(0x2F73, 19) WZ = (uint16_t)(IX + 3); mem_write(b, WZ, A);
		AT(0x2F76, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F77  set the sequence timing parameter */
void j_2f77(Board *b)
{
	switch (PC) {
		INDEX(0x2F77, 19) WZ = (uint16_t)(IX + 6); L = mem_read(b, WZ);
		INDEX(0x2F7A, 19) WZ = (uint16_t)(IX + 7); H = mem_read(b, WZ);
		AT(0x2F7D,  7)    A = mem_read(b, HL);
		AT(0x2F7E,  6)    ++HL;
		INDEX(0x2F7F, 19) WZ = (uint16_t)(IX + 6); mem_write(b, WZ, L);
		INDEX(0x2F82, 19) WZ = (uint16_t)(IX + 7); mem_write(b, WZ, H);
		INDEX(0x2F85, 19) WZ = (uint16_t)(IX + 4); mem_write(b, WZ, A);
		AT(0x2F88, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F89  set the voice volume */
void j_2f89(Board *b)
{
	switch (PC) {
		INDEX(0x2F89, 19) WZ = (uint16_t)(IX + 6); L = mem_read(b, WZ);
		INDEX(0x2F8C, 19) WZ = (uint16_t)(IX + 7); H = mem_read(b, WZ);
		AT(0x2F8F,  7)    A = mem_read(b, HL);
		AT(0x2F90,  6)    ++HL;
		INDEX(0x2F91, 19) WZ = (uint16_t)(IX + 6); mem_write(b, WZ, L);
		INDEX(0x2F94, 19) WZ = (uint16_t)(IX + 7); mem_write(b, WZ, H);
		INDEX(0x2F97, 19) WZ = (uint16_t)(IX + 9); mem_write(b, WZ, A);
		AT(0x2F9A, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2F9B  select the volume envelope */
void j_2f9b(Board *b)
{
	switch (PC) {
		INDEX(0x2F9B, 19) WZ = (uint16_t)(IX + 6); L = mem_read(b, WZ);
		INDEX(0x2F9E, 19) WZ = (uint16_t)(IX + 7); H = mem_read(b, WZ);
		AT(0x2FA1,  7)    A = mem_read(b, HL);
		AT(0x2FA2,  6)    ++HL;
		INDEX(0x2FA3, 19) WZ = (uint16_t)(IX + 6); mem_write(b, WZ, L);
		INDEX(0x2FA6, 19) WZ = (uint16_t)(IX + 7); mem_write(b, WZ, H);
		INDEX(0x2FA9, 19) WZ = (uint16_t)(IX + 11); mem_write(b, WZ, A);
		AT(0x2FAC, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2FAD  terminate the current sequence */
void j_2fad(Board *b)
{
	switch (PC) {
		INDEX(0x2FAD, 19) WZ = (uint16_t)(IX + 2); A = mem_read(b, WZ);
		AT(0x2FB0,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		INDEX(0x2FB1, 19) WZ = (uint16_t)(IX + 0); A &= mem_read(b, WZ); F = logic_flags(A) | HALF;
		INDEX(0x2FB4, 19) WZ = (uint16_t)(IX + 0); mem_write(b, WZ, A);
		AT(0x2FB7, 10)    WZ = 0x2DF4; PC = j_2df4_addr; return;
	default: missing_routine(b);
	}
}
