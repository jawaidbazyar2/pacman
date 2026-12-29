* Pac-Man on the Apple IIgs. Host and renderer constants.

* Soft-switches via Mega II banks ($E0/$E1). VBL is $E1/C019.
NEWVIDEO       equ $E0C029
LANGSEL        equ $E0C02B	; bit 4 selects 50 Hz
SHADOW         equ $E0C035
SPEED          equ $E0C036	; bit 7 enables the fast CPU clock
MOTOROFF       equ $E0C0E8	; release the slot 6 motor latch
RDVBLBAR       equ $E1C019
KBD            equ $E0C000	; bit7=strobe; 0–6=key
KBDSTRB        equ $E0C010	; read: clear strobe; bit7=AKD (IIe/IIgs); 0–6=key
KEYMOD         equ $E0C025	; bit 7 Open Apple, bit 4 keypad on the strobed key
KEYMOD_PAD     equ $10
KEYMOD_CTRL    equ $02
VGCINT         equ $E0C023	; scan line, one second, external
KMSTATUS       equ $E0C027	; ADB mouse, response and keyboard
VERTCNT        equ $E0C02E	; bits 8..1 of the vertical counter
VGCACK         equ $E0C032	; write zero to bit 5 to clear scan line
INTEN          equ $E0C041	; Mega II VBL, quarter second and mouse
PDL0           equ $E0C064	; bit 7 set while the horizontal timer runs
PDL1           equ $E0C065	; vertical timer
PTRIG          equ $E0C070	; strobe all paddle timers
INTMGRV        equ $E10010	; native interrupt manager JML
BORDCOLOR      equ $E0C034	; low nibble = border
TXTCLR         equ $E0C050
* Sound GLU (the DOC's window). SOUNDCTL: bit 7 busy, bit 6 RAM (vs
* registers), bit 5 auto-increment, bits 3-0 amplifier (write-only,
* read back as $F). A mode write copies the Control Panel nibble at
* SYS_VOL so the store does not change the amplifier.
SOUNDCTL       equ $E0C03C
SOUNDDATA      equ $E0C03D
SOUNDADRL      equ $E0C03E
SOUNDADRH      equ $E0C03F
SYS_VOL        equ $E100CA	; the system volume, low nibble (Control Panel)

* MainLoop phase border colors (classic 16). Width on screen is time at
* 2.8 MHz. Neighbors in time stay far apart in this palette so they do
* not blend (orange beside red reads as yellow).
* Erase, draw and sort are painted inside those routines. The lowered
* loop (lower_host.s) paints the rest at each phase boundary.
* Black is WaitVBL slack: no black on the visible frame means the work
* ran through the whole scan.
BRD_ERASE      equ $03		; purple — EraseAllSprites
BRD_TILES      equ $0E		; aqua — LowerApplyTiles (dirty cells or full maze)
BRD_DRAW       equ $0C		; green — DrawAllSprites
BRD_COPY       equ $07		; light blue — CopySpritePos
BRD_TICK       equ $09		; orange — CallFrame / FrameTick (game logic)
BRD_SOUND      equ $01		; deep red — LowerSound (DOC register update)
BRD_DIFF       equ $05		; gray — LowerTiles (video and color RAM diff)
BRD_ACTOR      equ $06		; medium blue — LowerSprites (publish actors)
BRD_HUD        equ $0B		; pink — LowerHud
BRD_SORT       equ $0D		; yellow — SortActorsByY
BRD_VBL        equ $00		; black — WaitVBL slack
BRD_FREEZE     equ $0F		; white — DEMO_FREEZE (held across the wait)

SHR_PIXEL_BYTES equ 32000
* Strides (bytes/row). SHR is full 320-wide; BCK is PF strip (S_BCK).
S_SHR          equ 160
S_BCK          equ 90		; 180 px, includes the sprite overhang on both sides
SHR_ROW_BYTES  equ S_SHR	; alias

PF_ORIGIN_X    equ 76
PF_ORIGIN_Y    equ 7
PF_TILE_W      equ 6
PF_TILE_H      equ 6
PF_COLS        equ 28
PF_ROWS        equ 31
PF_PIX_W       equ 168
PF_PIX_H       equ 186

