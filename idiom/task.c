/* $0042 and $238D. The cabinet stores absolute queue pointers. Keep that
 * representation in RAM and do the ring arithmetic in task slots. */
#include "game.h"

static Task *next_slot(Board *b, uint16_t *cursor)
{
	uint16_t offset = (uint16_t)(*cursor - MAIN_TASK_LIST);
	if (offset >= sizeof b->ram.tasks || offset % sizeof(Task) != 0) {
		b->mismatch = 1;
		snprintf(b->corpus.mismatch_msg, sizeof b->corpus.mismatch_msg,
		         "frame %u invalid task list pointer $%04X", b->frame_index, *cursor);
		return NULL;
	}
	*cursor = (uint16_t)(MAIN_TASK_LIST + (offset + sizeof(Task)) % sizeof b->ram.tasks);
	return &b->ram.tasks[offset / sizeof(Task)];
}

void queue_task(Board *b, uint8_t id, uint8_t param)
{
	uint16_t tail = b->ram.task_tail;
	Task *slot = next_slot(b, &tail);
	if (!slot)
		return;
	*slot = (Task){id, param};
	b->ram.task_tail = tail;
}

bool take_task(Board *b, Task *task)
{
	uint16_t head = b->ram.task_head;
	Task *slot = next_slot(b, &head);
	if (!slot || slot->id & 0x80)
		return false;
	*task = *slot;
	*slot = (Task){0xff, 0xff};
	b->ram.task_head = head;
	return true;
}
