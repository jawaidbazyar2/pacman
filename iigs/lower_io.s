*
* lower_io.s: the IIgs io.s for lower.bin (make iigs-lower puts it in
* place of lower/io.s). Same labels and contract: the value in A with N
* and Z set from it, X and Y kept.
*
* The game bank is plain RAM, so $5000 holds the last latch write, not
* IN0. The host fills the port bytes in the host block each frame from
* live controls; under replay (lower-iigs-check) every IN0/IN1 read takes
* the next byte of the session's logged reads instead.
*

HB_IN0	equ	$F010
HB_IN1	equ	$F011
HB_DSW1	equ	$F012
HB_REPLAY	equ	$F013	; nonzero: read the replay stream
HB_IN0_N	equ	$F014	; live read_in0 count this frame; the host clears it
IO_PTR	equ	$70	; dp, 24-bit: the next logged read

read_in0
	lda	HB_REPLAY
	bne	io_take
	inc	HB_IN0_N		; host uses the count; replay must not touch it
	lda	HB_IN0
	rts

read_in1
	lda	HB_REPLAY
	bne	io_take
	lda	HB_IN1
	rts

io_take
	lda	[IO_PTR]
	php
	rep	#$20
	inc	IO_PTR
	bne	:same
	inc	IO_PTR+2
:same	sep	#$20
	plp
	rts

read_dsw1
	lda	HB_DSW1
	rts

* latch[0], the interrupt enable: the last write to $5000, bit 0.
read_latch0
	lda	|$5000
	and	#1
	rts

* Record individual video writes in the game bank, as in the Ms. Pac-Man
* host. Large changes and log overflow request a scan of both planes.
* The CPU-only build defines these macros as empty in lower/io.s.
VID_FULL	equ	$F200	; bit 0 general change, bit 1 maze_colors
VID_N	equ	$F202	; byte count, up to 256
VID_LOG	equ	$F204

VIDFULL	MAC
	php
	pha
	lda	#1
	sta	VID_FULL
	pla
	plp
	<<<

VIDMAZE	MAC
	php
	pha
	lda	#2
	tsb	VID_FULL
	pla
	plp
	<<<

VIDCELL	MAC
	php
	phx
	ldx	]1
	jsr	vid_log
	plx
	plp
	<<<

* Log the cell at X + the given displacement.
VIDOFF	MAC
	php
	pha
	phx
	rep	#$20
	txa
	clc
	adc	#]1
	tax
	sep	#$20
	jsr	vid_log
	plx
	pla
	plp
	<<<

* The fruit display is outside the maze except for the split screen.
VIDROW	MAC
	jsr	vid_row
	<<<

vid_row
	php
	pha
	lda	level_number
	cmp	#$FF
	bne	:out
	lda	#1
	sta	VID_FULL
:out	pla
	plp
	rts

vid_log
	cpx	#$4040			; credits and lives use the side panels
	bcc	:skip
	pha
	lda	VID_FULL
	beq	:append
* A further change after maze_colors requires a general comparison.
	lda	#1
	sta	VID_FULL
	pla
	rts
:append
	phy
	ldy	VID_N
	cpy	#256
	bcs	:full
	rep	#$20
	txa
	sta	VID_LOG,y
	iny
	iny
	sty	VID_N
	sep	#$20
	bra	:done
:full	lda	#1
	sta	VID_FULL
:done	ply
:out	pla
:skip
	rts
