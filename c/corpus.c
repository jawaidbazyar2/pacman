/* Use the original v3 writer and comparator unchanged, including registers,
 * stack, all work RAM, per-read input consumption and the watchdog. */
#include "lift.h"
#define Z80_PC(r)     (r).pc
#define Z80_SP(r)     (r).sp
#define Z80_AF(r)     (r).af.word
#define Z80_BC(r)     (r).bc.word
#define Z80_DE(r)     (r).de.word
#define Z80_HL(r)     (r).hl.word
#define Z80_AF_(r)    (r).af2
#define Z80_BC_(r)    (r).bc2
#define Z80_DE_(r)    (r).de2
#define Z80_HL_(r)    (r).hl2
#define Z80_IX(r)     (r).ix
#define Z80_IY(r)     (r).iy
#define Z80_MEMPTR(r) (r).wz
#include "../lift/corpus.c"
