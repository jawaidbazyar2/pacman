/* Exercise the same keyboard mapping and coin debounce as a live session. */
#include <SDL3/SDL.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
static bool keys[SDL_SCANCODE_COUNT];
static const bool *held_keys(int *count)
{
	(void)count;
	return keys;
}
#define SDL_GetKeyboardState held_keys
#include "../../lift/input.c"

int main(int argc, char **argv)
{
	static Board board;
	Board *b = &board;
	board_init(b);
	board_load_cpu(b, "build/pacman.bin");
	if (argc == 2 && corpus_open_record(b, argv[1]))
		return 1;
	for (int i=0; i<6000; ++i) {
		memset(keys, 0, sizeof keys);
		if ((i>=400 && i<406) || (i>=470 && i<476))
			keys[SDL_SCANCODE_KP_0] = true;
		if (i>=430 && i<436)
			keys[SDL_SCANCODE_2] = true; /* Cannot start with one credit. */
		if (i>=540 && i<546)
			keys[i%2 ? SDL_SCANCODE_2 : SDL_SCANCODE_KP_PLUS] = true;
		if (i>=800) {
			const int turns[] = {SDL_SCANCODE_KP_4, SDL_SCANCODE_KP_8,
				SDL_SCANCODE_KP_6, SDL_SCANCODE_KP_2};
			keys[turns[(i/52)%4]] = true;
		}
		input_poll(b);
		if (i>=540 && i<546)
			assert(b->input.clear_in1 == 0x40);
		board_frame(b);
		assert(!b->mismatch);
		if (i==450 || i==520 || i==720) {
			printf("%d credits=%u players=%u mode=%u\n", i, b->mem[0x4e6e],
			       1+b->mem[0x4e70], b->mem[0x4e00]);
			assert(b->mem[0x4e6e] == (i==450 ? 1 : i==520 ? 2 : 0));
			assert(b->mem[0x4e70] == (i==720));
		}
	}
	corpus_close(b);
	return 0;
}
