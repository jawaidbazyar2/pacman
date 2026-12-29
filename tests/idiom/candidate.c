#include "../../idiom/game.h"
#include "probe.h"

static Board candidate, game;

static void give_inputs(Board *b, uint8_t dip, const uint8_t *reads, uint16_t count)
{
	b->corpus.dsw1 = dip;
	b->corpus.replaying = true;
	b->cur.nreads = b->corpus.read_pos = 0;
	b->corpus.replay_nreads = count;
	memcpy(b->corpus.replay_reads, reads, count);
}

static void collect(Hardware *hw, const Board *b)
{
	memcpy(hw->mem, b->mem + 0x4000, sizeof hw->mem);
	memcpy(hw->latch, b->latch, sizeof hw->latch);
	memcpy(hw->positions, b->spr2, sizeof hw->positions);
	memcpy(hw->voice, b->audio.reg, sizeof hw->voice);
	hw->watchdog = b->frames_since_kick;
}

/* Only this test defers video writes. The game produces all addresses and
 * values itself. The budget supplies two counts, never bytes from the
 * expected screen or from work RAM. Keep the remainder for the next tick
 * so an intervening VBLANK can paint over the same cells. */
typedef struct { uint16_t addr; uint8_t value; } Cell;
static Cell deferred[(256 + 7) * 8]; /* worst case, board 256 fruit row */
static unsigned used, start, remaining;
static bool limited;

void commit_write(Board *b, uint16_t addr, uint8_t data);

void board_mem_write(Board *b, uint16_t addr, uint8_t data)
{
	if (limited && b == &game && (addr & 0x5800) == 0x4000) {
		if (!remaining) {
			if (used == sizeof deferred / sizeof deferred[0])
				b->mismatch = 1;
			else
				deferred[used++] = (Cell){addr, data};
			return;
		}
		remaining--;
	}
	commit_write(b, addr, data);
}

static void flush_cells(Board *b, unsigned cells)
{
	while (start < used && cells) {
		Cell c = deferred[start++];
		commit_write(b, c.addr, c.value);
		cells--;
	}
	if (start == used)
		start = used = 0;
}


void probe_init(const uint8_t *rom)
{
	memset(&candidate, 0, sizeof candidate);
	memcpy(candidate.rom, rom, sizeof candidate.rom);
	memset(&game, 0, sizeof game);
	memcpy(game.rom, rom, sizeof game.rom);
	start = used = 0;
	limited = false;
}

int probe_call(uint16_t entry, uint8_t param, Hardware *hw, uint8_t dip,
               const uint8_t *reads, uint16_t count)
{
	Board *b = &candidate;
	memcpy(b->mem + 0x4000, hw->mem, sizeof hw->mem);
	memcpy(b->latch, hw->latch, sizeof hw->latch);
	memcpy(b->spr2, hw->positions, sizeof hw->positions);
	memcpy(b->audio.reg, hw->voice, sizeof hw->voice);
	b->frames_since_kick = hw->watchdog;
	give_inputs(b, dip, reads, count);
	b->mismatch = b->restart = 0;
	switch (entry) {
#define CHECK(address, expr) case address: expr; break;
#include "points.def"
#undef CHECK
	default: return 1;
	}
	collect(hw, b);
	return b->mismatch || b->cur.nreads != count || memcmp(b->cur.reads, reads, count);
}

/* End-to-end run starting from cleared RAM, separate from the disposable
 * per-routine board. Only a split frame needs a limit on foreground work. */
int probe_frame(Hardware *hw, uint8_t dip, const uint8_t port[2],
                const uint8_t *reads, uint16_t count, const DrawBudget *budget)
{
	Board *b = &game;
	b->corpus.dsw1 = dip;
	b->input.clear_in0 = (uint8_t)~port[0];
	b->input.clear_in1 = (uint8_t)~port[1];
	b->cur.nreads = 0;
	if (!b->started) {
		game_tick(b);
	} else {
		vblank(b);
		if (b->restart) {
			start = used = 0;
			game_reset(b);
			game_tick(b);
		} else if (!budget) {
			flush_cells(b, used);
			while (!b->mismatch && run_next_task(b))
				;
		} else if (!budget->tasks) {
			if (budget->cells > used - start)
				return 1;
			flush_cells(b, budget->cells);
		} else {
			flush_cells(b, used);
			for (unsigned i = 1; i < budget->tasks; ++i)
				if (!run_next_task(b))
					return 1;
			remaining = budget->cells;
			limited = true;
			bool ran = run_next_task(b);
			limited = false;
			if (!ran || remaining)
				return 1;
		}
	}
	b->frame_index++;
	b->frames_since_kick++;
	collect(hw, b);
	return b->mismatch || b->cur.nreads != count || memcmp(b->cur.reads, reads, count);
}
