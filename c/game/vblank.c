#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $008D  one vertical blank */
void j_008d(Board *b)
{
	switch (PC) {
		AT(0x008D, 11)    push(b, AF);
		AT(0x008E, 13)    store_byte(b, WATCHDOG, A);
		AT(0x0091,  4)    A = 0; F = ZERO | PV;
		AT(0x0092, 13)    store_byte(b, IRQ_MASK, A);
		AT(0x0095,  4)    b->cpu.iff1 = b->cpu.iff2 = 0;
		AT(0x0096, 11)    push(b, BC);
		AT(0x0097, 11)    push(b, DE);
		AT(0x0098, 11)    push(b, HL);
		INDEX(0x0099, 15) push(b, IX);
		INDEX(0x009B, 15) push(b, IY);
		AT(0x009D, 10)    HL = CH1_FREQ0;
		AT(0x00A0, 10)    DE = VOICE_FREQUENCIES;
		AT(0x00A3, 10)    BC = 0x0010;
		do {
			EXT(0x00A6, 16)
		} while (transfer(b, 0x00A6, 1));
		AT(0x00A8, 13)    A = load_byte(b, CH1_W_NUM);
		AT(0x00AB,  4)    F = logic_flags(A) | HALF;
		AT(0x00AC, 13)    A = load_byte(b, CH1_W_SEL);
		AT(0x00AF,  7)    if (relative_branch(b, 0x00B4, !(F & ZERO))) goto L00B4;
		AT(0x00B1, 13)    A = load_byte(b, CH1_E_TABLE0);
	L00B4:
		AT(0x00B4, 13)    store_byte(b, VOICE1_WAVE, A);
		AT(0x00B7, 13)    A = load_byte(b, CH2_W_NUM);
		AT(0x00BA,  4)    F = logic_flags(A) | HALF;
		AT(0x00BB, 13)    A = load_byte(b, CH2_W_SEL);
		AT(0x00BE,  7)    if (relative_branch(b, 0x00C3, !(F & ZERO))) goto L00C3;
		AT(0x00C0, 13)    A = load_byte(b, CH2_E_TABLE0);
	L00C3:
		AT(0x00C3, 13)    store_byte(b, VOICE2_WAVE, A);
		AT(0x00C6, 13)    A = load_byte(b, CH3_W_NUM);
		AT(0x00C9,  4)    F = logic_flags(A) | HALF;
		AT(0x00CA, 13)    A = load_byte(b, CH3_W_SEL);
		AT(0x00CD,  7)    if (relative_branch(b, 0x00D2, !(F & ZERO))) goto L00D2;
		AT(0x00CF, 13)    A = load_byte(b, CH3_E_TABLE0);
	L00D2:
		AT(0x00D2, 13)    store_byte(b, VOICE3_WAVE, A);
		AT(0x00D5, 10)    HL = SPR_RED_CODE;
		AT(0x00D8, 10)    DE = SPR_POS_BASE;
		AT(0x00DB, 10)    BC = 0x001C;
		do {
			EXT(0x00DE, 16)
		} while (transfer(b, 0x00DE, 1));
		INDEX(0x00E0, 14) IX = SPR_HW_DATA;
		INDEX(0x00E4, 19) WZ = (uint16_t)(IX + 2); A = mem_read(b, WZ);
		AT(0x00E7,  4)    rotate_left(b, A >> 7);
		AT(0x00E8,  4)    rotate_left(b, A >> 7);
		INDEX(0x00E9, 19) WZ = (uint16_t)(IX + 2); mem_write(b, WZ, A);
		INDEX(0x00EC, 19) WZ = (uint16_t)(IX + 4); A = mem_read(b, WZ);
		AT(0x00EF,  4)    rotate_left(b, A >> 7);
		AT(0x00F0,  4)    rotate_left(b, A >> 7);
		INDEX(0x00F1, 19) WZ = (uint16_t)(IX + 4); mem_write(b, WZ, A);
		INDEX(0x00F4, 19) WZ = (uint16_t)(IX + 6); A = mem_read(b, WZ);
		AT(0x00F7,  4)    rotate_left(b, A >> 7);
		AT(0x00F8,  4)    rotate_left(b, A >> 7);
		INDEX(0x00F9, 19) WZ = (uint16_t)(IX + 6); mem_write(b, WZ, A);
		INDEX(0x00FC, 19) WZ = (uint16_t)(IX + 8); A = mem_read(b, WZ);
		AT(0x00FF,  4)    rotate_left(b, A >> 7);
		AT(0x0100,  4)    rotate_left(b, A >> 7);
		INDEX(0x0101, 19) WZ = (uint16_t)(IX + 8); mem_write(b, WZ, A);
		INDEX(0x0104, 19) WZ = (uint16_t)(IX + 10); A = mem_read(b, WZ);
		AT(0x0107,  4)    rotate_left(b, A >> 7);
		AT(0x0108,  4)    rotate_left(b, A >> 7);
		INDEX(0x0109, 19) WZ = (uint16_t)(IX + 10); mem_write(b, WZ, A);
		INDEX(0x010C, 19) WZ = (uint16_t)(IX + 12); A = mem_read(b, WZ);
		AT(0x010F,  4)    rotate_left(b, A >> 7);
		AT(0x0110,  4)    rotate_left(b, A >> 7);
		INDEX(0x0111, 19) WZ = (uint16_t)(IX + 12); mem_write(b, WZ, A);
		AT(0x0114, 13)    A = load_byte(b, KILLED_GHOST_ANIM);
		AT(0x0117,  7)    compare(b, 0x01);
		AT(0x0119,  7)    if (relative_branch(b, 0x0153, !(F & ZERO))) goto L0153;
		INDEX(0x011B, 14) IX = SPR_HW_DATA;
		AT(0x011F, 13)    A = load_byte(b, GHOSTS_KILLED_PENDING);
		AT(0x0122,  4)    A = add8(b, A, A, 0);
		AT(0x0123,  4)    E = A;
		AT(0x0124,  7)    D = 0x00;
		INDEX(0x0126, 15) IX = add16(b, IX, DE);
		AT(0x0128, 16)    HL = load_pair(b, 0x4C24);
		EXT(0x012B, 20)   DE = load_pair(b, 0x4C34);
		INDEX(0x012F, 19) WZ = (uint16_t)(IX + 0); A = mem_read(b, WZ);
		AT(0x0132, 13)    store_byte(b, 0x4C24, A);
		INDEX(0x0135, 19) WZ = (uint16_t)(IX + 1); A = mem_read(b, WZ);
		AT(0x0138, 13)    store_byte(b, 0x4C25, A);
		INDEX(0x013B, 19) WZ = (uint16_t)(IX + 16); A = mem_read(b, WZ);
		AT(0x013E, 13)    store_byte(b, 0x4C34, A);
		INDEX(0x0141, 19) WZ = (uint16_t)(IX + 17); A = mem_read(b, WZ);
		AT(0x0144, 13)    store_byte(b, 0x4C35, A);
		INDEX(0x0147, 19) WZ = (uint16_t)(IX + 0); mem_write(b, WZ, L);
		INDEX(0x014A, 19) WZ = (uint16_t)(IX + 1); mem_write(b, WZ, H);
		INDEX(0x014D, 19) WZ = (uint16_t)(IX + 16); mem_write(b, WZ, E);
		INDEX(0x0150, 19) WZ = (uint16_t)(IX + 17); mem_write(b, WZ, D);
	L0153:
		AT(0x0153, 13)    A = load_byte(b, POWER_PILL_ACTIVE);
		AT(0x0156,  4)    F = logic_flags(A) | HALF;
		AT(0x0157, 10)    WZ = 0x0176; if (F & ZERO) goto L0176;
		EXT(0x015A, 20)   BC = load_pair(b, SPR_POS_BASE);
		EXT(0x015E, 20)   DE = load_pair(b, SPR_CODE_BASE);
		AT(0x0162, 16)    HL = load_pair(b, 0x4C2A);
		AT(0x0165, 16)    store_pair(b, SPR_POS_BASE, HL);
		AT(0x0168, 16)    HL = load_pair(b, 0x4C3A);
		AT(0x016B, 16)    store_pair(b, SPR_CODE_BASE, HL);
		EXT(0x016E, 20)   store_pair(b, 0x4C2A, BC);
		EXT(0x0172, 20)   store_pair(b, 0x4C3A, DE);
	L0176:
		AT(0x0176, 10)    HL = SPR_POS_BASE;
		AT(0x0179, 10)    DE = 0x4FF2;
		AT(0x017C, 10)    BC = 0x000C;
		do {
			EXT(0x017F, 16)
		} while (transfer(b, 0x017F, 1));
		AT(0x0181, 10)    HL = SPR_CODE_BASE;
		AT(0x0184, 10)    DE = 0x5062;
		AT(0x0187, 10)    BC = 0x000C;
		do {
			EXT(0x018A, 16)
		} while (transfer(b, 0x018A, 1));
		AT(0x018C, 17)    if (!invoke(j_01dc, 0x018F)) return;
		AT(0x018F, 17)    if (!invoke(j_0221, 0x0192)) return;
		AT(0x0192, 17)    if (!invoke(j_03c8, 0x0195)) return;
		AT(0x0195, 13)    A = load_byte(b, GAME_MODE);
		AT(0x0198,  4)    F = logic_flags(A) | HALF;
		AT(0x0199,  7)    if (relative_branch(b, 0x01AD, F & ZERO)) goto L01AD;
		AT(0x019B, 17)    if (!invoke(j_039d, 0x019E)) return;
		AT(0x019E, 17)    if (!invoke(j_1490, 0x01A1)) return;
		AT(0x01A1, 17)    if (!invoke(j_141f, 0x01A4)) return;
		AT(0x01A4, 17)    if (!invoke(j_0267, 0x01A7)) return;
		AT(0x01A7, 17)    if (!invoke(j_02ad, 0x01AA)) return;
		AT(0x01AA, 17)    if (!invoke(j_02fd, 0x01AD)) return;
	L01AD:
		AT(0x01AD, 13)    A = load_byte(b, GAME_MODE);
		AT(0x01B0,  4)    A = decrement(b, A);
		AT(0x01B1,  7)    if (relative_branch(b, 0x01B9, !(F & ZERO))) goto L01B9;
		AT(0x01B3, 13)    store_byte(b, CH2_E_NUM, A);
		AT(0x01B6, 13)    store_byte(b, CH3_E_NUM, A);
	L01B9:
		AT(0x01B9, 17)    if (!invoke(j_2d0c, 0x01BC)) return;
		AT(0x01BC, 17)    if (!invoke(j_2cc1, 0x01BF)) return;
		INDEX(0x01BF, 14) IY = pop(b);
		INDEX(0x01C1, 14) IX = pop(b);
		AT(0x01C3, 10)    HL = pop(b);
		AT(0x01C4, 10)    DE = pop(b);
		AT(0x01C5, 10)    BC = pop(b);
		AT(0x01C6, 13)    A = load_byte(b, GAME_MODE);
		AT(0x01C9,  4)    F = logic_flags(A) | HALF;
		AT(0x01CA,  7)    if (relative_branch(b, 0x01D4, F & ZERO)) goto L01D4;
		AT(0x01CC, 13)    A = load_byte(b, IN1);
		AT(0x01CF,  7)    A &= 0x10; F = logic_flags(A) | HALF;
		AT(0x01D1, 10)    WZ = 0x0000; if (F & ZERO) { PC = j_0000_addr; return; }
	L01D4:
		AT(0x01D4,  7)    A = 0x01;
		AT(0x01D6, 13)    store_byte(b, IRQ_MASK, A);
		AT(0x01D9,  4)    b->cpu.iff1 = b->cpu.iff2 = b->ei_delay = 1;
		AT(0x01DA, 10)    AF = pop(b);
		AT(0x01DB, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
