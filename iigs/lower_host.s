* Pac-Man IIgs host. Game code is at $05:0000 for direct loading or at
* Game+$A000 for GS/OS. DBR = program bank except in blits and CallFrame.
* LowerDP is separate from the renderer and toolbox direct page.
	mx	%00
	do	BUILD_GSOS
LOWER_CODE	equ	GAME+$A000
	else
GAME	equ	$060000
LOWER_CODE	equ	$050000
LOWER_DP	equ	$1E00	; lower.bin's direct page, bank $00
HOST_STACK	equ	$1DFF
	fin

G_TILE	equ	GAME+$4040	; 28 columns x 32 rows, column-major
G_COLOR	equ	GAME+$4440
G_LABEL1	equ	GAME+$43D8	; blinking 1UP / 2UP labels
G_LABEL2	equ	GAME+$43C5
G_SPRITE	equ	GAME+$4C00	; code, color by slot (flips in bits 7-6)
G_POS	equ	GAME+$4D00	; actor positions, y then x
G_FRUIT_POS	equ	GAME+$4DD2
G_LEVEL	equ	GAME+$4E13
G_LIVES	equ	GAME+$4E15
G_SCORE1	equ	GAME+$4E80	; 3 bytes BCD, low first
G_SCORE2	equ	GAME+$4E84	; player 2, same layout
G_HISCORE	equ	GAME+$4E88
G_PLAYERS	equ	GAME+$4E70	; 0 = one player, nonzero = two
G_CREDITS	equ	GAME+$4E6E	; BCD, $FF free play
G_MODE	equ	GAME+$4E00	; game_mode
G_LEVEL_STATE	equ	GAME+$4E04	; level_state
G_HB	equ	GAME+$F000
G_IN0	equ	GAME+$F010
G_IN1	equ	GAME+$F011
G_DSW1	equ	GAME+$F012
G_REPLAY	equ	GAME+$F013
G_IN0_N	equ	GAME+$F014	; read_in0 calls this frame (iigs/lower_io.s)

G_VID_FULL	equ	GAME+$F200
G_VID_N	equ	GAME+$F202
G_VID_LOG	equ	GAME+$F204
G_FLIP	equ	GAME+$5003
G_WATCH	equ	GAME+$50C0
POSE_INDEX	equ	AST_TILES+$0800
TILE_INDEX	equ	AST_TILES+$2800
TILE_ART	equ	AST_TILES+$6800
MODE_PLAY	equ	3
LEVEL_PLAYING	equ	3
LEVEL_INTERMISSION	equ	32
DSW1_DEFAULT	equ	$C9
FRUIT_ROW_MAX	equ	7
FRUIT_ROW_WIDE	equ	4
FRUIT_ROW_X	equ	HUD_FRUIT_X+SPR_CELL_W+SPR_CELL_W+SPR_CELL_W
LONG_BLIT	equ	128	; mute the DOC during large screen changes
	do	BUILD_GSOS
CheckMode	db	0
FrameDone	rts
	else
* GSSquared starts the fixed-address image at $02/0000.
	jmp	Start
CheckMode	db	0	; $0003: use the replay port stream
FrameDone	rts		; $0004: the end of a frame (check breakpoint)

Start
	sei
	clc
	xce
	rep	#$30
	lda	#HOST_STACK
	tcs
	lda	#$0000
	tcd
	phk
	plb
	lda	#LOWER_DP
	sta	|LowerDP
	fin

* GS/OS: gsos_entry.s's Start calls here and quits when this returns.
GameEnter
	do	BUILD_GSOS
	jsr	AllocLowerDP
	bcc	:dp
	rts
:dp
	fin
* Keep the loader's I flag on the stack across the game. All toolbox
* calls are complete and both the game and renderer use a real stack.
	php
	sei
	jsr	InitSHR			; establish $E1 bank latch before INTMGRV
	jsr	InstallIRQ
	jsr	SaveSound
	jsr	SoundInit
	lda	|CheckMode
	and	#$00FF
	bne	:ready			; corpus frame 0 starts at game reset
	jsr	ShowTitle
