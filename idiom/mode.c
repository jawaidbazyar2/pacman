/* The game modes (power-on, attract, press start, play) and, within
 * play, the level state: start, READY, playing, death, end of board,
 * the intermissions, and game over. */
#include "game.h"

#define SOUND_ENABLE   0x5001u
#define FLIP_SCREEN  0x5003u
#define LAST_DIFFICULTY 0x14u

enum {
	TEXT_GAME_OVER = 0x05,
	TEXT_READY = 0x06,
	TEXT_PLAYER_ONE = 0x03, /* + player_number */
	TEXT_ERASE_PLAYER = 0x83,
};

/* Orient the screen for the active player at a cocktail table. */
static void flip_for_player(Board *b)
{
	WorkRam *ram = &b->ram;

	board_mem_write(b, FLIP_SCREEN, (uint8_t)(ram->player_number & ram->dip_cocktail));
}

static void wait_level_state(Board *b, uint8_t units)
{
	(void)queue_timed(b, TIMER(1, units), TT_LEVEL_STATE, 0);
}

/* $0AA6  exchange the two players' level records */
static void swap_players(Board *b)
{
	WorkRam *ram = &b->ram;
	Player saved = ram->player;
	ram->player = ram->waiting;
	ram->waiting = saved;
}

/* $0879. Both players get a fresh board with the configured lives.
 * The demo also initializes the records before its chase. */
void prepare_players(Board *b)
{
	WorkRam *ram = &b->ram;
	ram->player_number = 0;
	ram->player = (Player){
		.difficulty = ram->dip_difficulty_ptr,
		.lives_real = ram->player.lives_real,
		.lives_displayed = ram->player.lives_displayed
	};
	reset_pills(b);
	ram->waiting = ram->player;
}

/* $0899  state 1: the opening, clear the player banner. The demo
 * skips it. */
static void opening(Board *b)
{
	WorkRam *ram = &b->ram;

	if (ram->game_mode == MODE_ATTRACT) {
		ram->level_state = LEVEL_GET_READY;
		return;
	}
	queue_task(b, TASK_CLEAR_ACTORS, 0);
	queue_task(b, TASK_TEXT, TEXT_ERASE_PLAYER);
	queue_task(b, TASK_PLACE_ACTORS, 0);
	queue_task(b, TASK_HOUSE_TIMER, 0);
	queue_task(b, TASK_DIFFICULTY, 0);
	queue_task(b, TASK_LIVES_ROW, 0);
	wait_level_state(b, 0x14);
	(void)queue_timed(b, TIMER(1, 0x14), TT_CLEAR_READY, 0);
	flip_for_player(b);
	advance_level_state(b);
}

/* $08CD  state 3: play a frame until the board is clear. The rack-test
 * switch (IN0 bit 4 low) clears it at once. */
static void playing(Board *b)
{
	WorkRam *ram = &b->ram;

	if ((board_mem_read(b, IN0) & 0x10u) == 0) {
		ram->level_state = LEVEL_FLASH;
		queue_task(b, TASK_ERASE_PILLS, 0);
		return;
	}
	if (ram->player.dots_eaten == PILLS_PER_MAZE)
		ram->level_state = LEVEL_BOARD_CLEAR;
	else
		play_frame(b);
}

/* $090D  state 4: a life was lost. With two players and the other one
 * still in, show his name and GAME OVER first. */
static void life_lost(Board *b)
{
	WorkRam *ram = &b->ram;

	ram->player.died_this_level = 1;
	pill_bitmap(b);
	ram->level_state++;
	if (ram->player.lives_real != 0 || ram->two_players == 0 || ram->waiting.lives_real == 0) {
		ram->level_state++;
		return;
	}
	queue_task(b, TASK_TEXT, (uint8_t)(TEXT_PLAYER_ONE + ram->player_number));
	queue_task(b, TASK_TEXT, TEXT_GAME_OVER);
	wait_level_state(b, 0x14);
}

