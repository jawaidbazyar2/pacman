/* Per-board difficulty: speeds, ghost-house limits, Blinky's "cruise
 * elroy" thresholds, and the frightened time. */
#include "game.h"

#define DIFFICULTY_ROWS 0x0796u /* 6 bytes per row */
#define SPEED_PATTERNS  0x330Fu /* 42 bytes per entry */
#define EXIT_LIMITS     0x0843u /* 3 bytes per entry */
#define ELROY_PILLS     0x084Fu /* 2 bytes per entry */
#define BLUE_TIMES      0x0861u /* word per entry */
#define LEAVE_HOME      0x0873u /* word per entry */

/* $070E  task $10. The parameter is the row; 0 takes it from the
 * difficulty pointer. */
void load_difficulty(Board *b, uint8_t index)
{
	WorkRam *ram = &b->ram;
	if (index == 0)
		index = rom8(b, ram->player.difficulty);
	const uint8_t *row = &b->rom[DIFFICULTY_ROWS + (uint8_t)(index * 6u)];
	const uint8_t *speeds = &b->rom[SPEED_PATTERNS + (uint8_t)(row[0] * 42u)];

	/* $0814. Blinky has two extra patterns. The three basic ghost
	 * patterns are loaded separately for each ghost so they rotate independently. */
	memcpy(ram->pac_speed, speeds, sizeof ram->pac_speed);
	memcpy(&ram->elroy2_speed, speeds + 8, sizeof ram->elroy2_speed);
	memcpy(&ram->elroy1_speed, speeds + 12, sizeof ram->elroy1_speed);
	for (unsigned i = 0; i < 4; i++)
		memcpy(ram->ghost_speed[i], speeds + 16, sizeof ram->ghost_speed[i]);
	memcpy(ram->ghost_orient_table, speeds + 28, sizeof ram->ghost_orient_table);
	ram->difficulty_spare = row[1];
	const uint8_t *limits = &b->rom[EXIT_LIMITS + row[2] * 3];
	memcpy(ram->exit_limit, limits, sizeof ram->exit_limit);
	ram->elroy1_pill_threshold = b->rom[ELROY_PILLS + row[3] * 2];
	ram->elroy2_pill_threshold = b->rom[ELROY_PILLS + row[3] * 2 + 1];
	ram->frightened_time = rom16(b, (uint16_t)(BLUE_TIMES + row[4] * 2u));
	ram->ghost_leave_home_units = rom16(b, (uint16_t)(LEAVE_HOME + row[5] * 2u));
	draw_fruit_row(b);
}

/* $20D7  once the orange ghost is out, Blinky speeds up in two steps as
 * the pills run down. */
void update_elroy(Board *b)
{
	WorkRam *ram = &b->ram;
	uint8_t remain;

	if (ram->substate[ACT_ORANGE] == 0)
		return;
	remain = (uint8_t)(PILLS_PER_MAZE - ram->player.dots_eaten);
	if (ram->cruise_elroy_1 == 0) {
		if (ram->elroy1_pill_threshold < remain)
			return;
		ram->cruise_elroy_1 = 1;
	}
	if (ram->cruise_elroy_2 != 0 || ram->elroy2_pill_threshold < remain)
		return;
	ram->cruise_elroy_2 = 1;
}