:ready	jsr	InitPlayfield
	jsr	InitRowAddr
	lda	#0
	sta	>CREDITS
	jsr	DrawHudChrome
	jsr	LowerInit

* Build the next scene during active display. After the vertical blank
* starts, restore old sprites from the backing strip and draw the new
* ones before scanout reaches them. G_REPLAY = 1 skips the VBL wait.
* G_REPLAY = 2 feeds the same inputs with normal video timing.
MainLoop
	sep	#$20
	lda	>G_REPLAY
	bne	:tick
	jsr	LowerKeys
	bcc	:run
	jmp	ExitDemo
:run	lda	>DEMO_FREEZE
	beq	:active
	lda	#BRD_FREEZE
	jsr	SetBorder
	jsr	WaitVBL
	rep	#$30
	bra	MainLoop

	mx	%10
:active	lda	>G_IN0
	and	#$10
	bne	:tick
	lda	>G_LEVEL_STATE
	cmp	#LEVEL_PLAYING
	bne	:tick
	lda	#1
	sta	|RackMute
	jsr	SoundMute
:tick	rep	#$30
	lda	#BRD_TICK
	jsr	SetBorder
	jsr	CallFrame
	lda	#BRD_DIFF
	jsr	SetBorder
	jsr	LowerTiles
	lda	#BRD_ACTOR
	jsr	SetBorder
	jsr	LowerSprites
	lda	#BRD_HUD
	jsr	SetBorder
	jsr	LowerHud
	lda	#ACT_OY
	jsr	SortActorsByY
	lda	>G_REPLAY
	and	#1
	bne	:draw
	lda	>DIRTY_COUNT
	cmp	#LONG_BLIT
	bcc	:wait
	jsr	SoundMute		; do not sustain a note through a long repaint
:wait	jsr	WaitVBL
:draw	jsr	EraseAllSprites
	lda	#BRD_TILES
	jsr	SetBorder
	jsr	LowerApplyTiles
	jsr	DrawAllSprites
	lda	#BRD_COPY
	jsr	SetBorder
	jsr	CopySpritePos
	lda	#BRD_SOUND
	jsr	SetBorder
	lda	|RackMute
	and	#$00FF
	beq	:sound
	lda	>G_LEVEL_STATE
	and	#$00FF
	cmp	#LEVEL_INTERMISSION
	bcc	:done
	sep	#$20
	stz	|RackMute
	rep	#$20
:sound	jsr	LowerSound
:done	lda	>FRAME_COUNT
	inc
	sta	>FRAME_COUNT
	jsr	FrameDone
	brl	MainLoop


ExitDemo
	sei
	jsr	RestoreIRQ
	jsr	RestoreSound
	sep	#$30
	do	BUILD_GSOS
	lda	|SavedBorder
	sta	>BORDCOLOR
	lda	|SavedShadow
	sta	>SHADOW
	lda	|SavedVideo
	else
	lda	#0
	sta	>BORDCOLOR
	lda	#$41
	fin
	sta	>NEWVIDEO
	lda	|SavedLangSel
	sta	>LANGSEL
	lda	|SavedSpeed
	sta	>SPEED
	lda	>KBDSTRB
	plp				; interrupts safe again, original M/X and I
	do	BUILD_GSOS
	rts				; back to QuitGSOS with the loader's stack
	else
	sec
	xce
]hang	bra	]hang
	fin

	do	BUILD_GSOS
* A locked page in bank $00 for lower.bin's direct page: NewHandle
* ($0902), attributes locked, fixed, page-aligned, bank given. Carry set
* when the Memory Manager has none.
AllocLowerDP
	rep	#$30
	pha				; result: the handle
	pha
	pea	$0000			; size $00000100
	pea	$0100
	lda	|myID
	pha
	pea	$C005
	pea	$0000			; location: bank $00
	pea	$0000
	ldx	#$0902
	jsl	$E10000
	bcs	:fail
	pla
	sta	<R_TMP
	pla
	sta	<R_TMP+2
	lda	[R_TMP]
	sta	|LowerDP
	clc
	rts
:fail	pla
	pla
	sec
	rts
	fin

