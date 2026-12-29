*
* Tile and sprite rendering
*

* Render scratch in low DP (host DP). DP is always
* bank $00, so these stay reachable across the DBR=$01 switch in the blits —
* and cost 4 cycles / 2 bytes instead of the 6 / 4 of a long access to $02.
* Always write these with an explicit `<`.
R_X            equ $10
R_Y            equ $12
R_TILE         equ $18
R_OFF          equ $1A
R_DEST         equ $1C
R_ROW          equ $1E
R_IDX          equ $20
R_GLYPH        equ $22		; word index into the score glyph cache
R_TMP          equ $24
R_ACT          equ $26
R_BASE         equ $28
R_SAVE         equ $2A
R_BDEST        equ $30		; BCK strip offset (BckXY)
* High DP: Y-sort keys — actor records are never moved
DP_KEYI        equ $EA		; insertion: actor index being placed
DP_KEYY        equ $EB		; insertion: its Y
DP_YOFF        equ $EC		; word: ACT_Y or ACT_OY field offset
DP_I           equ $EE
DP_J           equ $EF
DP_SORT        equ $F0		; 6 bytes: actor indices, Y-ascending
DP_YKEY        equ $F6		; 6 bytes: Y low for actor 0..5 (by actor #)
* Actors: >ACTORS+field,x with X = index×16

Mul18
	sta	<R_TMP
	asl
	sta	<R_OFF
	lda	<R_TMP
	asl
	asl
	asl
	asl
	clc
	adc	<R_OFF
	rts

InitRowAddr
* ROW_ADDR[y]=y*S_SHR, ROW_BCK[y]=y*S_BCK (y=0..255).
	php
	rep	#$30
	ldx	#0
	lda	#0
]i	sta	>ROW_ADDR,x
	clc
	adc	#S_SHR
	inx
	inx
	cpx	#512
	bcc	]i
	ldx	#0
	lda	#0
]j	sta	>ROW_BCK,x
	clc
	adc	#S_BCK
	inx
	inx
	cpx	#512
	bcc	]j
	plp
	rts

ScreenXY
* R_DEST = ROW_ADDR[Y] + X/2. Long,X: DBR may be $01 during blit.
	lda	<R_Y
	and	#$00FF
	asl
	tax
	lda	>ROW_ADDR,x
	sta	<R_DEST
	lda	<R_X
	lsr
	clc
	adc	<R_DEST
	sta	<R_DEST
	rts

BckXY
* R_BDEST = ROW_BCK[Y] + (X-BCK_ORIGIN_X)/2. Strip is S_BCK-wide.
	lda	<R_Y
	and	#$00FF
	asl
	tax
	lda	>ROW_BCK,x
	sta	<R_BDEST
	lda	<R_X
	sec
	sbc	#BCK_ORIGIN_X
	lsr
	clc
	adc	<R_BDEST
	sta	<R_BDEST
	rts

SortActorsByY
* A = ACT_Y or ACT_OY field offset.
* Insertion-sort actor *indices* into DP_SORT (high DP) by that Y.
* Actor records stay put; DP_YKEY[i] = Y of actor i (lookup only).
	php
	rep	#$30
	and	#$00FF
	sta	<DP_YOFF
	sep	#$20
	lda	#BRD_SORT
	jsr	SetBorder
* One long Y read per actor → DP_YKEY; seed DP_SORT[i]=i
	sep	#$30
	ldx	#0
]bld	txa
	sta	<DP_I
	sta	<DP_SORT,x
	rep	#$30
	lda	<DP_I			; 16-bit clean (avoid B junk after rep)
	and	#$00FF
	asl
	asl
	asl
	asl
	clc
	adc	<DP_YOFF
	tax
	lda	>ACTORS,x		; Y word at ACTORS+idx*16+DP_YOFF
	sep	#$30
	ldx	<DP_I
	sta	<DP_YKEY,x			; low byte only
	inx
	cpx	#NUM_ACTORS
	bcc	]bld
* Insertion sort DP_SORT[1..n) by DP_YKEY[DP_SORT[]]
	lda	#1
]outer	sta	<DP_I
	tax
	lda	<DP_SORT,x
	sta	<DP_KEYI			; key index
	tax				; dp,X — 65816 has no LDA dp,Y
	lda	<DP_YKEY,x
	sta	<DP_KEYY			; key Y
	lda	<DP_I
	sta	<DP_J			; j = i
]inner	lda	<DP_J
	beq	:place			; j == 0
	dec
	tax				; X = j-1
	lda	<DP_SORT,x
	tax				; dp,X — 65816 has no LDA dp,Y
	lda	<DP_YKEY,x			; Y of SORT[j-1]
	cmp	<DP_KEYY
	bcc	:place			; SORT[j-1].Y < key → done
	beq	:place			; equal → stable
	ldx	<DP_J
	dex				; X = j-1
	lda	<DP_SORT,x
	inx				; X = j
	sta	<DP_SORT,x			; SORT[j] = SORT[j-1]
	dex
	stx	<DP_J			; j--
	bra	]inner
