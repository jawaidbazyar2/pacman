/* Compare converted routines with their original phase 2 counterparts at
 * entry/return. The real board still runs all of phase 2 and checks the
 * unchanged recording. Only disposable copies run ahead to a return. */
#include "lift.h"
#include "arcade.h"
#include <stdlib.h>
#include <string.h>

static Board live, copy;
static Routine original[0x4000];
static const char *calls[0x4000] = {
#define CHECK(address, expr) [address] = #expr,
#include "points.def"
#undef CHECK
};
static unsigned hits[0x4000];
static unsigned total, frames, splits;

static void capture(Hardware *hw, const Board *b)
{
	memcpy(hw->mem, b->mem + 0x4000, sizeof hw->mem);
	/* Return addresses are private to the phase 2 implementation. */
	memset(hw->mem + 0xf01, 0, 0xbf);
	memcpy(hw->latch, b->latch, sizeof hw->latch);
	memcpy(hw->positions, b->spr2, sizeof hw->positions);
	memcpy(hw->voice, b->audio.reg, sizeof hw->voice);
	hw->watchdog = b->frames_since_kick;
}

static void differences(const Hardware *want, const Hardware *got)
{
	int n = 0;
	for (unsigned i = 0; i < sizeof *got && n < 8; i++) {
		uint8_t a = ((const uint8_t *)want)[i], z = ((const uint8_t *)got)[i];
		if (a != z) {
			fprintf(stderr, "  $%04x expected %02x got %02x\n",
			        i + 0x4000 + (i >= 0x1008 ? 0x38 : 0), a, z);
			n++;
		}
	}
}

void verify_routine(Board *b, uint16_t entry)
{
	Hardware want = {0}, got = {0};
	Board *s = &copy;
	/* These entry points take either zero arguments or one byte.
	 * A sentinel makes tail calls and multiple return paths equivalent. */
	s->cpu = b->cpu;
	s->prefix = s->ei_delay = s->halted = s->stop = s->irq_seen = 0;
	s->cpu.int_line = 0;
	s->cycles_left = 2000000;
	s->cur.nreads = 0;
	s->corpus.dsw1 = b->corpus.dsw1;
	s->corpus.replaying = 1;
	uint16_t left = (uint16_t)(b->corpus.replay_nreads - b->corpus.read_pos);
	s->corpus.read_pos = 0;
	s->corpus.replay_nreads = left;
	memcpy(s->corpus.replay_reads, b->corpus.replay_reads + b->corpus.read_pos, left);
	memcpy(s->mem + 0x4000, b->mem + 0x4000, 0x1000);
	memcpy(s->latch, b->latch, sizeof s->latch);
	memcpy(s->spr2, b->spr2, sizeof s->spr2);
	memcpy(s->audio.reg, b->audio.reg, sizeof s->audio.reg);
	s->frames_since_kick = b->frames_since_kick;
	s->mem[s->cpu.sp] = s->mem[s->cpu.sp + 1] = 0xff;
	if (b == &live) {
		while (s->cpu.pc != 0xffff && !s->mismatch && s->cycles_left > 0) {
			if (s->cpu.pc >= 0x4000 || !original[s->cpu.pc])
				break;
			original[s->cpu.pc](s);
		}
	} else {
		/* Independent boundary cases include paths outside the phase 2
		 * call graph. Run the actual ROM to the sentinel for these. */
		unsigned steps = 0;
		while (s->cpu.pc != 0xffff && !s->mismatch && ++steps < 200000) {
			s->cycles_left = 1;
			reference_run(s);
		}
	}
	if (s->mismatch || s->cpu.pc != 0xffff) {
		fprintf(stderr, "frame %u $%04x %s: reference stopped at $%04x %s\n",
		        b->frame_index, entry, calls[entry], s->cpu.pc, s->corpus.mismatch_msg);
		exit(1);
	}
	capture(&want, s);
	capture(&got, b);
	int error = probe_call(entry, b->cpu.bc.hi, &got, b->corpus.dsw1,
	                       s->cur.reads, s->cur.nreads);
	if (error || memcmp(&got, &want, sizeof got)) {
		fprintf(stderr, "frame %u $%04x %s param $%02x%s\n", b->frame_index,
		        entry, calls[entry], b->cpu.bc.hi, error ? " input count differs" : "");
		differences(&want, &got);
		exit(1);
	}
	hits[entry]++;
	total++;
}

static void checked_call(Board *b)
{
	uint16_t entry = b->cpu.pc;
	if (b == &live && !b->prefix && b->cycles_left > 0)
		verify_routine(b, entry);
	original[entry](b);
}

int main(int argc, char **argv)
{
	board_init(&live);
	board_load_cpu(&live, "build/pacman.bin");
	memcpy(copy.rom, live.rom, sizeof live.rom);
	memcpy(original, native, sizeof native);
	for (unsigned a = 0; a < 0x4000; ++a)
		if (calls[a])
			native[a] = checked_call;
	if (argc == 2 && !strcmp(argv[1], "--edges")) {
		test_edges(live.rom);
		return 0;
	}
	for (int i = 1; i < argc; i++) {
		if (corpus_open_replay(&live, argv[i]))
			return 1;
		probe_init(live.rom);
		Session session;
		int status;
		while ((status = next_tick(&live, &session)) > 0) {
			Hardware want = {0}, got = {0};
			const DrawBudget *budget = session.frames > 1 && !session.service &&
			        live.cur.stop != LIFT_STOP_IDLE ? &session.draw : NULL;
			int error = probe_frame(&got, live.corpus.dsw1, session.port,
			                        session.input.reads, session.input.nreads, budget);
			capture(&want, &live);
			if (error || memcmp(&got, &want, sizeof got)) {
				fprintf(stderr, "%s frame %u (%u tasks, %u cells)%s\n", argv[i],
				        live.frame_index - 1, session.draw.tasks, session.draw.cells,
				        error ? " invalid timing or inputs" : "");
				differences(&want, &got);
				return 1;
			}
		}
		if (status < 0)
			return 1;
		frames += session.frames;
		splits += session.partial;
		printf("%s: %u game frames at original timing (%u split draws)\n",
		       argv[i], session.frames, session.partial);
		corpus_close(&live);
	}
	for (unsigned a = 0; a < 0x4000; ++a)
		if (calls[a])
			printf("$%04X\t%u\t%s\n", a, hits[a], calls[a]);
	printf("%u game frames at original timing, including %u split draws\n", frames, splits);
	printf("%u routine comparisons passed\n", total);
	return total == 0;
}