* One arcade frame: lower.bin's game_tick with its calling convention,
* MX %10, D = LowerDP, DBR = the game bank.
CallFrame
	php
	phb
	phd
	rep	#$30
	lda	|LowerDP
	tcd
	sep	#$20
	lda	#^GAME
	pha
	plb
	sep	#$20
	rep	#$10
GameCall
	jsl	LOWER_CODE+LE_game_tick
	rep	#$30
	pld
	plb
	plp
	rts


* The first game_tick calls game_start. No recorded game state is loaded.
* CheckMode preserves only the replay flags and DIP setting at $F010.
LowerInit
	rep	#$30
	lda	#0
	sta	>G_HB
	sta	>G_HB+2
	sta	>G_IN0_N
	sta	>G_VID_FULL
	sta	>G_VID_N
	sta	>DEMO_FREEZE
	sta	>FRAME_COUNT
	sta	>DIRTY_COUNT
	lda	|CheckMode
	and	#$00FF
	bne	:shadow
	lda	#$FFFF
	sta	>G_IN0
	lda	#DSW1_DEFAULT
	sta	>G_DSW1			; replay flag also clear
:shadow	lda	#0			; SHR and the atlas start black
	ldx	#$06FE
]sh	sta	|SH_ART,x
	dex
	dex
	bpl	]sh
	lda	#$FFFF
	ldx	#14
]hud	sta	|SH_HUD,x
	dex
	dex
	bpl	]hud
	ldx	#46
]glyph	sta	|SH_GLYPH,x
	dex
	dex
	bpl	]glyph
* No actor drawn yet: erase skips them until DrawSprite marks them.
	ldx	#NUM_ACTORS*ACT_SIZE-ACT_SIZE
]act	lda	#0
	sta	>ACTORS+ACT_X,x
	sta	>ACTORS+ACT_Y,x
	sta	>ACTORS+ACT_OX,x
	sta	>ACTORS+ACT_OY,x
	sep	#$20
	lda	#FLAG_NODRAW
	sta	>ACTORS+ACT_FLAGS,x
	rep	#$20
	txa
	sec
	sbc	#ACT_SIZE
	tax
	bpl	]act
	rts

* Live input -> IN0 / IN1 (active low). Arrows, WASD, or the keypad
* (8 up, 4 left, 6 right, 2 down) steer. 5 or C is coin 1, 1 and 2
* are the start buttons, Control-S is the rack test (clears the
* board; the main loop mutes the DOC until the intermission), Esc
* pauses and mutes the DOC (the first LowerSound after the resume
* restores the voices), Open Apple-Q quits (carry set). Control-J
* selects paddles 0/1, Control-K returns to keyboard steering.
*
* The game reads that stick only from steer, and steer runs only when
* Pac-Man is about to move. An eaten frightened ghost skips it for the
* whole points freeze; a dot pause and a clear speed-pattern bit skip
* it too. Input is sampled every frame anyway. StickAccount
* counts last frame's read_in0 calls. In play, one is the rack switch
* and one is the coin ports when credits are below $99; a steering
* read is anything past that. A direction pressed on a frame with no
* steering read stays in DirLatch until a frame that does steer, so
* the turn is still there when Pac-Man moves. A held direction replaces the
* latch. Replay does not count and does not use the latch.
*
* The keypad and the number row produce the same ASCII. KEYMOD bit 4
* is set when the strobed key came from the keypad, so number-row 1,
* 2 and 5 stay start and coin, and keypad 1 and 5 do not. That bit is
* valid only while the strobe is set. KBDSTRB clears it, and KEYMOD
* then reads as the live modifiers with the keypad bit gone, so the
* pair is kept in KeyAscii/KeySource for as long as the key is held.
* Control-J and Control-K alias the down and up arrows. The strobed
* Control modifier distinguishes the commands even if released first.
*------------------------------------------------------------------
KS_ANY	equ	0		; either keyboard
KS_MAIN	equ	1		; number row / letters, not the keypad
KS_PAD	equ	2		; numeric keypad only
	mx	%10
