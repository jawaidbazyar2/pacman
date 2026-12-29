/* Pac-Man movement, cornering, food and death animation. */
#include "game.h"

#define PILL_DELAY  1u /* pause after eating a pill */
#define ENERGIZER_DELAY 6u
#define NOT_EATING  0xFFu

/* Fruit score: the timed task that erases the points text. */
#define FRUIT_POINTS_TIMER TIMER(1, 0x14)

static bool centered(const WorkRam *ram)
{
	const Coord *pos = &ram->pos[ACT_PAC];
	uint8_t across = (ram->dir[ACT_PAC] & 0x01u) != 0 ? pos->y : pos->x;

	return (across & 0x07u) == 4;
}

/* Test the tile one step from Pac-Man. */
static bool wall_ahead(Board *b, Coord step)
{
	return is_wall(tile_at(b, coord_add(b->ram.tile[ACT_PAC], step)));
}

/* $199B. The stationary fruit is eaten only at its exact center.
 * The score is a text message that outlives the fruit sprite. */
static void check_fruit(Board *b)
{
	WorkRam *ram = &b->ram;
	if (!ram->fruit_pos.y || !ram->fruit_points ||
	    !coord_eq(ram->pos[ACT_PAC], (Coord){0x94, 0x80}))
		return;
	queue_task(b, TASK_ADD_SCORE, ram->fruit_points);
	queue_task(b, TASK_TEXT, (uint8_t)(ram->fruit_points + 0x15));
	clear_fruit_pos(b);
	queue_timed(b, FRUIT_POINTS_TIMER, TT_ERASE_FRUIT_SCORE, 0);
	ram->effect[2].requests |= SOUND_FRUIT;
}

/* $19D2. A pill costs one frame of movement and an energizer costs six.
 * The munch sound alternates between two halves. */
static void eat_pill(Board *b)
{
	WorkRam *ram = &b->ram;
	uint16_t cell = tile_cell(ram->tile[ACT_PAC]);
	uint8_t tile = board_mem_read(b, cell);
	bool energizer = tile == TILE_ENERGIZER;

	ram->pac_move_delay = NOT_EATING;
	if (tile != TILE_PILL && !energizer)
		return;
	ram->player.dots_eaten++;
	board_mem_write(b, cell, TILE_BLANK);
	queue_task(b, TASK_ADD_SCORE, energizer ? SCORE_ENERGIZER : SCORE_PILL);
	ram->pac_move_delay = energizer ? ENERGIZER_DELAY : PILL_DELAY;
	count_house_pill(b);
	start_fright(b);
	uint8_t munch = (ram->player.dots_eaten & 1u) ? SOUND_MUNCH_B : SOUND_MUNCH_A;
	uint8_t other = (uint8_t)(ram->effect[2].requests & ~(SOUND_MUNCH_A | SOUND_MUNCH_B));
	ram->effect[2].requests = (uint8_t)(other | munch);
}

/* $1985. Entering a tunnel suppresses both food checks. */
static void arrive(Board *b, Coord pos)
{
	WorkRam *ram = &b->ram;
	bool entering = ram->pac_entering_tunnel != 0;

	ram->pos[ACT_PAC] = pos;
	ram->tile[ACT_PAC] = pos_to_tile(pos);
	ram->pac_entering_tunnel = 0;
	if (entering)
		return;
	check_fruit(b);
	eat_pill(b);
}

/* $1950. Move one pixel and pull the perpendicular axis toward the
 * center of the lane. This lets Pac-Man round corners early. */
static void pac_step(Board *b)
{
	WorkRam *ram = &b->ram;
	Coord pos = coord_add(ram->pos[ACT_PAC], ram->step[ACT_PAC]);
	uint8_t *across = (ram->dir[ACT_PAC] & 0x01u) != 0 ? &pos.x : &pos.y;

	if ((*across & 0x07u) < 4)
		(*across)++;
	else if ((*across & 0x07u) > 4)
		(*across)--;
	arrive(b, pos);
}

/* Holding a direction changes both the step and the facing. */
static void adopt_step(Board *b, bool turn)
{
	WorkRam *ram = &b->ram;

	ram->step[ACT_PAC] = ram->next_step[ACT_PAC];
	if (turn)
		ram->dir[ACT_PAC] = ram->pac_wanted_dir;
	pac_step(b);
}

/* $18E4. A blocked turn keeps Pac-Man moving in the old direction.
 * Without joystick input he stops at the center of a blocked tile. */
static void try_turn(Board *b, bool held)
{
	WorkRam *ram = &b->ram;

	if (!wall_ahead(b, ram->next_step[ACT_PAC])) {
		adopt_step(b, held);
		return;
	}
	if (held) {
		if (wall_ahead(b, ram->step[ACT_PAC]) && centered(ram))
			return;
		pac_step(b);
		return;
	}
	if (centered(ram))
		return;
	adopt_step(b, true);
}

/* The stick picks the wanted direction. */
static void request_turn(Board *b, uint8_t dir)
{
	WorkRam *ram = &b->ram;

	ram->pac_wanted_dir = dir;
	ram->next_step[ACT_PAC] = dir_step(b, dir);
	try_turn(b, true);
}

