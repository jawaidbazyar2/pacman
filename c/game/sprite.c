#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $141F  cocktail player 2 sprite positions, then the tiles */
void j_141f(Board *b)
{
	switch (PC) {
		AT(0x141F, 13)    A = load_byte(b, DIP_COCKTAIL);
		AT(0x1422,  4)    B = A;
		AT(0x1423, 13)    A = load_byte(b, PLAYER_NUMBER);
		AT(0x1426,  4)    A &= B; F = logic_flags(A) | HALF;
		AT(0x1427,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1428,  4)    B = A;
		INDEX(0x1429, 14) IX = 0x4C00;
		AT(0x142D,  7)    E = 0x08;
		AT(0x142F,  7)    C = 0x08;
		AT(0x1431,  7)    D = 0x07;
		AT(0x1433, 13)    A = load_byte(b, RED_Y);
		AT(0x1436,  4)    A = add8(b, A, E, 0);
		INDEX(0x1437, 19) WZ = (uint16_t)(IX + 19); mem_write(b, WZ, A);
		AT(0x143A, 13)    A = load_byte(b, RED_X);
		AT(0x143D,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x143E,  4)    A = add8(b, A, D, 0);
		INDEX(0x143F, 19) WZ = (uint16_t)(IX + 18); mem_write(b, WZ, A);
		AT(0x1442, 13)    A = load_byte(b, PINK_Y);
		AT(0x1445,  4)    A = add8(b, A, E, 0);
		INDEX(0x1446, 19) WZ = (uint16_t)(IX + 21); mem_write(b, WZ, A);
		AT(0x1449, 13)    A = load_byte(b, PINK_X);
		AT(0x144C,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x144D,  4)    A = add8(b, A, D, 0);
		INDEX(0x144E, 19) WZ = (uint16_t)(IX + 20); mem_write(b, WZ, A);
		AT(0x1451, 13)    A = load_byte(b, BLUE_Y);
		AT(0x1454,  4)    A = add8(b, A, E, 0);
		INDEX(0x1455, 19) WZ = (uint16_t)(IX + 23); mem_write(b, WZ, A);
		AT(0x1458, 13)    A = load_byte(b, BLUE_X);
		AT(0x145B,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x145C,  4)    A = add8(b, A, C, 0);
		INDEX(0x145D, 19) WZ = (uint16_t)(IX + 22); mem_write(b, WZ, A);
		AT(0x1460, 13)    A = load_byte(b, ORANGE_Y);
		AT(0x1463,  4)    A = add8(b, A, E, 0);
		INDEX(0x1464, 19) WZ = (uint16_t)(IX + 25); mem_write(b, WZ, A);
		AT(0x1467, 13)    A = load_byte(b, ORANGE_X);
		AT(0x146A,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x146B,  4)    A = add8(b, A, C, 0);
		INDEX(0x146C, 19) WZ = (uint16_t)(IX + 24); mem_write(b, WZ, A);
		AT(0x146F, 13)    A = load_byte(b, PAC_Y);
		AT(0x1472,  4)    A = add8(b, A, E, 0);
		INDEX(0x1473, 19) WZ = (uint16_t)(IX + 27); mem_write(b, WZ, A);
		AT(0x1476, 13)    A = load_byte(b, PAC_X);
		AT(0x1479,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x147A,  4)    A = add8(b, A, C, 0);
		INDEX(0x147B, 19) WZ = (uint16_t)(IX + 26); mem_write(b, WZ, A);
		AT(0x147E, 13)    A = load_byte(b, FRUIT_POS_LO);
		AT(0x1481,  4)    A = add8(b, A, E, 0);
		INDEX(0x1482, 19) WZ = (uint16_t)(IX + 29); mem_write(b, WZ, A);
		AT(0x1485, 13)    A = load_byte(b, FRUIT_POS_HI);
		AT(0x1488,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x1489,  4)    A = add8(b, A, C, 0);
		INDEX(0x148A, 19) WZ = (uint16_t)(IX + 28); mem_write(b, WZ, A);
		AT(0x148D, 10)    WZ = 0x14FE; PC = j_14fe_addr; return;
	default: missing_routine(b);
	}
}

