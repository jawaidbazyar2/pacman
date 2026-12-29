#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $0267  sample the coin and service switches */
void j_0267(Board *b)
{
	switch (PC) {
		AT(0x0267, 13)    A = load_byte(b, CREDITS);
		AT(0x026A,  7)    compare(b, 0x99);
		AT(0x026C,  4)    rotate_left(b, F & CARRY);
		AT(0x026D, 13)    store_byte(b, COIN_LOCKOUT, A);
		AT(0x0270,  4)    rotate_right(b, F & CARRY);
		AT(0x0271,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0272, 13)    A = load_byte(b, IN0);
		AT(0x0275,  4)    B = A;
		EXT(0x0276,  8)   B = shift_left(b, B, B >> 7);
		AT(0x0278, 13)    A = load_byte(b, IN_SERVICE_HIST);
		AT(0x027B,  4)    rotate_left(b, F & CARRY);
		AT(0x027C,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		AT(0x027E, 13)    store_byte(b, IN_SERVICE_HIST, A);
		AT(0x0281,  7)    A = sub8(b, A, 0x0C, 0);
		AT(0x0283, 10)    WZ = 0x02DF; if (F & ZERO) { b->cycles_left -= 7; if (!invoke(j_02df, 0x0286)) return; }
		EXT(0x0286,  8)   B = shift_left(b, B, B >> 7);
		AT(0x0288, 13)    A = load_byte(b, IN_COIN2_HIST);
		AT(0x028B,  4)    rotate_left(b, F & CARRY);
		AT(0x028C,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		AT(0x028E, 13)    store_byte(b, IN_COIN2_HIST, A);
		AT(0x0291,  7)    A = sub8(b, A, 0x0C, 0);
		AT(0x0293, 10)    WZ = 0x029A; if (!(F & ZERO)) goto L029A;
		AT(0x0296, 10)    HL = COIN_COUNTER;
		AT(0x0299, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
	L029A:
		EXT(0x029A,  8)   B = shift_left(b, B, B >> 7);
		AT(0x029C, 13)    A = load_byte(b, IN_COIN1_HIST);
		AT(0x029F,  4)    rotate_left(b, F & CARRY);
		AT(0x02A0,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		AT(0x02A2, 13)    store_byte(b, IN_COIN1_HIST, A);
		AT(0x02A5,  7)    A = sub8(b, A, 0x0C, 0);
		AT(0x02A7,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x02A8, 10)    HL = COIN_COUNTER;
		AT(0x02AB, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x02AC, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $02AD  debounce the coin counter into credits */
void j_02ad(Board *b)
{
	switch (PC) {
		AT(0x02AD, 13)    A = load_byte(b, COIN_COUNTER);
		AT(0x02B0,  4)    F = logic_flags(A) | HALF;
		AT(0x02B1,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x02B2,  4)    B = A;
		AT(0x02B3, 13)    A = load_byte(b, COIN_COUNTER_TIMEOUT);
		AT(0x02B6,  4)    E = A;
		AT(0x02B7,  7)    compare(b, 0x00);
		AT(0x02B9, 10)    WZ = 0x02C4; if (!(F & ZERO)) goto L02C4;
		AT(0x02BC,  7)    A = 0x01;
		AT(0x02BE, 13)    store_byte(b, COIN_COUNTER_OUT, A);
		AT(0x02C1, 17)    if (!invoke(j_02df, 0x02C4)) return;
	L02C4:
		AT(0x02C4,  4)    A = E;
		AT(0x02C5,  7)    compare(b, 0x08);
		AT(0x02C7, 10)    WZ = 0x02CE; if (!(F & ZERO)) goto L02CE;
		AT(0x02CA,  4)    A = 0; F = ZERO | PV;
		AT(0x02CB, 13)    store_byte(b, COIN_COUNTER_OUT, A);
	L02CE:
		AT(0x02CE,  4)    E = increment(b, E);
		AT(0x02CF,  4)    A = E;
		AT(0x02D0, 13)    store_byte(b, COIN_COUNTER_TIMEOUT, A);
		AT(0x02D3,  7)    A = sub8(b, A, 0x10, 0);
		AT(0x02D5,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x02D6, 13)    store_byte(b, COIN_COUNTER_TIMEOUT, A);
		AT(0x02D9,  4)    B = decrement(b, B);
		AT(0x02DA,  4)    A = B;
		AT(0x02DB, 13)    store_byte(b, COIN_COUNTER, A);
		AT(0x02DE, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $02DF  turn inserted coins into credits */
void j_02df(Board *b)
{
	switch (PC) {
		AT(0x02DF, 13)    A = load_byte(b, DIP_COINS_PER_CREDIT);
		AT(0x02E2, 10)    HL = COINS_INSERTED;
		AT(0x02E5, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x02E6,  7)    A = sub8(b, A, mem_read(b, HL), 0);
		AT(0x02E7,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x02E8,  7)    mem_write(b, HL, A);
		AT(0x02E9, 13)    A = load_byte(b, DIP_CREDITS_PER_COIN);
		AT(0x02EC, 10)    HL = CREDITS;
		AT(0x02EF,  7)    A = add8(b, A, mem_read(b, HL), 0);
		AT(0x02F0,  4)    decimal_adjust(b);
		AT(0x02F1, 10)    WZ = 0x02F6; if (!(F & CARRY)) goto L02F6;
		AT(0x02F4,  7)    A = 0x99;
	L02F6:
		AT(0x02F6,  7)    mem_write(b, HL, A);
		AT(0x02F7, 10)    HL = CH1_E_NUM;
		EXT(0x02FA, 15)   mem_write(b, HL, mem_read(b, HL) | 0x02);
		AT(0x02FC, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $02FD  blink the start lamps and the 1UP / 2UP labels */
void j_02fd(Board *b)
{
	switch (PC) {
		AT(0x02FD, 10)    HL = COIN_BLINK_COUNTER;
		AT(0x0300, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0301,  7)    A = mem_read(b, HL);
		AT(0x0302,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		AT(0x0304,  7)    if (relative_branch(b, 0x0325, !(F & ZERO))) goto L0325;
		AT(0x0306,  7)    A = mem_read(b, HL);
		AT(0x0307,  4)    rotate_right(b, A & 1);
		AT(0x0308,  4)    rotate_right(b, A & 1);
		AT(0x0309,  4)    rotate_right(b, A & 1);
		AT(0x030A,  4)    rotate_right(b, A & 1);
		AT(0x030B,  4)    B = A;
		AT(0x030C, 13)    A = load_byte(b, START_BUTTON_WAIT);
		AT(0x030F,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x0310,  4)    A |= B; F = logic_flags(A);
		AT(0x0311,  4)    C = A;
		AT(0x0312, 13)    A = load_byte(b, CREDITS);
		AT(0x0315,  7)    A = sub8(b, A, 0x01, 0);
		AT(0x0317,  7)    if (relative_branch(b, 0x031B, !(F & CARRY))) goto L031B;
		AT(0x0319,  4)    A = 0; F = ZERO | PV;
		AT(0x031A,  4)    C = A;
	L031B:
		AT(0x031B,  7)    if (relative_branch(b, 0x031E, F & ZERO)) goto L031E;
		AT(0x031D,  4)    A = C;
	L031E:
		AT(0x031E, 13)    store_byte(b, P2_LAMP, A);
		AT(0x0321,  4)    A = C;
		AT(0x0322, 13)    store_byte(b, P1_LAMP, A);
	L0325:
		INDEX(0x0325, 14) IX = 0x43D8;
		INDEX(0x0329, 14) IY = 0x43C5;
		AT(0x032D, 13)    A = load_byte(b, GAME_MODE);
		AT(0x0330,  7)    compare(b, 0x03);
		AT(0x0332, 10)    WZ = 0x0344; if (F & ZERO) goto L0344;
		AT(0x0335, 13)    A = load_byte(b, GAME_MODE_SUB2);
		AT(0x0338,  7)    compare(b, 0x02);
		AT(0x033A, 10)    WZ = 0x0344; if (!(F & CARRY)) goto L0344;
		AT(0x033D, 17)    if (!invoke(j_0369, 0x0340)) return;
		AT(0x0340, 17)    if (!invoke(j_0376, 0x0343)) return;
		AT(0x0343, 10)    PC = WZ = pop(b); return;
	L0344:
		AT(0x0344, 13)    A = load_byte(b, PLAYER_NUMBER);
		AT(0x0347,  4)    F = logic_flags(A) | HALF;
		AT(0x0348, 13)    A = load_byte(b, COIN_BLINK_COUNTER);
		AT(0x034B, 10)    WZ = 0x0359; if (!(F & ZERO)) goto L0359;
		EXT(0x034E,  8)   test_bit(b, A, 0x10, A);
		AT(0x0350, 10)    WZ = 0x0369; if (F & ZERO) { b->cycles_left -= 7; if (!invoke(j_0369, 0x0353)) return; }
		AT(0x0353, 10)    WZ = 0x0383; if (!(F & ZERO)) { b->cycles_left -= 7; if (!invoke(j_0383, 0x0356)) return; }
		AT(0x0356, 10)    WZ = 0x0361; goto L0361;
	L0359:
		EXT(0x0359,  8)   test_bit(b, A, 0x10, A);
		AT(0x035B, 10)    WZ = 0x0376; if (F & ZERO) { b->cycles_left -= 7; if (!invoke(j_0376, 0x035E)) return; }
		AT(0x035E, 10)    WZ = 0x0390; if (!(F & ZERO)) { b->cycles_left -= 7; if (!invoke(j_0390, 0x0361)) return; }
	L0361:
		AT(0x0361, 13)    A = load_byte(b, NUM_PLAYERS);
		AT(0x0364,  4)    F = logic_flags(A) | HALF;
		AT(0x0365, 10)    WZ = 0x0390; if (F & ZERO) { b->cycles_left -= 7; if (!invoke(j_0390, 0x0368)) return; }
		AT(0x0368, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0369  draw "1UP" */
void j_0369(Board *b)
{
	switch (PC) {
		INDEX(0x0369, 19) WZ = (uint16_t)(IX + 0); mem_write(b, WZ, 0x50);
		INDEX(0x036D, 19) WZ = (uint16_t)(IX + 1); mem_write(b, WZ, 0x55);
		INDEX(0x0371, 19) WZ = (uint16_t)(IX + 2); mem_write(b, WZ, 0x31);
		AT(0x0375, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0376  draw "2UP" */
void j_0376(Board *b)
{
	switch (PC) {
		INDEX(0x0376, 19) WZ = (uint16_t)(IY + 0); mem_write(b, WZ, 0x50);
		INDEX(0x037A, 19) WZ = (uint16_t)(IY + 1); mem_write(b, WZ, 0x55);
		INDEX(0x037E, 19) WZ = (uint16_t)(IY + 2); mem_write(b, WZ, 0x32);
		AT(0x0382, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0383  clear "1UP" */
void j_0383(Board *b)
{
	switch (PC) {
		INDEX(0x0383, 19) WZ = (uint16_t)(IX + 0); mem_write(b, WZ, 0x40);
		INDEX(0x0387, 19) WZ = (uint16_t)(IX + 1); mem_write(b, WZ, 0x40);
		INDEX(0x038B, 19) WZ = (uint16_t)(IX + 2); mem_write(b, WZ, 0x40);
		AT(0x038F, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0390  clear "2UP" */
void j_0390(Board *b)
{
	switch (PC) {
		INDEX(0x0390, 19) WZ = (uint16_t)(IY + 0); mem_write(b, WZ, 0x40);
		INDEX(0x0394, 19) WZ = (uint16_t)(IY + 1); mem_write(b, WZ, 0x40);
		INDEX(0x0398, 19) WZ = (uint16_t)(IY + 2); mem_write(b, WZ, 0x40);
		AT(0x039C, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
