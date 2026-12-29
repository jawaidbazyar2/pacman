#ifndef TEST_PROBE_H
#define TEST_PROBE_H
/* The two builds have different Board types. Pass just the shared
 * hardware and the input reads consumed by this call. */
#include <stdint.h>

typedef struct {
	uint8_t mem[0x1000], latch[8], voice[32], positions[16];
	uint32_t watchdog;
} Hardware;

void probe_init(const uint8_t *rom);
int probe_call(uint16_t entry, uint8_t param, Hardware *hw, uint8_t dip,
               const uint8_t *reads, uint16_t count);

/* Only meaningful on a tick interrupted inside a drawing call. */
typedef struct {
	unsigned tasks; /* foreground calls started this tick */
	unsigned cells; /* video writes so far in the last call this tick */
} DrawBudget;

int probe_frame(Hardware *hw, uint8_t dip, const uint8_t port[2],
                const uint8_t *reads, uint16_t count, const DrawBudget *budget);
#endif
