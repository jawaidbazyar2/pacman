#include "machine.h"
#include "ram.h"
#include "routines.h"

/* $0000  reset and select the IM 2 vector page */
void j_0000(Board *b)
{
	switch (PC) {
		AT(0x0000,  4)    b->cpu.iff1 = b->cpu.iff2 = 0;
		AT(0x0001,  7)    A = 0x3F;
		EXT(0x0003,  9)   b->cpu.i = A;
		AT(0x0005, 10)    WZ = 0x230B; PC = j_230b_addr; return;
	default: missing_routine(b);
	}
}

/* $0008  fill B bytes at HL with A, B = 0 fills 256 */
void j_0008(Board *b)
{
	switch (PC) {
		do {
			AT(0x0008,  7)    mem_write(b, HL, A);
			AT(0x0009,  6)    ++HL;
			AT(0x000A,  8)    relative_branch(b, 0x0008, --B);
		} while (B);
		PC = j_000c_addr; return;
	default: missing_routine(b);
	}
}

/* $000C  shared return for empty task and state handlers */
void j_000c(Board *b)
{
	switch (PC) {
		AT(0x000C, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $000D  difficulty table trampoline */
void j_000d(Board *b)
{
	switch (PC) {
		AT(0x000D, 10)    WZ = 0x070E; PC = j_070e_addr; return;
	default: missing_routine(b);
	}
}

/* $0010  look up byte HL[A], returning it in A */
void j_0010(Board *b)
{
	switch (PC) {
		AT(0x0010,  4)    A = add8(b, A, L, 0);
		AT(0x0011,  4)    L = A;
		AT(0x0012,  7)    A = 0x00;
		AT(0x0014,  4)    A = add8(b, A, H, F & CARRY);
		AT(0x0015,  4)    H = A;
		AT(0x0016,  7)    A = mem_read(b, HL);
		AT(0x0017, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0018  fetch word HL[B] into HL through the byte lookup */
void j_0018(Board *b)
{
	switch (PC) {
		AT(0x0018,  4)    A = B;
		AT(0x0019,  4)    A = add8(b, A, A, 0);
		AT(0x001A, 11)    if (!invoke(j_0010, 0x001B)) return;
		AT(0x001B,  4)    E = A;
		AT(0x001C,  6)    ++HL;
		AT(0x001D,  7)    D = mem_read(b, HL);
		AT(0x001E,  4)    swap16(&DE, &HL);
		AT(0x001F, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0020  dispatch through the inline word table indexed by A */
void j_0020(Board *b)
{
	switch (PC) {
		AT(0x0020, 10)    HL = pop(b);
		AT(0x0021,  4)    A = add8(b, A, A, 0);
		AT(0x0022, 11)    if (!invoke(j_0010, 0x0023)) return;
		AT(0x0023,  4)    E = A;
		AT(0x0024,  6)    ++HL;
		AT(0x0025,  7)    D = mem_read(b, HL);
		AT(0x0026,  4)    swap16(&DE, &HL);
		AT(0x0027,  4)    PC = HL; return;
	default: missing_routine(b);
	}
}

/* $0028  take two inline task bytes and advance the return address */
void j_0028(Board *b)
{
	switch (PC) {
		AT(0x0028, 10)    HL = pop(b);
		AT(0x0029,  7)    B = mem_read(b, HL);
		AT(0x002A,  6)    ++HL;
		AT(0x002B,  7)    C = mem_read(b, HL);
		AT(0x002C,  6)    ++HL;
		AT(0x002D, 11)    push(b, HL);
		AT(0x002E, 12)    WZ = 0x0042; PC = j_0042_addr; return;
	default: missing_routine(b);
	}
}

/* $0030  set up the sixteen timed task slots */
void j_0030(Board *b)
{
	switch (PC) {
		AT(0x0030, 10)    DE = TIMED_TASK_LIST;
		AT(0x0033,  7)    B = 0x10;
		AT(0x0035, 10)    WZ = 0x0051; PC = j_0051_addr; return;
	default: missing_routine(b);
	}
}

/* $0038  disable interrupts and spin until watchdog reset */
void j_0038(Board *b)
{
	switch (PC) {
	L0038:
		AT(0x0038,  4)    A = 0; F = ZERO | PV;
		AT(0x0039, 13)    store_byte(b, IRQ_MASK, A);
		AT(0x003C, 13)    store_byte(b, COIN_COUNTER_OUT, A);
		AT(0x003F, 10)    WZ = 0x0038; goto L0038;
	default: missing_routine(b);
	}
}

/* $0042  append a task byte and a parameter to the task list */
void j_0042(Board *b)
{
	switch (PC) {
		AT(0x0042, 16)    HL = load_pair(b, TASK_LIST_TAIL_PTR);
		AT(0x0045,  7)    mem_write(b, HL, B);
		AT(0x0046,  4)    L = increment(b, L);
		AT(0x0047,  7)    mem_write(b, HL, C);
		AT(0x0048,  4)    L = increment(b, L);
		AT(0x0049,  7)    if (relative_branch(b, 0x004D, !(F & ZERO))) goto L004D;
		AT(0x004B,  7)    L = 0xC0;
	L004D:
		AT(0x004D, 16)    store_pair(b, TASK_LIST_TAIL_PTR, HL);
		AT(0x0050, 10)    PC = WZ = pop(b); return;
	default: missing_routine(b);
	}
}

/* $0051  find a free timer, copy three inline bytes and continue after them */
void j_0051(Board *b)
{
	switch (PC) {
		do {
			AT(0x0051,  7)    A = load_byte(b, DE);
			AT(0x0052,  4)    F = logic_flags(A) | HALF;
			AT(0x0053,  7)    if (relative_branch(b, 0x005B, F & ZERO)) goto L005B;
			AT(0x0055,  4)    E = increment(b, E);
			AT(0x0056,  4)    E = increment(b, E);
			AT(0x0057,  4)    E = increment(b, E);
			AT(0x0058,  8)    relative_branch(b, 0x0051, --B);
		} while (B);
		AT(0x005A, 10)    PC = WZ = pop(b); return;
	L005B:
		AT(0x005B, 10)    HL = pop(b);
		AT(0x005C,  7)    B = 0x03;
		do {
			AT(0x005E,  7)    A = mem_read(b, HL);
			AT(0x005F,  7)    store_byte(b, DE, A);
			AT(0x0060,  6)    ++HL;
			AT(0x0061,  4)    E = increment(b, E);
			AT(0x0062,  8)    relative_branch(b, 0x005E, --B);
		} while (B);
		AT(0x0064,  4)    PC = HL; return;
	default: missing_routine(b);
	}
}

/* $0065  convert a tile position to a screen address */
void j_0065(Board *b)
{
	switch (PC) {
		AT(0x0065, 10)    WZ = 0x202D; PC = j_202d_addr; return;
	default: missing_routine(b);
	}
}