:place	lda	<DP_J
	tax
	lda	<DP_KEYI
	sta	<DP_SORT,x
	lda	<DP_I
	inc
	cmp	#NUM_ACTORS
	bcc	]outer
	plp
	rts

EraseAllSprites
* Erase at ACT_OX/OY (old), top→bottom from DP_SORT.
* Caller fills DP_SORT once after setup (SortActorsByY ACT_OY) before WaitVBL.
	php
	sep	#$30
	ldx	#0
]e	lda	<DP_SORT,x
	phx
	rep	#$30
	and	#$00FF
	jsr	EraseSprite
	sep	#$30
	plx
	inx
	cpx	#NUM_ACTORS
	bcc	]e
	plp
	rts

DrawAllSprites
* Draw at ACT_X/Y (new), same DP_SORT as erase (no re-sort: ≤1px/frame).
	php
	sep	#$30
	ldx	#0
]d	lda	<DP_SORT,x
	phx
	rep	#$30
	and	#$00FF
	jsr	DrawSprite
	sep	#$30
	plx
	inx
	cpx	#NUM_ACTORS
	bcc	]d
	plp
	rts

CopySpritePos
* After draw: old ← new so next erase hits the on-screen pose.
	php
	rep	#$30
	lda	#0
	sta	<R_ACT
]c	lda	<R_ACT
	asl
	asl
	asl
	asl
	tax
	lda	>ACTORS+ACT_X,x
	sta	>ACTORS+ACT_OX,x
	lda	>ACTORS+ACT_Y,x
	sta	>ACTORS+ACT_OY,x
	lda	<R_ACT
	inc
	sta	<R_ACT
	cmp	#NUM_ACTORS
	bcc	]c
	plp
	rts

EraseSprite
* A = actor index. Restore at last DrawSprite pose (ACT_DEST / ACT_BDEST).
* Restore 14×12: long,X load BCK (S_BCK) → abs,Y store SHR (S_SHR), DBR=$01.
* Merlin parses a+b*c left-to-right — use decimal row offsets, not S_BCK*n.
	php
	rep	#$30
	sta	<R_ACT
	sep	#$20
	lda	#BRD_ERASE
	jsr	SetBorder
	phb
	lda	#BANK_SHR
	pha
	plb
	rep	#$30
	lda	<R_ACT
	asl
	asl
	asl
	asl
	sta	<R_BASE
	tax
	lda	>ACTORS+ACT_FLAGS,x
	and	#$0001
	bne	:er
	plb
	plp
	rts
* X still holds the actor base, so read both cached offsets straight into Y/X.
:er	lda	>ACTORS+ACT_DEST,x
* Refuse a stale DEST from a pre-clip frame (12 rows → $01/C0xx).
	cmp	#SPR_Y_LIMIT*S_SHR	; 189*160
	bcc	:erOk
	sep	#$20
	lda	>ACTORS+ACT_FLAGS,x
	and	#$FE
	sta	>ACTORS+ACT_FLAGS,x
	plb
	plp
	rts
:erOk	tay				; Y = SHR offset
	lda	>ACTORS+ACT_BDEST,x
	tax				; X = BCK offset
