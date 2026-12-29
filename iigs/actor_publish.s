*
* Publish arcade #4D positions → soft-sprite ACT_* (replaces ISR sprite ports).
* == ISR #0176 publish, adapted for upright SHR 6/8 mapping.
*
	mx	%00

* Arcade pixel (Y in A, X in X) → R_X / R_Y screen sprite coords.
* Rails: ACT = tile*6+SPR_BASE (centers sprite on tile). Arcade &7==4 is that
* center — offset by (sub-4)×6/8. Upright X is mirrored: sub_x = 4-(ax&7).
* R_X = ArcTileX[ax>>3] + ArcSubX[ax&7], R_Y the same from ay. ay < 8
* is above the maze: R_Y = SPR_Y_LIMIT, which ActorTunnelVis hides (a
* row of -1 would put the blit near row 254, into $01/C0xx).
ArcadeToScreen
	php
	sep	#$30
	sta	<R_TMP			; ay
	stx	<R_OFF			; ax
	txa
	lsr
	lsr
	and	#$3E
	tax
	rep	#$20
	lda	|ArcTileX,x
	sta	<R_X
	sep	#$20
	lda	<R_OFF
	and	#$07
	asl
	tax
	rep	#$20
	lda	|ArcSubX,x
	clc
	adc	<R_X
	sta	<R_X
	sep	#$20
	lda	<R_TMP
	lsr
	lsr
	and	#$3E
	beq	:yOOB			; ay < 8
	tax
	rep	#$20
	lda	|ArcTileY,x
	sta	<R_Y
	sep	#$20
	lda	<R_TMP
	and	#$07
	asl
	tax
	rep	#$20
	lda	|ArcSubY,x
	clc
	adc	<R_Y
	sta	<R_Y
	plp
	rts
:yOOB	rep	#$30
	lda	#SPR_Y_LIMIT
	sta	<R_Y
	plp
	rts

* Upright X is mirrored: tile column t = (29 - (ax>>3)) & $FF, so ax>>3
* of 30 and 31 give 255 and 254, far right and hidden. Entry =
* t*6 + SPR_BASE_X (72).
ArcTileX	dw	246,240,234,228,222,216,210,204
	dw	198,192,186,180,174,168,162,156
	dw	150,144,138,132,126,120,114,108
	dw	102,96,90,84,78,72,1602,1596
* Sub-tile offset s = 4 - (ax&7), scaled to ASR(s*6, 3).
ArcSubX	dw	3,2,1,0,0,-1,-2,-3
* Row (ay>>3) - 1, times 6, + SPR_BASE_Y (4). Entry 0 is never read.
ArcTileY	dw	0,4,10,16,22,28,34,40
	dw	46,52,58,64,70,76,82,88
	dw	94,100,106,112,118,124,130,136
	dw	142,148,154,160,166,172,178,184
* Sub-tile offset s = (ay&7) - 4, scaled to ASR(s*6, 3).
ArcSubY	dw	-3,-3,-2,-1,0,0,1,2

* X = actor base . Uses R_X / R_Y after ArcadeToScreen.
* FLAG_NODRAW outside the PF sprite band (tunnel null zone + vertical clip).
* Leftmost arcade column can map ACT_X < SPR_BASE_X (72) → BCK underflow
* and tunnel garbage; arcade X>=$F0 alone was not enough on the left.
* Vertical: 12-row blit with Y ≥ SPR_Y_LIMIT writes past SHR into $C0xx.
ActorTunnelVis
	php
	rep	#$30
	lda	<R_X
	cmp	#SPR_BASE_X		; 72 — BCK / sprite origin
	bcc	:hide
	cmp	#SPR_BASE_X+168		; 72+28*6 — past rightmost tile origin
	bcs	:hide
	lda	<R_Y
	cmp	#SPR_Y_LIMIT		; 189 — last row of 12px cell would be ≥200
	bcs	:hide
	sep	#$20
	lda	>ACTORS+ACT_FLAGS,x
	and	#$FD			; clear FLAG_NODRAW
	sta	>ACTORS+ACT_FLAGS,x
	plp
	rts
:hide	sep	#$20
	lda	>ACTORS+ACT_FLAGS,x
	ora	#FLAG_NODRAW
	sta	>ACTORS+ACT_FLAGS,x
	plp
	rts
