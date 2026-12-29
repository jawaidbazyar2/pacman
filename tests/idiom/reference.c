/* Two independent phase 2 boards. The first verifies the original arcade
 * recording with its original timing. The second starts at the game's
 * initialization routine and drains the entire task list each tick.
 * Only the physical switches pass from the first board to the second. */
#include "arcade.h"
#include "machine.h"
#include "game/routines.h"

static Board arcade, game;

static void start(Board *b)
{
	board_reset(b);
	b->cpu.pc = j_234b_addr;
	b->irq_seen = 1; /* stop on the first idle poll */
	b->cycles_left = 1000000;
}

static int run_tick(Board *b, const Session *s)
{
	b->cur.nreads = 0;
	if (b->frame_index == 0)
		start(b);
	else {
		b->input.clear_in0 = (uint8_t)~s->port[0];
		b->input.clear_in1 = (uint8_t)~s->port[1];
		b->stop = 0;
		b->cycles_left = 1000000; /* guard against failure to reach idle */
		push(b, j_238d_addr);
		b->cpu.pc = j_008d_addr;
	}
	bool restarted = false;
	while (!b->stop && b->cycles_left > 0 && !b->mismatch) {
		if (b->cpu.pc == 0 && !restarted) {
			restarted = true;
			start(b);
		}
		if (b->cpu.pc >= 0x4000 || !native[b->cpu.pc])
			break;
		native[b->cpu.pc](b);
	}
	if (!b->stop || restarted != s->service || b->mismatch) {
		fprintf(stderr, "frame %u: failed to reach idle at $%04x %s\n",
		        b->frame_index, b->cpu.pc, b->corpus.mismatch_msg);
		return 1;
	}
	b->cur.stop = LIFT_STOP_IDLE;
	corpus_note_frame(b);
	b->frame_index++;
	b->frames_since_kick++;
	return b->mismatch;
}

int main(int argc, char **argv)
{
	if (argc != 3) {
		fprintf(stderr, "usage: %s SOURCE OUTPUT\n", argv[0]);
		return 1;
	}
	board_init(&arcade);
	board_init(&game);
	board_load_cpu(&arcade, "build/pacman.bin");
	board_load_cpu(&game, "build/pacman.bin");
	if (corpus_open_replay(&arcade, argv[1]))
		return 1;
	game.corpus.dsw1 = arcade.corpus.dsw1;
	if (corpus_open_record(&game, argv[2]))
		return 1;
	Session session;
	int status;
	while ((status = next_tick(&arcade, &session)) > 0)
		if (run_tick(&game, &session))
			return 1;
	corpus_close(&arcade);
	corpus_close(&game);
	if (status < 0)
		return 1;
	printf("%s: %u arcade frames verified, %u completed game ticks\n",
	       argv[1], arcade.frame_index, game.frame_index);
	return 0;
}
