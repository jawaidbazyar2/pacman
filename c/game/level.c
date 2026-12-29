#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $06BE  one step of the level state */
void j_06be(Board *b)
{
	switch (PC) {
		AT(0x06BE, 13)    A = load_byte(b, LEVEL_STATE);
		AT(0x06C1, 11)    push(b, 0x06C2); PC = WZ = 0x0020; return; /* 38 handlers */
	default: missing_routine(b);
	}
}

/* $0879  clear the player record and copy the difficulty block */
void j_0879(Board *b)
{
	switch (PC) {
		AT(0x0879, 10)    HL = PLAYER_NUMBER;
		AT(0x087C,  4)    A = 0; F = ZERO | PV;
		AT(0x087D,  7)    B = 0x0B;
		AT(0x087F, 11)    if (!invoke(j_0008, 0x0880)) return;
		AT(0x0880, 17)    if (!invoke(j_24c9, 0x0883)) return;
		AT(0x0883, 16)    HL = load_pair(b, DIP_DIFFICULTY_PTR_LO);
		AT(0x0886, 16)    store_pair(b, DIFFICULTY_PTR_LO, HL);
		AT(0x0889, 10)    HL = DIFFICULTY_PTR_LO;
		AT(0x088C, 10)    DE = LEVEL_DATA_COPY;
		AT(0x088F, 10)    BC = 0x002E;
		do {
			EXT(0x0892, 16)
		} while (transfer(b, 0x0892, 1));
		PC = j_0894_addr; return;
	default: missing_routine(b);
	}
}

