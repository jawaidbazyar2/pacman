#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $1066  mark the ghost that is being eaten */
void j_1066(Board *b)
{
	switch (PC) {
		AT(0x1066, 13)    A = load_byte(b, KILL_GHOST_STATE);
		AT(0x1069,  4)    F = logic_flags(A) | HALF;
		AT(0x106A,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x106B,  4)    A = decrement(b, A);
		AT(0x106C,  7)    if (relative_branch(b, 0x1076, !(F & ZERO))) goto L1076;
		AT(0x106E, 13)    store_byte(b, KILL_GHOST_STATE, A);
		AT(0x1071,  4)    A = increment(b, A);
		AT(0x1072, 13)    store_byte(b, RED_STATE, A);
		AT(0x1075, 10)    PC = WZ = pop(b); return;
	L1076:
		AT(0x1076,  4)    A = decrement(b, A);
		AT(0x1077,  7)    if (relative_branch(b, 0x1081, !(F & ZERO))) goto L1081;
		AT(0x1079, 13)    store_byte(b, KILL_GHOST_STATE, A);
		AT(0x107C,  4)    A = increment(b, A);
		AT(0x107D, 13)    store_byte(b, PINK_STATE, A);
		AT(0x1080, 10)    PC = WZ = pop(b); return;
	L1081:
		AT(0x1081,  4)    A = decrement(b, A);
		AT(0x1082,  7)    if (relative_branch(b, 0x108C, !(F & ZERO))) goto L108C;
		AT(0x1084, 13)    store_byte(b, KILL_GHOST_STATE, A);
		AT(0x1087,  4)    A = increment(b, A);
		AT(0x1088, 13)    store_byte(b, BLUE_STATE, A);
		AT(0x108B, 10)    PC = WZ = pop(b); return;
	L108C:
		AT(0x108C, 13)    store_byte(b, ORANGE_STATE, A);
		AT(0x108F,  4)    A = decrement(b, A);
		AT(0x1090, 13)    store_byte(b, KILL_GHOST_STATE, A);
		AT(0x1093, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1094  red ghost: alive returns, dead walks, door enters the house */
void j_1094(Board *b)
{
	switch (PC) {
		AT(0x1094, 13)    A = load_byte(b, RED_STATE);
		AT(0x1097, 11)    push(b, 0x1098); PC = WZ = 0x0020; return; /* 3 handlers */
	default: missing_routine(b);
	}
}

/* $109E  pink ghost state */
void j_109e(Board *b)
{
	switch (PC) {
		AT(0x109E, 13)    A = load_byte(b, PINK_STATE);
		AT(0x10A1, 11)    push(b, 0x10A2); PC = WZ = 0x0020; return; /* 3 handlers */
	default: missing_routine(b);
	}
}

/* $10A8  blue ghost state */
void j_10a8(Board *b)
{
	switch (PC) {
		AT(0x10A8, 13)    A = load_byte(b, BLUE_STATE);
		AT(0x10AB, 11)    push(b, 0x10AC); PC = WZ = 0x0020; return; /* 4 handlers */
	default: missing_routine(b);
	}
}

/* $10B4  orange ghost state */
void j_10b4(Board *b)
{
	switch (PC) {
		AT(0x10B4, 13)    A = load_byte(b, ORANGE_STATE);
		AT(0x10B7, 11)    push(b, 0x10B8); PC = WZ = 0x0020; return; /* 4 handlers */
	default: missing_routine(b);
	}
}

/* $10C0  red ghost state 1 */
void j_10c0(Board *b)
{
	switch (PC) {
		AT(0x10C0, 17)    if (!invoke(j_1bd8, 0x10C3)) return;
		AT(0x10C3, 16)    HL = load_pair(b, RED_Y);
		AT(0x10C6, 10)    DE = 0x8064;
		AT(0x10C9,  4)    F = logic_flags(A) | HALF;
		EXT(0x10CA, 15)   HL = wide_carry(b, DE, 1);
		AT(0x10CC,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x10CD, 10)    HL = RED_STATE;
		AT(0x10D0, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x10D1, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $10D2  red ghost state 2 */
void j_10d2(Board *b)
{
	switch (PC) {
		INDEX(0x10D2, 14) IX = 0x3301;
		INDEX(0x10D6, 14) IY = RED_Y;
		AT(0x10DA, 17)    if (!invoke(j_2000, 0x10DD)) return;
		AT(0x10DD, 16)    store_pair(b, RED_Y, HL);
		AT(0x10E0,  7)    A = 0x01;
		AT(0x10E2, 13)    store_byte(b, RED_PREV_DIR, A);
		AT(0x10E5, 13)    store_byte(b, RED_DIR, A);
		AT(0x10E8, 13)    A = load_byte(b, RED_Y);
		AT(0x10EB,  7)    compare(b, 0x80);
		AT(0x10ED,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x10EE, 10)    HL = 0x2E2F;
		AT(0x10F1, 16)    store_pair(b, RED_TILE_Y, HL);
		AT(0x10F4, 16)    store_pair(b, RED_TILE_Y2, HL);
		AT(0x10F7,  4)    A = 0; F = ZERO | PV;
		AT(0x10F8, 13)    store_byte(b, RED_SUBSTATE, A);
		AT(0x10FB, 13)    store_byte(b, RED_STATE, A);
		AT(0x10FE, 13)    store_byte(b, RED_FRIGHTENED, A);
		PC = j_1101_addr; return;
	default: missing_routine(b);
	}
}

/* $1101  update the returning ghost sound */
void j_1101(Board *b)
{
	switch (PC) {
		INDEX(0x1101, 14) IX = RED_STATE;
		INDEX(0x1105, 19) WZ = (uint16_t)(IX + 0); A |= mem_read(b, WZ); F = logic_flags(A);
		INDEX(0x1108, 19) WZ = (uint16_t)(IX + 1); A |= mem_read(b, WZ); F = logic_flags(A);
		INDEX(0x110B, 19) WZ = (uint16_t)(IX + 2); A |= mem_read(b, WZ); F = logic_flags(A);
		INDEX(0x110E, 19) WZ = (uint16_t)(IX + 3); A |= mem_read(b, WZ); F = logic_flags(A);
		AT(0x1111,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1112, 10)    HL = CH2_E_NUM;
		EXT(0x1115, 15)   mem_write(b, HL, mem_read(b, HL) & 0xBF);
		AT(0x1117, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1118  pink ghost state 1 */
void j_1118(Board *b)
{
	switch (PC) {
		AT(0x1118, 17)    if (!invoke(j_1caf, 0x111B)) return;
		AT(0x111B, 16)    HL = load_pair(b, PINK_Y);
		AT(0x111E, 10)    DE = 0x8064;
		AT(0x1121,  4)    F = logic_flags(A) | HALF;
		EXT(0x1122, 15)   HL = wide_carry(b, DE, 1);
		AT(0x1124,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1125, 10)    HL = PINK_STATE;
		AT(0x1128, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1129, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $112A  pink ghost state 2 */
void j_112a(Board *b)
{
	switch (PC) {
		INDEX(0x112A, 14) IX = 0x3301;
		INDEX(0x112E, 14) IY = PINK_Y;
		AT(0x1132, 17)    if (!invoke(j_2000, 0x1135)) return;
		AT(0x1135, 16)    store_pair(b, PINK_Y, HL);
		AT(0x1138,  7)    A = 0x01;
		AT(0x113A, 13)    store_byte(b, PINK_PREV_DIR, A);
		AT(0x113D, 13)    store_byte(b, PINK_DIR, A);
		AT(0x1140, 13)    A = load_byte(b, PINK_Y);
		AT(0x1143,  7)    compare(b, 0x80);
		AT(0x1145,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1146, 10)    HL = 0x2E2F;
		AT(0x1149, 16)    store_pair(b, PINK_TILE_Y, HL);
		AT(0x114C, 16)    store_pair(b, PINK_TILE_Y2, HL);
		AT(0x114F,  4)    A = 0; F = ZERO | PV;
		AT(0x1150, 13)    store_byte(b, PINK_SUBSTATE, A);
		AT(0x1153, 13)    store_byte(b, PINK_STATE, A);
		AT(0x1156, 13)    store_byte(b, PINK_FRIGHTENED, A);
		AT(0x1159, 10)    WZ = 0x1101; PC = j_1101_addr; return;
	default: missing_routine(b);
	}
}

/* $115C  blue ghost state 1 */
void j_115c(Board *b)
{
	switch (PC) {
		AT(0x115C, 17)    if (!invoke(j_1d86, 0x115F)) return;
		AT(0x115F, 16)    HL = load_pair(b, BLUE_Y);
		AT(0x1162, 10)    DE = 0x8064;
		AT(0x1165,  4)    F = logic_flags(A) | HALF;
		EXT(0x1166, 15)   HL = wide_carry(b, DE, 1);
		AT(0x1168,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1169, 10)    HL = BLUE_STATE;
		AT(0x116C, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x116D, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $116E  blue ghost state 2 */
void j_116e(Board *b)
{
	switch (PC) {
		INDEX(0x116E, 14) IX = 0x3301;
		INDEX(0x1172, 14) IY = BLUE_Y;
		AT(0x1176, 17)    if (!invoke(j_2000, 0x1179)) return;
		AT(0x1179, 16)    store_pair(b, BLUE_Y, HL);
		AT(0x117C,  7)    A = 0x01;
		AT(0x117E, 13)    store_byte(b, BLUE_PREV_DIR, A);
		AT(0x1181, 13)    store_byte(b, BLUE_DIR, A);
		AT(0x1184, 13)    A = load_byte(b, BLUE_Y);
		AT(0x1187,  7)    compare(b, 0x80);
		AT(0x1189,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x118A, 10)    HL = BLUE_STATE;
		AT(0x118D, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x118E, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $118F  blue ghost state 3 */
void j_118f(Board *b)
{
	switch (PC) {
		INDEX(0x118F, 14) IX = 0x3303;
		INDEX(0x1193, 14) IY = BLUE_Y;
		AT(0x1197, 17)    if (!invoke(j_2000, 0x119A)) return;
		AT(0x119A, 16)    store_pair(b, BLUE_Y, HL);
		AT(0x119D,  7)    A = 0x02;
		AT(0x119F, 13)    store_byte(b, BLUE_PREV_DIR, A);
		AT(0x11A2, 13)    store_byte(b, BLUE_DIR, A);
		AT(0x11A5, 13)    A = load_byte(b, BLUE_X);
		AT(0x11A8,  7)    compare(b, 0x90);
		AT(0x11AA,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x11AB, 10)    HL = 0x302F;
		AT(0x11AE, 16)    store_pair(b, BLUE_TILE_Y, HL);
		AT(0x11B1, 16)    store_pair(b, BLUE_TILE_Y2, HL);
		AT(0x11B4,  7)    A = 0x01;
		AT(0x11B6, 13)    store_byte(b, BLUE_PREV_DIR, A);
		AT(0x11B9, 13)    store_byte(b, BLUE_DIR, A);
		AT(0x11BC,  4)    A = 0; F = ZERO | PV;
		AT(0x11BD, 13)    store_byte(b, BLUE_SUBSTATE, A);
		AT(0x11C0, 13)    store_byte(b, BLUE_STATE, A);
		AT(0x11C3, 13)    store_byte(b, BLUE_FRIGHTENED, A);
		AT(0x11C6, 10)    WZ = 0x1101; PC = j_1101_addr; return;
	default: missing_routine(b);
	}
}

/* $11C9  orange ghost state 1 */
void j_11c9(Board *b)
{
	switch (PC) {
		AT(0x11C9, 17)    if (!invoke(j_1e5d, 0x11CC)) return;
		AT(0x11CC, 16)    HL = load_pair(b, ORANGE_Y);
		AT(0x11CF, 10)    DE = 0x8064;
		AT(0x11D2,  4)    F = logic_flags(A) | HALF;
		EXT(0x11D3, 15)   HL = wide_carry(b, DE, 1);
		AT(0x11D5,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x11D6, 10)    HL = ORANGE_STATE;
		AT(0x11D9, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x11DA, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $11DB  orange ghost state 2 */
void j_11db(Board *b)
{
	switch (PC) {
		INDEX(0x11DB, 14) IX = 0x3301;
		INDEX(0x11DF, 14) IY = ORANGE_Y;
		AT(0x11E3, 17)    if (!invoke(j_2000, 0x11E6)) return;
		AT(0x11E6, 16)    store_pair(b, ORANGE_Y, HL);
		AT(0x11E9,  7)    A = 0x01;
		AT(0x11EB, 13)    store_byte(b, ORANGE_PREV_DIR, A);
		AT(0x11EE, 13)    store_byte(b, ORANGE_DIR, A);
		AT(0x11F1, 13)    A = load_byte(b, ORANGE_Y);
		AT(0x11F4,  7)    compare(b, 0x80);
		AT(0x11F6,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x11F7, 10)    HL = ORANGE_STATE;
		AT(0x11FA, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x11FB, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $11FC  orange ghost state 3 */
void j_11fc(Board *b)
{
	switch (PC) {
		INDEX(0x11FC, 14) IX = 0x32FF;
		INDEX(0x1200, 14) IY = ORANGE_Y;
		AT(0x1204, 17)    if (!invoke(j_2000, 0x1207)) return;
		AT(0x1207, 16)    store_pair(b, ORANGE_Y, HL);
		AT(0x120A,  4)    A = 0; F = ZERO | PV;
		AT(0x120B, 13)    store_byte(b, ORANGE_PREV_DIR, A);
		AT(0x120E, 13)    store_byte(b, ORANGE_DIR, A);
		AT(0x1211, 13)    A = load_byte(b, ORANGE_X);
		AT(0x1214,  7)    compare(b, 0x70);
		AT(0x1216,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1217, 10)    HL = 0x2C2F;
		AT(0x121A, 16)    store_pair(b, ORANGE_TILE_Y, HL);
		AT(0x121D, 16)    store_pair(b, ORANGE_TILE_Y2, HL);
		AT(0x1220,  7)    A = 0x01;
		AT(0x1222, 13)    store_byte(b, ORANGE_PREV_DIR, A);
		AT(0x1225, 13)    store_byte(b, ORANGE_DIR, A);
		AT(0x1228,  4)    A = 0; F = ZERO | PV;
		AT(0x1229, 13)    store_byte(b, ORANGE_SUBSTATE, A);
		AT(0x122C, 13)    store_byte(b, ORANGE_STATE, A);
		AT(0x122F, 13)    store_byte(b, ORANGE_FRIGHTENED, A);
		AT(0x1232, 10)    WZ = 0x1101; PC = j_1101_addr; return;
	default: missing_routine(b);
	}
}

/* $1235  show the points sprite for an eaten ghost, or turn it to eyes */
void j_1235(Board *b)
{
	switch (PC) {
		AT(0x1235, 13)    A = load_byte(b, KILLED_GHOST_ANIM);
		AT(0x1238, 11)    push(b, 0x1239); PC = WZ = 0x0020; return; /* 3 handlers */
	default: missing_routine(b);
	}
}

/* $123F  run the ghost points display */
void j_123f(Board *b)
{
	switch (PC) {
		AT(0x123F, 10)    HL = 0x4C00;
		AT(0x1242, 13)    A = load_byte(b, GHOSTS_KILLED_PENDING);
		AT(0x1245,  4)    A = add8(b, A, A, 0);
		AT(0x1246,  4)    E = A;
		AT(0x1247,  7)    D = 0x00;
		AT(0x1249, 11)    HL = add16(b, HL, DE);
		AT(0x124A, 13)    A = load_byte(b, KILLED_GHOST_ANIM);
		AT(0x124D,  4)    F = logic_flags(A) | HALF;
		AT(0x124E,  7)    if (relative_branch(b, 0x1277, !(F & ZERO))) { PC = j_1277_addr; return; }
		AT(0x1250, 13)    A = load_byte(b, GHOSTS_KILLED_COUNT);
		AT(0x1253,  7)    B = 0x27;
		AT(0x1255,  4)    A = add8(b, A, B, 0);
		AT(0x1256,  4)    B = A;
		AT(0x1257, 13)    A = load_byte(b, DIP_COCKTAIL);
		AT(0x125A,  4)    C = A;
		AT(0x125B, 13)    A = load_byte(b, PLAYER_NUMBER);
		AT(0x125E,  4)    A &= C; F = logic_flags(A) | HALF;
		AT(0x125F,  7)    if (relative_branch(b, 0x1265, F & ZERO)) goto L1265;
		EXT(0x1261,  8)   B = B | 0x40;
		EXT(0x1263,  8)   B = B | 0x80;
	L1265:
		AT(0x1265,  7)    mem_write(b, HL, B);
		AT(0x1266,  6)    ++HL;
		AT(0x1267, 10)    mem_write(b, HL, 0x18);
		AT(0x1269,  7)    A = 0x00;
		AT(0x126B, 13)    store_byte(b, SPR_PAC_COLOR, A);
		AT(0x126E, 11)    if (!invoke_inline(j_0030, 0x126F, 3)) return; /* inline 0x4A, 0x03, 0x00 */
		PC = j_1272_addr; return;
	default: missing_routine(b);
	}
}

/* $1272  advance the eaten-ghost animation */
void j_1272(Board *b)
{
	switch (PC) {
		AT(0x1272, 10)    HL = KILLED_GHOST_ANIM;
		AT(0x1275, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1276, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1277  finish the eaten ghost transition */
void j_1277(Board *b)
{
	switch (PC) {
		AT(0x1277, 10)    mem_write(b, HL, 0x20);
		AT(0x1279,  7)    A = 0x09;
		AT(0x127B, 13)    store_byte(b, SPR_PAC_COLOR, A);
		AT(0x127E, 13)    A = load_byte(b, GHOSTS_KILLED_PENDING);
		AT(0x1281, 13)    store_byte(b, KILL_GHOST_STATE, A);
		AT(0x1284,  4)    A = 0; F = ZERO | PV;
		AT(0x1285, 13)    store_byte(b, GHOSTS_KILLED_PENDING, A);
		AT(0x1288, 13)    store_byte(b, KILLED_GHOST_ANIM, A);
		AT(0x128B, 10)    HL = CH2_E_NUM;
		EXT(0x128E, 15)   mem_write(b, HL, mem_read(b, HL) | 0x40);
		AT(0x1290, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
