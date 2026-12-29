/* Independent of the play recordings. Enter each continuation with boundary
 * values and compare one operation to the unmodified reference core, including
 * flags, memory, timing and observation of input reads. */
#include "lift.h"
#include "game/ram.h"
#include <string.h>
#include <stdlib.h>

static Board ref, test;
static uint32_t seed = 0x4c804c82;

static uint16_t sample(void)
{
	seed = 1664525u * seed + 1013904223u;
	return (uint16_t)(seed >> 16);
}

static void setup(unsigned trial, uint16_t pc, int clocks)
{
	static const uint8_t limits[] = {0, 1, 7, 8, 9, 15, 16, 31, 63, 64, 99,
		127, 128, 153, 154, 191, 239, 240, 254, 255};
	uint8_t x = trial < sizeof limits ? limits[trial] : (uint8_t)sample();
	Registers *r = &ref.cpu;
	r->pc = pc;
	r->af.hi = x;
	r->af.lo = (uint8_t)(trial * 53);
	r->bc.word = trial == 1 ? 1 : (uint16_t)(x * 257u);
	r->de.word = (uint16_t)(0x4000 | (sample() & 0x3ff));
	r->hl.word = (uint16_t)(0x4c00 | (sample() & 0x3ff));
	r->sp = 0x4f94;
	r->ix = 0x4d15;
	r->iy = 0x4e80;
	r->wz = sample();
	r->af2 = sample();
	r->bc2 = sample();
	r->de2 = sample();
	r->hl2 = sample();
	r->i = 0x3f;
	r->r = trial & 1 ? 127 : 0;
	r->iff1 = r->iff2 = trial & 1;
	r->im = 2;
	r->int_line = r->halt_line = 0;
	ref.irq_seen = ref.ei_delay = ref.halted = ref.prefix = ref.stop = ref.mismatch = 0;
	ref.cycles_left = clocks;
	ref.frames_since_kick = 7;
	ref.irq_vector = 0xfc;
	ref.cur.nreads = 0;
	ref.input.clear_in0 = x;
	ref.input.clear_in1 = (uint8_t)~x;
	memset(ref.mem+0x4000, x, 0x1000);
	memset(ref.latch, 1, sizeof ref.latch);
	memset(ref.spr2, x, sizeof ref.spr2);
	memset(ref.audio.reg, x & 15, sizeof ref.audio.reg);
	test = ref;
}

static int compare_state(uint16_t pc, unsigned trial)
{
	corpus_note_frame(&ref);
	corpus_note_frame(&test);
	char why[128] = "timing, input or control state";
	int diff = corpus_diff_at(ref.corpus.packed, test.corpus.packed, why, sizeof why);
	if (diff >= 0 || ref.cycles_left != test.cycles_left ||
	    ref.irq_vector != test.irq_vector || ref.ei_delay != test.ei_delay ||
	    ref.halted != test.halted || ref.prefix != test.prefix || test.mismatch ||
	    ref.cur.nreads != test.cur.nreads ||
	    memcmp(ref.cur.reads, test.cur.reads, ref.cur.nreads)) {
		fprintf(stderr, "$%04X trial %u: %s clocks left %d/%d, next $%04X/$%04X\n",
			pc, trial, why, ref.cycles_left, test.cycles_left, ref.cpu.pc, test.cpu.pc);
		return 0;
	}
	return 1;
}

static int same(uint16_t pc, unsigned trial)
{
	reference_run(&ref);
	native[pc](&test);
	return compare_state(pc, trial);
}

/* Give each entry missed by the eight play recordings a complete run.
 * An artificial return address marks the end of the call. The watchdog
 * trap never returns, so compare a full frame of its loop instead. */
static int run_entry(uint16_t pc, unsigned trial)
{
	const uint16_t done = 0xdead;
	setup(trial, pc, LIFT_CYCLES_PER_FRAME);
	ref.cpu.af.hi = (uint8_t)trial;
	ref.mem[LEVEL_STATE] = (uint8_t)trial;
	ref.mem[SOUND_COUNTER] = (uint8_t)(trial >> 4);
	ref.mem[ref.cpu.ix + 15] = (uint8_t)(trial & 15);
	ref.mem[ref.cpu.sp] = (uint8_t)done;
	ref.mem[ref.cpu.sp + 1] = (uint8_t)(done >> 8);
	test = ref;
	while (test.cycles_left > 0 && test.cpu.pc != done) {
		uint16_t next = test.cpu.pc;
		if (next >= 0x4000 || !native[next] || test.mismatch) {
			fprintf(stderr, "$%04X trial %u lost control at $%04X\n", pc, trial, next);
			return 0;
		}
		native[next](&test);
	}
	if (pc != 0x0038 && test.cpu.pc != done) {
		fprintf(stderr, "$%04X trial %u did not return\n", pc, trial);
		return 0;
	}
	/* The core must reach the same endpoint in exactly the same clocks. */
	if (test.cycles_left > 0) {
		ref.cycles_left -= test.cycles_left;
		test.cycles_left = 0;
	}
	reference_run(&ref);
	return compare_state(pc, trial);
}

int main(void)
{
	board_init(&ref);
	board_load_cpu(&ref, "build/pacman.bin");
	unsigned pc, sites=0, tests=0;
	while (scanf("%x", &pc) == 1) {
		if (pc >= 0x4000 || !native[pc]) {
			fprintf(stderr, "unbound site %04X\n", pc);
			return 1;
		}
		int index = ref.rom[pc] == 0xdd || ref.rom[pc] == 0xfd;
		for (unsigned i=0; i<32; ++i) {
			setup(i, (uint16_t)pc, index ? 5 : 1);
			if (!same((uint16_t)pc, i))
				return 1;
			++tests;
			if (index) {
				setup(i, (uint16_t)pc, 4);
				if (!same((uint16_t)pc, i))
					return 1;
				ref.cycles_left = test.cycles_left = 1;
				if (!same((uint16_t)pc, i))
					return 1;
				tests += 2;
			}
		}
		++sites;
	}
	printf("%u C sites, %u boundary comparisons passed\n", sites, tests);
	static const uint16_t entries[] = {
		0x0038, 0x23e8, 0x2c44, 0x2f2b, 0x2f30, 0x2f3c, 0x2f43,
		0x2f4a, 0x2f4b, 0x2f4c, 0x2f4d, 0x2f4e, 0x2f4f, 0x2f50,
		0x2f51, 0x2f52, 0x2f53, 0x2f54, 0x3af4
	};
	unsigned runs = 0;
	for (unsigned i = 0; i < sizeof entries / sizeof entries[0]; ++i) {
		for (unsigned trial = 0; trial < 256; ++trial) {
			if (!run_entry(entries[i], trial))
				return 1;
			++runs;
		}
	}
	printf("%u complete routine comparisons passed\n", runs);
	return !sites;
}
