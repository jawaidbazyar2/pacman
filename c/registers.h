#ifndef PAC_REGISTERS_H
#define PAC_REGISTERS_H

#include <stdint.h>

/* Phase 2 keeps the register contract across C calls, including the shadow
 * pairs. No decoder, code fetch or Z80 library is used by the C game. */
typedef union {
	uint16_t word;
	struct {
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
		uint8_t hi, lo;
#else
		uint8_t lo, hi;
#endif
	};
} Pair;

typedef struct {
	uint16_t pc, sp, ix, iy, wz;
	Pair af, bc, de, hl;
	uint16_t af2, bc2, de2, hl2;
	uint8_t i, r, iff1, iff2, im, q, int_line, halt_line;
} Registers;

#endif
