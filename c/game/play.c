#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $1017  one pass of the playfield while a life is in progress */
void j_1017(Board *b)
{
	switch (PC) {
		AT(0x1017, 17)    if (!invoke(j_1291, 0x101A)) return;
		AT(0x101A, 13)    A = load_byte(b, PAC_DEATH_ANIM);
		AT(0x101D,  4)    F = logic_flags(A) | HALF;
		AT(0x101E,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x101F, 17)    if (!invoke(j_1066, 0x1022)) return;
		AT(0x1022, 17)    if (!invoke(j_1094, 0x1025)) return;
		AT(0x1025, 17)    if (!invoke(j_109e, 0x1028)) return;
		AT(0x1028, 17)    if (!invoke(j_10a8, 0x102B)) return;
		AT(0x102B, 17)    if (!invoke(j_10b4, 0x102E)) return;
		AT(0x102E, 13)    A = load_byte(b, GHOSTS_KILLED_PENDING);
		AT(0x1031,  4)    F = logic_flags(A) | HALF;
		AT(0x1032, 10)    WZ = 0x1039; if (F & ZERO) goto L1039;
		AT(0x1035, 17)    if (!invoke(j_1235, 0x1038)) return;
		AT(0x1038, 10)    PC = WZ = pop(b); return;
	L1039:
		AT(0x1039, 17)    if (!invoke(j_171d, 0x103C)) return;
		AT(0x103C, 17)    if (!invoke(j_1789, 0x103F)) return;
		AT(0x103F, 13)    A = load_byte(b, GHOSTS_KILLED_PENDING);
		AT(0x1042,  4)    F = logic_flags(A) | HALF;
		AT(0x1043,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1044, 17)    if (!invoke(j_1806, 0x1047)) return;
		AT(0x1047, 17)    if (!invoke(j_1b36, 0x104A)) return;
		AT(0x104A, 17)    if (!invoke(j_1c4b, 0x104D)) return;
		AT(0x104D, 17)    if (!invoke(j_1d22, 0x1050)) return;
		AT(0x1050, 17)    if (!invoke(j_1df9, 0x1053)) return;
		AT(0x1053, 13)    A = load_byte(b, LEVEL_STATE);
		AT(0x1056,  7)    compare(b, 0x03);
		AT(0x1058,  5)    if (!(F & ZERO)) { b->cycles_left -= 6; PC = WZ = pop(b); return; }
		AT(0x1059, 17)    if (!invoke(j_1376, 0x105C)) return;
		AT(0x105C, 17)    if (!invoke(j_2069, 0x105F)) return;
		AT(0x105F, 17)    if (!invoke(j_208c, 0x1062)) return;
		AT(0x1062, 17)    if (!invoke(j_20af, 0x1065)) return;
		AT(0x1065, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
