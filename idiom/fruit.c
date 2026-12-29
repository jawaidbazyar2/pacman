/* The bonus item sits below the ghost house. Its board-dependent icon,
 * palette and score index are a single three-byte ROM entry. */
#include "game.h"

enum {
	FIRST_FRUIT = 70, SECOND_FRUIT = 170,
	FRUIT_TABLE = 0x0efd, LAST_FRUIT = 20,
	FRUIT_DURATION = TIMER(2, 10),
	ERASE_FRUIT_LEFT = 0x9b, ERASE_FRUIT_RIGHT = 0xa2
};

/* $0EAD. Remember both releases even if Pac-Man stays on the same dot count. */
void release_fruit(Board *b)
{
	WorkRam *ram = &b->ram;
	Player *player = &ram->player;
	if (ram->pac_death_anim || ram->fruit_points)
		return;
	if (player->dots_eaten == FIRST_FRUIT && !player->fruit1_released)
		player->fruit1_released = 1;
	else if (player->dots_eaten == SECOND_FRUIT && !player->fruit2_released)
		player->fruit2_released = 1;
	else
		return;

	uint8_t level = player->level_number < LAST_FRUIT ? player->level_number : LAST_FRUIT;
	const uint8_t *entry = &b->rom[FRUIT_TABLE + 3 * level];
	ram->fruit_pos = (Coord){0x94, 0x80};
	ram->sprite[SPR_FRUIT] = (SpriteCode){entry[0], entry[1]};
	ram->fruit_points = entry[2];
	queue_timed(b, FRUIT_DURATION, TT_CLEAR_FRUIT, 0);
}

/* $1004. Eating hides the sprite. The original timeout still owns its value. */
void clear_fruit_pos(Board *b)
{
	b->ram.fruit_pos = (Coord){0, 0};
}

/* $1000. Expiration permits the next fruit to appear. */
void clear_fruit(Board *b)
{
	b->ram.fruit_points = 0;
	clear_fruit_pos(b);
}

/* $100B. Erase the displayed score and restore the maze colors. */
void erase_fruit_score(Board *b)
{
	queue_task(b, TASK_TEXT, ERASE_FRUIT_LEFT);
	if (b->ram.game_mode != MODE_ATTRACT)
		queue_task(b, TASK_TEXT, ERASE_FRUIT_RIGHT);
}
