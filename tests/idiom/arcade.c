/* Replay the unmodified cycle-accurate C port. Observe switch samples for
 * the run-to-idle reference and count foreground work for the optional
 * arcade timing test. Neither observer changes the original board. */
#include "arcade.h"

uint8_t phase2_read(Board *, uint16_t);
void phase2_write(Board *, uint16_t, uint8_t);
static Board *observed;
static Session *trace;

uint8_t mem_read(Board *b, uint16_t addr)
{
	uint8_t value = phase2_read(b, addr);
	if (b == observed && (addr & 0x5f80) == 0x5000) {
		unsigned i = (addr >> 6) & 1;
		if ((trace->sampled & (1u << i)) && trace->port[i] != value) {
			fprintf(stderr, "frame %u: IN%u changed within a refresh\n", b->frame_index, i);
			b->mismatch = 1;
		}
		trace->port[i] = value;
		trace->sampled |= 1u << i;
	}
	return value;
}

void mem_write(Board *b, uint16_t addr, uint8_t data)
{
	/* VBLANK disables interrupts on entry and enables them on return.
	 * Only foreground writes count toward a split drawing operation. */
	if (b == observed && b->latch[0]) {
		if (addr == 0x4c82) { /* foreground queue head moved */
			trace->draw.tasks++;
			trace->draw.cells = 0;
		} else if ((addr & 0x5800) == 0x4000)
			trace->draw.cells++;
	}
	phase2_write(b, addr, data);
}

static bool painting(uint16_t pc)
{
	return (pc >= 8 && pc <= 12) ||             /* screen or color fill */
	       (pc >= 0x23ed && pc < 0x2487) ||   /* walls or pills */
	       (pc >= 0x24d7 && pc < 0x253d) ||   /* maze colors */
	       (pc >= 0x2a35 && pc < 0x2a5a) ||   /* remove old pills */
	       (pc >= 0x2b7e && pc < 0x2ba1) ||   /* draw icon or block */
	       (pc >= 0x2bea && pc < 0x2c44);     /* board 256 fruit row */
}

/* Every arcade frame is verified, including ROM/RAM tests. Expose only
 * game ticks. A service switch press and the subsequent startup form
 * one restart tick, carrying the input that caused the restart. */
int next_tick(Board *b, Session *s)
{
	if (!b->frame_index)
		*s = (Session){.port = {0xff, 0xff}};
	s->service = false;
	uint8_t service_port[2] = {0};
	while (b->frame_index < b->corpus.play_count) {
		s->draw = (DrawBudget){0};
		s->sampled = 0;
		trace = s;
		observed = b;
		board_frame(b);
		observed = NULL;
		if (b->mismatch) {
			fprintf(stderr, "%s\n", b->corpus.mismatch_msg);
			return -1;
		}
		uint16_t pc = b->cpu.pc;
		if (!s->running) {
			if (pc < 0x238d || pc > 0x2392 || b->irq_vector != 0xfc || b->cpu.sp != 0x4fc0)
				continue;
			s->running = true;
			if (!s->service)
				s->input = b->cur;
			else {
				s->port[0] = service_port[0];
				s->port[1] = service_port[1];
			}
		} else if (pc >= 0x230b && pc <= 0x234b) {
			s->input = b->cur;
			service_port[0] = s->port[0];
			service_port[1] = s->port[1];
			s->service = true;
			s->running = false;
			continue;
		} else {
			s->input = b->cur;
			if (b->cur.stop != LIFT_STOP_IDLE) {
				if (!painting(pc)) {
					fprintf(stderr, "frame %u: unexpected overrun at $%04x\n",
					        b->frame_index - 1, pc);
					return -1;
				}
				s->partial++;
			}
		}
		s->frames++;
		return 1;
	}
	if (!s->running || !s->frames || fgetc(b->corpus.inputs) != EOF) {
		fprintf(stderr, "incomplete session or trailing inputs\n");
		return -1;
	}
	return 0;
}
