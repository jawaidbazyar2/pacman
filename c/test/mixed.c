/* Test-only bridge. The reference core stops BEFORE fetching the first
 * converted address. The two engines share RAM, I/O, stack and frame time.
 * This file and the core are never linked into pacman-c. */
#include "lift.h"
#include <Z80.h>
#include <stdlib.h>
#include <string.h>

uint64_t interpreted;
uint8_t executed[0x4000];
static Z80 ref;

int enter_native(uint16_t pc)
{
	if (pc >= 0x4000 || native[pc])
		return 1;
	++interpreted;
	return 0;
}

static uint8_t rd(void *ctx, uint16_t addr)
{
	return mem_read(ctx, addr);
}

static uint8_t fetch(void *ctx, uint16_t addr)
{
	Board *b = ctx;
	if (b->irq_seen && addr == 0x238d && task_idle(b)) {
		b->stop = 1;
		z80_break(&ref);
	}
	return mem_read(b, addr);
}

static void wr(void *ctx, uint16_t addr, uint8_t value)
{
	Board *b = ctx;
	mem_write(b, addr, value);
	if (!b->cpu.int_line && ref.int_line)
		z80_int(&ref, 0);
}

static uint8_t in(void *ctx, uint16_t port)
{
	(void)ctx;
	(void)port;
	return 0xff;
}

static void out(void *ctx, uint16_t port, uint8_t value)
{
	Board *b = ctx;
	if (!(port & 255))
		b->irq_vector = value;
}

static uint8_t ack(void *ctx, uint16_t pc)
{
	Board *b = ctx;
	(void)pc;
	b->irq_seen = 1;
	return b->irq_vector;
}

#define PAIRS(X) X(PC,pc) X(SP,sp) X(AF,af.word) X(BC,bc.word) X(DE,de.word) X(HL,hl.word) \
	X(AF_,af2) X(BC_,bc2) X(DE_,de2) X(HL_,hl2) X(IX,ix) X(IY,iy) X(MEMPTR,wz)
#define FLAGS(X) X(i) X(r) X(iff1) X(iff2) X(im) X(q) X(int_line) X(halt_line)
#define TO_REF(reg,field) Z80_##reg(ref) = b->cpu.field;
#define FROM_REF(reg,field) b->cpu.field = Z80_##reg(ref);
#define TO_FLAG(field) ref.field = b->cpu.field;
#define FROM_FLAG(field) b->cpu.field = ref.field;

void reference_run(Board *b)
{
	if (b->cpu.pc >= 0x4000) {
		missing_routine(b);
		return;
	}
	ref.context = b;
	ref.fetch_opcode = fetch;
	ref.fetch = ref.read = rd;
	ref.write = wr;
	ref.in = in;
	ref.out = out;
	ref.inta = ack;
	ref.options = Z80_MODEL_ZILOG_NMOS;
	PAIRS(TO_REF)
	FLAGS(TO_FLAG)
	ref.request = 0;
	ref.data.uint32_value = 0;
	ref.resume = b->prefix ? Z80_RESUME_XY : 0;
	ref.data.uint8_array[0] = b->prefix ? b->rom[b->cpu.pc] : (b->ei_delay ? 0xfb : 0);
	z80_int(&ref, b->cpu.int_line);
	b->cycles_left -= (int)z80_run(&ref, (size_t)b->cycles_left);
	PAIRS(FROM_REF)
	FLAGS(FROM_FLAG)
	b->ei_delay = ref.data.uint8_array[0] == 0xfb;
	b->prefix = ref.resume == Z80_RESUME_XY;
	b->halted = ref.resume == Z80_RESUME_HALT;
}

#ifndef CHECK_SITES
int main(int argc, char **argv)
{
	Board *b = calloc(1, sizeof *b);
	if (!b || argc < 2)
		return 1;
	board_init(b);
	board_load_cpu(b, "build/pacman.bin");
	uint64_t total = 0;
	for (int i = 1; i < argc; ++i) {
		if (corpus_open_replay(b, argv[i]))
			return 1;
		while (b->frame_index < b->corpus.play_count && !b->mismatch)
			board_frame(b);
		if (b->mismatch || fgetc(b->corpus.inputs) != EOF) {
			fprintf(stderr, "%s: %s PC=%04X SP=%04X R=%02X left=%d\n", argv[i],
				b->corpus.mismatch_msg, b->cpu.pc, b->cpu.sp, b->cpu.r, b->cycles_left);
			return 1;
		}
		total += b->frame_index;
		corpus_close(b);
	}
	printf("%llu %llu\n", (unsigned long long)total, (unsigned long long)interpreted);
	FILE *f = fopen("build/c/executed", "wb");
	if (!f || fwrite(executed, 1, sizeof executed, f) != sizeof executed || fclose(f))
		return 1;
	free(b);
	return 0;
}
#endif
