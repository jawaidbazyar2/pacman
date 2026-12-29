* Pac-Man intermission sprite overrides.
SPR_FRUIT_CODE	equ	sprite+12
SPR_FRUIT_COLOR	equ	sprite+13

* hide_pac_at_edge: at tile column $3D Pac-Man goes black.
hide_pac_at_edge
	lda	tile+9
	cmp	#$3D
	bne	:r
	stz	sprite+11
:r	rts

* cutscene2_sprites ($162D): the torn sheet.
cutscene2_sprites
	lda	cutscene2_state
	bne	:go
	rts
:go	jsr	hide_pac_at_edge
	lda	cutscene2_state
	cmp	#$0A
	bcs	:c
	rts
:c	cmp	#$0C
	lda	#$32
	bcc	:s
	lda	#$33
:s	sta	sprite+2
	lda	#$1D
	sta	sprite+3
	rts

* cutscene1_positions ($039D): the big Pac-Man's four quarters around
* Pac-Man's position. T1 x.
cutscene1_positions
	lda	cutscene1_state
	cmp	#5
	bcs	:go
	rts
:go	lda	pos+9
	clc
	adc	#8
	sta	T1
	lda	pos+8
	sta	pos+6
	sta	fruit_pos
	sec
	sbc	#$10
	sta	pos+2
	sta	pos+4
	lda	T1
	sta	pos+3
	sta	pos+7
	sec
	sbc	#$10
	sta	pos+5
	sta	fruit_pos_x
	rts

* cutscene3_sprites ($1652).
cutscene3_sprites
	lda	cutscene3_state
	bne	:go
	rts
:go	jsr	hide_pac_at_edge
	lda	ghost_anim_phase
	clc
	adc	#8
	sta	sprite+2
	lda	cutscene3_state
	cmp	#3
	bcs	:c
	rts
:c	lda	pos+1
	and	#$08
	lsr
	lsr
	lsr
	clc
	adc	#$0A
	sta	SPR_FRUIT_CODE
	inc
	inc
	sta	sprite+2
	lda	#$1E
	sta	SPR_FRUIT_COLOR
	rts

* cutscene1_sprites ($15E6): the four quarters replace the normal sprite.
cutscene1_sprites
	lda	cutscene1_state
	cmp	#5
	bcs	:go
	rts
:go	lda	pos+9
	and	#$0F
	cmp	#$0C
	bcs	:t18
	cmp	#8
	bcs	:t14
	cmp	#4
	bcs	:t10
:t14	lda	#$14
	bra	:t
:t18	lda	#$18
	bra	:t
:t10	lda	#$10
:t	sta	sprite+4
	inc
	sta	sprite+6
	inc
	sta	sprite+8
	inc
	sta	SPR_FRUIT_CODE
	lda	#$3F
	sta	sprite+10
	lda	#$16
	sta	sprite+5
	sta	sprite+7
	sta	sprite+9
	sta	SPR_FRUIT_COLOR
	rts

* The intermissions use the normal movement routines. A full tick
* advances each actor twice, then advances the ghost animation once.
run_pac
	jsr	move_pac
	jmp	move_pac

cutscene_chase
	cmp	#0
	beq	:red
	jsr	run_pac
:red	lda	#0
	jsr	move_ghost
	lda	#0
	jsr	move_ghost
	jmp	ghost_anim_tick

release_blinky
	lda	#1
	sta	substate
	sta	cruise_elroy_2
	rts

end_chase
	lda	#$45
	ldx	#0
	ldy	#0
	jsr	queue_timed
	jmp	advance_level_state

* $2108. First chase, turnaround, then the four-sprite Pac-Man.
giant_pac
	lda	cutscene1_state
	cmp	#7
	bcs	:advance
	asl
	rep	#$20
	and	#$00FF
	tax
	sep	#$20
	jmp	(:tab,x)
:tab	da	:start,:edge,:turn,:wait,:red,:giant,:finish
:start	lda	tile+9
	cmp	#$21
	bne	:both
	jsr	release_blinky
	jsr	chase_lane
:advance jmp	advance_cutscene1
:edge	lda	tile+9
	cmp	#$1E
	beq	:advance
:both	lda	#1
	jmp	cutscene_chase
:turn	lda	tile+1
	cmp	#$1E
	bne	:alone
	jsr	frighten_ghosts
	stz	EFFECT2
	stz	EFFECT3
	jsr	reverse_pac
	ldx	next_step+8
	stx	step+8
	lda	pac_wanted_dir
	sta	dir+4
	lda	#$45
	ldx	#7
	ldy	#0
	jsr	queue_timed
	bra	:advance
