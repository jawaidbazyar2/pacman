* Source slots 1..6 are the ghosts, Pac-Man and the fruit. The game
* reuses these slots in the intermissions, so look up every sprite by
* code, flips and color. A zero pose hides a slot (including code $3F).
	mx	%00
LS_OFFSET	equ	$34
LS_FLIP	equ	$36

LowerSprites
	stz	<LS_OFFSET
	stz	<LS_FLIP
	lda	>G_FLIP
	and	#1
	beq	:slot
* A cocktail player's sprites were turned upside down for the monitor.
* Both players share one upright keyboard and screen on the IIgs.
* place_actors seeds upright codes after the first P2 vblank. Only
* undo rotation once choose_codes has turned the ghost slots over.
	lda	>G_SPRITE+2
	and	#$00C0
	beq	:slot
	lda	#$00C0
	sta	<LS_FLIP
:slot	ldx	<LS_OFFSET
	cpx	#10
	beq	:fruit
	lda	>G_POS,x
	bra	:place
:fruit	lda	>G_FRUIT_POS
:place	sep	#$30
	xba
	tax
	xba
	jsr	ArcadeToScreen
	rep	#$30
	ldx	<LS_OFFSET
	lda	>G_SPRITE+2,x
	eor	<LS_FLIP
	and	#$1FFF
	tax
	lda	>POSE_INDEX,x
	and	#$00FF
	sta	<R_TMP
	lda	<LS_OFFSET
	asl
	asl
	asl
	tax
	lda	<R_X
	sta	>ACTORS+ACT_X,x
	lda	<R_Y
	sta	>ACTORS+ACT_Y,x
	jsr	ActorTunnelVis
	sep	#$20
	lda	<R_TMP
	sta	>ACTORS+ACT_SPR,x
	bne	:next
	lda	>ACTORS+ACT_FLAGS,x
	ora	#FLAG_NODRAW
	sta	>ACTORS+ACT_FLAGS,x
:next	rep	#$20
	inc	<LS_OFFSET
	inc	<LS_OFFSET
	lda	<LS_OFFSET
	cmp	#NUM_ACTORS*2
	bcc	:slot
	rts
