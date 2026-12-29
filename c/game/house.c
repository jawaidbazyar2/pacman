#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $0AC3  flash edible ghosts and tick the color counter */
void j_0ac3(Board *b)
{
	switch (PC) {
		AT(0x0AC3, 13)    A = load_byte(b, GHOSTS_KILLED_PENDING);
		AT(0x0AC6,  4)    F = logic_flags(A) | HALF;
		AT(0x0AC7,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		INDEX(0x0AC8, 14) IX = 0x4C00;
		INDEX(0x0ACC, 14) IY = FRIGHTENED_FLASH_COUNTER;
		AT(0x0AD0, 10)    DE = 0x0100;
		INDEX(0x0AD3, 19) WZ = (uint16_t)(IY + 0); compare(b, mem_read(b, WZ));
		AT(0x0AD6, 10)    WZ = 0x0BD2; if (!(F & ZERO)) goto L0BD2;
		INDEX(0x0AD9, 19) WZ = (uint16_t)(IY + 0); mem_write(b, WZ, 0x0E);
		AT(0x0ADD, 13)    A = load_byte(b, POWER_PILL_ACTIVE);
		AT(0x0AE0,  4)    F = logic_flags(A) | HALF;
		AT(0x0AE1,  7)    if (relative_branch(b, 0x0AFE, F & ZERO)) goto L0AFE;
		AT(0x0AE3, 16)    HL = load_pair(b, FRIGHTENED_TIMER_LO);
		AT(0x0AE6,  4)    F = logic_flags(A) | HALF;
		EXT(0x0AE7, 15)   HL = wide_carry(b, DE, 1);
		AT(0x0AE9,  7)    if (relative_branch(b, 0x0AFE, !(F & CARRY))) goto L0AFE;
		AT(0x0AEB, 10)    HL = CH2_E_NUM;
		EXT(0x0AEE, 15)   mem_write(b, HL, mem_read(b, HL) | 0x80);
		AT(0x0AF0,  7)    A = 0x09;
		INDEX(0x0AF2, 19) WZ = (uint16_t)(IX + 11); compare(b, mem_read(b, WZ));
		AT(0x0AF5,  7)    if (relative_branch(b, 0x0AFB, !(F & ZERO))) goto L0AFB;
		EXT(0x0AF7, 15)   mem_write(b, HL, mem_read(b, HL) & 0x7F);
		AT(0x0AF9,  7)    A = 0x09;
	L0AFB:
		AT(0x0AFB, 13)    store_byte(b, SPR_PAC_COLOR, A);
	L0AFE:
		AT(0x0AFE, 13)    A = load_byte(b, RED_FRIGHTENED);
		AT(0x0B01,  4)    F = logic_flags(A) | HALF;
		AT(0x0B02,  7)    if (relative_branch(b, 0x0B21, F & ZERO)) goto L0B21;
		AT(0x0B04, 16)    HL = load_pair(b, FRIGHTENED_TIMER_LO);
		AT(0x0B07,  4)    F = logic_flags(A) | HALF;
		EXT(0x0B08, 15)   HL = wide_carry(b, DE, 1);
		AT(0x0B0A,  7)    if (relative_branch(b, 0x0B33, !(F & CARRY))) goto L0B33;
		AT(0x0B0C,  7)    A = 0x11;
		INDEX(0x0B0E, 19) WZ = (uint16_t)(IX + 3); compare(b, mem_read(b, WZ));
		AT(0x0B11,  7)    if (relative_branch(b, 0x0B1A, F & ZERO)) goto L0B1A;
		INDEX(0x0B13, 19) WZ = (uint16_t)(IX + 3); mem_write(b, WZ, 0x11);
		AT(0x0B17, 10)    WZ = 0x0B33; goto L0B33;
	L0B1A:
		INDEX(0x0B1A, 19) WZ = (uint16_t)(IX + 3); mem_write(b, WZ, 0x12);
		AT(0x0B1E, 10)    WZ = 0x0B33; goto L0B33;
	L0B21:
		AT(0x0B21,  7)    A = 0x01;
		INDEX(0x0B23, 19) WZ = (uint16_t)(IX + 3); compare(b, mem_read(b, WZ));
		AT(0x0B26,  7)    if (relative_branch(b, 0x0B2F, F & ZERO)) goto L0B2F;
		INDEX(0x0B28, 19) WZ = (uint16_t)(IX + 3); mem_write(b, WZ, 0x01);
		AT(0x0B2C, 10)    WZ = 0x0B33; goto L0B33;
	L0B2F:
		INDEX(0x0B2F, 19) WZ = (uint16_t)(IX + 3); mem_write(b, WZ, 0x01);
	L0B33:
		AT(0x0B33, 13)    A = load_byte(b, PINK_FRIGHTENED);
		AT(0x0B36,  4)    F = logic_flags(A) | HALF;
		AT(0x0B37,  7)    if (relative_branch(b, 0x0B56, F & ZERO)) goto L0B56;
		AT(0x0B39, 16)    HL = load_pair(b, FRIGHTENED_TIMER_LO);
		AT(0x0B3C,  4)    F = logic_flags(A) | HALF;
		EXT(0x0B3D, 15)   HL = wide_carry(b, DE, 1);
		AT(0x0B3F,  7)    if (relative_branch(b, 0x0B68, !(F & CARRY))) goto L0B68;
		AT(0x0B41,  7)    A = 0x11;
		INDEX(0x0B43, 19) WZ = (uint16_t)(IX + 5); compare(b, mem_read(b, WZ));
		AT(0x0B46,  7)    if (relative_branch(b, 0x0B4F, F & ZERO)) goto L0B4F;
		INDEX(0x0B48, 19) WZ = (uint16_t)(IX + 5); mem_write(b, WZ, 0x11);
		AT(0x0B4C, 10)    WZ = 0x0B68; goto L0B68;
	L0B4F:
		INDEX(0x0B4F, 19) WZ = (uint16_t)(IX + 5); mem_write(b, WZ, 0x12);
		AT(0x0B53, 10)    WZ = 0x0B68; goto L0B68;
	L0B56:
		AT(0x0B56,  7)    A = 0x03;
		INDEX(0x0B58, 19) WZ = (uint16_t)(IX + 5); compare(b, mem_read(b, WZ));
		AT(0x0B5B,  7)    if (relative_branch(b, 0x0B64, F & ZERO)) goto L0B64;
		INDEX(0x0B5D, 19) WZ = (uint16_t)(IX + 5); mem_write(b, WZ, 0x03);
		AT(0x0B61, 10)    WZ = 0x0B68; goto L0B68;
	L0B64:
		INDEX(0x0B64, 19) WZ = (uint16_t)(IX + 5); mem_write(b, WZ, 0x03);
	L0B68:
		AT(0x0B68, 13)    A = load_byte(b, BLUE_FRIGHTENED);
		AT(0x0B6B,  4)    F = logic_flags(A) | HALF;
		AT(0x0B6C,  7)    if (relative_branch(b, 0x0B8B, F & ZERO)) goto L0B8B;
		AT(0x0B6E, 16)    HL = load_pair(b, FRIGHTENED_TIMER_LO);
		AT(0x0B71,  4)    F = logic_flags(A) | HALF;
		EXT(0x0B72, 15)   HL = wide_carry(b, DE, 1);
		AT(0x0B74,  7)    if (relative_branch(b, 0x0B9D, !(F & CARRY))) goto L0B9D;
		AT(0x0B76,  7)    A = 0x11;
		INDEX(0x0B78, 19) WZ = (uint16_t)(IX + 7); compare(b, mem_read(b, WZ));
		AT(0x0B7B,  7)    if (relative_branch(b, 0x0B84, F & ZERO)) goto L0B84;
		INDEX(0x0B7D, 19) WZ = (uint16_t)(IX + 7); mem_write(b, WZ, 0x11);
		AT(0x0B81, 10)    WZ = 0x0B9D; goto L0B9D;
	L0B84:
		INDEX(0x0B84, 19) WZ = (uint16_t)(IX + 7); mem_write(b, WZ, 0x12);
		AT(0x0B88, 10)    WZ = 0x0B9D; goto L0B9D;
	L0B8B:
		AT(0x0B8B,  7)    A = 0x05;
		INDEX(0x0B8D, 19) WZ = (uint16_t)(IX + 7); compare(b, mem_read(b, WZ));
		AT(0x0B90,  7)    if (relative_branch(b, 0x0B99, F & ZERO)) goto L0B99;
		INDEX(0x0B92, 19) WZ = (uint16_t)(IX + 7); mem_write(b, WZ, 0x05);
		AT(0x0B96, 10)    WZ = 0x0B9D; goto L0B9D;
	L0B99:
		INDEX(0x0B99, 19) WZ = (uint16_t)(IX + 7); mem_write(b, WZ, 0x05);
	L0B9D:
		AT(0x0B9D, 13)    A = load_byte(b, ORANGE_FRIGHTENED);
		AT(0x0BA0,  4)    F = logic_flags(A) | HALF;
		AT(0x0BA1,  7)    if (relative_branch(b, 0x0BC0, F & ZERO)) goto L0BC0;
		AT(0x0BA3, 16)    HL = load_pair(b, FRIGHTENED_TIMER_LO);
		AT(0x0BA6,  4)    F = logic_flags(A) | HALF;
		EXT(0x0BA7, 15)   HL = wide_carry(b, DE, 1);
		AT(0x0BA9,  7)    if (relative_branch(b, 0x0BD2, !(F & CARRY))) goto L0BD2;
		AT(0x0BAB,  7)    A = 0x11;
		INDEX(0x0BAD, 19) WZ = (uint16_t)(IX + 9); compare(b, mem_read(b, WZ));
		AT(0x0BB0,  7)    if (relative_branch(b, 0x0BB9, F & ZERO)) goto L0BB9;
		INDEX(0x0BB2, 19) WZ = (uint16_t)(IX + 9); mem_write(b, WZ, 0x11);
		AT(0x0BB6, 10)    WZ = 0x0BD2; goto L0BD2;
	L0BB9:
		INDEX(0x0BB9, 19) WZ = (uint16_t)(IX + 9); mem_write(b, WZ, 0x12);
		AT(0x0BBD, 10)    WZ = 0x0BD2; goto L0BD2;
	L0BC0:
		AT(0x0BC0,  7)    A = 0x07;
		INDEX(0x0BC2, 19) WZ = (uint16_t)(IX + 9); compare(b, mem_read(b, WZ));
		AT(0x0BC5,  7)    if (relative_branch(b, 0x0BCE, F & ZERO)) goto L0BCE;
		INDEX(0x0BC7, 19) WZ = (uint16_t)(IX + 9); mem_write(b, WZ, 0x07);
		AT(0x0BCB, 10)    WZ = 0x0BD2; goto L0BD2;
	L0BCE:
		INDEX(0x0BCE, 19) WZ = (uint16_t)(IX + 9); mem_write(b, WZ, 0x07);
	L0BD2:
		INDEX(0x0BD2, 23) WZ = (uint16_t)(IY + 0); mem_write(b, WZ, decrement(b, mem_read(b, WZ)));
		AT(0x0BD5, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0BD6  paint ghost colors while they are eyes */
void j_0bd6(Board *b)
{
	switch (PC) {
		AT(0x0BD6,  7)    B = 0x19;
		AT(0x0BD8, 13)    A = load_byte(b, GAME_MODE_SUB1);
		AT(0x0BDB,  7)    compare(b, 0x22);
		AT(0x0BDD, 10)    WZ = 0x0BE2; if (!(F & ZERO)) goto L0BE2;
		AT(0x0BE0,  7)    B = 0x00;
	L0BE2:
		INDEX(0x0BE2, 14) IX = 0x4C00;
		AT(0x0BE6, 13)    A = load_byte(b, RED_STATE);
		AT(0x0BE9,  4)    F = logic_flags(A) | HALF;
		AT(0x0BEA, 10)    WZ = 0x0BF0; if (F & ZERO) goto L0BF0;
		INDEX(0x0BED, 19) WZ = (uint16_t)(IX + 3); mem_write(b, WZ, B);
	L0BF0:
		AT(0x0BF0, 13)    A = load_byte(b, PINK_STATE);
		AT(0x0BF3,  4)    F = logic_flags(A) | HALF;
		AT(0x0BF4, 10)    WZ = 0x0BFA; if (F & ZERO) goto L0BFA;
		INDEX(0x0BF7, 19) WZ = (uint16_t)(IX + 5); mem_write(b, WZ, B);
	L0BFA:
		AT(0x0BFA, 13)    A = load_byte(b, BLUE_STATE);
		AT(0x0BFD,  4)    F = logic_flags(A) | HALF;
		AT(0x0BFE, 10)    WZ = 0x0C04; if (F & ZERO) goto L0C04;
		INDEX(0x0C01, 19) WZ = (uint16_t)(IX + 7); mem_write(b, WZ, B);
	L0C04:
		AT(0x0C04, 13)    A = load_byte(b, ORANGE_STATE);
		AT(0x0C07,  4)    F = logic_flags(A) | HALF;
		AT(0x0C08,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		INDEX(0x0C09, 19) WZ = (uint16_t)(IX + 9); mem_write(b, WZ, B);
		AT(0x0C0C, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0C0D  flash the power pellets */
void j_0c0d(Board *b)
{
	switch (PC) {
		AT(0x0C0D, 10)    HL = POWER_PILL_FLASH_COUNTER;
		AT(0x0C10, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x0C11,  7)    A = 0x0A;
		AT(0x0C13,  7)    compare(b, mem_read(b, HL));
		AT(0x0C14,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0C15, 10)    mem_write(b, HL, 0x00);
		AT(0x0C17, 13)    A = load_byte(b, LEVEL_STATE);
		AT(0x0C1A,  7)    compare(b, 0x03);
		AT(0x0C1C,  7)    if (relative_branch(b, 0x0C33, !(F & ZERO))) goto L0C33;
		AT(0x0C1E, 10)    HL = 0x4464;
		AT(0x0C21,  7)    A = 0x10;
		AT(0x0C23,  7)    compare(b, mem_read(b, HL));
		AT(0x0C24,  7)    if (relative_branch(b, 0x0C28, !(F & ZERO))) goto L0C28;
		AT(0x0C26,  7)    A = 0x00;
	L0C28:
		AT(0x0C28,  7)    mem_write(b, HL, A);
		AT(0x0C29, 13)    store_byte(b, 0x4478, A);
		AT(0x0C2C, 13)    store_byte(b, 0x4784, A);
		AT(0x0C2F, 13)    store_byte(b, 0x4798, A);
		AT(0x0C32, 10)    PC = WZ = pop(b); return;
	L0C33:
		AT(0x0C33, 10)    HL = 0x4732;
		AT(0x0C36,  7)    A = 0x10;
		AT(0x0C38,  7)    compare(b, mem_read(b, HL));
		AT(0x0C39,  7)    if (relative_branch(b, 0x0C3D, !(F & ZERO))) goto L0C3D;
		AT(0x0C3B,  7)    A = 0x00;
	L0C3D:
		AT(0x0C3D,  7)    mem_write(b, HL, A);
		AT(0x0C3E, 13)    store_byte(b, 0x4678, A);
		AT(0x0C41, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0C42  move ghosts that are still inside the house */
void j_0c42(Board *b)
{
	switch (PC) {
		AT(0x0C42, 13)    A = load_byte(b, GHOSTS_KILLED_PENDING);
		AT(0x0C45,  4)    F = logic_flags(A) | HALF;
		AT(0x0C46,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0C47, 13)    A = load_byte(b, GHOST_HOME_MOVE_COUNTER);
		AT(0x0C4A,  4)    rotate_left(b, A >> 7);
		AT(0x0C4B, 13)    store_byte(b, GHOST_HOME_MOVE_COUNTER, A);
		AT(0x0C4E,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0C4F, 13)    A = load_byte(b, RED_SUBSTATE);
		AT(0x0C52,  4)    F = logic_flags(A) | HALF;
		AT(0x0C53, 10)    WZ = 0x0C90; if (!(F & ZERO)) goto L0C90;
		INDEX(0x0C56, 14) IX = 0x3305;
		INDEX(0x0C5A, 14) IY = RED_Y;
		AT(0x0C5E, 17)    if (!invoke(j_2000, 0x0C61)) return;
		AT(0x0C61, 16)    store_pair(b, RED_Y, HL);
		AT(0x0C64,  7)    A = 0x03;
		AT(0x0C66, 13)    store_byte(b, RED_PREV_DIR, A);
		AT(0x0C69, 13)    store_byte(b, RED_DIR, A);
		AT(0x0C6C, 13)    A = load_byte(b, RED_Y);
		AT(0x0C6F,  7)    compare(b, 0x64);
		AT(0x0C71, 10)    WZ = 0x0C90; if (!(F & ZERO)) goto L0C90;
		AT(0x0C74, 10)    HL = 0x2E2C;
		AT(0x0C77, 16)    store_pair(b, RED_TILE_Y, HL);
		AT(0x0C7A, 10)    HL = 0x0100;
		AT(0x0C7D, 16)    store_pair(b, RED_TILE_DY, HL);
		AT(0x0C80, 16)    store_pair(b, RED_TILE_DY2, HL);
		AT(0x0C83,  7)    A = 0x02;
		AT(0x0C85, 13)    store_byte(b, RED_PREV_DIR, A);
		AT(0x0C88, 13)    store_byte(b, RED_DIR, A);
		AT(0x0C8B,  7)    A = 0x01;
		AT(0x0C8D, 13)    store_byte(b, RED_SUBSTATE, A);
	L0C90:
		AT(0x0C90, 13)    A = load_byte(b, PINK_SUBSTATE);
		AT(0x0C93,  7)    compare(b, 0x01);
		AT(0x0C95, 10)    WZ = 0x0CFB; if (F & ZERO) goto L0CFB;
		AT(0x0C98,  7)    compare(b, 0x00);
		AT(0x0C9A, 10)    WZ = 0x0CC1; if (!(F & ZERO)) goto L0CC1;
		AT(0x0C9D, 13)    A = load_byte(b, PINK_Y);
		AT(0x0CA0,  7)    compare(b, 0x78);
		AT(0x0CA2, 10)    WZ = 0x1F2E; if (F & ZERO) { b->cycles_left -= 7; if (!invoke(j_1f2e, 0x0CA5)) return; }
		AT(0x0CA5,  7)    compare(b, 0x80);
		AT(0x0CA7, 10)    WZ = 0x1F2E; if (F & ZERO) { b->cycles_left -= 7; if (!invoke(j_1f2e, 0x0CAA)) return; }
		AT(0x0CAA, 13)    A = load_byte(b, PINK_DIR);
		AT(0x0CAD, 13)    store_byte(b, PINK_PREV_DIR, A);
		INDEX(0x0CB0, 14) IX = PINK_TILE_DY2;
		INDEX(0x0CB4, 14) IY = PINK_Y;
		AT(0x0CB8, 17)    if (!invoke(j_2000, 0x0CBB)) return;
		AT(0x0CBB, 16)    store_pair(b, PINK_Y, HL);
		AT(0x0CBE, 10)    WZ = 0x0CFB; goto L0CFB;
	L0CC1:
		INDEX(0x0CC1, 14) IX = 0x3305;
		INDEX(0x0CC5, 14) IY = PINK_Y;
		AT(0x0CC9, 17)    if (!invoke(j_2000, 0x0CCC)) return;
		AT(0x0CCC, 16)    store_pair(b, PINK_Y, HL);
		AT(0x0CCF,  7)    A = 0x03;
		AT(0x0CD1, 13)    store_byte(b, PINK_DIR, A);
		AT(0x0CD4, 13)    store_byte(b, PINK_PREV_DIR, A);
		AT(0x0CD7, 13)    A = load_byte(b, PINK_Y);
		AT(0x0CDA,  7)    compare(b, 0x64);
		AT(0x0CDC, 10)    WZ = 0x0CFB; if (!(F & ZERO)) goto L0CFB;
		AT(0x0CDF, 10)    HL = 0x2E2C;
		AT(0x0CE2, 16)    store_pair(b, PINK_TILE_Y, HL);
		AT(0x0CE5, 10)    HL = 0x0100;
		AT(0x0CE8, 16)    store_pair(b, PINK_TILE_DY, HL);
		AT(0x0CEB, 16)    store_pair(b, PINK_TILE_DY2, HL);
		AT(0x0CEE,  7)    A = 0x02;
		AT(0x0CF0, 13)    store_byte(b, PINK_PREV_DIR, A);
		AT(0x0CF3, 13)    store_byte(b, PINK_DIR, A);
		AT(0x0CF6,  7)    A = 0x01;
		AT(0x0CF8, 13)    store_byte(b, PINK_SUBSTATE, A);
	L0CFB:
		AT(0x0CFB, 13)    A = load_byte(b, BLUE_SUBSTATE);
		AT(0x0CFE,  7)    compare(b, 0x01);
		AT(0x0D00, 10)    WZ = 0x0D93; if (F & ZERO) goto L0D93;
		AT(0x0D03,  7)    compare(b, 0x00);
		AT(0x0D05, 10)    WZ = 0x0D2C; if (!(F & ZERO)) goto L0D2C;
		AT(0x0D08, 13)    A = load_byte(b, BLUE_Y);
		AT(0x0D0B,  7)    compare(b, 0x78);
		AT(0x0D0D, 10)    WZ = 0x1F55; if (F & ZERO) { b->cycles_left -= 7; if (!invoke(j_1f55, 0x0D10)) return; }
		AT(0x0D10,  7)    compare(b, 0x80);
		AT(0x0D12, 10)    WZ = 0x1F55; if (F & ZERO) { b->cycles_left -= 7; if (!invoke(j_1f55, 0x0D15)) return; }
		AT(0x0D15, 13)    A = load_byte(b, BLUE_DIR);
		AT(0x0D18, 13)    store_byte(b, BLUE_PREV_DIR, A);
		INDEX(0x0D1B, 14) IX = BLUE_TILE_DY2;
		INDEX(0x0D1F, 14) IY = BLUE_Y;
		AT(0x0D23, 17)    if (!invoke(j_2000, 0x0D26)) return;
		AT(0x0D26, 16)    store_pair(b, BLUE_Y, HL);
		AT(0x0D29, 10)    WZ = 0x0D93; goto L0D93;
	L0D2C:
		AT(0x0D2C, 13)    A = load_byte(b, BLUE_SUBSTATE);
		AT(0x0D2F,  7)    compare(b, 0x03);
		AT(0x0D31, 10)    WZ = 0x0D59; if (!(F & ZERO)) goto L0D59;
		INDEX(0x0D34, 14) IX = 0x32FF;
		INDEX(0x0D38, 14) IY = BLUE_Y;
		AT(0x0D3C, 17)    if (!invoke(j_2000, 0x0D3F)) return;
		AT(0x0D3F, 16)    store_pair(b, BLUE_Y, HL);
		AT(0x0D42,  4)    A = 0; F = ZERO | PV;
		AT(0x0D43, 13)    store_byte(b, BLUE_PREV_DIR, A);
		AT(0x0D46, 13)    store_byte(b, BLUE_DIR, A);
		AT(0x0D49, 13)    A = load_byte(b, BLUE_X);
		AT(0x0D4C,  7)    compare(b, 0x80);
		AT(0x0D4E, 10)    WZ = 0x0D93; if (!(F & ZERO)) goto L0D93;
		AT(0x0D51,  7)    A = 0x02;
		AT(0x0D53, 13)    store_byte(b, BLUE_SUBSTATE, A);
		AT(0x0D56, 10)    WZ = 0x0D93; goto L0D93;
	L0D59:
		INDEX(0x0D59, 14) IX = 0x3305;
		INDEX(0x0D5D, 14) IY = BLUE_Y;
		AT(0x0D61, 17)    if (!invoke(j_2000, 0x0D64)) return;
		AT(0x0D64, 16)    store_pair(b, BLUE_Y, HL);
		AT(0x0D67,  7)    A = 0x03;
		AT(0x0D69, 13)    store_byte(b, BLUE_PREV_DIR, A);
		AT(0x0D6C, 13)    store_byte(b, BLUE_DIR, A);
		AT(0x0D6F, 13)    A = load_byte(b, BLUE_Y);
		AT(0x0D72,  7)    compare(b, 0x64);
		AT(0x0D74, 10)    WZ = 0x0D93; if (!(F & ZERO)) goto L0D93;
		AT(0x0D77, 10)    HL = 0x2E2C;
		AT(0x0D7A, 16)    store_pair(b, BLUE_TILE_Y, HL);
		AT(0x0D7D, 10)    HL = 0x0100;
		AT(0x0D80, 16)    store_pair(b, BLUE_TILE_DY, HL);
		AT(0x0D83, 16)    store_pair(b, BLUE_TILE_DY2, HL);
		AT(0x0D86,  7)    A = 0x02;
		AT(0x0D88, 13)    store_byte(b, BLUE_PREV_DIR, A);
		AT(0x0D8B, 13)    store_byte(b, BLUE_DIR, A);
		AT(0x0D8E,  7)    A = 0x01;
		AT(0x0D90, 13)    store_byte(b, BLUE_SUBSTATE, A);
	L0D93:
		AT(0x0D93, 13)    A = load_byte(b, ORANGE_SUBSTATE);
		AT(0x0D96,  7)    compare(b, 0x01);
		AT(0x0D98,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0D99,  7)    compare(b, 0x00);
		AT(0x0D9B, 10)    WZ = 0x0DC0; if (!(F & ZERO)) goto L0DC0;
		AT(0x0D9E, 13)    A = load_byte(b, ORANGE_Y);
		AT(0x0DA1,  7)    compare(b, 0x78);
		AT(0x0DA3, 10)    WZ = 0x1F7C; if (F & ZERO) { b->cycles_left -= 7; if (!invoke(j_1f7c, 0x0DA6)) return; }
		AT(0x0DA6,  7)    compare(b, 0x80);
		AT(0x0DA8, 10)    WZ = 0x1F7C; if (F & ZERO) { b->cycles_left -= 7; if (!invoke(j_1f7c, 0x0DAB)) return; }
		AT(0x0DAB, 13)    A = load_byte(b, ORANGE_DIR);
		AT(0x0DAE, 13)    store_byte(b, ORANGE_PREV_DIR, A);
		INDEX(0x0DB1, 14) IX = ORANGE_TILE_DY2;
		INDEX(0x0DB5, 14) IY = ORANGE_Y;
		AT(0x0DB9, 17)    if (!invoke(j_2000, 0x0DBC)) return;
		AT(0x0DBC, 16)    store_pair(b, ORANGE_Y, HL);
		AT(0x0DBF, 10)    PC = WZ = pop(b); return;
	L0DC0:
		AT(0x0DC0, 13)    A = load_byte(b, ORANGE_SUBSTATE);
		AT(0x0DC3,  7)    compare(b, 0x03);
		AT(0x0DC5, 10)    WZ = 0x0DEA; if (!(F & ZERO)) goto L0DEA;
		INDEX(0x0DC8, 14) IX = 0x3303;
		INDEX(0x0DCC, 14) IY = ORANGE_Y;
		AT(0x0DD0, 17)    if (!invoke(j_2000, 0x0DD3)) return;
		AT(0x0DD3, 16)    store_pair(b, ORANGE_Y, HL);
		AT(0x0DD6,  7)    A = 0x02;
		AT(0x0DD8, 13)    store_byte(b, ORANGE_PREV_DIR, A);
		AT(0x0DDB, 13)    store_byte(b, ORANGE_DIR, A);
		AT(0x0DDE, 13)    A = load_byte(b, ORANGE_X);
		AT(0x0DE1,  7)    compare(b, 0x80);
		AT(0x0DE3,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0DE4,  7)    A = 0x02;
		AT(0x0DE6, 13)    store_byte(b, ORANGE_SUBSTATE, A);
		AT(0x0DE9, 10)    PC = WZ = pop(b); return;
	L0DEA:
		INDEX(0x0DEA, 14) IX = 0x3305;
		INDEX(0x0DEE, 14) IY = ORANGE_Y;
		AT(0x0DF2, 17)    if (!invoke(j_2000, 0x0DF5)) return;
		AT(0x0DF5, 16)    store_pair(b, ORANGE_Y, HL);
		AT(0x0DF8,  7)    A = 0x03;
		AT(0x0DFA, 13)    store_byte(b, ORANGE_PREV_DIR, A);
		AT(0x0DFD, 13)    store_byte(b, ORANGE_DIR, A);
		AT(0x0E00, 13)    A = load_byte(b, ORANGE_Y);
		AT(0x0E03,  7)    compare(b, 0x64);
		AT(0x0E05,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x0E06, 10)    HL = 0x2E2C;
		AT(0x0E09, 16)    store_pair(b, ORANGE_TILE_Y, HL);
		AT(0x0E0C, 10)    HL = 0x0100;
		AT(0x0E0F, 16)    store_pair(b, ORANGE_TILE_DY, HL);
		AT(0x0E12, 16)    store_pair(b, ORANGE_TILE_DY2, HL);
		AT(0x0E15,  7)    A = 0x02;
		AT(0x0E17, 13)    store_byte(b, ORANGE_PREV_DIR, A);
		AT(0x0E1A, 13)    store_byte(b, ORANGE_DIR, A);
		AT(0x0E1D,  7)    A = 0x01;
		AT(0x0E1F, 13)    store_byte(b, ORANGE_SUBSTATE, A);
		AT(0x0E22, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1376  count down the power-pill fright timer */
void j_1376(Board *b)
{
	switch (PC) {
		AT(0x1376, 13)    A = load_byte(b, POWER_PILL_ACTIVE);
		AT(0x1379,  4)    F = logic_flags(A) | HALF;
		AT(0x137A,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		INDEX(0x137B, 14) IX = RED_FRIGHTENED;
		INDEX(0x137F, 19) WZ = (uint16_t)(IX + 0); A = mem_read(b, WZ);
		INDEX(0x1382, 19) WZ = (uint16_t)(IX + 1); A |= mem_read(b, WZ); F = logic_flags(A);
		INDEX(0x1385, 19) WZ = (uint16_t)(IX + 2); A |= mem_read(b, WZ); F = logic_flags(A);
		INDEX(0x1388, 19) WZ = (uint16_t)(IX + 3); A |= mem_read(b, WZ); F = logic_flags(A);
		AT(0x138B, 10)    WZ = 0x1398; if (F & ZERO) goto L1398;
		AT(0x138E, 16)    HL = load_pair(b, FRIGHTENED_TIMER_LO);
		AT(0x1391,  6)    --HL;
		AT(0x1392, 16)    store_pair(b, FRIGHTENED_TIMER_LO, HL);
		AT(0x1395,  4)    A = H;
		AT(0x1396,  4)    A |= L; F = logic_flags(A);
		AT(0x1397,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
	L1398:
		AT(0x1398, 10)    HL = SPR_PAC_COLOR;
		AT(0x139B, 10)    mem_write(b, HL, 0x09);
		AT(0x139D, 13)    A = load_byte(b, RED_STATE);
		AT(0x13A0,  4)    F = logic_flags(A) | HALF;
		AT(0x13A1, 10)    WZ = 0x13A7; if (!(F & ZERO)) goto L13A7;
		AT(0x13A4, 13)    store_byte(b, RED_FRIGHTENED, A);
	L13A7:
		AT(0x13A7, 13)    A = load_byte(b, PINK_STATE);
		AT(0x13AA,  4)    F = logic_flags(A) | HALF;
		AT(0x13AB, 10)    WZ = 0x13B1; if (!(F & ZERO)) goto L13B1;
		AT(0x13AE, 13)    store_byte(b, PINK_FRIGHTENED, A);
	L13B1:
		AT(0x13B1, 13)    A = load_byte(b, BLUE_STATE);
		AT(0x13B4,  4)    F = logic_flags(A) | HALF;
		AT(0x13B5, 10)    WZ = 0x13BB; if (!(F & ZERO)) goto L13BB;
		AT(0x13B8, 13)    store_byte(b, BLUE_FRIGHTENED, A);
	L13BB:
		AT(0x13BB, 13)    A = load_byte(b, ORANGE_STATE);
		AT(0x13BE,  4)    F = logic_flags(A) | HALF;
		AT(0x13BF, 10)    WZ = 0x13C5; if (!(F & ZERO)) goto L13C5;
		AT(0x13C2, 13)    store_byte(b, ORANGE_FRIGHTENED, A);
	L13C5:
		AT(0x13C5,  4)    A = 0; F = ZERO | PV;
		AT(0x13C6, 13)    store_byte(b, FRIGHTENED_TIMER_LO, A);
		AT(0x13C9, 13)    store_byte(b, FRIGHTENED_TIMER_HI, A);
		AT(0x13CC, 13)    store_byte(b, POWER_PILL_ACTIVE, A);
		AT(0x13CF, 13)    store_byte(b, FRIGHTENED_FLASH_COUNTER, A);
		AT(0x13D2, 13)    store_byte(b, GHOSTS_KILLED_COUNT, A);
		AT(0x13D5, 10)    HL = CH2_E_NUM;
		EXT(0x13D8, 15)   mem_write(b, HL, mem_read(b, HL) & 0xDF);
		EXT(0x13DA, 15)   mem_write(b, HL, mem_read(b, HL) & 0x7F);
		AT(0x13DC, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $13DD  release a ghost that has waited in the house */
void j_13dd(Board *b)
{
	switch (PC) {
		AT(0x13DD, 10)    HL = PILLS_SINCE_PAC_MOVE;
		AT(0x13E0, 13)    A = load_byte(b, DOTS_EATEN);
		AT(0x13E3,  7)    compare(b, mem_read(b, HL));
		AT(0x13E4, 10)    WZ = 0x13EE; if (F & ZERO) goto L13EE;
		AT(0x13E7, 10)    HL = 0x0000;
		AT(0x13EA, 16)    store_pair(b, GHOST_LEAVE_HOME_IDLE_LO, HL);
		AT(0x13ED, 10)    PC = WZ = pop(b); return;
	L13EE:
		AT(0x13EE, 16)    HL = load_pair(b, GHOST_LEAVE_HOME_IDLE_LO);
		AT(0x13F1,  6)    ++HL;
		AT(0x13F2, 16)    store_pair(b, GHOST_LEAVE_HOME_IDLE_LO, HL);
		EXT(0x13F5, 20)   DE = load_pair(b, GHOST_LEAVE_HOME_UNITS_LO);
		AT(0x13F9,  4)    F = logic_flags(A) | HALF;
		EXT(0x13FA, 15)   HL = wide_carry(b, DE, 1);
		AT(0x13FC,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x13FD, 10)    HL = 0x0000;
		AT(0x1400, 16)    store_pair(b, GHOST_LEAVE_HOME_IDLE_LO, HL);
		AT(0x1403, 13)    A = load_byte(b, PINK_SUBSTATE);
		AT(0x1406,  4)    F = logic_flags(A) | HALF;
		AT(0x1407, 11)    push(b, AF);
		AT(0x1408, 10)    WZ = 0x2086; if (F & ZERO) { b->cycles_left -= 7; if (!invoke(j_2086, 0x140B)) return; }
		AT(0x140B, 10)    AF = pop(b);
		AT(0x140C,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x140D, 13)    A = load_byte(b, BLUE_SUBSTATE);
		AT(0x1410,  4)    F = logic_flags(A) | HALF;
		AT(0x1411, 11)    push(b, AF);
		AT(0x1412, 10)    WZ = 0x20A9; if (F & ZERO) { b->cycles_left -= 7; if (!invoke(j_20a9, 0x1415)) return; }
		AT(0x1415, 10)    AF = pop(b);
		AT(0x1416,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1417, 13)    A = load_byte(b, ORANGE_SUBSTATE);
		AT(0x141A,  4)    F = logic_flags(A) | HALF;
		AT(0x141B, 10)    WZ = 0x20D1; if (F & ZERO) { b->cycles_left -= 7; if (!invoke(j_20d1, 0x141E)) return; }
		AT(0x141E, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2069  release the pink ghost from the house */
void j_2069(Board *b)
{
	switch (PC) {
		AT(0x2069, 13)    A = load_byte(b, PINK_SUBSTATE);
		AT(0x206C,  4)    F = logic_flags(A) | HALF;
		AT(0x206D,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x206E, 13)    A = load_byte(b, DIED_THIS_LEVEL);
		AT(0x2071,  4)    F = logic_flags(A) | HALF;
		AT(0x2072, 10)    WZ = 0x207E; if (F & ZERO) goto L207E;
		AT(0x2075, 13)    A = load_byte(b, PILLS_AFTER_DEATH);
		AT(0x2078,  7)    compare(b, 0x07);
		AT(0x207A,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x207B, 10)    WZ = 0x2086; PC = j_2086_addr; return;
	L207E:
		AT(0x207E, 10)    HL = PINK_EXIT_LIMIT;
		AT(0x2081, 13)    A = load_byte(b, PINK_EXIT_COUNTER);
		AT(0x2084,  7)    compare(b, mem_read(b, HL));
		AT(0x2085,  5)    if (F & CARRY) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		PC = j_2086_addr; return;
	default: missing_routine(b);
	}
}

/* $2086  send the pink ghost out of the house */
void j_2086(Board *b)
{
	switch (PC) {
		AT(0x2086,  7)    A = 0x02;
		AT(0x2088, 13)    store_byte(b, PINK_SUBSTATE, A);
		AT(0x208B, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $208C  release the blue ghost from the house */
void j_208c(Board *b)
{
	switch (PC) {
		AT(0x208C, 13)    A = load_byte(b, BLUE_SUBSTATE);
		AT(0x208F,  4)    F = logic_flags(A) | HALF;
		AT(0x2090,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x2091, 13)    A = load_byte(b, DIED_THIS_LEVEL);
		AT(0x2094,  4)    F = logic_flags(A) | HALF;
		AT(0x2095, 10)    WZ = 0x20A1; if (F & ZERO) goto L20A1;
		AT(0x2098, 13)    A = load_byte(b, PILLS_AFTER_DEATH);
		AT(0x209B,  7)    compare(b, 0x11);
		AT(0x209D,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x209E, 10)    WZ = 0x20A9; PC = j_20a9_addr; return;
	L20A1:
		AT(0x20A1, 10)    HL = BLUE_EXIT_LIMIT;
		AT(0x20A4, 13)    A = load_byte(b, BLUE_EXIT_COUNTER);
		AT(0x20A7,  7)    compare(b, mem_read(b, HL));
		AT(0x20A8,  5)    if (F & CARRY) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		PC = j_20a9_addr; return;
	default: missing_routine(b);
	}
}

/* $20A9  send the blue ghost out of the house */
void j_20a9(Board *b)
{
	switch (PC) {
		AT(0x20A9,  7)    A = 0x03;
		AT(0x20AB, 13)    store_byte(b, BLUE_SUBSTATE, A);
		AT(0x20AE, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $20AF  release the orange ghost, or clear the post-death counters */
void j_20af(Board *b)
{
	switch (PC) {
		AT(0x20AF, 13)    A = load_byte(b, ORANGE_SUBSTATE);
		AT(0x20B2,  4)    F = logic_flags(A) | HALF;
		AT(0x20B3,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x20B4, 13)    A = load_byte(b, DIED_THIS_LEVEL);
		AT(0x20B7,  4)    F = logic_flags(A) | HALF;
		AT(0x20B8, 10)    WZ = 0x20C9; if (F & ZERO) goto L20C9;
		AT(0x20BB, 13)    A = load_byte(b, PILLS_AFTER_DEATH);
		AT(0x20BE,  7)    compare(b, 0x20);
		AT(0x20C0,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x20C1,  4)    A = 0; F = ZERO | PV;
		AT(0x20C2, 13)    store_byte(b, DIED_THIS_LEVEL, A);
		AT(0x20C5, 13)    store_byte(b, PILLS_AFTER_DEATH, A);
		AT(0x20C8, 10)    PC = WZ = pop(b); return;
	L20C9:
		AT(0x20C9, 10)    HL = ORANGE_EXIT_LIMIT;
		AT(0x20CC, 13)    A = load_byte(b, ORANGE_EXIT_COUNTER);
		AT(0x20CF,  7)    compare(b, mem_read(b, HL));
		AT(0x20D0,  5)    if (F & CARRY) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		PC = j_20d1_addr; return;
	default: missing_routine(b);
	}
}

/* $20D1  send the orange ghost out of the house */
void j_20d1(Board *b)
{
	switch (PC) {
		AT(0x20D1,  7)    A = 0x03;
		AT(0x20D3, 13)    store_byte(b, ORANGE_SUBSTATE, A);
		AT(0x20D6, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $20D7  raise the cruise-elroy flags once enough dots are gone */
void j_20d7(Board *b)
{
	switch (PC) {
		AT(0x20D7, 13)    A = load_byte(b, ORANGE_SUBSTATE);
		AT(0x20DA,  4)    F = logic_flags(A) | HALF;
		AT(0x20DB,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x20DC, 10)    HL = DOTS_EATEN;
		AT(0x20DF, 13)    A = load_byte(b, CRUISE_ELROY_1);
		AT(0x20E2,  4)    F = logic_flags(A) | HALF;
		AT(0x20E3, 10)    WZ = 0x20F4; if (!(F & ZERO)) goto L20F4;
		AT(0x20E6,  7)    A = 0xF4;
		AT(0x20E8,  7)    A = sub8(b, A, mem_read(b, HL), 0);
		AT(0x20E9,  4)    B = A;
		AT(0x20EA, 13)    A = load_byte(b, ELROY1_PILL_THRESHOLD);
		AT(0x20ED,  4)    A = sub8(b, A, B, 0);
		AT(0x20EE,  5)    if (F & CARRY) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x20EF,  7)    A = 0x01;
		AT(0x20F1, 13)    store_byte(b, CRUISE_ELROY_1, A);
	L20F4:
		AT(0x20F4, 13)    A = load_byte(b, CRUISE_ELROY_2);
		AT(0x20F7,  4)    F = logic_flags(A) | HALF;
		AT(0x20F8,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x20F9,  7)    A = 0xF4;
		AT(0x20FB,  7)    A = sub8(b, A, mem_read(b, HL), 0);
		AT(0x20FC,  4)    B = A;
		AT(0x20FD, 13)    A = load_byte(b, ELROY2_PILL_THRESHOLD);
		AT(0x2100,  4)    A = sub8(b, A, B, 0);
		AT(0x2101,  5)    if (F & CARRY) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x2102,  7)    A = 0x01;
		AT(0x2104, 13)    store_byte(b, CRUISE_ELROY_2, A);
		AT(0x2107, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