/* $0940  state 6: the other player's turn, the next life, or game over */
static void next_turn(Board *b)
{
	WorkRam *ram = &b->ram;

	if (ram->two_players != 0 && ram->waiting.lives_real != 0) {
		swap_players(b);
		ram->player_number ^= 1u;
		ram->level_state = LEVEL_GET_READY;
		return;
	}
	if (ram->player.lives_real != 0) {
		ram->level_state = LEVEL_GET_READY;
		return;
	}
	show_credits(b);
	queue_task(b, TASK_TEXT, TEXT_GAME_OVER);
	wait_level_state(b, 0x14);
	ram->level_state++;
}

/* $0972  state 8: back to attract */
static void game_over(Board *b)
{
	WorkRam *ram = &b->ram;

	ram->attract_state = 0;
	ram->level_state = LEVEL_NEW_GAME;
	ram->two_players = 0;
	ram->player_number = 0;
	board_mem_write(b, FLIP_SCREEN, 0);
	ram->game_mode = MODE_ATTRACT;
}

/* $0988  state 9: draw the board and show READY. The demo shows
 * GAME OVER and the credits too. */
static void get_ready(Board *b)
{
	WorkRam *ram = &b->ram;

	queue_task(b, TASK_CLEAR_SCREEN, 1);
	queue_task(b, TASK_MAZE_COLORS, 1);
	queue_task(b, TASK_DRAW_MAZE, 0);
	queue_task(b, TASK_CLEAR_ACTORS, 0);
	queue_task(b, TASK_ERASE_PILLS, 0);
	queue_task(b, TASK_DRAW_PILLS, 0);
	queue_task(b, TASK_PLACE_ACTORS, 0);
	queue_task(b, TASK_HOUSE_TIMER, 0);
	queue_task(b, TASK_DIFFICULTY, 0);
	queue_task(b, TASK_LIVES_ROW, 0);
	queue_task(b, TASK_TEXT, TEXT_READY);
	if (ram->game_mode != MODE_PLAY) {
		queue_task(b, TASK_TEXT, TEXT_GAME_OVER);
		queue_task(b, TASK_CREDITS, 0);
	}
	wait_level_state(b, 0x14);
	if (ram->game_mode != MODE_ATTRACT)
		(void)queue_timed(b, TIMER(1, 0x14), TT_CLEAR_READY, 0);
	flip_for_player(b);
	advance_level_state(b);
}

/* $09D8  state 12: the board is clear; pause */
static void board_clear(Board *b)
{
	WorkRam *ram = &b->ram;

	wait_level_state(b, 0x14);
	ram->level_state++;
	ram->effect[1].requests = 0;
	ram->effect[2].requests = 0;
}

/* $09EA  states 14-28: flash the walls white (2) and back (0) */
static void flash_maze(Board *b, uint8_t color)
{
	WorkRam *ram = &b->ram;
	unsigned g;

	queue_task(b, TASK_MAZE_COLORS, color);
	wait_level_state(b, 2);
	for (g = ACT_RED; g <= ACT_ORANGE; g++) {
		ram->pos[g].y = 0;
		ram->pos[g].x = 0;
	}
	ram->level_state++;
}

/* $0A0E  state 30: clear the board for the next one */
static void clear_board(Board *b)
{
	queue_task(b, TASK_CLEAR_SCREEN, 1);
	queue_task(b, TASK_CLEAR_COLORS, 0);
	queue_task(b, TASK_CLEAR_ACTORS, 0);
	queue_task(b, TASK_ERASE_PILLS, 0);
	queue_task(b, TASK_PLACE_ACTORS, 1);
	queue_task(b, TASK_HOUSE_TIMER, 1);
	queue_task(b, TASK_DIFFICULTY, 0x13);
	wait_level_state(b, 3);
	b->ram.level_state++;
}

/* $0A2C  state 32: the intermission after boards 2, 5, 9, 13, and 17.
 * Other boards skip state 33. */
static void intermission(Board *b)
{
	static const uint8_t act_after[0x15] = {
		0, 1, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 0
	};
	WorkRam *ram = &b->ram;
	uint8_t level = ram->player.level_number < 0x14 ? ram->player.level_number : 0x14;

	ram->effect[1].requests = 0;
	ram->effect[2].requests = 0;
	if (act_after[level] != 0) {
		ram->wave[0].requests = ram->wave[1].requests = SONG_INTERMISSION;
		intermission_step(b, act_after[level]);
		return;
	}
	/* $0A6F */
	ram->level_state = (uint8_t)(ram->level_state + 2u);
	ram->wave[0].requests = 0;
	ram->wave[1].requests = 0;
}

