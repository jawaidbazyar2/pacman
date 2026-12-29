#include "lift.h"

#include "machine.h"

#include <string.h>
#include <stdlib.h>

/* Pac-Man address map (MAME).
 * IRQ mask is a write to $5000 bit 0 (the live `ld (IN0),a`).
 * Sound enable is a write to $5001.
 * Unmapped device reads return $BF (pacman_read_nop).
 * Video/color/work RAM are mirrored by ignoring A15 and A13, so the
 * text writer at $C000 lands in video RAM.
 */

int task_idle(Board *b)
{
	uint16_t p = read16(b, 0x4C82);
	uint8_t v;
	if (p >= 0x4C00 && p <= 0x4FEF)
		v = b->mem[p];
	else
		v = 0;
	return (v & 0x80) != 0;
}

static void log_port(Board *b, uint8_t value)
{
	if (b->cur.nreads < LIFT_MAX_READS)
		b->cur.reads[b->cur.nreads++] = value;
	else {
		b->mismatch = 1;
		snprintf(b->corpus.mismatch_msg, sizeof b->corpus.mismatch_msg,
			 "frame %u input buffer full", b->frame_index);
	}
}

static uint8_t take_logged(Board *b)
{
	uint8_t v;
	if (b->corpus.read_pos >= b->corpus.replay_nreads) {
		b->mismatch = 1;
		if (b->corpus.mismatch_msg[0] == 0) {
			snprintf(b->corpus.mismatch_msg, sizeof b->corpus.mismatch_msg,
				 "frame %u input overrun (logged %u)",
				 b->frame_index, b->corpus.replay_nreads);
		}
		v = 0xFF;
	} else {
		v = b->corpus.replay_reads[b->corpus.read_pos++];
	}
	log_port(b, v);
	return v;
}

static uint8_t in0_value(Board *b)
{
	if (b->corpus.replaying)
		return take_logged(b);
	uint8_t v = (uint8_t)(0xFF & ~b->input.clear_in0);
	log_port(b, v);
	return v;
}

static uint8_t in1_value(Board *b)
{
	if (b->corpus.replaying)
		return take_logged(b);
	uint8_t v = (uint8_t)(0xFF & ~b->input.clear_in1);
	log_port(b, v);
	return v;
}

uint8_t mem_read(Board *b, uint16_t addr)
{
	if ((addr & 0x4000) == 0)
		return b->rom[addr & 0x3FFF];

	uint16_t a = (uint16_t)(addr & (uint16_t)~0xA000u);
	if (a >= 0x4000 && a <= 0x43FF)
		return b->mem[a];
	if (a >= 0x4400 && a <= 0x47FF)
		return b->mem[a];
	if (a >= 0x4800 && a <= 0x4BFF)
		return 0xBF;
	if (a >= 0x4C00 && a <= 0x4FFF)
		return b->mem[a];

	if (a >= 0x5000 && a <= 0x503F)
		return in0_value(b);
	if (a >= 0x5040 && a <= 0x507F)
		return in1_value(b);
	if (a >= 0x5080 && a <= 0x50BF)
		return b->corpus.dsw1;
	if (a >= 0x50C0 && a <= 0x50FF)
		return 0xFF;
	return 0xBF;
}

static void latch_write(Board *b, unsigned n, uint8_t data)
{
	b->latch[n] = (uint8_t)(data & 1);
	if (n == 0 && b->latch[0] == 0)
		b->cpu.int_line = 0;
}

void mem_write(Board *b, uint16_t addr, uint8_t data)
{
	if ((addr & 0x4000) == 0)
		return;

	uint16_t a = (uint16_t)(addr & (uint16_t)~0xA000u);
	if (a >= 0x4000 && a <= 0x43FF) {
		b->mem[a] = data;
		return;
	}
	if (a >= 0x4400 && a <= 0x47FF) {
		b->mem[a] = data;
		return;
	}
	if (a >= 0x4800 && a <= 0x4BFF)
		return;
	if (a >= 0x4C00 && a <= 0x4FFF) {
		b->mem[a] = data;
		return;
	}

	if (a >= 0x5000 && a <= 0x503F) {
		latch_write(b, a & 7, data);
		return;
	}
	if (a >= 0x5040 && a <= 0x505F) {
		b->audio.reg[a - 0x5040] = (uint8_t)(data & 0x0F);
		return;
	}
	if (a >= 0x5060 && a <= 0x506F) {
		b->spr2[a - 0x5060] = data;
		return;
	}
	if (a >= 0x5070 && a <= 0x50BF)
		return;
	if (a >= 0x50C0 && a <= 0x50FF)
		b->frames_since_kick = 0;
}

