* Static (inject) host memory map — fixed banks for GSSquared testing.
*   $01 SHR shadow   $02 code   $03 assets   $04/2000 BCK strip
*   $04/A000 work RAM (actors, dirty list, HUD, row tables)
* Work RAM is outside the code bank, as the GS/OS Work segment is, so the
* code may use all of bank $02. Every reference to it is long.
* Include before equates.s in all_lower.s.
*

BUILD_GSOS     equ 0
BANK_SHR       equ $01
SHR_PIXELS     equ $012000
SHR_SCB        equ $019D00
SHR_PALETTE    equ $019E00
BCK_PIXELS     equ $042000
AST_TILES      equ $030000
ACTORS         equ $04A400
* Actor indexing: >ACTORS+field,x with X = index×16 (not $A400+).
DIRTY_COUNT    equ $04A800
DIRTY_LIST     equ $04B000	; 28 x 31 x 2 bytes
FRAME_COUNT    equ $04A900
DEMO_FREEZE    equ $04A904
SCORE_LO       equ $04A908
SCORE_MID      equ $04A909
SCORE_HI       equ $04A90A
HISCORE_LO     equ $04A90B
HISCORE_MID    equ $04A90C
HISCORE_HI     equ $04A90D
LIVES          equ $04A90E
LEVEL          equ $04A90F
CREDITS        equ $04A910	; BCD credits shown in HUD (arcade #4E6E)
SCORE2_LO      equ $04A911	; P2 score, BCD lo/mid/hi (arcade #4E84)
SCORE2_MID     equ $04A912
SCORE2_HI      equ $04A913
ROW_ADDR       equ $04AB00
ROW_BCK        equ $04AD00
