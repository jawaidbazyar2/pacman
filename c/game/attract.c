#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $039D  big-pac positions during the first cutscene */
void j_039d(Board *b)
{
	switch (PC) {
		AT(0x039D, 13)    A = load_byte(b, CUTSCENE1_STATE);
		AT(0x03A0,  7)    A = sub8(b, A, 0x05, 0);
		AT(0x03A2,  5)    if (F & CARRY) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x03A3, 16)    HL = load_pair(b, PAC_Y);
		AT(0x03A6,  7)    B = 0x08;
		AT(0x03A8,  7)    C = 0x10;
		AT(0x03AA,  4)    A = L;
		AT(0x03AB, 13)    store_byte(b, ORANGE_Y, A);
		AT(0x03AE, 13)    store_byte(b, FRUIT_POS_LO, A);
		AT(0x03B1,  4)    A = sub8(b, A, C, 0);
		AT(0x03B2, 13)    store_byte(b, PINK_Y, A);
		AT(0x03B5, 13)    store_byte(b, BLUE_Y, A);
		AT(0x03B8,  4)    A = H;
		AT(0x03B9,  4)    A = add8(b, A, B, 0);
		AT(0x03BA, 13)    store_byte(b, PINK_X, A);
		AT(0x03BD, 13)    store_byte(b, ORANGE_X, A);
		AT(0x03C0,  4)    A = sub8(b, A, C, 0);
		AT(0x03C1, 13)    store_byte(b, BLUE_X, A);
		AT(0x03C4, 13)    store_byte(b, FRUIT_POS_HI, A);
		AT(0x03C7, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $03C8  one step of the game mode */
void j_03c8(Board *b)
{
	switch (PC) {
		AT(0x03C8, 13)    A = load_byte(b, GAME_MODE);
		AT(0x03CB, 11)    push(b, 0x03CC); PC = WZ = 0x0020; return; /* 4 handlers */
	default: missing_routine(b);
	}
}

/* $03D4  power-on subroutine */
void j_03d4(Board *b)
{
	switch (PC) {
		AT(0x03D4, 13)    A = load_byte(b, GAME_MODE_SUB0);
		AT(0x03D7, 11)    push(b, 0x03D8); PC = WZ = 0x0020; return; /* 2 handlers */
	default: missing_routine(b);
	}
}

/* $03DC  the eight power-on tasks */
void j_03dc(Board *b)
{
	switch (PC) {
		AT(0x03DC, 11)    if (!invoke_inline(j_0028, 0x03DD, 2)) return; /* inline 0x00, 0x00 */
		AT(0x03DF, 11)    if (!invoke_inline(j_0028, 0x03E0, 2)) return; /* inline 0x06, 0x00 */
		AT(0x03E2, 11)    if (!invoke_inline(j_0028, 0x03E3, 2)) return; /* inline 0x01, 0x00 */
		AT(0x03E5, 11)    if (!invoke_inline(j_0028, 0x03E6, 2)) return; /* inline 0x14, 0x00 */
		AT(0x03E8, 11)    if (!invoke_inline(j_0028, 0x03E9, 2)) return; /* inline 0x18, 0x00 */
		AT(0x03EB, 11)    if (!invoke_inline(j_0028, 0x03EC, 2)) return; /* inline 0x04, 0x00 */
		AT(0x03EE, 11)    if (!invoke_inline(j_0028, 0x03EF, 2)) return; /* inline 0x1E, 0x00 */
		AT(0x03F1, 11)    if (!invoke_inline(j_0028, 0x03F2, 2)) return; /* inline 0x07, 0x00 */
		AT(0x03F4, 10)    HL = GAME_MODE_SUB0;
		AT(0x03F7, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x03F8, 10)    HL = SOUND_ENABLE;
		AT(0x03FB, 10)    mem_write(b, HL, 0x01);
		AT(0x03FD, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $03FE  attract, until a credit moves the game to press-start */
void j_03fe(Board *b)
{
	switch (PC) {
		AT(0x03FE, 17)    if (!invoke(j_2ba1, 0x0401)) return;
		AT(0x0401, 13)    A = load_byte(b, CREDITS);
		AT(0x0404,  4)    F = logic_flags(A) | HALF;
		AT(0x0405,  7)    if (relative_branch(b, 0x0413, F & ZERO)) { PC = j_0413_addr; return; }
		AT(0x0407,  4)    A = 0; F = ZERO | PV;
		AT(0x0408, 13)    store_byte(b, LEVEL_STATE, A);
		AT(0x040B, 13)    store_byte(b, GAME_MODE_SUB1, A);
		AT(0x040E, 10)    HL = GAME_MODE;
		AT(0x0411, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0412, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0413  dispatch the attract sequence */
void j_0413(Board *b)
{
	switch (PC) {
		AT(0x0413, 13)    A = load_byte(b, GAME_MODE_SUB1);
		AT(0x0416, 11)    push(b, 0x0417); PC = WZ = 0x0020; return; /* 36 handlers */
	default: missing_routine(b);
	}
}

/* $045F  queue the opening title and color tasks */
void j_045f(Board *b)
{
	switch (PC) {
		AT(0x045F, 11)    if (!invoke_inline(j_0028, 0x0460, 2)) return; /* inline 0x00, 0x01 */
		AT(0x0462, 11)    if (!invoke_inline(j_0028, 0x0463, 2)) return; /* inline 0x01, 0x00 */
		AT(0x0465, 11)    if (!invoke_inline(j_0028, 0x0466, 2)) return; /* inline 0x04, 0x00 */
		AT(0x0468, 11)    if (!invoke_inline(j_0028, 0x0469, 2)) return; /* inline 0x1E, 0x00 */
		AT(0x046B,  7)    C = 0x0C;
		AT(0x046D, 17)    if (!invoke(j_0585, 0x0470)) return;
		AT(0x0470, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0471  attract state 2 */
void j_0471(Board *b)
{
	switch (PC) {
		AT(0x0471, 10)    HL = 0x4304;
		AT(0x0474,  7)    A = 0x01;
		AT(0x0476, 17)    if (!invoke(j_05bf, 0x0479)) return;
		AT(0x0479,  7)    C = 0x0C;
		AT(0x047B, 17)    if (!invoke(j_0585, 0x047E)) return;
		AT(0x047E, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $047F  attract state 4 */
void j_047f(Board *b)
{
	switch (PC) {
		AT(0x047F,  7)    C = 0x14;
		AT(0x0481, 17)    if (!invoke(j_0593, 0x0484)) return;
		AT(0x0484, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0485  attract state 6 */
void j_0485(Board *b)
{
	switch (PC) {
		AT(0x0485,  7)    C = 0x0D;
		AT(0x0487, 17)    if (!invoke(j_0593, 0x048A)) return;
		AT(0x048A, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $048B  attract state 8 */
void j_048b(Board *b)
{
	switch (PC) {
		AT(0x048B, 10)    HL = 0x4307;
		AT(0x048E,  7)    A = 0x03;
		AT(0x0490, 17)    if (!invoke(j_05bf, 0x0493)) return;
		AT(0x0493,  7)    C = 0x0C;
		AT(0x0495, 17)    if (!invoke(j_0585, 0x0498)) return;
		AT(0x0498, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0499  attract state 10 */
void j_0499(Board *b)
{
	switch (PC) {
		AT(0x0499,  7)    C = 0x16;
		AT(0x049B, 17)    if (!invoke(j_0593, 0x049E)) return;
		AT(0x049E, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $049F  attract state 12 */
void j_049f(Board *b)
{
	switch (PC) {
		AT(0x049F,  7)    C = 0x0F;
		AT(0x04A1, 17)    if (!invoke(j_0593, 0x04A4)) return;
		AT(0x04A4, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $04A5  attract state 14 */
void j_04a5(Board *b)
{
	switch (PC) {
		AT(0x04A5, 10)    HL = 0x430A;
		AT(0x04A8,  7)    A = 0x05;
		AT(0x04AA, 17)    if (!invoke(j_05bf, 0x04AD)) return;
		AT(0x04AD,  7)    C = 0x0C;
		AT(0x04AF, 17)    if (!invoke(j_0585, 0x04B2)) return;
		AT(0x04B2, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $04B3  attract state 16 */
void j_04b3(Board *b)
{
	switch (PC) {
		AT(0x04B3,  7)    C = 0x33;
		AT(0x04B5, 17)    if (!invoke(j_0593, 0x04B8)) return;
		AT(0x04B8, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $04B9  attract state 18 */
void j_04b9(Board *b)
{
	switch (PC) {
		AT(0x04B9,  7)    C = 0x2F;
		AT(0x04BB, 17)    if (!invoke(j_0593, 0x04BE)) return;
		AT(0x04BE, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $04BF  attract state 20 */
void j_04bf(Board *b)
{
	switch (PC) {
		AT(0x04BF, 10)    HL = 0x430D;
		AT(0x04C2,  7)    A = 0x07;
		AT(0x04C4, 17)    if (!invoke(j_05bf, 0x04C7)) return;
		AT(0x04C7,  7)    C = 0x0C;
		AT(0x04C9, 17)    if (!invoke(j_0585, 0x04CC)) return;
		AT(0x04CC, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $04CD  attract state 22 */
void j_04cd(Board *b)
{
	switch (PC) {
		AT(0x04CD,  7)    C = 0x35;
		AT(0x04CF, 17)    if (!invoke(j_0593, 0x04D2)) return;
		AT(0x04D2, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $04D3  attract state 24 */
void j_04d3(Board *b)
{
	switch (PC) {
		AT(0x04D3,  7)    C = 0x31;
		AT(0x04D5, 10)    WZ = 0x0580; PC = j_0580_addr; return;
	default: missing_routine(b);
	}
}

/* $04D8  attract state 26 */
void j_04d8(Board *b)
{
	switch (PC) {
		AT(0x04D8, 11)    if (!invoke_inline(j_0028, 0x04D9, 2)) return; /* inline 0x1C, 0x11 */
		AT(0x04DB,  7)    C = 0x12;
		AT(0x04DD, 10)    WZ = 0x0585; PC = j_0585_addr; return;
	default: missing_routine(b);
	}
}

/* $04E0  attract state 28 */
void j_04e0(Board *b)
{
	switch (PC) {
		AT(0x04E0,  7)    C = 0x13;
		AT(0x04E2, 17)    if (!invoke(j_0585, 0x04E5)) return;
		AT(0x04E5, 17)    if (!invoke(j_0879, 0x04E8)) return;
		AT(0x04E8, 11)    mem_write(b, HL, decrement(b, mem_read(b, HL)));
		AT(0x04E9, 11)    if (!invoke_inline(j_0028, 0x04EA, 2)) return; /* inline 0x11, 0x00 */
		AT(0x04EC, 11)    if (!invoke_inline(j_0028, 0x04ED, 2)) return; /* inline 0x05, 0x01 */
		AT(0x04EF, 11)    if (!invoke_inline(j_0028, 0x04F0, 2)) return; /* inline 0x10, 0x14 */
		AT(0x04F2, 11)    if (!invoke_inline(j_0028, 0x04F3, 2)) return; /* inline 0x04, 0x01 */
		AT(0x04F5,  7)    A = 0x01;
		AT(0x04F7, 13)    store_byte(b, LIVES_REAL, A);
		AT(0x04FA,  4)    A = 0; F = ZERO | PV;
		AT(0x04FB, 13)    store_byte(b, NUM_PLAYERS, A);
		AT(0x04FE, 13)    store_byte(b, LIVES_DISPLAYED, A);
		AT(0x0501, 10)    HL = 0x4332;
		AT(0x0504, 10)    mem_write(b, HL, 0x14);
		PC = j_0506_addr; return;
	default: missing_routine(b);
	}
}

/* $0506  paint the invisible side columns */
void j_0506(Board *b)
{
	switch (PC) {
		AT(0x0506,  7)    A = 0xFC;
		AT(0x0508, 10)    DE = 0x0020;
		AT(0x050B,  7)    B = 0x1C;
		INDEX(0x050D, 14) IX = 0x4040;
		do {
			INDEX(0x0511, 19) WZ = (uint16_t)(IX + 17); mem_write(b, WZ, A);
			INDEX(0x0514, 19) WZ = (uint16_t)(IX + 19); mem_write(b, WZ, A);
			INDEX(0x0517, 15) IX = add16(b, IX, DE);
			AT(0x0519,  8)    relative_branch(b, 0x0511, --B);
		} while (B);
		AT(0x051B, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $051C  attract state 30 */
void j_051c(Board *b)
{
	switch (PC) {
		AT(0x051C, 10)    HL = RED_SUBSTATE;
		AT(0x051F,  7)    B = 0x21;
		AT(0x0521, 13)    A = load_byte(b, PAC_TILE_X);
		PC = j_0524_addr; return;
	default: missing_routine(b);
	}
}

/* $0524  check the attract sequence position */
void j_0524(Board *b)
{
	switch (PC) {
		AT(0x0524,  4)    A = sub8(b, A, B, 0);
		AT(0x0525,  7)    if (relative_branch(b, 0x052C, !(F & ZERO))) { PC = j_052c_addr; return; }
		AT(0x0527, 10)    mem_write(b, HL, 0x01);
		AT(0x0529, 10)    WZ = 0x058E; PC = j_058e_addr; return;
	default: missing_routine(b);
	}
}

/* $052C  advance the attract chase */
void j_052c(Board *b)
{
	switch (PC) {
		AT(0x052C, 17)    if (!invoke(j_1017, 0x052F)) return;
		AT(0x052F, 17)    if (!invoke(j_1017, 0x0532)) return;
		AT(0x0532, 17)    if (!invoke(j_0e23, 0x0535)) return;
		AT(0x0535, 17)    if (!invoke(j_0c0d, 0x0538)) return;
		AT(0x0538, 17)    if (!invoke(j_0bd6, 0x053B)) return;
		AT(0x053B, 17)    if (!invoke(j_05a5, 0x053E)) return;
		AT(0x053E, 17)    if (!invoke(j_1efe, 0x0541)) return;
		AT(0x0541, 17)    if (!invoke(j_1f25, 0x0544)) return;
		AT(0x0544, 17)    if (!invoke(j_1f4c, 0x0547)) return;
		AT(0x0547, 17)    if (!invoke(j_1f73, 0x054A)) return;
		AT(0x054A, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $054B  attract state 31 */
void j_054b(Board *b)
{
	switch (PC) {
		AT(0x054B, 10)    HL = PINK_SUBSTATE;
		AT(0x054E,  7)    B = 0x20;
		AT(0x0550, 13)    A = load_byte(b, RED_TILE_X2);
		AT(0x0553, 10)    WZ = 0x0524; PC = j_0524_addr; return;
	default: missing_routine(b);
	}
}

/* $0556  attract state 32 */
void j_0556(Board *b)
{
	switch (PC) {
		AT(0x0556, 10)    HL = BLUE_SUBSTATE;
		AT(0x0559,  7)    B = 0x22;
		AT(0x055B, 13)    A = load_byte(b, RED_TILE_X2);
		AT(0x055E, 10)    WZ = 0x0524; PC = j_0524_addr; return;
	default: missing_routine(b);
	}
}

/* $0561  attract state 33 */
void j_0561(Board *b)
{
	switch (PC) {
		AT(0x0561, 10)    HL = ORANGE_SUBSTATE;
		AT(0x0564,  7)    B = 0x24;
		AT(0x0566, 13)    A = load_byte(b, RED_TILE_X2);
		AT(0x0569, 10)    WZ = 0x0524; PC = j_0524_addr; return;
	default: missing_routine(b);
	}
}

/* $056C  attract state 34 */
void j_056c(Board *b)
{
	switch (PC) {
		AT(0x056C, 13)    A = load_byte(b, GHOSTS_KILLED_COUNT);
		AT(0x056F,  4)    B = A;
		AT(0x0570, 13)    A = load_byte(b, KILLED_GHOST_ANIM);
		AT(0x0573,  4)    A = add8(b, A, B, 0);
		AT(0x0574,  7)    compare(b, 0x06);
		AT(0x0576, 10)    WZ = 0x058E; if (F & ZERO) { PC = j_058e_addr; return; }
		AT(0x0579, 10)    WZ = 0x052C; PC = j_052c_addr; return;
	default: missing_routine(b);
	}
}

/* $057C  one level-state step from the demo start */
void j_057c(Board *b)
{
	switch (PC) {
		AT(0x057C, 17)    if (!invoke(j_06be, 0x057F)) return;
		AT(0x057F, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0580  apply the ghost name selection before queuing text */
void j_0580(Board *b)
{
	switch (PC) {
		AT(0x0580, 13)    A = load_byte(b, GHOST_NAMES_MODE);
		AT(0x0583,  4)    A = add8(b, A, C, 0);
		AT(0x0584,  4)    C = A;
		PC = j_0585_addr; return;
	default: missing_routine(b);
	}
}

/* $0585  queue the marquee text task and advance the subroutine */
void j_0585(Board *b)
{
	switch (PC) {
		AT(0x0585,  7)    B = 0x1C;
		AT(0x0587, 17)    if (!invoke(j_0042, 0x058A)) return;
		AT(0x058A, 11)    if (!invoke_inline(j_0030, 0x058B, 3)) return; /* inline 0x4A, 0x02, 0x00 */
		PC = j_058e_addr; return;
	default: missing_routine(b);
	}
}

/* $058E  advance the attract subroutine */
void j_058e(Board *b)
{
	switch (PC) {
		AT(0x058E, 10)    HL = GAME_MODE_SUB1;
		AT(0x0591, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0592, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0593  schedule attract text with a short delay */
void j_0593(Board *b)
{
	switch (PC) {
		AT(0x0593, 13)    A = load_byte(b, GHOST_NAMES_MODE);
		AT(0x0596,  4)    A = add8(b, A, C, 0);
		AT(0x0597,  4)    C = A;
		AT(0x0598,  7)    B = 0x1C;
		AT(0x059A, 17)    if (!invoke(j_0042, 0x059D)) return;
		AT(0x059D, 11)    if (!invoke_inline(j_0030, 0x059E, 3)) return; /* inline 0x45, 0x02, 0x00 */
		AT(0x05A1, 17)    if (!invoke(j_058e, 0x05A4)) return;
		AT(0x05A4, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $05A5  reverse the demo direction on request */
void j_05a5(Board *b)
{
	switch (PC) {
		AT(0x05A5, 13)    A = load_byte(b, PAC_REVERSE_FLAG);
		AT(0x05A8,  4)    F = logic_flags(A) | HALF;
		AT(0x05A9,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x05AA,  4)    A = 0; F = ZERO | PV;
		AT(0x05AB, 13)    store_byte(b, PAC_REVERSE_FLAG, A);
		AT(0x05AE, 13)    A = load_byte(b, PAC_DIR);
		AT(0x05B1,  7)    A ^= 0x02; F = logic_flags(A);
		AT(0x05B3, 13)    store_byte(b, PAC_WANTED_DIR, A);
		AT(0x05B6,  4)    B = A;
		AT(0x05B7, 10)    HL = 0x32FF;
		AT(0x05BA, 11)    if (!invoke(j_0018, 0x05BB)) return;
		AT(0x05BB, 16)    store_pair(b, PAC_WANTED_TILE_DY, HL);
		AT(0x05BE, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $05BF  draw one stationary ghost */
void j_05bf(Board *b)
{
	switch (PC) {
		AT(0x05BF, 10)    mem_write(b, HL, 0xB1);
		AT(0x05C1,  4)    L = increment(b, L);
		AT(0x05C2, 10)    mem_write(b, HL, 0xB3);
		AT(0x05C4,  4)    L = increment(b, L);
		AT(0x05C5, 10)    mem_write(b, HL, 0xB5);
		AT(0x05C7, 10)    BC = 0x001E;
		AT(0x05CA, 11)    HL = add16(b, HL, BC);
		AT(0x05CB, 10)    mem_write(b, HL, 0xB0);
		AT(0x05CD,  4)    L = increment(b, L);
		AT(0x05CE, 10)    mem_write(b, HL, 0xB2);
		AT(0x05D0,  4)    L = increment(b, L);
		AT(0x05D1, 10)    mem_write(b, HL, 0xB4);
		AT(0x05D3, 10)    DE = 0x0400;
		AT(0x05D6, 11)    HL = add16(b, HL, DE);
		AT(0x05D7,  7)    mem_write(b, HL, A);
		AT(0x05D8,  4)    L = decrement(b, L);
		AT(0x05D9,  7)    mem_write(b, HL, A);
		AT(0x05DA,  4)    L = decrement(b, L);
		AT(0x05DB,  7)    mem_write(b, HL, A);
		AT(0x05DC,  4)    F = logic_flags(A) | HALF;
		EXT(0x05DD, 15)   HL = wide_carry(b, BC, 1);
		AT(0x05DF,  7)    mem_write(b, HL, A);
		AT(0x05E0,  4)    L = decrement(b, L);
		AT(0x05E1,  7)    mem_write(b, HL, A);
		AT(0x05E2,  4)    L = decrement(b, L);
		AT(0x05E3,  7)    mem_write(b, HL, A);
		AT(0x05E4, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
