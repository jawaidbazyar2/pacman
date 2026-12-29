/* Pac-Man's byte-addressed work area. All original words are little-endian.
 * The screen, color plane and hardware sprite slots live outside this map. */
#ifndef IDIOM_RAM_H
#define IDIOM_RAM_H

#include <stddef.h>
#include <stdint.h>

#define WORK_RAM_BASE 0x4C00u
#define WORK_RAM_END  0x4FEFu
#define WORK_RAM_SIZE 0x3F0u

/* A position or step, Y first as the game stores it. */
typedef struct Coord {
	uint8_t y;
	uint8_t x;
} Coord;

typedef struct SpriteCode {
	uint8_t code;  /* sprite number and the two flip bits */
	uint8_t color;
} SpriteCode;

typedef struct SpritePos {
	uint8_t x;
	uint8_t y;
} SpritePos;

#pragma pack(push, 1)

/* A 32-bit speed pattern that rotates left once per call. The actor
 * steps when a 1 rotates out. Bytes 0-1 are the high word, 2-3 the low. */
typedef struct SpeedPattern {
	uint16_t high, low;
} SpeedPattern;

#if !defined(__BYTE_ORDER__) || __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__
#error "Pac-Man work RAM requires a little-endian target"
#endif

/* One sound channel, 16 bytes. Effects and songs share the layout except
 * for bytes 3-10. Effects copy those from their 8-byte table entry. Songs
 * set them with commands F1-F4 and keep the song pointer in them. */
typedef struct SoundChannel {
	uint8_t requests;      /* +0 bitmask of sounds requested */
	uint8_t unused1;  /* +1 */
	uint8_t active_bit;  /* +2 the bit now playing */
	union {
		struct {
			uint8_t shape;       /* +3 bits 6-4 octave shift, low bits wave select */
			uint8_t base;        /* +4 starting frequency */
			uint8_t step;        /* +5 added to the frequency each frame */
			uint8_t length;      /* +6 bits 6-0 frames per sweep, bit 7 reverse */
			uint8_t repeat_step; /* +7 added to the base on each repeat */
			uint8_t repeats;     /* +8 sweeps left, 0 forever */
			uint8_t volume0;     /* +9 volume; bits 7-4 also give the type */
			uint8_t volume_step; /* +10 added to the volume on each repeat */
		} sweep;
		struct {
			uint8_t select;   /* +3 wave select, command F1 */
			uint8_t octave;   /* +4 command F2 */
			uint8_t unused5;  /* +5 */
			uint16_t position; /* +6 next command in the song */
			uint8_t unused8;  /* +8 */
			uint8_t volume0;  /* +9 volume, command F3 */
			uint8_t unused10; /* +10 */
		} sequence;
	};
	uint8_t type;     /* +11 volume envelope 0-15 (songs: command F4) */
	uint8_t duration; /* +12 frames left */
	uint8_t dir;      /* +13 effects: bit 0 sweeping back. songs: the note */
	uint8_t freq;     /* +14 base frequency */
	uint8_t volume;   /* +15 */
} SoundChannel;

_Static_assert(sizeof(SoundChannel) == 16, "SoundChannel");
_Static_assert(offsetof(SoundChannel, sweep.volume_step) == 10, "SoundChannel.sweep");
_Static_assert(offsetof(SoundChannel, sequence.position) == 6, "SoundChannel.sequence");
_Static_assert(offsetof(SoundChannel, volume) == 15, "SoundChannel.volume");

typedef struct {
	uint8_t id, param;
} Task;

typedef struct {
	uint8_t timer, id, param;
} TimedTask;

typedef struct {
	uint8_t digits[3]; /* packed decimal, least significant pair first */
	uint8_t bonus_awarded;
} Score;

/* The waiting player's entire board is exchanged on a turn change. */
typedef struct {
	uint16_t difficulty;
	uint8_t fruit1_released, fruit2_released;
	uint8_t dots_eaten;
	uint8_t exit_count[3]; /* pink, blue, orange */
	uint8_t died_this_level;
	uint8_t level_number;
	uint8_t lives_real, lives_displayed;
	uint8_t pill_bitmap[30];
	uint8_t power_pill_data[4];
} Player;

typedef struct {
	uint8_t freq[4];
	uint8_t volume;
} Voice;

typedef struct {
	uint8_t freq[5]; /* only the first voice has five frequency nibbles */
	uint8_t volume;
	Voice second, third;
} Voices;

_Static_assert(sizeof(Coord) == 2, "position");
_Static_assert(sizeof(Task) == 2, "foreground task");
_Static_assert(sizeof(TimedTask) == 3, "timer slot");
_Static_assert(sizeof(SpeedPattern) == 4, "movement pattern");
_Static_assert(sizeof(Score) == 4, "player score");
_Static_assert(sizeof(Player) == 46, "player record");
_Static_assert(offsetof(Player, pill_bitmap) == 12, "pellet bitmap");
_Static_assert(sizeof(Voices) == 16, "frequency/volume buffer");

