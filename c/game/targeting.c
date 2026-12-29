#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $2730  red ghost chase or scatter */
void j_2730(Board *b)
{
	switch (PC) {
		AT(0x2730, 13)    A = load_byte(b, GHOST_ORIENT_INDEX);
		EXT(0x2733,  8)   test_bit(b, A, 0x01, A);
		AT(0x2735, 10)    WZ = 0x2758; if (!(F & ZERO)) goto L2758;
		AT(0x2738, 13)    A = load_byte(b, CRUISE_ELROY_1);
		AT(0x273B,  4)    F = logic_flags(A) | HALF;
		AT(0x273C,  7)    if (relative_branch(b, 0x2758, !(F & ZERO))) goto L2758;
		AT(0x273E, 13)    A = load_byte(b, LEVEL_STATE);
		AT(0x2741,  7)    compare(b, 0x03);
		AT(0x2743,  7)    if (relative_branch(b, 0x2758, !(F & ZERO))) goto L2758;
		AT(0x2745, 16)    HL = load_pair(b, RED_TILE_Y);
		AT(0x2748, 13)    A = load_byte(b, RED_DIR);
		AT(0x274B, 10)    DE = 0x221D;
		AT(0x274E, 17)    if (!invoke(j_2966, 0x2751)) return;
		AT(0x2751, 16)    store_pair(b, RED_TILE_DY2, HL);
		AT(0x2754, 13)    store_byte(b, RED_DIR, A);
		AT(0x2757, 10)    PC = WZ = pop(b); return;
	L2758:
		AT(0x2758, 16)    HL = load_pair(b, RED_TILE_Y);
		EXT(0x275B, 20)   DE = load_pair(b, PAC_TILE_Y);
		AT(0x275F, 13)    A = load_byte(b, RED_DIR);
		AT(0x2762, 17)    if (!invoke(j_2966, 0x2765)) return;
		AT(0x2765, 16)    store_pair(b, RED_TILE_DY2, HL);
		AT(0x2768, 13)    store_byte(b, RED_DIR, A);
		AT(0x276B, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $276C  pink ghost chase or scatter */
void j_276c(Board *b)
{
	switch (PC) {
		AT(0x276C, 13)    A = load_byte(b, GHOST_ORIENT_INDEX);
		EXT(0x276F,  8)   test_bit(b, A, 0x01, A);
		AT(0x2771, 10)    WZ = 0x278E; if (!(F & ZERO)) goto L278E;
		AT(0x2774, 13)    A = load_byte(b, LEVEL_STATE);
		AT(0x2777,  7)    compare(b, 0x03);
		AT(0x2779,  7)    if (relative_branch(b, 0x278E, !(F & ZERO))) goto L278E;
		AT(0x277B, 16)    HL = load_pair(b, PINK_TILE_Y);
		AT(0x277E, 13)    A = load_byte(b, PINK_DIR);
		AT(0x2781, 10)    DE = 0x391D;
		AT(0x2784, 17)    if (!invoke(j_2966, 0x2787)) return;
		AT(0x2787, 16)    store_pair(b, PINK_TILE_DY2, HL);
		AT(0x278A, 13)    store_byte(b, PINK_DIR, A);
		AT(0x278D, 10)    PC = WZ = pop(b); return;
	L278E:
		EXT(0x278E, 20)   DE = load_pair(b, PAC_TILE_Y);
		AT(0x2792, 16)    HL = load_pair(b, PAC_TILE_DY);
		AT(0x2795, 11)    HL = add16(b, HL, HL);
		AT(0x2796, 11)    HL = add16(b, HL, HL);
		AT(0x2797, 11)    HL = add16(b, HL, DE);
		AT(0x2798,  4)    swap16(&DE, &HL);
		AT(0x2799, 16)    HL = load_pair(b, PINK_TILE_Y);
		AT(0x279C, 13)    A = load_byte(b, PINK_DIR);
		AT(0x279F, 17)    if (!invoke(j_2966, 0x27A2)) return;
		AT(0x27A2, 16)    store_pair(b, PINK_TILE_DY2, HL);
		AT(0x27A5, 13)    store_byte(b, PINK_DIR, A);
		AT(0x27A8, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $27A9  blue ghost chase or scatter */
void j_27a9(Board *b)
{
	switch (PC) {
		AT(0x27A9, 13)    A = load_byte(b, GHOST_ORIENT_INDEX);
		EXT(0x27AC,  8)   test_bit(b, A, 0x01, A);
		AT(0x27AE, 10)    WZ = 0x27CB; if (!(F & ZERO)) goto L27CB;
		AT(0x27B1, 13)    A = load_byte(b, LEVEL_STATE);
		AT(0x27B4,  7)    compare(b, 0x03);
		AT(0x27B6,  7)    if (relative_branch(b, 0x27CB, !(F & ZERO))) goto L27CB;
		AT(0x27B8, 16)    HL = load_pair(b, BLUE_TILE_Y);
		AT(0x27BB, 13)    A = load_byte(b, BLUE_DIR);
		AT(0x27BE, 10)    DE = 0x2040;
		AT(0x27C1, 17)    if (!invoke(j_2966, 0x27C4)) return;
		AT(0x27C4, 16)    store_pair(b, BLUE_TILE_DY2, HL);
		AT(0x27C7, 13)    store_byte(b, BLUE_DIR, A);
		AT(0x27CA, 10)    PC = WZ = pop(b); return;
	L27CB:
		EXT(0x27CB, 20)   BC = load_pair(b, RED_TILE_Y);
		EXT(0x27CF, 20)   DE = load_pair(b, PAC_TILE_Y);
		AT(0x27D3, 16)    HL = load_pair(b, PAC_TILE_DY);
		AT(0x27D6, 11)    HL = add16(b, HL, HL);
		AT(0x27D7, 11)    HL = add16(b, HL, DE);
		AT(0x27D8,  4)    A = L;
		AT(0x27D9,  4)    A = add8(b, A, A, 0);
		AT(0x27DA,  4)    A = sub8(b, A, C, 0);
		AT(0x27DB,  4)    L = A;
		AT(0x27DC,  4)    A = H;
		AT(0x27DD,  4)    A = add8(b, A, A, 0);
		AT(0x27DE,  4)    A = sub8(b, A, B, 0);
		AT(0x27DF,  4)    H = A;
		AT(0x27E0,  4)    swap16(&DE, &HL);
		AT(0x27E1, 16)    HL = load_pair(b, BLUE_TILE_Y);
		AT(0x27E4, 13)    A = load_byte(b, BLUE_DIR);
		AT(0x27E7, 17)    if (!invoke(j_2966, 0x27EA)) return;
		AT(0x27EA, 16)    store_pair(b, BLUE_TILE_DY2, HL);
		AT(0x27ED, 13)    store_byte(b, BLUE_DIR, A);
		AT(0x27F0, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $27F1  orange ghost chase or scatter */
void j_27f1(Board *b)
{
	switch (PC) {
		AT(0x27F1, 13)    A = load_byte(b, GHOST_ORIENT_INDEX);
		EXT(0x27F4,  8)   test_bit(b, A, 0x01, A);
		AT(0x27F6, 10)    WZ = 0x2813; if (!(F & ZERO)) goto L2813;
		AT(0x27F9, 13)    A = load_byte(b, LEVEL_STATE);
		AT(0x27FC,  7)    compare(b, 0x03);
		AT(0x27FE,  7)    if (relative_branch(b, 0x2813, !(F & ZERO))) goto L2813;
	L2800:
		AT(0x2800, 16)    HL = load_pair(b, ORANGE_TILE_Y);
		AT(0x2803, 13)    A = load_byte(b, ORANGE_DIR);
		AT(0x2806, 10)    DE = 0x3B40;
		AT(0x2809, 17)    if (!invoke(j_2966, 0x280C)) return;
		AT(0x280C, 16)    store_pair(b, ORANGE_TILE_DY2, HL);
		AT(0x280F, 13)    store_byte(b, ORANGE_DIR, A);
		AT(0x2812, 10)    PC = WZ = pop(b); return;
	L2813:
		INDEX(0x2813, 14) IX = PAC_TILE_Y;
		INDEX(0x2817, 14) IY = ORANGE_TILE_Y;
		AT(0x281B, 17)    if (!invoke(j_29ea, 0x281E)) return;
		AT(0x281E, 10)    DE = 0x0040;
		AT(0x2821,  4)    F = logic_flags(A) | HALF;
		EXT(0x2822, 15)   HL = wide_carry(b, DE, 1);
		AT(0x2824, 10)    WZ = 0x2800; if (F & CARRY) goto L2800;
		AT(0x2827, 16)    HL = load_pair(b, ORANGE_TILE_Y);
		EXT(0x282A, 20)   DE = load_pair(b, PAC_TILE_Y);
		AT(0x282E, 13)    A = load_byte(b, ORANGE_DIR);
		AT(0x2831, 17)    if (!invoke(j_2966, 0x2834)) return;
		AT(0x2834, 16)    store_pair(b, ORANGE_TILE_DY2, HL);
		AT(0x2837, 13)    store_byte(b, ORANGE_DIR, A);
		AT(0x283A, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $283B  red ghost while a power pill is active */
void j_283b(Board *b)
{
	switch (PC) {
		AT(0x283B, 13)    A = load_byte(b, RED_STATE);
		AT(0x283E,  4)    F = logic_flags(A) | HALF;
		AT(0x283F, 10)    WZ = 0x2855; if (F & ZERO) goto L2855;
		AT(0x2842, 10)    DE = 0x2E2C;
		AT(0x2845, 16)    HL = load_pair(b, RED_TILE_Y);
		AT(0x2848, 13)    A = load_byte(b, RED_DIR);
		AT(0x284B, 17)    if (!invoke(j_2966, 0x284E)) return;
		AT(0x284E, 16)    store_pair(b, RED_TILE_DY2, HL);
		AT(0x2851, 13)    store_byte(b, RED_DIR, A);
		AT(0x2854, 10)    PC = WZ = pop(b); return;
	L2855:
		AT(0x2855, 16)    HL = load_pair(b, RED_TILE_Y);
		AT(0x2858, 13)    A = load_byte(b, RED_DIR);
		AT(0x285B, 17)    if (!invoke(j_291e, 0x285E)) return;
		AT(0x285E, 16)    store_pair(b, RED_TILE_DY2, HL);
		AT(0x2861, 13)    store_byte(b, RED_DIR, A);
		AT(0x2864, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2865  pink ghost while a power pill is active */
void j_2865(Board *b)
{
	switch (PC) {
		AT(0x2865, 13)    A = load_byte(b, PINK_STATE);
		AT(0x2868,  4)    F = logic_flags(A) | HALF;
		AT(0x2869, 10)    WZ = 0x287F; if (F & ZERO) goto L287F;
		AT(0x286C, 10)    DE = 0x2E2C;
		AT(0x286F, 16)    HL = load_pair(b, PINK_TILE_Y);
		AT(0x2872, 13)    A = load_byte(b, PINK_DIR);
		AT(0x2875, 17)    if (!invoke(j_2966, 0x2878)) return;
		AT(0x2878, 16)    store_pair(b, PINK_TILE_DY2, HL);
		AT(0x287B, 13)    store_byte(b, PINK_DIR, A);
		AT(0x287E, 10)    PC = WZ = pop(b); return;
	L287F:
		AT(0x287F, 16)    HL = load_pair(b, PINK_TILE_Y);
		AT(0x2882, 13)    A = load_byte(b, PINK_DIR);
		AT(0x2885, 17)    if (!invoke(j_291e, 0x2888)) return;
		AT(0x2888, 16)    store_pair(b, PINK_TILE_DY2, HL);
		AT(0x288B, 13)    store_byte(b, PINK_DIR, A);
		AT(0x288E, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $288F  blue ghost while a power pill is active */
void j_288f(Board *b)
{
	switch (PC) {
		AT(0x288F, 13)    A = load_byte(b, BLUE_STATE);
		AT(0x2892,  4)    F = logic_flags(A) | HALF;
		AT(0x2893, 10)    WZ = 0x28A9; if (F & ZERO) goto L28A9;
		AT(0x2896, 10)    DE = 0x2E2C;
		AT(0x2899, 16)    HL = load_pair(b, BLUE_TILE_Y);
		AT(0x289C, 13)    A = load_byte(b, BLUE_DIR);
		AT(0x289F, 17)    if (!invoke(j_2966, 0x28A2)) return;
		AT(0x28A2, 16)    store_pair(b, BLUE_TILE_DY2, HL);
		AT(0x28A5, 13)    store_byte(b, BLUE_DIR, A);
		AT(0x28A8, 10)    PC = WZ = pop(b); return;
	L28A9:
		AT(0x28A9, 16)    HL = load_pair(b, BLUE_TILE_Y);
		AT(0x28AC, 13)    A = load_byte(b, BLUE_DIR);
		AT(0x28AF, 17)    if (!invoke(j_291e, 0x28B2)) return;
		AT(0x28B2, 16)    store_pair(b, BLUE_TILE_DY2, HL);
		AT(0x28B5, 13)    store_byte(b, BLUE_DIR, A);
		AT(0x28B8, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $28B9  orange ghost while a power pill is active */
void j_28b9(Board *b)
{
	switch (PC) {
		AT(0x28B9, 13)    A = load_byte(b, ORANGE_STATE);
		AT(0x28BC,  4)    F = logic_flags(A) | HALF;
		AT(0x28BD, 10)    WZ = 0x28D3; if (F & ZERO) goto L28D3;
		AT(0x28C0, 10)    DE = 0x2E2C;
		AT(0x28C3, 16)    HL = load_pair(b, ORANGE_TILE_Y);
		AT(0x28C6, 13)    A = load_byte(b, ORANGE_DIR);
		AT(0x28C9, 17)    if (!invoke(j_2966, 0x28CC)) return;
		AT(0x28CC, 16)    store_pair(b, ORANGE_TILE_DY2, HL);
		AT(0x28CF, 13)    store_byte(b, ORANGE_DIR, A);
		AT(0x28D2, 10)    PC = WZ = pop(b); return;
	L28D3:
		AT(0x28D3, 16)    HL = load_pair(b, ORANGE_TILE_Y);
		AT(0x28D6, 13)    A = load_byte(b, ORANGE_DIR);
		AT(0x28D9, 17)    if (!invoke(j_291e, 0x28DC)) return;
		AT(0x28DC, 16)    store_pair(b, ORANGE_TILE_DY2, HL);
		AT(0x28DF, 13)    store_byte(b, ORANGE_DIR, A);
		AT(0x28E2, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $28E3  demo steering for Pac-Man */
void j_28e3(Board *b)
{
	switch (PC) {
		AT(0x28E3, 13)    A = load_byte(b, RED_FRIGHTENED);
		AT(0x28E6,  4)    F = logic_flags(A) | HALF;
		AT(0x28E7, 10)    WZ = 0x28FE; if (F & ZERO) goto L28FE;
		AT(0x28EA, 16)    HL = load_pair(b, PAC_DEMO_TILE_Y);
		EXT(0x28ED, 20)   DE = load_pair(b, PINK_TILE_Y);
		AT(0x28F1, 13)    A = load_byte(b, PAC_WANTED_DIR);
		AT(0x28F4, 17)    if (!invoke(j_2966, 0x28F7)) return;
		AT(0x28F7, 16)    store_pair(b, PAC_WANTED_TILE_DY, HL);
		AT(0x28FA, 13)    store_byte(b, PAC_WANTED_DIR, A);
		AT(0x28FD, 10)    PC = WZ = pop(b); return;
	L28FE:
		AT(0x28FE, 16)    HL = load_pair(b, PAC_TILE_Y);
		EXT(0x2901, 20)   BC = load_pair(b, PINK_TILE_Y);
		AT(0x2905,  4)    A = L;
		AT(0x2906,  4)    A = add8(b, A, A, 0);
		AT(0x2907,  4)    A = sub8(b, A, C, 0);
		AT(0x2908,  4)    L = A;
		AT(0x2909,  4)    A = H;
		AT(0x290A,  4)    A = add8(b, A, A, 0);
		AT(0x290B,  4)    A = sub8(b, A, B, 0);
		AT(0x290C,  4)    H = A;
		AT(0x290D,  4)    swap16(&DE, &HL);
		AT(0x290E, 16)    HL = load_pair(b, PAC_DEMO_TILE_Y);
		AT(0x2911, 13)    A = load_byte(b, PAC_WANTED_DIR);
		AT(0x2914, 17)    if (!invoke(j_2966, 0x2917)) return;
		AT(0x2917, 16)    store_pair(b, PAC_WANTED_TILE_DY, HL);
		AT(0x291A, 13)    store_byte(b, PAC_WANTED_DIR, A);
		AT(0x291D, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $291E  pick a random open direction for a ghost */
void j_291e(Board *b)
{
	switch (PC) {
		AT(0x291E, 16)    store_pair(b, PATH_CUR_TILE_LO, HL);
		AT(0x2921,  7)    A ^= 0x02; F = logic_flags(A);
		AT(0x2923, 13)    store_byte(b, PATH_OPPOSITE_DIR, A);
		AT(0x2926, 17)    if (!invoke(j_2a23, 0x2929)) return;
		AT(0x2929,  7)    A &= 0x03; F = logic_flags(A) | HALF;
		AT(0x292B, 10)    HL = PATH_BEST_DIR;
		AT(0x292E,  7)    mem_write(b, HL, A);
		AT(0x292F,  4)    A = add8(b, A, A, 0);
		AT(0x2930,  4)    E = A;
		AT(0x2931,  7)    D = 0x00;
		INDEX(0x2933, 14) IX = 0x32FF;
		INDEX(0x2937, 15) IX = add16(b, IX, DE);
		INDEX(0x2939, 14) IY = PATH_CUR_TILE_LO;
	L293D:
		AT(0x293D, 13)    A = load_byte(b, PATH_OPPOSITE_DIR);
		AT(0x2940,  7)    compare(b, mem_read(b, HL));
		AT(0x2941, 10)    WZ = 0x2957; if (F & ZERO) goto L2957;
		AT(0x2944, 17)    if (!invoke(j_200f, 0x2947)) return;
		AT(0x2947,  7)    A &= 0xC0; F = logic_flags(A) | HALF;
		AT(0x2949,  7)    A = sub8(b, A, 0xC0, 0);
		AT(0x294B,  7)    if (relative_branch(b, 0x2957, F & ZERO)) goto L2957;
		INDEX(0x294D, 19) WZ = (uint16_t)(IX + 0); L = mem_read(b, WZ);
		INDEX(0x2950, 19) WZ = (uint16_t)(IX + 1); H = mem_read(b, WZ);
		AT(0x2953, 13)    A = load_byte(b, PATH_BEST_DIR);
		AT(0x2956, 10)    PC = WZ = pop(b); return;
	L2957:
		INDEX(0x2957, 10) ++IX;
		INDEX(0x2959, 10) ++IX;
		AT(0x295B, 10)    HL = PATH_BEST_DIR;
		AT(0x295E,  7)    A = mem_read(b, HL);
		AT(0x295F,  4)    A = increment(b, A);
		AT(0x2960,  7)    A &= 0x03; F = logic_flags(A) | HALF;
		AT(0x2962,  7)    mem_write(b, HL, A);
		AT(0x2963, 10)    WZ = 0x293D; goto L293D;
	default: missing_routine(b);
	}
}

/* $2966  choose the direction that gets closest to a target tile */
void j_2966(Board *b)
{
	switch (PC) {
		AT(0x2966, 16)    store_pair(b, PATH_CUR_TILE_LO, HL);
		EXT(0x2969, 20)   store_pair(b, PATH_DEST_TILE_LO, DE);
		AT(0x296D, 13)    store_byte(b, PATH_BEST_DIR, A);
		AT(0x2970,  7)    A ^= 0x02; F = logic_flags(A);
		AT(0x2972, 13)    store_byte(b, PATH_OPPOSITE_DIR, A);
		AT(0x2975, 10)    HL = 0xFFFF;
		AT(0x2978, 16)    store_pair(b, PATH_MIN_DIST_LO, HL);
		INDEX(0x297B, 14) IX = 0x32FF;
		INDEX(0x297F, 14) IY = PATH_CUR_TILE_LO;
		AT(0x2983, 10)    HL = PATH_TRY_DIR;
		AT(0x2986, 10)    mem_write(b, HL, 0x00);
	L2988:
		AT(0x2988, 13)    A = load_byte(b, PATH_OPPOSITE_DIR);
		AT(0x298B,  7)    compare(b, mem_read(b, HL));
		AT(0x298C, 10)    WZ = 0x29C6; if (F & ZERO) goto L29C6;
		AT(0x298F, 17)    if (!invoke(j_2000, 0x2992)) return;
		AT(0x2992, 16)    store_pair(b, PATH_TEMP_POS_LO, HL);
		AT(0x2995, 17)    if (!invoke(j_0065, 0x2998)) return;
		AT(0x2998,  7)    A = mem_read(b, HL);
		AT(0x2999,  7)    A &= 0xC0; F = logic_flags(A) | HALF;
		AT(0x299B,  7)    A = sub8(b, A, 0xC0, 0);
		AT(0x299D,  7)    if (relative_branch(b, 0x29C6, F & ZERO)) goto L29C6;
		INDEX(0x299F, 15) push(b, IX);
		INDEX(0x29A1, 15) push(b, IY);
		INDEX(0x29A3, 14) IX = PATH_DEST_TILE_LO;
		INDEX(0x29A7, 14) IY = PATH_TEMP_POS_LO;
		AT(0x29AB, 17)    if (!invoke(j_29ea, 0x29AE)) return;
		INDEX(0x29AE, 14) IY = pop(b);
		INDEX(0x29B0, 14) IX = pop(b);
		AT(0x29B2,  4)    swap16(&DE, &HL);
		AT(0x29B3, 16)    HL = load_pair(b, PATH_MIN_DIST_LO);
		AT(0x29B6,  4)    F = logic_flags(A) | HALF;
		EXT(0x29B7, 15)   HL = wide_carry(b, DE, 1);
		AT(0x29B9, 10)    WZ = 0x29C6; if (F & CARRY) goto L29C6;
		EXT(0x29BC, 20)   store_pair(b, PATH_MIN_DIST_LO, DE);
		AT(0x29C0, 13)    A = load_byte(b, PATH_TRY_DIR);
		AT(0x29C3, 13)    store_byte(b, PATH_BEST_DIR, A);
	L29C6:
		INDEX(0x29C6, 10) ++IX;
		INDEX(0x29C8, 10) ++IX;
		AT(0x29CA, 10)    HL = PATH_TRY_DIR;
		AT(0x29CD, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x29CE,  7)    A = 0x04;
		AT(0x29D0,  7)    compare(b, mem_read(b, HL));
		AT(0x29D1, 10)    WZ = 0x2988; if (!(F & ZERO)) goto L2988;
		AT(0x29D4, 13)    A = load_byte(b, PATH_BEST_DIR);
		AT(0x29D7,  4)    A = add8(b, A, A, 0);
		AT(0x29D8,  4)    E = A;
		AT(0x29D9,  7)    D = 0x00;
		INDEX(0x29DB, 14) IX = 0x32FF;
		INDEX(0x29DF, 15) IX = add16(b, IX, DE);
		INDEX(0x29E1, 19) WZ = (uint16_t)(IX + 0); L = mem_read(b, WZ);
		INDEX(0x29E4, 19) WZ = (uint16_t)(IX + 1); H = mem_read(b, WZ);
		EXT(0x29E7,  8)   A = shift_right(b, A);
		AT(0x29E9, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $29EA  squared distance between Pac and one ghost */
void j_29ea(Board *b)
{
	switch (PC) {
		INDEX(0x29EA, 19) WZ = (uint16_t)(IX + 0); A = mem_read(b, WZ);
		INDEX(0x29ED, 19) WZ = (uint16_t)(IY + 0); B = mem_read(b, WZ);
		AT(0x29F0,  4)    A = sub8(b, A, B, 0);
		AT(0x29F1, 10)    WZ = 0x29F9; if (!(F & CARRY)) goto L29F9;
		AT(0x29F4,  4)    A = B;
		INDEX(0x29F5, 19) WZ = (uint16_t)(IX + 0); B = mem_read(b, WZ);
		AT(0x29F8,  4)    A = sub8(b, A, B, 0);
	L29F9:
		AT(0x29F9, 17)    if (!invoke(j_2a12, 0x29FC)) return;
		AT(0x29FC, 11)    push(b, HL);
		INDEX(0x29FD, 19) WZ = (uint16_t)(IX + 1); A = mem_read(b, WZ);
		INDEX(0x2A00, 19) WZ = (uint16_t)(IY + 1); B = mem_read(b, WZ);
		AT(0x2A03,  4)    A = sub8(b, A, B, 0);
		AT(0x2A04, 10)    WZ = 0x2A0C; if (!(F & CARRY)) goto L2A0C;
		AT(0x2A07,  4)    A = B;
		INDEX(0x2A08, 19) WZ = (uint16_t)(IX + 1); B = mem_read(b, WZ);
		AT(0x2A0B,  4)    A = sub8(b, A, B, 0);
	L2A0C:
		AT(0x2A0C, 17)    if (!invoke(j_2a12, 0x2A0F)) return;
		AT(0x2A0F, 10)    BC = pop(b);
		AT(0x2A10, 11)    HL = add16(b, HL, BC);
		AT(0x2A11, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2A12  square A into HL */
void j_2a12(Board *b)
{
	switch (PC) {
		AT(0x2A12,  4)    H = A;
		AT(0x2A13,  4)    E = A;
		AT(0x2A14,  7)    L = 0x00;
		AT(0x2A16,  4)    D = L;
		AT(0x2A17,  7)    C = 0x08;
	L2A19:
		AT(0x2A19, 11)    HL = add16(b, HL, HL);
		AT(0x2A1A, 10)    WZ = 0x2A1E; if (!(F & CARRY)) goto L2A1E;
		AT(0x2A1D, 11)    HL = add16(b, HL, DE);
	L2A1E:
		AT(0x2A1E,  4)    C = decrement(b, C);
		AT(0x2A1F, 10)    WZ = 0x2A19; if (!(F & ZERO)) goto L2A19;
		AT(0x2A22, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2A23  next byte from the ROM random stream */
void j_2a23(Board *b)
{
	switch (PC) {
		AT(0x2A23, 16)    HL = load_pair(b, RNG_ROM_PTR_LO);
		AT(0x2A26,  4)    D = H;
		AT(0x2A27,  4)    E = L;
		AT(0x2A28, 11)    HL = add16(b, HL, HL);
		AT(0x2A29, 11)    HL = add16(b, HL, HL);
		AT(0x2A2A, 11)    HL = add16(b, HL, DE);
		AT(0x2A2B,  6)    ++HL;
		AT(0x2A2C,  4)    A = H;
		AT(0x2A2D,  7)    A &= 0x1F; F = logic_flags(A) | HALF;
		AT(0x2A2F,  4)    H = A;
		AT(0x2A30,  7)    A = mem_read(b, HL);
		AT(0x2A31, 16)    store_pair(b, RNG_ROM_PTR_LO, HL);
		AT(0x2A34, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
