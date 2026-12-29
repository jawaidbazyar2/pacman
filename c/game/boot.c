#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $230B  initialize the display, enable IM 2 and wait for self-test */
void j_230b(Board *b)
{
	switch (PC) {
		AT(0x230B, 10)    HL = IRQ_MASK;
		AT(0x230E,  7)    B = 0x08;
		AT(0x2310,  4)    A = 0; F = ZERO | PV;
		do {
			AT(0x2311,  7)    mem_write(b, HL, A);
			AT(0x2312,  4)    L = increment(b, L);
			AT(0x2313,  8)    relative_branch(b, 0x2311, --B);
		} while (B);
		AT(0x2315, 10)    HL = TILE_RAM;
		AT(0x2318,  7)    B = 0x04;
		do {
			AT(0x231A, 13)    store_byte(b, WATCHDOG, A);
			AT(0x231D, 13)    store_byte(b, COIN_COUNTER_OUT, A);
			AT(0x2320,  7)    A = 0x40;
		L2322:
			AT(0x2322,  7)    mem_write(b, HL, A);
			AT(0x2323,  4)    L = increment(b, L);
			AT(0x2324,  7)    if (relative_branch(b, 0x2322, !(F & ZERO))) goto L2322;
			AT(0x2326,  4)    H = increment(b, H);
			AT(0x2327,  8)    relative_branch(b, 0x231A, --B);
		} while (B);
		AT(0x2329,  7)    B = 0x04;
		do {
			AT(0x232B, 13)    store_byte(b, WATCHDOG, A);
			AT(0x232E,  4)    A = 0; F = ZERO | PV;
			AT(0x232F, 13)    store_byte(b, COIN_COUNTER_OUT, A);
			AT(0x2332,  7)    A = 0x0F;
		L2334:
			AT(0x2334,  7)    mem_write(b, HL, A);
			AT(0x2335,  4)    L = increment(b, L);
			AT(0x2336,  7)    if (relative_branch(b, 0x2334, !(F & ZERO))) goto L2334;
			AT(0x2338,  4)    H = increment(b, H);
			AT(0x2339,  8)    relative_branch(b, 0x232B, --B);
		} while (B);
		EXT(0x233B,  8)   b->cpu.im = 2;
		AT(0x233D,  7)    A = 0xFA;
		AT(0x233F, 11)    b->irq_vector = A; WZ = store_address(A, 0);
		AT(0x2341,  4)    A = 0; F = ZERO | PV;
		AT(0x2342, 13)    store_byte(b, COIN_COUNTER_OUT, A);
		AT(0x2345,  4)    A = increment(b, A);
		AT(0x2346, 13)    store_byte(b, IRQ_MASK, A);
		AT(0x2349,  4)    b->cpu.iff1 = b->cpu.iff2 = b->ei_delay = 1;
		AT(0x234A,  4)    b->halted = 1; PC = 0x234B; return;
		PC = j_234b_addr; return;
	default: missing_routine(b);
	}
}

/* $234B  clear work RAM and devices, then initialize the task queue */
void j_234b(Board *b)
{
	switch (PC) {
		AT(0x234B, 13)    store_byte(b, WATCHDOG, A);
		AT(0x234E, 10)    SP = STACK_TOP;
		AT(0x2351,  4)    A = 0; F = ZERO | PV;
		AT(0x2352, 10)    HL = IRQ_MASK;
		AT(0x2355, 10)    BC = 0x0808;
		AT(0x2358, 11)    if (!invoke(j_0008, 0x2359)) return;
		AT(0x2359, 10)    HL = 0x4C00;
		AT(0x235C,  7)    B = 0xBE;
		AT(0x235E, 11)    if (!invoke(j_0008, 0x235F)) return;
		AT(0x235F, 11)    if (!invoke(j_0008, 0x2360)) return;
		AT(0x2360, 11)    if (!invoke(j_0008, 0x2361)) return;
		AT(0x2361, 11)    if (!invoke(j_0008, 0x2362)) return;
		AT(0x2362, 10)    HL = SOUND_REGS;
		AT(0x2365,  7)    B = 0x40;
		AT(0x2367, 11)    if (!invoke(j_0008, 0x2368)) return;
		AT(0x2368, 13)    store_byte(b, WATCHDOG, A);
		AT(0x236B, 17)    if (!invoke(j_240d, 0x236E)) return;
		AT(0x236E, 13)    store_byte(b, WATCHDOG, A);
		AT(0x2371,  7)    B = 0x00;
		AT(0x2373, 17)    if (!invoke(j_23ed, 0x2376)) return;
		AT(0x2376, 13)    store_byte(b, WATCHDOG, A);
		AT(0x2379, 10)    HL = MAIN_TASK_LIST;
		AT(0x237C, 16)    store_pair(b, TASK_LIST_TAIL_PTR, HL);
		AT(0x237F, 16)    store_pair(b, TASK_LIST_HEAD_PTR, HL);
		AT(0x2382,  7)    A = 0xFF;
		AT(0x2384,  7)    B = 0x40;
		AT(0x2386, 11)    if (!invoke(j_0008, 0x2387)) return;
		AT(0x2387,  7)    A = 0x01;
		AT(0x2389, 13)    store_byte(b, IRQ_MASK, A);
		AT(0x238C,  4)    b->cpu.iff1 = b->cpu.iff2 = b->ei_delay = 1;
		PC = j_238d_addr; return;
	default: missing_routine(b);
	}
}
