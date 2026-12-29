#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $2108  the intermission table's jump to cutscene 1 */
void j_2108(Board *b)
{
	switch (PC) {
		AT(0x2108, 13)    A = load_byte(b, CUTSCENE1_STATE);
		AT(0x210B, 11)    push(b, 0x210C); PC = WZ = 0x0020; return; /* 7 handlers */
	default: missing_routine(b);
	}
}

/* $211A  first intermission state 0 */
void j_211a(Board *b)
{
	switch (PC) {
		AT(0x211A, 13)    A = load_byte(b, PAC_TILE_X);
		AT(0x211D,  7)    A = sub8(b, A, 0x21, 0);
		AT(0x211F,  7)    if (relative_branch(b, 0x2130, !(F & ZERO))) { PC = j_2130_addr; return; }
		AT(0x2121,  4)    A = increment(b, A);
		AT(0x2122, 13)    store_byte(b, RED_SUBSTATE, A);
		AT(0x2125, 13)    store_byte(b, CRUISE_ELROY_2, A);
		AT(0x2128, 17)    if (!invoke(j_0506, 0x212B)) return;
		PC = j_212b_addr; return;
	default: missing_routine(b);
	}
}

/* $212B  advance the first cutscene */
void j_212b(Board *b)
{
	switch (PC) {
		AT(0x212B, 10)    HL = CUTSCENE1_STATE;
		AT(0x212E, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x212F, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2130  continue the intermission */
void j_2130(Board *b)
{
	switch (PC) {
		AT(0x2130, 17)    if (!invoke(j_1806, 0x2133)) return;
		AT(0x2133, 17)    if (!invoke(j_1806, 0x2136)) return;
		PC = j_2136_addr; return;
	default: missing_routine(b);
	}
}

/* $2136  continue an intermission movement phase */
void j_2136(Board *b)
{
	switch (PC) {
		AT(0x2136, 17)    if (!invoke(j_1b36, 0x2139)) return;
		AT(0x2139, 17)    if (!invoke(j_1b36, 0x213C)) return;
		AT(0x213C, 17)    if (!invoke(j_0e23, 0x213F)) return;
		AT(0x213F, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2140  first intermission state 1 */
void j_2140(Board *b)
{
	switch (PC) {
		AT(0x2140, 13)    A = load_byte(b, PAC_TILE_X);
		AT(0x2143,  7)    A = sub8(b, A, 0x1E, 0);
		AT(0x2145, 10)    WZ = 0x2130; if (!(F & ZERO)) { PC = j_2130_addr; return; }
		AT(0x2148, 10)    WZ = 0x212B; PC = j_212b_addr; return;
	default: missing_routine(b);
	}
}

/* $214B  first intermission state 2 */
void j_214b(Board *b)
{
	switch (PC) {
		AT(0x214B, 13)    A = load_byte(b, RED_TILE_X2);
		AT(0x214E,  7)    A = sub8(b, A, 0x1E, 0);
		AT(0x2150, 10)    WZ = 0x2136; if (!(F & ZERO)) { PC = j_2136_addr; return; }
		AT(0x2153, 17)    if (!invoke(j_1a70, 0x2156)) return;
		AT(0x2156,  4)    A = 0; F = ZERO | PV;
		AT(0x2157, 13)    store_byte(b, CH2_E_NUM, A);
		AT(0x215A, 13)    store_byte(b, CH3_E_NUM, A);
		AT(0x215D, 17)    if (!invoke(j_05a5, 0x2160)) return;
		AT(0x2160, 16)    store_pair(b, PAC_TILE_DY, HL);
		AT(0x2163, 13)    A = load_byte(b, PAC_WANTED_DIR);
		AT(0x2166, 13)    store_byte(b, PAC_DIR, A);
		AT(0x2169, 11)    if (!invoke_inline(j_0030, 0x216A, 3)) return; /* inline 0x45, 0x07, 0x00 */
		AT(0x216D, 10)    WZ = 0x212B; PC = j_212b_addr; return;
	default: missing_routine(b);
	}
}

/* $2170  first intermission state 4 */
void j_2170(Board *b)
{
	switch (PC) {
		AT(0x2170, 13)    A = load_byte(b, RED_TILE_X2);
		AT(0x2173,  7)    A = sub8(b, A, 0x2F, 0);
		AT(0x2175, 10)    WZ = 0x2136; if (!(F & ZERO)) { PC = j_2136_addr; return; }
		AT(0x2178, 10)    WZ = 0x212B; PC = j_212b_addr; return;
	default: missing_routine(b);
	}
}

/* $217B  first intermission state 5 */
void j_217b(Board *b)
{
	switch (PC) {
		AT(0x217B, 13)    A = load_byte(b, RED_TILE_X2);
		AT(0x217E,  7)    A = sub8(b, A, 0x3D, 0);
		AT(0x2180, 10)    WZ = 0x2130; if (!(F & ZERO)) { PC = j_2130_addr; return; }
		AT(0x2183, 10)    WZ = 0x212B; PC = j_212b_addr; return;
	default: missing_routine(b);
	}
}

/* $2186  first intermission state 6 */
void j_2186(Board *b)
{
	switch (PC) {
		AT(0x2186, 17)    if (!invoke(j_1806, 0x2189)) return;
		AT(0x2189, 17)    if (!invoke(j_1806, 0x218C)) return;
		AT(0x218C, 13)    A = load_byte(b, PAC_TILE_X);
		AT(0x218F,  7)    A = sub8(b, A, 0x3D, 0);
		AT(0x2191,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x2192, 13)    store_byte(b, CUTSCENE1_STATE, A);
		AT(0x2195, 11)    if (!invoke_inline(j_0030, 0x2196, 3)) return; /* inline 0x45, 0x00, 0x00 */
		AT(0x2199, 10)    HL = LEVEL_STATE;
		AT(0x219C, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x219D, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $219E  load the second-cutscene state, then start the act */
void j_219e(Board *b)
{
	switch (PC) {
		AT(0x219E, 13)    A = load_byte(b, CUTSCENE2_STATE);
		INDEX(0x21A1, 14) IY = 0x41D2;
		AT(0x21A5, 11)    push(b, 0x21A6); PC = WZ = 0x0020; return; /* 14 handlers */
	default: missing_routine(b);
	}
}

/* $21C2  second intermission state 0 */
void j_21c2(Board *b)
{
	switch (PC) {
		AT(0x21C2,  7)    A = 0x01;
		AT(0x21C4, 13)    store_byte(b, 0x45D2, A);
		AT(0x21C7, 13)    store_byte(b, 0x45D3, A);
		AT(0x21CA, 13)    store_byte(b, 0x45F2, A);
		AT(0x21CD, 13)    store_byte(b, 0x45F3, A);
		AT(0x21D0, 17)    if (!invoke(j_0506, 0x21D3)) return;
		INDEX(0x21D3, 19) WZ = (uint16_t)(IY + 0); mem_write(b, WZ, 0x60);
		INDEX(0x21D7, 19) WZ = (uint16_t)(IY + 1); mem_write(b, WZ, 0x61);
		AT(0x21DB, 11)    if (!invoke_inline(j_0030, 0x21DC, 3)) return; /* inline 0x43, 0x08, 0x00 */
		AT(0x21DF, 12)    WZ = 0x21F0; PC = j_21f0_addr; return;
	default: missing_routine(b);
	}
}

/* $21E1  second intermission state 2 */
void j_21e1(Board *b)
{
	switch (PC) {
		AT(0x21E1, 13)    A = load_byte(b, PAC_TILE_X);
		AT(0x21E4,  7)    A = sub8(b, A, 0x2C, 0);
		AT(0x21E6, 10)    WZ = 0x2130; if (!(F & ZERO)) { PC = j_2130_addr; return; }
		AT(0x21E9,  4)    A = increment(b, A);
		AT(0x21EA, 13)    store_byte(b, RED_SUBSTATE, A);
		AT(0x21ED, 13)    store_byte(b, CRUISE_ELROY_2, A);
		PC = j_21f0_addr; return;
	default: missing_routine(b);
	}
}

/* $21F0  advance the second cutscene */
void j_21f0(Board *b)
{
	switch (PC) {
		AT(0x21F0, 10)    HL = CUTSCENE2_STATE;
		AT(0x21F3, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x21F4, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $21F5  second intermission state 3 */
void j_21f5(Board *b)
{
	switch (PC) {
		AT(0x21F5, 13)    A = load_byte(b, RED_X);
		AT(0x21F8,  7)    compare(b, 0x77);
		AT(0x21FA,  7)    if (relative_branch(b, 0x2201, F & ZERO)) goto L2201;
		AT(0x21FC,  7)    compare(b, 0x78);
		AT(0x21FE, 10)    WZ = 0x2130; if (!(F & ZERO)) { PC = j_2130_addr; return; }
	L2201:
		AT(0x2201, 10)    HL = 0x2084;
		AT(0x2204, 16)    store_pair(b, SPEED_PAT_DIFF2, HL);
		AT(0x2207, 16)    store_pair(b, 0x4D50, HL);
		AT(0x220A, 12)    WZ = 0x21F0; PC = j_21f0_addr; return;
	default: missing_routine(b);
	}
}

/* $220C  second intermission state 4 */
void j_220c(Board *b)
{
	switch (PC) {
		AT(0x220C, 13)    A = load_byte(b, RED_X);
		AT(0x220F,  7)    A = sub8(b, A, 0x78, 0);
		AT(0x2211, 10)    WZ = 0x2237; if (!(F & ZERO)) { PC = j_2237_addr; return; }
		INDEX(0x2214, 19) WZ = (uint16_t)(IY + 0); mem_write(b, WZ, 0x62);
		INDEX(0x2218, 19) WZ = (uint16_t)(IY + 1); mem_write(b, WZ, 0x63);
		AT(0x221C, 12)    WZ = 0x21F0; PC = j_21f0_addr; return;
	default: missing_routine(b);
	}
}

/* $221E  second intermission state 5 */
void j_221e(Board *b)
{
	switch (PC) {
		AT(0x221E, 13)    A = load_byte(b, RED_X);
		AT(0x2221,  7)    A = sub8(b, A, 0x7B, 0);
		AT(0x2223,  7)    if (relative_branch(b, 0x2237, !(F & ZERO))) { PC = j_2237_addr; return; }
		INDEX(0x2225, 19) WZ = (uint16_t)(IY + 0); mem_write(b, WZ, 0x64);
		INDEX(0x2229, 19) WZ = (uint16_t)(IY + 1); mem_write(b, WZ, 0x65);
		INDEX(0x222D, 19) WZ = (uint16_t)(IY + 32); mem_write(b, WZ, 0x66);
		INDEX(0x2231, 19) WZ = (uint16_t)(IY + 33); mem_write(b, WZ, 0x67);
		AT(0x2235, 12)    WZ = 0x21F0; PC = j_21f0_addr; return;
	default: missing_routine(b);
	}
}

/* $2237  shared second intermission transition */
void j_2237(Board *b)
{
	switch (PC) {
		AT(0x2237, 17)    if (!invoke(j_1806, 0x223A)) return;
		AT(0x223A, 17)    if (!invoke(j_1806, 0x223D)) return;
		AT(0x223D, 17)    if (!invoke(j_1b36, 0x2240)) return;
		AT(0x2240, 17)    if (!invoke(j_0e23, 0x2243)) return;
		AT(0x2243, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2244  second intermission state 6 */
void j_2244(Board *b)
{
	switch (PC) {
		AT(0x2244, 13)    A = load_byte(b, RED_X);
		AT(0x2247,  7)    A = sub8(b, A, 0x7E, 0);
		AT(0x2249,  7)    if (relative_branch(b, 0x2237, !(F & ZERO))) { PC = j_2237_addr; return; }
		INDEX(0x224B, 19) WZ = (uint16_t)(IY + 0); mem_write(b, WZ, 0x68);
		INDEX(0x224F, 19) WZ = (uint16_t)(IY + 1); mem_write(b, WZ, 0x69);
		INDEX(0x2253, 19) WZ = (uint16_t)(IY + 32); mem_write(b, WZ, 0x6A);
		INDEX(0x2257, 19) WZ = (uint16_t)(IY + 33); mem_write(b, WZ, 0x6B);
		AT(0x225B, 12)    WZ = 0x21F0; PC = j_21f0_addr; return;
	default: missing_routine(b);
	}
}

/* $225D  second intermission state 7 */
void j_225d(Board *b)
{
	switch (PC) {
		AT(0x225D, 13)    A = load_byte(b, RED_X);
		AT(0x2260,  7)    A = sub8(b, A, 0x80, 0);
		AT(0x2262,  7)    if (relative_branch(b, 0x2237, !(F & ZERO))) { PC = j_2237_addr; return; }
		AT(0x2264, 11)    if (!invoke_inline(j_0030, 0x2265, 3)) return; /* inline 0x4F, 0x08, 0x00 */
		AT(0x2268, 12)    WZ = 0x21F0; PC = j_21f0_addr; return;
	default: missing_routine(b);
	}
}

/* $226A  second intermission state 9 */
void j_226a(Board *b)
{
	switch (PC) {
		AT(0x226A, 10)    HL = RED_X;
		AT(0x226D, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x226E, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		INDEX(0x226F, 19) WZ = (uint16_t)(IY + 0); mem_write(b, WZ, 0x6C);
		INDEX(0x2273, 19) WZ = (uint16_t)(IY + 1); mem_write(b, WZ, 0x6D);
		INDEX(0x2277, 19) WZ = (uint16_t)(IY + 32); mem_write(b, WZ, 0x40);
		INDEX(0x227B, 19) WZ = (uint16_t)(IY + 33); mem_write(b, WZ, 0x40);
		AT(0x227F, 11)    if (!invoke_inline(j_0030, 0x2280, 3)) return; /* inline 0x4A, 0x08, 0x00 */
		AT(0x2283, 10)    WZ = 0x21F0; PC = j_21f0_addr; return;
	default: missing_routine(b);
	}
}

/* $2286  second intermission state 11 */
void j_2286(Board *b)
{
	switch (PC) {
		AT(0x2286, 11)    if (!invoke_inline(j_0030, 0x2287, 3)) return; /* inline 0x54, 0x08, 0x00 */
		AT(0x228A, 10)    WZ = 0x21F0; PC = j_21f0_addr; return;
	default: missing_routine(b);
	}
}

/* $228D  second intermission state 13 */
void j_228d(Board *b)
{
	switch (PC) {
		AT(0x228D,  4)    A = 0; F = ZERO | PV;
		AT(0x228E, 13)    store_byte(b, CUTSCENE2_STATE, A);
		AT(0x2291, 10)    HL = LEVEL_STATE;
		AT(0x2294, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x2295, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x2296, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2297  load the third-cutscene state, then start the act */
void j_2297(Board *b)
{
	switch (PC) {
		AT(0x2297, 13)    A = load_byte(b, CUTSCENE3_STATE);
		AT(0x229A, 11)    push(b, 0x229B); PC = WZ = 0x0020; return; /* 6 handlers */
	default: missing_routine(b);
	}
}

/* $22A7  third intermission state 0 */
void j_22a7(Board *b)
{
	switch (PC) {
		AT(0x22A7, 13)    A = load_byte(b, PAC_TILE_X);
		AT(0x22AA,  7)    A = sub8(b, A, 0x25, 0);
		AT(0x22AC, 10)    WZ = 0x2130; if (!(F & ZERO)) { PC = j_2130_addr; return; }
		AT(0x22AF,  4)    A = increment(b, A);
		AT(0x22B0, 13)    store_byte(b, RED_SUBSTATE, A);
		AT(0x22B3, 13)    store_byte(b, CRUISE_ELROY_2, A);
		AT(0x22B6, 17)    if (!invoke(j_0506, 0x22B9)) return;
		PC = j_22b9_addr; return;
	default: missing_routine(b);
	}
}

/* $22B9  advance the third cutscene */
void j_22b9(Board *b)
{
	switch (PC) {
		AT(0x22B9, 10)    HL = CUTSCENE3_STATE;
		AT(0x22BC, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x22BD, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $22BE  third intermission state 1 */
void j_22be(Board *b)
{
	switch (PC) {
		AT(0x22BE, 13)    A = load_byte(b, RED_X);
		AT(0x22C1,  7)    compare(b, 0xFF);
		AT(0x22C3,  7)    if (relative_branch(b, 0x22CA, F & ZERO)) goto L22CA;
		AT(0x22C5,  7)    compare(b, 0xFE);
		AT(0x22C7, 10)    WZ = 0x2130; if (!(F & ZERO)) { PC = j_2130_addr; return; }
	L22CA:
		AT(0x22CA,  4)    A = increment(b, A);
		AT(0x22CB,  4)    A = increment(b, A);
		AT(0x22CC, 13)    store_byte(b, RED_X, A);
		AT(0x22CF,  7)    A = 0x01;
		AT(0x22D1, 13)    store_byte(b, RED_REVERSE_FLAG, A);
		AT(0x22D4, 17)    if (!invoke(j_1efe, 0x22D7)) return;
		AT(0x22D7, 11)    if (!invoke_inline(j_0030, 0x22D8, 3)) return; /* inline 0x4A, 0x09, 0x00 */
		AT(0x22DB, 12)    WZ = 0x22B9; PC = j_22b9_addr; return;
	default: missing_routine(b);
	}
}

/* $22DD  third intermission state 3 */
void j_22dd(Board *b)
{
	switch (PC) {
		AT(0x22DD, 13)    A = load_byte(b, RED_TILE_X2);
		AT(0x22E0,  7)    A = sub8(b, A, 0x2D, 0);
		AT(0x22E2,  7)    if (relative_branch(b, 0x22B9, F & ZERO)) { PC = j_22b9_addr; return; }
		PC = j_22e4_addr; return;
	default: missing_routine(b);
	}
}

/* $22E4  shared third intermission transition */
void j_22e4(Board *b)
{
	switch (PC) {
		AT(0x22E4, 13)    A = load_byte(b, RED_Y);
		AT(0x22E7, 13)    store_byte(b, FRUIT_POS_LO, A);
		AT(0x22EA, 13)    A = load_byte(b, RED_X);
		AT(0x22ED,  7)    A = sub8(b, A, 0x08, 0);
		AT(0x22EF, 13)    store_byte(b, FRUIT_POS_HI, A);
		AT(0x22F2, 10)    WZ = 0x2130; PC = j_2130_addr; return;
	default: missing_routine(b);
	}
}

/* $22F5  third intermission state 4 */
void j_22f5(Board *b)
{
	switch (PC) {
		AT(0x22F5, 13)    A = load_byte(b, RED_TILE_X2);
		AT(0x22F8,  7)    A = sub8(b, A, 0x1E, 0);
		AT(0x22FA,  7)    if (relative_branch(b, 0x22B9, F & ZERO)) { PC = j_22b9_addr; return; }
		AT(0x22FC, 12)    WZ = 0x22E4; PC = j_22e4_addr; return;
	default: missing_routine(b);
	}
}

/* $22FE  third intermission state 5 */
void j_22fe(Board *b)
{
	switch (PC) {
		AT(0x22FE,  4)    A = 0; F = ZERO | PV;
		AT(0x22FF, 13)    store_byte(b, CUTSCENE3_STATE, A);
		AT(0x2302, 11)    if (!invoke_inline(j_0030, 0x2303, 3)) return; /* inline 0x45, 0x00, 0x00 */
		AT(0x2306, 10)    HL = LEVEL_STATE;
		AT(0x2309, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x230A, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
