* The one Pac-Man maze, reflected about the center line.
MAZE_TOP	equ	$4040
MAZE_END	equ	$43C0
PILL	equ	$10
PILL_BITS	equ	30
MAZE_LAYOUT	equ	$3435
PILL_DELTAS	equ	$35B5

LEVEL_PLAYING	equ	3
DIR_RIGHT	equ	0
DIR_DOWN	equ	1
DIR_LEFT	equ	2
DIR_UP	equ	3

* $0C0D. Flash either the four board energizers or the two on the card.
flash_power_pills
	inc	power_pill_flash_counter
	lda	power_pill_flash_counter
	cmp	#10
	bne	:done
	stz	power_pill_flash_counter
	lda	level_state
	cmp	#LEVEL_PLAYING
	bne	:card
	lda	$4464
	jsr	:toggle
	sta	$4464
	VIDCELL	#$4464
	sta	$4478
	VIDCELL	#$4478
	sta	$4784
	VIDCELL	#$4784
	sta	$4798
	VIDCELL	#$4798
	rts
:card	lda	$4732
	jsr	:toggle
	sta	$4732
	VIDCELL	#$4732
	sta	$4678
	VIDCELL	#$4678
:done	rts
:toggle	cmp	#$10
	beq	:dark
	lda	#$10
	rts
:dark	lda	#0
	rts

* pill_bitmap_task ($2487), task $15: record which pills are on screen.
* T8 delta pointer, T10 cell, T13 bits, T14 bit count.
pill_bitmap_task
	ldx	#PILL_DELTAS
	stx	T8
	ldx	#$4000
	stx	T10
	ldy	#0
:byte	stz	T13
	lda	#8
	sta	T14
:bit	jsr	next_pill_cell
	lda	|$0000,x
	cmp	#PILL
	clc
	bne	:sh
	sec
:sh	rol	T13
	dec	T14
	bne	:bit
	lda	T13
	sta	pill_bitmap,y
	iny
	cpy	#PILL_BITS
	bcc	:byte
	lda	$4064
	sta	power_pill_data+0
	lda	$4078
	sta	power_pill_data+1
	lda	$4384
	sta	power_pill_data+2
	lda	$4398
	sta	power_pill_data+3
	rts

* Step T10 by the next delta byte at T8 -> X.
next_pill_cell
	ldx	T8
	lda	|$0000,x
	inx
	stx	T8
	rep	#$20
	and	#$00FF
	clc
	adc	T10
	sta	T10
	tax
	sep	#$20
	rts

* reset_pills ($24C9), task $12: every pill present.
reset_pills
	lda	#$FF
	ldx	#pill_bitmap
	ldy	#PILL_BITS
	jsr	fillb
	lda	#$14
	ldx	#power_pill_data
	ldy	#4
	jmp	fillb

* draw_pills ($2448), task $03: the pills the bitmap says are present.
draw_pills
	VIDFULL
	ldx	#PILL_DELTAS
	stx	T8
	ldx	#$4000
	stx	T10
	ldy	#0
:byte	lda	pill_bitmap,y
	sta	T13
	lda	#8
	sta	T14
:bit	jsr	next_pill_cell
	asl	T13
	bcc	:no
	lda	#PILL
	sta	|$0000,x
:no	dec	T14
	bne	:bit
	iny
	cpy	#PILL_BITS
	bcc	:byte
	lda	power_pill_data+0
	sta	$4064
	lda	power_pill_data+1
	sta	$4078
	lda	power_pill_data+2
	sta	$4384
	lda	power_pill_data+3
	sta	$4398
	rts

* erase_pills ($2A35), task $13: blank every pill and power pill.
erase_pills
	VIDFULL
	ldx	#MAZE_TOP
:loop	lda	|$0000,x
	cmp	#$10
	beq	:blank
	cmp	#$12
	beq	:blank
	cmp	#$14
	bne	:next
:blank	lda	#TILE_BLANK
	sta	|$0000,x
:next	inx
	cpx	#MAZE_END
	bne	:loop
	rts

* clear_colors ($240D), task $06.
clear_colors
	VIDFULL
	lda	#0
	ldx	#$4400
	ldy	#$0400
	jmp	fillb

* clear_screen(which in A) ($23ED), task $00: 1 blanks only the maze.
clear_screen
	VIDFULL
	cmp	#1
	bne	:all
	lda	#TILE_BLANK
	ldx	#MAZE_TOP
	ldy	#MAZE_END-MAZE_TOP
	jmp	fillb
:all	lda	#TILE_BLANK
	ldx	#$4000
	ldy	#$0400
	jmp	fillb

* draw_maze ($2419), task $02: the layout is (skip, tile) runs for the
* left half; each tile is mirrored onto the right half with bit 0
* flipped. Y walks the layout. T8 cell, T10 tile.
draw_maze
	VIDFULL
	ldy	#MAZE_LAYOUT
	ldx	#$4000
	stx	T8
