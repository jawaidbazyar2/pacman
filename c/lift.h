/* Shared state for the phase-2 Pac-Man host. */
#ifndef LIFT_H
#define LIFT_H

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#include "registers.h"

#define LIFT_CYCLES_PER_FRAME 50688
#define LIFT_WATCHDOG_FRAMES  16
#define LIFT_FB_W             288
#define LIFT_FB_H             224
#define LIFT_SCREEN_W         224
#define LIFT_SCREEN_H         288
#define LIFT_MAX_READS        8192
#define LIFT_DSW1_DEFAULT     0xC9
#define LIFT_FRAME_VER        3
#define LIFT_FRAME_HDR        24
#define LIFT_FRAME_BYTES      3176
/* Unused generator slot retained for MSPF v3 compatibility. */
#define LIFT_RAND_SEED 1u

enum {
	LIFT_STOP_BUDGET = 0,
	LIFT_STOP_IDLE = 1
};

typedef struct {
	uint8_t stop;
	uint16_t nreads;
	uint8_t reads[LIFT_MAX_READS];
} LiftFrame;

typedef struct {
	int have_gfx;
	int have_prom;
	uint8_t tile[256][8][8];
	uint8_t sprite[64][16][16];
	uint8_t rgb[32][3];
	uint8_t lookup[256];
} LiftGfx;

typedef struct {
	uint8_t reg[32];
	uint32_t counter[3];
	uint8_t prom[256];
	int have_prom;
} LiftAudio;

typedef struct {
	uint8_t clear_in0;
	uint8_t clear_in1;
	int quit;
	int toggle_record;
} LiftInput;

typedef struct {
	int recording;
	int replaying;
	char dir[512];
	uint32_t play_count;
	uint16_t read_pos;
	uint16_t replay_nreads;
	uint8_t replay_reads[LIFT_MAX_READS];
	FILE *inputs;
	FILE *frames;
	uint8_t dsw1;
	uint8_t reset_ram[0x1000];
	uint8_t packed[LIFT_FRAME_BYTES];
	char mismatch_msg[160];
} LiftCorpus;

typedef struct Board {
	Registers cpu;
	uint8_t mem[65536];
	uint8_t rom[0x4000];
	uint8_t spr2[16];
	uint8_t latch[8];
	uint32_t frames_since_kick;
	int irq_seen;
	int stop;
	int cycles_left;
	uint8_t ei_delay, prefix, halted;
	LiftFrame cur;
	LiftGfx gfx;
	LiftAudio audio;
	LiftInput input;
	LiftCorpus corpus;
	uint32_t frame_index;
	int mismatch;
	uint32_t rand_seed;
	uint32_t rand_state;
	uint8_t irq_vector;
} Board;

void board_init(Board *b);
void board_load_cpu(Board *b, const char *path);
void board_reset(Board *b);
void board_frame(Board *b);
uint8_t mem_read(Board *b, uint16_t addr);
void mem_write(Board *b, uint16_t addr, uint8_t value);
int task_idle(Board *b);

typedef void (*Routine)(Board *);
extern Routine native[0x4000];
void install_routines(void);
void missing_routine(Board *b);

#ifdef MIXED
void reference_run(Board *b);
extern uint64_t interpreted;
extern uint8_t executed[0x4000];
#endif

void video_load(Board *b, const char *tile_path, const char *sprite_path,
		const char *color_path, const char *pal_path);
void video_render(Board *b, uint8_t *rgb, int pitch);

void audio_load(Board *b, const char *prom_path);
void audio_render(Board *b, float *out, int nsamples);

void input_poll(Board *b);

int corpus_open_record(Board *b, const char *dir);
int corpus_open_replay(Board *b, const char *dir);
int corpus_begin_frame(Board *b);
void corpus_note_frame(Board *b);
void corpus_close(Board *b);
/* -1 when the records match. Otherwise the first differing offset, with a field name in msg. */
int corpus_diff_at(const uint8_t *expect, const uint8_t *got, char *msg, size_t cap);

#endif