LowerKeys
* Enter and leave M8/X16. SelectStick changes I across frame boundaries.
	jsr	StickAccount
	lda	#0
	sta	>G_IN0_N
	lda	#$FF
	sta	>G_IN0
	sta	>G_IN1
* ADB can re-strobe the key that dismissed the card. Ignore repeats
* until release, but accept a different key immediately.
	lda	|TitleKey
	beq	:read
	lda	>KBD
	ora	#$80
	cmp	|TitleKey
	bne	:clear
	lda	>KBDSTRB
	bpl	:clear
	brl	:done
:clear	stz	|TitleKey
:read
	lda	>KBD
	bpl	:akd
	and	#$7F
	cmp	#KEY_ESC
	bne	:nesc
	brl	:pause
:nesc	cmp	#'Q'
	beq	:qq
	cmp	#'q'
	bne	:case
:qq	pha
	lda	>KEYMOD			; modifiers latched with Q, before KBDSTRB
	asl				; Open Apple (bit 7) into carry
	pla
	bcc	:case			; plain Q is not quit
	brl	:quit
:case	cmp	#$60
	bcc	:kst
	sbc	#$20			; lower case to upper
:kst	sta	|KeyAscii
	lda	>KEYMOD
	and	#KEYMOD_PAD
	sta	|KeySource
	lda	|KeyAscii
	and	#$7E
	cmp	#$0A
	bne	:akd
	lda	>KEYMOD
	and	#KEYMOD_CTRL
	beq	:akd
	lda	#$80
	sta	|KeySource		; suppress the held command until a new key
	lda	|KeyAscii
	eor	#$0B			; ^J = 1, ^K = 0
	jsr	SelectStick
:akd	lda	>KBDSTRB
	bpl	:done
	and	#$7F
	cmp	#$60
	bcc	:upper
	sbc	#$20			; lower case to upper
:upper	sta	|KeyNow
	cmp	|KeyAscii
	beq	:scan
	stz	|KeySource		; not the strobed key; don't inherit its source
:scan	lda	|KeySource
	bmi	:done
	ldx	#0
]k	lda	|KeyNow
	cmp	|:keys,x
	bne	:adv
	lda	|:keys+3,x
	beq	:apply
	cmp	#KS_PAD
	beq	:onpad
	lda	|KeySource
	beq	:apply			; main-only, and this key is not from the keypad
	bra	:adv
:onpad	lda	|KeySource
	beq	:adv
:apply	lda	|:keys+2,x
	beq	:in1
	eor	#$FF
	and	>G_IN0
	sta	>G_IN0
	bra	:done
:in1	lda	|:keys+1,x
	eor	#$FF
	and	>G_IN1
	sta	>G_IN1
	bra	:done
:adv	inx
	inx
	inx
	inx
	cpx	#:keys_end-:keys
	bcc	]k
:done	jsr	StickMerge
	clc
	rts
:pause	lda	>KBDSTRB
	lda	>DEMO_FREEZE
	eor	#1
	sta	>DEMO_FREEZE
	beq	:label
	jsr	SoundMute
:label	jsr	UpdatePauseLabel
	bra	:done
:quit	lda	>KBDSTRB
	sec
	rts
* key, IN1 bit, IN0 bit (one of the two is zero), source
:keys	db	$0B,0,$01,KS_ANY	; up arrow
	db	'W',0,$01,KS_ANY
	db	'8',0,$01,KS_PAD
	db	KEY_LEFT,0,$02,KS_ANY
	db	'A',0,$02,KS_ANY
	db	'4',0,$02,KS_PAD
	db	KEY_RIGHT,0,$04,KS_ANY
	db	'D',0,$04,KS_ANY
	db	'6',0,$04,KS_PAD
	db	$0A,0,$08,KS_ANY	; down arrow
	db	'S',0,$08,KS_ANY
	db	'2',0,$08,KS_PAD
	db	'5',0,$20,KS_MAIN	; coin 1
	db	'C',0,$20,KS_ANY
	db	'1',$20,0,KS_MAIN	; start 1
	db	'2',$40,0,KS_MAIN	; start 2
	db	$13,0,$10,KS_ANY	; Control-S: rack test
:keys_end

