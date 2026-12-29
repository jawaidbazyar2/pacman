#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $2B4A  draw the remaining lives */
void j_2b4a(Board *b)
{
	switch (PC) {
		AT(0x2B4A, 10)    HL = 0x401A;
		AT(0x2B4D,  7)    C = 0x05;
		AT(0x2B4F,  4)    A = B;
		AT(0x2B50,  4)    F = logic_flags(A) | HALF;
		AT(0x2B51,  7)    if (relative_branch(b, 0x2B61, F & ZERO)) goto L2B61;
		AT(0x2B53,  7)    compare(b, 0x06);
		AT(0x2B55,  7)    if (relative_branch(b, 0x2B61, !(F & CARRY))) goto L2B61;
		do {
			AT(0x2B57,  7)    A = 0x20;
			AT(0x2B59, 17)    if (!invoke(j_2b8f, 0x2B5C)) return;
			AT(0x2B5C,  6)    --HL;
			AT(0x2B5D,  6)    --HL;
			AT(0x2B5E,  4)    C = decrement(b, C);
			AT(0x2B5F,  8)    relative_branch(b, 0x2B57, --B);
		} while (B);
	L2B61:
		AT(0x2B61,  4)    C = decrement(b, C);
		AT(0x2B62,  5)    if (F & SIGN) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x2B63, 17)    if (!invoke(j_2b7e, 0x2B66)) return;
		AT(0x2B66,  6)    --HL;
		AT(0x2B67,  6)    --HL;
		AT(0x2B68, 12)    WZ = 0x2B61; goto L2B61;
	default: missing_routine(b);
	}
}

/* $2B6A  color the bottom rows and draw the extra lives */
void j_2b6a(Board *b)
{
	switch (PC) {
		AT(0x2B6A, 13)    A = load_byte(b, GAME_MODE);
		AT(0x2B6D,  7)    compare(b, 0x01);
		AT(0x2B6F,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x2B70, 17)    if (!invoke_inline(j_2bcd, 0x2B73, 5)) return; /* inline 0x12, 0x44, 0x09, 0x0A, 0x02 */
		AT(0x2B78, 10)    HL = LIVES_DISPLAYED;
		AT(0x2B7B,  7)    B = mem_read(b, HL);
		AT(0x2B7C, 12)    WZ = 0x2B4A; PC = j_2b4a_addr; return;
	default: missing_routine(b);
	}
}

/* $2B7E  paint a 2x2 block with the blank tile */
void j_2b7e(Board *b)
{
	switch (PC) {
		AT(0x2B7E,  7)    A = 0x40;
		PC = j_2b80_addr; return;
	default: missing_routine(b);
	}
}

