#include "game.h"

/* $2A23. The address wraps in the bottom half of program ROM. */
uint8_t rom_random(Board *b)
{
	b->ram.rng_rom_ptr = (uint16_t)((b->ram.rng_rom_ptr * 5u + 1u) & 0x1fffu);
	return rom8(b, b->ram.rng_rom_ptr);
}
