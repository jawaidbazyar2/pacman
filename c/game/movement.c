#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $1806  move Pac-Man one step when her speed pattern says to */
void j_1806(Board *b)
{
	switch (PC) {
		AT(0x1806, 10)    HL = PAC_MOVE_DELAY;
		AT(0x1809,  7)    A = 0xFF;
		AT(0x180B,  7)    compare(b, mem_read(b, HL));
		AT(0x180C, 10)    WZ = 0x1811; if (F & ZERO) goto L1811;
		AT(0x180F, 11)    mem_write(b, HL, decrement(b, mem_read(b, HL)));
		AT(0x1810, 10)    PC = WZ = pop(b); return;
	L1811:
		AT(0x1811, 13)    A = load_byte(b, POWER_PILL_ACTIVE);
		AT(0x1814,  4)    F = logic_flags(A) | HALF;
		AT(0x1815, 10)    WZ = 0x182F; if (F & ZERO) goto L182F;
		AT(0x1818, 16)    HL = load_pair(b, 0x4D4C);
		AT(0x181B, 11)    HL = add16(b, HL, HL);
		AT(0x181C, 16)    store_pair(b, 0x4D4C, HL);
		AT(0x181F, 16)    HL = load_pair(b, SPEED_PAT_PAC_ENERGIZED);
		EXT(0x1822, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1824, 16)    store_pair(b, SPEED_PAT_PAC_ENERGIZED, HL);
		AT(0x1827,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1828, 10)    HL = 0x4D4C;
		AT(0x182B, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x182C, 10)    WZ = 0x1843; goto L1843;
	L182F:
		AT(0x182F, 16)    HL = load_pair(b, 0x4D48);
		AT(0x1832, 11)    HL = add16(b, HL, HL);
		AT(0x1833, 16)    store_pair(b, 0x4D48, HL);
		AT(0x1836, 16)    HL = load_pair(b, SPEED_PAT_PAC_NORMAL);
		EXT(0x1839, 15)   HL = wide_carry(b, HL, 0);
		AT(0x183B, 16)    store_pair(b, SPEED_PAT_PAC_NORMAL, HL);
		AT(0x183E,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x183F, 10)    HL = 0x4D48;
		AT(0x1842, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
	L1843:
		AT(0x1843, 13)    A = load_byte(b, DOTS_EATEN);
		AT(0x1846, 13)    store_byte(b, PILLS_SINCE_PAC_MOVE, A);
		AT(0x1849, 13)    A = load_byte(b, DIP_COCKTAIL);
		AT(0x184C,  4)    C = A;
		AT(0x184D, 13)    A = load_byte(b, PLAYER_NUMBER);
		AT(0x1850,  4)    A &= C; F = logic_flags(A) | HALF;
		AT(0x1851,  4)    C = A;
		AT(0x1852, 10)    HL = PAC_TILE_X;
		AT(0x1855,  7)    A = mem_read(b, HL);
		AT(0x1856,  7)    B = 0x21;
		AT(0x1858,  4)    A = sub8(b, A, B, 0);
		AT(0x1859,  7)    if (relative_branch(b, 0x1864, F & CARRY)) goto L1864;
		AT(0x185B,  7)    A = mem_read(b, HL);
		AT(0x185C,  7)    B = 0x3B;
		AT(0x185E,  4)    A = sub8(b, A, B, 0);
		AT(0x185F,  7)    if (relative_branch(b, 0x1864, !(F & CARRY))) goto L1864;
		AT(0x1861, 10)    WZ = 0x18AB; goto L18AB;
	L1864:
		AT(0x1864,  7)    A = 0x01;
		AT(0x1866, 13)    store_byte(b, PAC_ENTERING_TUNNEL, A);
		AT(0x1869, 13)    A = load_byte(b, GAME_MODE);
		AT(0x186C,  7)    compare(b, 0x01);
		AT(0x186E, 10)    WZ = 0x1A19; if (F & ZERO) { PC = j_1a19_addr; return; }
		AT(0x1871, 13)    A = load_byte(b, LEVEL_STATE);
		AT(0x1874,  7)    compare(b, 0x10);
		AT(0x1876, 10)    WZ = 0x1A19; if (!(F & CARRY)) { PC = j_1a19_addr; return; }
		AT(0x1879,  4)    A = C;
		AT(0x187A,  4)    F = logic_flags(A) | HALF;
		AT(0x187B,  7)    if (relative_branch(b, 0x1883, F & ZERO)) goto L1883;
		AT(0x187D, 13)    A = load_byte(b, IN1);
		AT(0x1880, 10)    WZ = 0x1886; goto L1886;
	L1883:
		AT(0x1883, 13)    A = load_byte(b, IN0);
	L1886:
		EXT(0x1886,  8)   test_bit(b, A, 0x02, A);
		AT(0x1888, 10)    WZ = 0x1899; if (!(F & ZERO)) goto L1899;
		AT(0x188B, 16)    HL = load_pair(b, 0x3303);
		AT(0x188E,  7)    A = 0x02;
		AT(0x1890, 13)    store_byte(b, PAC_DIR, A);
		AT(0x1893, 16)    store_pair(b, PAC_TILE_DY, HL);
		AT(0x1896, 10)    WZ = 0x1950; PC = j_1950_addr; return;
	L1899:
		EXT(0x1899,  8)   test_bit(b, A, 0x04, A);
		AT(0x189B, 10)    WZ = 0x1950; if (!(F & ZERO)) { PC = j_1950_addr; return; }
		AT(0x189E, 16)    HL = load_pair(b, 0x32FF);
		AT(0x18A1,  4)    A = 0; F = ZERO | PV;
		AT(0x18A2, 13)    store_byte(b, PAC_DIR, A);
		AT(0x18A5, 16)    store_pair(b, PAC_TILE_DY, HL);
		AT(0x18A8, 10)    WZ = 0x1950; PC = j_1950_addr; return;
	L18AB:
		AT(0x18AB, 13)    A = load_byte(b, GAME_MODE);
		AT(0x18AE,  7)    compare(b, 0x01);
		AT(0x18B0, 10)    WZ = 0x1A19; if (F & ZERO) { PC = j_1a19_addr; return; }
		AT(0x18B3, 13)    A = load_byte(b, LEVEL_STATE);
		AT(0x18B6,  7)    compare(b, 0x10);
		AT(0x18B8, 10)    WZ = 0x1A19; if (!(F & CARRY)) { PC = j_1a19_addr; return; }
		AT(0x18BB,  4)    A = C;
		AT(0x18BC,  4)    F = logic_flags(A) | HALF;
		AT(0x18BD,  7)    if (relative_branch(b, 0x18C5, F & ZERO)) goto L18C5;
		AT(0x18BF, 13)    A = load_byte(b, IN1);
		AT(0x18C2, 10)    WZ = 0x18C8; goto L18C8;
	L18C5:
		AT(0x18C5, 13)    A = load_byte(b, IN0);
	L18C8:
		EXT(0x18C8,  8)   test_bit(b, A, 0x02, A);
		AT(0x18CA, 10)    WZ = 0x1AC9; if (F & ZERO) { PC = j_1ac9_addr; return; }
		EXT(0x18CD,  8)   test_bit(b, A, 0x04, A);
		AT(0x18CF, 10)    WZ = 0x1AD9; if (F & ZERO) { PC = j_1ad9_addr; return; }
		EXT(0x18D2,  8)   test_bit(b, A, 0x01, A);
		AT(0x18D4, 10)    WZ = 0x1AE8; if (F & ZERO) { PC = j_1ae8_addr; return; }
		EXT(0x18D7,  8)   test_bit(b, A, 0x08, A);
		AT(0x18D9, 10)    WZ = 0x1AF8; if (F & ZERO) { PC = j_1af8_addr; return; }
		AT(0x18DC, 16)    HL = load_pair(b, PAC_TILE_DY);
		AT(0x18DF, 16)    store_pair(b, PAC_WANTED_TILE_DY, HL);
		AT(0x18E2,  7)    B = 0x01;
		PC = j_18e4_addr; return;
	default: missing_routine(b);
	}
}

/* $18E4  update the player position after steering */
void j_18e4(Board *b)
{
	switch (PC) {
		INDEX(0x18E4, 14) IX = PAC_WANTED_TILE_DY;
		INDEX(0x18E8, 14) IY = PAC_TILE_Y;
		AT(0x18EC, 17)    if (!invoke(j_200f, 0x18EF)) return;
		AT(0x18EF,  7)    A &= 0xC0; F = logic_flags(A) | HALF;
		AT(0x18F1,  7)    A = sub8(b, A, 0xC0, 0);
		AT(0x18F3,  7)    if (relative_branch(b, 0x1940, !(F & ZERO))) goto L1940;
		AT(0x18F5,  4)    B = decrement(b, B);
		AT(0x18F6, 10)    WZ = 0x1916; if (!(F & ZERO)) goto L1916;
		AT(0x18F9, 13)    A = load_byte(b, PAC_DIR);
		AT(0x18FC,  4)    rotate_right(b, A & 1);
		AT(0x18FD, 10)    WZ = 0x190B; if (F & CARRY) goto L190B;
		AT(0x1900, 13)    A = load_byte(b, PAC_X);
		AT(0x1903,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1905,  7)    compare(b, 0x04);
		AT(0x1907,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1908, 10)    WZ = 0x1940; goto L1940;
	L190B:
		AT(0x190B, 13)    A = load_byte(b, PAC_Y);
		AT(0x190E,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1910,  7)    compare(b, 0x04);
		AT(0x1912,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1913, 10)    WZ = 0x1940; goto L1940;
	L1916:
		INDEX(0x1916, 14) IX = PAC_TILE_DY;
		AT(0x191A, 17)    if (!invoke(j_200f, 0x191D)) return;
		AT(0x191D,  7)    A &= 0xC0; F = logic_flags(A) | HALF;
		AT(0x191F,  7)    A = sub8(b, A, 0xC0, 0);
		AT(0x1921,  7)    if (relative_branch(b, 0x1950, !(F & ZERO))) { PC = j_1950_addr; return; }
		AT(0x1923, 13)    A = load_byte(b, PAC_DIR);
		AT(0x1926,  4)    rotate_right(b, A & 1);
		AT(0x1927, 10)    WZ = 0x1935; if (F & CARRY) goto L1935;
		AT(0x192A, 13)    A = load_byte(b, PAC_X);
		AT(0x192D,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x192F,  7)    compare(b, 0x04);
		AT(0x1931,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1932, 10)    WZ = 0x1950; PC = j_1950_addr; return;
	L1935:
		AT(0x1935, 13)    A = load_byte(b, PAC_Y);
		AT(0x1938,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x193A,  7)    compare(b, 0x04);
		AT(0x193C,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x193D, 10)    WZ = 0x1950; PC = j_1950_addr; return;
	L1940:
		AT(0x1940, 16)    HL = load_pair(b, PAC_WANTED_TILE_DY);
		AT(0x1943, 16)    store_pair(b, PAC_TILE_DY, HL);
		AT(0x1946,  4)    B = decrement(b, B);
		AT(0x1947, 10)    WZ = 0x1950; if (F & ZERO) { PC = j_1950_addr; return; }
		AT(0x194A, 13)    A = load_byte(b, PAC_WANTED_DIR);
		AT(0x194D, 13)    store_byte(b, PAC_DIR, A);
		PC = j_1950_addr; return;
	default: missing_routine(b);
	}
}

/* $1950  advance the player in the selected direction */
void j_1950(Board *b)
{
	switch (PC) {
		INDEX(0x1950, 14) IX = PAC_TILE_DY;
		INDEX(0x1954, 14) IY = PAC_Y;
		AT(0x1958, 17)    if (!invoke(j_2000, 0x195B)) return;
		AT(0x195B, 13)    A = load_byte(b, PAC_DIR);
		AT(0x195E,  4)    rotate_right(b, A & 1);
		AT(0x195F, 10)    WZ = 0x1975; if (F & CARRY) goto L1975;
		AT(0x1962,  4)    A = L;
		AT(0x1963,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1965,  7)    compare(b, 0x04);
		AT(0x1967, 10)    WZ = 0x1985; if (F & ZERO) { PC = j_1985_addr; return; }
		AT(0x196A, 10)    WZ = 0x1971; if (F & CARRY) goto L1971;
		AT(0x196D,  4)    L = decrement(b, L);
		AT(0x196E, 10)    WZ = 0x1985; PC = j_1985_addr; return;
	L1971:
		AT(0x1971,  4)    L = increment(b, L);
		AT(0x1972, 10)    WZ = 0x1985; PC = j_1985_addr; return;
	L1975:
		AT(0x1975,  4)    A = H;
		AT(0x1976,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1978,  7)    compare(b, 0x04);
		AT(0x197A, 10)    WZ = 0x1985; if (F & ZERO) { PC = j_1985_addr; return; }
		AT(0x197D, 10)    WZ = 0x1984; if (F & CARRY) goto L1984;
		AT(0x1980,  4)    H = decrement(b, H);
		AT(0x1981, 10)    WZ = 0x1985; PC = j_1985_addr; return;
	L1984:
		AT(0x1984,  4)    H = increment(b, H);
		PC = j_1985_addr; return;
	default: missing_routine(b);
	}
}

/* $1985  check the current tile for a dot or energizer */
void j_1985(Board *b)
{
	switch (PC) {
		AT(0x1985, 16)    store_pair(b, PAC_Y, HL);
		AT(0x1988, 17)    if (!invoke(j_2018, 0x198B)) return;
		AT(0x198B, 16)    store_pair(b, PAC_TILE_Y, HL);
		INDEX(0x198E, 14) IX = PAC_ENTERING_TUNNEL;
		INDEX(0x1992, 19) WZ = (uint16_t)(IX + 0); A = mem_read(b, WZ);
		INDEX(0x1995, 19) WZ = (uint16_t)(IX + 0); mem_write(b, WZ, 0x00);
		AT(0x1999,  4)    F = logic_flags(A) | HALF;
		AT(0x199A,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x199B, 13)    A = load_byte(b, FRUIT_POS_LO);
		AT(0x199E,  4)    F = logic_flags(A) | HALF;
		AT(0x199F,  7)    if (relative_branch(b, 0x19CD, F & ZERO)) goto L19CD;
		AT(0x19A1, 13)    A = load_byte(b, FRUIT_POINTS);
		AT(0x19A4,  4)    F = logic_flags(A) | HALF;
		AT(0x19A5,  7)    if (relative_branch(b, 0x19CD, F & ZERO)) goto L19CD;
		AT(0x19A7, 16)    HL = load_pair(b, PAC_Y);
		AT(0x19AA, 10)    DE = 0x8094;
		AT(0x19AD,  4)    F = logic_flags(A) | HALF;
		EXT(0x19AE, 15)   HL = wide_carry(b, DE, 1);
		AT(0x19B0,  7)    if (relative_branch(b, 0x19CD, !(F & ZERO))) goto L19CD;
		AT(0x19B2,  7)    B = 0x19;
		AT(0x19B4,  4)    C = A;
		AT(0x19B5, 17)    if (!invoke(j_0042, 0x19B8)) return;
		AT(0x19B8,  7)    C = 0x15;
		AT(0x19BA,  4)    A = add8(b, A, C, 0);
		AT(0x19BB,  4)    C = A;
		AT(0x19BC,  7)    B = 0x1C;
		AT(0x19BE, 17)    if (!invoke(j_0042, 0x19C1)) return;
		AT(0x19C1, 17)    if (!invoke(j_1004, 0x19C4)) return;
		AT(0x19C4, 11)    if (!invoke_inline(j_0030, 0x19C5, 3)) return; /* inline 0x54, 0x05, 0x00 */
		AT(0x19C8, 10)    HL = CH3_E_NUM;
		EXT(0x19CB, 15)   mem_write(b, HL, mem_read(b, HL) | 0x04);
	L19CD:
		AT(0x19CD,  7)    A = 0xFF;
		AT(0x19CF, 13)    store_byte(b, PAC_MOVE_DELAY, A);
		AT(0x19D2, 16)    HL = load_pair(b, PAC_TILE_Y);
		AT(0x19D5, 17)    if (!invoke(j_0065, 0x19D8)) return;
		AT(0x19D8,  7)    A = mem_read(b, HL);
		AT(0x19D9,  7)    compare(b, 0x10);
		AT(0x19DB,  7)    if (relative_branch(b, 0x19E0, F & ZERO)) goto L19E0;
		AT(0x19DD,  7)    compare(b, 0x14);
		AT(0x19DF,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
	L19E0:
		INDEX(0x19E0, 14) IX = DOTS_EATEN;
		INDEX(0x19E4, 23) WZ = (uint16_t)(IX + 0); mem_write(b, WZ, increment(b, mem_read(b, WZ)));
		AT(0x19E7,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		EXT(0x19E9,  8)   A = shift_right(b, A);
		AT(0x19EB,  7)    B = 0x40;
		AT(0x19ED,  7)    mem_write(b, HL, B);
		AT(0x19EE,  7)    B = 0x19;
		AT(0x19F0,  4)    C = A;
		EXT(0x19F1,  8)   C = shift_right(b, C);
		AT(0x19F3, 17)    if (!invoke(j_0042, 0x19F6)) return;
		AT(0x19F6,  4)    A = increment(b, A);
		AT(0x19F7,  7)    compare(b, 0x01);
		AT(0x19F9, 10)    WZ = 0x19FD; if (F & ZERO) goto L19FD;
		AT(0x19FC,  4)    A = add8(b, A, A, 0);
	L19FD:
		AT(0x19FD, 13)    store_byte(b, PAC_MOVE_DELAY, A);
		AT(0x1A00, 17)    if (!invoke(j_1b08, 0x1A03)) return;
		AT(0x1A03, 17)    if (!invoke(j_1a6a, 0x1A06)) return;
		AT(0x1A06, 10)    HL = CH3_E_NUM;
		AT(0x1A09, 13)    A = load_byte(b, DOTS_EATEN);
		AT(0x1A0C,  4)    rotate_right(b, A & 1);
		AT(0x1A0D,  7)    if (relative_branch(b, 0x1A14, F & CARRY)) goto L1A14;
		EXT(0x1A0F, 15)   mem_write(b, HL, mem_read(b, HL) | 0x01);
		EXT(0x1A11, 15)   mem_write(b, HL, mem_read(b, HL) & 0xFD);
		AT(0x1A13, 10)    PC = WZ = pop(b); return;
	L1A14:
		EXT(0x1A14, 15)   mem_write(b, HL, mem_read(b, HL) & 0xFE);
		EXT(0x1A16, 15)   mem_write(b, HL, mem_read(b, HL) | 0x02);
		AT(0x1A18, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1A19  handle a blocked turn or wall */
void j_1a19(Board *b)
{
	switch (PC) {
		AT(0x1A19, 10)    HL = PAC_TILE_DY;
		AT(0x1A1C,  7)    A = mem_read(b, HL);
		AT(0x1A1D,  4)    F = logic_flags(A) | HALF;
		AT(0x1A1E, 10)    WZ = 0x1A2E; if (F & ZERO) goto L1A2E;
		AT(0x1A21, 13)    A = load_byte(b, PAC_Y);
		AT(0x1A24,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1A26,  7)    compare(b, 0x04);
		AT(0x1A28, 10)    WZ = 0x1A38; if (F & ZERO) goto L1A38;
		AT(0x1A2B, 10)    WZ = 0x1A5C; goto L1A5C;
	L1A2E:
		AT(0x1A2E, 13)    A = load_byte(b, PAC_X);
		AT(0x1A31,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1A33,  7)    compare(b, 0x04);
		AT(0x1A35, 10)    WZ = 0x1A5C; if (!(F & ZERO)) goto L1A5C;
	L1A38:
		AT(0x1A38,  7)    A = 0x05;
		AT(0x1A3A, 17)    if (!invoke(j_1ed0, 0x1A3D)) return;
		AT(0x1A3D,  7)    if (relative_branch(b, 0x1A42, F & CARRY)) goto L1A42;
		AT(0x1A3F, 11)    if (!invoke_inline(j_0028, 0x1A40, 2)) return; /* inline 0x17, 0x00 */
	L1A42:
		INDEX(0x1A42, 14) IX = PAC_WANTED_TILE_DY;
		INDEX(0x1A46, 14) IY = PAC_DEMO_TILE_Y;
		AT(0x1A4A, 17)    if (!invoke(j_2000, 0x1A4D)) return;
		AT(0x1A4D, 16)    store_pair(b, PAC_DEMO_TILE_Y, HL);
		AT(0x1A50, 16)    HL = load_pair(b, PAC_WANTED_TILE_DY);
		AT(0x1A53, 16)    store_pair(b, PAC_TILE_DY, HL);
		AT(0x1A56, 13)    A = load_byte(b, PAC_WANTED_DIR);
		AT(0x1A59, 13)    store_byte(b, PAC_DIR, A);
	L1A5C:
		INDEX(0x1A5C, 14) IX = PAC_TILE_DY;
		INDEX(0x1A60, 14) IY = PAC_Y;
		AT(0x1A64, 17)    if (!invoke(j_2000, 0x1A67)) return;
		AT(0x1A67, 10)    WZ = 0x1985; PC = j_1985_addr; return;
	default: missing_routine(b);
	}
}

/* $1A6A  start the power-pill fright timer after an energizer */
void j_1a6a(Board *b)
{
	switch (PC) {
		AT(0x1A6A, 13)    A = load_byte(b, PAC_MOVE_DELAY);
		AT(0x1A6D,  7)    compare(b, 0x06);
		AT(0x1A6F,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		PC = j_1a70_addr; return;
	default: missing_routine(b);
	}
}

/* $1A70  set the ghost reversal flags */
void j_1a70(Board *b)
{
	switch (PC) {
		AT(0x1A70, 16)    HL = load_pair(b, FRIGHTENED_TIME_LO);
		AT(0x1A73, 16)    store_pair(b, FRIGHTENED_TIMER_LO, HL);
		AT(0x1A76,  7)    A = 0x01;
		AT(0x1A78, 13)    store_byte(b, POWER_PILL_ACTIVE, A);
		AT(0x1A7B, 13)    store_byte(b, RED_FRIGHTENED, A);
		AT(0x1A7E, 13)    store_byte(b, PINK_FRIGHTENED, A);
		AT(0x1A81, 13)    store_byte(b, BLUE_FRIGHTENED, A);
		AT(0x1A84, 13)    store_byte(b, ORANGE_FRIGHTENED, A);
		AT(0x1A87, 13)    store_byte(b, RED_REVERSE_FLAG, A);
		AT(0x1A8A, 13)    store_byte(b, PINK_REVERSE_FLAG, A);
		AT(0x1A8D, 13)    store_byte(b, BLUE_REVERSE_FLAG, A);
		AT(0x1A90, 13)    store_byte(b, ORANGE_REVERSE_FLAG, A);
		AT(0x1A93, 13)    store_byte(b, PAC_REVERSE_FLAG, A);
		AT(0x1A96,  4)    A = 0; F = ZERO | PV;
		AT(0x1A97, 13)    store_byte(b, FRIGHTENED_FLASH_COUNTER, A);
		AT(0x1A9A, 13)    store_byte(b, GHOSTS_KILLED_COUNT, A);
		INDEX(0x1A9D, 14) IX = 0x4C00;
		INDEX(0x1AA1, 19) WZ = (uint16_t)(IX + 2); mem_write(b, WZ, 0x1C);
		INDEX(0x1AA5, 19) WZ = (uint16_t)(IX + 4); mem_write(b, WZ, 0x1C);
		INDEX(0x1AA9, 19) WZ = (uint16_t)(IX + 6); mem_write(b, WZ, 0x1C);
		INDEX(0x1AAD, 19) WZ = (uint16_t)(IX + 8); mem_write(b, WZ, 0x1C);
		INDEX(0x1AB1, 19) WZ = (uint16_t)(IX + 3); mem_write(b, WZ, 0x11);
		INDEX(0x1AB5, 19) WZ = (uint16_t)(IX + 5); mem_write(b, WZ, 0x11);
		INDEX(0x1AB9, 19) WZ = (uint16_t)(IX + 7); mem_write(b, WZ, 0x11);
		INDEX(0x1ABD, 19) WZ = (uint16_t)(IX + 9); mem_write(b, WZ, 0x11);
		AT(0x1AC1, 10)    HL = CH2_E_NUM;
		EXT(0x1AC4, 15)   mem_write(b, HL, mem_read(b, HL) | 0x20);
		EXT(0x1AC6, 15)   mem_write(b, HL, mem_read(b, HL) & 0x7F);
		AT(0x1AC8, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1AC9  request a left turn */
void j_1ac9(Board *b)
{
	switch (PC) {
		AT(0x1AC9, 16)    HL = load_pair(b, 0x3303);
		AT(0x1ACC,  7)    A = 0x02;
		AT(0x1ACE, 13)    store_byte(b, PAC_WANTED_DIR, A);
		AT(0x1AD1, 16)    store_pair(b, PAC_WANTED_TILE_DY, HL);
		AT(0x1AD4,  7)    B = 0x00;
		AT(0x1AD6, 10)    WZ = 0x18E4; PC = j_18e4_addr; return;
	default: missing_routine(b);
	}
}

/* $1AD9  request a right turn */
void j_1ad9(Board *b)
{
	switch (PC) {
		AT(0x1AD9, 16)    HL = load_pair(b, 0x32FF);
		AT(0x1ADC,  4)    A = 0; F = ZERO | PV;
		AT(0x1ADD, 13)    store_byte(b, PAC_WANTED_DIR, A);
		AT(0x1AE0, 16)    store_pair(b, PAC_WANTED_TILE_DY, HL);
		AT(0x1AE3,  7)    B = 0x00;
		AT(0x1AE5, 10)    WZ = 0x18E4; PC = j_18e4_addr; return;
	default: missing_routine(b);
	}
}

/* $1AE8  request an upward turn */
void j_1ae8(Board *b)
{
	switch (PC) {
		AT(0x1AE8, 16)    HL = load_pair(b, 0x3305);
		AT(0x1AEB,  7)    A = 0x03;
		AT(0x1AED, 13)    store_byte(b, PAC_WANTED_DIR, A);
		AT(0x1AF0, 16)    store_pair(b, PAC_WANTED_TILE_DY, HL);
		AT(0x1AF3,  7)    B = 0x00;
		AT(0x1AF5, 10)    WZ = 0x18E4; PC = j_18e4_addr; return;
	default: missing_routine(b);
	}
}

/* $1AF8  request a downward turn */
void j_1af8(Board *b)
{
	switch (PC) {
		AT(0x1AF8, 16)    HL = load_pair(b, 0x3301);
		AT(0x1AFB,  7)    A = 0x01;
		AT(0x1AFD, 13)    store_byte(b, PAC_WANTED_DIR, A);
		AT(0x1B00, 16)    store_pair(b, PAC_WANTED_TILE_DY, HL);
		AT(0x1B03,  7)    B = 0x00;
		AT(0x1B05, 10)    WZ = 0x18E4; PC = j_18e4_addr; return;
	default: missing_routine(b);
	}
}
