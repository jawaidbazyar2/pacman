/* Boundary cases for valid game states that are hard to arrange by
 * joystick alone. Only these unit tests supply an initial RAM image. */
#include "arcade.h"
#include "game/ram.h"
#include <string.h>

static Board board;
static unsigned cases;
static uint8_t *const ram = board.mem;

static void check(uint16_t entry, uint8_t param)
{
	board.frame_index = ++cases;
	board.cpu.pc = entry;
	board.cpu.bc.hi = param;
	verify_routine(&board, entry);
}

static void test_levels(void)
{
	for (unsigned level = 0; level < 256; level++) {
		ram[LEVEL_NUMBER] = (uint8_t)level;
		check(0x2bea, 0); /* the icon loop wraps on board 256 */
		ram[DOTS_EATEN] = 70;
		check(0x0ead, 0);
		ram[DOTS_EATEN] = 170;
		check(0x0ead, 0);
		ram[LEVEL_STATE] = 32; /* intermissions and the final table row */
		check(0x06be, 0);
	}
	ram[LEVEL_NUMBER] = 0;
	ram[FRUIT1_RELEASED] = ram[FRUIT2_RELEASED] = 1;
	for (int dots = 70; dots <= 170; dots += 100) {
		ram[DOTS_EATEN] = (uint8_t)dots;
		check(0x0ead, 0);
	}
	ram[FRUIT1_RELEASED] = ram[FRUIT2_RELEASED] = 0;
	ram[GAME_MODE] = 1;
	check(0x100b, 0);
	ram[GAME_MODE] = 3;
	ram[LEVEL_STATE] = 34;
	ram[DIFFICULTY_PTR_LO] = 0x68 + 20;
	check(0x06be, 0);
	ram[DIFFICULTY_PTR_LO] = 0x68;
	for (unsigned row = 0; row <= 20; ++row)
		check(0x070e, (uint8_t)row);
	ram[TILE_RAM + 0x50] = 0x12;
	check(0x2a35, 0);
}

static void test_coins(void)
{
	for (int dip = 0; dip < 256; dip++) {
		board.corpus.dsw1 = (uint8_t)dip;
		for (int table = 0; table < 2; table++) {
			board.corpus.replay_reads[0] = table ? 0x7f : 0xff;
			check(0x26d0, 0);
		}
	}
	ram[IN_SERVICE_HIST] = ram[IN_COIN1_HIST] = ram[IN_COIN2_HIST] = 6;
	ram[DIP_COINS_PER_CREDIT] = 1;
	ram[DIP_CREDITS_PER_COIN] = 2;
	ram[COIN_COUNTER] = 1;
	for (unsigned switches = 0; switches < 8; ++switches) {
		board.corpus.replay_reads[0] = (uint8_t)~(switches << 5);
		check(0x0267, 0);
	}
	for (unsigned n = 0; n < 100; n++) {
		ram[CREDITS] = (uint8_t)((n / 10) * 16 + n % 10);
		check(0x02ad, 0);
		check(0x2ba1, 0);
	}
	ram[DIP_COINS_PER_CREDIT] = 2;
	check(0x02ad, 0);
}

static void test_scores(void)
{
	for (int player = 0; player <= 1; ++player) {
		ram[PLAYER_NUMBER] = (uint8_t)player;
		uint8_t *score = ram + (player ? SCORE_P2_LO : SCORE_P1_LO);
		for (int n = 0; n < 100; n++) {
			score[0] = 0x90;
			score[1] = (uint8_t)((n / 10) * 16 + n % 10);
			score[2] = n & 1 ? 0x99 : 0;
			ram[DIP_BONUS_LIFE] = 0x10;
			for (unsigned item = 0; item < 14; item++)
				check(0x2a5a, (uint8_t)item);
		}
	}
	for (int i = 0; i <= 7; ++i) {
		ram[LIVES_DISPLAYED] = (uint8_t)i;
		check(0x2b6a, 0);
	}
	ram[DIP_BONUS_LIFE] = 5;
	check(0x26b2, 0);
}

/* Check the active effect channel across volume decay periods and at
 * the end of a sweep. This touches register state only. */
