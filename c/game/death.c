#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $1291  play Pac-Man's death, one animation state per call */
void j_1291(Board *b)
{
	switch (PC) {
		AT(0x1291, 13)    A = load_byte(b, PAC_DEATH_ANIM);
		AT(0x1294, 11)    push(b, 0x1295); PC = WZ = 0x0020; return; /* 17 handlers */
	default: missing_routine(b);
	}
}

/* $12B7  count down before the death animation */
void j_12b7(Board *b)
{
	switch (PC) {
		AT(0x12B7, 16)    HL = load_pair(b, DEATH_COUNTER_LO);
		AT(0x12BA,  6)    ++HL;
		AT(0x12BB, 16)    store_pair(b, DEATH_COUNTER_LO, HL);
		AT(0x12BE, 10)    DE = 0x0078;
		AT(0x12C1,  4)    F = logic_flags(A) | HALF;
		EXT(0x12C2, 15)   HL = wide_carry(b, DE, 1);
		AT(0x12C4,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x12C5,  7)    A = 0x05;
		AT(0x12C7, 13)    store_byte(b, PAC_DEATH_ANIM, A);
		AT(0x12CA, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $12CB  start the death animation */
void j_12cb(Board *b)
{
	switch (PC) {
		AT(0x12CB, 10)    HL = 0x0000;
		AT(0x12CE, 17)    if (!invoke(j_267e, 0x12D1)) return;
		AT(0x12D1,  7)    A = 0x34;
		AT(0x12D3, 10)    DE = 0x00B4;
		PC = j_12d6_addr; return;
	default: missing_routine(b);
	}
}

/* $12D6  common death sprite timing */
void j_12d6(Board *b)
{
	switch (PC) {
		AT(0x12D6,  4)    C = A;
		AT(0x12D7, 13)    A = load_byte(b, DIP_COCKTAIL);
		AT(0x12DA,  4)    B = A;
		AT(0x12DB, 13)    A = load_byte(b, PLAYER_NUMBER);
		AT(0x12DE,  4)    A &= B; F = logic_flags(A) | HALF;
		AT(0x12DF,  7)    if (relative_branch(b, 0x12E5, F & ZERO)) goto L12E5;
		AT(0x12E1,  7)    A = 0xC0;
		AT(0x12E3,  4)    A |= C; F = logic_flags(A);
		AT(0x12E4,  4)    C = A;
	L12E5:
		AT(0x12E5,  4)    A = C;
		AT(0x12E6, 13)    store_byte(b, SPR_PAC_CODE, A);
		AT(0x12E9, 16)    HL = load_pair(b, DEATH_COUNTER_LO);
		AT(0x12EC,  6)    ++HL;
		AT(0x12ED, 16)    store_pair(b, DEATH_COUNTER_LO, HL);
		AT(0x12F0,  4)    F = logic_flags(A) | HALF;
		EXT(0x12F1, 15)   HL = wide_carry(b, DE, 1);
		AT(0x12F3,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x12F4, 10)    HL = PAC_DEATH_ANIM;
		AT(0x12F7, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x12F8, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $12F9  death animation state 6 */
void j_12f9(Board *b)
{
	switch (PC) {
		AT(0x12F9, 10)    HL = CH3_E_NUM;
		EXT(0x12FC, 15)   mem_write(b, HL, mem_read(b, HL) | 0x10);
		AT(0x12FE,  7)    A = 0x35;
		AT(0x1300, 10)    DE = 0x00C3;
		AT(0x1303, 10)    WZ = 0x12D6; PC = j_12d6_addr; return;
	default: missing_routine(b);
	}
}

/* $1306  death animation state 7 */
void j_1306(Board *b)
{
	switch (PC) {
		AT(0x1306,  7)    A = 0x36;
		AT(0x1308, 10)    DE = 0x00D2;
		AT(0x130B, 10)    WZ = 0x12D6; PC = j_12d6_addr; return;
	default: missing_routine(b);
	}
}

/* $130E  death animation state 8 */
void j_130e(Board *b)
{
	switch (PC) {
		AT(0x130E,  7)    A = 0x37;
		AT(0x1310, 10)    DE = 0x00E1;
		AT(0x1313, 10)    WZ = 0x12D6; PC = j_12d6_addr; return;
	default: missing_routine(b);
	}
}

/* $1316  death animation state 9 */
void j_1316(Board *b)
{
	switch (PC) {
		AT(0x1316,  7)    A = 0x38;
		AT(0x1318, 10)    DE = 0x00F0;
		AT(0x131B, 10)    WZ = 0x12D6; PC = j_12d6_addr; return;
	default: missing_routine(b);
	}
}

/* $131E  death animation state 10 */
void j_131e(Board *b)
{
	switch (PC) {
		AT(0x131E,  7)    A = 0x39;
		AT(0x1320, 10)    DE = 0x00FF;
		AT(0x1323, 10)    WZ = 0x12D6; PC = j_12d6_addr; return;
	default: missing_routine(b);
	}
}

/* $1326  death animation state 11 */
void j_1326(Board *b)
{
	switch (PC) {
		AT(0x1326,  7)    A = 0x3A;
		AT(0x1328, 10)    DE = 0x010E;
		AT(0x132B, 10)    WZ = 0x12D6; PC = j_12d6_addr; return;
	default: missing_routine(b);
	}
}

/* $132E  death animation state 12 */
void j_132e(Board *b)
{
	switch (PC) {
		AT(0x132E,  7)    A = 0x3B;
		AT(0x1330, 10)    DE = 0x011D;
		AT(0x1333, 10)    WZ = 0x12D6; PC = j_12d6_addr; return;
	default: missing_routine(b);
	}
}

/* $1336  death animation state 13 */
void j_1336(Board *b)
{
	switch (PC) {
		AT(0x1336,  7)    A = 0x3C;
		AT(0x1338, 10)    DE = 0x012C;
		AT(0x133B, 10)    WZ = 0x12D6; PC = j_12d6_addr; return;
	default: missing_routine(b);
	}
}

/* $133E  death animation state 14 */
void j_133e(Board *b)
{
	switch (PC) {
		AT(0x133E,  7)    A = 0x3D;
		AT(0x1340, 10)    DE = 0x013B;
		AT(0x1343, 10)    WZ = 0x12D6; PC = j_12d6_addr; return;
	default: missing_routine(b);
	}
}

/* $1346  death animation state 15 */
void j_1346(Board *b)
{
	switch (PC) {
		AT(0x1346, 10)    HL = CH3_E_NUM;
		AT(0x1349, 10)    mem_write(b, HL, 0x20);
		AT(0x134B,  7)    A = 0x3E;
		AT(0x134D, 10)    DE = 0x0159;
		AT(0x1350, 10)    WZ = 0x12D6; PC = j_12d6_addr; return;
	default: missing_routine(b);
	}
}

/* $1353  finish the death sequence */
void j_1353(Board *b)
{
	switch (PC) {
		AT(0x1353,  7)    A = 0x3F;
		AT(0x1355, 13)    store_byte(b, SPR_PAC_CODE, A);
		AT(0x1358, 16)    HL = load_pair(b, DEATH_COUNTER_LO);
		AT(0x135B,  6)    ++HL;
		AT(0x135C, 16)    store_pair(b, DEATH_COUNTER_LO, HL);
		AT(0x135F, 10)    DE = 0x01B8;
		AT(0x1362,  4)    F = logic_flags(A) | HALF;
		EXT(0x1363, 15)   HL = wide_carry(b, DE, 1);
		AT(0x1365,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1366, 10)    HL = LIVES_REAL;
		AT(0x1369, 11)    mem_write(b, HL, decrement(b, mem_read(b, HL)));
		AT(0x136A, 10)    HL = LIVES_DISPLAYED;
		AT(0x136D, 11)    mem_write(b, HL, decrement(b, mem_read(b, HL)));
		AT(0x136E, 17)    if (!invoke(j_2675, 0x1371)) return;
		AT(0x1371, 10)    HL = LEVEL_STATE;
		AT(0x1374, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1375, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
