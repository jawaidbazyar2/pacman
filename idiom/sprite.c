/* Sprite positions and codes for the next vertical blank. */
#include "game.h"

/* The hardware sprite origin differs by slot. */
static const uint8_t k_upright_dx[6] = {6, 6, 7, 7, 7, 7};
static const uint8_t k_cocktail_dx[6] = {7, 7, 8, 8, 8, 8};

static bool p2_cocktail(const WorkRam *ram)
{
	return (ram->player_number & ram->dip_cocktail) != 0;
}

/* Actor positions, then the fruit, in sprite slots 1-6. */
static const Coord *slot_pos(const WorkRam *ram, unsigned i)
{
	return i < 5 ? &ram->pos[i] : &ram->fruit_pos;
}

static void place_upright(WorkRam *ram)
{
	unsigned i;

	for (i = 0; i < 6; i++) {
		const Coord *p = slot_pos(ram, i);
		SpritePos *s = &ram->sprite_pos[i + 1];

		s->y = (uint8_t)((uint8_t)~p->y + 9u);
		s->x = (uint8_t)(p->x + k_upright_dx[i]);
	}
}

/* Player two on a cocktail table sees the screen upside down. */
static void place_cocktail(WorkRam *ram)
{
	unsigned i;

	for (i = 0; i < 6; i++) {
		const Coord *p = slot_pos(ram, i);
		SpritePos *s = &ram->sprite_pos[i + 1];

		s->y = (uint8_t)(p->y + 8u);
		s->x = (uint8_t)((uint8_t)~p->x + k_cocktail_dx[i]);
	}
}

/* $168C-$171B. Four animation phases per direction. The horizontal
 * flips are part of the left-facing images, the vertical ones face up. */
static void face_pac(WorkRam *ram)
{
	static const uint8_t mouth[4][4] = {
		[DIR_RIGHT] = {0x2e, 0x2c, 0x2e, 0x30},
		[DIR_DOWN]  = {0x30, 0x2f, 0x2d, 0x2f},
		[DIR_LEFT]  = {0xb0, 0xae, 0xac, 0xae},
		[DIR_UP]    = {0x6f, 0x6d, 0x6f, 0x30}
	};
	uint8_t dir = ram->dir[ACT_PAC];
	Coord pos = ram->pos[ACT_PAC];
	uint8_t along = (dir & 1) ? pos.y : pos.x;
	ram->sprite[SPR_PAC].code = mouth[dir][(along & 7) / 2];
}

/* Cocktail player 2: turn Pac-Man's sprite over. */
static void flip_pac(WorkRam *ram)
{
	uint8_t code = ram->sprite[SPR_PAC].code;

	if ((code & 0xC0u) == 0)
		ram->sprite[SPR_PAC].code = (uint8_t)(code | 0xC0u);
	else if (ram->dir[ACT_PAC] == DIR_LEFT && (code & 0x80u))
		ram->sprite[SPR_PAC].code = (uint8_t)(code ^ 0xC0u);
	else if (ram->dir[ACT_PAC] == DIR_UP && (code & 0x40u))
		ram->sprite[SPR_PAC].code = (uint8_t)(code ^ 0xC0u);
}

/* Every ghost gets the blue frame. A ghost that is not blue and alive
 * then gets the frame for its direction. */
static void ghost_frames(WorkRam *ram)
{
	uint8_t phase = ram->ghost_anim_phase;
	unsigned g;

	for (g = ACT_RED; g <= ACT_ORANGE; g++)
		ram->sprite[g + 1].code = (uint8_t)(0x1C + phase);
	for (g = ACT_RED; g <= ACT_ORANGE; g++) {
		if (ram->ghost_state[g] == 0 && ram->frightened[g] != 0)
			continue;
		ram->sprite[g + 1].code = (uint8_t)((uint8_t)(ram->dir[g] << 1) + phase + 0x20u);
	}
}

/* $14FE  pick the sprite codes */
static void choose_codes(Board *b, WorkRam *ram, bool cocktail)
{
	if (ram->pac_death_anim == 0 && ram->ghosts_killed_pending == 0) {
		face_pac(ram);
		if (cocktail)
			flip_pac(ram);
	}
	if (ram->pac_death_anim != 0 || ram->ghosts_killed_pending == 0)
		ghost_frames(ram);
	cutscene1_sprites(b);
	cutscene2_sprites(b);
	cutscene3_sprites(b);
	if (cocktail) {
		unsigned i;

		for (i = SPR_RED; i <= SPR_FRUIT; i++)
			if (i != SPR_PAC)
				ram->sprite[i].code |= 0xC0u;
	}
}

/* $1490  upright: positions and codes */
void sprites_upright(Board *b)
{
	WorkRam *ram = &b->ram;

	if (p2_cocktail(ram))
		return;
	place_upright(ram);
	choose_codes(b, ram, false);
}

/* $141F  cocktail player 2: positions and codes */
void sprites_cocktail(Board *b)
{
	WorkRam *ram = &b->ram;

	if (!p2_cocktail(ram))
		return;
	place_cocktail(ram);
	choose_codes(b, ram, true);
}
