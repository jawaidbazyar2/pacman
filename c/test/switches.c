/* Generate extra, disposable Z80 oracles solely through switch inputs.
 * No state injection, cheats, or changes to the game program. */
#include "lift.h"
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
	if (argc!=3 || (strcmp(argv[1],"rack") && strcmp(argv[1],"cocktail") && strcmp(argv[1],"service")))
		return 1;
	const int rack = !strcmp(argv[1],"rack");
	const int cocktail = !strcmp(argv[1],"cocktail");
	static Board board;
	Board *b = &board;
	board_init(b);
	board_load_cpu(b, "build/pacman.bin");
	if (cocktail)
		b->corpus.dsw1 = 0x3c; /* Free play, five lives, alternate names, no bonus. */
	if (corpus_open_record(b, argv[2]))
		return 1;
	unsigned seen = 0, top = 0;
	int frames = rack ? 18000 : cocktail ? 7000 : 1400;
	for (int i=0; i<frames; ++i) {
		b->input.clear_in0 = b->input.clear_in1 = 0;
		if (rack) {
			if (i>=400 && i<406)
				b->input.clear_in0 = 0x20;
			if (i>=470 && i<476)
				b->input.clear_in1 = 0x20;
			if (i>=800)
				b->input.clear_in0 = 0x10; /* Physical rack advance switch */
		} else if (cocktail) {
			b->input.clear_in1 = 0x80;
			if (i>=470 && i<476)
				b->input.clear_in1 |= 0x40;
			if (i>=800)
				b->input.clear_in1 |= (uint8_t)(1u << ((i/54)%4));
		} else if (i>=410 && i<800) {
			b->input.clear_in1 = 0x10;
			if (i>650) {
				b->input.clear_in0 = (uint8_t)(1u << ((i/13)%7));
				b->input.clear_in1 |= 0x20;
			}
		}
		board_frame(b);
		if (b->mismatch) {
			fprintf(stderr,"%s\n",b->corpus.mismatch_msg);
			return 1;
		}
		if (i < 700)
			continue;
		if (rack) {
			for (unsigned j=0; j<3; ++j)
				if (b->mem[0x4e06+j])
					seen |= 1u << j;
			if (b->mem[0x4e13]>top)
				top=b->mem[0x4e13];
			if (top>=20)
				break;
		} else if (cocktail) {
			if (b->latch[3] && b->mem[0x4e09]==1)
				seen=1;
		} else if (i>=1200 && b->mem[0x4e00]==1)
			seen=1;
	}
	corpus_close(b);
	printf("%s: %u frames, check=%u, highest level index=%u\n",argv[1],b->frame_index,seen,top);
	return rack ? seen!=7 || top<20 : seen!=1;
}
