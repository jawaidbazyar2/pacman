#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $3000  power-on self-test */
void j_3000(Board *b)
{
	switch (PC) {
		AT(0x3000, 10)    HL = 0x0000;
	L3003:
		AT(0x3003, 10)    BC = 0x1000;
		do {
			AT(0x3006, 13)    store_byte(b, WATCHDOG, A);
		L3009:
			AT(0x3009,  4)    A = C;
			AT(0x300A,  7)    A = add8(b, A, mem_read(b, HL), 0);
			AT(0x300B,  4)    C = A;
			AT(0x300C,  4)    A = L;
			AT(0x300D,  7)    A = add8(b, A, 0x02, 0);
			AT(0x300F,  4)    L = A;
			AT(0x3010,  7)    compare(b, 0x02);
			AT(0x3012, 10)    WZ = 0x3009; if (!(F & CARRY)) goto L3009;
			AT(0x3015,  4)    H = increment(b, H);
			AT(0x3016,  8)    relative_branch(b, 0x3006, --B);
		} while (B);
		AT(0x3018,  4)    A = C;
		AT(0x3019,  4)    F = logic_flags(A) | HALF;
		AT(0x301A,  7)    if (relative_branch(b, 0x3031, !(F & ZERO))) goto L3031;
		AT(0x301C, 13)    store_byte(b, COIN_COUNTER_OUT, A);
		AT(0x301F,  4)    A = H;
		AT(0x3020,  7)    compare(b, 0x30);
		AT(0x3022, 10)    WZ = 0x3003; if (!(F & ZERO)) goto L3003;
		AT(0x3025,  7)    H = 0x00;
		AT(0x3027,  4)    L = increment(b, L);
		AT(0x3028,  4)    A = L;
		AT(0x3029,  7)    compare(b, 0x02);
		AT(0x302B, 10)    WZ = 0x3003; if (F & CARRY) goto L3003;
		AT(0x302E, 10)    WZ = 0x3042; PC = j_3042_addr; return;
	L3031:
		AT(0x3031,  4)    H = decrement(b, H);
		AT(0x3032,  4)    A = H;
		AT(0x3033,  7)    A &= 0xF0; F = logic_flags(A) | HALF;
		AT(0x3035, 13)    store_byte(b, COIN_COUNTER_OUT, A);
		AT(0x3038,  4)    rotate_right(b, A & 1);
		AT(0x3039,  4)    rotate_right(b, A & 1);
		AT(0x303A,  4)    rotate_right(b, A & 1);
		AT(0x303B,  4)    rotate_right(b, A & 1);
		AT(0x303C,  4)    E = A;
		AT(0x303D,  7)    B = 0x00;
		AT(0x303F, 10)    WZ = 0x30BD; PC = j_30bd_addr; return;
	default: missing_routine(b);
	}
}