:red	lda	tile+1
	cmp	#$2F
	beq	:advance
:alone	lda	#0
	jmp	cutscene_chase
:giant	lda	tile+1
	cmp	#$3D
	bne	:both
	bra	:advance
:finish	jsr	run_pac
	lda	tile+9
	cmp	#$3D
	bne	:wait
	stz	cutscene1_state
	jmp	end_chase
:wait	rts

* $21C2. The nail expands from a pair of tiles to a 2x2 block.
nail
	VIDCELL	#$41D2
	VIDCELL	#$41D3
	VIDCELL	#$41F2
	VIDCELL	#$41F3
	cmp	#$60
	bne	:write
	lda	#1
	ldx	#$45D2
	jsr	draw_block
	jsr	chase_lane
	lda	#$60
:write	sta	$41D2
	inc
	sta	$41D3
	cmp	#$65
	bcc	:done
	cmp	#$6D
	beq	:blank
	inc
	sta	$41F2
	inc
	sta	$41F3
	rts
:blank	lda	#TILE_BLANK
	sta	$41F2
	sta	$41F3
:done	rts

* $219E. Blinky snags his sheet. During the stretch he moves once
* per tick. States 1, 8, 10 and 12 wait for a timed task.
torn_sheet
	lda	cutscene2_state
	cmp	#14
	bcs	:wait
	asl
	rep	#$20
	and	#$00FF
	tax
	sep	#$20
	jmp	(:tab,x)
:tab	da	:start,:wait,:release,:catch,:s4,:s5,:s6,:s7
	da	:wait,:rip,:wait,:look,:wait,:finish
:wait	rts
:start	lda	#$60
	jsr	nail
	lda	#$43
:delay	ldx	#8
	ldy	#0
	jsr	queue_timed
:advance jmp	advance_cutscene2
:release lda	tile+9
	cmp	#$2C
	bne	:both
	jsr	release_blinky
	bra	:advance
:catch	lda	pos+1
	cmp	#$77
	beq	:slow
	cmp	#$78
	bne	:both
:slow	ldx	#$2084
	stx	elroy2_speed
	stx	elroy2_speed+2
	bra	:advance
:both	lda	#1
	jmp	cutscene_chase
:s4	lda	pos+1
	cmp	#$78
	bne	:move
	lda	#$62
	bra	:stretch
:s5	lda	pos+1
	cmp	#$7B
	bne	:move
	lda	#$64
	bra	:stretch
:s6	lda	pos+1
	cmp	#$7E
	bne	:move
	lda	#$68
:stretch jsr	nail
	bra	:advance
:s7	lda	pos+1
	cmp	#$80
	bne	:move
	lda	#$4F
	bra	:delay
:move	jsr	run_pac
	lda	#0
	jsr	move_ghost
	jmp	ghost_anim_tick
:rip	inc	pos+1
	inc	pos+1
	lda	#$6C
	jsr	nail
	lda	#$4A
	jmp	:delay
:look	lda	#$54
	jmp	:delay
:finish	stz	cutscene2_state
	lda	#34
	sta	level_state
	rts

* $2297. The fruit slot carries the back half of Blinky's costume.
bare_ghost
	lda	cutscene3_state
	beq	:start
	cmp	#1
	beq	:edge
	cmp	#2
	beq	:wait
	cmp	#3
	beq	:mid
	cmp	#4
	beq	:end
	cmp	#5
	bne	:advance
	stz	cutscene3_state
	jmp	end_chase
:start	lda	tile+9
	cmp	#$25
	bne	:move
	jsr	release_blinky
	jsr	chase_lane
:advance jmp	advance_cutscene3
:edge	lda	pos+1
	cmp	#$FE
	bcc	:move
	inc	pos+1
	inc	pos+1
	lda	#1
	sta	reverse
	lda	#0
	jsr	check_reversal
	lda	#$4A
	ldx	#9
	ldy	#0
	jsr	queue_timed
	bra	:advance
:mid	lda	#$2D
	bra	:test
:end	lda	#$1E
:test	cmp	tile+1
	beq	:advance
	lda	pos
	sta	fruit_pos
	lda	pos+1
	sec
	sbc	#8
	sta	fruit_pos_x
:move	lda	#1
	jmp	cutscene_chase
:wait	rts

intermission_step
	cmp	#1
	bne	:second
	jmp	giant_pac
:second	cmp	#2
	bne	:third
	jmp	torn_sheet
:third	cmp	#3
	bne	:done
	jmp	bare_ghost
:done	rts