* Unrolled 12×7. Row r offsets: BCK r*90+{0,2,4,5} / SHR r*160+…
* Decimal only — Merlin a+b*c is left-to-right (breaks S_BCK*n).
	lda	>BCK_PIXELS+0,x
	sta	|SHR_PIXELS+0,y
	lda	>BCK_PIXELS+2,x
	sta	|SHR_PIXELS+2,y
	lda	>BCK_PIXELS+4,x
	sta	|SHR_PIXELS+4,y
	lda	>BCK_PIXELS+5,x
	sta	|SHR_PIXELS+5,y
	lda	>BCK_PIXELS+90,x
	sta	|SHR_PIXELS+160,y
	lda	>BCK_PIXELS+92,x
	sta	|SHR_PIXELS+162,y
	lda	>BCK_PIXELS+94,x
	sta	|SHR_PIXELS+164,y
	lda	>BCK_PIXELS+95,x
	sta	|SHR_PIXELS+165,y
	lda	>BCK_PIXELS+180,x
	sta	|SHR_PIXELS+320,y
	lda	>BCK_PIXELS+182,x
	sta	|SHR_PIXELS+322,y
	lda	>BCK_PIXELS+184,x
	sta	|SHR_PIXELS+324,y
	lda	>BCK_PIXELS+185,x
	sta	|SHR_PIXELS+325,y
	lda	>BCK_PIXELS+270,x
	sta	|SHR_PIXELS+480,y
	lda	>BCK_PIXELS+272,x
	sta	|SHR_PIXELS+482,y
	lda	>BCK_PIXELS+274,x
	sta	|SHR_PIXELS+484,y
	lda	>BCK_PIXELS+275,x
	sta	|SHR_PIXELS+485,y
	lda	>BCK_PIXELS+360,x
	sta	|SHR_PIXELS+640,y
	lda	>BCK_PIXELS+362,x
	sta	|SHR_PIXELS+642,y
	lda	>BCK_PIXELS+364,x
	sta	|SHR_PIXELS+644,y
	lda	>BCK_PIXELS+365,x
	sta	|SHR_PIXELS+645,y
	lda	>BCK_PIXELS+450,x
	sta	|SHR_PIXELS+800,y
	lda	>BCK_PIXELS+452,x
	sta	|SHR_PIXELS+802,y
	lda	>BCK_PIXELS+454,x
	sta	|SHR_PIXELS+804,y
	lda	>BCK_PIXELS+455,x
	sta	|SHR_PIXELS+805,y
	lda	>BCK_PIXELS+540,x
	sta	|SHR_PIXELS+960,y
	lda	>BCK_PIXELS+542,x
	sta	|SHR_PIXELS+962,y
	lda	>BCK_PIXELS+544,x
	sta	|SHR_PIXELS+964,y
	lda	>BCK_PIXELS+545,x
	sta	|SHR_PIXELS+965,y
	lda	>BCK_PIXELS+630,x
	sta	|SHR_PIXELS+1120,y
	lda	>BCK_PIXELS+632,x
	sta	|SHR_PIXELS+1122,y
	lda	>BCK_PIXELS+634,x
	sta	|SHR_PIXELS+1124,y
	lda	>BCK_PIXELS+635,x
	sta	|SHR_PIXELS+1125,y
	lda	>BCK_PIXELS+720,x
	sta	|SHR_PIXELS+1280,y
	lda	>BCK_PIXELS+722,x
	sta	|SHR_PIXELS+1282,y
	lda	>BCK_PIXELS+724,x
	sta	|SHR_PIXELS+1284,y
	lda	>BCK_PIXELS+725,x
	sta	|SHR_PIXELS+1285,y
	lda	>BCK_PIXELS+810,x
	sta	|SHR_PIXELS+1440,y
	lda	>BCK_PIXELS+812,x
	sta	|SHR_PIXELS+1442,y
	lda	>BCK_PIXELS+814,x
	sta	|SHR_PIXELS+1444,y
	lda	>BCK_PIXELS+815,x
	sta	|SHR_PIXELS+1445,y
	lda	>BCK_PIXELS+900,x
	sta	|SHR_PIXELS+1600,y
	lda	>BCK_PIXELS+902,x
	sta	|SHR_PIXELS+1602,y
	lda	>BCK_PIXELS+904,x
	sta	|SHR_PIXELS+1604,y
	lda	>BCK_PIXELS+905,x
	sta	|SHR_PIXELS+1605,y
	lda	>BCK_PIXELS+990,x
	sta	|SHR_PIXELS+1760,y
	lda	>BCK_PIXELS+992,x
	sta	|SHR_PIXELS+1762,y
	lda	>BCK_PIXELS+994,x
	sta	|SHR_PIXELS+1764,y
	lda	>BCK_PIXELS+995,x
	sta	|SHR_PIXELS+1765,y
	lda	<R_BASE
	tax
	sep	#$20
	lda	>ACTORS+ACT_FLAGS,x
	and	#$FE
	sta	>ACTORS+ACT_FLAGS,x
	plb
	plp
	rts

DrawSprite
* A = actor index — must save before PHB bank switch clobbers it
* Compiled blit; cache ACT_DEST/ACT_BDEST for next EraseSprite.
	php
	rep	#$30
	sta	<R_ACT
	sep	#$20
	lda	#BRD_DRAW
	jsr	SetBorder
	phb
	lda	#BANK_SHR
	pha
	plb
	rep	#$30
	lda	<R_ACT
	asl
	asl
	asl
	asl
	sta	<R_BASE
	tax
	lda	>ACTORS+ACT_FLAGS,x
	and	#$00FF
	and	#FLAG_NODRAW
	beq	:doDraw
	plb
	plp
	rts
:doDraw	lda	>ACTORS+ACT_X,x
	sta	<R_X
	lda	>ACTORS+ACT_Y,x
	sta	<R_Y
* Belt: never blit a 12-row cell past SHR (DBR=$01 → $C0xx soft-switches).
	cmp	#SPR_Y_LIMIT
	bcc	:yOk
	plb
	plp
	rts
:yOk	jsr	ScreenXY
	jsr	BckXY
* ACT_SPR is a resolved Pac-Man pose. Select even or odd x.
	ldx	<R_BASE
	lda	>ACTORS+ACT_SPR,x
	and	#$00FF
	asl
	sta	<R_OFF
	lda	<R_X
	and	#1
	ora	<R_OFF
	asl
	tax
	ldy	<R_DEST
	jsr	SpriteBlitGo
:blitDone
	lda	<R_BASE
	tax
	lda	<R_DEST
	sta	>ACTORS+ACT_DEST,x
	lda	<R_BDEST
	sta	>ACTORS+ACT_BDEST,x
	sep	#$20
	lda	>ACTORS+ACT_FLAGS,x
	ora	#$01
	sta	>ACTORS+ACT_FLAGS,x
	plb
	plp
	rts
