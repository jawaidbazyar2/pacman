/* Only two entry points cross from the cabinet to the game. There are
 * no native game definitions or callbacks in pacman-lower-only. */
#include "bridge.h"

void game_reset(Board *b)
{
	L65Regs r = {0};
	lower_bind(b);
	lower_run(LF_game_reset, &r);
}

void game_tick(Board *b)
{
	L65Regs r = {0};
	lower_bind(b);
	lower_run(LF_game_tick, &r);
}
