/* The cabinet bus. Video cells are mirrored, switches are active low,
 * and the sound registers keep only their low four bits. */
#include "game.h"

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

uint8_t board_mem_read(Board *b, uint16_t addr)
{
	if ((addr & 0x4000) == 0)
		return b->rom[addr & 0x3FFF];

	uint16_t a = (uint16_t)(addr & (uint16_t)~0xA000u);
	if (a >= 0x4000 && a <= 0x47FF)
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

void board_mem_write(Board *b, uint16_t addr, uint8_t data)
{
	if ((addr & 0x4000) == 0)
		return;

	uint16_t a = (uint16_t)(addr & (uint16_t)~0xA000u);
	if (a >= 0x4000 && a <= 0x47FF) {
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
		b->latch[a & 7] = (uint8_t)(data & 1);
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
