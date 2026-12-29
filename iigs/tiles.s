* The playfield spans $4040..$43BF with color at +$400. A byte
* store to either plane names the same cell. Compare against the
* last atlas offset. Different RAM values can resolve to the same image.
	mx	%00
LowerTiles
	lda	>G_VID_FULL
	bne	:bulk
	lda	>G_VID_N
	beq	:ret
	tax
:logged	dex
	dex
	lda	>G_VID_LOG,x
	and	#$03FF
	sec
	sbc	#$0040
	cmp	#$0380
	bcs	:more
	bit	#$001F
	beq	:more
	phx
	tax
	jsr	:cell
	plx
:more	cpx	#0
	bne	:logged
	lda	#0
	sta	>G_VID_N
:ret	rts

:bulk	cmp	#2
	bne	:scan
	lda	>G_VID_N
	bne	:scan
* A level-end maze_colors fills the whole playfield with one bank.
* On a cleared board the wall ink changes through one palette
* entry. The house gate and any remaining fruit score are the only
* cells which can switch to different art.
	lda	>G_MODE
	and	#$00FF
	cmp	#MODE_PLAY
	bne	:scan
	lda	>G_LEVEL_STATE
	and	#$00FF
	cmp	#15
	bcc	:scan
	cmp	#30
	bcs	:scan
	lda	>G_LEVEL
	and	#$00FF
	cmp	#$00FF			; board 256 may contain arbitrary tiles
	beq	:scan
	lda	#0
	sta	>G_VID_FULL
	ldx	#$01AD
	jsr	:cell
	ldx	#$01CD
	jsr	:cell
	ldx	#$0192
	jsr	:cell
	ldx	#$01B2
	jsr	:cell
	ldx	#$01D2
	jsr	:cell
	ldx	#$01F2
	jsr	:cell
	rts

:scan	lda	#0
	sta	>G_VID_N
	sta	>G_VID_FULL
	ldx	#$037F
:loop	txa
	and	#$001F
	beq	:next
	jsr	:cell
:next	dex
	bpl	:loop
	rts

* X = arcade cell offset, preserved. Look up the precolored artwork.
* SH_ART is indexed by twice the offset, as are the destination tables.
:cell	lda	>G_COLOR,x
	and	#$001F
	xba
	sep	#$20
	lda	>G_TILE,x
	rep	#$20
	asl
	phx
	tax
	lda	>TILE_INDEX,x
	plx
	sta	<R_OFF
	txa
	asl
	tay
	lda	<R_OFF
	cmp	|SH_ART,y
	beq	:kept
	sta	|SH_ART,y
* A full scan visits each of 868 cells once. A logged pass has at
* most 128 entries, including any duplicates.
	phx
	lda	>DIRTY_COUNT
	asl
	tax
	tya
	sta	>DIRTY_LIST,x
	plx
	lda	>DIRTY_COUNT
	inc
	sta	>DIRTY_COUNT
:kept	rts

LowerApplyTiles
	lda	>G_COLOR+1
	and	#$001F
	cmp	#FLASH_BANK
	lda	#WALL_COLOR
	bcc	:blue
	lda	#FLASH_COLOR
:blue	cmp	|WallShown
	beq	:current
	sta	|WallShown
	sta	>SHR_PALETTE+{WALL_PEN*2}
:current lda	>DIRTY_COUNT
	beq	:done
	asl
	tax
:d	dex
	dex
	phx
	lda	>DIRTY_LIST,x
	tax
	jsr	DrawCell
	plx
	cpx	#0
	bne	:d
	lda	#0
	sta	>DIRTY_COUNT
:done	rts
WallShown	dw	0


DrawCell
	ldy	|CellScreen,x
	lda	|CellBack,x
	sta	<R_BDEST
	lda	|SH_ART,x
	tax
	phb
	sep	#$20
	lda	#BANK_SHR
	pha
	plb
	rep	#$20
	cpx	#0
	bne	:image
* Offset zero is black. Clear it without fetching 24 zero words.
	lda	#0
	sta	$2000,y
	sta	$2001,y
	sta	$20A0,y
	sta	$20A1,y
	sta	$2140,y
	sta	$2141,y
	sta	$21E0,y
	sta	$21E1,y
	sta	$2280,y
	sta	$2281,y
	sta	$2320,y
	sta	$2321,y
	ldx	<R_BDEST
	sta	>BCK_PIXELS+0,x
	sta	>BCK_PIXELS+1,x
	sta	>BCK_PIXELS+90,x
	sta	>BCK_PIXELS+91,x
	sta	>BCK_PIXELS+180,x
	sta	>BCK_PIXELS+181,x
	sta	>BCK_PIXELS+270,x
	sta	>BCK_PIXELS+271,x
	sta	>BCK_PIXELS+360,x
	sta	>BCK_PIXELS+361,x
	sta	>BCK_PIXELS+450,x
	sta	>BCK_PIXELS+451,x
	plb
	rts
:image
* Overlapping word stores at 0 and 1 cover all three bytes.
	lda	>TILE_ART+0,x
	sta	$2000,y
	lda	>TILE_ART+1,x
	sta	$2001,y
	lda	>TILE_ART+3,x
	sta	$20A0,y
	lda	>TILE_ART+4,x
	sta	$20A1,y
	lda	>TILE_ART+6,x
	sta	$2140,y
	lda	>TILE_ART+7,x
	sta	$2141,y
	lda	>TILE_ART+9,x
	sta	$21E0,y
	lda	>TILE_ART+10,x
	sta	$21E1,y
	lda	>TILE_ART+12,x
	sta	$2280,y
	lda	>TILE_ART+13,x
	sta	$2281,y
	lda	>TILE_ART+15,x
	sta	$2320,y
	lda	>TILE_ART+16,x
	sta	$2321,y
	sep	#$20
	lda	#^BCK_PIXELS
	pha
	plb
	rep	#$20
	ldy	<R_BDEST
	lda	>TILE_ART+0,x
	sta	|BCK_PIXELS+0,y
	lda	>TILE_ART+1,x
	sta	|BCK_PIXELS+1,y
	lda	>TILE_ART+3,x
	sta	|BCK_PIXELS+90,y
	lda	>TILE_ART+4,x
	sta	|BCK_PIXELS+91,y
	lda	>TILE_ART+6,x
	sta	|BCK_PIXELS+180,y
	lda	>TILE_ART+7,x
	sta	|BCK_PIXELS+181,y
	lda	>TILE_ART+9,x
	sta	|BCK_PIXELS+270,y
	lda	>TILE_ART+10,x
	sta	|BCK_PIXELS+271,y
	lda	>TILE_ART+12,x
	sta	|BCK_PIXELS+360,y
	lda	>TILE_ART+13,x
	sta	|BCK_PIXELS+361,y
	lda	>TILE_ART+15,x
	sta	|BCK_PIXELS+450,y
	lda	>TILE_ART+16,x
	sta	|BCK_PIXELS+451,y
	plb
	rts
