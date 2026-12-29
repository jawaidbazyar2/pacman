#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $05E5  press-start dispatcher */
void j_05e5(Board *b)
{
	switch (PC) {
		AT(0x05E5, 13)    A = load_byte(b, GAME_MODE_SUB2);
		AT(0x05E8, 11)    push(b, 0x05E9); PC = WZ = 0x0020; return; /* 5 handlers */
	default: missing_routine(b);
	}
}

/* $05F3  set up the start screen */
void j_05f3(Board *b)
{
	switch (PC) {
		AT(0x05F3, 17)    if (!invoke(j_2ba1, 0x05F6)) return;
		AT(0x05F6, 11)    if (!invoke_inline(j_0028, 0x05F7, 2)) return; /* inline 0x00, 0x01 */
		AT(0x05F9, 11)    if (!invoke_inline(j_0028, 0x05FA, 2)) return; /* inline 0x01, 0x00 */
		AT(0x05FC, 11)    if (!invoke_inline(j_0028, 0x05FD, 2)) return; /* inline 0x1C, 0x07 */
		AT(0x05FF, 11)    if (!invoke_inline(j_0028, 0x0600, 2)) return; /* inline 0x1C, 0x0B */
		AT(0x0602, 11)    if (!invoke_inline(j_0028, 0x0603, 2)) return; /* inline 0x1E, 0x00 */
		AT(0x0605, 10)    HL = GAME_MODE_SUB2;
		AT(0x0608, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0609,  7)    A = 0x01;
		AT(0x060B, 13)    store_byte(b, START_BUTTON_WAIT, A);
		AT(0x060E, 13)    A = load_byte(b, DIP_BONUS_LIFE);
		AT(0x0611,  7)    compare(b, 0xFF);
		AT(0x0613,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0614, 11)    if (!invoke_inline(j_0028, 0x0615, 2)) return; /* inline 0x1C, 0x0A */
		AT(0x0617, 11)    if (!invoke_inline(j_0028, 0x0618, 2)) return; /* inline 0x1F, 0x00 */
		AT(0x061A, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $061B  test start buttons and account for credits */
void j_061b(Board *b)
{
	switch (PC) {
		AT(0x061B, 17)    if (!invoke(j_2ba1, 0x061E)) return;
		AT(0x061E, 13)    A = load_byte(b, CREDITS);
		AT(0x0621,  7)    compare(b, 0x01);
		AT(0x0623,  7)    B = 0x09;
		AT(0x0625,  7)    if (relative_branch(b, 0x0629, !(F & ZERO))) goto L0629;
		AT(0x0627,  7)    B = 0x08;
	L0629:
		AT(0x0629, 17)    if (!invoke(j_2c5e, 0x062C)) return;
		AT(0x062C, 13)    A = load_byte(b, CREDITS);
		AT(0x062F,  7)    compare(b, 0x01);
		AT(0x0631, 13)    A = load_byte(b, IN1);
		AT(0x0634,  7)    if (relative_branch(b, 0x0642, F & ZERO)) goto L0642;
		EXT(0x0636,  8)   test_bit(b, A, 0x40, A);
		AT(0x0638,  7)    if (relative_branch(b, 0x0642, !(F & ZERO))) goto L0642;
		AT(0x063A,  7)    A = 0x01;
		AT(0x063C, 13)    store_byte(b, NUM_PLAYERS, A);
		AT(0x063F, 10)    WZ = 0x0649; goto L0649;
	L0642:
		EXT(0x0642,  8)   test_bit(b, A, 0x20, A);
		AT(0x0644,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0645,  4)    A = 0; F = ZERO | PV;
		AT(0x0646, 13)    store_byte(b, NUM_PLAYERS, A);
	L0649:
		AT(0x0649, 13)    A = load_byte(b, DIP_COINS_PER_CREDIT);
		AT(0x064C,  4)    F = logic_flags(A) | HALF;
		AT(0x064D,  7)    if (relative_branch(b, 0x0664, F & ZERO)) goto L0664;
		AT(0x064F, 13)    A = load_byte(b, NUM_PLAYERS);
		AT(0x0652,  4)    F = logic_flags(A) | HALF;
		AT(0x0653, 13)    A = load_byte(b, CREDITS);
		AT(0x0656,  7)    if (relative_branch(b, 0x065B, F & ZERO)) goto L065B;
		AT(0x0658,  7)    A = add8(b, A, 0x99, 0);
		AT(0x065A,  4)    decimal_adjust(b);
	L065B:
		AT(0x065B,  7)    A = add8(b, A, 0x99, 0);
		AT(0x065D,  4)    decimal_adjust(b);
		AT(0x065E, 13)    store_byte(b, CREDITS, A);
		AT(0x0661, 17)    if (!invoke(j_2ba1, 0x0664)) return;
	L0664:
		AT(0x0664, 10)    HL = GAME_MODE_SUB2;
		AT(0x0667, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0668,  4)    A = 0; F = ZERO | PV;
		AT(0x0669, 13)    store_byte(b, START_BUTTON_WAIT, A);
		AT(0x066C,  4)    A = increment(b, A);
		AT(0x066D, 13)    store_byte(b, CH1_W_NUM, A);
		AT(0x0670, 13)    store_byte(b, CH2_W_NUM, A);
		AT(0x0673, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0674  initialize the selected players */
void j_0674(Board *b)
{
	switch (PC) {
		AT(0x0674, 11)    if (!invoke_inline(j_0028, 0x0675, 2)) return; /* inline 0x00, 0x01 */
		AT(0x0677, 11)    if (!invoke_inline(j_0028, 0x0678, 2)) return; /* inline 0x01, 0x01 */
		AT(0x067A, 11)    if (!invoke_inline(j_0028, 0x067B, 2)) return; /* inline 0x02, 0x00 */
		AT(0x067D, 11)    if (!invoke_inline(j_0028, 0x067E, 2)) return; /* inline 0x12, 0x00 */
		AT(0x0680, 11)    if (!invoke_inline(j_0028, 0x0681, 2)) return; /* inline 0x03, 0x00 */
		AT(0x0683, 11)    if (!invoke_inline(j_0028, 0x0684, 2)) return; /* inline 0x1C, 0x03 */
		AT(0x0686, 11)    if (!invoke_inline(j_0028, 0x0687, 2)) return; /* inline 0x1C, 0x06 */
		AT(0x0689, 11)    if (!invoke_inline(j_0028, 0x068A, 2)) return; /* inline 0x18, 0x00 */
		AT(0x068C, 11)    if (!invoke_inline(j_0028, 0x068D, 2)) return; /* inline 0x1B, 0x00 */
		AT(0x068F,  4)    A = 0; F = ZERO | PV;
		AT(0x0690, 13)    store_byte(b, LEVEL_NUMBER, A);
		AT(0x0693, 13)    A = load_byte(b, DIP_LIVES);
		AT(0x0696, 13)    store_byte(b, LIVES_REAL, A);
		AT(0x0699, 13)    store_byte(b, LIVES_DISPLAYED, A);
		AT(0x069C, 11)    if (!invoke_inline(j_0028, 0x069D, 2)) return; /* inline 0x1A, 0x00 */
		AT(0x069F, 11)    if (!invoke_inline(j_0030, 0x06A0, 3)) return; /* inline 0x57, 0x01, 0x00 */
		PC = j_06a3_addr; return;
	default: missing_routine(b);
	}
}

/* $06A3  advance the play subroutine */
void j_06a3(Board *b)
{
	switch (PC) {
		AT(0x06A3, 10)    HL = GAME_MODE_SUB2;
		AT(0x06A6, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x06A7, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $06A8  enter the level state machine */
void j_06a8(Board *b)
{
	switch (PC) {
		AT(0x06A8, 10)    HL = LIVES_DISPLAYED;
		AT(0x06AB, 11)    mem_write(b, HL, decrement(b, mem_read(b, HL)));
		AT(0x06AC, 17)    if (!invoke(j_2b6a, 0x06AF)) return;
		AT(0x06AF,  4)    A = 0; F = ZERO | PV;
		AT(0x06B0, 13)    store_byte(b, GAME_MODE_SUB2, A);
		AT(0x06B3, 13)    store_byte(b, GAME_MODE_SUB1, A);
		AT(0x06B6, 13)    store_byte(b, LEVEL_STATE, A);
		AT(0x06B9, 10)    HL = GAME_MODE;
		AT(0x06BC, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x06BD, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
