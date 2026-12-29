#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $2C5E  draw or erase one message from the text table */
void j_2c5e(Board *b)
{
	switch (PC) {
		AT(0x2C5E, 10)    HL = MESSAGE_TABLE;
		AT(0x2C61, 11)    if (!invoke(j_0018, 0x2C62)) return;
		AT(0x2C62,  7)    E = mem_read(b, HL);
		AT(0x2C63,  6)    ++HL;
		AT(0x2C64,  7)    D = mem_read(b, HL);
		INDEX(0x2C65, 14) IX = COLOR_RAM;
		INDEX(0x2C69, 15) IX = add16(b, IX, DE);
		INDEX(0x2C6B, 15) push(b, IX);
		AT(0x2C6D, 10)    DE = 0xFC00;
		INDEX(0x2C70, 15) IX = add16(b, IX, DE);
		AT(0x2C72, 10)    DE = 0xFFFF;
		EXT(0x2C75, 12)   test_bit(b, mem_read(b, HL), 0x80, (uint8_t)(WZ >> 8));
		AT(0x2C77,  7)    if (relative_branch(b, 0x2C7C, !(F & ZERO))) goto L2C7C;
		AT(0x2C79, 10)    DE = 0xFFE0;
	L2C7C:
		AT(0x2C7C,  6)    ++HL;
		AT(0x2C7D,  4)    A = B;
		AT(0x2C7E, 10)    BC = 0x0000;
		AT(0x2C81,  4)    A = add8(b, A, A, 0);
		AT(0x2C82,  7)    if (relative_branch(b, 0x2CAC, F & CARRY)) goto L2CAC;
	L2C84:
		AT(0x2C84,  7)    A = mem_read(b, HL);
		AT(0x2C85,  7)    compare(b, 0x2F);
		AT(0x2C87,  7)    if (relative_branch(b, 0x2C92, F & ZERO)) goto L2C92;
		INDEX(0x2C89, 19) WZ = (uint16_t)(IX + 0); mem_write(b, WZ, A);
		AT(0x2C8C,  6)    ++HL;
		INDEX(0x2C8D, 15) IX = add16(b, IX, DE);
		AT(0x2C8F,  4)    B = increment(b, B);
		AT(0x2C90, 12)    WZ = 0x2C84; goto L2C84;
	L2C92:
		AT(0x2C92,  6)    ++HL;
	L2C93:
		INDEX(0x2C93, 14) IX = pop(b);
		AT(0x2C95,  7)    A = mem_read(b, HL);
		AT(0x2C96,  4)    F = logic_flags(A) | HALF;
		AT(0x2C97, 10)    WZ = 0x2CA4; if (F & SIGN) goto L2CA4;
		do {
			AT(0x2C9A,  7)    A = mem_read(b, HL);
			INDEX(0x2C9B, 19) WZ = (uint16_t)(IX + 0); mem_write(b, WZ, A);
			AT(0x2C9E,  6)    ++HL;
			INDEX(0x2C9F, 15) IX = add16(b, IX, DE);
			AT(0x2CA1,  8)    relative_branch(b, 0x2C9A, --B);
		} while (B);
		AT(0x2CA3, 10)    PC = WZ = pop(b); return;
		do {
		L2CA4:
			INDEX(0x2CA4, 19) WZ = (uint16_t)(IX + 0); mem_write(b, WZ, A);
			INDEX(0x2CA7, 15) IX = add16(b, IX, DE);
			AT(0x2CA9,  8)    relative_branch(b, 0x2CA4, --B);
		} while (B);
		AT(0x2CAB, 10)    PC = WZ = pop(b); return;
	L2CAC:
		AT(0x2CAC,  7)    A = mem_read(b, HL);
		AT(0x2CAD,  7)    compare(b, 0x2F);
		AT(0x2CAF,  7)    if (relative_branch(b, 0x2CBB, F & ZERO)) goto L2CBB;
		INDEX(0x2CB1, 19) WZ = (uint16_t)(IX + 0); mem_write(b, WZ, 0x40);
		AT(0x2CB5,  6)    ++HL;
		INDEX(0x2CB6, 15) IX = add16(b, IX, DE);
		AT(0x2CB8,  4)    B = increment(b, B);
		AT(0x2CB9, 12)    WZ = 0x2CAC; goto L2CAC;
	L2CBB:
		AT(0x2CBB,  6)    ++HL;
		AT(0x2CBC,  4)    B = increment(b, B);
		do {
			EXT(0x2CBD, 16)
		} while (search_byte(b, 0x2CBD));
		AT(0x2CBF, 12)    WZ = 0x2C93; goto L2C93;
	default: missing_routine(b);
	}
}