/* $1490  upright sprite positions, then the tiles */
void j_1490(Board *b)
{
	switch (PC) {
		AT(0x1490, 13)    A = load_byte(b, DIP_COCKTAIL);
		AT(0x1493,  4)    B = A;
		AT(0x1494, 13)    A = load_byte(b, PLAYER_NUMBER);
		AT(0x1497,  4)    A &= B; F = logic_flags(A) | HALF;
		AT(0x1498,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1499,  4)    B = A;
		AT(0x149A,  7)    E = 0x09;
		AT(0x149C,  7)    C = 0x07;
		AT(0x149E,  7)    D = 0x06;
		INDEX(0x14A0, 14) IX = 0x4C00;
		AT(0x14A4, 13)    A = load_byte(b, RED_Y);
		AT(0x14A7,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x14A8,  4)    A = add8(b, A, E, 0);
		INDEX(0x14A9, 19) WZ = (uint16_t)(IX + 19); mem_write(b, WZ, A);
		AT(0x14AC, 13)    A = load_byte(b, RED_X);
		AT(0x14AF,  4)    A = add8(b, A, D, 0);
		INDEX(0x14B0, 19) WZ = (uint16_t)(IX + 18); mem_write(b, WZ, A);
		AT(0x14B3, 13)    A = load_byte(b, PINK_Y);
		AT(0x14B6,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x14B7,  4)    A = add8(b, A, E, 0);
		INDEX(0x14B8, 19) WZ = (uint16_t)(IX + 21); mem_write(b, WZ, A);
		AT(0x14BB, 13)    A = load_byte(b, PINK_X);
		AT(0x14BE,  4)    A = add8(b, A, D, 0);
		INDEX(0x14BF, 19) WZ = (uint16_t)(IX + 20); mem_write(b, WZ, A);
		AT(0x14C2, 13)    A = load_byte(b, BLUE_Y);
		AT(0x14C5,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x14C6,  4)    A = add8(b, A, E, 0);
		INDEX(0x14C7, 19) WZ = (uint16_t)(IX + 23); mem_write(b, WZ, A);
		AT(0x14CA, 13)    A = load_byte(b, BLUE_X);
		AT(0x14CD,  4)    A = add8(b, A, C, 0);
		INDEX(0x14CE, 19) WZ = (uint16_t)(IX + 22); mem_write(b, WZ, A);
		AT(0x14D1, 13)    A = load_byte(b, ORANGE_Y);
		AT(0x14D4,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x14D5,  4)    A = add8(b, A, E, 0);
		INDEX(0x14D6, 19) WZ = (uint16_t)(IX + 25); mem_write(b, WZ, A);
		AT(0x14D9, 13)    A = load_byte(b, ORANGE_X);
		AT(0x14DC,  4)    A = add8(b, A, C, 0);
		INDEX(0x14DD, 19) WZ = (uint16_t)(IX + 24); mem_write(b, WZ, A);
		AT(0x14E0, 13)    A = load_byte(b, PAC_Y);
		AT(0x14E3,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x14E4,  4)    A = add8(b, A, E, 0);
		INDEX(0x14E5, 19) WZ = (uint16_t)(IX + 27); mem_write(b, WZ, A);
		AT(0x14E8, 13)    A = load_byte(b, PAC_X);
		AT(0x14EB,  4)    A = add8(b, A, C, 0);
		INDEX(0x14EC, 19) WZ = (uint16_t)(IX + 26); mem_write(b, WZ, A);
		AT(0x14EF, 13)    A = load_byte(b, FRUIT_POS_LO);
		AT(0x14F2,  4)    A = (uint8_t)~A; F = (F & 0xC5) | (A & XY) | HALF | NEG;
		AT(0x14F3,  4)    A = add8(b, A, E, 0);
		INDEX(0x14F4, 19) WZ = (uint16_t)(IX + 29); mem_write(b, WZ, A);
		AT(0x14F7, 13)    A = load_byte(b, FRUIT_POS_HI);
		AT(0x14FA,  4)    A = add8(b, A, C, 0);
		INDEX(0x14FB, 19) WZ = (uint16_t)(IX + 28); mem_write(b, WZ, A);
		PC = j_14fe_addr; return;
	default: missing_routine(b);
	}
}

