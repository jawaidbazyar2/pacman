/* Power pills: blue ghosts, their flashing and timer, catching a ghost
 * or being caught, and the score shown for an eaten ghost. */
#include "game.h"

#define EYES_CODE      0x20u /* sprite code for a ghost's eyes */
#define BLUE_CODE      0x1Cu /* sprite code for a blue ghost */
#define BLUE_COLOR     0x11u
#define WHITE_COLOR    0x12u /* the other colour of a flashing ghost */
#define EYES_COLOR     0x19u
#define POINTS_COLOR   0x18u
#define PAC_COLOR      0x09u
#define FLASH_TIME     0x0100u /* blue ghosts flash below this */

/* $0BD6. Hide returning eyes during the chase on the title screen. */
void color_eyes(Board *b)
{
	WorkRam *ram = &b->ram;
	uint8_t color = ram->attract_state == PACMAN_CHASE_SCENE ? 0 : EYES_COLOR;
	int g;

	for (g = ACT_RED; g <= ACT_ORANGE; g++)
		if (ram->ghost_state[g] != GHOST_ALIVE)
			ram->sprite[SPR_RED + g].color = color;
}

/* $1A6A: an energizer (a 6-frame eat delay) turns every ghost blue and
 * makes them reverse. */
void start_fright(Board *b)
{
	if (b->ram.pac_move_delay == 6)
		frighten_ghosts(b);
}

/* $1A70. The first intermission triggers this directly. */
void frighten_ghosts(Board *b)
{
	WorkRam *ram = &b->ram;
	int g;

	ram->frightened_timer = ram->frightened_time;
	ram->power_pill_active = 1;
	memset(ram->frightened, 1, sizeof ram->frightened);
	memset(ram->reverse, 1, sizeof ram->reverse);
	ram->frightened_flash_counter = 0;
	ram->ghosts_killed_count = 0;
	for (g = ACT_RED; g <= ACT_ORANGE; g++) {
		ram->sprite[SPR_RED + g].code = BLUE_CODE;
		ram->sprite[SPR_RED + g].color = BLUE_COLOR;
	}
	ram->effect[1].requests = (uint8_t)((ram->effect[1].requests | SOUND_FRIGHT) & ~SOUND_FLASH);
}

/* $1376: the power pill runs out, or ends early once no ghost is blue.
 * Ghosts that are eyes stay frightened until they get home. */
void fright_countdown(Board *b)
{
	WorkRam *ram = &b->ram;
	int g;

	if (ram->power_pill_active == 0)
		return;
	if ((ram->frightened[0] | ram->frightened[1] | ram->frightened[2] |
	     ram->frightened[3]) != 0) {
		uint16_t left = (uint16_t)(ram->frightened_timer - 1u);

		ram->frightened_timer = left;
		if (left != 0)
			return;
	}
	ram->sprite[SPR_PAC].color = PAC_COLOR;
	for (g = ACT_RED; g <= ACT_ORANGE; g++)
		if (ram->ghost_state[g] == GHOST_ALIVE)
			ram->frightened[g] = 0;
	ram->frightened_timer = 0;
	ram->power_pill_active = 0;
	ram->frightened_flash_counter = 0;
	ram->ghosts_killed_count = 0;
	ram->effect[1].requests = (uint8_t)(ram->effect[1].requests & ~(SOUND_FLASH | SOUND_FRIGHT));
}

/* $0AC3: every 14 frames repaint the ghosts. Blue ghosts flash white
 * near the end of the pill; the rest get their own colours back. */
