/* Drive the arcade's physical switches through all 256 boards. The rack
 * switch clears a board. Only the game updates the level index. */
#include "lift.h"

int main(int argc, char **argv)
{
	if (argc != 2)
		return 1;
	static Board b;
	board_init(&b);
	board_load_cpu(&b, "build/pacman.bin");
	if (corpus_open_record(&b, argv[1]))
		return 1;

	unsigned transitions = 0;
	uint8_t level = 0;
	for (unsigned i = 0; i < 110000 && transitions < 256; ++i) {
		b.input.clear_in0 = i >= 400 && i < 406 ? 0x20 : 0; /* coin */
		b.input.clear_in1 = i >= 470 && i < 476 ? 0x20 : 0; /* start */
		if (i >= 800)
			b.input.clear_in0 = 0x10;
		board_frame(&b);
		if (b.mismatch) {
			fprintf(stderr, "%s\n", b.corpus.mismatch_msg);
			return 1;
		}
		if (i >= 800 && b.mem[0x4e13] != level) {
			if (b.mem[0x4e13] != (uint8_t)(level + 1u)) {
				fprintf(stderr, "unexpected board change at frame %u\n", i);
				return 1;
			}
			level++;
			transitions++;
		}
	}
	corpus_close(&b);
	printf("rack switch: %u board transitions in %u arcade frames\n", transitions, b.frame_index);
	return transitions != 256;
}
