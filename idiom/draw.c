/* Screen drawing: 2x2 blocks, the fruit row, and the message table. */
#include "game.h"

#define COLOR_RAM    0x0400u /* color cell = video cell + $400 */
#define FRUIT_TABLE  0x3B08u /* tile, color per fruit */
#define FRUIT_ROW    0x4004u /* bottom row, rightmost fruit slot */
#define MESSAGES     0x36A5u /* pointer per message */
#define MSG_END      0x2Fu   /* '/' ends a message's text */
/* A 2x2 block of one tile. Rows are $20 cells apart. */
void draw_block(Board *b, uint16_t cell, uint8_t tile)
{
	board_mem_write(b, cell, tile);
	board_mem_write(b, (uint16_t)(cell + 1u), tile);
	board_mem_write(b, (uint16_t)(cell + 0x20u), tile);
	board_mem_write(b, (uint16_t)(cell + 0x21u), tile);
}

/* A 2x2 picture made of four consecutive tiles. */
void draw_icon(Board *b, uint16_t cell, uint8_t tile)
{
	board_mem_write(b, cell, tile);
	board_mem_write(b, (uint16_t)(cell + 1u), (uint8_t)(tile + 1u));
	board_mem_write(b, (uint16_t)(cell + 0x20u), (uint8_t)(tile + 2u));
	board_mem_write(b, (uint16_t)(cell + 0x21u), (uint8_t)(tile + 3u));
}

/* $2BEA  task $1B: one fruit per level up to seven, then blanks.
 * The attract mode leaves the row alone. */
void draw_fruit_row(Board *b)
{
	enum { SLOTS = 7, LAST_ICON = 19 };
	if (b->ram.game_mode == MODE_ATTRACT)
		return;

	unsigned fruits = (uint8_t)(b->ram.player.level_number + 1u);
	if (fruits > LAST_ICON)
		fruits = LAST_ICON;
	unsigned first = fruits > SLOTS ? fruits - SLOTS : 0;
	unsigned visible = fruits - first;

	/* On board 256 the visible count wraps to zero. This draws 256
	 * icons from consecutive ROM bytes, then pads all seven slots. */
	unsigned icons = visible ? visible : 256;
	uint16_t cell = FRUIT_ROW;
	for (unsigned i = 0; i < icons; ++i, cell += 2) {
		uint16_t entry = (uint16_t)(FRUIT_TABLE + 2u * (first + i));
		draw_icon(b, cell, rom8(b, entry));
		draw_block(b, (uint16_t)(cell + COLOR_RAM), rom8(b, (uint16_t)(entry + 1u)));
	}
	for (unsigned i = visible; i < SLOTS; ++i, cell += 2) {
		draw_block(b, cell, TILE_BLANK);
		draw_block(b, (uint16_t)(cell + COLOR_RAM), 0);
	}
}

/* $2C5E  draw message `n` from the table. Bit 7 of `n` erases it.
 *
 * A message is a screen offset, the text up to '/', then the colors.
 * A first color byte with bit 7 set colors every cell; otherwise there is
 * one color per cell. Text runs left to right: down the column-major
 * video RAM ($-20 per cell), or one cell back on the top and bottom rows.
 */
void draw_message(Board *b, uint8_t n)
{
	bool erase = (n & 0x80u) != 0;
	uint16_t record = rom16(b, (uint16_t)(MESSAGES + 2u * (n & 0x7fu)));
	uint16_t offset = rom16(b, record);
	uint16_t color = (uint16_t)(0x4400u + (offset & 0x03ffu));
	uint16_t video = (uint16_t)(color - COLOR_RAM);
	unsigned stride = (offset & 0x8000u) ? 1 : 32;
	uint16_t p = (uint16_t)(record + 2u);
	unsigned count = 0;

	while (rom8(b, p) != MSG_END) {
		board_mem_write(b, video, erase ? TILE_BLANK : rom8(b, p));
		video = (uint16_t)(video - stride);
		p++;
		count++;
	}
	p++;
	/* The erase palette follows the normal palette's terminator. */
	if (erase)
		while (rom8(b, p++) != MSG_END)
			;

	uint8_t palette = rom8(b, p);
	for (unsigned i = 0; i < count; ++i) {
		uint8_t ink = (palette & 0x80u) ? palette : rom8(b, p++);
		board_mem_write(b, color, ink);
		color = (uint16_t)(color - stride);
	}
}
