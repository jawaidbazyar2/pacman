* fields.s supplies the WorkRam base addresses checked by idiom/ram.c.
* These offsets within Coord, Player, Score and Voices follow idiom/ram.h.
WORK_RAM_BASE	equ	sprite
MAIN_TASK_LIST	equ	tasks
mid_tile_x	equ	mid_tile+1
fruit_pos_y	equ	fruit_pos
fruit_pos_x	equ	fruit_pos+1

player_difficulty	equ	player
fruit1_released	equ	player+2
fruit2_released	equ	player+3
dots_eaten	equ	player+4
pink_exit_counter	equ	player+5
blue_exit_counter	equ	player+6
orange_exit_counter	equ	player+7
died_this_level	equ	player+8
level_number	equ	player+9
lives_real	equ	player+10
lives_displayed	equ	player+11
pill_bitmap	equ	player+12
power_pill_data	equ	player+42

score_p1	equ	score
score_p2	equ	score+4
CH1_FREQ0	equ	voices
CH1_FREQ4	equ	voices+4
CH1_VOL	equ	voices+5
CH2_FREQ1	equ	voices+6
CH2_VOL	equ	voices+10
CH3_FREQ1	equ	voices+11
CH3_VOL	equ	voices+15
effect_SIZE	equ	16
wave_SIZE	equ	16
