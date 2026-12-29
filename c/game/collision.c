#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $171D  tile collision between Pac and a ghost */
void j_171d(Board *b)
{
	switch (PC) {
		AT(0x171D,  7)    B = 0x04;
		EXT(0x171F, 20)   DE = load_pair(b, PAC_TILE_Y);
		AT(0x1723, 13)    A = load_byte(b, ORANGE_STATE);
		AT(0x1726,  4)    F = logic_flags(A) | HALF;
		AT(0x1727,  7)    if (relative_branch(b, 0x1732, !(F & ZERO))) goto L1732;
		AT(0x1729, 16)    HL = load_pair(b, ORANGE_TILE_Y2);
		AT(0x172C,  4)    F = logic_flags(A) | HALF;
		EXT(0x172D, 15)   HL = wide_carry(b, DE, 1);
		AT(0x172F, 10)    WZ = 0x1763; if (F & ZERO) { PC = j_1763_addr; return; }
	L1732:
		AT(0x1732,  4)    B = decrement(b, B);
		AT(0x1733, 13)    A = load_byte(b, BLUE_STATE);
		AT(0x1736,  4)    F = logic_flags(A) | HALF;
		AT(0x1737,  7)    if (relative_branch(b, 0x1742, !(F & ZERO))) goto L1742;
		AT(0x1739, 16)    HL = load_pair(b, BLUE_TILE_Y2);
		AT(0x173C,  4)    F = logic_flags(A) | HALF;
		EXT(0x173D, 15)   HL = wide_carry(b, DE, 1);
		AT(0x173F, 10)    WZ = 0x1763; if (F & ZERO) { PC = j_1763_addr; return; }
	L1742:
		AT(0x1742,  4)    B = decrement(b, B);
		AT(0x1743, 13)    A = load_byte(b, PINK_STATE);
		AT(0x1746,  4)    F = logic_flags(A) | HALF;
		AT(0x1747,  7)    if (relative_branch(b, 0x1752, !(F & ZERO))) goto L1752;
		AT(0x1749, 16)    HL = load_pair(b, PINK_TILE_Y2);
		AT(0x174C,  4)    F = logic_flags(A) | HALF;
		EXT(0x174D, 15)   HL = wide_carry(b, DE, 1);
		AT(0x174F, 10)    WZ = 0x1763; if (F & ZERO) { PC = j_1763_addr; return; }
	L1752:
		AT(0x1752,  4)    B = decrement(b, B);
		AT(0x1753, 13)    A = load_byte(b, RED_STATE);
		AT(0x1756,  4)    F = logic_flags(A) | HALF;
		AT(0x1757,  7)    if (relative_branch(b, 0x1762, !(F & ZERO))) goto L1762;
		AT(0x1759, 16)    HL = load_pair(b, RED_TILE_Y2);
		AT(0x175C,  4)    F = logic_flags(A) | HALF;
		EXT(0x175D, 15)   HL = wide_carry(b, DE, 1);
		AT(0x175F, 10)    WZ = 0x1763; if (F & ZERO) { PC = j_1763_addr; return; }
	L1762:
		AT(0x1762,  4)    B = decrement(b, B);
		PC = j_1763_addr; return;
	default: missing_routine(b);
	}
}

