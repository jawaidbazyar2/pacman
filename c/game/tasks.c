#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $238D  dequeue a task, or park after interrupt work with HL at the head */
void j_238d(Board *b)
{
	switch (PC) {
	L238D:
		AT(0x238D, 16)    b->stop = b->irq_seen && task_idle(b);
		                  HL = load_pair(b, TASK_LIST_HEAD_PTR);
		AT(0x2390,  7)    A = mem_read(b, HL);
		AT(0x2391,  4)    F = logic_flags(A) | HALF;
		AT(0x2392, 10)    WZ = 0x238D; if (F & SIGN) goto L238D;
		AT(0x2395, 10)    mem_write(b, HL, 0xFF);
		AT(0x2397,  4)    L = increment(b, L);
		AT(0x2398,  7)    B = mem_read(b, HL);
		AT(0x2399, 10)    mem_write(b, HL, 0xFF);
		AT(0x239B,  4)    L = increment(b, L);
		AT(0x239C,  7)    if (relative_branch(b, 0x23A0, !(F & ZERO))) goto L23A0;
		AT(0x239E,  7)    L = 0xC0;
	L23A0:
		AT(0x23A0, 16)    store_pair(b, TASK_LIST_HEAD_PTR, HL);
		AT(0x23A3, 10)    HL = 0x238D;
		AT(0x23A6, 11)    push(b, HL);
		AT(0x23A7, 11)    push(b, 0x23A8); PC = WZ = 0x0020; return; /* 32 handlers */
	default: missing_routine(b);
	}
}

/* $23E8  advance the level-state byte */
void j_23e8(Board *b)
{
	switch (PC) {
		AT(0x23E8, 10)    HL = LEVEL_STATE;
		AT(0x23EB, 11)    mem_write(b, HL, increment(b, mem_read(b, HL)));
		AT(0x23EC, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}