Routine native[0x4000];

void board_init(Board *b)
{
	memset(b, 0, sizeof *b);
	b->corpus.dsw1 = LIFT_DSW1_DEFAULT;
	b->rand_seed = LIFT_RAND_SEED;
	install_routines();
}

void board_load_cpu(Board *b, const char *path)
{
	FILE *f = fopen(path, "rb");
	if (!f) {
		fprintf(stderr, "pacman-c: cannot open CPU image %s\n", path);
		exit(1);
	}
	memset(b->rom, 0xFF, sizeof b->rom);
	size_t n = fread(b->rom, 1, sizeof b->rom, f);
	int extra = fgetc(f);
	fclose(f);
	if (n != sizeof b->rom || extra != EOF) {
		fprintf(stderr, "pacman-c: %s must be exactly 16384 bytes\n", path);
		exit(1);
	}
	board_reset(b);
}

void board_reset(Board *b)
{
	memset(b->mem, 0, sizeof b->mem);
	memcpy(b->mem + 0x4000, b->corpus.reset_ram, 0x1000);
	memset(b->spr2, 0, sizeof b->spr2);
	memset(b->latch, 0, sizeof b->latch);
	memset(b->audio.reg, 0, sizeof b->audio.reg);
	memset(b->audio.counter, 0, sizeof b->audio.counter);
	b->frames_since_kick = 0;
	b->irq_seen = 0;
	b->stop = 0;
	b->rand_state = b->rand_seed;
	b->irq_vector = 0;
	b->cpu = (Registers){0};
	SP = IX = IY = AF = BC = DE = HL = 0xFFFF;
	b->cpu.af2 = b->cpu.bc2 = b->cpu.de2 = b->cpu.hl2 = 0xFFFF;
	b->ei_delay = b->prefix = b->halted = 0;
}

void missing_routine(Board *b)
{
	snprintf(b->corpus.mismatch_msg, sizeof b->corpus.mismatch_msg,
		 "frame %u missing C entry $%04X (SP $%04X)", b->frame_index, PC, SP);
	b->mismatch = 1;
}

/* The vector programmed at port zero selects self-test or the game ISR.
 * HALT and EI have distinct boundaries, including when the budget expires
 * on the last cycle of HALT itself. */
static void interrupt(Board *b)
{
	b->irq_seen = 1;
	b->cpu.iff1 = b->cpu.iff2 = 0;
	b->halted = b->cpu.halt_line = 0;
	refresh(b, 1);
	push(b, PC);
	PC = WZ = read16(b, (uint16_t)((b->cpu.i << 8) | b->irq_vector));
	b->cycles_left -= 19;
}

static void run_frame(Board *b)
{
	if (b->latch[0])
		b->cpu.int_line = 1;

	while (b->cycles_left > 0 && !b->stop && !b->mismatch) {
		if (interrupt_ready(b)) {
			interrupt(b);
			continue;
		}
		if (b->halted) {
			b->cpu.halt_line = 1;
			refresh(b, (unsigned)(b->cycles_left + 3) / 4);
			b->cycles_left = 0;
			break;
		}
		if (PC < 0x4000 && native[PC]) {
			native[PC](b);
			continue;
		}
#ifdef MIXED
		reference_run(b);
#else
		missing_routine(b);
#endif
	}
}

void board_frame(Board *b)
{
	b->irq_seen = 0;
	b->stop = 0;
	b->cur.nreads = 0;
	b->cur.stop = LIFT_STOP_BUDGET;
	b->cycles_left = LIFT_CYCLES_PER_FRAME;
	b->corpus.mismatch_msg[0] = 0;
	if (b->corpus.replaying) {
		if (b->frame_index >= b->corpus.play_count) {
			b->mismatch = 1;
			snprintf(b->corpus.mismatch_msg, sizeof b->corpus.mismatch_msg,
				 "frame %u past end of trace", b->frame_index);
			return;
		}
		if (corpus_begin_frame(b) != 0) {
			b->mismatch = 1;
			return;
		}
	}

	run_frame(b);
	if (b->mismatch)
		return;
	b->cur.stop = b->stop ? LIFT_STOP_IDLE : LIFT_STOP_BUDGET;
	corpus_note_frame(b);

	if (b->frames_since_kick < 0xFFFFFFFFu)
		b->frames_since_kick++;
	int kick_reset = b->frames_since_kick >= LIFT_WATCHDOG_FRAMES;
	b->frame_index++;
	if (kick_reset)
		board_reset(b);
}
