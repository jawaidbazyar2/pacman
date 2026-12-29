#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $1B08  count pills toward the next ghost leaving home */
void j_1b08(Board *b)
{
	switch (PC) {
		AT(0x1B08, 13)    A = load_byte(b, DIED_THIS_LEVEL);
		AT(0x1B0B,  4)    F = logic_flags(A) | HALF;
		AT(0x1B0C, 10)    WZ = 0x1B14; if (F & ZERO) goto L1B14;
		AT(0x1B0F, 10)    HL = PILLS_AFTER_DEATH;
		AT(0x1B12, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1B13, 10)    PC = WZ = pop(b); return;
	L1B14:
		AT(0x1B14, 13)    A = load_byte(b, ORANGE_SUBSTATE);
		AT(0x1B17,  4)    F = logic_flags(A) | HALF;
		AT(0x1B18,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1B19, 13)    A = load_byte(b, BLUE_SUBSTATE);
		AT(0x1B1C,  4)    F = logic_flags(A) | HALF;
		AT(0x1B1D, 10)    WZ = 0x1B25; if (F & ZERO) goto L1B25;
		AT(0x1B20, 10)    HL = ORANGE_EXIT_COUNTER;
		AT(0x1B23, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1B24, 10)    PC = WZ = pop(b); return;
	L1B25:
		AT(0x1B25, 13)    A = load_byte(b, PINK_SUBSTATE);
		AT(0x1B28,  4)    F = logic_flags(A) | HALF;
		AT(0x1B29, 10)    WZ = 0x1B31; if (F & ZERO) goto L1B31;
		AT(0x1B2C, 10)    HL = BLUE_EXIT_COUNTER;
		AT(0x1B2F, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1B30, 10)    PC = WZ = pop(b); return;
	L1B31:
		AT(0x1B31, 10)    HL = PINK_EXIT_COUNTER;
		AT(0x1B34, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1B35, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1B36  move the red ghost if it is out and alive */
void j_1b36(Board *b)
{
	switch (PC) {
		AT(0x1B36, 13)    A = load_byte(b, RED_SUBSTATE);
		AT(0x1B39,  4)    F = logic_flags(A) | HALF;
		AT(0x1B3A,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1B3B, 13)    A = load_byte(b, RED_STATE);
		AT(0x1B3E,  4)    F = logic_flags(A) | HALF;
		AT(0x1B3F,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1B40, 17)    if (!invoke(j_20d7, 0x1B43)) return;
		AT(0x1B43, 16)    HL = load_pair(b, RED_TILE_Y2);
		AT(0x1B46, 10)    BC = RED_TUNNEL_SLOW;
		AT(0x1B49, 17)    if (!invoke(j_205a, 0x1B4C)) return;
		AT(0x1B4C, 13)    A = load_byte(b, RED_TUNNEL_SLOW);
		AT(0x1B4F,  4)    F = logic_flags(A) | HALF;
		AT(0x1B50, 10)    WZ = 0x1B6A; if (F & ZERO) goto L1B6A;
		AT(0x1B53, 16)    HL = load_pair(b, 0x4D60);
		AT(0x1B56, 11)    HL = add16(b, HL, HL);
		AT(0x1B57, 16)    store_pair(b, 0x4D60, HL);
		AT(0x1B5A, 16)    HL = load_pair(b, SPEED_PAT_RED_TUNNEL);
		EXT(0x1B5D, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1B5F, 16)    store_pair(b, SPEED_PAT_RED_TUNNEL, HL);
		AT(0x1B62,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1B63, 10)    HL = 0x4D60;
		AT(0x1B66, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1B67, 10)    WZ = 0x1BD8; PC = j_1bd8_addr; return;
	L1B6A:
		AT(0x1B6A, 13)    A = load_byte(b, RED_FRIGHTENED);
		AT(0x1B6D,  4)    F = logic_flags(A) | HALF;
		AT(0x1B6E, 10)    WZ = 0x1B88; if (F & ZERO) goto L1B88;
		AT(0x1B71, 16)    HL = load_pair(b, 0x4D5C);
		AT(0x1B74, 11)    HL = add16(b, HL, HL);
		AT(0x1B75, 16)    store_pair(b, 0x4D5C, HL);
		AT(0x1B78, 16)    HL = load_pair(b, SPEED_PAT_RED_BLUE);
		EXT(0x1B7B, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1B7D, 16)    store_pair(b, SPEED_PAT_RED_BLUE, HL);
		AT(0x1B80,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1B81, 10)    HL = 0x4D5C;
		AT(0x1B84, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1B85, 10)    WZ = 0x1BD8; PC = j_1bd8_addr; return;
	L1B88:
		AT(0x1B88, 13)    A = load_byte(b, CRUISE_ELROY_2);
		AT(0x1B8B,  4)    F = logic_flags(A) | HALF;
		AT(0x1B8C, 10)    WZ = 0x1BA6; if (F & ZERO) goto L1BA6;
		AT(0x1B8F, 16)    HL = load_pair(b, 0x4D50);
		AT(0x1B92, 11)    HL = add16(b, HL, HL);
		AT(0x1B93, 16)    store_pair(b, 0x4D50, HL);
		AT(0x1B96, 16)    HL = load_pair(b, SPEED_PAT_DIFF2);
		EXT(0x1B99, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1B9B, 16)    store_pair(b, SPEED_PAT_DIFF2, HL);
		AT(0x1B9E,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1B9F, 10)    HL = 0x4D50;
		AT(0x1BA2, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1BA3, 10)    WZ = 0x1BD8; PC = j_1bd8_addr; return;
	L1BA6:
		AT(0x1BA6, 13)    A = load_byte(b, CRUISE_ELROY_1);
		AT(0x1BA9,  4)    F = logic_flags(A) | HALF;
		AT(0x1BAA, 10)    WZ = 0x1BC4; if (F & ZERO) goto L1BC4;
		AT(0x1BAD, 16)    HL = load_pair(b, 0x4D54);
		AT(0x1BB0, 11)    HL = add16(b, HL, HL);
		AT(0x1BB1, 16)    store_pair(b, 0x4D54, HL);
		AT(0x1BB4, 16)    HL = load_pair(b, SPEED_PAT_DIFF1);
		EXT(0x1BB7, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1BB9, 16)    store_pair(b, SPEED_PAT_DIFF1, HL);
		AT(0x1BBC,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1BBD, 10)    HL = 0x4D54;
		AT(0x1BC0, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1BC1, 10)    WZ = 0x1BD8; PC = j_1bd8_addr; return;
	L1BC4:
		AT(0x1BC4, 16)    HL = load_pair(b, 0x4D58);
		AT(0x1BC7, 11)    HL = add16(b, HL, HL);
		AT(0x1BC8, 16)    store_pair(b, 0x4D58, HL);
		AT(0x1BCB, 16)    HL = load_pair(b, SPEED_PAT_RED_NORMAL);
		EXT(0x1BCE, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1BD0, 16)    store_pair(b, SPEED_PAT_RED_NORMAL, HL);
		AT(0x1BD3,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1BD4, 10)    HL = 0x4D58;
		AT(0x1BD7, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		PC = j_1bd8_addr; return;
	default: missing_routine(b);
	}
}

/* $1BD8  advance the red ghost one step */
void j_1bd8(Board *b)
{
	switch (PC) {
		AT(0x1BD8, 10)    HL = RED_TILE_DY;
		AT(0x1BDB,  7)    A = mem_read(b, HL);
		AT(0x1BDC,  4)    F = logic_flags(A) | HALF;
		AT(0x1BDD, 10)    WZ = 0x1BED; if (F & ZERO) goto L1BED;
		AT(0x1BE0, 13)    A = load_byte(b, RED_Y);
		AT(0x1BE3,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1BE5,  7)    compare(b, 0x04);
		AT(0x1BE7, 10)    WZ = 0x1BF7; if (F & ZERO) goto L1BF7;
		AT(0x1BEA, 10)    WZ = 0x1C36; goto L1C36;
	L1BED:
		AT(0x1BED, 13)    A = load_byte(b, RED_X);
		AT(0x1BF0,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1BF2,  7)    compare(b, 0x04);
		AT(0x1BF4, 10)    WZ = 0x1C36; if (!(F & ZERO)) goto L1C36;
	L1BF7:
		AT(0x1BF7,  7)    A = 0x01;
		AT(0x1BF9, 17)    if (!invoke(j_1ed0, 0x1BFC)) return;
		AT(0x1BFC,  7)    if (relative_branch(b, 0x1C19, F & CARRY)) goto L1C19;
		AT(0x1BFE, 13)    A = load_byte(b, RED_FRIGHTENED);
		AT(0x1C01,  4)    F = logic_flags(A) | HALF;
		AT(0x1C02, 10)    WZ = 0x1C0B; if (F & ZERO) goto L1C0B;
		AT(0x1C05, 11)    if (!invoke_inline(j_0028, 0x1C06, 2)) return; /* inline 0x0C, 0x00 */
		AT(0x1C08, 10)    WZ = 0x1C19; goto L1C19;
	L1C0B:
		AT(0x1C0B, 16)    HL = load_pair(b, RED_TILE_Y);
		AT(0x1C0E, 17)    if (!invoke(j_2052, 0x1C11)) return;
		AT(0x1C11,  7)    A = mem_read(b, HL);
		AT(0x1C12,  7)    compare(b, 0x1A);
		AT(0x1C14,  7)    if (relative_branch(b, 0x1C19, F & ZERO)) goto L1C19;
		AT(0x1C16, 11)    if (!invoke_inline(j_0028, 0x1C17, 2)) return; /* inline 0x08, 0x00 */
	L1C19:
		AT(0x1C19, 17)    if (!invoke(j_1efe, 0x1C1C)) return;
		INDEX(0x1C1C, 14) IX = RED_TILE_DY2;
		INDEX(0x1C20, 14) IY = RED_TILE_Y;
		AT(0x1C24, 17)    if (!invoke(j_2000, 0x1C27)) return;
		AT(0x1C27, 16)    store_pair(b, RED_TILE_Y, HL);
		AT(0x1C2A, 16)    HL = load_pair(b, RED_TILE_DY2);
		AT(0x1C2D, 16)    store_pair(b, RED_TILE_DY, HL);
		AT(0x1C30, 13)    A = load_byte(b, RED_DIR);
		AT(0x1C33, 13)    store_byte(b, RED_PREV_DIR, A);
	L1C36:
		INDEX(0x1C36, 14) IX = RED_TILE_DY;
		INDEX(0x1C3A, 14) IY = RED_Y;
		AT(0x1C3E, 17)    if (!invoke(j_2000, 0x1C41)) return;
		AT(0x1C41, 16)    store_pair(b, RED_Y, HL);
		AT(0x1C44, 17)    if (!invoke(j_2018, 0x1C47)) return;
		AT(0x1C47, 16)    store_pair(b, RED_TILE_Y2, HL);
		AT(0x1C4A, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1C4B  move the pink ghost when its substate is exactly 1 */
void j_1c4b(Board *b)
{
	switch (PC) {
		AT(0x1C4B, 13)    A = load_byte(b, PINK_SUBSTATE);
		AT(0x1C4E,  7)    compare(b, 0x01);
		AT(0x1C50,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1C51, 13)    A = load_byte(b, PINK_STATE);
		AT(0x1C54,  4)    F = logic_flags(A) | HALF;
		AT(0x1C55,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1C56, 16)    HL = load_pair(b, PINK_TILE_Y2);
		AT(0x1C59, 10)    BC = PINK_TUNNEL_SLOW;
		AT(0x1C5C, 17)    if (!invoke(j_205a, 0x1C5F)) return;
		AT(0x1C5F, 13)    A = load_byte(b, PINK_TUNNEL_SLOW);
		AT(0x1C62,  4)    F = logic_flags(A) | HALF;
		AT(0x1C63, 10)    WZ = 0x1C7D; if (F & ZERO) goto L1C7D;
		AT(0x1C66, 16)    HL = load_pair(b, 0x4D6C);
		AT(0x1C69, 11)    HL = add16(b, HL, HL);
		AT(0x1C6A, 16)    store_pair(b, 0x4D6C, HL);
		AT(0x1C6D, 16)    HL = load_pair(b, SPEED_PAT_PINK_TUNNEL);
		EXT(0x1C70, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1C72, 16)    store_pair(b, SPEED_PAT_PINK_TUNNEL, HL);
		AT(0x1C75,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1C76, 10)    HL = 0x4D6C;
		AT(0x1C79, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1C7A, 10)    WZ = 0x1CAF; PC = j_1caf_addr; return;
	L1C7D:
		AT(0x1C7D, 13)    A = load_byte(b, PINK_FRIGHTENED);
		AT(0x1C80,  4)    F = logic_flags(A) | HALF;
		AT(0x1C81, 10)    WZ = 0x1C9B; if (F & ZERO) goto L1C9B;
		AT(0x1C84, 16)    HL = load_pair(b, 0x4D68);
		AT(0x1C87, 11)    HL = add16(b, HL, HL);
		AT(0x1C88, 16)    store_pair(b, 0x4D68, HL);
		AT(0x1C8B, 16)    HL = load_pair(b, SPEED_PAT_PINK_BLUE);
		EXT(0x1C8E, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1C90, 16)    store_pair(b, SPEED_PAT_PINK_BLUE, HL);
		AT(0x1C93,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1C94, 10)    HL = 0x4D68;
		AT(0x1C97, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1C98, 10)    WZ = 0x1CAF; PC = j_1caf_addr; return;
	L1C9B:
		AT(0x1C9B, 16)    HL = load_pair(b, 0x4D64);
		AT(0x1C9E, 11)    HL = add16(b, HL, HL);
		AT(0x1C9F, 16)    store_pair(b, 0x4D64, HL);
		AT(0x1CA2, 16)    HL = load_pair(b, SPEED_PAT_PINK_NORMAL);
		EXT(0x1CA5, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1CA7, 16)    store_pair(b, SPEED_PAT_PINK_NORMAL, HL);
		AT(0x1CAA,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1CAB, 10)    HL = 0x4D64;
		AT(0x1CAE, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		PC = j_1caf_addr; return;
	default: missing_routine(b);
	}
}

/* $1CAF  advance the pink ghost one step */
void j_1caf(Board *b)
{
	switch (PC) {
		AT(0x1CAF, 10)    HL = PINK_TILE_DY;
		AT(0x1CB2,  7)    A = mem_read(b, HL);
		AT(0x1CB3,  4)    F = logic_flags(A) | HALF;
		AT(0x1CB4, 10)    WZ = 0x1CC4; if (F & ZERO) goto L1CC4;
		AT(0x1CB7, 13)    A = load_byte(b, PINK_Y);
		AT(0x1CBA,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1CBC,  7)    compare(b, 0x04);
		AT(0x1CBE, 10)    WZ = 0x1CCE; if (F & ZERO) goto L1CCE;
		AT(0x1CC1, 10)    WZ = 0x1D0D; goto L1D0D;
	L1CC4:
		AT(0x1CC4, 13)    A = load_byte(b, PINK_X);
		AT(0x1CC7,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1CC9,  7)    compare(b, 0x04);
		AT(0x1CCB, 10)    WZ = 0x1D0D; if (!(F & ZERO)) goto L1D0D;
	L1CCE:
		AT(0x1CCE,  7)    A = 0x02;
		AT(0x1CD0, 17)    if (!invoke(j_1ed0, 0x1CD3)) return;
		AT(0x1CD3,  7)    if (relative_branch(b, 0x1CF0, F & CARRY)) goto L1CF0;
		AT(0x1CD5, 13)    A = load_byte(b, PINK_FRIGHTENED);
		AT(0x1CD8,  4)    F = logic_flags(A) | HALF;
		AT(0x1CD9, 10)    WZ = 0x1CE2; if (F & ZERO) goto L1CE2;
		AT(0x1CDC, 11)    if (!invoke_inline(j_0028, 0x1CDD, 2)) return; /* inline 0x0D, 0x00 */
		AT(0x1CDF, 10)    WZ = 0x1CF0; goto L1CF0;
	L1CE2:
		AT(0x1CE2, 16)    HL = load_pair(b, PINK_TILE_Y);
		AT(0x1CE5, 17)    if (!invoke(j_2052, 0x1CE8)) return;
		AT(0x1CE8,  7)    A = mem_read(b, HL);
		AT(0x1CE9,  7)    compare(b, 0x1A);
		AT(0x1CEB,  7)    if (relative_branch(b, 0x1CF0, F & ZERO)) goto L1CF0;
		AT(0x1CED, 11)    if (!invoke_inline(j_0028, 0x1CEE, 2)) return; /* inline 0x09, 0x00 */
	L1CF0:
		AT(0x1CF0, 17)    if (!invoke(j_1f25, 0x1CF3)) return;
		INDEX(0x1CF3, 14) IX = PINK_TILE_DY2;
		INDEX(0x1CF7, 14) IY = PINK_TILE_Y;
		AT(0x1CFB, 17)    if (!invoke(j_2000, 0x1CFE)) return;
		AT(0x1CFE, 16)    store_pair(b, PINK_TILE_Y, HL);
		AT(0x1D01, 16)    HL = load_pair(b, PINK_TILE_DY2);
		AT(0x1D04, 16)    store_pair(b, PINK_TILE_DY, HL);
		AT(0x1D07, 13)    A = load_byte(b, PINK_DIR);
		AT(0x1D0A, 13)    store_byte(b, PINK_PREV_DIR, A);
	L1D0D:
		INDEX(0x1D0D, 14) IX = PINK_TILE_DY;
		INDEX(0x1D11, 14) IY = PINK_Y;
		AT(0x1D15, 17)    if (!invoke(j_2000, 0x1D18)) return;
		AT(0x1D18, 16)    store_pair(b, PINK_Y, HL);
		AT(0x1D1B, 17)    if (!invoke(j_2018, 0x1D1E)) return;
		AT(0x1D1E, 16)    store_pair(b, PINK_TILE_Y2, HL);
		AT(0x1D21, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1D22  move the blue ghost when its substate is exactly 1 */
void j_1d22(Board *b)
{
	switch (PC) {
		AT(0x1D22, 13)    A = load_byte(b, BLUE_SUBSTATE);
		AT(0x1D25,  7)    compare(b, 0x01);
		AT(0x1D27,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1D28, 13)    A = load_byte(b, BLUE_STATE);
		AT(0x1D2B,  4)    F = logic_flags(A) | HALF;
		AT(0x1D2C,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1D2D, 16)    HL = load_pair(b, BLUE_TILE_Y2);
		AT(0x1D30, 10)    BC = BLUE_TUNNEL_SLOW;
		AT(0x1D33, 17)    if (!invoke(j_205a, 0x1D36)) return;
		AT(0x1D36, 13)    A = load_byte(b, BLUE_TUNNEL_SLOW);
		AT(0x1D39,  4)    F = logic_flags(A) | HALF;
		AT(0x1D3A, 10)    WZ = 0x1D54; if (F & ZERO) goto L1D54;
		AT(0x1D3D, 16)    HL = load_pair(b, 0x4D78);
		AT(0x1D40, 11)    HL = add16(b, HL, HL);
		AT(0x1D41, 16)    store_pair(b, 0x4D78, HL);
		AT(0x1D44, 16)    HL = load_pair(b, SPEED_PAT_BLUE_TUNNEL);
		EXT(0x1D47, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1D49, 16)    store_pair(b, SPEED_PAT_BLUE_TUNNEL, HL);
		AT(0x1D4C,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1D4D, 10)    HL = 0x4D78;
		AT(0x1D50, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1D51, 10)    WZ = 0x1D86; PC = j_1d86_addr; return;
	L1D54:
		AT(0x1D54, 13)    A = load_byte(b, BLUE_FRIGHTENED);
		AT(0x1D57,  4)    F = logic_flags(A) | HALF;
		AT(0x1D58, 10)    WZ = 0x1D72; if (F & ZERO) goto L1D72;
		AT(0x1D5B, 16)    HL = load_pair(b, 0x4D74);
		AT(0x1D5E, 11)    HL = add16(b, HL, HL);
		AT(0x1D5F, 16)    store_pair(b, 0x4D74, HL);
		AT(0x1D62, 16)    HL = load_pair(b, SPEED_PAT_BLUE_BLUE);
		EXT(0x1D65, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1D67, 16)    store_pair(b, SPEED_PAT_BLUE_BLUE, HL);
		AT(0x1D6A,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1D6B, 10)    HL = 0x4D74;
		AT(0x1D6E, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1D6F, 10)    WZ = 0x1D86; PC = j_1d86_addr; return;
	L1D72:
		AT(0x1D72, 16)    HL = load_pair(b, 0x4D70);
		AT(0x1D75, 11)    HL = add16(b, HL, HL);
		AT(0x1D76, 16)    store_pair(b, 0x4D70, HL);
		AT(0x1D79, 16)    HL = load_pair(b, SPEED_PAT_BLUE_NORMAL);
		EXT(0x1D7C, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1D7E, 16)    store_pair(b, SPEED_PAT_BLUE_NORMAL, HL);
		AT(0x1D81,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1D82, 10)    HL = 0x4D70;
		AT(0x1D85, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		PC = j_1d86_addr; return;
	default: missing_routine(b);
	}
}

/* $1D86  advance the blue ghost one step */
void j_1d86(Board *b)
{
	switch (PC) {
		AT(0x1D86, 10)    HL = BLUE_TILE_DY;
		AT(0x1D89,  7)    A = mem_read(b, HL);
		AT(0x1D8A,  4)    F = logic_flags(A) | HALF;
		AT(0x1D8B, 10)    WZ = 0x1D9B; if (F & ZERO) goto L1D9B;
		AT(0x1D8E, 13)    A = load_byte(b, BLUE_Y);
		AT(0x1D91,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1D93,  7)    compare(b, 0x04);
		AT(0x1D95, 10)    WZ = 0x1DA5; if (F & ZERO) goto L1DA5;
		AT(0x1D98, 10)    WZ = 0x1DE4; goto L1DE4;
	L1D9B:
		AT(0x1D9B, 13)    A = load_byte(b, BLUE_X);
		AT(0x1D9E,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1DA0,  7)    compare(b, 0x04);
		AT(0x1DA2, 10)    WZ = 0x1DE4; if (!(F & ZERO)) goto L1DE4;
	L1DA5:
		AT(0x1DA5,  7)    A = 0x03;
		AT(0x1DA7, 17)    if (!invoke(j_1ed0, 0x1DAA)) return;
		AT(0x1DAA,  7)    if (relative_branch(b, 0x1DC7, F & CARRY)) goto L1DC7;
		AT(0x1DAC, 13)    A = load_byte(b, BLUE_FRIGHTENED);
		AT(0x1DAF,  4)    F = logic_flags(A) | HALF;
		AT(0x1DB0, 10)    WZ = 0x1DB9; if (F & ZERO) goto L1DB9;
		AT(0x1DB3, 11)    if (!invoke_inline(j_0028, 0x1DB4, 2)) return; /* inline 0x0E, 0x00 */
		AT(0x1DB6, 10)    WZ = 0x1DC7; goto L1DC7;
	L1DB9:
		AT(0x1DB9, 16)    HL = load_pair(b, BLUE_TILE_Y);
		AT(0x1DBC, 17)    if (!invoke(j_2052, 0x1DBF)) return;
		AT(0x1DBF,  7)    A = mem_read(b, HL);
		AT(0x1DC0,  7)    compare(b, 0x1A);
		AT(0x1DC2,  7)    if (relative_branch(b, 0x1DC7, F & ZERO)) goto L1DC7;
		AT(0x1DC4, 11)    if (!invoke_inline(j_0028, 0x1DC5, 2)) return; /* inline 0x0A, 0x00 */
	L1DC7:
		AT(0x1DC7, 17)    if (!invoke(j_1f4c, 0x1DCA)) return;
		INDEX(0x1DCA, 14) IX = BLUE_TILE_DY2;
		INDEX(0x1DCE, 14) IY = BLUE_TILE_Y;
		AT(0x1DD2, 17)    if (!invoke(j_2000, 0x1DD5)) return;
		AT(0x1DD5, 16)    store_pair(b, BLUE_TILE_Y, HL);
		AT(0x1DD8, 16)    HL = load_pair(b, BLUE_TILE_DY2);
		AT(0x1DDB, 16)    store_pair(b, BLUE_TILE_DY, HL);
		AT(0x1DDE, 13)    A = load_byte(b, BLUE_DIR);
		AT(0x1DE1, 13)    store_byte(b, BLUE_PREV_DIR, A);
	L1DE4:
		INDEX(0x1DE4, 14) IX = BLUE_TILE_DY;
		INDEX(0x1DE8, 14) IY = BLUE_Y;
		AT(0x1DEC, 17)    if (!invoke(j_2000, 0x1DEF)) return;
		AT(0x1DEF, 16)    store_pair(b, BLUE_Y, HL);
		AT(0x1DF2, 17)    if (!invoke(j_2018, 0x1DF5)) return;
		AT(0x1DF5, 16)    store_pair(b, BLUE_TILE_Y2, HL);
		AT(0x1DF8, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1DF9  move the orange ghost when its substate is exactly 1 */
void j_1df9(Board *b)
{
	switch (PC) {
		AT(0x1DF9, 13)    A = load_byte(b, ORANGE_SUBSTATE);
		AT(0x1DFC,  7)    compare(b, 0x01);
		AT(0x1DFE,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1DFF, 13)    A = load_byte(b, ORANGE_STATE);
		AT(0x1E02,  4)    F = logic_flags(A) | HALF;
		AT(0x1E03,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1E04, 16)    HL = load_pair(b, ORANGE_TILE_Y2);
		AT(0x1E07, 10)    BC = ORANGE_TUNNEL_SLOW;
		AT(0x1E0A, 17)    if (!invoke(j_205a, 0x1E0D)) return;
		AT(0x1E0D, 13)    A = load_byte(b, ORANGE_TUNNEL_SLOW);
		AT(0x1E10,  4)    F = logic_flags(A) | HALF;
		AT(0x1E11, 10)    WZ = 0x1E2B; if (F & ZERO) goto L1E2B;
		AT(0x1E14, 16)    HL = load_pair(b, 0x4D84);
		AT(0x1E17, 11)    HL = add16(b, HL, HL);
		AT(0x1E18, 16)    store_pair(b, 0x4D84, HL);
		AT(0x1E1B, 16)    HL = load_pair(b, SPEED_PAT_ORANGE_TUNNEL);
		EXT(0x1E1E, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1E20, 16)    store_pair(b, SPEED_PAT_ORANGE_TUNNEL, HL);
		AT(0x1E23,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1E24, 10)    HL = 0x4D84;
		AT(0x1E27, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1E28, 10)    WZ = 0x1E5D; PC = j_1e5d_addr; return;
	L1E2B:
		AT(0x1E2B, 13)    A = load_byte(b, ORANGE_FRIGHTENED);
		AT(0x1E2E,  4)    F = logic_flags(A) | HALF;
		AT(0x1E2F, 10)    WZ = 0x1E49; if (F & ZERO) goto L1E49;
		AT(0x1E32, 16)    HL = load_pair(b, 0x4D80);
		AT(0x1E35, 11)    HL = add16(b, HL, HL);
		AT(0x1E36, 16)    store_pair(b, 0x4D80, HL);
		AT(0x1E39, 16)    HL = load_pair(b, SPEED_PAT_ORANGE_BLUE);
		EXT(0x1E3C, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1E3E, 16)    store_pair(b, SPEED_PAT_ORANGE_BLUE, HL);
		AT(0x1E41,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1E42, 10)    HL = 0x4D80;
		AT(0x1E45, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x1E46, 10)    WZ = 0x1E5D; PC = j_1e5d_addr; return;
	L1E49:
		AT(0x1E49, 16)    HL = load_pair(b, 0x4D7C);
		AT(0x1E4C, 11)    HL = add16(b, HL, HL);
		AT(0x1E4D, 16)    store_pair(b, 0x4D7C, HL);
		AT(0x1E50, 16)    HL = load_pair(b, SPEED_PAT_ORANGE_NORMAL);
		EXT(0x1E53, 15)   HL = wide_carry(b, HL, 0);
		AT(0x1E55, 16)    store_pair(b, SPEED_PAT_ORANGE_NORMAL, HL);
		AT(0x1E58,  5)    if (!(F & CARRY)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1E59, 10)    HL = 0x4D7C;
		AT(0x1E5C, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		PC = j_1e5d_addr; return;
	default: missing_routine(b);
	}
}

/* $1E5D  advance the orange ghost one step */
void j_1e5d(Board *b)
{
	switch (PC) {
		AT(0x1E5D, 10)    HL = ORANGE_TILE_DY;
		AT(0x1E60,  7)    A = mem_read(b, HL);
		AT(0x1E61,  4)    F = logic_flags(A) | HALF;
		AT(0x1E62, 10)    WZ = 0x1E72; if (F & ZERO) goto L1E72;
		AT(0x1E65, 13)    A = load_byte(b, ORANGE_Y);
		AT(0x1E68,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1E6A,  7)    compare(b, 0x04);
		AT(0x1E6C, 10)    WZ = 0x1E7C; if (F & ZERO) goto L1E7C;
		AT(0x1E6F, 10)    WZ = 0x1EBB; goto L1EBB;
	L1E72:
		AT(0x1E72, 13)    A = load_byte(b, ORANGE_X);
		AT(0x1E75,  7)    A &= 0x07; F = logic_flags(A) | HALF;
		AT(0x1E77,  7)    compare(b, 0x04);
		AT(0x1E79, 10)    WZ = 0x1EBB; if (!(F & ZERO)) goto L1EBB;
	L1E7C:
		AT(0x1E7C,  7)    A = 0x04;
		AT(0x1E7E, 17)    if (!invoke(j_1ed0, 0x1E81)) return;
		AT(0x1E81,  7)    if (relative_branch(b, 0x1E9E, F & CARRY)) goto L1E9E;
		AT(0x1E83, 13)    A = load_byte(b, ORANGE_FRIGHTENED);
		AT(0x1E86,  4)    F = logic_flags(A) | HALF;
		AT(0x1E87, 10)    WZ = 0x1E90; if (F & ZERO) goto L1E90;
		AT(0x1E8A, 11)    if (!invoke_inline(j_0028, 0x1E8B, 2)) return; /* inline 0x0F, 0x00 */
		AT(0x1E8D, 10)    WZ = 0x1E9E; goto L1E9E;
	L1E90:
		AT(0x1E90, 16)    HL = load_pair(b, ORANGE_TILE_Y);
		AT(0x1E93, 17)    if (!invoke(j_2052, 0x1E96)) return;
		AT(0x1E96,  7)    A = mem_read(b, HL);
		AT(0x1E97,  7)    compare(b, 0x1A);
		AT(0x1E99,  7)    if (relative_branch(b, 0x1E9E, F & ZERO)) goto L1E9E;
		AT(0x1E9B, 11)    if (!invoke_inline(j_0028, 0x1E9C, 2)) return; /* inline 0x0B, 0x00 */
	L1E9E:
		AT(0x1E9E, 17)    if (!invoke(j_1f73, 0x1EA1)) return;
		INDEX(0x1EA1, 14) IX = ORANGE_TILE_DY2;
		INDEX(0x1EA5, 14) IY = ORANGE_TILE_Y;
		AT(0x1EA9, 17)    if (!invoke(j_2000, 0x1EAC)) return;
		AT(0x1EAC, 16)    store_pair(b, ORANGE_TILE_Y, HL);
		AT(0x1EAF, 16)    HL = load_pair(b, ORANGE_TILE_DY2);
		AT(0x1EB2, 16)    store_pair(b, ORANGE_TILE_DY, HL);
		AT(0x1EB5, 13)    A = load_byte(b, ORANGE_DIR);
		AT(0x1EB8, 13)    store_byte(b, ORANGE_PREV_DIR, A);
	L1EBB:
		INDEX(0x1EBB, 14) IX = ORANGE_TILE_DY;
		INDEX(0x1EBF, 14) IY = ORANGE_Y;
		AT(0x1EC3, 17)    if (!invoke(j_2000, 0x1EC6)) return;
		AT(0x1EC6, 16)    store_pair(b, ORANGE_Y, HL);
		AT(0x1EC9, 17)    if (!invoke(j_2018, 0x1ECC)) return;
		AT(0x1ECC, 16)    store_pair(b, ORANGE_TILE_Y2, HL);
		AT(0x1ECF, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1ED0  wrap a tile X through the side tunnel */
void j_1ed0(Board *b)
{
	switch (PC) {
		AT(0x1ED0,  4)    A = add8(b, A, A, 0);
		AT(0x1ED1,  4)    C = A;
		AT(0x1ED2,  7)    B = 0x00;
		AT(0x1ED4, 10)    HL = PAC_X;
		AT(0x1ED7, 11)    HL = add16(b, HL, BC);
		AT(0x1ED8,  7)    A = mem_read(b, HL);
		AT(0x1ED9,  7)    compare(b, 0x1D);
		AT(0x1EDB, 10)    WZ = 0x1EE3; if (!(F & ZERO)) goto L1EE3;
		AT(0x1EDE, 10)    mem_write(b, HL, 0x3D);
		AT(0x1EE0, 10)    WZ = 0x1EFC; goto L1EFC;
	L1EE3:
		AT(0x1EE3,  7)    compare(b, 0x3E);
		AT(0x1EE5, 10)    WZ = 0x1EED; if (!(F & ZERO)) goto L1EED;
		AT(0x1EE8, 10)    mem_write(b, HL, 0x1E);
		AT(0x1EEA, 10)    WZ = 0x1EFC; goto L1EFC;
	L1EED:
		AT(0x1EED,  7)    B = 0x21;
		AT(0x1EEF,  4)    A = sub8(b, A, B, 0);
		AT(0x1EF0, 10)    WZ = 0x1EFC; if (F & CARRY) goto L1EFC;
		AT(0x1EF3,  7)    A = mem_read(b, HL);
		AT(0x1EF4,  7)    B = 0x3B;
		AT(0x1EF6,  4)    A = sub8(b, A, B, 0);
		AT(0x1EF7, 10)    WZ = 0x1EFC; if (!(F & CARRY)) goto L1EFC;
		AT(0x1EFA,  4)    F = logic_flags(A) | HALF;
		AT(0x1EFB, 10)    PC = WZ = pop(b); return;
	L1EFC:
		AT(0x1EFC,  4)    F = (F & 0xC4) | (A & XY) | CARRY;
		AT(0x1EFD, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1EFE  reverse red when its reverse flag is set */
void j_1efe(Board *b)
{
	switch (PC) {
		AT(0x1EFE, 13)    A = load_byte(b, RED_REVERSE_FLAG);
		AT(0x1F01,  4)    F = logic_flags(A) | HALF;
		AT(0x1F02,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1F03,  4)    A = 0; F = ZERO | PV;
		AT(0x1F04, 13)    store_byte(b, RED_REVERSE_FLAG, A);
		AT(0x1F07, 10)    HL = 0x32FF;
		AT(0x1F0A, 13)    A = load_byte(b, RED_PREV_DIR);
		AT(0x1F0D,  7)    A ^= 0x02; F = logic_flags(A);
		AT(0x1F0F, 13)    store_byte(b, RED_DIR, A);
		AT(0x1F12,  4)    B = A;
		AT(0x1F13, 11)    if (!invoke(j_0018, 0x1F14)) return;
		AT(0x1F14, 16)    store_pair(b, RED_TILE_DY2, HL);
		AT(0x1F17, 13)    A = load_byte(b, GAME_MODE_SUB1);
		AT(0x1F1A,  7)    compare(b, 0x22);
		AT(0x1F1C,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1F1D, 16)    store_pair(b, RED_TILE_DY, HL);
		AT(0x1F20,  4)    A = B;
		AT(0x1F21, 13)    store_byte(b, RED_PREV_DIR, A);
		AT(0x1F24, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1F25  reverse pink when its reverse flag is set */
void j_1f25(Board *b)
{
	switch (PC) {
		AT(0x1F25, 13)    A = load_byte(b, PINK_REVERSE_FLAG);
		AT(0x1F28,  4)    F = logic_flags(A) | HALF;
		AT(0x1F29,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1F2A,  4)    A = 0; F = ZERO | PV;
		AT(0x1F2B, 13)    store_byte(b, PINK_REVERSE_FLAG, A);
		PC = j_1f2e_addr; return;
	default: missing_routine(b);
	}
}

/* $1F2E  reverse the pink ghost */
void j_1f2e(Board *b)
{
	switch (PC) {
		AT(0x1F2E, 10)    HL = 0x32FF;
		AT(0x1F31, 13)    A = load_byte(b, PINK_PREV_DIR);
		AT(0x1F34,  7)    A ^= 0x02; F = logic_flags(A);
		AT(0x1F36, 13)    store_byte(b, PINK_DIR, A);
		AT(0x1F39,  4)    B = A;
		AT(0x1F3A, 11)    if (!invoke(j_0018, 0x1F3B)) return;
		AT(0x1F3B, 16)    store_pair(b, PINK_TILE_DY2, HL);
		AT(0x1F3E, 13)    A = load_byte(b, GAME_MODE_SUB1);
		AT(0x1F41,  7)    compare(b, 0x22);
		AT(0x1F43,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1F44, 16)    store_pair(b, PINK_TILE_DY, HL);
		AT(0x1F47,  4)    A = B;
		AT(0x1F48, 13)    store_byte(b, PINK_PREV_DIR, A);
		AT(0x1F4B, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1F4C  reverse blue when its reverse flag is set */
void j_1f4c(Board *b)
{
	switch (PC) {
		AT(0x1F4C, 13)    A = load_byte(b, BLUE_REVERSE_FLAG);
		AT(0x1F4F,  4)    F = logic_flags(A) | HALF;
		AT(0x1F50,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1F51,  4)    A = 0; F = ZERO | PV;
		AT(0x1F52, 13)    store_byte(b, BLUE_REVERSE_FLAG, A);
		PC = j_1f55_addr; return;
	default: missing_routine(b);
	}
}

/* $1F55  reverse the blue ghost */
void j_1f55(Board *b)
{
	switch (PC) {
		AT(0x1F55, 10)    HL = 0x32FF;
		AT(0x1F58, 13)    A = load_byte(b, BLUE_PREV_DIR);
		AT(0x1F5B,  7)    A ^= 0x02; F = logic_flags(A);
		AT(0x1F5D, 13)    store_byte(b, BLUE_DIR, A);
		AT(0x1F60,  4)    B = A;
		AT(0x1F61, 11)    if (!invoke(j_0018, 0x1F62)) return;
		AT(0x1F62, 16)    store_pair(b, BLUE_TILE_DY2, HL);
		AT(0x1F65, 13)    A = load_byte(b, GAME_MODE_SUB1);
		AT(0x1F68,  7)    compare(b, 0x22);
		AT(0x1F6A,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1F6B, 16)    store_pair(b, BLUE_TILE_DY, HL);
		AT(0x1F6E,  4)    A = B;
		AT(0x1F6F, 13)    store_byte(b, BLUE_PREV_DIR, A);
		AT(0x1F72, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1F73  reverse orange when its reverse flag is set */
void j_1f73(Board *b)
{
	switch (PC) {
		AT(0x1F73, 13)    A = load_byte(b, ORANGE_REVERSE_FLAG);
		AT(0x1F76,  4)    F = logic_flags(A) | HALF;
		AT(0x1F77,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1F78,  4)    A = 0; F = ZERO | PV;
		AT(0x1F79, 13)    store_byte(b, ORANGE_REVERSE_FLAG, A);
		PC = j_1f7c_addr; return;
	default: missing_routine(b);
	}
}

/* $1F7C  reverse the orange ghost */
void j_1f7c(Board *b)
{
	switch (PC) {
		AT(0x1F7C, 10)    HL = 0x32FF;
		AT(0x1F7F, 13)    A = load_byte(b, ORANGE_PREV_DIR);
		AT(0x1F82,  7)    A ^= 0x02; F = logic_flags(A);
		AT(0x1F84, 13)    store_byte(b, ORANGE_DIR, A);
		AT(0x1F87,  4)    B = A;
		AT(0x1F88, 11)    if (!invoke(j_0018, 0x1F89)) return;
		AT(0x1F89, 16)    store_pair(b, ORANGE_TILE_DY2, HL);
		AT(0x1F8C, 13)    A = load_byte(b, GAME_MODE_SUB1);
		AT(0x1F8F,  7)    compare(b, 0x22);
		AT(0x1F91,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1F92, 16)    store_pair(b, ORANGE_TILE_DY, HL);
		AT(0x1F95,  4)    A = B;
		AT(0x1F96, 13)    store_byte(b, ORANGE_PREV_DIR, A);
		AT(0x1F99, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
