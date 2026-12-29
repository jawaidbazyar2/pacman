#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $2A5A  add a table score and check the high score */
void j_2a5a(Board *b)
{
	switch (PC) {
		AT(0x2A5A, 13)    A = load_byte(b, GAME_MODE);
		AT(0x2A5D,  7)    compare(b, 0x01);
		AT(0x2A5F,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x2A60, 10)    HL = SCORE_TABLE;
		AT(0x2A63, 11)    if (!invoke(j_0018, 0x2A64)) return;
		AT(0x2A64,  4)    swap16(&DE, &HL);
		AT(0x2A65, 17)    if (!invoke(j_2b0b, 0x2A68)) return;
		AT(0x2A68,  4)    A = E;
		AT(0x2A69,  7)    A = add8(b, A, mem_read(b, HL), 0);
		AT(0x2A6A,  4)    decimal_adjust(b);
		AT(0x2A6B,  7)    mem_write(b, HL, A);
		AT(0x2A6C,  6)    ++HL;
		AT(0x2A6D,  4)    A = D;
		AT(0x2A6E,  7)    A = add8(b, A, mem_read(b, HL), F & CARRY);
		AT(0x2A6F,  4)    decimal_adjust(b);
		AT(0x2A70,  7)    mem_write(b, HL, A);
		AT(0x2A71,  4)    E = A;
		AT(0x2A72,  6)    ++HL;
		AT(0x2A73,  7)    A = 0x00;
		AT(0x2A75,  7)    A = add8(b, A, mem_read(b, HL), F & CARRY);
		AT(0x2A76,  4)    decimal_adjust(b);
		AT(0x2A77,  7)    mem_write(b, HL, A);
		AT(0x2A78,  4)    D = A;
		AT(0x2A79,  4)    swap16(&DE, &HL);
		AT(0x2A7A, 11)    HL = add16(b, HL, HL);
		AT(0x2A7B, 11)    HL = add16(b, HL, HL);
		AT(0x2A7C, 11)    HL = add16(b, HL, HL);
		AT(0x2A7D, 11)    HL = add16(b, HL, HL);
		AT(0x2A7E, 13)    A = load_byte(b, DIP_BONUS_LIFE);
		AT(0x2A81,  4)    A = decrement(b, A);
		AT(0x2A82,  4)    compare(b, H);
		AT(0x2A83, 10)    WZ = 0x2B33; if (F & CARRY) { b->cycles_left -= 7; if (!invoke(j_2b33, 0x2A86)) return; }
		AT(0x2A86, 17)    if (!invoke(j_2aaf, 0x2A89)) return;
		AT(0x2A89,  6)    ++DE;
		AT(0x2A8A,  6)    ++DE;
		AT(0x2A8B,  6)    ++DE;
		AT(0x2A8C, 10)    HL = HIGH_SCORE_HI;
		AT(0x2A8F,  7)    B = 0x03;
		do {
			AT(0x2A91,  7)    A = load_byte(b, DE);
			AT(0x2A92,  7)    compare(b, mem_read(b, HL));
			AT(0x2A93,  5)    if (F & CARRY) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
			AT(0x2A94,  7)    if (relative_branch(b, 0x2A9B, !(F & ZERO))) goto L2A9B;
			AT(0x2A96,  6)    --DE;
			AT(0x2A97,  6)    --HL;
			AT(0x2A98,  8)    relative_branch(b, 0x2A91, --B);
		} while (B);
		AT(0x2A9A, 10)    PC = WZ = pop(b); return;
	L2A9B:
		AT(0x2A9B, 17)    if (!invoke(j_2b0b, 0x2A9E)) return;
		AT(0x2A9E, 10)    DE = HIGH_SCORE_LO;
		AT(0x2AA1, 10)    BC = 0x0003;
		do {
			EXT(0x2AA4, 16)
		} while (transfer(b, 0x2AA4, 1));
		AT(0x2AA6,  6)    --DE;
		AT(0x2AA7, 10)    BC = 0x0304;
		AT(0x2AAA, 10)    HL = 0x43F2;
		AT(0x2AAD, 12)    WZ = 0x2ABE; PC = j_2abe_addr; return;
	default: missing_routine(b);
	}
}

/* $2AAF  draw the current player's score */
void j_2aaf(Board *b)
{
	switch (PC) {
		AT(0x2AAF, 13)    A = load_byte(b, PLAYER_NUMBER);
		AT(0x2AB2, 10)    BC = 0x0304;
		AT(0x2AB5, 10)    HL = 0x43FC;
		AT(0x2AB8,  4)    F = logic_flags(A) | HALF;
		AT(0x2AB9,  7)    if (relative_branch(b, 0x2ABE, F & ZERO)) { PC = j_2abe_addr; return; }
		AT(0x2ABB, 10)    HL = 0x43E9;
		PC = j_2abe_addr; return;
	default: missing_routine(b);
	}
}

