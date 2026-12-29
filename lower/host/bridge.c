/* Shared cabinet memory, input ports and device registers for both cores. */
#define LOWER_NAMES
#include "bridge.h"

#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

static Board *board;
unsigned lower_limit = LF_COUNT - 1, lower_audit;
uint64_t lower_calls[LF_COUNT];

/* Non-arcade device fields at the top of bank 1. See dp.s. */
enum { RESTART = 0xf001, STARTED, DEVICE_RESET, LATCH = 0xf008, TEXT = 0xf100 };
static uint8_t text_buf[64];

static uint8_t read_game(uint16_t a, int *fault)
{
	if (a <= 0x50ff)
		return board_mem_read(board, a);
	if (a == RESTART)
		return board->restart;
	if (a == STARTED)
		return board->started;
	if (a >= LATCH && a < LATCH + 8)
		return board->latch[a - LATCH];
	if (a >= TEXT && a < TEXT + sizeof text_buf)
		return text_buf[a - TEXT];
	*fault = 1;
	return 0;
}

static void write_game(uint16_t a, uint8_t v, int *fault)
{
	if ((a >= 0x4000 && a < 0x4800) || (a >= 0x4c00 && a <= 0x50ff)) {
		board_mem_write(board, a, v);
		return;
	}
	switch (a) {
	case RESTART: board->restart = v != 0; return;
	case STARTED: board->started = v != 0; return;
	case DEVICE_RESET:
		/* Host audio phase and the reserved MSPF compatibility field. */
		memset(board->audio.counter, 0, sizeof board->audio.counter);
		board->rand_state = board->rand_seed;
		return;
	default: *fault = 1; return;
	}
}

void lower_bind(Board *b)
{
	if (board != b) {
		board = b;
		l65_map(b->rom, b->mem);
	}
}

int lower_open(const char *path)
{
	if (l65_init(path))
		return -1;
	l65_set_bus(read_game, write_game);
	board = NULL;
	return 0;
}

const char *lower_name(unsigned id)
{
	return id < LF_COUNT ? names[id] : "unknown";
}

unsigned lower_find(const char *name)
{
	for (unsigned i = 0; i < LF_COUNT; ++i)
		if (!strcmp(name, names[i]))
			return i;
	return (unsigned)-1;
}

uint16_t lower_address(const void *p)
{
	if (!p) return 0;
	uintptr_t a = (uintptr_t)p - (uintptr_t)board->mem;
	if (a < 0x4000 || a >= 0x5000) {
		fprintf(stderr, "lower: frame %u argument outside the board\n", board->frame_index);
		exit(2);
	}
	return (uint16_t)a;
}

void *lower_pointer(uint16_t a)
{
	if (!a) return NULL;
	if (a < 0x4000 || a >= 0x5000) {
		fprintf(stderr, "lower: frame %u bad result pointer $%04X\n", board->frame_index, a);
		exit(2);
	}
	return board->mem + a;
}

uint16_t lower_text(const char *s)
{
	size_t n = strlen(s) + 1;
	if (n > sizeof text_buf) abort();
	memcpy(text_buf, s, n);
	return TEXT;
}

void lower_run(unsigned id, L65Regs *regs)
{
	char err[192];
	uint8_t reason;
	uint16_t detail;
	lower_calls[id]++;
	if (l65_call(id, regs, err, sizeof err)) {
		fprintf(stderr, "lower: frame %u %s: %s\n", board->frame_index, names[id], err);
		exit(2);
	}
	if (l65_failed(&reason, &detail)) {
		board->mismatch = 1;
		if (reason == FAIL_BAD_POINTER)
			snprintf(board->corpus.mismatch_msg, sizeof board->corpus.mismatch_msg,
			         "frame %u invalid task list pointer $%04X", board->frame_index, detail);
		else
			snprintf(board->corpus.mismatch_msg, sizeof board->corpus.mismatch_msg,
			         "frame %u invalid task $%02X", board->frame_index, detail);
	}
}

#ifndef LOWER_ONLY
/* An audited hook first runs the original definition with hooks off. Keep
 * only mutable state. The instruction stream never sees expected values. */
typedef struct {
	uint8_t mem[0x1000], latch[8], spr2[16], reg[32];
	uint32_t counter[3], kick, rand;
	uint16_t nreads, read_pos;
	bool started, restart;
	int mismatch;
	uint8_t reads[LIFT_MAX_READS];
} Snapshot;

static Snapshot before, reference;
static uint16_t result_c, out_c;
static unsigned saved_limit;

static void capture(Snapshot *s)
{
	memcpy(s->mem, board->mem + 0x4000, sizeof s->mem);
	memcpy(s->latch, board->latch, sizeof s->latch);
	memcpy(s->spr2, board->spr2, sizeof s->spr2);
	memcpy(s->reg, board->audio.reg, sizeof s->reg);
	memcpy(s->counter, board->audio.counter, sizeof s->counter);
	s->kick = board->frames_since_kick;
	s->rand = board->rand_state;
	s->nreads = board->cur.nreads;
	s->read_pos = board->corpus.read_pos;
	s->started = board->started;
	s->restart = board->restart;
	s->mismatch = board->mismatch;
	memcpy(s->reads, board->cur.reads, s->nreads);
}

void lower_save(void)
{
	saved_limit = lower_limit;
	lower_limit = 0;
	capture(&before);
}

void lower_restore(uint16_t result, uint16_t out)
{
	capture(&reference);
	result_c = result;
	out_c = out;
	lower_limit = saved_limit;
	memcpy(board->mem + 0x4000, before.mem, sizeof before.mem);
	memcpy(board->latch, before.latch, sizeof before.latch);
	memcpy(board->spr2, before.spr2, sizeof before.spr2);
	memcpy(board->audio.reg, before.reg, sizeof before.reg);
	memcpy(board->audio.counter, before.counter, sizeof before.counter);
	board->frames_since_kick = before.kick;
	board->rand_state = before.rand;
	board->cur.nreads = before.nreads;
	board->corpus.read_pos = before.read_pos;
	board->started = before.started;
	board->restart = before.restart;
	board->mismatch = before.mismatch;
	memcpy(board->cur.reads, before.reads, before.nreads);
}

void lower_check(unsigned id, uint16_t result, uint16_t out)
{
	static Snapshot actual;
	capture(&actual);
	size_t n = offsetof(Snapshot, reads) + actual.nreads;
	if (result_c == result && out_c == out && !memcmp(&reference, &actual, n))
		return;
	fprintf(stderr, "lower: frame %u %s call %" PRIu64 " C=$%04X/$%04X 65816=$%04X/$%04X\n",
	        board->frame_index, names[id], lower_calls[id], result_c, out_c, result, out);
	for (size_t i = 0; i < n; i++) {
		uint8_t c = ((uint8_t *)&reference)[i], a = ((uint8_t *)&actual)[i];
		if (c == a) continue;
		if (i < sizeof actual.mem) {
			uint16_t addr = (uint16_t)(0x4000 + i);
			fprintf(stderr, "  $%04X %s", addr, addr >= 0x4c00 ? work_ram_name(addr) : "display");
		} else {
			fprintf(stderr, "  device snapshot +%zu", i - sizeof actual.mem);
		}
		fprintf(stderr, " expected %02X got %02X\n", c, a);
		break;
	}
	exit(1);
}
#endif
