* Side HUD using the precolored Pac-Man font and compiled life icon.
	mx	%00
* Tile-code strings, $FF-terminated. Arcade writes "1UP" backwards (#50/#55/#31
* at descending VRAM addresses); upright we draw left→right.
HudStrBlank
	db	$40,$40,$40,$FF
HudStr1UP
	db	$31,$55,$50,$FF		; "1UP"
HudStr2UP
	db	$32,$55,$50,$FF		; "2UP"
HudStrHighScore
	db	$48,$49,$47,$48,$40	; "HIGH "
	db	$53,$43,$4F,$52,$45	; "SCORE"
	db	$FF
* The arcade's nine-cell credit band ($403B down to $4033): CREDIT, a
* space, then the two digits; or FREE PLAY across all nine.
HudStrCredit
	db	$43,$52,$45,$44,$49,$54,$40,$FF	; "CREDIT "
HudStrFreePlay
	db	$46,$52,$45,$45,$40		; "FREE "
	db	$50,$4C,$41,$59,$FF		; "PLAY"
HudStrPaused
	db	$50,$41,$55,$53,$45,$44		; "PAUSED"
HudStrPausedEnd	db	$FF

DrawHudChrome
* The player labels are driven by the game on each tick.
	php
	rep	#$30
	lda	#HUD_HS_LABEL_X
	sta	<R_X
	lda	#HUD_HS_LABEL_Y
	sta	<R_Y
	ldx	#HudStrHighScore
	jsr	DrawHudString
	jsr	DrawCredits
	plp
	rts

DrawCredits
* CREDITS (BCD, $FF free play) as the arcade's show_credits ($2BA1) draws
* it. All nine cells are painted opaque each time, so switching between
* the two forms or dropping from 10 to 9 leaves nothing behind.
	php
	rep	#$30
	lda	#HUD_CREDIT_X
	sta	<R_X
	lda	#HUD_CREDIT_Y
	sta	<R_Y
	lda	>CREDITS
	and	#$00FF
	cmp	#$00FF
	bne	:count
	ldx	#HudStrFreePlay
	jsr	DrawHudString
	plp
	rts
:count	ldx	#HudStrCredit
	jsr	DrawHudString
	lda	>CREDITS
	and	#$00F0
	beq	:space
	lsr
	lsr
	lsr
	lsr
	clc
	adc	#TEXT_DIGIT0
	bra	:tens
:space	lda	#TILE_EMPTY
:tens	sta	<R_TILE
	jsr	BlitTileAbs
	lda	<R_X
	clc
	adc	#HUD_GLYPH_W
	sta	<R_X
	lda	>CREDITS
	and	#$000F
	clc
	adc	#TEXT_DIGIT0
	sta	<R_TILE
	jsr	BlitTileAbs
	plp
	rts

* Draw only on Esc transitions. The paused loop skips the regular HUD pass.
UpdatePauseLabel
	php
	rep	#$30
	lda	#HUD_CREDIT_X
	sta	<R_X
	lda	#HUD_PAUSED_Y
	sta	<R_Y
	lda	>DEMO_FREEZE
	and	#$00FF
	beq	:clear
	ldx	#HudStrPaused
	jsr	DrawHudString
	bra	:done
:clear	lda	#HudStrPausedEnd-HudStrPaused
	jsr	ClearHudGlyphs
:done	plp
	rts

DrawHudString
* X = code-bank offset of a $FF-terminated tile-code string; R_X/R_Y = origin.
* Reads via DB=PHK so static ($02) and GS/OS (relocated code) both work.
* Advances R_X one glyph per character.
	php
	rep	#$30
	stx	<R_SAVE
	phb
	phk
	plb
]ch	ldx	<R_SAVE
	lda	|$0000,x
	and	#$00FF
	cmp	#$00FF
	beq	:done
	sta	<R_TILE
	jsr	BlitTileAbs
	lda	<R_X
	clc
	adc	#HUD_GLYPH_W
	sta	<R_X
	lda	<R_SAVE
	inc
	sta	<R_SAVE
	bra	]ch
:done	plb
	plp
	rts

DrawScore
	php
	rep	#$30
	lda	#HUD_SCORE_X
	sta	<R_X
	lda	#HUD_SCORE_Y
	sta	<R_Y
	ldx	#0			; SCORE_LO + 0..2
	jsr	DrawScoreBCD
	plp
	rts

DrawScore2
	php
	rep	#$30
	lda	#HUD_SCORE2_X
	sta	<R_X
	lda	#HUD_SCORE2_Y
	sta	<R_Y
	ldx	#SCORE2_OFF		; SCORE_LO + 9..11 == SCORE2_LO..HI
	jsr	DrawScoreBCD
	plp
	rts

* Mirror the blinking arcade labels so it is clear whose turn it is.
* Like the side scores, 2UP is visible only in a two-player game.
UpdatePlayerLabels
	php
	sep	#$20
	rep	#$10
	lda	>G_MODE
	cmp	#MODE_PLAY
	bne	:show1
	lda	>G_LABEL1
	cmp	#TILE_EMPTY
	beq	:one
:show1	lda	#$50
:one	cmp	|SH_HUD+13
	beq	:second
	sta	|SH_HUD+13
	ldx	#HudStr1UP
	ldy	#HUD_1UP_Y
	jsr	:draw
:second	lda	>G_PLAYERS
	beq	:hide
	lda	>G_MODE
	cmp	#MODE_PLAY
	bne	:show2
	lda	>G_LABEL2
	cmp	#TILE_EMPTY
	beq	:two
:show2	lda	#$50
	bra	:two
:hide	lda	#TILE_EMPTY
:two	cmp	|SH_HUD+14
	beq	:done
	sta	|SH_HUD+14
	ldx	#HudStr2UP
	ldy	#HUD_2UP_Y
	jsr	:draw
