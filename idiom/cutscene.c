/* The special sprites for the three intermissions. */
#include "game.h"

/* At tile column $3D Pac-Man's sprite goes black. */
static void hide_pac_at_edge(WorkRam *ram)
{
	if (ram->tile[ACT_PAC].x == 0x3D)
		ram->sprite[SPR_PAC].color = 0;
}

/* $162D  second-cutscene sprite codes */
void cutscene2_sprites(Board *b)
{
	WorkRam *ram = &b->ram;
	uint8_t state = ram->cutscene2_state;

	if (state == 0)
		return;
	hide_pac_at_edge(ram);
	if (state < 0x0A)
		return;
	ram->sprite[SPR_RED].code = state < 0x0C ? 0x32 : 0x33;
	ram->sprite[SPR_RED].color = 0x1D;
}

/* $039D  first cutscene, from state 5: the big Pac-Man is four sprites
 * (pink, blue, orange, fruit) in a square around Pac-Man's position. */
void cutscene1_positions(Board *b)
{
	WorkRam *ram = &b->ram;
	uint8_t y = ram->pos[ACT_PAC].y;
	uint8_t x = (uint8_t)(ram->pos[ACT_PAC].x + 8u);

	if (ram->cutscene1_state < 5)
		return;
	ram->pos[ACT_ORANGE].y = y;
	ram->fruit_pos.y = y;
	ram->pos[ACT_PINK].y = (uint8_t)(y - 0x10u);
	ram->pos[ACT_BLUE].y = (uint8_t)(y - 0x10u);
	ram->pos[ACT_PINK].x = x;
	ram->pos[ACT_ORANGE].x = x;
	ram->pos[ACT_BLUE].x = (uint8_t)(x - 0x10u);
	ram->fruit_pos.x = (uint8_t)(x - 0x10u);
}

/* $1652  third-cutscene sprite codes */
void cutscene3_sprites(Board *b)
{
	WorkRam *ram = &b->ram;
	uint8_t state = ram->cutscene3_state;
	uint8_t code;

	if (state == 0)
		return;
	hide_pac_at_edge(ram);
	ram->sprite[SPR_RED].code = (uint8_t)(ram->ghost_anim_phase + 8u);
	if (state < 3)
		return;
	code = (uint8_t)(((ram->pos[ACT_RED].x & 0x08u) >> 3) + 0x0Au);
	ram->sprite[SPR_FRUIT].code = code;
	ram->sprite[SPR_RED].code = (uint8_t)(code + 2u);
	ram->sprite[SPR_FRUIT].color = 0x1E;
}

/* $15E6  first cutscene, from state 5: the big Pac-Man's four quarters.
 * The frame follows his X position. Pac-Man's own sprite is hidden. */
void cutscene1_sprites(Board *b)
{
	WorkRam *ram = &b->ram;
	uint8_t phase;
	uint8_t tile;

	if (ram->cutscene1_state < 5)
		return;
	phase = (uint8_t)(ram->pos[ACT_PAC].x & 0x0Fu);
	tile = phase >= 0x0C ? 0x18 : phase >= 0x08 ? 0x14 : phase >= 0x04 ? 0x10 : 0x14;
	ram->sprite[SPR_PINK].code = tile;
	ram->sprite[SPR_BLUE].code = (uint8_t)(tile + 1u);
	ram->sprite[SPR_ORANGE].code = (uint8_t)(tile + 2u);
	ram->sprite[SPR_FRUIT].code = (uint8_t)(tile + 3u);
	ram->sprite[SPR_PAC].code = 0x3F;
	ram->sprite[SPR_PINK].color = 0x16;
	ram->sprite[SPR_BLUE].color = 0x16;
	ram->sprite[SPR_ORANGE].color = 0x16;
	ram->sprite[SPR_FRUIT].color = 0x16;
}

/* $2130-$213F. Some scenes leave Pac-Man offscreen while Blinky catches up. */
static void run_pac(Board *b)
{
	move_pac(b);
	move_pac(b);
}

static void chase(Board *b, bool with_pac)
{
	if (with_pac)
		run_pac(b);
	move_ghost(b, ACT_RED);
	move_ghost(b, ACT_RED);
	ghost_anim_tick(b);
}

static void release_blinky(Board *b)
{
	b->ram.substate[ACT_RED] = HOUSE_OUT;
	b->ram.cruise_elroy_2 = 1;
}

/* $2192 and $22FE. Pause before changing boards. */
static void end_chase(Board *b)
{
	queue_timed(b, TIMER(1, 5), TT_LEVEL_STATE, 0);
	advance_level_state(b);
}

/* $2108. Blinky chases Pac-Man off the edge, then flees from a giant
 * Pac-Man. A timed task ends the pause at the turnaround. */