static void test_effects(void)
{
	ram[CH1_E_NUM] = ram[CH1_E_CUR_BIT] = 1;
	ram[CH1_E_TABLE3] = 3;
	ram[CH1_E_VOL] = 9;
	for (unsigned type = 0; type < 16; ++type) {
		ram[CH1_E_TYPE] = (uint8_t)type;
		for (unsigned tick = 0; tick < 8; ++tick) {
			ram[SOUND_COUNTER] = (uint8_t)tick;
			ram[CH1_E_DURATION] = 2;
			check(0x2d0c, 0);
			ram[CH1_E_DURATION] = 1;
			check(0x2d0c, 0);
		}
	}
	memset(ram + CH1_E_NUM, 0, 16);
}

static void test_turns(void)
{
	ram[GAME_MODE] = 3;
	ram[LEVEL_NUMBER] = 3;
	ram[NUM_PLAYERS] = 1;
	for (unsigned lives = 0; lives < 4; ++lives) {
		ram[LIVES_REAL] = lives & 1;
		ram[LEVEL_DATA_COPY + (LIVES_REAL - DIFFICULTY_PTR_LO)] = (lives >> 1) & 1;
		ram[LEVEL_STATE] = 4; /* life lost */
		check(0x06be, 0);
		ram[LEVEL_STATE] = 6; /* turn selection */
		check(0x06be, 0);
	}
	ram[GAME_MODE] = 0;
	ram[GAME_MODE_SUB0] = 1;
	check(0x03c8, 0);
	ram[GAME_MODE] = 3;
}

static void test_messages(void)
{
	for (unsigned id = 0; id < 55; id++) {
		/* $18-$1a hold small integers instead of text pointers. */
		if (id >= 0x18 && id <= 0x1a)
			continue;
		check(0x2c5e, (uint8_t)id);
		check(0x2c5e, (uint8_t)(id | 0x80));
	}
}

static void test_actors(void)
{
	for (int i = 0; i < 8; i++) {
		ram[GHOST_ORIENT_INDEX] = (uint8_t)i;
		if (i < 7)
			ram[GHOST_ORIENT_TABLE + i * 2] = 1;
		check(0x0e36, 0);
		ram[PINK_SUBSTATE] = i & 1;
		ram[BLUE_SUBSTATE] = (i >> 1) & 1;
		ram[ORANGE_SUBSTATE] = (i >> 2) & 1;
		check(0x1b08, 0);
	}
	ram[POWER_PILL_ACTIVE] = 1;
	check(0x1376, 0);
	check(0x0ac3, 0);
	ram[DIP_COCKTAIL] = ram[PLAYER_NUMBER] = 1;
	for (int d = 0; d < 4; ++d) {
		ram[PAC_DIR] = (uint8_t)d;
		for (unsigned x = 0; x < 8; x += 2) {
			ram[PAC_X] = ram[PAC_Y] = (uint8_t)x;
			check(0x141f, 0);
		}
	}
	ram[LEVEL_STATE] = 3;
	ram[PAC_TILE_X] = 0x20;
	ram[PAC_MOVE_DELAY] = 0xff;
	ram[SPEED_PAT_PAC_ENERGIZED + 1] = 0x80;
	for (unsigned stick = 0; stick < 16; stick++) {
		board.corpus.replay_reads[0] = (uint8_t)(0xf0 | stick);
		check(0x1806, 0);
	}
	ram[GHOSTS_KILLED_PENDING] = ram[GHOSTS_KILLED_COUNT] = 1;
	check(0x1235, 0);
	memset(ram + TIMED_TASK_LIST, 1, 48);
	check(0x1235, 0);
	ram[GAME_MODE] = ram[GAME_MODE_SUB2] = 2;
	check(0x05e5, 0);
}

void test_edges(const uint8_t *rom)
{
	memcpy(board.rom, rom, sizeof board.rom);
	probe_init(rom);
	board.cpu.sp = 0x4fb0;
	board.corpus.replay_nreads = 1;
	memset(ram + TILE_RAM, 0x40, 0x400);
	ram[TASK_LIST_TAIL_PTR] = ram[TASK_LIST_HEAD_PTR] = 0xc0;
	ram[TASK_LIST_TAIL_PTR_HI] = ram[TASK_LIST_HEAD_PTR_HI] = 0x4c;
	memset(ram + MAIN_TASK_LIST, 0xff, 64);
	ram[GAME_MODE] = 3;
	ram[CLOCK_HUNDREDTHS] = 0x95;
	ram[CLOCK_SECONDS] = ram[CLOCK_MINUTES] = 0x59;
	ram[CLOCK_HOURS] = 0x99;
	check(0x01dc, 0);
	test_levels();
	test_coins();
	test_scores();
	test_effects();
	test_messages();
	test_turns();
	test_actors();
	printf("%u independent boundary cases passed\n", cases);
}
