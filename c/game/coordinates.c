#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $2000  add a two-byte offset to a sprite position */
void j_2000(Board *b)
{
	switch (PC) {
		INDEX(0x2000, 19) WZ = (uint16_t)(IY + 0); A = mem_read(b, WZ);
		INDEX(0x2003, 19) WZ = (uint16_t)(IX + 0); A = add8(b, A, mem_read(b, WZ), 0);
		AT(0x2006,  4)    L = A;
		INDEX(0x2007, 19) WZ = (uint16_t)(IY + 1); A = mem_read(b, WZ);
		INDEX(0x200A, 19) WZ = (uint16_t)(IX + 1); A = add8(b, A, mem_read(b, WZ), 0);
		AT(0x200D,  4)    H = A;
		AT(0x200E, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $200F  read the tile at a sprite-relative position */
void j_200f(Board *b)
{
	switch (PC) {
		AT(0x200F, 17)    if (!invoke(j_2000, 0x2012)) return;
		AT(0x2012, 17)    if (!invoke(j_0065, 0x2015)) return;
		AT(0x2015,  7)    A = mem_read(b, HL);
		AT(0x2016,  4)    F = logic_flags(A) | HALF;
		AT(0x2017, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2018  convert a sprite position to a tile position */
void j_2018(Board *b)
{
	switch (PC) {
		AT(0x2018,  4)    A = L;
		EXT(0x2019,  8)   A = shift_right(b, A);
		EXT(0x201B,  8)   A = shift_right(b, A);
		EXT(0x201D,  8)   A = shift_right(b, A);
		AT(0x201F,  7)    A = add8(b, A, 0x20, 0);
		AT(0x2021,  4)    L = A;
		AT(0x2022,  4)    A = H;
		EXT(0x2023,  8)   A = shift_right(b, A);
		EXT(0x2025,  8)   A = shift_right(b, A);
		EXT(0x2027,  8)   A = shift_right(b, A);
		AT(0x2029,  7)    A = add8(b, A, 0x1E, 0);
		AT(0x202B,  4)    H = A;
		AT(0x202C, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $202D  calculate the screen offset from a tile coordinate */
void j_202d(Board *b)
{
	switch (PC) {
		AT(0x202D, 11)    push(b, AF);
		AT(0x202E, 11)    push(b, BC);
		AT(0x202F,  4)    A = L;
		AT(0x2030,  7)    A = sub8(b, A, 0x20, 0);
		AT(0x2032,  4)    L = A;
		AT(0x2033,  4)    A = H;
		AT(0x2034,  7)    A = sub8(b, A, 0x20, 0);
		AT(0x2036,  4)    H = A;
		AT(0x2037,  7)    B = 0x00;
		EXT(0x2039,  8)   H = shift_left(b, H, 0);
		EXT(0x203B,  8)   H = shift_left(b, H, 0);
		EXT(0x203D,  8)   H = shift_left(b, H, 0);
		EXT(0x203F,  8)   H = shift_left(b, H, 0);
		EXT(0x2041,  8)   B = shift_left(b, B, F & CARRY);
		EXT(0x2043,  8)   H = shift_left(b, H, 0);
		EXT(0x2045,  8)   B = shift_left(b, B, F & CARRY);
		AT(0x2047,  4)    C = H;
		AT(0x2048,  7)    H = 0x00;
		AT(0x204A, 11)    HL = add16(b, HL, BC);
		AT(0x204B, 10)    BC = 0x4040;
		AT(0x204E, 11)    HL = add16(b, HL, BC);
		AT(0x204F, 10)    BC = pop(b);
		AT(0x2050, 10)    AF = pop(b);
		AT(0x2051, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $2052  turn a tile position into a color-screen address */
void j_2052(Board *b)
{
	switch (PC) {
		AT(0x2052, 17)    if (!invoke(j_0065, 0x2055)) return;
		AT(0x2055, 10)    DE = 0x0400;
		AT(0x2058, 11)    HL = add16(b, HL, DE);
		AT(0x2059, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $205A  set a ghost's tunnel slowdown flag from the color map */
void j_205a(Board *b)
{
	switch (PC) {
		AT(0x205A, 17)    if (!invoke(j_2052, 0x205D)) return;
		AT(0x205D,  7)    A = mem_read(b, HL);
		AT(0x205E,  7)    compare(b, 0x1B);
		AT(0x2060,  7)    if (relative_branch(b, 0x2066, !(F & ZERO))) goto L2066;
		AT(0x2062,  7)    A = 0x01;
		AT(0x2064,  7)    store_byte(b, BC, A);
		AT(0x2065, 10)    PC = WZ = pop(b); return;
	L2066:
		AT(0x2066,  4)    A = 0; F = ZERO | PV;
		AT(0x2067,  7)    store_byte(b, BC, A);
		AT(0x2068, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