/* $0A7C  state 34: next board. The difficulty pointer stops at the
 * last row. */
static void next_board(Board *b)
{
	WorkRam *ram = &b->ram;
	ram->wave[0].requests = ram->wave[1].requests = 0;
	Player *player = &ram->player;
	player->fruit1_released = player->fruit2_released = 0;
	player->dots_eaten = player->died_this_level = 0;
	memset(player->exit_count, 0, sizeof player->exit_count);
	reset_pills(b);
	advance_level_state(b);
	player->level_number++;
	if (rom8(b, player->difficulty) != LAST_DIFFICULTY)
		player->difficulty++;
}

/* $06BE  one step of the level state ($06C2 table). The states with no
 * case are waits for a timed task to advance the state. */
void level_step(Board *b)
{
	uint8_t state = b->ram.level_state;

	switch (state) {
	case LEVEL_NEW_GAME:
		prepare_players(b);
		advance_level_state(b);
		break;
	case LEVEL_OPENING: opening(b); break;
	case LEVEL_PLAYING: playing(b); break;
	case LEVEL_LIFE_LOST: life_lost(b); break;
	case LEVEL_NEXT_TURN: next_turn(b); break;
	case LEVEL_GAME_OVER: game_over(b); break;
	case LEVEL_GET_READY: case LEVEL_NEXT_READY: get_ready(b); break;
	case LEVEL_GO: case LEVEL_NEXT_GO: /* $09D2 */
		b->ram.level_state = LEVEL_PLAYING;
		break;
	case LEVEL_BOARD_CLEAR: board_clear(b); break;
	case LEVEL_FLASH: case LEVEL_FLASH + 4: case LEVEL_FLASH + 8: case LEVEL_FLASH + 12:
		flash_maze(b, 2);
		break;
	case LEVEL_FLASH_BACK: case LEVEL_FLASH_BACK + 4: case LEVEL_FLASH_BACK + 8:
	case LEVEL_FLASH_BACK + 12:
		flash_maze(b, 0);
		break;
	case LEVEL_CLEAR_BOARD: clear_board(b); break;
	case LEVEL_INTERMISSION: intermission(b); break;
	case LEVEL_NEXT_BOARD: next_board(b); break;
	default: break;
	}
}

/* $03D4. Queue startup work only once while the display is cleared. */
static void power_on(Board *b)
{
	WorkRam *ram = &b->ram;

	if (ram->power_on_state != 0)
		return;
	queue_task(b, TASK_CLEAR_SCREEN, 0);
	queue_task(b, TASK_CLEAR_COLORS, 0);
	queue_task(b, TASK_MAZE_COLORS, 0);
	queue_task(b, TASK_DIP_SWITCHES, 0);
	queue_task(b, TASK_DRAW_SCORES, 0);
	queue_task(b, TASK_PLACE_ACTORS, 0);
	queue_task(b, TASK_CLEAR_SPRITES, 0);
	queue_task(b, TASK_DEMO_MODE, 0);
	ram->power_on_state++;
	board_mem_write(b, SOUND_ENABLE, 1);
}

/* $03FE  attract, until a credit moves the game to press-start */
static void attract(Board *b)
{
	WorkRam *ram = &b->ram;

	show_credits(b);
	if (ram->credits == 0) {
		attract_step(b);
		return;
	}
	ram->level_state = LEVEL_NEW_GAME;
	ram->attract_state = 0;
	ram->game_mode++;
}

/* $03C8  one step of the game mode */
void game_mode_step(Board *b)
{
	switch (b->ram.game_mode) {
	case MODE_POWER_ON: power_on(b); break;
	case MODE_ATTRACT: attract(b); break;
	case MODE_PRESS_START: press_start(b); break;
	case MODE_PLAY: level_step(b); break;
	default: break; /* the ROM's table has only four modes */
	}
}