:loop	lda	|$0000,y
	beq	:done
	bmi	:tile
	rep	#$20
	and	#$00FF
	dec
	clc
	adc	T8
	sta	T8
	sep	#$20
	iny
	lda	|$0000,y
:tile	sta	T10
	rep	#$20
	inc	T8
	ldx	T8
	sep	#$20
	sta	|$0000,x
	rep	#$20
	lda	T8
	and	#$001F
	asl
	clc
	adc	#$83E0
	sec
	sbc	T8
	tax
	sep	#$20
	lda	T10
	eor	#1
	sta	|$0000,x
	iny
	bra	:loop
:done	rts

* $24D7. Color is also a movement attribute. Two strips beside the
* house inhibit turns, and both tunnel mouths slow ghosts.
maze_colors
	VIDMAZE
	pha
	cmp	#2
	bne	:normal
	lda	#$1F
	bra	:maze
:normal	lda	#$10
:maze	ldx	#$4440
	ldy	#MAZE_END-MAZE_TOP
	jsr	fillb
	lda	#$0F
	ldy	#$40
	jsr	fillb
	pla
	cmp	#1
	bne	:done
	ldx	#$45AC
:strip	lda	#$1A
	sta	|$0000,x
	sta	|$000C,x
	jsr	:next
	cpx	#$466C
	bcc	:strip
	ldx	#$444E
	jsr	:tunnel
	ldx	#$472E
	jsr	:tunnel
	lda	#$18
	sta	$45ED
	sta	$460D
:done	rts
:tunnel	ldy	#5
:loop	lda	#$1B
	sta	|$0000,x
	sta	|$0001,x
	sta	|$0002,x
	jsr	:next
	dey
	bne	:loop
	rts
:next	rep	#$20
	txa
	clc
	adc	#32
	tax
	sep	#$20
	rts

set_coord
	sta	|$0000,x
	tya
	sta	|$0001,x
	rts

* demo_mode ($2698), task $07.
demo_mode
	lda	#1
	sta	game_mode
	stz	power_on_state
	rts

* clear_actors ($26A2), task $11: zero $4D00-$4DFF.
clear_actors
	lda	#0
	ldx	#pos
	ldy	#$0100
	jmp	fillb

* house_timer(param in A) ($268B), task $05.
house_timer
	cmp	#1
	beq	:t
	lda	#1
	sta	substate
:t	lda	#$55
	sta	ghost_home_move_counter
	rts

* place_actors(intro in A) ($253D), task $04: 0 is the start of play,
* anything else lines everyone up for the attract introduction. A Coord
* word is y low, x high.
place_actors
	sta	T12
	rep	#$20
	lda	#$0120		; code $20, color 1
	sta	sprite+2
	lda	#$0320
	sta	sprite+4
	lda	#$0520
	sta	sprite+6
	lda	#$0720
	sta	sprite+8
	lda	#$092C
	sta	sprite+10
	lda	#$003F
	sta	sprite+12
	sep	#$20
	lda	#DIR_LEFT
	sta	pac_wanted_dir
	lda	T12
	beq	:play
	rep	#$20
	ldx	#0
:g	lda	#$0094
	sta	pos,x
	lda	#$1E32
	sta	mid_tile,x
	sta	tile,x
	inx
	inx
	cpx	#8
	bcc	:g
	lda	#$0100
	ldx	#0
:s	sta	step,x
	sta	next_step,x
	inx
	inx
	cpx	#10
	bcc	:s
	lda	#DIR_LEFT*$0101
	sta	prev_dir
	sta	prev_dir+2
	sta	dir
	sta	dir+2
	sep	#$20
	sta	dir+4
	rep	#$20
	lda	#$0894
	sta	pos+8
	lda	#$1F32
	sta	mid_tile+8
	sta	tile+8
	sep	#$20
	rts
:play	rep	#$20
	lda	#$8064
	sta	pos
	lda	#$807C
	sta	pos+2
	lda	#$907C
	sta	pos+4
	lda	#$707C
	sta	pos+6
	lda	#$80C4
	sta	pos+8
	lda	#$2E2C
	sta	mid_tile
	sta	tile
	lda	#$2E2F
	sta	mid_tile+2
	sta	tile+2
	lda	#$302F
	sta	mid_tile+4
	sta	tile+4
	lda	#$2C2F
	sta	mid_tile+6
	sta	tile+6
	lda	#$2E38
	sta	mid_tile+8
	sta	tile+8
	lda	#$0100
	sta	step
	sta	next_step
	sta	step+8
	sta	next_step+8
	lda	#$0001
	sta	step+2
	sta	next_step+2
	lda	#$00FF
	sta	step+4
	sta	next_step+4
	sta	step+6
	sta	next_step+6
	lda	#DIR_DOWN*$100+DIR_LEFT
	sta	prev_dir
	sta	dir
	lda	#DIR_UP*$0101
	sta	prev_dir+2
	sta	dir+2
	stz	fruit_pos
	sep	#$20
	lda	#DIR_LEFT
	sta	dir+4
	rts