* Last frame's live reads. DirHold = 1 when play ran and steer did not.
StickAccount
	stz	|DirHold
	lda	>G_MODE
	cmp	#MODE_PLAY
	bne	:out
	lda	>G_LEVEL_STATE
	cmp	#LEVEL_PLAYING
	bne	:out
	lda	>G_IN0_N
	beq	:out			; CallFrame did not run (pause)
	sec
	sbc	#1			; playing() rack-test read
	bcc	:out
	pha
	lda	>G_CREDITS
	cmp	#$99			; free play ($FF) and 99 skip coin_inputs' read
	pla
	bcs	:nocoin
	sec
	sbc	#1
	bcc	:out
:nocoin	cmp	#1
	bcs	:out			; steer read the stick
	lda	#1
	sta	|DirHold
:out	rts

* Direction bits of G_IN0 come from DirLatch. A pressed direction
* replaces it; a centered stick keeps it while DirHold is set.
StickMerge
	lda	|JoyMode
	beq	:keys
	ldx	|JoySample		; last complete pair, high byte always zero
	lda	|JoyPort,x
	bra	:merge
:keys	lda	>G_IN0
	and	#$0F
:merge	cmp	#$0F
	beq	:idle
	sta	|DirLatch
	bra	:apply
:idle	lda	|DirHold
	bne	:apply
	lda	#$0F
	sta	|DirLatch
:apply	lda	>G_IN0
	and	#$F0
	ora	|DirLatch
	sta	>G_IN0
	rts
	mx	%00

*------------------------------------------------------------------


* Side HUD: player 1's score, player 2's score when two are playing, the
* high score, lives, level and credits, redrawn when they change.
*------------------------------------------------------------------
LowerHud
	php
	sep	#$30
	ldx	#2
]s	lda	>G_SCORE1,x
	cmp	|SH_HUD,x
	bne	:score
	dex
	bpl	]s
	bra	:players
:score	ldx	#2
]sc	lda	>G_SCORE1,x
	sta	|SH_HUD,x
	sta	>SCORE_LO,x
	dex
	bpl	]sc
	rep	#$30
	jsr	DrawScore
	sep	#$30
* num_players ($4E70): 0 shows 1UP only. Nonzero shows 2UP and P2's score.
:players	lda	>G_PLAYERS
	cmp	|SH_HUD+9
	beq	:p2same
	sta	|SH_HUD+9
	cmp	#0
	beq	:p2hide
	bra	:p2draw
:p2hide	rep	#$30
	jsr	Hide2UP
	sep	#$30
	bra	:hi
:p2same	lda	|SH_HUD+9
	beq	:hi
	ldx	#2
]p2	lda	>G_SCORE2,x
	cmp	|SH_HUD+10,x
	bne	:p2draw
	dex
	bpl	]p2
	bra	:hi
:p2draw	ldx	#2
]p2c	lda	>G_SCORE2,x
	sta	|SH_HUD+10,x
	sta	>SCORE2_LO,x
	dex
	bpl	]p2c
	rep	#$30
	jsr	DrawScore2
	sep	#$30
:hi	ldx	#2
]h	lda	>G_HISCORE,x
	cmp	|SH_HUD+3,x
	bne	:hisc
	dex
	bpl	]h
	bra	:lives
:hisc	ldx	#2
]hc	lda	>G_HISCORE,x
	sta	|SH_HUD+3,x
	sta	>HISCORE_LO,x
	dex
	bpl	]hc
	rep	#$30
	jsr	DrawHiscore
	sep	#$30
* The gutter holds four icons.
:lives	lda	>G_LIVES
	cmp	#5
	bcc	:lv
	lda	#4
:lv	cmp	|SH_HUD+6
	beq	:level
	sta	|SH_HUD+6
	sta	>LIVES
	rep	#$30
	lda	#HUD_LIVES_X
	ldx	#HUD_LIVES_Y
	ldy	#4*HUD_LIVES_DX
	jsr	ClearHud
	jsr	DrawLives
	sep	#$30