:done	plp
	rts
:draw	cmp	#TILE_EMPTY
	bne	:label
	ldx	#HudStrBlank
:label	rep	#$30
	sty	<R_Y
	lda	#HUD_1UP_X
	sta	<R_X
	jsr	DrawHudString
	sep	#$20
	rts

* Clear the six P2 score digits and their cache.
	mx	%00
Hide2UP
	php
	rep	#$30
	ldx	#10
	lda	#TILE_EMPTY
]cache	sta	|SH_GLYPH+{SCORE2_OFF*4},x
	dex
	dex
	bpl	]cache
	lda	#HUD_SCORE2_X
	sta	<R_X
	lda	#HUD_SCORE2_Y
	sta	<R_Y
	lda	#HUD_SCORE_DIGITS
	jsr	ClearHudGlyphs
	plp
	rts

* A = glyph count. R_X/R_Y = origin. Writes that many blank tiles.
ClearHudGlyphs
	php
	rep	#$30
	sta	<R_ACT
]cg	lda	#TILE_EMPTY
	sta	<R_TILE
	jsr	BlitTileAbs
	lda	<R_X
	clc
	adc	#HUD_GLYPH_W
	sta	<R_X
	lda	<R_ACT
	dec
	sta	<R_ACT
	bne	]cg
	plp
	rts

DrawHiscore
	php
	rep	#$30
	lda	#HUD_HISCORE_X
	sta	<R_X
	lda	#HUD_HISCORE_Y
	sta	<R_Y
	ldx	#3			; SCORE_LO + 3..5 == HISCORE_LO..HI
	jsr	DrawScoreBCD
	plp
	rts

DrawScoreBCD
* X = byte offset from SCORE_LO (0=P1, 3=hiscore, 9=P2); R_X/R_Y = origin.
* Six digits high→low, blanking up to HUD_BLANK_LEAD leading zeros so a fresh
* score reads "00" like the arcade (j_2abe / j_2ace).
	php
	rep	#$30
	stx	<R_BASE
	txa
	asl
	asl
	sta	<R_GLYPH
	lda	#HUD_BLANK_LEAD
	sta	<R_IDX			; leading blanks still allowed
	lda	#2
	sta	<R_ACT			; byte cursor: hi, mid, lo
]byte	lda	<R_BASE
	clc
	adc	<R_ACT
	tax
	lda	>SCORE_LO,x
	and	#$00FF
	sta	<R_SAVE			; BCD digit pair
	lsr
	lsr
	lsr
	lsr
	jsr	:digit
	lda	<R_SAVE
	and	#$000F
	jsr	:digit
	lda	<R_ACT
	dec
	sta	<R_ACT
	bpl	]byte
	plp
	rts
* A = digit 0..9 → glyph at R_X, then advance R_X.
:digit	cmp	#0
	bne	:ink
	lda	<R_IDX
	beq	:zero
	dec
	sta	<R_IDX
	lda	#TILE_EMPTY		; blank, not a zero
	bra	:put
:zero	lda	#TILE_DIGIT0
	bra	:put
:ink	clc
	adc	#TILE_DIGIT0
	pha
	lda	#0
	sta	<R_IDX			; first inked digit ends blanking
	pla
* A pellet often changes the tens digit in two scores. Avoid drawing
* the other ten characters over the same pixels.
:put	ldx	<R_GLYPH
	cmp	|SH_GLYPH,x
	beq	:next
	sta	|SH_GLYPH,x
	sta	<R_TILE
	jsr	BlitTileAbs
:next	inc	<R_GLYPH
	inc	<R_GLYPH
	lda	<R_X
	clc
	adc	#HUD_GLYPH_W
	sta	<R_X
	rts

DrawLives
* LIVES icons left gutter, one sprite cell apart. Masked blit over black.
	php
	rep	#$30
	lda	>LIVES
	and	#$00FF
	beq	:done
	sta	<R_ACT
	lda	#HUD_LIVES_X
	sta	<R_X
	lda	#HUD_LIVES_Y
	sta	<R_Y
]life	jsr	ScreenXY
	phb
	sep	#$20
	lda	#BANK_SHR
	pha
	plb
	rep	#$30
	ldx	#LIFE_POSE*4	; (slot*2 + even parity) * 2
	lda	<R_DEST
	tay
	jsr	SpriteBlitGo
	plb
	lda	<R_X
	clc
	adc	#HUD_LIVES_DX
	sta	<R_X
	lda	<R_ACT
	dec
	sta	<R_ACT
	bne	]life
:done	plp
	rts


* White 6x6 glyphs. These opaque writes stay outside the backing strip.
BlitTileAbs
	php
	rep	#$30
	jsr	ScreenXY
	lda	<R_TILE
	and	#$00FF
	jsr	Mul18
	tax
	ldy	<R_DEST
	phb
	sep	#$20
	lda	#BANK_SHR
	pha
	plb
	rep	#$20
	lda	>AST_TILES+0,x
	sta	$2000,y
	lda	>AST_TILES+1,x
	sta	$2001,y
	lda	>AST_TILES+3,x
	sta	$20A0,y
	lda	>AST_TILES+4,x
	sta	$20A1,y
	lda	>AST_TILES+6,x
	sta	$2140,y
	lda	>AST_TILES+7,x
	sta	$2141,y
	lda	>AST_TILES+9,x
	sta	$21E0,y
	lda	>AST_TILES+10,x
	sta	$21E1,y
	lda	>AST_TILES+12,x
	sta	$2280,y
	lda	>AST_TILES+13,x
	sta	$2281,y
	lda	>AST_TILES+15,x
	sta	$2320,y
	lda	>AST_TILES+16,x
	sta	$2321,y
	plb
	plp
	rts
