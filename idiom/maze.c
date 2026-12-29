/* Pac-Man has one mirrored maze, 240 ordinary pills and four energizers. */
#include "game.h"

#define VIDEO       0x4000u
#define COLOR       0x4400u
#define MAZE_TOP    0x4040u
#define MAZE_END    0x43C0u
#define MAZE_LAYOUT 0x3435u
#define PILL_DELTAS 0x35b5u

static const uint16_t power_cells[] = {0x4064, 0x4078, 0x4384, 0x4398};

/* $0C0D. Blink the four board energizers, or the two on the title card. */
void flash_power_pills(Board *b)
{
	if (++b->ram.power_pill_flash_counter != 10)
		return;
	b->ram.power_pill_flash_counter = 0;
	if (b->ram.level_state == LEVEL_PLAYING) {
		uint8_t color = board_mem_read(b, 0x4464) == COLOR_MAZE ? 0 : COLOR_MAZE;
		for (unsigned i = 0; i < 4; ++i)
			board_mem_write(b, (uint16_t)(power_cells[i] + 0x400u), color);
	} else {
		uint8_t color = board_mem_read(b, 0x4732) == COLOR_MAZE ? 0 : COLOR_MAZE;
		board_mem_write(b, 0x4732, color);
		board_mem_write(b, 0x4678, color);
	}
}

/* $2487  task $15: record which pills are still on screen */
void pill_bitmap(Board *b)
{
	WorkRam *ram = &b->ram;
	uint16_t delta = PILL_DELTAS;
	uint16_t cell = VIDEO;
	unsigned i, bit;

	for (i = 0; i < sizeof ram->player.pill_bitmap; i++) {
		uint8_t bits = 0;

		for (bit = 0; bit < 8; bit++) {
			cell = (uint16_t)(cell + rom8(b, delta++));
			bits = (uint8_t)((bits << 1) | (board_mem_read(b, cell) == TILE_PILL));
		}
		ram->player.pill_bitmap[i] = bits;
	}
	for (i = 0; i < 4; i++)
		ram->player.power_pill_data[i] = board_mem_read(b, power_cells[i]);
}

/* $24C9  task $12: every pill present */
void reset_pills(Board *b)
{
	WorkRam *ram = &b->ram;

	memset(ram->player.pill_bitmap, 0xFF, sizeof ram->player.pill_bitmap);
	memset(ram->player.power_pill_data, TILE_ENERGIZER, sizeof ram->player.power_pill_data);
}

/* $2448  task $03: draw the pills the bitmap says are present */
void draw_pills(Board *b)
{
	WorkRam *ram = &b->ram;
	uint16_t delta = PILL_DELTAS;
	uint16_t cell = VIDEO;
	unsigned i, bit;

	for (i = 0; i < sizeof ram->player.pill_bitmap; i++) {
		uint8_t bits = ram->player.pill_bitmap[i];

		for (bit = 0; bit < 8; bit++) {
			cell = (uint16_t)(cell + rom8(b, delta++));
			if ((bits & 0x80u) != 0)
				board_mem_write(b, cell, TILE_PILL);
			bits = (uint8_t)(bits << 1);
		}
	}
	for (i = 0; i < 4; i++)
		board_mem_write(b, power_cells[i], ram->player.power_pill_data[i]);
}

/* $2A35  task $13: blank every pill and power pill. Normally the board
 * is already empty; the rack-test switch leaves pills to blank. */
void erase_pills(Board *b)
{
	uint16_t cell;

	for (cell = MAZE_TOP; cell != MAZE_END; cell++) {
		uint8_t tile = board_mem_read(b, cell);

		if (tile == TILE_PILL || tile == TILE_LARGE_PILL || tile == TILE_ENERGIZER)
			board_mem_write(b, cell, TILE_BLANK);
	}
}

/* $240D  task $06 */
void clear_colors(Board *b)
{
	fill_bytes(b, COLOR, 0, 0x400);
}

/* $23ED  task $00: 0 blanks the whole screen, 1 only the maze */
void clear_screen(Board *b, uint8_t which)
{
	if (which == 1)
		fill_bytes(b, MAZE_TOP, TILE_BLANK, MAZE_END - MAZE_TOP);
	else
		fill_bytes(b, VIDEO, TILE_BLANK, 0x400);
}

/* $2419  task $02: draw the walls. The layout lists the left half as
 * (skip, tile) runs; each tile is mirrored onto the right half with
 * bit 0 flipped. */
void draw_maze(Board *b)
{
	uint16_t src = MAZE_LAYOUT;
	uint16_t cell = VIDEO;
	uint8_t tile;

	while ((tile = rom8(b, src)) != 0) {
		if ((tile & 0x80u) == 0) {
			cell = (uint16_t)(cell + tile - 1u);
			tile = rom8(b, ++src);
		}
		cell++;
		board_mem_write(b, cell, tile);
		board_mem_write(b, (uint16_t)(0x83E0u + 2u * (cell & 0x1Fu) - cell),
				(uint8_t)(tile ^ 1u));
		src++;
	}
}

