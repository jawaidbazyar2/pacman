/* Recreate a human session from runs of arcade switch settings.
 * Each line gives a decimal frame count and two hexadecimal masks of
 * active-low switches to press on IN0 and IN1. */
#include "lift.h"

int main(int argc, char **argv)
{
	static Board board;
	unsigned frames, in0, in1;
	int n;

	if (argc != 2)
		return 1;
	board_init(&board);
	board_load_cpu(&board, "build/pacman.bin");
	if (corpus_open_record(&board, argv[1]))
		return 1;
	while ((n = scanf("%u %x %x", &frames, &in0, &in1)) != EOF) {
		if (n != 3 || !frames || frames > 65535 || in0 > 255 || in1 > 255) {
			fprintf(stderr, "Invalid switch run at frame %u\n", board.frame_index);
			return 1;
		}
		board.input.clear_in0 = (uint8_t)in0;
		board.input.clear_in1 = (uint8_t)in1;
		for (unsigned i = 0; i < frames; ++i) {
			board_frame(&board);
			if (board.mismatch) {
				fprintf(stderr, "%s\n", board.corpus.mismatch_msg);
				return 1;
			}
		}
	}
	corpus_close(&board);
	return ferror(stdin) != 0;
}