/* $14FE  select the player sprite for the current orientation */
void j_14fe(Board *b)
{
	switch (PC) {
		AT(0x14FE, 13)    A = load_byte(b, PAC_DEATH_ANIM);
		AT(0x1501,  4)    F = logic_flags(A) | HALF;
		AT(0x1502, 10)    WZ = 0x154B; if (!(F & ZERO)) { PC = j_154b_addr; return; }
		AT(0x1505, 13)    A = load_byte(b, GHOSTS_KILLED_PENDING);
		AT(0x1508,  4)    F = logic_flags(A) | HALF;
		AT(0x1509, 10)    WZ = 0x15B4; if (!(F & ZERO)) { PC = j_15b4_addr; return; }
		AT(0x150C, 10)    HL = 0x151C;
		AT(0x150F, 11)    push(b, HL);
		AT(0x1510, 13)    A = load_byte(b, PAC_DIR);
		AT(0x1513, 11)    push(b, 0x1514); PC = WZ = 0x0020; return; /* 4 handlers */
	default: missing_routine(b);
	}
}

/* $151C  apply cocktail orientation to the player sprite */
void j_151c(Board *b)
{
	switch (PC) {
		AT(0x151C,  4)    A = B;
		AT(0x151D,  4)    F = logic_flags(A) | HALF;
		AT(0x151E,  7)    if (relative_branch(b, 0x154B, F & ZERO)) { PC = j_154b_addr; return; }
		AT(0x1520,  7)    C = 0xC0;
		AT(0x1522, 13)    A = load_byte(b, SPR_PAC_CODE);
		AT(0x1525,  4)    D = A;
		AT(0x1526,  4)    A &= C; F = logic_flags(A) | HALF;
		AT(0x1527,  7)    if (relative_branch(b, 0x152E, !(F & ZERO))) goto L152E;
		AT(0x1529,  4)    A = D;
		AT(0x152A,  4)    A |= C; F = logic_flags(A);
		AT(0x152B, 10)    WZ = 0x1548; goto L1548;
	L152E:
		AT(0x152E, 13)    A = load_byte(b, PAC_DIR);
		AT(0x1531,  7)    compare(b, 0x02);
		AT(0x1533,  7)    if (relative_branch(b, 0x153E, !(F & ZERO))) goto L153E;
		EXT(0x1535,  8)   test_bit(b, D, 0x80, D);
		AT(0x1537,  7)    if (relative_branch(b, 0x154B, F & ZERO)) { PC = j_154b_addr; return; }
		AT(0x1539,  4)    A = D;
		AT(0x153A,  4)    A ^= C; F = logic_flags(A);
		AT(0x153B, 10)    WZ = 0x1548; goto L1548;
	L153E:
		AT(0x153E,  7)    compare(b, 0x03);
		AT(0x1540,  7)    if (relative_branch(b, 0x154B, !(F & ZERO))) { PC = j_154b_addr; return; }
		EXT(0x1542,  8)   test_bit(b, D, 0x40, D);
		AT(0x1544,  7)    if (relative_branch(b, 0x154B, F & ZERO)) { PC = j_154b_addr; return; }
		AT(0x1546,  4)    A = D;
		AT(0x1547,  4)    A ^= C; F = logic_flags(A);
	L1548:
		AT(0x1548, 13)    store_byte(b, SPR_PAC_CODE, A);
		PC = j_154b_addr; return;
	default: missing_routine(b);
	}
}