/* $0894  advance the level subroutine */
void j_0894(Board *b)
{
	switch (PC) {
		AT(0x0894, 10)    HL = LEVEL_STATE;
		AT(0x0897, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0898, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0899  opening tasks, or skip them when this is the demo */
void j_0899(Board *b)
{
	switch (PC) {
		AT(0x0899, 13)    A = load_byte(b, GAME_MODE);
		AT(0x089C,  4)    A = decrement(b, A);
		AT(0x089D,  7)    if (relative_branch(b, 0x08A5, !(F & ZERO))) goto L08A5;
		AT(0x089F,  7)    A = 0x09;
		AT(0x08A1, 13)    store_byte(b, LEVEL_STATE, A);
		AT(0x08A4, 10)    PC = WZ = pop(b); return;
	L08A5:
		AT(0x08A5, 11)    if (!invoke_inline(j_0028, 0x08A6, 2)) return; /* inline 0x11, 0x00 */
		AT(0x08A8, 11)    if (!invoke_inline(j_0028, 0x08A9, 2)) return; /* inline 0x1C, 0x83 */
		AT(0x08AB, 11)    if (!invoke_inline(j_0028, 0x08AC, 2)) return; /* inline 0x04, 0x00 */
		AT(0x08AE, 11)    if (!invoke_inline(j_0028, 0x08AF, 2)) return; /* inline 0x05, 0x00 */
		AT(0x08B1, 11)    if (!invoke_inline(j_0028, 0x08B2, 2)) return; /* inline 0x10, 0x00 */
		AT(0x08B4, 11)    if (!invoke_inline(j_0028, 0x08B5, 2)) return; /* inline 0x1A, 0x00 */
		AT(0x08B7, 11)    if (!invoke_inline(j_0030, 0x08B8, 3)) return; /* inline 0x54, 0x00, 0x00 */
		AT(0x08BB, 11)    if (!invoke_inline(j_0030, 0x08BC, 3)) return; /* inline 0x54, 0x06, 0x00 */
		AT(0x08BF, 13)    A = load_byte(b, DIP_COCKTAIL);
		AT(0x08C2,  4)    B = A;
		AT(0x08C3, 13)    A = load_byte(b, PLAYER_NUMBER);
		AT(0x08C6,  4)    A &= B; F = logic_flags(A) | HALF;
		AT(0x08C7, 13)    store_byte(b, FLIP_SCREEN, A);
		AT(0x08CA, 10)    WZ = 0x0894; PC = j_0894_addr; return;
	default: missing_routine(b);
	}
}

/* $08CD  one frame of play, or the rack-test skip */
void j_08cd(Board *b)
{
	switch (PC) {
		AT(0x08CD, 13)    A = load_byte(b, IN0);
		EXT(0x08D0,  8)   test_bit(b, A, 0x10, A);
		AT(0x08D2, 10)    WZ = 0x08DE; if (!(F & ZERO)) goto L08DE;
		AT(0x08D5, 10)    HL = LEVEL_STATE;
		AT(0x08D8, 10)    mem_write(b, HL, 0x0E);
		AT(0x08DA, 11)    if (!invoke_inline(j_0028, 0x08DB, 2)) return; /* inline 0x13, 0x00 */
		AT(0x08DD, 10)    PC = WZ = pop(b); return;
	L08DE:
		AT(0x08DE, 13)    A = load_byte(b, DOTS_EATEN);
		AT(0x08E1,  7)    compare(b, 0xF4);
		AT(0x08E3,  7)    if (relative_branch(b, 0x08EB, !(F & ZERO))) { PC = j_08eb_addr; return; }
		AT(0x08E5, 10)    HL = LEVEL_STATE;
		AT(0x08E8, 10)    mem_write(b, HL, 0x0C);
		AT(0x08EA, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $08EB  one frame of play after the level is known to be unfinished */
void j_08eb(Board *b)
{
	switch (PC) {
		AT(0x08EB, 17)    if (!invoke(j_1017, 0x08EE)) return;
		AT(0x08EE, 17)    if (!invoke(j_1017, 0x08F1)) return;
		AT(0x08F1, 17)    if (!invoke(j_13dd, 0x08F4)) return;
		AT(0x08F4, 17)    if (!invoke(j_0c42, 0x08F7)) return;
		AT(0x08F7, 17)    if (!invoke(j_0e23, 0x08FA)) return;
		AT(0x08FA, 17)    if (!invoke(j_0e36, 0x08FD)) return;
		AT(0x08FD, 17)    if (!invoke(j_0ac3, 0x0900)) return;
		AT(0x0900, 17)    if (!invoke(j_0bd6, 0x0903)) return;
		AT(0x0903, 17)    if (!invoke(j_0c0d, 0x0906)) return;
		AT(0x0906, 17)    if (!invoke(j_0e6c, 0x0909)) return;
		AT(0x0909, 17)    if (!invoke(j_0ead, 0x090C)) return;
		AT(0x090C, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $090D  a life was just lost */
void j_090d(Board *b)
{
	switch (PC) {
		AT(0x090D,  7)    A = 0x01;
		AT(0x090F, 13)    store_byte(b, DIED_THIS_LEVEL, A);
		AT(0x0912, 17)    if (!invoke(j_2487, 0x0915)) return;
		AT(0x0915, 10)    HL = LEVEL_STATE;
		AT(0x0918, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0919, 13)    A = load_byte(b, LIVES_REAL);
		AT(0x091C,  4)    F = logic_flags(A) | HALF;
		AT(0x091D,  7)    if (relative_branch(b, 0x093E, !(F & ZERO))) goto L093E;
		AT(0x091F, 13)    A = load_byte(b, NUM_PLAYERS);
		AT(0x0922,  4)    F = logic_flags(A) | HALF;
		AT(0x0923,  7)    if (relative_branch(b, 0x093E, F & ZERO)) goto L093E;
		AT(0x0925, 13)    A = load_byte(b, 0x4E42);
		AT(0x0928,  4)    F = logic_flags(A) | HALF;
		AT(0x0929,  7)    if (relative_branch(b, 0x093E, F & ZERO)) goto L093E;
		AT(0x092B, 13)    A = load_byte(b, PLAYER_NUMBER);
		AT(0x092E,  7)    A = add8(b, A, 0x03, 0);
		AT(0x0930,  4)    C = A;
		AT(0x0931,  7)    B = 0x1C;
		AT(0x0933, 17)    if (!invoke(j_0042, 0x0936)) return;
		AT(0x0936, 11)    if (!invoke_inline(j_0028, 0x0937, 2)) return; /* inline 0x1C, 0x05 */
		AT(0x0939, 11)    if (!invoke_inline(j_0030, 0x093A, 3)) return; /* inline 0x54, 0x00, 0x00 */
		AT(0x093D, 10)    PC = WZ = pop(b); return;
	L093E:
		AT(0x093E, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x093F, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0940  game over, or hand the board to the other player */
void j_0940(Board *b)
{
	switch (PC) {
		AT(0x0940, 13)    A = load_byte(b, NUM_PLAYERS);
		AT(0x0943,  4)    F = logic_flags(A) | HALF;
		AT(0x0944,  7)    if (relative_branch(b, 0x094C, F & ZERO)) goto L094C;
		AT(0x0946, 13)    A = load_byte(b, 0x4E42);
		AT(0x0949,  4)    F = logic_flags(A) | HALF;
		AT(0x094A,  7)    if (relative_branch(b, 0x0961, !(F & ZERO))) goto L0961;
	L094C:
		AT(0x094C, 13)    A = load_byte(b, LIVES_REAL);
		AT(0x094F,  4)    F = logic_flags(A) | HALF;
		AT(0x0950,  7)    if (relative_branch(b, 0x096C, !(F & ZERO))) goto L096C;
		AT(0x0952, 17)    if (!invoke(j_2ba1, 0x0955)) return;
		AT(0x0955, 11)    if (!invoke_inline(j_0028, 0x0956, 2)) return; /* inline 0x1C, 0x05 */
		AT(0x0958, 11)    if (!invoke_inline(j_0030, 0x0959, 3)) return; /* inline 0x54, 0x00, 0x00 */
		AT(0x095C, 10)    HL = LEVEL_STATE;
		AT(0x095F, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0960, 10)    PC = WZ = pop(b); return;
	L0961:
		AT(0x0961, 17)    if (!invoke(j_0aa6, 0x0964)) return;
		AT(0x0964, 13)    A = load_byte(b, PLAYER_NUMBER);
		AT(0x0967,  7)    A ^= 0x01; F = logic_flags(A);
		AT(0x0969, 13)    store_byte(b, PLAYER_NUMBER, A);
	L096C:
		AT(0x096C,  7)    A = 0x09;
		AT(0x096E, 13)    store_byte(b, LEVEL_STATE, A);
		AT(0x0971, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0972  the demo is over */
void j_0972(Board *b)
{
	switch (PC) {
		AT(0x0972,  4)    A = 0; F = ZERO | PV;
		AT(0x0973, 13)    store_byte(b, GAME_MODE_SUB1, A);
		AT(0x0976, 13)    store_byte(b, LEVEL_STATE, A);
		AT(0x0979, 13)    store_byte(b, NUM_PLAYERS, A);
		AT(0x097C, 13)    store_byte(b, PLAYER_NUMBER, A);
		AT(0x097F, 13)    store_byte(b, FLIP_SCREEN, A);
		AT(0x0982,  7)    A = 0x01;
		AT(0x0984, 13)    store_byte(b, GAME_MODE, A);
		AT(0x0987, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0988  draw the board and show READY or GAME OVER */
void j_0988(Board *b)
{
	switch (PC) {
		AT(0x0988, 11)    if (!invoke_inline(j_0028, 0x0989, 2)) return; /* inline 0x00, 0x01 */
		AT(0x098B, 11)    if (!invoke_inline(j_0028, 0x098C, 2)) return; /* inline 0x01, 0x01 */
		AT(0x098E, 11)    if (!invoke_inline(j_0028, 0x098F, 2)) return; /* inline 0x02, 0x00 */
		AT(0x0991, 11)    if (!invoke_inline(j_0028, 0x0992, 2)) return; /* inline 0x11, 0x00 */
		AT(0x0994, 11)    if (!invoke_inline(j_0028, 0x0995, 2)) return; /* inline 0x13, 0x00 */
		AT(0x0997, 11)    if (!invoke_inline(j_0028, 0x0998, 2)) return; /* inline 0x03, 0x00 */
		AT(0x099A, 11)    if (!invoke_inline(j_0028, 0x099B, 2)) return; /* inline 0x04, 0x00 */
		AT(0x099D, 11)    if (!invoke_inline(j_0028, 0x099E, 2)) return; /* inline 0x05, 0x00 */
		AT(0x09A0, 11)    if (!invoke_inline(j_0028, 0x09A1, 2)) return; /* inline 0x10, 0x00 */
		AT(0x09A3, 11)    if (!invoke_inline(j_0028, 0x09A4, 2)) return; /* inline 0x1A, 0x00 */
		AT(0x09A6, 11)    if (!invoke_inline(j_0028, 0x09A7, 2)) return; /* inline 0x1C, 0x06 */
		AT(0x09A9, 13)    A = load_byte(b, GAME_MODE);
		AT(0x09AC,  7)    compare(b, 0x03);
		AT(0x09AE,  7)    if (relative_branch(b, 0x09B6, F & ZERO)) goto L09B6;
		AT(0x09B0, 11)    if (!invoke_inline(j_0028, 0x09B1, 2)) return; /* inline 0x1C, 0x05 */
		AT(0x09B3, 11)    if (!invoke_inline(j_0028, 0x09B4, 2)) return; /* inline 0x1D, 0x00 */
	L09B6:
		AT(0x09B6, 11)    if (!invoke_inline(j_0030, 0x09B7, 3)) return; /* inline 0x54, 0x00, 0x00 */
		AT(0x09BA, 13)    A = load_byte(b, GAME_MODE);
		AT(0x09BD,  4)    A = decrement(b, A);
		AT(0x09BE,  7)    if (relative_branch(b, 0x09C4, F & ZERO)) goto L09C4;
		AT(0x09C0, 11)    if (!invoke_inline(j_0030, 0x09C1, 3)) return; /* inline 0x54, 0x06, 0x00 */
	L09C4:
		AT(0x09C4, 13)    A = load_byte(b, DIP_COCKTAIL);
		AT(0x09C7,  4)    B = A;
		AT(0x09C8, 13)    A = load_byte(b, PLAYER_NUMBER);
		AT(0x09CB,  4)    A &= B; F = logic_flags(A) | HALF;
		AT(0x09CC, 13)    store_byte(b, FLIP_SCREEN, A);
		AT(0x09CF, 10)    WZ = 0x0894; PC = j_0894_addr; return;
	default: missing_routine(b);
	}
}

/* $09D2  start the maze part of the demo */
void j_09d2(Board *b)
{
	switch (PC) {
		AT(0x09D2,  7)    A = 0x03;
		AT(0x09D4, 13)    store_byte(b, LEVEL_STATE, A);
		AT(0x09D7, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $09D8  pause at the end of a board and silence two channels */
void j_09d8(Board *b)
{
	switch (PC) {
		AT(0x09D8, 11)    if (!invoke_inline(j_0030, 0x09D9, 3)) return; /* inline 0x54, 0x00, 0x00 */
		AT(0x09DC, 10)    HL = LEVEL_STATE;
		AT(0x09DF, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x09E0,  4)    A = 0; F = ZERO | PV;
		AT(0x09E1, 13)    store_byte(b, CH2_E_NUM, A);
		AT(0x09E4, 13)    store_byte(b, CH3_E_NUM, A);
		AT(0x09E7, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $09E8  flash with color parameter 2 */
void j_09e8(Board *b)
{
	switch (PC) {
		AT(0x09E8,  7)    C = 0x02;
		PC = j_09ea_addr; return;
	default: missing_routine(b);
	}
}

/* $09EA  one maze-color flash and a short wait */
void j_09ea(Board *b)
{
	switch (PC) {
		AT(0x09EA,  7)    B = 0x01;
		AT(0x09EC, 17)    if (!invoke(j_0042, 0x09EF)) return;
		AT(0x09EF, 11)    if (!invoke_inline(j_0030, 0x09F0, 3)) return; /* inline 0x42, 0x00, 0x00 */
		AT(0x09F3, 10)    HL = 0x0000;
		AT(0x09F6, 17)    if (!invoke(j_267e, 0x09F9)) return;
		AT(0x09F9, 10)    HL = LEVEL_STATE;
		AT(0x09FC, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x09FD, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $09FE  flash with color parameter 0 */
void j_09fe(Board *b)
{
	switch (PC) {
		AT(0x09FE,  7)    C = 0x00;
		AT(0x0A00, 12)    WZ = 0x09EA; PC = j_09ea_addr; return;
	default: missing_routine(b);
	}
}

/* $0A02  level state 18 */
void j_0a02(Board *b)
{
	switch (PC) {
		AT(0x0A02, 12)    WZ = 0x09E8; PC = j_09e8_addr; return;
	default: missing_routine(b);
	}
}

/* $0A04  level state 20 */
void j_0a04(Board *b)
{
	switch (PC) {
		AT(0x0A04, 12)    WZ = 0x09FE; PC = j_09fe_addr; return;
	default: missing_routine(b);
	}
}

/* $0A06  level state 22 */
void j_0a06(Board *b)
{
	switch (PC) {
		AT(0x0A06, 12)    WZ = 0x09E8; PC = j_09e8_addr; return;
	default: missing_routine(b);
	}
}

/* $0A08  level state 24 */
void j_0a08(Board *b)
{
	switch (PC) {
		AT(0x0A08, 12)    WZ = 0x09FE; PC = j_09fe_addr; return;
	default: missing_routine(b);
	}
}

/* $0A0A  level state 26 */
void j_0a0a(Board *b)
{
	switch (PC) {
		AT(0x0A0A, 12)    WZ = 0x09E8; PC = j_09e8_addr; return;
	default: missing_routine(b);
	}
}

/* $0A0C  level state 28 */
void j_0a0c(Board *b)
{
	switch (PC) {
		AT(0x0A0C, 12)    WZ = 0x09FE; PC = j_09fe_addr; return;
	default: missing_routine(b);
	}
}

/* $0A0E  clear the finished board and wait */
void j_0a0e(Board *b)
{
	switch (PC) {
		AT(0x0A0E, 11)    if (!invoke_inline(j_0028, 0x0A0F, 2)) return; /* inline 0x00, 0x01 */
		AT(0x0A11, 11)    if (!invoke_inline(j_0028, 0x0A12, 2)) return; /* inline 0x06, 0x00 */
		AT(0x0A14, 11)    if (!invoke_inline(j_0028, 0x0A15, 2)) return; /* inline 0x11, 0x00 */
		AT(0x0A17, 11)    if (!invoke_inline(j_0028, 0x0A18, 2)) return; /* inline 0x13, 0x00 */
		AT(0x0A1A, 11)    if (!invoke_inline(j_0028, 0x0A1B, 2)) return; /* inline 0x04, 0x01 */
		AT(0x0A1D, 11)    if (!invoke_inline(j_0028, 0x0A1E, 2)) return; /* inline 0x05, 0x01 */
		AT(0x0A20, 11)    if (!invoke_inline(j_0028, 0x0A21, 2)) return; /* inline 0x10, 0x13 */
		AT(0x0A23, 11)    if (!invoke_inline(j_0030, 0x0A24, 3)) return; /* inline 0x43, 0x00, 0x00 */
		AT(0x0A27, 10)    HL = LEVEL_STATE;
		AT(0x0A2A, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0A2B, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0A2C  silence the effects and run the cutscene for this level */
void j_0a2c(Board *b)
{
	switch (PC) {
		AT(0x0A2C,  4)    A = 0; F = ZERO | PV;
		AT(0x0A2D, 13)    store_byte(b, CH2_E_NUM, A);
		AT(0x0A30, 13)    store_byte(b, CH3_E_NUM, A);
		AT(0x0A33,  7)    A = 0x02;
		AT(0x0A35, 13)    store_byte(b, CH1_W_NUM, A);
		AT(0x0A38, 13)    store_byte(b, CH2_W_NUM, A);
		AT(0x0A3B, 13)    A = load_byte(b, LEVEL_NUMBER);
		AT(0x0A3E,  7)    compare(b, 0x14);
		AT(0x0A40,  7)    if (relative_branch(b, 0x0A44, F & CARRY)) { PC = j_0a44_addr; return; }
		AT(0x0A42,  7)    A = 0x14;
		PC = j_0a44_addr; return;
	default: missing_routine(b);
	}
}

/* $0A44  choose an intermission by board number */
void j_0a44(Board *b)
{
	switch (PC) {
		AT(0x0A44, 11)    push(b, 0x0A45); PC = WZ = 0x0020; return; /* 21 handlers */
	default: missing_routine(b);
	}
}

/* $0A6F  skip the cutscene */
void j_0a6f(Board *b)
{
	switch (PC) {
		AT(0x0A6F, 10)    HL = LEVEL_STATE;
		AT(0x0A72, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0A73, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0A74,  4)    A = 0; F = ZERO | PV;
		AT(0x0A75, 13)    store_byte(b, CH1_W_NUM, A);
		AT(0x0A78, 13)    store_byte(b, CH2_W_NUM, A);
		AT(0x0A7B, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0A7C  advance to the next board */
void j_0a7c(Board *b)
{
	switch (PC) {
		AT(0x0A7C,  4)    A = 0; F = ZERO | PV;
		AT(0x0A7D, 13)    store_byte(b, CH1_W_NUM, A);
		AT(0x0A80, 13)    store_byte(b, CH2_W_NUM, A);
		AT(0x0A83,  7)    B = 0x07;
		AT(0x0A85, 10)    HL = FRUIT1_RELEASED;
		AT(0x0A88, 11)    if (!invoke(j_0008, 0x0A89)) return;
		AT(0x0A89, 17)    if (!invoke(j_24c9, 0x0A8C)) return;
		AT(0x0A8C, 10)    HL = LEVEL_STATE;
		AT(0x0A8F, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0A90, 10)    HL = LEVEL_NUMBER;
		AT(0x0A93, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0A94, 16)    HL = load_pair(b, DIFFICULTY_PTR_LO);
		AT(0x0A97,  7)    A = mem_read(b, HL);
		AT(0x0A98,  7)    compare(b, 0x14);
		AT(0x0A9A,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0A9B,  6)    ++HL;
		AT(0x0A9C, 16)    store_pair(b, DIFFICULTY_PTR_LO, HL);
		AT(0x0A9F, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0AA0  the level-state jump to the READY setup */
void j_0aa0(Board *b)
{
	switch (PC) {
		AT(0x0AA0, 10)    WZ = 0x0988; PC = j_0988_addr; return;
	default: missing_routine(b);
	}
}

/* $0AA3  the level-state jump back to the demo maze */
void j_0aa3(Board *b)
{
	switch (PC) {
		AT(0x0AA3, 10)    WZ = 0x09D2; PC = j_09d2_addr; return;
	default: missing_routine(b);
	}
}

/* $0AA6  swap the two players' level records */
void j_0aa6(Board *b)
{
	switch (PC) {
		AT(0x0AA6,  7)    B = 0x2E;
		INDEX(0x0AA8, 14) IX = DIFFICULTY_PTR_LO;
		INDEX(0x0AAC, 14) IY = LEVEL_DATA_COPY;
		do {
			INDEX(0x0AB0, 19) WZ = (uint16_t)(IX + 0); D = mem_read(b, WZ);
			INDEX(0x0AB3, 19) WZ = (uint16_t)(IY + 0); E = mem_read(b, WZ);
			INDEX(0x0AB6, 19) WZ = (uint16_t)(IY + 0); mem_write(b, WZ, D);
			INDEX(0x0AB9, 19) WZ = (uint16_t)(IX + 0); mem_write(b, WZ, E);
			INDEX(0x0ABC, 10) ++IX;
			INDEX(0x0ABE, 10) ++IY;
			AT(0x0AC0,  8)    relative_branch(b, 0x0AB0, --B);
		} while (B);
		AT(0x0AC2, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