/* $1763  handle a collision with a ghost */
void j_1763(Board *b)
{
	switch (PC) {
		AT(0x1763,  4)    A = B;
		AT(0x1764, 13)    store_byte(b, GHOSTS_KILLED_PENDING, A);
		AT(0x1767, 13)    store_byte(b, PAC_DEATH_ANIM, A);
		AT(0x176A,  4)    F = logic_flags(A) | HALF;
		AT(0x176B,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x176C, 10)    HL = POWER_PILL_ACTIVE;
		AT(0x176F,  4)    E = A;
		AT(0x1770,  7)    D = 0x00;
		AT(0x1772, 11)    HL = add16(b, HL, DE);
		AT(0x1773,  7)    A = mem_read(b, HL);
		AT(0x1774,  4)    F = logic_flags(A) | HALF;
		AT(0x1775,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1776,  4)    A = 0; F = ZERO | PV;
		AT(0x1777, 13)    store_byte(b, PAC_DEATH_ANIM, A);
		AT(0x177A, 10)    HL = GHOSTS_KILLED_COUNT;
		AT(0x177D, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x177E,  7)    B = mem_read(b, HL);
		AT(0x177F,  4)    B = increment(b, B);
		AT(0x1780, 17)    if (!invoke(j_2a5a, 0x1783)) return;
		AT(0x1783, 10)    HL = CH3_E_NUM;
		EXT(0x1786, 15)   mem_write(b, HL, mem_read(b, HL) | 0x08);
		AT(0x1788, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $1789  sprite collision with an edible ghost */
void j_1789(Board *b)
{
	switch (PC) {
		AT(0x1789, 13)    A = load_byte(b, GHOSTS_KILLED_PENDING);
		AT(0x178C,  4)    F = logic_flags(A) | HALF;
		AT(0x178D,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x178E, 13)    A = load_byte(b, POWER_PILL_ACTIVE);
		AT(0x1791,  4)    F = logic_flags(A) | HALF;
		AT(0x1792,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1793,  7)    C = 0x04;
		AT(0x1795,  7)    B = 0x04;
		INDEX(0x1797, 14) IX = PAC_Y;
		AT(0x179B, 13)    A = load_byte(b, ORANGE_STATE);
		AT(0x179E,  4)    F = logic_flags(A) | HALF;
		AT(0x179F,  7)    if (relative_branch(b, 0x17B4, !(F & ZERO))) goto L17B4;
		AT(0x17A1, 13)    A = load_byte(b, ORANGE_Y);
		INDEX(0x17A4, 19) WZ = (uint16_t)(IX + 0); A = sub8(b, A, mem_read(b, WZ), 0);
		AT(0x17A7,  4)    compare(b, C);
		AT(0x17A8,  7)    if (relative_branch(b, 0x17B4, !(F & CARRY))) goto L17B4;
		AT(0x17AA, 13)    A = load_byte(b, ORANGE_X);
		INDEX(0x17AD, 19) WZ = (uint16_t)(IX + 1); A = sub8(b, A, mem_read(b, WZ), 0);
		AT(0x17B0,  4)    compare(b, C);
		AT(0x17B1, 10)    WZ = 0x1763; if (F & CARRY) { PC = j_1763_addr; return; }
	L17B4:
		AT(0x17B4,  4)    B = decrement(b, B);
		AT(0x17B5, 13)    A = load_byte(b, BLUE_STATE);
		AT(0x17B8,  4)    F = logic_flags(A) | HALF;
		AT(0x17B9,  7)    if (relative_branch(b, 0x17CE, !(F & ZERO))) goto L17CE;
		AT(0x17BB, 13)    A = load_byte(b, BLUE_Y);
		INDEX(0x17BE, 19) WZ = (uint16_t)(IX + 0); A = sub8(b, A, mem_read(b, WZ), 0);
		AT(0x17C1,  4)    compare(b, C);
		AT(0x17C2,  7)    if (relative_branch(b, 0x17CE, !(F & CARRY))) goto L17CE;
		AT(0x17C4, 13)    A = load_byte(b, BLUE_X);
		INDEX(0x17C7, 19) WZ = (uint16_t)(IX + 1); A = sub8(b, A, mem_read(b, WZ), 0);
		AT(0x17CA,  4)    compare(b, C);
		AT(0x17CB, 10)    WZ = 0x1763; if (F & CARRY) { PC = j_1763_addr; return; }
	L17CE:
		AT(0x17CE,  4)    B = decrement(b, B);
		AT(0x17CF, 13)    A = load_byte(b, PINK_STATE);
		AT(0x17D2,  4)    F = logic_flags(A) | HALF;
		AT(0x17D3,  7)    if (relative_branch(b, 0x17E8, !(F & ZERO))) goto L17E8;
		AT(0x17D5, 13)    A = load_byte(b, PINK_Y);
		INDEX(0x17D8, 19) WZ = (uint16_t)(IX + 0); A = sub8(b, A, mem_read(b, WZ), 0);
		AT(0x17DB,  4)    compare(b, C);
		AT(0x17DC,  7)    if (relative_branch(b, 0x17E8, !(F & CARRY))) goto L17E8;
		AT(0x17DE, 13)    A = load_byte(b, PINK_X);
		INDEX(0x17E1, 19) WZ = (uint16_t)(IX + 1); A = sub8(b, A, mem_read(b, WZ), 0);
		AT(0x17E4,  4)    compare(b, C);
		AT(0x17E5, 10)    WZ = 0x1763; if (F & CARRY) { PC = j_1763_addr; return; }
	L17E8:
		AT(0x17E8,  4)    B = decrement(b, B);
		AT(0x17E9, 13)    A = load_byte(b, RED_STATE);
		AT(0x17EC,  4)    F = logic_flags(A) | HALF;
		AT(0x17ED,  7)    if (relative_branch(b, 0x1802, !(F & ZERO))) goto L1802;
		AT(0x17EF, 13)    A = load_byte(b, RED_Y);
		INDEX(0x17F2, 19) WZ = (uint16_t)(IX + 0); A = sub8(b, A, mem_read(b, WZ), 0);
		AT(0x17F5,  4)    compare(b, C);
		AT(0x17F6,  7)    if (relative_branch(b, 0x1802, !(F & CARRY))) goto L1802;
		AT(0x17F8, 13)    A = load_byte(b, RED_X);
		INDEX(0x17FB, 19) WZ = (uint16_t)(IX + 1); A = sub8(b, A, mem_read(b, WZ), 0);
		AT(0x17FE,  4)    compare(b, C);
		AT(0x17FF, 10)    WZ = 0x1763; if (F & CARRY) { PC = j_1763_addr; return; }
	L1802:
		AT(0x1802,  4)    B = decrement(b, B);
		AT(0x1803, 10)    WZ = 0x1763; PC = j_1763_addr; return;
	default: missing_routine(b);
	}
}