:level	lda	>G_LEVEL
	cmp	|SH_HUD+7
	beq	:credit
	sta	|SH_HUD+7
	sta	>LEVEL
	rep	#$30
	lda	#HUD_FRUIT_X
	ldx	#HUD_FRUIT_Y
	ldy	#FRUIT_ROW_WIDE*SPR_CELL_W
	jsr	ClearHud
	lda	#HUD_FRUIT_X
	ldx	#HUD_FRUIT_Y+SPR_CELL_H
	ldy	#FRUIT_ROW_WIDE*SPR_CELL_W
	jsr	ClearHud
	jsr	DrawFruitRow
	sep	#$30
* show_credits writes the bottom chrome, which LowerTiles drops.
:credit	lda	>G_CREDITS
	cmp	|SH_HUD+8
	beq	:done
	sta	|SH_HUD+8
	sta	>CREDITS
	rep	#$30
	jsr	DrawCredits
:done	plp
	jmp	UpdatePlayerLabels


* Display the last seven bonus items (including repeats) in two rows.
* The arcade clamps the fruit display to the 19th board.
DrawFruitRow
	lda	>G_LEVEL
	and	#$00FF
	inc
	cmp	#20
	bcc	:limit
	lda	#19
:limit	stz	<R_IDX
	cmp	#FRUIT_ROW_MAX+1
	bcc	:count
	sec
	sbc	#FRUIT_ROW_MAX
	sta	<R_IDX
	lda	#FRUIT_ROW_MAX
:count	sta	<R_ACT
	stz	<R_TMP
	lda	#FRUIT_ROW_X
	sta	<R_X
	lda	#HUD_FRUIT_Y
	sta	<R_Y
]f	jsr	ScreenXY
	ldx	<R_IDX
	lda	|FruitPoses,x
	and	#$00FF
	asl
	asl
	tax
	inc	<R_IDX
	phb
	sep	#$20
	lda	#BANK_SHR
	pha
	plb
	rep	#$30
	ldy	<R_DEST
	jsr	SpriteBlitGo
	plb
	lda	<R_X
	sec
	sbc	#SPR_CELL_W
	sta	<R_X
	inc	<R_TMP
	lda	<R_TMP
	cmp	#FRUIT_ROW_WIDE
	bne	:next
	lda	#FRUIT_ROW_X
	sta	<R_X
	lda	<R_Y
	clc
	adc	#SPR_CELL_H
	sta	<R_Y
:next	lda	<R_TMP
	cmp	<R_ACT
	bcc	]f
	rts

* Clear one sprite-cell-high band of the SHR: A = x, X = y, Y = width
* in pixels (all even).
ClearHud
	php
	rep	#$30
	sty	<R_TMP
	lsr	<R_TMP			; bytes per row
	sta	<R_X
	stx	<R_Y
	jsr	ScreenXY
	lda	#SPR_CELL_H
	sta	<R_ROW
	phb
	sep	#$20
	lda	#BANK_SHR
	pha
	plb
	rep	#$20
]r	ldy	<R_DEST
	ldx	<R_TMP
	sep	#$20
	lda	#0
]b	sta	$2000,y
	iny
	dex
	bne	]b
	rep	#$20
	lda	<R_DEST
	clc
	adc	#S_SHR
	sta	<R_DEST
	dec	<R_ROW
	bne	]r
	plb
	plp
	rts

* Adapter state, read with absolute addressing in the program bank.
LowerDP	dw	0	; lower.bin's direct page, bank $00

RackMute	db	0
* Strobed key (uppercase ASCII) and KEYMOD bit 4 from that press.
* Held-key polling happens after the strobe is clear.
TitleKey	db	0		; raw dismissal key with strobe bit set
KeyAscii	db	0
KeySource	db	0		; 0 main, $10 keypad, $80 mode command
KeyNow	db	0		; key held this frame
DirLatch	db	$0F		; IN0 direction bits remembered across skipped reads
DirHold	db	0		; last frame did not steer; keep DirLatch if centered
SH_HUD	ds	16	; score1 x3, hiscore x3, lives, level, credits, players, score2 x3, labels x2
SH_GLYPH	ds	48	; two words per BCD byte, indexed like SCORE_LO
SH_ART	ds	$700	; precolored tile offsets, including row 0