/* $154B  select the ghost animation phase */
void j_154b(Board *b)
{
	switch (PC) {
		AT(0x154B, 10)    HL = GHOST_ANIM_PHASE;
		AT(0x154E,  7)    D = mem_read(b, HL);
		AT(0x154F,  7)    A = 0x1C;
		AT(0x1551,  4)    A = add8(b, A, D, 0);
		INDEX(0x1552, 19) WZ = (uint16_t)(IX + 2); mem_write(b, WZ, A);
		INDEX(0x1555, 19) WZ = (uint16_t)(IX + 4); mem_write(b, WZ, A);
		INDEX(0x1558, 19) WZ = (uint16_t)(IX + 6); mem_write(b, WZ, A);
		INDEX(0x155B, 19) WZ = (uint16_t)(IX + 8); mem_write(b, WZ, A);
		AT(0x155E,  7)    C = 0x20;
		AT(0x1560, 13)    A = load_byte(b, RED_STATE);
		AT(0x1563,  4)    F = logic_flags(A) | HALF;
		AT(0x1564,  7)    if (relative_branch(b, 0x156C, !(F & ZERO))) goto L156C;
		AT(0x1566, 13)    A = load_byte(b, RED_FRIGHTENED);
		AT(0x1569,  4)    F = logic_flags(A) | HALF;
		AT(0x156A,  7)    if (relative_branch(b, 0x1575, !(F & ZERO))) goto L1575;
	L156C:
		AT(0x156C, 13)    A = load_byte(b, RED_DIR);
		AT(0x156F,  4)    A = add8(b, A, A, 0);
		AT(0x1570,  4)    A = add8(b, A, D, 0);
		AT(0x1571,  4)    A = add8(b, A, C, 0);
		INDEX(0x1572, 19) WZ = (uint16_t)(IX + 2); mem_write(b, WZ, A);
	L1575:
		AT(0x1575, 13)    A = load_byte(b, PINK_STATE);
		AT(0x1578,  4)    F = logic_flags(A) | HALF;
		AT(0x1579,  7)    if (relative_branch(b, 0x1581, !(F & ZERO))) goto L1581;
		AT(0x157B, 13)    A = load_byte(b, PINK_FRIGHTENED);
		AT(0x157E,  4)    F = logic_flags(A) | HALF;
		AT(0x157F,  7)    if (relative_branch(b, 0x158A, !(F & ZERO))) goto L158A;
	L1581:
		AT(0x1581, 13)    A = load_byte(b, PINK_DIR);
		AT(0x1584,  4)    A = add8(b, A, A, 0);
		AT(0x1585,  4)    A = add8(b, A, D, 0);
		AT(0x1586,  4)    A = add8(b, A, C, 0);
		INDEX(0x1587, 19) WZ = (uint16_t)(IX + 4); mem_write(b, WZ, A);
	L158A:
		AT(0x158A, 13)    A = load_byte(b, BLUE_STATE);
		AT(0x158D,  4)    F = logic_flags(A) | HALF;
		AT(0x158E,  7)    if (relative_branch(b, 0x1596, !(F & ZERO))) goto L1596;
		AT(0x1590, 13)    A = load_byte(b, BLUE_FRIGHTENED);
		AT(0x1593,  4)    F = logic_flags(A) | HALF;
		AT(0x1594,  7)    if (relative_branch(b, 0x159F, !(F & ZERO))) goto L159F;
	L1596:
		AT(0x1596, 13)    A = load_byte(b, BLUE_DIR);
		AT(0x1599,  4)    A = add8(b, A, A, 0);
		AT(0x159A,  4)    A = add8(b, A, D, 0);
		AT(0x159B,  4)    A = add8(b, A, C, 0);
		INDEX(0x159C, 19) WZ = (uint16_t)(IX + 6); mem_write(b, WZ, A);
	L159F:
		AT(0x159F, 13)    A = load_byte(b, ORANGE_STATE);
		AT(0x15A2,  4)    F = logic_flags(A) | HALF;
		AT(0x15A3,  7)    if (relative_branch(b, 0x15AB, !(F & ZERO))) goto L15AB;
		AT(0x15A5, 13)    A = load_byte(b, ORANGE_FRIGHTENED);
		AT(0x15A8,  4)    F = logic_flags(A) | HALF;
		AT(0x15A9,  7)    if (relative_branch(b, 0x15B4, !(F & ZERO))) { PC = j_15b4_addr; return; }
	L15AB:
		AT(0x15AB, 13)    A = load_byte(b, ORANGE_DIR);
		AT(0x15AE,  4)    A = add8(b, A, A, 0);
		AT(0x15AF,  4)    A = add8(b, A, D, 0);
		AT(0x15B0,  4)    A = add8(b, A, C, 0);
		INDEX(0x15B1, 19) WZ = (uint16_t)(IX + 8); mem_write(b, WZ, A);
		PC = j_15b4_addr; return;
	default: missing_routine(b);
	}
}

