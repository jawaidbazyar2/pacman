/* Character introductions, the power-pill demonstration and autoplay. */
#include "game.h"

enum {
	HEADING = 0x0c, PILL_LEGEND = 0x11, POWER_LEGEND = 0x12, COPYRIGHT = 0x13,
	LEGEND = 26, SET_CHASE = 28, RELEASE_RED = 30, AUTOPLAY = 35
};

/* $05BF. Each portrait is a two-column, three-row picture. */
static void draw_portrait(Board *b, unsigned ghost)
{
	uint16_t start = (uint16_t)(0x4304 + 3 * ghost);
	for (unsigned col = 0; col < 2; ++col) {
		for (unsigned row = 0; row < 3; ++row) {
			uint16_t cell = (uint16_t)(start + 32 * col + row);
			board_mem_write(b, cell, (uint8_t)(0xb1 + 2 * row - col));
			board_mem_write(b, (uint16_t)(cell + 0x400), (uint8_t)(1 + 2 * ghost));
		}
	}
}

/* $0585, $0593. Odd states wait for a timer before showing the next line. */
static void show_line(Board *b, uint8_t text, uint8_t delay)
{
	queue_task(b, TASK_TEXT, text);
	queue_timed(b, TIMER(1, delay), TT_ATTRACT_STATE, 0);
	advance_attract_state(b);
}

/* $045F-$04D3. Each ghost gets a portrait, a description and a nickname.
 * The cabinet option selects the second message in each pair. */
static void introduce(Board *b, uint8_t state)
{
	static const uint8_t description[] = {0x14, 0x16, 0x33, 0x35};
	static const uint8_t name[] = {0x0d, 0x0f, 0x2f, 0x31};
	if (state == 0) {
		queue_task(b, TASK_CLEAR_SCREEN, 1);
		queue_task(b, TASK_MAZE_COLORS, 0);
		queue_task(b, TASK_PLACE_ACTORS, 0);
		queue_task(b, TASK_CLEAR_SPRITES, 0);
		show_line(b, HEADING, 10);
		return;
	}
	unsigned ghost = (state - 2u) / 6u;
	unsigned part = (state - 2u) % 6u;
	if (part == 0) {
		draw_portrait(b, ghost);
		show_line(b, HEADING, 10);
	} else {
		uint8_t id = part == 2 ? description[ghost] : name[ghost];
		show_line(b, (uint8_t)(id + b->ram.ghost_names_mode), state == 24 ? 10 : 5);
	}
}

/* $0506. Invisible walls constrain the actors to the horizontal chase lane. */
void chase_lane(Board *b)
{
	for (uint16_t column = 0x4040; column < 0x43c0; column += 32) {
		board_mem_write(b, (uint16_t)(column + 17), 0xfc);
		board_mem_write(b, (uint16_t)(column + 19), 0xfc);
	}
}

/* $04E0. Set up the chase without advancing the demo's level state. */
static void set_chase(Board *b)
{
	show_line(b, COPYRIGHT, 10);
	prepare_players(b);
	queue_task(b, TASK_CLEAR_ACTORS, 0);
	queue_task(b, TASK_HOUSE_TIMER, 1);
	queue_task(b, TASK_DIFFICULTY, 20);
	queue_task(b, TASK_PLACE_ACTORS, 1);
	b->ram.player.lives_real = 1;
	b->ram.two_players = 0;
	b->ram.player.lives_displayed = 0;
	board_mem_write(b, 0x4332, TILE_ENERGIZER);
	chase_lane(b);
}

/* $05A5. Energizing the title chase changes the demo's desired step. */
void reverse_pac(Board *b)
{
	WorkRam *ram = &b->ram;
	if (!ram->reverse[ACT_PAC])
		return;
	ram->reverse[ACT_PAC] = 0;
	ram->pac_wanted_dir = ram->dir[ACT_PAC] ^ 2;
	ram->next_step[ACT_PAC] = dir_step(b, ram->pac_wanted_dir);
}

/* $051C-$057B. The actors enter in procession. After the fourth ghost's
 * points disappear, the title hands control to the normal level logic. */
static void chase(Board *b, uint8_t state)
{
	static const uint8_t release_column[] = {0x21, 0x20, 0x22, 0x24};
	WorkRam *ram = &b->ram;
	if (state < PACMAN_CHASE_SCENE) {
		unsigned ghost = state - RELEASE_RED;
		unsigned lead = ghost == ACT_RED ? ACT_PAC : ACT_RED;
		if (ram->tile[lead].x == release_column[ghost]) {
			ram->substate[ghost] = HOUSE_OUT;
			advance_attract_state(b);
			return;
		}
	} else if (ram->ghosts_killed_count + ram->killed_ghost_anim == 6) {
		advance_attract_state(b);
		return;
	}
	play_pass(b);
	play_pass(b);
	ghost_anim_tick(b);
	flash_power_pills(b);
	color_eyes(b);
	reverse_pac(b);
	for (int g = ACT_RED; g <= ACT_ORANGE; ++g)
		check_reversal(b, g);
}

/* $0413. The title sequence shares the same clock and actors as play. */
void attract_step(Board *b)
{
	uint8_t state = b->ram.attract_state;
	if (state < RELEASE_RED && (state & 1))
		return;
	if (state < LEGEND)
		introduce(b, state);
	else if (state == LEGEND) {
		queue_task(b, TASK_TEXT, PILL_LEGEND);
		show_line(b, POWER_LEGEND, 10);
	} else if (state == SET_CHASE)
		set_chase(b);
	else if (state < AUTOPLAY)
		chase(b, state);
	else
		level_step(b);
}