/* $24D7. A maze cell's color also controls pathfinding. The two bands
 * beside the ghost house disallow a new target. The edges slow the ghosts. */
void maze_colors(Board *b, uint8_t which)
{
	enum { WHITE = 0x1f, DOOR = 0x18 };
	fill_bytes(b, COLOR + 0x40, which == 2 ? WHITE : COLOR_MAZE, MAZE_END - MAZE_TOP);
	fill_bytes(b, 0x47c0, 0x0f, 0x40);
	if (which != 1)
		return;
	for (uint16_t cell = 0x45ac; cell < 0x466c; cell += 32) {
		board_mem_write(b, cell, COLOR_STRAIGHT);
		board_mem_write(b, (uint16_t)(cell + 12), COLOR_STRAIGHT);
	}
	for (uint16_t cell = 0x444e; cell < 0x44ee; cell += 32)
		fill_bytes(b, cell, COLOR_TUNNEL, 3);
	for (uint16_t cell = 0x472e; cell < 0x47ce; cell += 32)
		fill_bytes(b, cell, COLOR_TUNNEL, 3);
	board_mem_write(b, 0x45ed, DOOR);
	board_mem_write(b, 0x460d, DOOR);
}

/* $2698  task $07 */
void demo_mode(Board *b)
{
	WorkRam *ram = &b->ram;

	ram->game_mode = MODE_ATTRACT;
	ram->power_on_state = 0;
}

/* $26A2  task $11: zero $4D00..$4DFF */
void clear_actors(Board *b)
{
	/* Actor positions through the last actor timer share one page. */
	uint8_t *base = (uint8_t *)&b->ram;
	memset(base + offsetof(WorkRam, pos), 0,
	       offsetof(WorkRam, game_mode) - offsetof(WorkRam, pos));
}

/* $268B  task $05 */
void house_timer(Board *b, uint8_t param)
{
	WorkRam *ram = &b->ram;

	ram->ghost_home_move_counter = 0x55;
	if (param != 1)
		ram->substate[ACT_RED] = 1;
}

static void set_coord(Coord *c, uint8_t y, uint8_t x)
{
	c->y = y;
	c->x = x;
}

/* $253D  task $04: 0 puts everyone at the start of play, any other
 * value lines them up for the attract-mode introduction. */
void place_actors(Board *b, uint8_t intro)
{
	static const uint8_t colors[6] = { 0x01, 0x03, 0x05, 0x07, 0x09, 0x00 };
	static const uint8_t codes[6] = { 0x20, 0x20, 0x20, 0x20, 0x2C, 0x3F };
	static const Coord play_pos[5] = {
		{ 0x64, 0x80 }, { 0x7C, 0x80 }, { 0x7C, 0x90 }, { 0x7C, 0x70 }, { 0xC4, 0x80 }
	};
	static const Coord play_tile[5] = {
		{ 0x2C, 0x2E }, { 0x2F, 0x2E }, { 0x2F, 0x30 }, { 0x2F, 0x2C }, { 0x38, 0x2E }
	};
	static const Coord play_step[5] = {
		{ 0x00, 0x01 }, { 0x01, 0x00 }, { 0xFF, 0x00 }, { 0xFF, 0x00 }, { 0x00, 0x01 }
	};
	static const uint8_t play_dir[4] = { DIR_LEFT, DIR_DOWN, DIR_UP, DIR_UP };
	WorkRam *ram = &b->ram;
	unsigned i;

	for (i = 0; i < 6; i++) {
		ram->sprite[SPR_RED + i].code = codes[i];
		ram->sprite[SPR_RED + i].color = colors[i];
	}
	ram->pac_wanted_dir = DIR_LEFT;

	if (intro) {
		for (i = 0; i < 4; i++) {
			set_coord(&ram->pos[i], 0x94, 0x00);
			set_coord(&ram->mid_tile[i], 0x32, 0x1E);
			set_coord(&ram->tile[i], 0x32, 0x1E);
		}
		for (i = 0; i < 5; i++) {
			set_coord(&ram->step[i], 0x00, 0x01);
			set_coord(&ram->next_step[i], 0x00, 0x01);
		}
		memset(ram->prev_dir, DIR_LEFT, sizeof ram->prev_dir);
		memset(ram->dir, DIR_LEFT, sizeof ram->dir);
		set_coord(&ram->pos[ACT_PAC], 0x94, 0x08);
		set_coord(&ram->mid_tile[ACT_PAC], 0x32, 0x1F);
		set_coord(&ram->tile[ACT_PAC], 0x32, 0x1F);
		return;
	}
	for (i = 0; i < 5; i++) {
		ram->pos[i] = play_pos[i];
		ram->mid_tile[i] = play_tile[i];
		ram->tile[i] = play_tile[i];
		ram->step[i] = play_step[i];
		ram->next_step[i] = play_step[i];
	}
	for (i = 0; i < 4; i++) {
		ram->prev_dir[i] = play_dir[i];
		ram->dir[i] = play_dir[i];
	}
	ram->dir[ACT_PAC] = DIR_LEFT;
	set_coord(&ram->fruit_pos, 0, 0);
}