typedef struct WorkRam {
	SpriteCode sprite[8]; /* $4C00 sprite code and color by slot (SPR_*). Code bits 7-6 are the flips */
	SpritePos sprite_pos[8]; /* $4C10 sprite positions by slot, in hardware order */
	SpriteCode sprite_out[8]; /* $4C20 vblank's copy of sprite[], flips rotated into bits 1-0, for $4FF0 */
	SpritePos sprite_pos_out[8]; /* $4C30 vblank's copy of sprite_pos[], for $5060 */
	uint8_t reserved_display[64]; /* $4C40 */
	uint16_t task_tail; /* $4C80 */
	uint16_t task_head; /* $4C82 */
	uint8_t sound_counter; /* $4C84 VBLANK sound counter */
	uint8_t countdown; /* $4C85 unused down counter */
	uint8_t clock[4]; /* $4C86 hundredths, seconds, minutes, hours */
	uint8_t clock_limit_changes; /* $4C8A counter-limit changes this frame */
	uint8_t random_x5; /* $4C8B random (unused) */
	uint8_t random_x13; /* $4C8C random (unused) */
	uint8_t gap_4c8d[3]; /* $4C8D undocumented */
	TimedTask timers[16]; /* $4C90 */
	Task tasks[32]; /* $4CC0 */
	Coord pos[5]; /* $4D00 actor pixel positions (ACT_*) */
	Coord mid_tile[5]; /* $4D0A actor tile, taken at the middle of the sprite */
	Coord step[5]; /* $4D14 actor direction as a tile step */
	Coord next_step[5]; /* $4D1E ghosts' chosen step; Pac's wanted step */
	uint8_t prev_dir[4]; /* $4D28 ghosts' previous direction (ACT_*) */
	uint8_t dir[5]; /* $4D2C actor direction (ACT_*), DIR_* */
	Coord tile[5]; /* $4D31 actor tile position */
	uint8_t path_best_dir; /* $4D3B pathfinding: best orientation found */
	uint8_t pac_wanted_dir; /* $4D3C wanted pacman orientation */
	uint8_t path_opposite_dir; /* $4D3D pathfinding: opposite orientation */
	Coord path_from; /* $4D3E pathfinding: the ghost's tile */
	Coord path_target; /* $4D40 pathfinding: the target tile */
	Coord path_try; /* $4D42 pathfinding: the neighbor tile being tried */
	uint16_t path_min_dist; /* $4D44 */
	SpeedPattern pac_speed[2]; /* $4D46 Pac speed: normal, then energized */
	SpeedPattern elroy2_speed; /* $4D4E red's cruise elroy 2 speed */
	SpeedPattern elroy1_speed; /* $4D52 red's cruise elroy 1 speed */
	SpeedPattern ghost_speed[4][3]; /* $4D56 by ghost, then SPEED_* */
	uint16_t ghost_orient_table[7]; /* $4D86 */
	uint8_t ghost_home_move_counter; /* $4D94 counter: ghost movement inside home */
	uint16_t ghost_leave_home_units; /* $4D95 */
	uint16_t ghost_leave_home_idle; /* $4D97 */
	uint8_t tunnel_slow[4]; /* $4D99 ghost is in a tunnel slowdown area */
	uint8_t pac_move_delay; /* $4D9D delay to update pacman movement */
	uint8_t pills_since_pac_move; /* $4D9E pills eaten before last pacman move */
	uint8_t pills_after_death; /* $4D9F pills eaten after death (ghost release) */
	uint8_t substate[4]; /* $4DA0 ghost substate while alive */
	uint8_t ghosts_killed_pending; /* $4DA4 colliding ghost slot, 0 for none */
	uint8_t pac_death_anim; /* $4DA5 pacman dead animation state */
	uint8_t power_pill_active; /* $4DA6 power pill effect active */
	uint8_t frightened[4]; /* $4DA7 ghost is blue */
	uint8_t kill_ghost_state; /* $4DAB killing ghost state (0=none, 1-4=which) */
	uint8_t ghost_state[4]; /* $4DAC ghost state: 0 alive, else eyes/returning home */
	uint8_t difficulty_spare; /* $4DB0 difficulty related, appears unused */
	uint8_t reverse[5]; /* $4DB1 actor must reverse (ACT_*) */
	uint8_t cruise_elroy_1; /* $4DB6 1st difficulty / cruise elroy 1 flag */
	uint8_t cruise_elroy_2; /* $4DB7 2nd difficulty / cruise elroy 2 flag */
	uint8_t exit_limit[3]; /* $4DB8 release thresholds for pink, blue, orange */
	uint8_t elroy1_pill_threshold; /* $4DBB pills remaining for cruise elroy 1 */
	uint8_t elroy2_pill_threshold; /* $4DBC pills remaining for cruise elroy 2 */
	uint16_t frightened_time; /* $4DBD */
	uint8_t pac_entering_tunnel; /* $4DBF 1 if pacman about to enter tunnel */
	uint8_t ghost_anim_phase; /* $4DC0 changes every 8 frames; ghost anim */
	uint8_t ghost_orient_index; /* $4DC1 orientation-change table index */
	uint16_t ghost_orient_counter; /* $4DC2 */
	uint8_t frame_div8_counter; /* $4DC4 0..8; do work every 8 frames */
	uint16_t death_counter; /* $4DC5 */
	uint8_t path_try_dir; /* $4DC7 current orientation being tried */
	uint8_t frightened_flash_counter; /* $4DC8 ghost color flash under big pill */
	uint16_t rng_rom_ptr; /* $4DC9 */
	uint16_t frightened_timer; /* $4DCB */
	uint8_t gap_4dcd; /* $4DCD undocumented */
	uint8_t coin_blink_counter; /* $4DCE after insert coin; LED / 1UP blink */
	uint8_t power_pill_flash_counter; /* $4DCF power pill flash counter */
	uint8_t ghosts_killed_count; /* $4DD0 current killed ghosts 0..4 */
	uint8_t killed_ghost_anim; /* $4DD1 killed ghost animation state */
	Coord fruit_pos; /* $4DD2 FRUITP: fruit position */
	uint8_t fruit_points; /* $4DD4 FVALUE: fruit points entry, or 0 */
	uint8_t gap_4dd5; /* $4DD5 undocumented */
	uint8_t start_button_wait; /* $4DD6 LED/start-button wait state */
	uint8_t gap_4dd7[41]; /* $4DD7 undocumented */
	uint8_t game_mode; /* $4E00 main routine number (init/demo/coin/play) */
	uint8_t power_on_state; /* $4E01 startup work queued */
	uint8_t attract_state; /* $4E02 character introductions, chase and demo */
	uint8_t start_state; /* $4E03 start prompt and opening sequence */
	uint8_t level_state; /* $4E04 current LEVEL_* state */
	uint8_t gap_4e05; /* $4E05 undocumented */
	uint8_t cutscene1_state; /* $4E06 first cutscene state (pac-man) */
	uint8_t cutscene2_state; /* $4E07 second cutscene state */
	uint8_t cutscene3_state; /* $4E08 third cutscene state */
	uint8_t player_number; /* $4E09 current player: 0=P1, 1=P2 */
	Player player; /* $4E0A active player */
	Player waiting; /* $4E38 inactive player */
	uint8_t in_service_hist; /* $4E66 last 4 SERVICE1 samples */
	uint8_t in_coin2_hist; /* $4E67 last 4 COIN2 samples */
	uint8_t in_coin1_hist; /* $4E68 last 4 COIN1 samples */
	uint8_t coin_counter; /* $4E69 coin→credits counter */
	uint8_t coin_counter_timeout; /* $4E6A coin counter timeout */
	uint8_t dip_coins_per_credit; /* $4E6B coins per credit (from DSW) */
	uint8_t coins_inserted; /* $4E6C number of coins inserted */
	uint8_t dip_credits_per_coin; /* $4E6D credits per coin */
	uint8_t credits; /* $4E6E credits; 0xFF = free play */
	uint8_t dip_lives; /* $4E6F lives per game (from DSW) */
	uint8_t two_players; /* $4E70 1 for a two-player game */
	uint8_t dip_bonus_life; /* $4E71 bonus life threshold */
	uint8_t dip_cocktail; /* $4E72 cocktail mode */
	uint16_t dip_difficulty_ptr; /* $4E73 */
	uint8_t ghost_names_mode; /* $4E75 ghost names mode 0/1 */
	uint8_t gap_4e76[10]; /* $4E76 undocumented */
	Score score[2]; /* $4E80 */
	uint8_t high_score[3]; /* $4E88 */
	uint8_t gap_4e8b; /* $4E8B undocumented */
	Voices voices; /* $4E8C */
	SoundChannel effect[3]; /* $4E9C effect channels 1-3 (CH1_E_* ...) */
	SoundChannel wave[3]; /* $4ECC song channels 1-3 (CH1_W_* ...) */
	uint8_t reserved[196]; /* $4EFC */
	uint8_t gap_4fc0[48]; /* $4FC0 undocumented */
} WorkRam;
#pragma pack(pop)

_Static_assert(sizeof(WorkRam) == WORK_RAM_SIZE, "work RAM size");
#define RAM_ADDR(field) ((uint16_t)(WORK_RAM_BASE + offsetof(WorkRam, field)))
#define MAIN_TASK_LIST RAM_ADDR(tasks)

const char *work_ram_name(uint16_t addr);

#endif
