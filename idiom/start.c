/* $05E5  game mode 2: waiting for a start button, then the game intro.
 * start_state selects the step. */
#include "game.h"

#define IN1_START1    0x20u /* active low */
#define IN1_START2    0x40u
#define MSG_PUSH_1P   0x08u /* "PUSH START BUTTON", 1 player only */
#define MSG_PUSH_1OR2 0x09u

/* Spend one credit, borrowing a ten when the units digit is zero. */
static uint8_t spend_credit(uint8_t credits)
{
	return (uint8_t)(credits - ((credits & 0x0fu) ? 1u : 7u));
}

/* Step 0. Queue the start prompt and optional bonus-life text. */
static void draw_prompt(Board *b, WorkRam *ram)
{
	show_credits(b);
	queue_task(b, TASK_CLEAR_SCREEN, 0x01);
	queue_task(b, TASK_MAZE_COLORS, 0x00);
	queue_task(b, TASK_TEXT, 0x07);
	queue_task(b, TASK_TEXT, 0x0B);
	queue_task(b, TASK_CLEAR_SPRITES, 0x00);
	ram->start_state++;
	ram->start_button_wait = 1;
	if (ram->dip_bonus_life == 0xFF)
		return;
	queue_task(b, TASK_TEXT, 0x0A);
	queue_task(b, TASK_BONUS_DIGITS, 0x00);
}

/* Charge the credits (unless free play) and start the intro tune. */
static void begin_game(Board *b, WorkRam *ram)
{
	if (ram->dip_coins_per_credit != 0) {
		uint8_t credits = ram->credits;

		if (ram->two_players != 0)
			credits = spend_credit(credits);
		ram->credits = spend_credit(credits);
		show_credits(b);
	}
	ram->start_state++;
	ram->start_button_wait = 0;
	ram->wave[0].requests = ram->wave[1].requests = SONG_START;
}

/* Step 1: wait for a start button. One credit allows player 1 only. */
static void wait_start(Board *b, WorkRam *ram)
{
	uint8_t in1;

	show_credits(b);
	draw_message(b, ram->credits == 1 ? MSG_PUSH_1P : MSG_PUSH_1OR2);
	in1 = board_mem_read(b, IN1);
	if (ram->credits != 1 && (in1 & IN1_START2) == 0) {
		ram->two_players = 1;
		begin_game(b, ram);
	} else if ((in1 & IN1_START1) == 0) {
		ram->two_players = 0;
		begin_game(b, ram);
	}
}

/* Step 2: queue the playfield, set up lives, and wait for the tune. */
static void set_up_game(Board *b, WorkRam *ram)
{
	queue_task(b, TASK_CLEAR_SCREEN, 0x01);
	queue_task(b, TASK_MAZE_COLORS, 0x01);
	queue_task(b, TASK_DRAW_MAZE, 0x00);
	queue_task(b, TASK_RESET_PILLS, 0x00);
	queue_task(b, TASK_DRAW_PILLS, 0x00);
	queue_task(b, TASK_TEXT, 0x03);
	queue_task(b, TASK_TEXT, 0x06);
	queue_task(b, TASK_DRAW_SCORES, 0x00);
	queue_task(b, TASK_FRUIT_ROW, 0x00);
	ram->player.level_number = 0;
	ram->player.lives_real = ram->dip_lives;
	ram->player.lives_displayed = ram->dip_lives;
	queue_task(b, TASK_LIVES_ROW, 0x00);
	if (queue_timed(b, TIMER(1, 0x17), TT_PLAY_STATE, 0)) {
		ram->start_state++;
	} else if (!b->mismatch) {
		/* Cabinet quirk at $069F. With all 16 timers in use the
		 * increment lands on the next task ID, leaving start pending. */
		unsigned tail = (ram->task_tail - MAIN_TASK_LIST) / sizeof(Task);
		ram->tasks[tail].id++;
	}
}

/* Step 4: show one life fewer (the one in play) and start the game. */
static void start_play(Board *b, WorkRam *ram)
{
	ram->player.lives_displayed--;
	draw_lives_row(b);
	ram->start_state = 0;
	ram->attract_state = 0;
	ram->level_state = 0;
	ram->game_mode++;
}

void press_start(Board *b)
{
	WorkRam *ram = &b->ram;

	switch (ram->start_state) {
	case 0:
		draw_prompt(b, ram);
		break;
	case 1:
		wait_start(b, ram);
		break;
	case 2:
		set_up_game(b, ram);
		break;
	case 4:
		start_play(b, ram);
		break;
	default:
		/* Step 3 waits for the timer. */
		break;
	}
}
