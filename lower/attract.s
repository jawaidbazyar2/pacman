* $05BF. A=ghost. Draw each portrait column in cabinet write order.
draw_portrait
	pha
	asl
	inc
	sta	T0
	pla
	jsr	mul3
	rep	#$20
	and	#$00FF
	clc
	adc	#$4304
	tax
	sep	#$20
	lda	#$B1
	jsr	:column
	rep	#$20
	txa
	clc
	adc	#29
	tax
	sep	#$20
	lda	#$B0
:column	ldy	#3
:row	sta	|$0000,x
	VIDOFF	0
	pha
	lda	T0
	sta	|COLOR_RAM,x
	pla
	inc
	inc
	inx
	dey
	bne	:row
	rts

* A=text, X=delay. Advance to the following wait state.
show_line
	phx
	rep	#$20
	and	#$00FF
	tax
	sep	#$20
	lda	#TASK_TEXT
	jsr	queue_task
	plx
	txa
	ora	#$40
	ldx	#2
	ldy	#0
	jsr	queue_timed
	jmp	advance_attract_state

* $045F. Even states 2..24 group each portrait, description and name.
introduce
	cmp	#0
	bne	:ghost
	QT	TASK_CLEAR_SCREEN;1
	QT	TASK_MAZE_COLORS;0
	QT	TASK_PLACE_ACTORS;0
	QT	TASK_CLEAR_SPRITES;0
:header	lda	#$0C
	ldx	#10
	jmp	show_line
:ghost	sta	T8
	sec
	sbc	#2
	ldx	#0
:group	cmp	#6
	bcc	:part
	sbc	#6
	inx
	bra	:group
:part	cmp	#0
	bne	:line
	txa
	jsr	draw_portrait
	bra	:header
:line	phb
	phk
	plb
	cmp	#2
	beq	:desc
	lda	|nicknames,x
	bra	:got
:desc	lda	|descriptions,x
:got	plb
	clc
	adc	ghost_names_mode
	ldx	#5
	pha
	lda	T8
	cmp	#24
	bne	:usual
	ldx	#10
:usual	pla
	jmp	show_line
descriptions
	hex	14163335
nicknames
	hex	0D0F2F31

* $0506. Invisible walls confine both title and intermission movement.
chase_lane
	ldx	#MAZE_TOP
:col	lda	#$FC
	sta	|$0011,x
	sta	|$0013,x
	VIDOFF	$11
	VIDOFF	$13
	rep	#$20
	txa
	clc
	adc	#32
	tax
	sep	#$20
	cpx	#MAZE_END
	bcc	:col
	rts

set_chase
	lda	#$13
	ldx	#10
	jsr	show_line
	jsr	prepare_players
	QT	TASK_CLEAR_ACTORS;0
	QT	TASK_HOUSE_TIMER;1
	QT	TASK_DIFFICULTY;20
	QT	TASK_PLACE_ACTORS;1
	lda	#1
	sta	lives_real
	stz	two_players
	stz	lives_displayed
	lda	#ENERGIZER
	sta	$4332
	VIDCELL	#$4332
	jmp	chase_lane

reverse_pac
	lda	reverse+4
	beq	:done
	stz	reverse+4
	lda	dir+4
	eor	#2
	sta	pac_wanted_dir
	jsr	dir_step
	stx	next_step+8
:done	rts

* $051C. Release in procession. The first ghost follows Pac-Man.
* The others follow red. The fourth set of points ends the chase.
attract_chase
	cmp	#PACMAN_CHASE
	bcs	:points
	sec
	sbc	#30
	rep	#$20
	and	#$00FF
	tax
	sep	#$20
	phb
	phk
	plb
	lda	|release_column,x
	plb
	cpx	#0
	bne	:red
	cmp	tile+9
	bra	:test
:red	cmp	tile+1
:test	bne	:move
	lda	#HOUSE_OUT
	sta	substate,x
	jmp	advance_attract_state
:points	lda	ghosts_killed_count
	clc
	adc	killed_ghost_anim
	cmp	#6
	bne	:move
	jmp	advance_attract_state
:move	jsr	play_pass
	jsr	play_pass
	jsr	ghost_anim_tick
	jsr	flash_power_pills
	jsr	color_eyes
	jsr	reverse_pac
	lda	#0
:flip	pha
	jsr	check_reversal
	pla
	inc
	cmp	#4
	bcc	:flip
	rts
release_column
	hex	21202224
* $0413. Odd states before the chase wait for their timer.
attract_step
	lda	attract_state
	cmp	#30
	bcs	:moving
	bit	#1
	bne	:wait
	cmp	#26
	bcs	:legend
	jmp	introduce
:legend	bne	:setup
	QT	TASK_TEXT;$11
	lda	#$12
	ldx	#10
	jmp	show_line
:setup	jmp	set_chase
:moving	cmp	#35
	bcs	:demo
	jmp	attract_chase
:demo	jmp	level_step
:wait	rts
