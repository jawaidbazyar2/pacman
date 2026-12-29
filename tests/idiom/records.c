/* Exercise the public checker, including every byte on each mask boundary. */
#include "game.h"
#include <stdlib.h>

static Board board;
static void require(bool ok, const char *test)
{
	if (!ok) {
		fprintf(stderr, "record check failed: %s\n", test);
		exit(1);
	}
}

static void check_masks(void)
{
	uint8_t want[LIFT_FRAME_BYTES] = {0}, got[LIFT_FRAME_BYTES] = {0};
	char message[96];
	unsigned masked = 0;
	for (int i = 0; i < LIFT_FRAME_BYTES; i++) {
		/* The only holes in the v3 record are registers and return stack. */
		bool skip = (8 <= i && i <= 41) || (2901 <= i && i <= 3091);
		got[i] = 0xff;
		int found = corpus_diff_at(want, got, message, sizeof message);
		got[i] = 0;
		if (found != (skip ? -1 : i) || (message[0] == 0) != skip) {
			fprintf(stderr, "mask error at offset %d: %s\n", i, message);
			exit(1);
		}
		masked += skip;
	}
	require(masked == 225, "mask size");
	printf("%u bytes checked per frame, %u processor bytes excluded\n",
	       LIFT_FRAME_BYTES - masked, masked);
}

static void corrupt(int offset, const char *label)
{
	Board *b = &board;
	board_init(b);
	game_reset(b);
	board_frame(b);
	FILE *frames = tmpfile(), *inputs = tmpfile();
	require(frames && inputs, "temporary recording");
	if (offset >= 0)
		b->corpus.packed[offset] ^= 1;
	require(fwrite(b->corpus.packed, LIFT_FRAME_BYTES, 1, frames) == 1, "write frame");
	fputc(offset < 0, inputs); /* a declared read with no corresponding byte */
	fputc(0, inputs);
	rewind(inputs);
	rewind(frames);
	b->frame_index = 0;
	game_reset(b);
	b->corpus.play_count = 1;
	b->corpus.replaying = 1;
	b->corpus.frames = frames;
	b->corpus.inputs = inputs;
	board_frame(b);
	require(b->mismatch && strstr(b->corpus.mismatch_msg, label), label);
	corpus_close(b);
}

static void check_queues(void)
{
	Board *b = &board;
	board_init(b);
	game_tick(b);
	for (unsigned round = 0; round < 3; round++) {
		for (uint8_t i = 0; i < 32; ++i)
			queue_task(b, i, (uint8_t)(i + round));
		Task task;
		for (uint8_t i = 0; i < 32; ++i)
			require(take_task(b, &task) && task.id == i && task.param == i + round,
			        "task queue wrap");
		require(!take_task(b, &task), "empty queue");
	}
	for (unsigned i = 0; i < 16; ++i)
		require(queue_timed(b, TIMER(0, 1), TT_LEVEL_STATE, 0), "timer slot");
	require(!queue_timed(b, TIMER(0, 1), TT_LEVEL_STATE, 0), "timer capacity");
	clock_tick(b);
	timers_run(b);
	require(b->ram.level_state == 16, "timer expiration");
	require(queue_timed(b, TIMER(0, 1), TT_LEVEL_STATE, 0), "timer reuse");
	queue_task(b, 32, 0);
	require(!run_next_task(b) && b->mismatch, "unknown task");
	b->mismatch = 0;
	b->ram.task_tail++;
	queue_task(b, TASK_ADD_SCORE, 0);
	require(b->mismatch, "unaligned queue tail");
	b->mismatch = 0;
	b->ram.task_head = 0;
	require(!run_next_task(b) && b->mismatch, "out-of-range queue head");
}

int main(void)
{
	check_masks();
	corrupt(42, "latch");
	corrupt(50, "voice");
	corrupt(82, "watchdog");
	corrupt(84, "tile");
	corrupt(1108, "color");
	corrupt(2132 + 0x200, "game_mode");
	corrupt(2132 + 0x280, "score");
	corrupt(3140, "sprite");
	corrupt(3156, "sprpos");
	corrupt(3172, "rand");
	corrupt(-1, "truncated input");
	check_queues();
	puts("frame corruption, input truncation and queue checks passed");
	return 0;
}