static void giant_pac(Board *b)
{
	WorkRam *ram = &b->ram;
	uint8_t pac = ram->tile[ACT_PAC].x;
	uint8_t red = ram->tile[ACT_RED].x;
	switch (ram->cutscene1_state) {
	case 0:
		if (pac != 0x21) {
			chase(b, true);
			return;
		}
		release_blinky(b);
		chase_lane(b);
		break;
	case 1:
		if (pac != 0x1e) {
			chase(b, true);
			return;
		}
		break;
	case 2:
		if (red != 0x1e) {
			chase(b, false);
			return;
		}
		frighten_ghosts(b);
		ram->effect[1].requests = ram->effect[2].requests = 0;
		reverse_pac(b);
		ram->step[ACT_PAC] = ram->next_step[ACT_PAC];
		ram->dir[ACT_PAC] = ram->pac_wanted_dir;
		queue_timed(b, TIMER(1, 5), TT_CUTSCENE1, 0);
		break;
	case 3:
		return;
	case 4:
		if (red != 0x2f) {
			chase(b, false);
			return;
		}
		break;
	case 5:
		if (red != 0x3d) {
			chase(b, true);
			return;
		}
		break;
	case 6:
		run_pac(b);
		if (ram->tile[ACT_PAC].x == 0x3d) {
			ram->cutscene1_state = 0;
			end_chase(b);
		}
		return;
	}
	advance_cutscene1(b);
}

/* $21C2-$227B. The nail occupies two cells until the sheet stretches. */
static void nail(Board *b, uint8_t tile)
{
	enum { NAIL = 0x41d2 };
	if (tile == 0x60) {
		draw_block(b, NAIL + 0x400, 1);
		chase_lane(b);
	}
	board_mem_write(b, NAIL, tile);
	board_mem_write(b, NAIL + 1, (uint8_t)(tile + 1));
	if (tile >= 0x64) {
		board_mem_write(b, NAIL + 32, tile == 0x6c ? TILE_BLANK : (uint8_t)(tile + 2));
		board_mem_write(b, NAIL + 33, tile == 0x6c ? TILE_BLANK : (uint8_t)(tile + 3));
	}
}

/* $219E. Blinky catches his sheet on a nail. While it stretches he
 * moves once per tick instead of twice. The pauses are timed tasks. */
static void torn_sheet(Board *b)
{
	WorkRam *ram = &b->ram;
	uint8_t state = ram->cutscene2_state;
	uint8_t x = ram->pos[ACT_RED].x;
	switch (state) {
	case 0:
		nail(b, 0x60);
		queue_timed(b, TIMER(1, 3), TT_CUTSCENE2, 0);
		break;
	case 2:
		if (ram->tile[ACT_PAC].x != 0x2c) {
			chase(b, true);
			return;
		}
		release_blinky(b);
		break;
	case 3:
		if (x != 0x77 && x != 0x78) {
			chase(b, true);
			return;
		}
		ram->elroy2_speed = (SpeedPattern){0x2084, 0x2084};
		break;
	case 4: case 5: case 6: case 7: {
		static const uint8_t snag_at[] = {0x78, 0x7b, 0x7e, 0x80};
		static const uint8_t tiles[] = {0x62, 0x64, 0x68};
		if (x != snag_at[state - 4]) {
			run_pac(b);
			move_ghost(b, ACT_RED);
			ghost_anim_tick(b);
			return;
		}
		if (state == 7)
			queue_timed(b, TIMER(1, 15), TT_CUTSCENE2, 0);
		else
			nail(b, tiles[state - 4]);
		break;
	}
	case 9:
		ram->pos[ACT_RED].x += 2;
		nail(b, 0x6c);
		queue_timed(b, TIMER(1, 10), TT_CUTSCENE2, 0);
		break;
	case 11:
		queue_timed(b, TIMER(1, 20), TT_CUTSCENE2, 0);
		break;
	case 13:
		ram->cutscene2_state = 0;
		ram->level_state = LEVEL_NEXT_BOARD;
		return;
	default:
		return;
	}
	advance_cutscene2(b);
}

/* $2297. Blinky returns without the sheet. A second sprite attached
 * to him occupies the otherwise unused fruit slot. */
static void bare_ghost(Board *b)
{
	WorkRam *ram = &b->ram;
	Coord *red = &ram->pos[ACT_RED];
	switch (ram->cutscene3_state) {
	case 0:
		if (ram->tile[ACT_PAC].x != 0x25) {
			chase(b, true);
			return;
		}
		release_blinky(b);
		chase_lane(b);
		break;
	case 1:
		if (red->x < 0xfe) {
			chase(b, true);
			return;
		}
		red->x += 2;
		ram->reverse[ACT_RED] = 1;
		check_reversal(b, ACT_RED);
		queue_timed(b, TIMER(1, 10), TT_CUTSCENE3, 0);
		break;
	case 2:
		return;
	case 3: case 4:
		if (ram->tile[ACT_RED].x != (ram->cutscene3_state == 3 ? 0x2d : 0x1e)) {
			ram->fruit_pos = (Coord){red->y, (uint8_t)(red->x - 8)};
			chase(b, true);
			return;
		}
		break;
	case 5:
		ram->cutscene3_state = 0;
		end_chase(b);
		return;
	}
	advance_cutscene3(b);
}

void intermission_step(Board *b, unsigned act)
{
	switch (act) {
	case 1: giant_pac(b); break;
	case 2: torn_sheet(b); break;
	case 3: bare_ghost(b); break;
	}
}