SPR_CELL_W     equ 14
SPR_CELL_H     equ 12
SPR_ART_W      equ 12
SPR_ART_H      equ 12
SPR_BYTES_ROW  equ 7
SPR_BYTES      equ 84
* Center sprite cell on a 6×6 tile. Art is centered in the 14-wide cell
* (opaque ~cols 2–11); -4/-3 lines that band up with the 6px path.
* Merlin cannot fold negative equates into #imm expressions — use bases.
SPR_BASE_X     equ 72		; PF_ORIGIN_X - 4
SPR_BASE_Y     equ 4		; PF_ORIGIN_Y - 3
* Last legal sprite top Y for a full 12-row blit (rows Y..Y+11 ≤ 199).
* Y ≥ SPR_Y_LIMIT → FLAG_NODRAW. Past this, unrolled sta $2000,y with
* DBR=$01 walks into SCB/palette and then $C0xx soft-switches (disk motor).
SPR_Y_LIMIT    equ 189		; 200 - SPR_CELL_H
* BCK origin = sprite base so 14×12 erase never indexes before the strip.
* BCK_PIXELS itself is defined by mem_static.s / GS/OS BCK segment.
BCK_ORIGIN_X   equ SPR_BASE_X
BCK_ORIGIN_Y   equ 0		; row index = screen Y (ROW_BCK)
BCK_CLEAR_BYTES equ 200*S_BCK	; rows 0..199 × stride (InitPlayfield zeros)
NUM_SPRITES    equ 64
NUM_GHOSTS     equ 4		; Blinky / Pinky / Inky / Clyde (rails)
NUM_ACTORS     equ 6		; ghosts + fruit + Pac-Man
ACT_SIZE       equ 16
ACT_X          equ 0		; new X (LowerSprites writes; DrawSprite reads)
ACT_Y          equ 2		; new Y
ACT_OX         equ 4		; old X (CopySpritePos / Y-sort)
ACT_OY         equ 6		; old Y (Y-sort before WaitVBL)
ACT_SPR        equ 8
ACT_FLAGS      equ 9
ACT_DEST       equ 12		; SHR offset cached at DrawSprite
ACT_BDEST      equ 14		; BCK offset cached at DrawSprite (EraseSprite)
FLAG_DRAWN     equ $01
FLAG_NODRAW    equ $02		; skip DrawSprite (inactive fruit, tunnel / Y clip)
* Side HUD — the 76px gutters either side of the 168px playfield (§1 design).
* Glyphs are 6×6 tiles blitted at absolute screen XY (SHR only: sprites never
* reach the gutters, so the BCK strip needs no HUD copy). X must stay even.
HUD_GLYPH_W    equ 6		; glyph advance = tile width
HUD_SCORE_DIGITS equ 6		; 3 BCD bytes × 2 digits
HUD_BLANK_LEAD equ 4		; leading zeros blanked (arcade j_2ace C=#04)
HUD_1UP_X      equ 8
HUD_1UP_Y      equ 4
HUD_SCORE_X    equ 8
HUD_SCORE_Y    equ 12
* 2UP sits under player 1, same 8px label-to-digits pitch. A one-player
* game leaves this band empty (lives stay at HUD_LIVES_Y).
HUD_2UP_X      equ 8
HUD_2UP_Y      equ 20
HUD_SCORE2_X   equ 8
HUD_SCORE2_Y   equ 28
* SCORE2_LO is the first byte after CREDITS. DrawScoreBCD indexes it
* from SCORE_LO.
SCORE2_OFF     equ 9
HUD_LIVES_X    equ 8
HUD_LIVES_Y    equ 40
HUD_LIVES_DX   equ 14		; one sprite cell per life icon
HUD_HS_LABEL_X equ 248
HUD_HS_LABEL_Y equ 4
HUD_HISCORE_X  equ 248
HUD_HISCORE_Y  equ 12
HUD_FRUIT_X    equ 252
HUD_FRUIT_Y    equ 28
HUD_CREDIT_X   equ 8		; CREDIT nn / FREE PLAY, under the life icons
HUD_CREDIT_Y   equ 58
HUD_PAUSED_Y   equ HUD_CREDIT_Y+8
TEXT_DIGIT0    equ $30		; '0' in the text font (credit digits)
* KBD codes after AND #$7F (HandleKey strips the strobe bit)
KEY_ESC        equ $1B		; Escape ($9B with bit7)
KEY_Q          equ $51		; 'Q'
KEY_A          equ $41		; 'A'
KEY_Z          equ $5A		; 'Z'
KEY_LEFT       equ $08		; ← ($88 with bit7)
KEY_RIGHT      equ $15		; → ($95 with bit7)

TILE_EMPTY     equ $40
TILE_DIGIT0    equ $00
FLASH_BANK     equ $1F
WALL_PEN       equ 4
