/* Phase 2 side of the test harness. */
#ifndef TEST_ARCADE_H
#define TEST_ARCADE_H

#include "lift.h"
#include <stdbool.h>

#include "probe.h"

typedef struct {
	uint8_t port[2]; /* active low, hold the last sample when a port isn't read */
	unsigned sampled;
	bool running, service;
	unsigned frames, partial;
	DrawBudget draw;
	LiftFrame input;
} Session;

void verify_routine(Board *b, uint16_t entry);
void test_edges(const uint8_t *rom);
int next_tick(Board *board, Session *session);
#endif