/* Horizontal turns take effect immediately in the tunnel. */
static void turn_in_tunnel(Board *b, uint8_t dir)
{
	WorkRam *ram = &b->ram;

	ram->dir[ACT_PAC] = dir;
	ram->step[ACT_PAC] = dir_step(b, dir);
	pac_step(b);
}

/* $1A1C. Demo steering chooses a step at each tile center. */
static void demo_move(Board *b)
{
	WorkRam *ram = &b->ram;
	uint8_t along = ram->step[ACT_PAC].y == 0 ? ram->pos[ACT_PAC].x : ram->pos[ACT_PAC].y;

	if ((along & 0x07u) == 4) {
		if (!tunnel_wrap(ram, ACT_PAC))
			queue_task(b, TASK_DEMO_STEER, 0);
		ram->mid_tile[ACT_PAC] = coord_add(ram->mid_tile[ACT_PAC], ram->next_step[ACT_PAC]);
		ram->step[ACT_PAC] = ram->next_step[ACT_PAC];
		ram->dir[ACT_PAC] = ram->pac_wanted_dir;
	}
	arrive(b, coord_add(ram->pos[ACT_PAC], ram->step[ACT_PAC]));
}

/* The control port bits are active low. */
enum { STICK_UP = 0x01, STICK_LEFT = 0x02, STICK_RIGHT = 0x04, STICK_DOWN = 0x08 };

/* Demo and intermission movement use automatic steering. Cocktail
 * player two uses the second joystick on IN1. */
static void steer(Board *b, bool tunnel, bool player2_cocktail)
{
	WorkRam *ram = &b->ram;
	uint8_t in;

	if (tunnel)
		ram->pac_entering_tunnel = 1;
	if (ram->game_mode == MODE_ATTRACT || ram->level_state >= LEVEL_FLASH_BACK) {
		demo_move(b);
		return;
	}
	in = board_mem_read(b, player2_cocktail ? IN1 : IN0);
	if (tunnel) {
		if ((in & STICK_LEFT) == 0)
			turn_in_tunnel(b, DIR_LEFT);
		else if ((in & STICK_RIGHT) == 0)
			turn_in_tunnel(b, DIR_RIGHT);
		else
			pac_step(b);
	} else if ((in & STICK_LEFT) == 0) {
		request_turn(b, DIR_LEFT);
	} else if ((in & STICK_RIGHT) == 0) {
		request_turn(b, DIR_RIGHT);
	} else if ((in & STICK_UP) == 0) {
		request_turn(b, DIR_UP);
	} else if ((in & STICK_DOWN) == 0) {
		request_turn(b, DIR_DOWN);
	} else {
		ram->next_step[ACT_PAC] = ram->step[ACT_PAC];
		try_turn(b, false);
	}
}

/* $1806. After the eating delay the speed pattern controls movement. */
void move_pac(Board *b)
{
	WorkRam *ram = &b->ram;
	uint8_t x;

	if (ram->pac_move_delay != NOT_EATING) {
		ram->pac_move_delay--;
		return;
	}
	if (!speed_tick(&ram->pac_speed[ram->power_pill_active != 0 ? 1 : 0]))
		return;
	ram->pills_since_pac_move = ram->player.dots_eaten;
	x = ram->tile[ACT_PAC].x;
	steer(b, x < 0x21 || x >= 0x3B, (ram->player_number & ram->dip_cocktail) != 0);
}

/* $2675 (task $1E): clear the fruit and every actor's position, which
 * takes them off screen. */
void clear_actor_positions(Board *b)
{
	WorkRam *ram = &b->ram;

	memset(&ram->fruit_pos, 0, sizeof ram->fruit_pos);
	memset(ram->pos, 0, sizeof ram->pos);
}

/* $1291: the death animation, one state per call. States 1-4 wait,
 * 5-15 show the spin, each until the counter reaches its frame, and
 * 16 takes a life and advances the level state. */
void pac_death(Board *b)
{
	WorkRam *ram = &b->ram;
	uint8_t state = ram->pac_death_anim;
	uint16_t count;
	uint8_t code;
	uint16_t until;

	if (state == 0 || state > 16)
		return;
	count = (uint16_t)(ram->death_counter + 1u);
	if (state < 5) {
		ram->death_counter = count;
		if (count == 0x78)
			ram->pac_death_anim = 5;
		return;
	}
	if (state == 16) {
		ram->sprite[SPR_PAC].code = 0x3F;
		ram->death_counter = count;
		if (count != 0x1B8)
			return;
		ram->player.lives_real--;
		ram->player.lives_displayed--;
		clear_actor_positions(b);
		ram->level_state++;
		return;
	}
	if (state == 5)
		memset(ram->pos, 0, 4 * sizeof ram->pos[0]);
	else if (state == 6)
		ram->effect[2].requests |= SOUND_DYING;
	else if (state == 15)
		ram->effect[2].requests = SOUND_DEATH_END;
	code = (uint8_t)(0x34u + (state - 5u));
	until = state == 15 ? 0x159u : (uint16_t)(0xB4u + 15u * (state - 5u));
	/* Face the animation toward player two at a cocktail table. */
	if ((ram->player_number & ram->dip_cocktail) != 0)
		code |= 0xC0u;
	ram->sprite[SPR_PAC].code = code;
	ram->death_counter = count;
	if (count == until)
		ram->pac_death_anim++;
}
