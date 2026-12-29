/* The main task list: the game queues tasks and the loop at $238D runs
 * them between interrupts. Also the start-up code at $234B. */
#include "game.h"

#include <stdio.h>
#include <string.h>

void game_reset(Board *b)
{
	memset(b->mem, 0, sizeof b->mem);
	memset(b->spr2, 0, sizeof b->spr2);
	memset(b->latch, 0, sizeof b->latch);
	memset(b->audio.reg, 0, sizeof b->audio.reg);
	memset(b->audio.counter, 0, sizeof b->audio.counter);
	b->frames_since_kick = 0;
	b->started = b->restart = false;
	b->rand_state = b->rand_seed;
}

/* $234B. Start from a cleared board with an empty foreground queue.
 * The display and sound devices stay open across a service restart. */
static void game_start(Board *b)
{
	game_reset(b);
	clear_screen(b, 0);
	b->ram.task_tail = b->ram.task_head = MAIN_TASK_LIST;
	memset(b->ram.tasks, 0xff, sizeof b->ram.tasks);
	board_mem_write(b, IRQ_ENABLE, 1);
	b->started = true;
}

/* A tick ends when the foreground queue is empty. Drawing a new
 * board is a single operation even when it spans several refreshes
 * on the cabinet. */
bool run_next_task(Board *b)
{
	Task task;
	if (!take_task(b, &task))
		return false;
	/* Foreground table at $23A8. Only seven tasks take an argument. */
	switch (task.id) {
	case TASK_CLEAR_SCREEN: clear_screen(b, task.param); break;
	case TASK_MAZE_COLORS: maze_colors(b, task.param); break;
	case TASK_DRAW_MAZE: draw_maze(b); break;
	case TASK_DRAW_PILLS: draw_pills(b); break;
	case TASK_PLACE_ACTORS: place_actors(b, task.param); break;
	case TASK_HOUSE_TIMER: house_timer(b, task.param); break;
	case TASK_CLEAR_COLORS: clear_colors(b); break;
	case TASK_DEMO_MODE: demo_mode(b); break;
	case TASK_RED_TARGET: aim_red(b); break;
	case TASK_PINK_TARGET: aim_pink(b); break;
	case TASK_BLUE_TARGET: aim_blue(b); break;
	case TASK_ORANGE_TARGET: aim_orange(b); break;
	case TASK_RED_FLEE: flee_red(b); break;
	case TASK_PINK_FLEE: flee_pink(b); break;
	case TASK_BLUE_FLEE: flee_blue(b); break;
	case TASK_ORANGE_FLEE: flee_orange(b); break;
	case TASK_DIFFICULTY: load_difficulty(b, task.param); break;
	case TASK_CLEAR_ACTORS: clear_actors(b); break;
	case TASK_RESET_PILLS: reset_pills(b); break;
	case TASK_ERASE_PILLS: erase_pills(b); break;
	case TASK_DIP_SWITCHES: read_dip_switches(b); break;
	case TASK_PILL_BITMAP: pill_bitmap(b); break;
	case TASK_NEXT_LEVEL_STATE: advance_level_state(b); break;
	case TASK_DEMO_STEER: demo_steer(b); break;
	case TASK_DRAW_SCORES: draw_scores(b); break;
	case TASK_ADD_SCORE: add_score(b, task.param); break;
	case TASK_LIVES_ROW: draw_lives_row(b); break;
	case TASK_FRUIT_ROW: draw_fruit_row(b); break;
	case TASK_TEXT: draw_message(b, task.param); break;
	case TASK_CREDITS: show_credits(b); break;
	case TASK_CLEAR_SPRITES: clear_actor_positions(b); break;
	case TASK_BONUS_DIGITS: draw_bonus_digits(b); break;
	default:
		b->mismatch = 1;
		snprintf(b->corpus.mismatch_msg, sizeof b->corpus.mismatch_msg,
		         "frame %u invalid task $%02X", b->frame_index, task.id);
		return false;
	}
	return true;
}

/* $008D then $238D. One tick always publishes the previous sprites and
 * sound before advancing game logic and consuming foreground tasks. */
void game_tick(Board *b)
{
	if (!b->started) {
		game_start(b);
		return;
	}
	if (b->latch[0])
		vblank(b);
	if (b->restart) {
		game_start(b);
		return;
	}
	while (!b->mismatch && run_next_task(b))
		;
}
