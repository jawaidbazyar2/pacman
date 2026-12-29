#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $23ED  clear the screen or only the maze */
void j_23ed(Board *b)
{
	switch (PC) {
		AT(0x23ED,  4)    A = B;
		AT(0x23EE, 11)    push(b, 0x23EF); PC = WZ = 0x0020; return; /* 2 handlers */
	default: missing_routine(b);
	}
}

/* $23F3  clear the full screen */
void j_23f3(Board *b)
{
	switch (PC) {
		AT(0x23F3,  7)    A = 0x40;
		AT(0x23F5, 10)    BC = 0x0004;
		AT(0x23F8, 10)    HL = TILE_RAM;
	L23FB:
		AT(0x23FB, 11)    if (!invoke(j_0008, 0x23FC)) return;
		AT(0x23FC,  4)    C = decrement(b, C);
		AT(0x23FD,  7)    if (relative_branch(b, 0x23FB, !(F & ZERO))) goto L23FB;
		AT(0x23FF, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2400  clear the playfield */
void j_2400(Board *b)
{
	switch (PC) {
		AT(0x2400,  7)    A = 0x40;
		AT(0x2402, 10)    HL = 0x4040;
		AT(0x2405, 10)    BC = 0x8004;
	L2408:
		AT(0x2408, 11)    if (!invoke(j_0008, 0x2409)) return;
		AT(0x2409,  4)    C = decrement(b, C);
		AT(0x240A,  7)    if (relative_branch(b, 0x2408, !(F & ZERO))) goto L2408;
		AT(0x240C, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $240D  clear color RAM */
void j_240d(Board *b)
{
	switch (PC) {
		AT(0x240D,  4)    A = 0; F = ZERO | PV;
		AT(0x240E, 10)    BC = 0x0004;
		AT(0x2411, 10)    HL = COLOR_RAM;
	L2414:
		AT(0x2414, 11)    if (!invoke(j_0008, 0x2415)) return;
		AT(0x2415,  4)    C = decrement(b, C);
		AT(0x2416,  7)    if (relative_branch(b, 0x2414, !(F & ZERO))) goto L2414;
		AT(0x2418, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2419  draw the maze */
void j_2419(Board *b)
{
	switch (PC) {
		AT(0x2419, 10)    HL = TILE_RAM;
		AT(0x241C, 10)    BC = 0x3435;
	L241F:
		AT(0x241F,  7)    A = load_byte(b, BC);
		AT(0x2420,  4)    F = logic_flags(A) | HALF;
		AT(0x2421,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x2422, 10)    WZ = 0x242C; if (F & SIGN) goto L242C;
		AT(0x2425,  4)    E = A;
		AT(0x2426,  7)    D = 0x00;
		AT(0x2428, 11)    HL = add16(b, HL, DE);
		AT(0x2429,  6)    --HL;
		AT(0x242A,  6)    ++BC;
		AT(0x242B,  7)    A = load_byte(b, BC);
	L242C:
		AT(0x242C,  6)    ++HL;
		AT(0x242D,  7)    mem_write(b, HL, A);
		AT(0x242E, 11)    push(b, AF);
		AT(0x242F, 11)    push(b, HL);
		AT(0x2430, 10)    DE = 0x83E0;
		AT(0x2433,  4)    A = L;
		AT(0x2434,  7)    A &= 0x1F; F = logic_flags(A) | HALF;
		AT(0x2436,  4)    A = add8(b, A, A, 0);
		AT(0x2437,  7)    H = 0x00;
		AT(0x2439,  4)    L = A;
		AT(0x243A, 11)    HL = add16(b, HL, DE);
		AT(0x243B, 10)    DE = pop(b);
		AT(0x243C,  4)    F = logic_flags(A) | HALF;
		EXT(0x243D, 15)   HL = wide_carry(b, DE, 1);
		AT(0x243F, 10)    AF = pop(b);
		AT(0x2440,  7)    A ^= 0x01; F = logic_flags(A);
		AT(0x2442,  7)    mem_write(b, HL, A);
		AT(0x2443,  4)    swap16(&DE, &HL);
		AT(0x2444,  6)    ++BC;
		AT(0x2445, 10)    WZ = 0x241F; goto L241F;
	default: missing_routine(b);
	}
}

/* $2448  draw this maze's pellets */
void j_2448(Board *b)
{
	switch (PC) {
		AT(0x2448, 10)    HL = TILE_RAM;
		INDEX(0x244B, 14) IX = PILL_BITMAP;
		INDEX(0x244F, 14) IY = 0x35B5;
		AT(0x2453,  7)    D = 0x00;
		AT(0x2455,  7)    B = 0x1E;
	L2457:
		AT(0x2457,  7)    C = 0x08;
		INDEX(0x2459, 19) WZ = (uint16_t)(IX + 0); A = mem_read(b, WZ);
	L245C:
		INDEX(0x245C, 19) WZ = (uint16_t)(IY + 0); E = mem_read(b, WZ);
		AT(0x245F, 11)    HL = add16(b, HL, DE);
		AT(0x2460,  4)    rotate_left(b, A >> 7);
		AT(0x2461,  7)    if (relative_branch(b, 0x2465, !(F & CARRY))) goto L2465;
		AT(0x2463, 10)    mem_write(b, HL, 0x10);
	L2465:
		INDEX(0x2465, 10) ++IY;
		AT(0x2467,  4)    C = decrement(b, C);
		AT(0x2468,  7)    if (relative_branch(b, 0x245C, !(F & ZERO))) goto L245C;
		INDEX(0x246A, 10) ++IX;
		AT(0x246C,  4)    B = decrement(b, B);
		AT(0x246D,  7)    if (relative_branch(b, 0x2457, !(F & ZERO))) goto L2457;
		AT(0x246F, 10)    HL = POWER_PILL_DATA;
		AT(0x2472, 10)    DE = 0x4064;
		EXT(0x2475, 16)   transfer(b, 0x2475, 0);
		AT(0x2477, 10)    DE = 0x4078;
		EXT(0x247A, 16)   transfer(b, 0x247A, 0);
		AT(0x247C, 10)    DE = 0x4384;
		EXT(0x247F, 16)   transfer(b, 0x247F, 0);
		AT(0x2481, 10)    DE = 0x4398;
		EXT(0x2484, 16)   transfer(b, 0x2484, 0);
		AT(0x2486, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2487  build the pellet bitmap for this maze */
void j_2487(Board *b)
{
	switch (PC) {
		AT(0x2487, 10)    HL = TILE_RAM;
		INDEX(0x248A, 14) IX = PILL_BITMAP;
		INDEX(0x248E, 14) IY = 0x35B5;
		AT(0x2492,  7)    D = 0x00;
		AT(0x2494,  7)    B = 0x1E;
	L2496:
		AT(0x2496,  7)    C = 0x08;
	L2498:
		INDEX(0x2498, 19) WZ = (uint16_t)(IY + 0); E = mem_read(b, WZ);
		AT(0x249B, 11)    HL = add16(b, HL, DE);
		AT(0x249C,  7)    A = mem_read(b, HL);
		AT(0x249D,  7)    compare(b, 0x10);
		AT(0x249F,  4)    F = (F & 0xC4) | (A & XY) | CARRY;
		AT(0x24A0,  7)    if (relative_branch(b, 0x24A3, F & ZERO)) goto L24A3;
		AT(0x24A2,  4)    F = (F & 0xC4) | (A & XY) | ((F & CARRY) ? HALF : CARRY);
	L24A3:
		INDEX(0x24A3, 23) WZ = (uint16_t)(IX + 0); mem_write(b, WZ, shift_left(b, mem_read(b, WZ), F & CARRY));
		INDEX(0x24A7, 10) ++IY;
		AT(0x24A9,  4)    C = decrement(b, C);
		AT(0x24AA,  7)    if (relative_branch(b, 0x2498, !(F & ZERO))) goto L2498;
		INDEX(0x24AC, 10) ++IX;
		AT(0x24AE,  4)    B = decrement(b, B);
		AT(0x24AF,  7)    if (relative_branch(b, 0x2496, !(F & ZERO))) goto L2496;
		AT(0x24B1, 10)    HL = 0x4064;
		AT(0x24B4, 10)    DE = POWER_PILL_DATA;
		EXT(0x24B7, 16)   transfer(b, 0x24B7, 0);
		AT(0x24B9, 10)    HL = 0x4078;
		EXT(0x24BC, 16)   transfer(b, 0x24BC, 0);
		AT(0x24BE, 10)    HL = 0x4384;
		EXT(0x24C1, 16)   transfer(b, 0x24C1, 0);
		AT(0x24C3, 10)    HL = 0x4398;
		EXT(0x24C6, 16)   transfer(b, 0x24C6, 0);
		AT(0x24C8, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $24C9  fill the pellet bitmap with "present" */
void j_24c9(Board *b)
{
	switch (PC) {
		AT(0x24C9, 10)    HL = PILL_BITMAP;
		AT(0x24CC,  7)    A = 0xFF;
		AT(0x24CE,  7)    B = 0x1E;
		AT(0x24D0, 11)    if (!invoke(j_0008, 0x24D1)) return;
		AT(0x24D1,  7)    A = 0x14;
		AT(0x24D3,  7)    B = 0x04;
		AT(0x24D5, 11)    if (!invoke(j_0008, 0x24D6)) return;
		AT(0x24D6, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $24D7  color the maze */
void j_24d7(Board *b)
{
	switch (PC) {
		AT(0x24D7,  4)    E = B;
		AT(0x24D8,  4)    A = B;
		AT(0x24D9,  7)    compare(b, 0x02);
		AT(0x24DB,  7)    A = 0x1F;
		AT(0x24DD,  7)    if (relative_branch(b, 0x24E1, F & ZERO)) goto L24E1;
		AT(0x24DF,  7)    A = 0x10;
	L24E1:
		AT(0x24E1, 10)    HL = 0x4440;
		AT(0x24E4, 10)    BC = 0x8004;
	L24E7:
		AT(0x24E7, 11)    if (!invoke(j_0008, 0x24E8)) return;
		AT(0x24E8,  4)    C = decrement(b, C);
		AT(0x24E9,  7)    if (relative_branch(b, 0x24E7, !(F & ZERO))) goto L24E7;
		AT(0x24EB,  7)    A = 0x0F;
		AT(0x24ED,  7)    B = 0x40;
		AT(0x24EF, 10)    HL = 0x47C0;
		AT(0x24F2, 11)    if (!invoke(j_0008, 0x24F3)) return;
		AT(0x24F3,  4)    A = E;
		AT(0x24F4,  7)    compare(b, 0x01);
		AT(0x24F6,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x24F7,  7)    A = 0x1A;
		AT(0x24F9, 10)    DE = 0x0020;
		AT(0x24FC,  7)    B = 0x06;
		INDEX(0x24FE, 14) IX = 0x45A0;
		do {
			INDEX(0x2502, 19) WZ = (uint16_t)(IX + 12); mem_write(b, WZ, A);
			INDEX(0x2505, 19) WZ = (uint16_t)(IX + 24); mem_write(b, WZ, A);
			INDEX(0x2508, 15) IX = add16(b, IX, DE);
			AT(0x250A,  8)    relative_branch(b, 0x2502, --B);
		} while (B);
		AT(0x250C,  7)    A = 0x1B;
		AT(0x250E,  7)    B = 0x05;
		INDEX(0x2510, 14) IX = 0x4440;
		do {
			INDEX(0x2514, 19) WZ = (uint16_t)(IX + 14); mem_write(b, WZ, A);
			INDEX(0x2517, 19) WZ = (uint16_t)(IX + 15); mem_write(b, WZ, A);
			INDEX(0x251A, 19) WZ = (uint16_t)(IX + 16); mem_write(b, WZ, A);
			INDEX(0x251D, 15) IX = add16(b, IX, DE);
			AT(0x251F,  8)    relative_branch(b, 0x2514, --B);
		} while (B);
		AT(0x2521,  7)    B = 0x05;
		INDEX(0x2523, 14) IX = 0x4720;
		do {
			INDEX(0x2527, 19) WZ = (uint16_t)(IX + 14); mem_write(b, WZ, A);
			INDEX(0x252A, 19) WZ = (uint16_t)(IX + 15); mem_write(b, WZ, A);
			INDEX(0x252D, 19) WZ = (uint16_t)(IX + 16); mem_write(b, WZ, A);
			INDEX(0x2530, 15) IX = add16(b, IX, DE);
			AT(0x2532,  8)    relative_branch(b, 0x2527, --B);
		} while (B);
		AT(0x2534,  7)    A = 0x18;
		AT(0x2536, 13)    store_byte(b, 0x45ED, A);
		AT(0x2539, 13)    store_byte(b, 0x460D, A);
		AT(0x253C, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $253D  place Pac-Man and the ghosts for a board */
void j_253d(Board *b)
{
	switch (PC) {
		INDEX(0x253D, 14) IX = 0x4C00;
		INDEX(0x2541, 19) WZ = (uint16_t)(IX + 2); mem_write(b, WZ, 0x20);
		INDEX(0x2545, 19) WZ = (uint16_t)(IX + 4); mem_write(b, WZ, 0x20);
		INDEX(0x2549, 19) WZ = (uint16_t)(IX + 6); mem_write(b, WZ, 0x20);
		INDEX(0x254D, 19) WZ = (uint16_t)(IX + 8); mem_write(b, WZ, 0x20);
		INDEX(0x2551, 19) WZ = (uint16_t)(IX + 10); mem_write(b, WZ, 0x2C);
		INDEX(0x2555, 19) WZ = (uint16_t)(IX + 12); mem_write(b, WZ, 0x3F);
		INDEX(0x2559, 19) WZ = (uint16_t)(IX + 3); mem_write(b, WZ, 0x01);
		INDEX(0x255D, 19) WZ = (uint16_t)(IX + 5); mem_write(b, WZ, 0x03);
		INDEX(0x2561, 19) WZ = (uint16_t)(IX + 7); mem_write(b, WZ, 0x05);
		INDEX(0x2565, 19) WZ = (uint16_t)(IX + 9); mem_write(b, WZ, 0x07);
		INDEX(0x2569, 19) WZ = (uint16_t)(IX + 11); mem_write(b, WZ, 0x09);
		INDEX(0x256D, 19) WZ = (uint16_t)(IX + 13); mem_write(b, WZ, 0x00);
		AT(0x2571,  4)    A = B;
		AT(0x2572,  4)    F = logic_flags(A) | HALF;
		AT(0x2573, 10)    WZ = 0x260F; if (!(F & ZERO)) goto L260F;
		AT(0x2576, 10)    HL = 0x8064;
		AT(0x2579, 16)    store_pair(b, RED_Y, HL);
		AT(0x257C, 10)    HL = 0x807C;
		AT(0x257F, 16)    store_pair(b, PINK_Y, HL);
		AT(0x2582, 10)    HL = 0x907C;
		AT(0x2585, 16)    store_pair(b, BLUE_Y, HL);
		AT(0x2588, 10)    HL = 0x707C;
		AT(0x258B, 16)    store_pair(b, ORANGE_Y, HL);
		AT(0x258E, 10)    HL = 0x80C4;
		AT(0x2591, 16)    store_pair(b, PAC_Y, HL);
		AT(0x2594, 10)    HL = 0x2E2C;
		AT(0x2597, 16)    store_pair(b, RED_TILE_Y, HL);
		AT(0x259A, 16)    store_pair(b, RED_TILE_Y2, HL);
		AT(0x259D, 10)    HL = 0x2E2F;
		AT(0x25A0, 16)    store_pair(b, PINK_TILE_Y, HL);
		AT(0x25A3, 16)    store_pair(b, PINK_TILE_Y2, HL);
		AT(0x25A6, 10)    HL = 0x302F;
		AT(0x25A9, 16)    store_pair(b, BLUE_TILE_Y, HL);
		AT(0x25AC, 16)    store_pair(b, BLUE_TILE_Y2, HL);
		AT(0x25AF, 10)    HL = 0x2C2F;
		AT(0x25B2, 16)    store_pair(b, ORANGE_TILE_Y, HL);
		AT(0x25B5, 16)    store_pair(b, ORANGE_TILE_Y2, HL);
		AT(0x25B8, 10)    HL = 0x2E38;
		AT(0x25BB, 16)    store_pair(b, PAC_DEMO_TILE_Y, HL);
		AT(0x25BE, 16)    store_pair(b, PAC_TILE_Y, HL);
		AT(0x25C1, 10)    HL = 0x0100;
		AT(0x25C4, 16)    store_pair(b, RED_TILE_DY, HL);
		AT(0x25C7, 16)    store_pair(b, RED_TILE_DY2, HL);
		AT(0x25CA, 10)    HL = 0x0001;
		AT(0x25CD, 16)    store_pair(b, PINK_TILE_DY, HL);
		AT(0x25D0, 16)    store_pair(b, PINK_TILE_DY2, HL);
		AT(0x25D3, 10)    HL = 0x00FF;
		AT(0x25D6, 16)    store_pair(b, BLUE_TILE_DY, HL);
		AT(0x25D9, 16)    store_pair(b, BLUE_TILE_DY2, HL);
		AT(0x25DC, 10)    HL = 0x00FF;
		AT(0x25DF, 16)    store_pair(b, ORANGE_TILE_DY, HL);
		AT(0x25E2, 16)    store_pair(b, ORANGE_TILE_DY2, HL);
		AT(0x25E5, 10)    HL = 0x0100;
		AT(0x25E8, 16)    store_pair(b, PAC_TILE_DY, HL);
		AT(0x25EB, 16)    store_pair(b, PAC_WANTED_TILE_DY, HL);
		AT(0x25EE, 10)    HL = 0x0102;
		AT(0x25F1, 16)    store_pair(b, RED_PREV_DIR, HL);
		AT(0x25F4, 16)    store_pair(b, RED_DIR, HL);
		AT(0x25F7, 10)    HL = 0x0303;
		AT(0x25FA, 16)    store_pair(b, BLUE_PREV_DIR, HL);
		AT(0x25FD, 16)    store_pair(b, BLUE_DIR, HL);
		AT(0x2600,  7)    A = 0x02;
		AT(0x2602, 13)    store_byte(b, PAC_DIR, A);
		AT(0x2605, 13)    store_byte(b, PAC_WANTED_DIR, A);
		AT(0x2608, 10)    HL = 0x0000;
		AT(0x260B, 16)    store_pair(b, FRUIT_POS_LO, HL);
		AT(0x260E, 10)    PC = WZ = pop(b); return;
	L260F:
		AT(0x260F, 10)    HL = 0x0094;
		AT(0x2612, 16)    store_pair(b, RED_Y, HL);
		AT(0x2615, 16)    store_pair(b, PINK_Y, HL);
		AT(0x2618, 16)    store_pair(b, BLUE_Y, HL);
		AT(0x261B, 16)    store_pair(b, ORANGE_Y, HL);
		AT(0x261E, 10)    HL = 0x1E32;
		AT(0x2621, 16)    store_pair(b, RED_TILE_Y, HL);
		AT(0x2624, 16)    store_pair(b, PINK_TILE_Y, HL);
		AT(0x2627, 16)    store_pair(b, BLUE_TILE_Y, HL);
		AT(0x262A, 16)    store_pair(b, ORANGE_TILE_Y, HL);
		AT(0x262D, 16)    store_pair(b, RED_TILE_Y2, HL);
		AT(0x2630, 16)    store_pair(b, PINK_TILE_Y2, HL);
		AT(0x2633, 16)    store_pair(b, BLUE_TILE_Y2, HL);
		AT(0x2636, 16)    store_pair(b, ORANGE_TILE_Y2, HL);
		AT(0x2639, 10)    HL = 0x0100;
		AT(0x263C, 16)    store_pair(b, RED_TILE_DY, HL);
		AT(0x263F, 16)    store_pair(b, PINK_TILE_DY, HL);
		AT(0x2642, 16)    store_pair(b, BLUE_TILE_DY, HL);
		AT(0x2645, 16)    store_pair(b, ORANGE_TILE_DY, HL);
		AT(0x2648, 16)    store_pair(b, RED_TILE_DY2, HL);
		AT(0x264B, 16)    store_pair(b, PINK_TILE_DY2, HL);
		AT(0x264E, 16)    store_pair(b, BLUE_TILE_DY2, HL);
		AT(0x2651, 16)    store_pair(b, ORANGE_TILE_DY2, HL);
		AT(0x2654, 16)    store_pair(b, PAC_TILE_DY, HL);
		AT(0x2657, 16)    store_pair(b, PAC_WANTED_TILE_DY, HL);
		AT(0x265A, 10)    HL = RED_PREV_DIR;
		AT(0x265D,  7)    A = 0x02;
		AT(0x265F,  7)    B = 0x09;
		AT(0x2661, 11)    if (!invoke(j_0008, 0x2662)) return;
		AT(0x2662, 13)    store_byte(b, PAC_WANTED_DIR, A);
		AT(0x2665, 10)    HL = 0x0894;
		AT(0x2668, 16)    store_pair(b, PAC_Y, HL);
		AT(0x266B, 10)    HL = 0x1F32;
		AT(0x266E, 16)    store_pair(b, PAC_DEMO_TILE_Y, HL);
		AT(0x2671, 16)    store_pair(b, PAC_TILE_Y, HL);
		AT(0x2674, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2675  clear the fruit, Pac-Man, and the four ghosts */
void j_2675(Board *b)
{
	switch (PC) {
		AT(0x2675, 10)    HL = 0x0000;
		AT(0x2678, 16)    store_pair(b, FRUIT_POS_LO, HL);
		AT(0x267B, 16)    store_pair(b, PAC_Y, HL);
		PC = j_267e_addr; return;
	default: missing_routine(b);
	}
}

/* $267E  store HL into the four ghost positions */
void j_267e(Board *b)
{
	switch (PC) {
		AT(0x267E, 16)    store_pair(b, RED_Y, HL);
		AT(0x2681, 16)    store_pair(b, PINK_Y, HL);
		AT(0x2684, 16)    store_pair(b, BLUE_Y, HL);
		AT(0x2687, 16)    store_pair(b, ORANGE_Y, HL);
		AT(0x268A, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $268B  reset the ghost-house timer */
void j_268b(Board *b)
{
	switch (PC) {
		AT(0x268B,  7)    A = 0x55;
		AT(0x268D, 13)    store_byte(b, GHOST_HOME_MOVE_COUNTER, A);
		AT(0x2690,  4)    B = decrement(b, B);
		AT(0x2691,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x2692,  7)    A = 0x01;
		AT(0x2694, 13)    store_byte(b, RED_SUBSTATE, A);
		AT(0x2697, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2698  select demo mode */
void j_2698(Board *b)
{
	switch (PC) {
		AT(0x2698,  7)    A = 0x01;
		AT(0x269A, 13)    store_byte(b, GAME_MODE, A);
		AT(0x269D,  4)    A = 0; F = ZERO | PV;
		AT(0x269E, 13)    store_byte(b, GAME_MODE_SUB0, A);
		AT(0x26A1, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $26A2  clear the actor block */
void j_26a2(Board *b)
{
	switch (PC) {
		AT(0x26A2,  4)    A = 0; F = ZERO | PV;
		AT(0x26A3, 10)    DE = RED_Y;
	L26A6:
		AT(0x26A6, 10)    HL = GAME_MODE;
		AT(0x26A9,  7)    store_byte(b, DE, A);
		AT(0x26AA,  6)    ++DE;
		AT(0x26AB,  4)    F = logic_flags(A) | HALF;
		EXT(0x26AC, 15)   HL = wide_carry(b, DE, 1);
		AT(0x26AE, 10)    WZ = 0x26A6; if (!(F & ZERO)) goto L26A6;
		AT(0x26B1, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2A35  blank pellets out of the maze */
void j_2a35(Board *b)
{
	switch (PC) {
		AT(0x2A35, 10)    DE = 0x4040;
	L2A38:
		AT(0x2A38, 10)    HL = 0x43C0;
		AT(0x2A3B,  4)    F = logic_flags(A) | HALF;
		EXT(0x2A3C, 15)   HL = wide_carry(b, DE, 1);
		AT(0x2A3E,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x2A3F,  7)    A = load_byte(b, DE);
		AT(0x2A40,  7)    compare(b, 0x10);
		AT(0x2A42, 10)    WZ = 0x2A53; if (F & ZERO) goto L2A53;
		AT(0x2A45,  7)    compare(b, 0x12);
		AT(0x2A47, 10)    WZ = 0x2A53; if (F & ZERO) goto L2A53;
		AT(0x2A4A,  7)    compare(b, 0x14);
		AT(0x2A4C, 10)    WZ = 0x2A53; if (F & ZERO) goto L2A53;
		AT(0x2A4F,  6)    ++DE;
		AT(0x2A50, 10)    WZ = 0x2A38; goto L2A38;
	L2A53:
		AT(0x2A53,  7)    A = 0x40;
		AT(0x2A55,  7)    store_byte(b, DE, A);
		AT(0x2A56,  6)    ++DE;
		AT(0x2A57, 10)    WZ = 0x2A38; goto L2A38;
	default: missing_routine(b);
	}
}
