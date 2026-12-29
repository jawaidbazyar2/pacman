/* Map checked offsets to field names in replay diagnostics. */
#include "ram.h"

#define RAM_FIELDS(X) \
	X(sprite, 0x4C00) \
	X(sprite_pos, 0x4C10) \
	X(sprite_out, 0x4C20) \
	X(sprite_pos_out, 0x4C30) \
	X(reserved_display, 0x4C40) \
	X(task_tail, 0x4C80) \
	X(task_head, 0x4C82) \
	X(sound_counter, 0x4C84) \
	X(countdown, 0x4C85) \
	X(clock, 0x4C86) \
	X(clock_limit_changes, 0x4C8A) \
	X(random_x5, 0x4C8B) \
	X(random_x13, 0x4C8C) \
	X(gap_4c8d, 0x4C8D) \
	X(timers, 0x4C90) \
	X(tasks, 0x4CC0) \
	X(pos, 0x4D00) \
	X(mid_tile, 0x4D0A) \
	X(step, 0x4D14) \
	X(next_step, 0x4D1E) \
	X(prev_dir, 0x4D28) \
	X(dir, 0x4D2C) \
	X(tile, 0x4D31) \
	X(path_best_dir, 0x4D3B) \
	X(pac_wanted_dir, 0x4D3C) \
	X(path_opposite_dir, 0x4D3D) \
	X(path_from, 0x4D3E) \
	X(path_target, 0x4D40) \
	X(path_try, 0x4D42) \
	X(path_min_dist, 0x4D44) \
	X(pac_speed, 0x4D46) \
	X(elroy2_speed, 0x4D4E) \
	X(elroy1_speed, 0x4D52) \
	X(ghost_speed, 0x4D56) \
	X(ghost_orient_table, 0x4D86) \
	X(ghost_home_move_counter, 0x4D94) \
	X(ghost_leave_home_units, 0x4D95) \
	X(ghost_leave_home_idle, 0x4D97) \
	X(tunnel_slow, 0x4D99) \
	X(pac_move_delay, 0x4D9D) \
	X(pills_since_pac_move, 0x4D9E) \
	X(pills_after_death, 0x4D9F) \
	X(substate, 0x4DA0) \
	X(ghosts_killed_pending, 0x4DA4) \
	X(pac_death_anim, 0x4DA5) \
	X(power_pill_active, 0x4DA6) \
	X(frightened, 0x4DA7) \
	X(kill_ghost_state, 0x4DAB) \
	X(ghost_state, 0x4DAC) \
	X(difficulty_spare, 0x4DB0) \
	X(reverse, 0x4DB1) \
	X(cruise_elroy_1, 0x4DB6) \
	X(cruise_elroy_2, 0x4DB7) \
	X(exit_limit, 0x4DB8) \
	X(elroy1_pill_threshold, 0x4DBB) \
	X(elroy2_pill_threshold, 0x4DBC) \
	X(frightened_time, 0x4DBD) \
	X(pac_entering_tunnel, 0x4DBF) \
	X(ghost_anim_phase, 0x4DC0) \
	X(ghost_orient_index, 0x4DC1) \
	X(ghost_orient_counter, 0x4DC2) \
	X(frame_div8_counter, 0x4DC4) \
	X(death_counter, 0x4DC5) \
	X(path_try_dir, 0x4DC7) \
	X(frightened_flash_counter, 0x4DC8) \
	X(rng_rom_ptr, 0x4DC9) \
	X(frightened_timer, 0x4DCB) \
	X(gap_4dcd, 0x4DCD) \
	X(coin_blink_counter, 0x4DCE) \
	X(power_pill_flash_counter, 0x4DCF) \
	X(ghosts_killed_count, 0x4DD0) \
	X(killed_ghost_anim, 0x4DD1) \
	X(fruit_pos, 0x4DD2) \
	X(fruit_points, 0x4DD4) \
	X(gap_4dd5, 0x4DD5) \
	X(start_button_wait, 0x4DD6) \
	X(gap_4dd7, 0x4DD7) \
	X(game_mode, 0x4E00) \
	X(power_on_state, 0x4E01) \
	X(attract_state, 0x4E02) \
	X(start_state, 0x4E03) \
	X(level_state, 0x4E04) \
	X(gap_4e05, 0x4E05) \
	X(cutscene1_state, 0x4E06) \
	X(cutscene2_state, 0x4E07) \
	X(cutscene3_state, 0x4E08) \
	X(player_number, 0x4E09) \
	X(player, 0x4E0A) \
	X(waiting, 0x4E38) \
	X(in_service_hist, 0x4E66) \
	X(in_coin2_hist, 0x4E67) \
	X(in_coin1_hist, 0x4E68) \
	X(coin_counter, 0x4E69) \
	X(coin_counter_timeout, 0x4E6A) \
	X(dip_coins_per_credit, 0x4E6B) \
	X(coins_inserted, 0x4E6C) \
	X(dip_credits_per_coin, 0x4E6D) \
	X(credits, 0x4E6E) \
	X(dip_lives, 0x4E6F) \
	X(two_players, 0x4E70) \
	X(dip_bonus_life, 0x4E71) \
	X(dip_cocktail, 0x4E72) \
	X(dip_difficulty_ptr, 0x4E73) \
	X(ghost_names_mode, 0x4E75) \
	X(gap_4e76, 0x4E76) \
	X(score, 0x4E80) \
	X(high_score, 0x4E88) \
	X(gap_4e8b, 0x4E8B) \
	X(voices, 0x4E8C) \
	X(effect, 0x4E9C) \
	X(wave, 0x4ECC) \
	X(reserved, 0x4EFC) \
	X(gap_4fc0, 0x4FC0)

#define CHECK(field, address) _Static_assert(RAM_ADDR(field) == address, #field);
RAM_FIELDS(CHECK)
#undef CHECK

/* Fields are sorted in address order, including gaps. */
const char *work_ram_name(uint16_t addr)
{
	static const struct {
		uint16_t start;
		const char *name;
	} fields[] = {
#define LABEL(field, address) {address, #field},
		RAM_FIELDS(LABEL)
#undef LABEL
	};
	for (size_t i = sizeof fields / sizeof fields[0]; i > 0; --i)
		if (addr >= fields[i-1].start)
			return fields[i-1].name;
	return "work";
}