/* $15B4  finish sprite selection for the current scene */
void j_15b4(Board *b)
{
	switch (PC) {
		AT(0x15B4, 17)    if (!invoke(j_15e6, 0x15B7)) return;
		AT(0x15B7, 17)    if (!invoke(j_162d, 0x15BA)) return;
		AT(0x15BA, 17)    if (!invoke(j_1652, 0x15BD)) return;
		AT(0x15BD,  4)    A = B;
		AT(0x15BE,  4)    F = logic_flags(A) | HALF;
		AT(0x15BF,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x15C0,  7)    C = 0xC0;
		AT(0x15C2, 13)    A = load_byte(b, SPR_RED_CODE);
		AT(0x15C5,  4)    A |= C; F = logic_flags(A);
		AT(0x15C6, 13)    store_byte(b, SPR_RED_CODE, A);
		AT(0x15C9, 13)    A = load_byte(b, SPR_PINK_CODE);
		AT(0x15CC,  4)    A |= C; F = logic_flags(A);
		AT(0x15CD, 13)    store_byte(b, SPR_PINK_CODE, A);
		AT(0x15D0, 13)    A = load_byte(b, SPR_BLUE_CODE);
		AT(0x15D3,  4)    A |= C; F = logic_flags(A);
		AT(0x15D4, 13)    store_byte(b, SPR_BLUE_CODE, A);
		AT(0x15D7, 13)    A = load_byte(b, SPR_ORANGE_CODE);
		AT(0x15DA,  4)    A |= C; F = logic_flags(A);
		AT(0x15DB, 13)    store_byte(b, SPR_ORANGE_CODE, A);
		AT(0x15DE, 13)    A = load_byte(b, SPR_FRUIT_CODE);
		AT(0x15E1,  4)    A |= C; F = logic_flags(A);
		AT(0x15E2, 13)    store_byte(b, SPR_FRUIT_CODE, A);
		AT(0x15E5, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $15E6  big-pac sprite tiles during the first cutscene */
void j_15e6(Board *b)
{
	switch (PC) {
		AT(0x15E6, 13)    A = load_byte(b, CUTSCENE1_STATE);
		AT(0x15E9,  7)    A = sub8(b, A, 0x05, 0);
		AT(0x15EB,  5)    if (F & CARRY) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x15EC, 13)    A = load_byte(b, PAC_X);
		AT(0x15EF,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		AT(0x15F1,  7)    compare(b, 0x0C);
		AT(0x15F3,  7)    if (relative_branch(b, 0x15F9, F & CARRY)) goto L15F9;
		AT(0x15F5,  7)    D = 0x18;
		AT(0x15F7, 12)    WZ = 0x160B; goto L160B;
	L15F9:
		AT(0x15F9,  7)    compare(b, 0x08);
		AT(0x15FB,  7)    if (relative_branch(b, 0x1601, F & CARRY)) goto L1601;
		AT(0x15FD,  7)    D = 0x14;
		AT(0x15FF, 12)    WZ = 0x160B; goto L160B;
	L1601:
		AT(0x1601,  7)    compare(b, 0x04);
		AT(0x1603,  7)    if (relative_branch(b, 0x1609, F & CARRY)) goto L1609;
		AT(0x1605,  7)    D = 0x10;
		AT(0x1607, 12)    WZ = 0x160B; goto L160B;
	L1609:
		AT(0x1609,  7)    D = 0x14;
	L160B:
		INDEX(0x160B, 19) WZ = (uint16_t)(IX + 4); mem_write(b, WZ, D);
		AT(0x160E,  4)    D = increment(b, D);
		INDEX(0x160F, 19) WZ = (uint16_t)(IX + 6); mem_write(b, WZ, D);
		AT(0x1612,  4)    D = increment(b, D);
		INDEX(0x1613, 19) WZ = (uint16_t)(IX + 8); mem_write(b, WZ, D);
		AT(0x1616,  4)    D = increment(b, D);
		INDEX(0x1617, 19) WZ = (uint16_t)(IX + 12); mem_write(b, WZ, D);
		INDEX(0x161A, 19) WZ = (uint16_t)(IX + 10); mem_write(b, WZ, 0x3F);
		AT(0x161E,  7)    D = 0x16;
		INDEX(0x1620, 19) WZ = (uint16_t)(IX + 5); mem_write(b, WZ, D);
		INDEX(0x1623, 19) WZ = (uint16_t)(IX + 7); mem_write(b, WZ, D);
		INDEX(0x1626, 19) WZ = (uint16_t)(IX + 9); mem_write(b, WZ, D);
		INDEX(0x1629, 19) WZ = (uint16_t)(IX + 13); mem_write(b, WZ, D);
		AT(0x162C, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $162D  second-cutscene sprite tweak */
void j_162d(Board *b)
{
	switch (PC) {
		AT(0x162D, 13)    A = load_byte(b, CUTSCENE2_STATE);
		AT(0x1630,  4)    F = logic_flags(A) | HALF;
		AT(0x1631,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1632,  4)    D = A;
		AT(0x1633, 13)    A = load_byte(b, PAC_TILE_X);
		AT(0x1636,  7)    A = sub8(b, A, 0x3D, 0);
		AT(0x1638,  7)    if (relative_branch(b, 0x163E, !(F & ZERO))) goto L163E;
		INDEX(0x163A, 19) WZ = (uint16_t)(IX + 11); mem_write(b, WZ, 0x00);
	L163E:
		AT(0x163E,  4)    A = D;
		AT(0x163F,  7)    compare(b, 0x0A);
		AT(0x1641,  5)    if (F & CARRY) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		INDEX(0x1642, 19) WZ = (uint16_t)(IX + 2); mem_write(b, WZ, 0x32);
		INDEX(0x1646, 19) WZ = (uint16_t)(IX + 3); mem_write(b, WZ, 0x1D);
		AT(0x164A,  7)    compare(b, 0x0C);
		AT(0x164C,  5)    if (F & CARRY) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		INDEX(0x164D, 19) WZ = (uint16_t)(IX + 2); mem_write(b, WZ, 0x33);
		AT(0x1651, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1652  third-cutscene sprite tweak */
void j_1652(Board *b)
{
	switch (PC) {
		AT(0x1652, 13)    A = load_byte(b, CUTSCENE3_STATE);
		AT(0x1655,  4)    F = logic_flags(A) | HALF;
		AT(0x1656,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1657,  4)    D = A;
		AT(0x1658, 13)    A = load_byte(b, PAC_TILE_X);
		AT(0x165B,  7)    A = sub8(b, A, 0x3D, 0);
		AT(0x165D,  7)    if (relative_branch(b, 0x1663, !(F & ZERO))) goto L1663;
		INDEX(0x165F, 19) WZ = (uint16_t)(IX + 11); mem_write(b, WZ, 0x00);
	L1663:
		AT(0x1663,  4)    A = D;
		AT(0x1664,  7)    compare(b, 0x01);
		AT(0x1666,  5)    if (F & CARRY) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1667, 13)    A = load_byte(b, GHOST_ANIM_PHASE);
		AT(0x166A,  7)    E = 0x08;
		AT(0x166C,  4)    A = add8(b, A, E, 0);
		INDEX(0x166D, 19) WZ = (uint16_t)(IX + 2); mem_write(b, WZ, A);
		AT(0x1670,  4)    A = D;
		AT(0x1671,  7)    compare(b, 0x03);
		AT(0x1673,  5)    if (F & CARRY) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1674, 13)    A = load_byte(b, RED_X);
		AT(0x1677,  7)    A &= 0x08; F = logic_flags(A) | HALF;
		AT(0x1679,  4)    rotate_right(b, A & 1);
		AT(0x167A,  4)    rotate_right(b, A & 1);
		AT(0x167B,  4)    rotate_right(b, A & 1);
		AT(0x167C,  7)    E = 0x0A;
		AT(0x167E,  4)    A = add8(b, A, E, 0);
		INDEX(0x167F, 19) WZ = (uint16_t)(IX + 12); mem_write(b, WZ, A);
		AT(0x1682,  4)    A = increment(b, A);
		AT(0x1683,  4)    A = increment(b, A);
		INDEX(0x1684, 19) WZ = (uint16_t)(IX + 2); mem_write(b, WZ, A);
		INDEX(0x1687, 19) WZ = (uint16_t)(IX + 13); mem_write(b, WZ, 0x1E);
		AT(0x168B, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $168C  the direction table's jump to the right-facing tiles */
void j_168c(Board *b)
{
	switch (PC) {
		AT(0x168C, 13)    A = load_byte(b, PAC_X);
		AT(0x168F,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1691,  7)    compare(b, 0x06);
		AT(0x1693,  7)    if (relative_branch(b, 0x169A, F & CARRY)) goto L169A;
		INDEX(0x1695, 19) WZ = (uint16_t)(IX + 10); mem_write(b, WZ, 0x30);
		AT(0x1699, 10)    PC = WZ = pop(b); return;
	L169A:
		AT(0x169A,  7)    compare(b, 0x04);
		AT(0x169C,  7)    if (relative_branch(b, 0x16A3, F & CARRY)) goto L16A3;
		INDEX(0x169E, 19) WZ = (uint16_t)(IX + 10); mem_write(b, WZ, 0x2E);
		AT(0x16A2, 10)    PC = WZ = pop(b); return;
	L16A3:
		AT(0x16A3,  7)    compare(b, 0x02);
		AT(0x16A5,  7)    if (relative_branch(b, 0x16AC, F & CARRY)) goto L16AC;
		INDEX(0x16A7, 19) WZ = (uint16_t)(IX + 10); mem_write(b, WZ, 0x2C);
		AT(0x16AB, 10)    PC = WZ = pop(b); return;
	L16AC:
		INDEX(0x16AC, 19) WZ = (uint16_t)(IX + 10); mem_write(b, WZ, 0x2E);
		AT(0x16B0, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $16B1  the direction table's jump to the down-facing tiles */
void j_16b1(Board *b)
{
	switch (PC) {
		AT(0x16B1, 13)    A = load_byte(b, PAC_Y);
		AT(0x16B4,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x16B6,  7)    compare(b, 0x06);
		AT(0x16B8,  7)    if (relative_branch(b, 0x16BF, F & CARRY)) goto L16BF;
		INDEX(0x16BA, 19) WZ = (uint16_t)(IX + 10); mem_write(b, WZ, 0x2F);
		AT(0x16BE, 10)    PC = WZ = pop(b); return;
	L16BF:
		AT(0x16BF,  7)    compare(b, 0x04);
		AT(0x16C1,  7)    if (relative_branch(b, 0x16C8, F & CARRY)) goto L16C8;
		INDEX(0x16C3, 19) WZ = (uint16_t)(IX + 10); mem_write(b, WZ, 0x2D);
		AT(0x16C7, 10)    PC = WZ = pop(b); return;
	L16C8:
		AT(0x16C8,  7)    compare(b, 0x02);
		AT(0x16CA,  7)    if (relative_branch(b, 0x16D1, F & CARRY)) goto L16D1;
		INDEX(0x16CC, 19) WZ = (uint16_t)(IX + 10); mem_write(b, WZ, 0x2F);
		AT(0x16D0, 10)    PC = WZ = pop(b); return;
	L16D1:
		INDEX(0x16D1, 19) WZ = (uint16_t)(IX + 10); mem_write(b, WZ, 0x30);
		AT(0x16D5, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $16D6  load Pac-Man's X, then the left-facing tiles */
void j_16d6(Board *b)
{
	switch (PC) {
		AT(0x16D6, 13)    A = load_byte(b, PAC_X);
		AT(0x16D9,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x16DB,  7)    compare(b, 0x06);
		AT(0x16DD,  7)    if (relative_branch(b, 0x16E7, F & CARRY)) goto L16E7;
	L16DF:
		AT(0x16DF,  7)    E = 0x2E;
	L16E1:
		EXT(0x16E1,  8)   E = E | 0x80;
		INDEX(0x16E3, 19) WZ = (uint16_t)(IX + 10); mem_write(b, WZ, E);
		AT(0x16E6, 10)    PC = WZ = pop(b); return;
	L16E7:
		AT(0x16E7,  7)    compare(b, 0x04);
		AT(0x16E9,  7)    if (relative_branch(b, 0x16EF, F & CARRY)) goto L16EF;
		AT(0x16EB,  7)    E = 0x2C;
		AT(0x16ED, 12)    WZ = 0x16E1; goto L16E1;
	L16EF:
		AT(0x16EF,  7)    compare(b, 0x02);
		AT(0x16F1,  7)    if (relative_branch(b, 0x16DF, !(F & CARRY))) goto L16DF;
		AT(0x16F3,  7)    E = 0x30;
		AT(0x16F5, 12)    WZ = 0x16E1; goto L16E1;
	default: missing_routine(b);
	}
}

/* $16F7  load Pac-Man's Y, then the up-facing tiles */
void j_16f7(Board *b)
{
	switch (PC) {
		AT(0x16F7, 13)    A = load_byte(b, PAC_Y);
		AT(0x16FA,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x16FC,  7)    compare(b, 0x06);
		AT(0x16FE,  7)    if (relative_branch(b, 0x1705, F & CARRY)) goto L1705;
		INDEX(0x1700, 19) WZ = (uint16_t)(IX + 10); mem_write(b, WZ, 0x30);
		AT(0x1704, 10)    PC = WZ = pop(b); return;
	L1705:
		AT(0x1705,  7)    compare(b, 0x04);
		AT(0x1707,  7)    if (relative_branch(b, 0x1711, F & CARRY)) goto L1711;
		AT(0x1709,  7)    E = 0x2F;
	L170B:
		EXT(0x170B,  8)   E = E | 0x40;
		INDEX(0x170D, 19) WZ = (uint16_t)(IX + 10); mem_write(b, WZ, E);
		AT(0x1710, 10)    PC = WZ = pop(b); return;
	L1711:
		AT(0x1711,  7)    compare(b, 0x02);
		AT(0x1713,  7)    if (relative_branch(b, 0x1719, F & CARRY)) goto L1719;
		AT(0x1715,  7)    E = 0x2D;
		AT(0x1717, 12)    WZ = 0x170B; goto L170B;
	L1719:
		AT(0x1719,  7)    E = 0x2F;
		AT(0x171B, 12)    WZ = 0x170B; goto L170B;
	default: missing_routine(b);
	}
}