/* $2B80  paint a 2x2 block with one tile code */
void j_2b80(Board *b)
{
	switch (PC) {
		AT(0x2B80, 11)    push(b, HL);
		AT(0x2B81, 11)    push(b, DE);
		AT(0x2B82,  7)    mem_write(b, HL, A);
		AT(0x2B83,  6)    ++HL;
		AT(0x2B84,  7)    mem_write(b, HL, A);
		AT(0x2B85, 10)    DE = 0x001F;
		AT(0x2B88, 11)    HL = add16(b, HL, DE);
		AT(0x2B89,  7)    mem_write(b, HL, A);
		AT(0x2B8A,  6)    ++HL;
		AT(0x2B8B,  7)    mem_write(b, HL, A);
		AT(0x2B8C, 10)    DE = pop(b);
		AT(0x2B8D, 10)    HL = pop(b);
		AT(0x2B8E, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2B8F  paint the four parts of a fruit or an extra life */
void j_2b8f(Board *b)
{
	switch (PC) {
		AT(0x2B8F, 11)    push(b, HL);
		AT(0x2B90, 11)    push(b, DE);
		AT(0x2B91, 10)    DE = 0x001F;
		AT(0x2B94,  7)    mem_write(b, HL, A);
		AT(0x2B95,  4)    A = increment(b, A);
		AT(0x2B96,  6)    ++HL;
		AT(0x2B97,  7)    mem_write(b, HL, A);
		AT(0x2B98,  4)    A = increment(b, A);
		AT(0x2B99, 11)    HL = add16(b, HL, DE);
		AT(0x2B9A,  7)    mem_write(b, HL, A);
		AT(0x2B9B,  4)    A = increment(b, A);
		AT(0x2B9C,  6)    ++HL;
		AT(0x2B9D,  7)    mem_write(b, HL, A);
		AT(0x2B9E, 10)    DE = pop(b);
		AT(0x2B9F, 10)    HL = pop(b);
		AT(0x2BA0, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2BA1  draw the credit counter or FREE PLAY */
void j_2ba1(Board *b)
{
	switch (PC) {
		AT(0x2BA1, 13)    A = load_byte(b, CREDITS);
		AT(0x2BA4,  7)    compare(b, 0xFF);
		AT(0x2BA6,  7)    if (relative_branch(b, 0x2BAD, !(F & ZERO))) goto L2BAD;
		AT(0x2BA8,  7)    B = 0x02;
		AT(0x2BAA, 10)    WZ = 0x2C5E; PC = j_2c5e_addr; return;
	L2BAD:
		AT(0x2BAD,  7)    B = 0x01;
		AT(0x2BAF, 17)    if (!invoke(j_2c5e, 0x2BB2)) return;
		AT(0x2BB2, 13)    A = load_byte(b, CREDITS);
		AT(0x2BB5,  7)    A &= 0xF0; F = logic_flags(A) | HALF;
		AT(0x2BB7,  7)    if (relative_branch(b, 0x2BC2, F & ZERO)) goto L2BC2;
		AT(0x2BB9,  4)    rotate_right(b, A & 1);
		AT(0x2BBA,  4)    rotate_right(b, A & 1);
		AT(0x2BBB,  4)    rotate_right(b, A & 1);
		AT(0x2BBC,  4)    rotate_right(b, A & 1);
		AT(0x2BBD,  7)    A = add8(b, A, 0x30, 0);
		AT(0x2BBF, 13)    store_byte(b, 0x4034, A);
	L2BC2:
		AT(0x2BC2, 13)    A = load_byte(b, CREDITS);
		AT(0x2BC5,  7)    A &= 0x0F; F = logic_flags(A) | HALF;
		AT(0x2BC7,  7)    A = add8(b, A, 0x30, 0);
		AT(0x2BC9, 13)    store_byte(b, 0x4033, A);
		AT(0x2BCC, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2BCD  fill a rectangle using inline address, value, width and height */
void j_2bcd(Board *b)
{
	switch (PC) {
		AT(0x2BCD, 10)    HL = pop(b);
		AT(0x2BCE,  7)    E = mem_read(b, HL);
		AT(0x2BCF,  6)    ++HL;
		AT(0x2BD0,  7)    D = mem_read(b, HL);
		AT(0x2BD1,  6)    ++HL;
		AT(0x2BD2,  7)    C = mem_read(b, HL);
		AT(0x2BD3,  6)    ++HL;
		AT(0x2BD4,  7)    B = mem_read(b, HL);
		AT(0x2BD5,  6)    ++HL;
		AT(0x2BD6,  7)    A = mem_read(b, HL);
		AT(0x2BD7,  6)    ++HL;
		AT(0x2BD8, 11)    push(b, HL);
		AT(0x2BD9,  4)    swap16(&DE, &HL);
		AT(0x2BDA, 10)    DE = 0x0020;
	L2BDD:
		AT(0x2BDD, 11)    push(b, HL);
		AT(0x2BDE, 11)    push(b, BC);
		do {
			AT(0x2BDF,  7)    mem_write(b, HL, C);
			AT(0x2BE0,  6)    ++HL;
			AT(0x2BE1,  8)    relative_branch(b, 0x2BDF, --B);
		} while (B);
		AT(0x2BE3, 10)    BC = pop(b);
		AT(0x2BE4, 10)    HL = pop(b);
		AT(0x2BE5, 11)    HL = add16(b, HL, DE);
		AT(0x2BE6,  4)    A = decrement(b, A);
		AT(0x2BE7,  7)    if (relative_branch(b, 0x2BDD, !(F & ZERO))) goto L2BDD;
		AT(0x2BE9, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2BEA  draw the fruit row for this level */
void j_2bea(Board *b)
{
	switch (PC) {
		AT(0x2BEA, 13)    A = load_byte(b, GAME_MODE);
		AT(0x2BED,  7)    compare(b, 0x01);
		AT(0x2BEF,  5)    if (F & ZERO) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x2BF0, 13)    A = load_byte(b, LEVEL_NUMBER);
		AT(0x2BF3,  4)    A = increment(b, A);
		AT(0x2BF4,  7)    compare(b, 0x08);
		AT(0x2BF6, 10)    WZ = 0x2C2E; if (!(F & CARRY)) { PC = j_2c2e_addr; return; }
		AT(0x2BF9, 10)    DE = FRUIT_ICONS;
		AT(0x2BFC,  4)    B = A;
		PC = j_2bfd_addr; return;
	default: missing_routine(b);
	}
}

/* $2BFD  draw and pad the seven fruit slots */
void j_2bfd(Board *b)
{
	switch (PC) {
		AT(0x2BFD,  7)    C = 0x07;
		AT(0x2BFF, 10)    HL = 0x4004;
		do {
			AT(0x2C02,  7)    A = load_byte(b, DE);
			AT(0x2C03, 17)    if (!invoke(j_2b8f, 0x2C06)) return;
			AT(0x2C06,  7)    A = 0x04;
			AT(0x2C08,  4)    A = add8(b, A, H, 0);
			AT(0x2C09,  4)    H = A;
			AT(0x2C0A,  6)    ++DE;
			AT(0x2C0B,  7)    A = load_byte(b, DE);
			AT(0x2C0C, 17)    if (!invoke(j_2b80, 0x2C0F)) return;
			AT(0x2C0F,  7)    A = 0xFC;
			AT(0x2C11,  4)    A = add8(b, A, H, 0);
			AT(0x2C12,  4)    H = A;
			AT(0x2C13,  6)    ++DE;
			AT(0x2C14,  6)    ++HL;
			AT(0x2C15,  6)    ++HL;
			AT(0x2C16,  4)    C = decrement(b, C);
			AT(0x2C17,  8)    relative_branch(b, 0x2C02, --B);
		} while (B);
	L2C19:
		AT(0x2C19,  4)    C = decrement(b, C);
		AT(0x2C1A,  5)    if (F & SIGN) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x2C1B, 17)    if (!invoke(j_2b7e, 0x2C1E)) return;
		AT(0x2C1E,  7)    A = 0x04;
		AT(0x2C20,  4)    A = add8(b, A, H, 0);
		AT(0x2C21,  4)    H = A;
		AT(0x2C22,  4)    A = 0; F = ZERO | PV;
		AT(0x2C23, 17)    if (!invoke(j_2b80, 0x2C26)) return;
		AT(0x2C26,  7)    A = 0xFC;
		AT(0x2C28,  4)    A = add8(b, A, H, 0);
		AT(0x2C29,  4)    H = A;
		AT(0x2C2A,  6)    ++HL;
		AT(0x2C2B,  6)    ++HL;
		AT(0x2C2C, 12)    WZ = 0x2C19; goto L2C19;
	default: missing_routine(b);
	}
}

/* $2C2E  select the last seven fruit icons */
void j_2c2e(Board *b)
{
	switch (PC) {
		AT(0x2C2E,  7)    compare(b, 0x13);
		AT(0x2C30,  7)    if (relative_branch(b, 0x2C34, F & CARRY)) goto L2C34;
		AT(0x2C32,  7)    A = 0x13;
	L2C34:
		AT(0x2C34,  7)    A = sub8(b, A, 0x07, 0);
		AT(0x2C36,  4)    C = A;
		AT(0x2C37,  7)    B = 0x00;
		AT(0x2C39, 10)    HL = FRUIT_ICONS;
		AT(0x2C3C, 11)    HL = add16(b, HL, BC);
		AT(0x2C3D, 11)    HL = add16(b, HL, BC);
		AT(0x2C3E,  4)    swap16(&DE, &HL);
		AT(0x2C3F,  7)    B = 0x07;
		AT(0x2C41, 10)    WZ = 0x2BFD; PC = j_2bfd_addr; return;
	default: missing_routine(b);
	}
}
