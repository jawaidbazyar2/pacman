* Reset the writable parts of the cabinet, including both hardware
* sprite tables, and request a reset of the audio device's phase.
game_reset
	lda	#0
	ldx	#$4000
	ldy	#$0800
	jsr	fillb
	ldx	#WORK_RAM_BASE
	ldy	#$0400
	jsr	fillb
	ldx	#$5000
	ldy	#8
	jsr	iofill
	ldx	#$5040
	ldy	#$30
	jsr	iofill
	stz	WATCHDOG
	stz	HB_RESTART
	stz	HB_STARTED
	stz	HB_DEVICE_RESET
	rts

* $234B. Blank the display and start with an empty task ring.
game_start
	jsr	game_reset
	lda	#0
	jsr	clear_screen
	ldx	#MAIN_TASK_LIST
	stx	task_tail
	stx	task_head
	lda	#$FF
	ldy	#64
	jsr	fillb
	lda	#1
	sta	|$5000
	sta	HB_STARTED
	rts

* $238D. Dispatch one foreground task. take_task returns the packed
* task in X. Load A with the parameter before dispatching in bank 2.
run_next_task
	jsr	take_task
	cmp	#0
	beq	:empty
	stx	T0
	lda	T0
	cmp	#32
	bcs	:invalid
	asl
	rep	#$20
	and	#$00FF
	tax
	sep	#$20
	lda	T1
	jsr	(:tab,x)
	lda	#1
:empty	rts
:invalid rep	#$20
	and	#$00FF
	tax
	sep	#$20
	lda	#FAIL_BAD_TASK
	wdm	#$02
	lda	#0
	rts

* $23A8. All 32 slots, including the bitmap and state-advance tasks.
:tab	da	clear_screen,maze_colors,draw_maze,draw_pills
	da	place_actors,house_timer,clear_colors,demo_mode
	da	aim_red,aim_pink,aim_blue,aim_orange
	da	flee_red,flee_pink,flee_blue,flee_orange
	da	load_difficulty,clear_actors,reset_pills,erase_pills
	da	read_dip_switches,pill_bitmap_task,advance_level_state,demo_steer
	da	draw_scores,add_score,draw_lives_row,draw_fruit_row
	da	draw_message,show_credits,clear_actor_positions,draw_bonus_digits

* One host call per frame. Everything from the interrupt through the
* final foreground task stays on the 65816.
game_tick
	lda	HB_STARTED
	bne	:live
	jmp	game_start
:live	jsr	read_latch0
	beq	:resume
	jsr	vblank
:resume	lda	HB_RESTART
	beq	:task
	jmp	game_start
:task	jsr	run_next_task
	cmp	#0
	bne	:task
	rts
