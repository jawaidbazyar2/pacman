/* Geometry shared by Pac-Man and the ghosts: direction steps, tiles,
 * the side tunnel, and the speed patterns. */
#include "game.h"

#define DIR_STEPS 0x32FFu /* Coord step per DIR_*, stored twice in a row */

/* $0018. Direction offsets repeat twice in the ROM table. */
Coord dir_step(const Board *b, uint8_t dir)
{
	uint16_t at = (uint16_t)(DIR_STEPS + 2u * dir);
	Coord step = { rom8(b, at), rom8(b, (uint16_t)(at + 1u)) };

	return step;
}

/* $2000: bytewise, each half wraps on its own. */
Coord coord_add(Coord a, Coord b)
{
	Coord sum = { (uint8_t)(a.y + b.y), (uint8_t)(a.x + b.x) };

	return sum;
}

bool coord_eq(Coord a, Coord b)
{
	return a.y == b.y && a.x == b.x;
}

/* The game sometimes adds positions as one 16-bit word, Y low. */
uint16_t coord_word(Coord c)
{
	return (uint16_t)(c.y | (uint16_t)(c.x << 8));
}

Coord word_coord(uint16_t w)
{
	Coord c = { (uint8_t)w, (uint8_t)(w >> 8) };

	return c;
}

/* $2018: the tile under a pixel position. */
Coord pos_to_tile(Coord pos)
{
	Coord t = { (uint8_t)((pos.y >> 3) + 0x20u), (uint8_t)((pos.x >> 3) + 0x1Eu) };

	return t;
}

/* $0065: the video RAM cell for a tile. Color RAM is $400 above. */
uint16_t tile_cell(Coord t)
{
	uint8_t row = (uint8_t)(t.y - 0x20u);
	uint8_t col = (uint8_t)((uint8_t)(t.x - 0x20u) & 0x1Fu);

	return (uint16_t)(0x4040u + row + (uint16_t)(col << 5));
}

uint8_t tile_at(Board *b, Coord t)
{
	return board_mem_read(b, tile_cell(t));
}

uint8_t color_at(Board *b, Coord t)
{
	return board_mem_read(b, (uint16_t)(tile_cell(t) + 0x400u));
}

/* Maze walls are the tiles with both top bits set. */
bool is_wall(uint8_t tile)
{
	return (tile & 0xC0u) == 0xC0u;
}

/* $1ED0: wrap an actor's mid tile through the side tunnel. Returns true
 * while it is in the tunnel, where no new direction is chosen. */
bool tunnel_wrap(WorkRam *ram, int actor)
{
	uint8_t *x = &ram->mid_tile[actor].x;

	if (*x == 0x1D) {
		*x = 0x3D;
		return true;
	}
	if (*x == 0x3E) {
		*x = 0x1E;
		return true;
	}
	return *x < 0x21 || *x >= 0x3B;
}

/* Rotate the pattern left one bit. Returns the bit that came out. */
bool speed_tick(SpeedPattern *p)
{
	bool move = (p->high & 0x8000u) != 0;
	p->high = (uint16_t)((p->high << 1) | (p->low >> 15));
	p->low = (uint16_t)((p->low << 1) | move);
	return move;
}