/* $2ABE  draw three score bytes as six digits */
void j_2abe(Board *b)
{
	switch (PC) {
		do {
			AT(0x2ABE,  7)    A = load_byte(b, DE);
			AT(0x2ABF,  4)    rotate_right(b, A & 1);
			AT(0x2AC0,  4)    rotate_right(b, A & 1);
			AT(0x2AC1,  4)    rotate_right(b, A & 1);
			AT(0x2AC2,  4)    rotate_right(b, A & 1);
			AT(0x2AC3, 17)    if (!invoke(j_2ace, 0x2AC6)) return;
			AT(0x2AC6,  7)    A = load_byte(b, DE);
			AT(0x2AC7, 17)    if (!invoke(j_2ace, 0x2ACA)) return;
			AT(0x2ACA,  6)    --DE;
			AT(0x2ACB,  8)    relative_branch(b, 0x2ABE, --B);
		} while (B);
		AT(0x2ACD, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2ACE  draw one score digit and step left */
void j_2ace(Board *b)
{
	switch (PC) {
		AT(0x2ACE,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		AT(0x2AD0,  7)    if (relative_branch(b, 0x2AD6, F & ZERO)) goto L2AD6;
		AT(0x2AD2,  7)    C = 0x00;
		AT(0x2AD4, 12)    WZ = 0x2ADD; goto L2ADD;
	L2AD6:
		AT(0x2AD6,  4)    A = C;
		AT(0x2AD7,  4)    F = logic_flags(A) | HALF;
		AT(0x2AD8,  7)    if (relative_branch(b, 0x2ADD, F & ZERO)) goto L2ADD;
		AT(0x2ADA,  7)    A = 0x40;
		AT(0x2ADC,  4)    C = decrement(b, C);
	L2ADD:
		AT(0x2ADD,  7)    mem_write(b, HL, A);
		AT(0x2ADE,  6)    --HL;
		AT(0x2ADF, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2AE0  print HIGH SCORE and both score fields */
void j_2ae0(Board *b)
{
	switch (PC) {
		AT(0x2AE0,  7)    B = 0x00;
		AT(0x2AE2, 17)    if (!invoke(j_2c5e, 0x2AE5)) return;
		AT(0x2AE5,  4)    A = 0; F = ZERO | PV;
		AT(0x2AE6, 10)    HL = SCORE_P1_LO;
		AT(0x2AE9,  7)    B = 0x08;
		AT(0x2AEB, 11)    if (!invoke(j_0008, 0x2AEC)) return;
		AT(0x2AEC, 10)    BC = 0x0304;
		AT(0x2AEF, 10)    DE = SCORE_P1_HI;
		AT(0x2AF2, 10)    HL = 0x43FC;
		AT(0x2AF5, 17)    if (!invoke(j_2abe, 0x2AF8)) return;
		AT(0x2AF8, 10)    BC = 0x0304;
		AT(0x2AFB, 10)    DE = SCORE_P2_HI;
		AT(0x2AFE, 10)    HL = 0x43E9;
		AT(0x2B01, 13)    A = load_byte(b, NUM_PLAYERS);
		AT(0x2B04,  4)    F = logic_flags(A) | HALF;
		AT(0x2B05,  7)    if (relative_branch(b, 0x2ABE, !(F & ZERO))) { PC = j_2abe_addr; return; }
		AT(0x2B07,  7)    C = 0x06;
		AT(0x2B09, 12)    WZ = 0x2ABE; PC = j_2abe_addr; return;
	default: missing_routine(b);
	}
}

/* $2B0B  point HL at the current player's score */
void j_2b0b(Board *b)
{
	switch (PC) {
		AT(0x2B0B, 13)    A = load_byte(b, PLAYER_NUMBER);
		AT(0x2B0E, 10)    HL = SCORE_P1_LO;
		AT(0x2B11,  4)    F = logic_flags(A) | HALF;
		AT(0x2B12,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x2B13, 10)    HL = SCORE_P2_LO;
		AT(0x2B16, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2B33  award one extra life, once */
void j_2b33(Board *b)
{
	switch (PC) {
		AT(0x2B33,  6)    ++DE;
		AT(0x2B34,  4)    L = E;
		AT(0x2B35,  4)    H = D;
		AT(0x2B36,  6)    --DE;
		EXT(0x2B37, 12)   test_bit(b, mem_read(b, HL), 0x01, (uint8_t)(WZ >> 8));
		AT(0x2B39,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		EXT(0x2B3A, 15)   mem_write(b, HL, mem_read(b, HL) | 0x01);
		AT(0x2B3C, 10)    HL = CH1_E_NUM;
		EXT(0x2B3F, 15)   mem_write(b, HL, mem_read(b, HL) | 0x01);
		AT(0x2B41, 10)    HL = LIVES_REAL;
		AT(0x2B44, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x2B45, 10)    HL = LIVES_DISPLAYED;
		AT(0x2B48, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x2B49,  7)    B = mem_read(b, HL);
		PC = j_2b4a_addr; return;
	default: missing_routine(b);
	}
}

/* $2C44  convert a binary byte to packed decimal */
void j_2c44(Board *b)
{
	switch (PC) {
		AT(0x2C44,  4)    B = A;
		AT(0x2C45,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		AT(0x2C47,  7)    A = add8(b, A, 0x00, 0);
		AT(0x2C49,  4)    decimal_adjust(b);
		AT(0x2C4A,  4)    C = A;
		AT(0x2C4B,  4)    A = B;
		AT(0x2C4C,  7)    A &= 0xF0; F = logic_flags(A) | HALF;
		AT(0x2C4E,  7)    if (relative_branch(b, 0x2C5B, F & ZERO)) goto L2C5B;
		AT(0x2C50,  4)    rotate_right(b, A & 1);
		AT(0x2C51,  4)    rotate_right(b, A & 1);
		AT(0x2C52,  4)    rotate_right(b, A & 1);
		AT(0x2C53,  4)    rotate_right(b, A & 1);
		AT(0x2C54,  4)    B = A;
		AT(0x2C55,  4)    A = 0; F = ZERO | PV;
		do {
			AT(0x2C56,  7)    A = add8(b, A, 0x16, 0);
			AT(0x2C58,  4)    decimal_adjust(b);
			AT(0x2C59,  8)    relative_branch(b, 0x2C56, --B);
		} while (B);
	L2C5B:
		AT(0x2C5B,  4)    A = add8(b, A, C, 0);
		AT(0x2C5C,  4)    decimal_adjust(b);
		AT(0x2C5D, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