void flash_ghosts(Board *b)
{
	WorkRam *ram = &b->ram;
	int g;

	if (ram->ghosts_killed_pending != 0)
		return;
	if (ram->frightened_flash_counter == 0) {
		bool ending = ram->frightened_timer < FLASH_TIME;

		ram->frightened_flash_counter = 0x0E;
		if (ram->power_pill_active != 0 && ending) {
			ram->effect[1].requests |= SOUND_FLASH;
			if (ram->sprite[SPR_PAC].color == PAC_COLOR)
				ram->effect[1].requests &= (uint8_t)~SOUND_FLASH;
			ram->sprite[SPR_PAC].color = PAC_COLOR;
		}
		for (g = ACT_RED; g <= ACT_ORANGE; g++) {
			uint8_t *color = &ram->sprite[SPR_RED + g].color;

			if (ram->frightened[g] == 0)
				*color = (uint8_t)(2 * g + 1);
			else if (ending)
				*color = *color == BLUE_COLOR ? WHITE_COLOR : BLUE_COLOR;
		}
	}
	ram->frightened_flash_counter--;
}

/* Ghost numbers start at one. Zero means no collision. A frightened
 * ghost awards points, all others start the death animation. */
static void ghost_hit(Board *b, uint8_t who)
{
	WorkRam *ram = &b->ram;

	ram->ghosts_killed_pending = who;
	ram->pac_death_anim = who;
	if (who == 0 || ram->frightened[who - 1] == 0)
		return;
	ram->pac_death_anim = 0;
	ram->ghosts_killed_count++;
	add_score(b, (uint8_t)(SCORE_GHOST + ram->ghosts_killed_count - 1u));
	ram->effect[2].requests |= SOUND_GHOST;
}

/* $171D: a live ghost on Pac-Man's tile. Orange is checked first. */
void tile_collision(Board *b)
{
	WorkRam *ram = &b->ram;
	int g;

	for (g = ACT_ORANGE; g >= ACT_RED; g--)
		if (ram->ghost_state[g] == GHOST_ALIVE &&
		    coord_eq(ram->tile[g], ram->tile[ACT_PAC]))
			break;
	ghost_hit(b, (uint8_t)(g + 1));
}

/* $1789: during a power pill, a live ghost within 4 pixels. The test is
 * one-sided: the ghost must be 0-3 pixels past Pac-Man on both axes. */
void pixel_collision(Board *b)
{
	WorkRam *ram = &b->ram;
	Coord pac = ram->pos[ACT_PAC];
	int g;

	if (ram->ghosts_killed_pending != 0 || ram->power_pill_active == 0)
		return;
	for (g = ACT_ORANGE; g >= ACT_RED; g--)
		if (ram->ghost_state[g] == GHOST_ALIVE &&
		    (uint8_t)(ram->pos[g].y - pac.y) < 4u &&
		    (uint8_t)(ram->pos[g].x - pac.x) < 4u)
			break;
	ghost_hit(b, (uint8_t)(g + 1));
}

/* $1235. Hide Pac-Man while displaying points. A timer advances
 * the animation to state 2 and the ghost becomes a pair of eyes. */
void show_eaten_ghost(Board *b)
{
	WorkRam *ram = &b->ram;
	uint8_t who = ram->ghosts_killed_pending;
	SpriteCode *ghost = &ram->sprite[who];
	uint8_t code;

	if (ram->killed_ghost_anim == 2) {
		ghost->code = EYES_CODE;
		ram->sprite[SPR_PAC].color = PAC_COLOR;
		ram->kill_ghost_state = who;
		ram->ghosts_killed_pending = 0;
		ram->killed_ghost_anim = 0;
		ram->effect[1].requests |= SOUND_EYES;
		return;
	}
	if (ram->killed_ghost_anim != 0)
		return;
	code = (uint8_t)(ram->ghosts_killed_count + 0x27u);
	/* Turn the points sprite over for player two on a cocktail table. */
	if ((ram->player_number & ram->dip_cocktail) != 0)
		code |= 0xC0u;
	ghost->code = code;
	ghost->color = POINTS_COLOR;
	ram->sprite[SPR_PAC].color = 0;
	queue_timed(b, TIMER(1, 0x0A), TT_EATEN_GHOST, 0);
	ram->killed_ghost_anim++;
}
