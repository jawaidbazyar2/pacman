* Tile and color RAM. X is the top-left cell for both block primitives.
* Preserve X, Y and direct page so callers can walk a row of icons.
ICON_TABLE	equ	$3B08
FRUIT_ROW	equ	$4004
MESSAGES	equ	$36A5
MSG_END	equ	$2F

draw_block
	sta	|$0000,x
	sta	|$0001,x
	sta	|$0020,x
	sta	|$0021,x
	rts

draw_icon
	sta	|$0000,x
	inc
	sta	|$0001,x
	inc
	sta	|$0020,x
	inc
	sta	|$0021,x
	rts

* $2BEA. Y indexes the first of the last seven icons. On board 256
* the visible count wraps to zero. The byte countdown intentionally
* draws 256 icons and then the seven blanks, reproducing the split screen.
draw_fruit_row
	VIDROW
	lda	game_mode
	cmp	#1
	beq	:done
	lda	level_number
	inc
	cmp	#20
	bcc	:limit
	lda	#19
:limit	ldy	#0
	cmp	#8
	bcc	:few
	sec
	sbc	#7
	asl
	rep	#$20
	and	#$00FF
	tay
	sep	#$20
	lda	#7
:few	sta	T0
	sta	T1
	ldx	#FRUIT_ROW
:icon	lda	|ICON_TABLE,y
	jsr	draw_icon
	lda	|ICON_TABLE+1,y
	jsr	:paint
	iny
	iny
	dec	T0
	bne	:icon
:pad	lda	T1
	cmp	#7
	bcs	:done
	lda	#TILE_BLANK
	jsr	draw_block
	lda	#0
	jsr	:paint
	inc	T1
	bra	:pad
:done	rts
:paint	sta	|COLOR_RAM,x
	sta	|COLOR_RAM+1,x
	sta	|COLOR_RAM+$20,x
	sta	|COLOR_RAM+$21,x
	inx
	inx
	rts

* $2C5E. A=message number, bit 7 erases. T2 is the signed stride,
* T4 the current tile address, T6 the starting color, T8 the length.
draw_message
	sta	T0
	asl
	rep	#$20
	and	#$00FF
	tax
	lda	|MESSAGES,x
	tay
	lda	|$0000,y
	ldx	#$FFE0
	bit	#$8000
	beq	:vertical
	ldx	#$FFFF
:vertical stx	T2
	and	#$03FF
	ora	#$4000
	sta	T4
	ora	#$0400
	sta	T6
	stz	T8
	iny
	iny
	sep	#$20
:text	lda	|$0000,y
	iny
	cmp	#MSG_END
	beq	:end
	bit	T0
	bpl	:keep
	lda	#TILE_BLANK
:keep	sta	(T4)
	VIDCELL	T4		; covers the later color pass too
	rep	#$20
	lda	T4
	clc
	adc	T2
	sta	T4
	inc	T8
	sep	#$20
	bra	:text
:end	bit	T0
	bpl	:palette
:skip	lda	|$0000,y
	iny
	cmp	#MSG_END
	bne	:skip
:palette ldx	T8
	beq	:done
	lda	|$0000,y
	sta	T1
:color	lda	T1
	bmi	:constant
	lda	|$0000,y
	iny
:constant sta	(T6)
	rep	#$20
	lda	T6
	clc
	adc	T2
	sta	T6
	sep	#$20
	dex
	bne	:color
:done	rts
