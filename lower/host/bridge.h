#ifndef LOWER_BRIDGE_H
#define LOWER_BRIDGE_H

#include "lift.h"
#include "l65.h"
#include "entries.h"

enum { FAIL_BAD_TASK = 1, FAIL_BAD_POINTER = 2 };

extern unsigned lower_limit, lower_audit;
extern uint64_t lower_calls[LF_COUNT];
int lower_open(const char *path);
unsigned lower_find(const char *name);
const char *lower_name(unsigned id);
void lower_bind(Board *b);
void lower_run(unsigned id, L65Regs *regs);
uint16_t lower_address(const void *p);
void *lower_pointer(uint16_t addr);
uint16_t lower_text(const char *s);
int lower_selftest(void);

static inline uint16_t lower_pack(Coord c)
{
	return (uint16_t)(c.y | c.x << 8);
}

static inline uint16_t lower_pack_task(Task task)
{
	return (uint16_t)(task.id | task.param << 8);
}

void lower_save(void);
void lower_restore(uint16_t result, uint16_t out);
void lower_check(unsigned id, uint16_t result, uint16_t out);

#endif