/* $3042  test alternating RAM patterns using the ROM stack table */
void j_3042(Board *b)
{
	switch (PC) {
		AT(0x3042, 10)    SP = 0x3154;
	L3045:
		AT(0x3045,  7)    B = 0xFF;
		do {
			AT(0x3047, 10)    HL = pop(b);
			AT(0x3048, 10)    DE = pop(b);
			AT(0x3049,  4)    C = B;
		L304A:
			AT(0x304A, 13)    store_byte(b, WATCHDOG, A);
		L304D:
			AT(0x304D,  4)    A = C;
			AT(0x304E,  4)    A &= E; F = logic_flags(A) | HALF;
			AT(0x304F,  7)    mem_write(b, HL, A);
			AT(0x3050,  7)    A = add8(b, A, 0x33, 0);
			AT(0x3052,  4)    C = A;
			AT(0x3053,  4)    L = increment(b, L);
			AT(0x3054,  4)    A = L;
			AT(0x3055,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
			AT(0x3057, 10)    WZ = 0x304D; if (!(F & ZERO)) goto L304D;
			AT(0x305A,  4)    A = C;
			AT(0x305B,  4)    A = add8(b, A, A, 0);
			AT(0x305C,  4)    A = add8(b, A, A, 0);
			AT(0x305D,  4)    A = add8(b, A, C, 0);
			AT(0x305E,  7)    A = add8(b, A, 0x31, 0);
			AT(0x3060,  4)    C = A;
			AT(0x3061,  4)    A = L;
			AT(0x3062,  4)    F = logic_flags(A) | HALF;
			AT(0x3063, 10)    WZ = 0x304D; if (!(F & ZERO)) goto L304D;
			AT(0x3066,  4)    H = increment(b, H);
			AT(0x3067,  4)    D = decrement(b, D);
			AT(0x3068, 10)    WZ = 0x304A; if (!(F & ZERO)) goto L304A;
			AT(0x306B,  6)    --SP;
			AT(0x306C,  6)    --SP;
			AT(0x306D,  6)    --SP;
			AT(0x306E,  6)    --SP;
			AT(0x306F, 10)    HL = pop(b);
			AT(0x3070, 10)    DE = pop(b);
			AT(0x3071,  4)    C = B;
		L3072:
			AT(0x3072, 13)    store_byte(b, WATCHDOG, A);
		L3075:
			AT(0x3075,  4)    A = C;
			AT(0x3076,  4)    A &= E; F = logic_flags(A) | HALF;
			AT(0x3077,  4)    C = A;
			AT(0x3078,  7)    A = mem_read(b, HL);
			AT(0x3079,  4)    A &= E; F = logic_flags(A) | HALF;
			AT(0x307A,  4)    compare(b, C);
			AT(0x307B, 10)    WZ = 0x30B5; if (!(F & ZERO)) goto L30B5;
			AT(0x307E,  7)    A = add8(b, A, 0x33, 0);
			AT(0x3080,  4)    C = A;
			AT(0x3081,  4)    L = increment(b, L);
			AT(0x3082,  4)    A = L;
			AT(0x3083,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
			AT(0x3085, 10)    WZ = 0x3075; if (!(F & ZERO)) goto L3075;
			AT(0x3088,  4)    A = C;
			AT(0x3089,  4)    A = add8(b, A, A, 0);
			AT(0x308A,  4)    A = add8(b, A, A, 0);
			AT(0x308B,  4)    A = add8(b, A, C, 0);
			AT(0x308C,  7)    A = add8(b, A, 0x31, 0);
			AT(0x308E,  4)    C = A;
			AT(0x308F,  4)    A = L;
			AT(0x3090,  4)    F = logic_flags(A) | HALF;
			AT(0x3091, 10)    WZ = 0x3075; if (!(F & ZERO)) goto L3075;
			AT(0x3094,  4)    H = increment(b, H);
			AT(0x3095,  4)    D = decrement(b, D);
			AT(0x3096, 10)    WZ = 0x3072; if (!(F & ZERO)) goto L3072;
			AT(0x3099,  6)    --SP;
			AT(0x309A,  6)    --SP;
			AT(0x309B,  6)    --SP;
			AT(0x309C,  6)    --SP;
			AT(0x309D,  4)    A = B;
			AT(0x309E,  7)    A = sub8(b, A, 0x10, 0);
			AT(0x30A0,  4)    B = A;
			AT(0x30A1,  8)    relative_branch(b, 0x3047, --B);
		} while (B);
		AT(0x30A3, 10)    AF = pop(b);
		AT(0x30A4, 10)    DE = pop(b);
		AT(0x30A5,  7)    compare(b, 0x44);
		AT(0x30A7, 10)    WZ = 0x3045; if (!(F & ZERO)) goto L3045;
		AT(0x30AA,  4)    A = E;
		AT(0x30AB,  7)    A ^= 0xF0; F = logic_flags(A);
		AT(0x30AD, 10)    WZ = 0x3045; if (!(F & ZERO)) goto L3045;
		AT(0x30B0,  7)    B = 0x01;
		AT(0x30B2, 10)    WZ = 0x30BD; PC = j_30bd_addr; return;
	L30B5:
		AT(0x30B5,  4)    A = E;
		AT(0x30B6,  7)    A &= 0x01; F = logic_flags(A) | HALF;
		AT(0x30B8,  7)    A ^= 0x01; F = logic_flags(A);
		AT(0x30BA,  4)    E = A;
		AT(0x30BB,  7)    B = 0x00;
		PC = j_30bd_addr; return;
	default: missing_routine(b);
	}
}

/* $30BD  display the diagnostic result */
void j_30bd(Board *b)
{
	switch (PC) {
		AT(0x30BD, 10)    SP = STACK_TOP;
		AT(0x30C0,  4)    swap16(&BC, &b->cpu.bc2); swap16(&DE, &b->cpu.de2); swap16(&HL, &b->cpu.hl2);
		AT(0x30C1, 10)    HL = 0x4C00;
		AT(0x30C4,  7)    B = 0x04;
		do {
			AT(0x30C6, 13)    store_byte(b, WATCHDOG, A);
		L30C9:
			AT(0x30C9, 10)    mem_write(b, HL, 0x00);
			AT(0x30CB,  4)    L = increment(b, L);
			AT(0x30CC,  7)    if (relative_branch(b, 0x30C9, !(F & ZERO))) goto L30C9;
			AT(0x30CE,  4)    H = increment(b, H);
			AT(0x30CF,  8)    relative_branch(b, 0x30C6, --B);
		} while (B);
		AT(0x30D1, 10)    HL = TILE_RAM;
		AT(0x30D4,  7)    B = 0x04;
		do {
			AT(0x30D6, 13)    store_byte(b, WATCHDOG, A);
			AT(0x30D9,  7)    A = 0x40;
		L30DB:
			AT(0x30DB,  7)    mem_write(b, HL, A);
			AT(0x30DC,  4)    L = increment(b, L);
			AT(0x30DD,  7)    if (relative_branch(b, 0x30DB, !(F & ZERO))) goto L30DB;
			AT(0x30DF,  4)    H = increment(b, H);
			AT(0x30E0,  8)    relative_branch(b, 0x30D6, --B);
		} while (B);
		AT(0x30E2,  7)    B = 0x04;
		do {
			AT(0x30E4, 13)    store_byte(b, WATCHDOG, A);
			AT(0x30E7,  7)    A = 0x0F;
		L30E9:
			AT(0x30E9,  7)    mem_write(b, HL, A);
			AT(0x30EA,  4)    L = increment(b, L);
			AT(0x30EB,  7)    if (relative_branch(b, 0x30E9, !(F & ZERO))) goto L30E9;
			AT(0x30ED,  4)    H = increment(b, H);
			AT(0x30EE,  8)    relative_branch(b, 0x30E4, --B);
		} while (B);
		AT(0x30F0,  4)    swap16(&BC, &b->cpu.bc2); swap16(&DE, &b->cpu.de2); swap16(&HL, &b->cpu.hl2);
		AT(0x30F1,  8)    if (relative_branch(b, 0x30FB, --B)) goto L30FB;
		AT(0x30F3,  7)    B = 0x23;
		AT(0x30F5, 17)    if (!invoke(j_2c5e, 0x30F8)) return;
		AT(0x30F8, 10)    WZ = 0x3174; PC = j_3174_addr; return;
	L30FB:
		AT(0x30FB,  4)    A = E;
		AT(0x30FC,  7)    A = add8(b, A, 0x30, 0);
		AT(0x30FE, 13)    store_byte(b, 0x4184, A);
		AT(0x3101, 11)    push(b, BC);
		AT(0x3102, 11)    push(b, HL);
		AT(0x3103,  7)    B = 0x24;
		AT(0x3105, 17)    if (!invoke(j_2c5e, 0x3108)) return;
		AT(0x3108, 10)    HL = pop(b);
		AT(0x3109,  4)    A = H;
		AT(0x310A,  7)    compare(b, 0x40);
		AT(0x310C, 16)    HL = load_pair(b, 0x316C);
		AT(0x310F,  7)    if (relative_branch(b, 0x3122, F & CARRY)) goto L3122;
		AT(0x3111,  7)    compare(b, 0x4C);
		AT(0x3113, 16)    HL = load_pair(b, 0x316E);
		AT(0x3116,  7)    if (relative_branch(b, 0x3122, !(F & CARRY))) goto L3122;
		AT(0x3118,  7)    compare(b, 0x44);
		AT(0x311A, 16)    HL = load_pair(b, 0x3170);
		AT(0x311D,  7)    if (relative_branch(b, 0x3122, F & CARRY)) goto L3122;
		AT(0x311F, 16)    HL = load_pair(b, 0x3172);
	L3122:
		AT(0x3122,  4)    A = L;
		AT(0x3123, 13)    store_byte(b, 0x4204, A);
		AT(0x3126,  4)    A = H;
		AT(0x3127, 13)    store_byte(b, 0x4264, A);
		AT(0x312A, 13)    A = load_byte(b, IN0);
		AT(0x312D,  4)    B = A;
		AT(0x312E, 13)    A = load_byte(b, IN1);
		AT(0x3131,  4)    A |= B; F = logic_flags(A);
		AT(0x3132,  7)    A &= 0x01; F = logic_flags(A) | HALF;
		AT(0x3134,  7)    if (relative_branch(b, 0x3147, !(F & ZERO))) goto L3147;
		AT(0x3136, 10)    BC = pop(b);
		AT(0x3137,  4)    A = C;
		AT(0x3138,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		AT(0x313A,  4)    B = A;
		AT(0x313B,  4)    A = C;
		AT(0x313C,  7)    A &= 0xF0; F = logic_flags(A) | HALF;
		AT(0x313E,  4)    rotate_right(b, A & 1);
		AT(0x313F,  4)    rotate_right(b, A & 1);
		AT(0x3140,  4)    rotate_right(b, A & 1);
		AT(0x3141,  4)    rotate_right(b, A & 1);
		AT(0x3142,  4)    C = A;
		EXT(0x3143, 20)   store_pair(b, 0x4185, BC);
	L3147:
		AT(0x3147, 13)    store_byte(b, WATCHDOG, A);
		AT(0x314A, 13)    A = load_byte(b, IN1);
		AT(0x314D,  7)    A &= 0x10; F = logic_flags(A) | HALF;
		AT(0x314F,  7)    if (relative_branch(b, 0x3147, F & ZERO)) goto L3147;
		AT(0x3151, 10)    WZ = 0x230B; PC = j_230b_addr; return;
	default: missing_routine(b);
	}
}

/* $3174  leave startup tests and install the game interrupt vector */
void j_3174(Board *b)
{
	switch (PC) {
		AT(0x3174, 10)    HL = COIN_LOCKOUT;
		AT(0x3177,  7)    A = 0x01;
	L3179:
		AT(0x3179,  7)    mem_write(b, HL, A);
		AT(0x317A,  4)    L = decrement(b, L);
		AT(0x317B,  7)    if (relative_branch(b, 0x3179, !(F & ZERO))) goto L3179;
		AT(0x317D,  4)    A = 0; F = ZERO | PV;
		AT(0x317E, 13)    store_byte(b, FLIP_SCREEN, A);
		AT(0x3181,  7)    A = sub8(b, A, 0x04, 0);
		AT(0x3183, 11)    b->irq_vector = A; WZ = store_address(A, 0);
		AT(0x3185, 10)    SP = STACK_TOP;
		PC = j_3188_addr; return;
	default: missing_routine(b);
	}
}

/* $3188  read switches on the service screen */
void j_3188(Board *b)
{
	switch (PC) {
	L3188:
		AT(0x3188, 13)    store_byte(b, WATCHDOG, A);
		AT(0x318B,  4)    A = 0; F = ZERO | PV;
		AT(0x318C, 13)    store_byte(b, GAME_MODE, A);
		AT(0x318F,  4)    A = increment(b, A);
		AT(0x3190, 13)    store_byte(b, GAME_MODE_SUB0, A);
		AT(0x3193, 13)    store_byte(b, IRQ_MASK, A);
		AT(0x3196,  4)    b->cpu.iff1 = b->cpu.iff2 = b->ei_delay = 1;
		AT(0x3197, 13)    A = load_byte(b, IN0);
		AT(0x319A,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x319B,  4)    B = A;
		AT(0x319C,  7)    A &= 0xE0; F = logic_flags(A) | HALF;
		AT(0x319E,  7)    if (relative_branch(b, 0x31A5, F & ZERO)) goto L31A5;
		AT(0x31A0,  7)    A = 0x02;
		AT(0x31A2, 13)    store_byte(b, CH1_E_NUM, A);
	L31A5:
		AT(0x31A5, 13)    A = load_byte(b, IN1);
		AT(0x31A8,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x31A9,  4)    C = A;
		AT(0x31AA,  7)    A &= 0x60; F = logic_flags(A) | HALF;
		AT(0x31AC,  7)    if (relative_branch(b, 0x31B3, F & ZERO)) goto L31B3;
		AT(0x31AE,  7)    A = 0x01;
		AT(0x31B0, 13)    store_byte(b, CH1_E_NUM, A);
	L31B3:
		AT(0x31B3,  4)    A = B;
		AT(0x31B4,  4)    A |= C; F = logic_flags(A);
		AT(0x31B5,  7)    A &= 0x01; F = logic_flags(A) | HALF;
		AT(0x31B7,  7)    if (relative_branch(b, 0x31BE, F & ZERO)) goto L31BE;
		AT(0x31B9,  7)    A = 0x08;
		AT(0x31BB, 13)    store_byte(b, CH3_E_NUM, A);
	L31BE:
		AT(0x31BE,  4)    A = B;
		AT(0x31BF,  4)    A |= C; F = logic_flags(A);
		AT(0x31C0,  7)    A &= 0x02; F = logic_flags(A) | HALF;
		AT(0x31C2,  7)    if (relative_branch(b, 0x31C9, F & ZERO)) goto L31C9;
		AT(0x31C4,  7)    A = 0x04;
		AT(0x31C6, 13)    store_byte(b, CH3_E_NUM, A);
	L31C9:
		AT(0x31C9,  4)    A = B;
		AT(0x31CA,  4)    A |= C; F = logic_flags(A);
		AT(0x31CB,  7)    A &= 0x04; F = logic_flags(A) | HALF;
		AT(0x31CD,  7)    if (relative_branch(b, 0x31D4, F & ZERO)) goto L31D4;
		AT(0x31CF,  7)    A = 0x10;
		AT(0x31D1, 13)    store_byte(b, CH3_E_NUM, A);
	L31D4:
		AT(0x31D4,  4)    A = B;
		AT(0x31D5,  4)    A |= C; F = logic_flags(A);
		AT(0x31D6,  7)    A &= 0x08; F = logic_flags(A) | HALF;
		AT(0x31D8,  7)    if (relative_branch(b, 0x31DF, F & ZERO)) goto L31DF;
		AT(0x31DA,  7)    A = 0x20;
		AT(0x31DC, 13)    store_byte(b, CH3_E_NUM, A);
	L31DF:
		AT(0x31DF, 13)    A = load_byte(b, DSW1);
		AT(0x31E2,  7)    A &= 0x03; F = logic_flags(A) | HALF;
		AT(0x31E4,  7)    A = add8(b, A, 0x25, 0);
		AT(0x31E6,  4)    B = A;
		AT(0x31E7, 17)    if (!invoke(j_2c5e, 0x31EA)) return;
		AT(0x31EA, 13)    A = load_byte(b, DSW1);
		AT(0x31ED,  4)    rotate_right(b, A & 1);
		AT(0x31EE,  4)    rotate_right(b, A & 1);
		AT(0x31EF,  4)    rotate_right(b, A & 1);
		AT(0x31F0,  4)    rotate_right(b, A & 1);
		AT(0x31F1,  7)    A &= 0x03; F = logic_flags(A) | HALF;
		AT(0x31F3,  7)    compare(b, 0x03);
		AT(0x31F5,  7)    if (relative_branch(b, 0x31FF, !(F & ZERO))) goto L31FF;
		AT(0x31F7,  7)    B = 0x2A;
		AT(0x31F9, 17)    if (!invoke(j_2c5e, 0x31FC)) return;
		AT(0x31FC, 10)    WZ = 0x321C; goto L321C;
	L31FF:
		AT(0x31FF,  4)    rotate_left(b, A >> 7);
		AT(0x3200,  4)    E = A;
		AT(0x3201, 11)    push(b, DE);
		AT(0x3202,  7)    B = 0x2B;
		AT(0x3204, 17)    if (!invoke(j_2c5e, 0x3207)) return;
		AT(0x3207,  7)    B = 0x2E;
		AT(0x3209, 17)    if (!invoke(j_2c5e, 0x320C)) return;
		AT(0x320C, 10)    DE = pop(b);
		AT(0x320D,  7)    D = 0x00;
		AT(0x320F, 10)    HL = 0x32F9;
		AT(0x3212, 11)    HL = add16(b, HL, DE);
		AT(0x3213,  7)    A = mem_read(b, HL);
		AT(0x3214, 13)    store_byte(b, 0x422A, A);
		AT(0x3217,  6)    ++HL;
		AT(0x3218,  7)    A = mem_read(b, HL);
		AT(0x3219, 13)    store_byte(b, 0x424A, A);
	L321C:
		AT(0x321C, 13)    A = load_byte(b, DSW1);
		AT(0x321F,  4)    rotate_right(b, A & 1);
		AT(0x3220,  4)    rotate_right(b, A & 1);
		AT(0x3221,  7)    A &= 0x03; F = logic_flags(A) | HALF;
		AT(0x3223,  7)    A = add8(b, A, 0x31, 0);
		AT(0x3225,  7)    compare(b, 0x34);
		AT(0x3227,  7)    if (relative_branch(b, 0x322A, !(F & ZERO))) goto L322A;
		AT(0x3229,  4)    A = increment(b, A);
	L322A:
		AT(0x322A, 13)    store_byte(b, 0x420C, A);
		AT(0x322D,  7)    B = 0x29;
		AT(0x322F, 17)    if (!invoke(j_2c5e, 0x3232)) return;
		AT(0x3232, 13)    A = load_byte(b, IN1);
		AT(0x3235,  4)    rotate_left(b, A >> 7);
		AT(0x3236,  7)    A &= 0x01; F = logic_flags(A) | HALF;
		AT(0x3238,  7)    A = add8(b, A, 0x2C, 0);
		AT(0x323A,  4)    B = A;
		AT(0x323B, 17)    if (!invoke(j_2c5e, 0x323E)) return;
		AT(0x323E, 13)    A = load_byte(b, IN1);
		AT(0x3241,  7)    A &= 0x10; F = logic_flags(A) | HALF;
		AT(0x3243, 10)    WZ = 0x3188; if (F & ZERO) goto L3188;
		AT(0x3246,  4)    A = 0; F = ZERO | PV;
		AT(0x3247, 13)    store_byte(b, IRQ_MASK, A);
		PC = j_324a_addr; return;
	default: missing_routine(b);
	}
}

/* $324A  run the display and joystick tests */
void j_324a(Board *b)
{
	switch (PC) {
		AT(0x324A,  4)    b->cpu.iff1 = b->cpu.iff2 = 0;
		AT(0x324B, 10)    HL = COIN_COUNTER_OUT;
		AT(0x324E,  4)    A = 0; F = ZERO | PV;
	L324F:
		AT(0x324F,  7)    mem_write(b, HL, A);
		AT(0x3250,  4)    L = decrement(b, L);
		AT(0x3251,  7)    if (relative_branch(b, 0x324F, !(F & ZERO))) goto L324F;
		AT(0x3253, 10)    SP = 0x3AE2;
		AT(0x3256,  7)    B = 0x03;
		do {
			AT(0x3258,  4)    swap16(&BC, &b->cpu.bc2); swap16(&DE, &b->cpu.de2); swap16(&HL, &b->cpu.hl2);
			AT(0x3259, 10)    HL = pop(b);
			AT(0x325A, 10)    DE = pop(b);
		L325B:
			AT(0x325B, 13)    store_byte(b, WATCHDOG, A);
			AT(0x325E, 10)    BC = pop(b);
			do {
				AT(0x325F,  7)    A = 0x3C;
				AT(0x3261,  7)    mem_write(b, HL, A);
				AT(0x3262,  6)    ++HL;
				AT(0x3263,  7)    mem_write(b, HL, D);
				AT(0x3264,  6)    ++HL;
				AT(0x3265,  8)    relative_branch(b, 0x325F, --B);
			} while (B);
			AT(0x3267,  6)    --SP;
			AT(0x3268,  6)    --SP;
			AT(0x3269, 10)    BC = pop(b);
			do {
				AT(0x326A,  7)    mem_write(b, HL, C);
				AT(0x326B,  6)    ++HL;
				AT(0x326C,  7)    A = 0x3F;
				AT(0x326E,  7)    mem_write(b, HL, A);
				AT(0x326F,  6)    ++HL;
				AT(0x3270,  8)    relative_branch(b, 0x326A, --B);
			} while (B);
			AT(0x3272,  6)    --SP;
			AT(0x3273,  6)    --SP;
			AT(0x3274,  4)    E = decrement(b, E);
			AT(0x3275, 10)    WZ = 0x325B; if (!(F & ZERO)) goto L325B;
			AT(0x3278, 10)    AF = pop(b);
			AT(0x3279,  4)    swap16(&BC, &b->cpu.bc2); swap16(&DE, &b->cpu.de2); swap16(&HL, &b->cpu.hl2);
			AT(0x327A,  8)    relative_branch(b, 0x3258, --B);
		} while (B);
		AT(0x327C, 10)    SP = STACK_TOP;
		AT(0x327F,  7)    B = 0x08;
		do {
			AT(0x3281, 17)    if (!invoke(j_32ed, 0x3284)) return;
			AT(0x3284,  8)    relative_branch(b, 0x3281, --B);
		} while (B);
	L3286:
		AT(0x3286, 13)    store_byte(b, WATCHDOG, A);
		AT(0x3289, 13)    A = load_byte(b, IN1);
		AT(0x328C,  7)    A &= 0x10; F = logic_flags(A) | HALF;
		AT(0x328E,  7)    if (relative_branch(b, 0x3286, F & ZERO)) goto L3286;
		AT(0x3290, 13)    A = load_byte(b, IN1);
		AT(0x3293,  7)    A &= 0x60; F = logic_flags(A) | HALF;
		AT(0x3295, 10)    WZ = 0x234B; if (!(F & ZERO)) { PC = j_234b_addr; return; }
		AT(0x3298,  7)    B = 0x08;
		do {
			AT(0x329A, 17)    if (!invoke(j_32ed, 0x329D)) return;
			AT(0x329D,  8)    relative_branch(b, 0x329A, --B);
		} while (B);
		AT(0x329F, 13)    A = load_byte(b, IN1);
		AT(0x32A2,  7)    A &= 0x10; F = logic_flags(A) | HALF;
		AT(0x32A4, 10)    WZ = 0x234B; if (!(F & ZERO)) { PC = j_234b_addr; return; }
		AT(0x32A7,  7)    E = 0x01;
	L32A9:
		AT(0x32A9,  7)    B = 0x04;
		do {
		L32AB:
			AT(0x32AB, 13)    store_byte(b, WATCHDOG, A);
			AT(0x32AE, 17)    if (!invoke(j_32ed, 0x32B1)) return;
			AT(0x32B1, 13)    A = load_byte(b, IN0);
			AT(0x32B4,  4)    A &= E; F = logic_flags(A) | HALF;
			AT(0x32B5,  7)    if (relative_branch(b, 0x32AB, !(F & ZERO))) goto L32AB;
		L32B7:
			AT(0x32B7, 17)    if (!invoke(j_32ed, 0x32BA)) return;
			AT(0x32BA, 13)    store_byte(b, WATCHDOG, A);
			AT(0x32BD, 13)    A = load_byte(b, IN0);
			AT(0x32C0,  7)    A ^= 0xFF; F = logic_flags(A);
			AT(0x32C2,  7)    if (relative_branch(b, 0x32B7, !(F & ZERO))) goto L32B7;
			AT(0x32C4,  8)    relative_branch(b, 0x32AB, --B);
		} while (B);
		EXT(0x32C6,  8)   E = shift_left(b, E, E >> 7);
		AT(0x32C8,  4)    A = E;
		AT(0x32C9,  7)    compare(b, 0x10);
		AT(0x32CB, 10)    WZ = 0x32A9; if (F & CARRY) goto L32A9;
		AT(0x32CE, 10)    HL = TILE_RAM;
		AT(0x32D1,  7)    B = 0x04;
		do {
			AT(0x32D3,  7)    A = 0x40;
		L32D5:
			AT(0x32D5,  7)    mem_write(b, HL, A);
			AT(0x32D6,  4)    L = increment(b, L);
			AT(0x32D7,  7)    if (relative_branch(b, 0x32D5, !(F & ZERO))) goto L32D5;
			AT(0x32D9,  4)    H = increment(b, H);
			AT(0x32DA,  8)    relative_branch(b, 0x32D3, --B);
		} while (B);
		AT(0x32DC, 17)    if (!invoke(j_3af4, 0x32DF)) return;
	L32DF:
		AT(0x32DF, 13)    store_byte(b, WATCHDOG, A);
		AT(0x32E2, 13)    A = load_byte(b, IN1);
		AT(0x32E5,  7)    A &= 0x10; F = logic_flags(A) | HALF;
		AT(0x32E7, 10)    WZ = 0x32DF; if (F & ZERO) goto L32DF;
		AT(0x32EA, 10)    WZ = 0x234B; PC = j_234b_addr; return;
	default: missing_routine(b);
	}
}

/* $32ED  pause used by the crosshatch and the Namco egg */
void j_32ed(Board *b)
{
	switch (PC) {
		AT(0x32ED, 13)    store_byte(b, WATCHDOG, A);
		AT(0x32F0, 10)    HL = 0x2800;
	L32F3:
		AT(0x32F3,  6)    --HL;
		AT(0x32F4,  4)    A = H;
		AT(0x32F5,  4)    A |= L; F = logic_flags(A);
		AT(0x32F6,  7)    if (relative_branch(b, 0x32F3, !(F & ZERO))) goto L32F3;
		AT(0x32F8, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $3AF4  draw the diagnostic pattern from a delta table */
void j_3af4(Board *b)
{
	switch (PC) {
		AT(0x3AF4, 10)    HL = 0x40A2;
		AT(0x3AF7, 10)    DE = 0x3A4F;
	L3AFA:
		AT(0x3AFA, 10)    mem_write(b, HL, 0x14);
		AT(0x3AFC,  7)    A = load_byte(b, DE);
		AT(0x3AFD,  4)    F = logic_flags(A) | HALF;
		AT(0x3AFE,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x3AFF,  6)    ++DE;
		AT(0x3B00,  4)    A = add8(b, A, L, 0);
		AT(0x3B01,  4)    L = A;
		AT(0x3B02, 10)    WZ = 0x3AFA; if (!(F & CARRY)) goto L3AFA;
		AT(0x3B05,  4)    H = increment(b, H);
		AT(0x3B06, 12)    WZ = 0x3AFA; goto L3AFA;
	default: missing_routine(b);
	}
}
