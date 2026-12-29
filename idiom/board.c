/* Host setup and frame recording. */
#include "game.h"

#include <stdlib.h>
#include <stdio.h>

void board_init(Board *b)
{
	memset(b, 0, sizeof *b);
	b->corpus.dsw1 = LIFT_DSW1_DEFAULT;
	b->rand_seed = LIFT_RAND_SEED;
}

void board_load_rom(Board *b, const char *path)
{
	FILE *f = fopen(path, "rb");
	if (!f) {
		fprintf(stderr, "pacman-idiom: cannot open game data %s\n", path);
		exit(1);
	}
	memset(b->rom, 0xFF, sizeof b->rom);
	size_t n = fread(b->rom, 1, sizeof b->rom, f);
	int extra = fgetc(f);
	fclose(f);
	if (n != sizeof b->rom || extra != EOF) {
		fprintf(stderr, "pacman-idiom: %s must be exactly 16384 bytes\n", path);
		exit(1);
	}
	game_reset(b);
}

void board_frame(Board *b)
{
	b->cur.nreads = 0;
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

	game_tick(b);
	if (b->mismatch)
		return;
	corpus_note_frame(b);

	if (b->frames_since_kick < 0xFFFFFFFFu)
		b->frames_since_kick++;
	int kick_reset = b->frames_since_kick >= LIFT_WATCHDOG_FRAMES;
	b->frame_index++;
	if (kick_reset)
		game_reset(b);
}
