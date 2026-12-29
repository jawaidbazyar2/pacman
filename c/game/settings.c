#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $26B2  draw the bonus-life digits */
void j_26b2(Board *b)
{
	switch (PC) {
		INDEX(0x26B2, 14) IX = 0x4136;
		AT(0x26B6, 13)    A = load_byte(b, DIP_BONUS_LIFE);
		AT(0x26B9,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		AT(0x26BB,  7)    A = add8(b, A, 0x30, 0);
		INDEX(0x26BD, 19) WZ = (uint16_t)(IX + 0); mem_write(b, WZ, A);
		AT(0x26C0, 13)    A = load_byte(b, DIP_BONUS_LIFE);
		AT(0x26C3,  4)    rotate_right(b, A & 1);
		AT(0x26C4,  4)    rotate_right(b, A & 1);
		AT(0x26C5,  4)    rotate_right(b, A & 1);
		AT(0x26C6,  4)    rotate_right(b, A & 1);
		AT(0x26C7,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		AT(0x26C9,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x26CA,  7)    A = add8(b, A, 0x30, 0);
		INDEX(0x26CC, 19) WZ = (uint16_t)(IX + 32); mem_write(b, WZ, A);
		AT(0x26CF, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $26D0  read the DIP switches into the game settings */
void j_26d0(Board *b)
{
	switch (PC) {
		AT(0x26D0, 13)    A = load_byte(b, DSW1);
		AT(0x26D3,  4)    B = A;
		AT(0x26D4,  7)    A &= 0x03; F = logic_flags(A) | HALF;
		AT(0x26D6, 10)    WZ = 0x26DE; if (!(F & ZERO)) goto L26DE;
		AT(0x26D9, 10)    HL = CREDITS;
		AT(0x26DC, 10)    mem_write(b, HL, 0xFF);
	L26DE:
		AT(0x26DE,  4)    C = A;
		AT(0x26DF,  4)    rotate_right(b, F & CARRY);
		AT(0x26E0,  7)    A = add8(b, A, 0x00, F & CARRY);
		AT(0x26E2, 13)    store_byte(b, DIP_COINS_PER_CREDIT, A);
		AT(0x26E5,  7)    A &= 0x02; F = logic_flags(A) | HALF;
		AT(0x26E7,  4)    A ^= C; F = logic_flags(A);
		AT(0x26E8, 13)    store_byte(b, DIP_CREDITS_PER_COIN, A);
		AT(0x26EB,  4)    A = B;
		AT(0x26EC,  4)    rotate_right(b, A & 1);
		AT(0x26ED,  4)    rotate_right(b, A & 1);
		AT(0x26EE,  7)    A &= 0x03; F = logic_flags(A) | HALF;
		AT(0x26F0,  4)    A = increment(b, A);
		AT(0x26F1,  7)    compare(b, 0x04);
		AT(0x26F3,  7)    if (relative_branch(b, 0x26F6, !(F & ZERO))) goto L26F6;
		AT(0x26F5,  4)    A = increment(b, A);
	L26F6:
		AT(0x26F6, 13)    store_byte(b, DIP_LIVES, A);
		AT(0x26F9,  4)    A = B;
		AT(0x26FA,  4)    rotate_right(b, A & 1);
		AT(0x26FB,  4)    rotate_right(b, A & 1);
		AT(0x26FC,  4)    rotate_right(b, A & 1);
		AT(0x26FD,  4)    rotate_right(b, A & 1);
		AT(0x26FE,  7)    A &= 0x03; F = logic_flags(A) | HALF;
		AT(0x2700, 10)    HL = 0x2728;
		AT(0x2703, 11)    if (!invoke(j_0010, 0x2704)) return;
		AT(0x2704, 13)    store_byte(b, DIP_BONUS_LIFE, A);
		AT(0x2707,  4)    A = B;
		AT(0x2708,  4)    rotate_left(b, A >> 7);
		AT(0x2709,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x270A,  7)    A &= 0x01; F = logic_flags(A) | HALF;
		AT(0x270C, 13)    store_byte(b, GHOST_NAMES_MODE, A);
		AT(0x270F,  4)    A = B;
		AT(0x2710,  4)    rotate_left(b, A >> 7);
		AT(0x2711,  4)    rotate_left(b, A >> 7);
		AT(0x2712,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x2713,  7)    A &= 0x01; F = logic_flags(A) | HALF;
		AT(0x2715,  4)    B = A;
		AT(0x2716, 10)    HL = 0x272C;
		AT(0x2719, 11)    if (!invoke(j_0018, 0x271A)) return;
		AT(0x271A, 16)    store_pair(b, DIP_DIFFICULTY_PTR_LO, HL);
		AT(0x271D, 13)    A = load_byte(b, IN1);
		AT(0x2720,  4)    rotate_left(b, A >> 7);
		AT(0x2721,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x2722,  7)    A &= 0x01; F = logic_flags(A) | HALF;
		AT(0x2724, 13)    store_byte(b, DIP_COCKTAIL, A);
		AT(0x2727, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
