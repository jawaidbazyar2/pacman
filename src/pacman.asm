; Pac-Man Z80 program | sjasmplus
; Adapted from http://cubeman.org/arcade-source/pacman.asm
; Original addresses are shown in the right margin.
        org     #0000
;; 4e66 last state coin inputs shifted left by 1
;; 4e6b #coins per #credits
;; 4e6c #left over coins (partial credits)
;; 4e6d	#credits per #coins
;; 4e6e #credits
;; 4e6f #lives per game

;; 4e80-4e83 P1 score
;; 4e84-4e87 P2 score
;; 4e88-4e8b High score

;; 4370 #players (0=1, 1=2)


reset:
        di                              ; @0000  Disable interrupts
        ld      a,#3f                   ; @0001
        ld      i,a                     ; @0003  Interrupt page = 0x3f
        jp      #230b                   ; @0005  Run startup tests

;; Fill "hl" to "hl+b" with "a"
        ld      (hl),a                  ; @0008
        inc     hl                      ; @0009
        djnz    #0008                   ; @000A  (-4)
        ret                             ; @000C
        jp      #070e                   ; @000D

;; hl = hl + a, (hl) -> a
        add     a,l                     ; @0010
        ld      l,a                     ; @0011
        ld      a,#00                   ; @0012
        adc     a,h                     ; @0014
        ld      h,a                     ; @0015
        ld      a,(hl)                  ; @0016
        ret                             ; @0017

;; Some sort of table lookup
;; hl = hl + 2*b,  (hl) -> e, (++hl) -> d, de -> hl
;; (Used to add up scores!)
        ld      a,b                     ; @0018  b -> a
        add     a,a                     ; @0019  2*a -> a
        rst     #10                     ; @001A
        ld      e,a                     ; @001B
        inc     hl                      ; @001C
        ld      d,(hl)                  ; @001D
        ex      de,hl                   ; @001E
        ret                             ; @001F

        pop     hl                      ; @0020
        add     a,a                     ; @0021
        rst     #10                     ; @0022
        ld      e,a                     ; @0023
        inc     hl                      ; @0024
        ld      d,(hl)                  ; @0025
        ex      de,hl                   ; @0026
        jp      (hl)                    ; @0027

        pop     hl                      ; @0028
        ld      b,(hl)                  ; @0029
        inc     hl                      ; @002A
        ld      c,(hl)                  ; @002B
        inc     hl                      ; @002C
        push    hl                      ; @002D
        jr      #0042                   ; @002E  (18)

        ld      de,#4c90                ; @0030
        ld      b,#10                   ; @0033
        jp      #0051                   ; @0035

;; Loop waiting for interrupt?

rst38:
        xor     a                       ; @0038
        ld      (#5000),a               ; @0039
        ld      (#5007),a               ; @003C
        jp      #0038                   ; @003F

;; Weird routine
;; (#4c80) spins through 4cc0 to 4cff
;; bc -> ((#4c80)),  (#4c80++)
        ld      hl,(#4c80)              ; @0042
        ld      (hl),b                  ; @0045
        inc     l                       ; @0046
        ld      (hl),c                  ; @0047
        inc     l                       ; @0048
        jr      nz,#004d                ; @0049  (2)
        ld      l,#c0                   ; @004B
        ld      (#4c80),hl              ; @004D
        ret                             ; @0050

;; Jump from rst 0x30
        ld      a,(de)                  ; @0051
        and     a                       ; @0052
        jr      z,#005b                 ; @0053  (6)
        inc     e                       ; @0055
        inc     e                       ; @0056
        inc     e                       ; @0057
        djnz    #0051                   ; @0058  (-9)
        ret                             ; @005A

        pop     hl                      ; @005B
        ld      b,#03                   ; @005C
        ld      a,(hl)                  ; @005E
        ld      (de),a                  ; @005F
        inc     hl                      ; @0060
        inc     e                       ; @0061
        djnz    #005e                   ; @0062  (-6)
        jp      (hl)                    ; @0064
        jp      #202d                   ; @0065
        nop                             ; @0068
        ld      bc,#0302                ; @0069
        inc     b                       ; @006C
        dec     b                       ; @006D
        ld      b,#07                   ; @006E
        ex      af,af'                  ; @0070
        add     hl,bc                   ; @0071
        ld      a,(bc)                  ; @0072
        dec     bc                      ; @0073
        inc     c                       ; @0074
        dec     c                       ; @0075
        ld      c,#0f                   ; @0076
        djnz    #008b                   ; @0078  (17)
        ld      (de),a                  ; @007A
        inc     de                      ; @007B
        inc     d                       ; @007C
        ld      bc,#0403                ; @007D
        ld      b,#07                   ; @0080
        ex      af,af'                  ; @0082
        add     hl,bc                   ; @0083
        ld      a,(bc)                  ; @0084
        dec     bc                      ; @0085
        inc     c                       ; @0086
        dec     c                       ; @0087
        ld      c,#0f                   ; @0088
        djnz    #009d                   ; @008A  (17)
        inc     d                       ; @008C

;; Non-test mode interrupt routine

interrupt:
        push    af                      ; @008D
        ld      (#50c0),a               ; @008E  Kick watchdog
        xor     a                       ; @0091
        ld      (#5000),a               ; @0092  Disable interrupts (hardware)
        di                              ; @0095  Disable interrupts (CPU)
        push    bc                      ; @0096
        push    de                      ; @0097
        push    hl                      ; @0098
        push    ix                      ; @0099
        push    iy                      ; @009B

        ld      hl,#4e8c                ; @009D  Write freq/volume for sound regs
        ld      de,#5050                ; @00A0
        ld      bc,#0010                ; @00A3
        ldir                            ; @00A6

        ld      a,(#4ecc)               ; @00A8  Useless read
        and     a                       ; @00AB

;; Write sound waveforms
        ld      a,(#4ecf)               ; @00AC
        jr      nz,#00b4                ; @00AF  (3)
        ld      a,(#4e9f)               ; @00B1
        ld      (#5045),a               ; @00B4
        ld      a,(#4edc)               ; @00B7
        and     a                       ; @00BA
        ld      a,(#4edf)               ; @00BB
        jr      nz,#00c3                ; @00BE  (3)
        ld      a,(#4eaf)               ; @00C0
        ld      (#504a),a               ; @00C3
        ld      a,(#4eec)               ; @00C6
        and     a                       ; @00C9
        ld      a,(#4eef)               ; @00CA
        jr      nz,#00d2                ; @00CD  (3)
        ld      a,(#4ebf)               ; @00CF
        ld      (#504f),a               ; @00D2

        ld      hl,#4c02                ; @00D5
        ld      de,#4c22                ; @00D8
        ld      bc,#001c                ; @00DB
        ldir                            ; @00DE

        ld      ix,#4c20                ; @00E0
        ld      a,(ix+#02)              ; @00E4
        rlca                            ; @00E7
        rlca                            ; @00E8
        ld      (ix+#02),a              ; @00E9
        ld      a,(ix+#04)              ; @00EC
        rlca                            ; @00EF
        rlca                            ; @00F0
        ld      (ix+#04),a              ; @00F1
        ld      a,(ix+#06)              ; @00F4
        rlca                            ; @00F7
        rlca                            ; @00F8
        ld      (ix+#06),a              ; @00F9
        ld      a,(ix+#08)              ; @00FC
        rlca                            ; @00FF
        rlca                            ; @0100
        ld      (ix+#08),a              ; @0101
        ld      a,(ix+#0a)              ; @0104
        rlca                            ; @0107
        rlca                            ; @0108
        ld      (ix+#0a),a              ; @0109
        ld      a,(ix+#0c)              ; @010C
        rlca                            ; @010F
        rlca                            ; @0110
        ld      (ix+#0c),a              ; @0111
        ld      a,(#4dd1)               ; @0114
        cp      #01                     ; @0117
        jr      nz,#0153                ; @0119  (56)
        ld      ix,#4c20                ; @011B
        ld      a,(#4da4)               ; @011F
        add     a,a                     ; @0122
        ld      e,a                     ; @0123
        ld      d,#00                   ; @0124
        add     ix,de                   ; @0126
        ld      hl,(#4c24)              ; @0128
        ld      de,(#4c34)              ; @012B
        ld      a,(ix+#00)              ; @012F
        ld      (#4c24),a               ; @0132
        ld      a,(ix+#01)              ; @0135
        ld      (#4c25),a               ; @0138
        ld      a,(ix+#10)              ; @013B
        ld      (#4c34),a               ; @013E
        ld      a,(ix+#11)              ; @0141
        ld      (#4c35),a               ; @0144
        ld      (ix+#00),l              ; @0147
        ld      (ix+#01),h              ; @014A
        ld      (ix+#10),e              ; @014D
        ld      (ix+#11),d              ; @0150
        ld      a,(#4da6)               ; @0153
        and     a                       ; @0156
        jp      z,#0176                 ; @0157
        ld      bc,(#4c22)              ; @015A
        ld      de,(#4c32)              ; @015E
        ld      hl,(#4c2a)              ; @0162
        ld      (#4c22),hl              ; @0165
        ld      hl,(#4c3a)              ; @0168
        ld      (#4c32),hl              ; @016B
        ld      (#4c2a),bc              ; @016E
        ld      (#4c3a),de              ; @0172
        ld      hl,#4c22                ; @0176
        ld      de,#4ff2                ; @0179
        ld      bc,#000c                ; @017C
        ldir                            ; @017F
        ld      hl,#4c32                ; @0181
        ld      de,#5062                ; @0184
        ld      bc,#000c                ; @0187
        ldir                            ; @018A
        call    #01dc                   ; @018C
        call    #0221                   ; @018F
        call    #03c8                   ; @0192
        ld      a,(#4e00)               ; @0195
        and     a                       ; @0198
        jr      z,#01ad                 ; @0199  (18)
        call    #039d                   ; @019B
        call    #1490                   ; @019E
        call    #141f                   ; @01A1
        call    #0267                   ; @01A4
        call    #02ad                   ; @01A7
        call    #02fd                   ; @01AA
        ld      a,(#4e00)               ; @01AD
        dec     a                       ; @01B0
        jr      nz,#01b9                ; @01B1  (6)
        ld      (#4eac),a               ; @01B3
        ld      (#4ebc),a               ; @01B6
        call    #2d0c                   ; @01B9
        call    #2cc1                   ; @01BC
        pop     iy                      ; @01BF
        pop     ix                      ; @01C1
        pop     hl                      ; @01C3
        pop     de                      ; @01C4
        pop     bc                      ; @01C5
        ld      a,(#4e00)               ; @01C6
        and     a                       ; @01C9
        jr      z,#01d4                 ; @01CA  (8)

        ld      a,(#5040)               ; @01CC  Check test switch
        and     #10                     ; @01CF
        jp      z,#0000                 ; @01D1  Reset if test

        ld      a,#01                   ; @01D4  Enable interrupts (hardware)
        ld      (#5000),a               ; @01D6
        ei                              ; @01D9  Enable interrupts (CPU)
        pop     af                      ; @01DA
        ret                             ; @01DB

        ld      hl,#4c84                ; @01DC
        inc     (hl)                    ; @01DF
        inc     hl                      ; @01E0
        dec     (hl)                    ; @01E1
        inc     hl                      ; @01E2
        ld      de,#0219                ; @01E3
        ld      bc,#0401                ; @01E6
        inc     (hl)                    ; @01E9
        ld      a,(hl)                  ; @01EA
        and     #0f                     ; @01EB
        ex      de,hl                   ; @01ED
        cp      (hl)                    ; @01EE
        jr      nz,#0204                ; @01EF  (19)
        inc     c                       ; @01F1
        ld      a,(de)                  ; @01F2
        add     a,#10                   ; @01F3
        and     #f0                     ; @01F5
        ld      (de),a                  ; @01F7
        inc     hl                      ; @01F8
        cp      (hl)                    ; @01F9
        jr      nz,#0204                ; @01FA  (8)
        inc     c                       ; @01FC
        ex      de,hl                   ; @01FD
        ld      (hl),#00                ; @01FE
        inc     hl                      ; @0200
        inc     de                      ; @0201
        djnz    #01e9                   ; @0202  (-27)
        ld      hl,#4c8a                ; @0204
        ld      (hl),c                  ; @0207
        inc     l                       ; @0208
        ld      a,(hl)                  ; @0209
        add     a,a                     ; @020A
        add     a,a                     ; @020B
        add     a,(hl)                  ; @020C
        inc     a                       ; @020D
        ld      (hl),a                  ; @020E
        inc     l                       ; @020F
        ld      a,(hl)                  ; @0210
        add     a,a                     ; @0211
        add     a,(hl)                  ; @0212
        add     a,a                     ; @0213
        add     a,a                     ; @0214
        add     a,(hl)                  ; @0215
        inc     a                       ; @0216
        ld      (hl),a                  ; @0217
        ret                             ; @0218

        ld      b,#a0                   ; @0219
        ld      a,(bc)                  ; @021B
        ld      h,b                     ; @021C
        ld      a,(bc)                  ; @021D
        ld      h,b                     ; @021E
        ld      a,(bc)                  ; @021F
        and     b                       ; @0220
        ld      hl,#4c90                ; @0221
        ld      a,(#4c8a)               ; @0224
        ld      c,a                     ; @0227
        ld      b,#10                   ; @0228
        ld      a,(hl)                  ; @022A
        and     a                       ; @022B
        jr      z,#025d                 ; @022C  (47)
        and     #c0                     ; @022E
        rlca                            ; @0230
        rlca                            ; @0231
        cp      c                       ; @0232
        jr      nc,#025d                ; @0233  (40)
        dec     (hl)                    ; @0235
        ld      a,(hl)                  ; @0236
        and     #3f                     ; @0237
        jr      nz,#025d                ; @0239  (34)
        ld      (hl),a                  ; @023B
        push    bc                      ; @023C
        push    hl                      ; @023D
        inc     l                       ; @023E
        ld      a,(hl)                  ; @023F
        inc     l                       ; @0240
        ld      b,(hl)                  ; @0241
        ld      hl,#025b                ; @0242
        push    hl                      ; @0245
        rst     #20                     ; @0246
        sub     h                       ; @0247
        ex      af,af'                  ; @0248
        and     e                       ; @0249
        ld      b,#8e                   ; @024A
        dec     b                       ; @024C
        ld      (hl),d                  ; @024D
        ld      (de),a                  ; @024E
        nop                             ; @024F
        djnz    #025d                   ; @0250  (11)
        djnz    #02b7                   ; @0252  (99)
        ld      (bc),a                  ; @0254
        dec     hl                      ; @0255
        ld      hl,#21f0                ; @0256
        cp      c                       ; @0259
        ld      (#c1e1),hl              ; @025A
        inc     l                       ; @025D
        inc     l                       ; @025E
        inc     l                       ; @025F
        djnz    #022a                   ; @0260  (-56)
        ret                             ; @0262

        rst     #28                     ; @0263
        inc     e                       ; @0264
        add     a,(hl)                  ; @0265
        ret                             ; @0266

        ld      a,(#4e6e)               ; @0267
        cp      #99                     ; @026A
        rla                             ; @026C
        ld      (#5006),a               ; @026D
        rra                             ; @0270
        ret     nc                      ; @0271

;; Check/debounce coin inputs
        ld      a,(#5000)               ; @0272
        ld      b,a                     ; @0275
        rlc     b                       ; @0276
        ld      a,(#4e66)               ; @0278
        rla                             ; @027B
        and     #0f                     ; @027C
        ld      (#4e66),a               ; @027E
        sub     #0c                     ; @0281
        call    z,#02df                 ; @0283  Add Coin
        rlc     b                       ; @0286
        ld      a,(#4e67)               ; @0288
        rla                             ; @028B
        and     #0f                     ; @028C
        ld      (#4e67),a               ; @028E
        sub     #0c                     ; @0291
        jp      nz,#029a                ; @0293
        ld      hl,#4e69                ; @0296
        inc     (hl)                    ; @0299
        rlc     b                       ; @029A
        ld      a,(#4e68)               ; @029C
        rla                             ; @029F
        and     #0f                     ; @02A0
        ld      (#4e68),a               ; @02A2
        sub     #0c                     ; @02A5
        ret     nz                      ; @02A7

        ld      hl,#4e69                ; @02A8
        inc     (hl)                    ; @02AB
        ret                             ; @02AC

        ld      a,(#4e69)               ; @02AD
        and     a                       ; @02B0
        ret     z                       ; @02B1

        ld      b,a                     ; @02B2
        ld      a,(#4e6a)               ; @02B3
        ld      e,a                     ; @02B6
        cp      #00                     ; @02B7
        jp      nz,#02c4                ; @02B9
        ld      a,#01                   ; @02BC
        ld      (#5007),a               ; @02BE
        call    #02df                   ; @02C1
        ld      a,e                     ; @02C4
        cp      #08                     ; @02C5
        jp      nz,#02ce                ; @02C7
        xor     a                       ; @02CA
        ld      (#5007),a               ; @02CB
        inc     e                       ; @02CE
        ld      a,e                     ; @02CF
        ld      (#4e6a),a               ; @02D0
        sub     #10                     ; @02D3
        ret     nz                      ; @02D5

        ld      (#4e6a),a               ; @02D6
        dec     b                       ; @02D9
        ld      a,b                     ; @02DA
        ld      (#4e69),a               ; @02DB
        ret                             ; @02DE

;; Coins -> credits routine
        ld      a,(#4e6b)               ; @02DF  #coins per #credits
        ld      hl,#4e6c                ; @02E2  #leftover coins
        inc     (hl)                    ; @02E5  add 1
        sub     (hl)                    ; @02E6
        ret     nz                      ; @02E7  not enough coins for credit

        ld      (hl),a                  ; @02E8  store leftover coins
        ld      a,(#4e6d)               ; @02E9  #credits per #coins
        ld      hl,#4e6e                ; @02EC  #credits
        add     a,(hl)                  ; @02EF  add # credits
        daa                             ; @02F0
        jp      nc,#02f6                ; @02F1
        ld      a,#99                   ; @02F4
        ld      (hl),a                  ; @02F6  store #credits, max 99
        ld      hl,#4e9c                ; @02F7
        set     1,(hl)                  ; @02FA  set bit 1 of 4e9c
        ret                             ; @02FC

        ld      hl,#4dce                ; @02FD
        inc     (hl)                    ; @0300
        ld      a,(hl)                  ; @0301
        and     #0f                     ; @0302
        jr      nz,#0325                ; @0304  (31)
        ld      a,(hl)                  ; @0306
        rrca                            ; @0307
        rrca                            ; @0308
        rrca                            ; @0309
        rrca                            ; @030A
        ld      b,a                     ; @030B
        ld      a,(#4dd6)               ; @030C
        cpl                             ; @030F
        or      b                       ; @0310
        ld      c,a                     ; @0311
        ld      a,(#4e6e)               ; @0312
        sub     #01                     ; @0315
        jr      nc,#031b                ; @0317  (2)
        xor     a                       ; @0319
        ld      c,a                     ; @031A
        jr      z,#031e                 ; @031B  (1)
        ld      a,c                     ; @031D
        ld      (#5005),a               ; @031E
        ld      a,c                     ; @0321
        ld      (#5004),a               ; @0322
        ld      ix,#43d8                ; @0325
        ld      iy,#43c5                ; @0329
        ld      a,(#4e00)               ; @032D
        cp      #03                     ; @0330
        jp      z,#0344                 ; @0332
        ld      a,(#4e03)               ; @0335
        cp      #02                     ; @0338
        jp      nc,#0344                ; @033A
        call    #0369                   ; @033D
        call    #0376                   ; @0340
        ret                             ; @0343

        ld      a,(#4e09)               ; @0344
        and     a                       ; @0347
        ld      a,(#4dce)               ; @0348
        jp      nz,#0359                ; @034B
        bit     4,a                     ; @034E
        call    z,#0369                 ; @0350
        call    nz,#0383                ; @0353
        jp      #0361                   ; @0356
        bit     4,a                     ; @0359
        call    z,#0376                 ; @035B
        call    nz,#0390                ; @035E
        ld      a,(#4e70)               ; @0361
        and     a                       ; @0364
        call    z,#0390                 ; @0365
        ret                             ; @0368

        ld      (ix+#00),#50            ; @0369
        ld      (ix+#01),#55            ; @036D
        ld      (ix+#02),#31            ; @0371
        ret                             ; @0375

        ld      (iy+#00),#50            ; @0376
        ld      (iy+#01),#55            ; @037A
        ld      (iy+#02),#32            ; @037E
        ret                             ; @0382

        ld      (ix+#00),#40            ; @0383
        ld      (ix+#01),#40            ; @0387
        ld      (ix+#02),#40            ; @038B
        ret                             ; @038F

        ld      (iy+#00),#40            ; @0390
        ld      (iy+#01),#40            ; @0394
        ld      (iy+#02),#40            ; @0398
        ret                             ; @039C

        ld      a,(#4e06)               ; @039D
        sub     #05                     ; @03A0
        ret     c                       ; @03A2

        ld      hl,(#4d08)              ; @03A3
        ld      b,#08                   ; @03A6
        ld      c,#10                   ; @03A8
        ld      a,l                     ; @03AA
        ld      (#4d06),a               ; @03AB
        ld      (#4dd2),a               ; @03AE
        sub     c                       ; @03B1
        ld      (#4d02),a               ; @03B2
        ld      (#4d04),a               ; @03B5
        ld      a,h                     ; @03B8
        add     a,b                     ; @03B9
        ld      (#4d03),a               ; @03BA
        ld      (#4d07),a               ; @03BD
        sub     c                       ; @03C0
        ld      (#4d05),a               ; @03C1
        ld      (#4dd3),a               ; @03C4
        ret                             ; @03C7

        ld      a,(#4e00)               ; @03C8
        rst     #20                     ; @03CB
        call    nc,#fe03                ; @03CC
        inc     bc                      ; @03CF
        push    hl                      ; @03D0
        dec     b                       ; @03D1
        cp      (hl)                    ; @03D2
        ld      b,#3a                   ; @03D3
        ld      bc,#e74e                ; @03D5
        call    c,#0c03                 ; @03D8
        nop                             ; @03DB
        rst     #28                     ; @03DC
        nop                             ; @03DD
        nop                             ; @03DE
        rst     #28                     ; @03DF
        ld      b,#00                   ; @03E0
        rst     #28                     ; @03E2
        ld      bc,#ef00                ; @03E3
        inc     d                       ; @03E6
        nop                             ; @03E7
        rst     #28                     ; @03E8
        jr      #03eb                   ; @03E9  (0)
        rst     #28                     ; @03EB
        inc     b                       ; @03EC
        nop                             ; @03ED
        rst     #28                     ; @03EE
        ld      e,#00                   ; @03EF
        rst     #28                     ; @03F1
        rlca                            ; @03F2
        nop                             ; @03F3
        ld      hl,#4e01                ; @03F4
        inc     (hl)                    ; @03F7
        ld      hl,#5001                ; @03F8
        ld      (hl),#01                ; @03FB
        ret                             ; @03FD

;; Can't find a jump to here?!
        call    #2ba1                   ; @03FE  Write # credits on screen
        ld      a,(#4e6e)               ; @0401
        and     a                       ; @0404
        jr      z,#0413                 ; @0405  No credits -> 0x13
        xor     a                       ; @0407
        ld      (#4e04),a               ; @0408
        ld      (#4e02),a               ; @040B
        ld      hl,#4e00                ; @040E
        inc     (hl)                    ; @0411
        ret                             ; @0412

        ld      a,(#4e02)               ; @0413
        rst     #20                     ; @0416
        ld      e,a                     ; @0417
        inc     b                       ; @0418
        inc     c                       ; @0419
        nop                             ; @041A
        ld      (hl),c                  ; @041B
        inc     b                       ; @041C
        inc     c                       ; @041D
        nop                             ; @041E
        ld      a,a                     ; @041F
        inc     b                       ; @0420
        inc     c                       ; @0421
        nop                             ; @0422
        add     a,l                     ; @0423
        inc     b                       ; @0424
        inc     c                       ; @0425
        nop                             ; @0426
        adc     a,e                     ; @0427
        inc     b                       ; @0428
        inc     c                       ; @0429
        nop                             ; @042A
        sbc     a,c                     ; @042B
        inc     b                       ; @042C
        inc     c                       ; @042D
        nop                             ; @042E
        sbc     a,a                     ; @042F
        inc     b                       ; @0430
        inc     c                       ; @0431
        nop                             ; @0432
        and     l                       ; @0433
        inc     b                       ; @0434
        inc     c                       ; @0435
        nop                             ; @0436
        or      e                       ; @0437
        inc     b                       ; @0438
        inc     c                       ; @0439
        nop                             ; @043A
        cp      c                       ; @043B
        inc     b                       ; @043C
        inc     c                       ; @043D
        nop                             ; @043E
        cp      a                       ; @043F
        inc     b                       ; @0440
        inc     c                       ; @0441
        nop                             ; @0442
        call    #0c04                   ; @0443
        nop                             ; @0446
        out     (#04),a                 ; @0447
        inc     c                       ; @0449
        nop                             ; @044A
        ret     c                       ; @044B

        inc     b                       ; @044C
        inc     c                       ; @044D
        nop                             ; @044E
        ret     po                      ; @044F

        inc     b                       ; @0450
        inc     c                       ; @0451
        nop                             ; @0452
        inc     e                       ; @0453
        dec     b                       ; @0454
        ld      c,e                     ; @0455
        dec     b                       ; @0456
        ld      d,(hl)                  ; @0457
        dec     b                       ; @0458
        ld      h,c                     ; @0459
        dec     b                       ; @045A
        ld      l,h                     ; @045B
        dec     b                       ; @045C
        ld      a,h                     ; @045D
        dec     b                       ; @045E
        rst     #28                     ; @045F
        nop                             ; @0460
        ld      bc,#01ef                ; @0461
        nop                             ; @0464
        rst     #28                     ; @0465
        inc     b                       ; @0466
        nop                             ; @0467
        rst     #28                     ; @0468
        ld      e,#00                   ; @0469
        ld      c,#0c                   ; @046B
        call    #0585                   ; @046D
        ret                             ; @0470

        ld      hl,#4304                ; @0471
        ld      a,#01                   ; @0474
        call    #05bf                   ; @0476
        ld      c,#0c                   ; @0479
        call    #0585                   ; @047B
        ret                             ; @047E

        ld      c,#14                   ; @047F
        call    #0593                   ; @0481
        ret                             ; @0484

        ld      c,#0d                   ; @0485
        call    #0593                   ; @0487
        ret                             ; @048A

        ld      hl,#4307                ; @048B
        ld      a,#03                   ; @048E
        call    #05bf                   ; @0490
        ld      c,#0c                   ; @0493
        call    #0585                   ; @0495
        ret                             ; @0498

        ld      c,#16                   ; @0499
        call    #0593                   ; @049B
        ret                             ; @049E

        ld      c,#0f                   ; @049F
        call    #0593                   ; @04A1
        ret                             ; @04A4

        ld      hl,#430a                ; @04A5
        ld      a,#05                   ; @04A8
        call    #05bf                   ; @04AA
        ld      c,#0c                   ; @04AD
        call    #0585                   ; @04AF
        ret                             ; @04B2

        ld      c,#33                   ; @04B3
        call    #0593                   ; @04B5
        ret                             ; @04B8

        ld      c,#2f                   ; @04B9
        call    #0593                   ; @04BB
        ret                             ; @04BE

        ld      hl,#430d                ; @04BF
        ld      a,#07                   ; @04C2
        call    #05bf                   ; @04C4
        ld      c,#0c                   ; @04C7
        call    #0585                   ; @04C9
        ret                             ; @04CC

        ld      c,#35                   ; @04CD
        call    #0593                   ; @04CF
        ret                             ; @04D2

        ld      c,#31                   ; @04D3
        jp      #0580                   ; @04D5
        rst     #28                     ; @04D8
        inc     e                       ; @04D9
        ld      de,#120e                ; @04DA
        jp      #0585                   ; @04DD
        ld      c,#13                   ; @04E0
        call    #0585                   ; @04E2
        call    #0879                   ; @04E5
        dec     (hl)                    ; @04E8
        rst     #28                     ; @04E9
        ld      de,#ef00                ; @04EA
        dec     b                       ; @04ED
        ld      bc,#10ef                ; @04EE
        inc     d                       ; @04F1
        rst     #28                     ; @04F2
        inc     b                       ; @04F3
        ld      bc,#013e                ; @04F4
        ld      (#4e14),a               ; @04F7
        xor     a                       ; @04FA
        ld      (#4e70),a               ; @04FB
        ld      (#4e15),a               ; @04FE
        ld      hl,#4332                ; @0501
        ld      (hl),#14                ; @0504
        ld      a,#fc                   ; @0506
        ld      de,#0020                ; @0508
        ld      b,#1c                   ; @050B
        ld      ix,#4040                ; @050D
        ld      (ix+#11),a              ; @0511
        ld      (ix+#13),a              ; @0514
        add     ix,de                   ; @0517
        djnz    #0511                   ; @0519  (-10)
        ret                             ; @051B

        ld      hl,#4da0                ; @051C
        ld      b,#21                   ; @051F
        ld      a,(#4d3a)               ; @0521
        sub     b                       ; @0524
        jr      nz,#052c                ; @0525  (5)
        ld      (hl),#01                ; @0527
        jp      #058e                   ; @0529
        call    #1017                   ; @052C
        call    #1017                   ; @052F
        call    #0e23                   ; @0532
        call    #0c0d                   ; @0535
        call    #0bd6                   ; @0538
        call    #05a5                   ; @053B
        call    #1efe                   ; @053E
        call    #1f25                   ; @0541
        call    #1f4c                   ; @0544
        call    #1f73                   ; @0547
        ret                             ; @054A

        ld      hl,#4da1                ; @054B
        ld      b,#20                   ; @054E
        ld      a,(#4d32)               ; @0550
        jp      #0524                   ; @0553
        ld      hl,#4da2                ; @0556
        ld      b,#22                   ; @0559
        ld      a,(#4d32)               ; @055B
        jp      #0524                   ; @055E
        ld      hl,#4da3                ; @0561
        ld      b,#24                   ; @0564
        ld      a,(#4d32)               ; @0566
        jp      #0524                   ; @0569
        ld      a,(#4dd0)               ; @056C
        ld      b,a                     ; @056F
        ld      a,(#4dd1)               ; @0570
        add     a,b                     ; @0573
        cp      #06                     ; @0574
        jp      z,#058e                 ; @0576
        jp      #052c                   ; @0579
        call    #06be                   ; @057C
        ret                             ; @057F

        ld      a,(#4e75)               ; @0580
        add     a,c                     ; @0583
        ld      c,a                     ; @0584
        ld      b,#1c                   ; @0585
        call    #0042                   ; @0587
        rst     #30                     ; @058A
        ld      c,d                     ; @058B
        ld      (bc),a                  ; @058C
        nop                             ; @058D
        ld      hl,#4e02                ; @058E
        inc     (hl)                    ; @0591
        ret                             ; @0592

        ld      a,(#4e75)               ; @0593
        add     a,c                     ; @0596
        ld      c,a                     ; @0597
        ld      b,#1c                   ; @0598
        call    #0042                   ; @059A
        rst     #30                     ; @059D
        ld      b,l                     ; @059E
        ld      (bc),a                  ; @059F
        nop                             ; @05A0
        call    #058e                   ; @05A1
        ret                             ; @05A4

        ld      a,(#4db5)               ; @05A5
        and     a                       ; @05A8
        ret     z                       ; @05A9

        xor     a                       ; @05AA
        ld      (#4db5),a               ; @05AB
        ld      a,(#4d30)               ; @05AE
        xor     #02                     ; @05B1
        ld      (#4d3c),a               ; @05B3
        ld      b,a                     ; @05B6
        ld      hl,#32ff                ; @05B7
        rst     #18                     ; @05BA
        ld      (#4d26),hl              ; @05BB
        ret                             ; @05BE

        ld      (hl),#b1                ; @05BF
        inc     l                       ; @05C1
        ld      (hl),#b3                ; @05C2
        inc     l                       ; @05C4
        ld      (hl),#b5                ; @05C5
        ld      bc,#001e                ; @05C7
        add     hl,bc                   ; @05CA
        ld      (hl),#b0                ; @05CB
        inc     l                       ; @05CD
        ld      (hl),#b2                ; @05CE
        inc     l                       ; @05D0
        ld      (hl),#b4                ; @05D1
        ld      de,#0400                ; @05D3
        add     hl,de                   ; @05D6
        ld      (hl),a                  ; @05D7
        dec     l                       ; @05D8
        ld      (hl),a                  ; @05D9
        dec     l                       ; @05DA
        ld      (hl),a                  ; @05DB
        and     a                       ; @05DC
        sbc     hl,bc                   ; @05DD
        ld      (hl),a                  ; @05DF
        dec     l                       ; @05E0
        ld      (hl),a                  ; @05E1
        dec     l                       ; @05E2
        ld      (hl),a                  ; @05E3
        ret                             ; @05E4

        ld      a,(#4e03)               ; @05E5
        rst     #20                     ; @05E8
        di                              ; @05E9
        dec     b                       ; @05EA
        dec     de                      ; @05EB
        ld      b,#74                   ; @05EC
        ld      b,#0c                   ; @05EE
        nop                             ; @05F0
        xor     b                       ; @05F1
        ld      b,#cd                   ; @05F2
        and     c                       ; @05F4
        dec     hl                      ; @05F5
        rst     #28                     ; @05F6
        nop                             ; @05F7
        ld      bc,#01ef                ; @05F8
        nop                             ; @05FB
        rst     #28                     ; @05FC
        inc     e                       ; @05FD
        rlca                            ; @05FE
        rst     #28                     ; @05FF
        inc     e                       ; @0600
        dec     bc                      ; @0601
        rst     #28                     ; @0602
        ld      e,#00                   ; @0603
        ld      hl,#4e03                ; @0605
        inc     (hl)                    ; @0608
        ld      a,#01                   ; @0609
        ld      (#4dd6),a               ; @060B
        ld      a,(#4e71)               ; @060E
        cp      #ff                     ; @0611
        ret     z                       ; @0613

        rst     #28                     ; @0614
        inc     e                       ; @0615
        ld      a,(bc)                  ; @0616
        rst     #28                     ; @0617
        rra                             ; @0618
        nop                             ; @0619
        ret                             ; @061A

;; Can't find a jump to here!
;; Display 1/2 player and check start buttons
        call    #2ba1                   ; @061B
        ld      a,(#4e6e)               ; @061E  Credits
        cp      #01                     ; @0621
        ld      b,#09                   ; @0623  MSG #9
        jr      nz,#0629                ; @0625  >2 credits
        ld      b,#08                   ; @0627  MSG #8
        call    #2c5e                   ; @0629
        ld      a,(#4e6e)               ; @062C
        cp      #01                     ; @062F
        ld      a,(#5040)               ; @0631
        jr      z,#0642                 ; @0634  Don't check P2 w/ 1 credit
        bit     6,a                     ; @0636
        jr      nz,#0642                ; @0638  (8)
        ld      a,#01                   ; @063A
        ld      (#4e70),a               ; @063C
        jp      #0649                   ; @063F
        bit     5,a                     ; @0642
        ret     nz                      ; @0644

        xor     a                       ; @0645
        ld      (#4e70),a               ; @0646
        ld      a,(#4e6b)               ; @0649
        and     a                       ; @064C
        jr      z,#0664                 ; @064D  (21)
        ld      a,(#4e70)               ; @064F
        and     a                       ; @0652
        ld      a,(#4e6e)               ; @0653
        jr      z,#065b                 ; @0656  (3)
        add     a,#99                   ; @0658
        daa                             ; @065A
        add     a,#99                   ; @065B
        daa                             ; @065D
        ld      (#4e6e),a               ; @065E
        call    #2ba1                   ; @0661
        ld      hl,#4e03                ; @0664
        inc     (hl)                    ; @0667
        xor     a                       ; @0668
        ld      (#4dd6),a               ; @0669
        inc     a                       ; @066C
        ld      (#4ecc),a               ; @066D
        ld      (#4edc),a               ; @0670
        ret                             ; @0673

        rst     #28                     ; @0674
        nop                             ; @0675
        ld      bc,#01ef                ; @0676
        ld      bc,#02ef                ; @0679
        nop                             ; @067C
        rst     #28                     ; @067D
        ld      (de),a                  ; @067E
        nop                             ; @067F
        rst     #28                     ; @0680
        inc     bc                      ; @0681
        nop                             ; @0682
        rst     #28                     ; @0683
        inc     e                       ; @0684
        inc     bc                      ; @0685
        rst     #28                     ; @0686
        inc     e                       ; @0687
        ld      b,#ef                   ; @0688
        jr      #068c                   ; @068A  (0)
        rst     #28                     ; @068C
        dec     de                      ; @068D
        nop                             ; @068E
        xor     a                       ; @068F
        ld      (#4e13),a               ; @0690
        ld      a,(#4e6f)               ; @0693
        ld      (#4e14),a               ; @0696
        ld      (#4e15),a               ; @0699
        rst     #28                     ; @069C
        ld      a,(de)                  ; @069D
        nop                             ; @069E
        rst     #30                     ; @069F
        ld      d,a                     ; @06A0
        ld      bc,#2100                ; @06A1
        inc     bc                      ; @06A4
        ld      c,(hl)                  ; @06A5
        inc     (hl)                    ; @06A6
        ret                             ; @06A7

        ld      hl,#4e15                ; @06A8
        dec     (hl)                    ; @06AB
        call    #2b6a                   ; @06AC
        xor     a                       ; @06AF
        ld      (#4e03),a               ; @06B0
        ld      (#4e02),a               ; @06B3
        ld      (#4e04),a               ; @06B6
        ld      hl,#4e00                ; @06B9
        inc     (hl)                    ; @06BC
        ret                             ; @06BD

        ld      a,(#4e04)               ; @06BE
        rst     #20                     ; @06C1
        ld      a,c                     ; @06C2
        ex      af,af'                  ; @06C3
        sbc     a,c                     ; @06C4
        ex      af,af'                  ; @06C5
        inc     c                       ; @06C6
        nop                             ; @06C7
        call    #0d08                   ; @06C8
        add     hl,bc                   ; @06CB
        inc     c                       ; @06CC
        nop                             ; @06CD
        ld      b,b                     ; @06CE
        add     hl,bc                   ; @06CF
        inc     c                       ; @06D0
        nop                             ; @06D1
        ld      (hl),d                  ; @06D2
        add     hl,bc                   ; @06D3
        adc     a,b                     ; @06D4
        add     hl,bc                   ; @06D5
        inc     c                       ; @06D6
        nop                             ; @06D7
        jp      nc,#d809                ; @06D8
        add     hl,bc                   ; @06DB
        inc     c                       ; @06DC
        nop                             ; @06DD
        ret     pe                      ; @06DE

        add     hl,bc                   ; @06DF
        inc     c                       ; @06E0
        nop                             ; @06E1
        cp      #09                     ; @06E2
        inc     c                       ; @06E4
        nop                             ; @06E5
        ld      (bc),a                  ; @06E6
        ld      a,(bc)                  ; @06E7
        inc     c                       ; @06E8
        nop                             ; @06E9
        inc     b                       ; @06EA
        ld      a,(bc)                  ; @06EB
        inc     c                       ; @06EC
        nop                             ; @06ED
        ld      b,#0a                   ; @06EE
        inc     c                       ; @06F0
        nop                             ; @06F1
        ex      af,af'                  ; @06F2
        ld      a,(bc)                  ; @06F3
        inc     c                       ; @06F4
        nop                             ; @06F5
        ld      a,(bc)                  ; @06F6
        ld      a,(bc)                  ; @06F7
        inc     c                       ; @06F8
        nop                             ; @06F9
        inc     c                       ; @06FA
        ld      a,(bc)                  ; @06FB
        inc     c                       ; @06FC
        nop                             ; @06FD
        ld      c,#0a                   ; @06FE
        inc     c                       ; @0700
        nop                             ; @0701
        inc     l                       ; @0702
        ld      a,(bc)                  ; @0703
        inc     c                       ; @0704
        nop                             ; @0705
        ld      a,h                     ; @0706
        ld      a,(bc)                  ; @0707
        and     b                       ; @0708
        ld      a,(bc)                  ; @0709
        inc     c                       ; @070A
        nop                             ; @070B
        and     e                       ; @070C
        ld      a,(bc)                  ; @070D
        ld      a,b                     ; @070E
        and     a                       ; @070F
        jr      nz,#0716                ; @0710  (4)
        ld      hl,(#4e0a)              ; @0712
        ld      a,(hl)                  ; @0715
        ld      ix,#0796                ; @0716
        ld      b,a                     ; @071A
        add     a,a                     ; @071B
        add     a,a                     ; @071C
        add     a,b                     ; @071D
        add     a,b                     ; @071E
        ld      e,a                     ; @071F
        ld      d,#00                   ; @0720
        add     ix,de                   ; @0722
        ld      a,(ix+#00)              ; @0724
        add     a,a                     ; @0727
        ld      b,a                     ; @0728
        add     a,a                     ; @0729
        add     a,a                     ; @072A
        ld      c,a                     ; @072B
        add     a,a                     ; @072C
        add     a,a                     ; @072D
        add     a,c                     ; @072E
        add     a,b                     ; @072F
        ld      e,a                     ; @0730
        ld      d,#00                   ; @0731
        ld      hl,#330f                ; @0733
        add     hl,de                   ; @0736
        call    #0814                   ; @0737
        ld      a,(ix+#01)              ; @073A
        ld      (#4db0),a               ; @073D
        ld      a,(ix+#02)              ; @0740
        ld      b,a                     ; @0743
        add     a,a                     ; @0744
        add     a,b                     ; @0745
        ld      e,a                     ; @0746
        ld      d,#00                   ; @0747
        ld      hl,#0843                ; @0749
        add     hl,de                   ; @074C
        call    #083a                   ; @074D
        ld      a,(ix+#03)              ; @0750
        add     a,a                     ; @0753
        ld      e,a                     ; @0754
        ld      d,#00                   ; @0755
        ld      iy,#084f                ; @0757
        add     iy,de                   ; @075B
        ld      l,(iy+#00)              ; @075D
        ld      h,(iy+#01)              ; @0760
        ld      (#4dbb),hl              ; @0763
        ld      a,(ix+#04)              ; @0766
        add     a,a                     ; @0769
        ld      e,a                     ; @076A
        ld      d,#00                   ; @076B
        ld      iy,#0861                ; @076D
        add     iy,de                   ; @0771
        ld      l,(iy+#00)              ; @0773
        ld      h,(iy+#01)              ; @0776
        ld      (#4dbd),hl              ; @0779
        ld      a,(ix+#05)              ; @077C
        add     a,a                     ; @077F
        ld      e,a                     ; @0780
        ld      d,#00                   ; @0781
        ld      iy,#0873                ; @0783
        add     iy,de                   ; @0787
        ld      l,(iy+#00)              ; @0789
        ld      h,(iy+#01)              ; @078C
        ld      (#4d95),hl              ; @078F
        call    #2bea                   ; @0792
        ret                             ; @0795

        inc     bc                      ; @0796
        ld      bc,#0001                ; @0797
        ld      (bc),a                  ; @079A
        nop                             ; @079B
        inc     b                       ; @079C
        ld      bc,#0102                ; @079D
        inc     bc                      ; @07A0
        nop                             ; @07A1
        inc     b                       ; @07A2
        ld      bc,#0203                ; @07A3
        inc     b                       ; @07A6
        ld      bc,#0204                ; @07A7
        inc     bc                      ; @07AA
        ld      (bc),a                  ; @07AB
        dec     b                       ; @07AC
        ld      bc,#0005                ; @07AD
        inc     bc                      ; @07B0
        ld      (bc),a                  ; @07B1
        ld      b,#02                   ; @07B2
        dec     b                       ; @07B4
        ld      bc,#0303                ; @07B5
        inc     bc                      ; @07B8
        ld      (bc),a                  ; @07B9
        dec     b                       ; @07BA
        ld      (bc),a                  ; @07BB
        inc     bc                      ; @07BC
        inc     bc                      ; @07BD
        ld      b,#02                   ; @07BE
        dec     b                       ; @07C0
        ld      (bc),a                  ; @07C1
        inc     bc                      ; @07C2
        inc     bc                      ; @07C3
        ld      b,#02                   ; @07C4
        dec     b                       ; @07C6
        nop                             ; @07C7
        inc     bc                      ; @07C8
        inc     b                       ; @07C9
        rlca                            ; @07CA
        ld      (bc),a                  ; @07CB
        dec     b                       ; @07CC
        ld      bc,#0403                ; @07CD
        inc     bc                      ; @07D0
        ld      (bc),a                  ; @07D1
        dec     b                       ; @07D2
        ld      (bc),a                  ; @07D3
        inc     bc                      ; @07D4
        inc     b                       ; @07D5
        ld      b,#02                   ; @07D6
        dec     b                       ; @07D8
        ld      (bc),a                  ; @07D9
        inc     bc                      ; @07DA
        dec     b                       ; @07DB
        rlca                            ; @07DC
        ld      (bc),a                  ; @07DD
        dec     b                       ; @07DE
        nop                             ; @07DF
        inc     bc                      ; @07E0
        dec     b                       ; @07E1
        rlca                            ; @07E2
        ld      (bc),a                  ; @07E3
        dec     b                       ; @07E4
        ld      (bc),a                  ; @07E5
        inc     bc                      ; @07E6
        dec     b                       ; @07E7
        dec     b                       ; @07E8
        ld      (bc),a                  ; @07E9
        dec     b                       ; @07EA
        ld      bc,#0603                ; @07EB
        rlca                            ; @07EE
        ld      (bc),a                  ; @07EF
        dec     b                       ; @07F0
        ld      (bc),a                  ; @07F1
        inc     bc                      ; @07F2
        ld      b,#07                   ; @07F3
        ld      (bc),a                  ; @07F5
        dec     b                       ; @07F6
        ld      (bc),a                  ; @07F7
        inc     bc                      ; @07F8
        ld      b,#08                   ; @07F9
        ld      (bc),a                  ; @07FB
        dec     b                       ; @07FC
        ld      (bc),a                  ; @07FD
        inc     bc                      ; @07FE
        ld      b,#07                   ; @07FF
        ld      (bc),a                  ; @0801
        dec     b                       ; @0802
        ld      (bc),a                  ; @0803
        inc     bc                      ; @0804
        rlca                            ; @0805
        ex      af,af'                  ; @0806
        ld      (bc),a                  ; @0807
        dec     b                       ; @0808
        ld      (bc),a                  ; @0809
        inc     bc                      ; @080A
        rlca                            ; @080B
        ex      af,af'                  ; @080C
        ld      (bc),a                  ; @080D
        ld      b,#02                   ; @080E
        inc     bc                      ; @0810
        rlca                            ; @0811
        ex      af,af'                  ; @0812
        ld      (bc),a                  ; @0813
        ld      de,#4d46                ; @0814
        ld      bc,#001c                ; @0817
        ldir                            ; @081A
        ld      bc,#000c                ; @081C
        and     a                       ; @081F
        sbc     hl,bc                   ; @0820
        ldir                            ; @0822
        ld      bc,#000c                ; @0824
        and     a                       ; @0827
        sbc     hl,bc                   ; @0828
        ldir                            ; @082A
        ld      bc,#000c                ; @082C
        and     a                       ; @082F
        sbc     hl,bc                   ; @0830
        ldir                            ; @0832
        ld      bc,#000e                ; @0834
        ldir                            ; @0837
        ret                             ; @0839

        ld      de,#4db8                ; @083A
        ld      bc,#0003                ; @083D
        ldir                            ; @0840
        ret                             ; @0842

        inc     d                       ; @0843
        ld      e,#46                   ; @0844
        nop                             ; @0846
        ld      e,#3c                   ; @0847
        nop                             ; @0849
        nop                             ; @084A
        ld      (#0000),a               ; @084B
        nop                             ; @084E
        inc     d                       ; @084F
        ld      a,(bc)                  ; @0850
        ld      e,#0f                   ; @0851
        jr      z,#0869                 ; @0853  (20)
        ld      (#3c19),a               ; @0855
        ld      e,#50                   ; @0858
        jr      z,#08c0                 ; @085A  (100)
        ld      (#3c78),a               ; @085C
        adc     a,h                     ; @085F
        ld      b,(hl)                  ; @0860
        ret     nz                      ; @0861

        inc     bc                      ; @0862
        ld      c,b                     ; @0863
        inc     bc                      ; @0864
        ret     nc                      ; @0865

        ld      (bc),a                  ; @0866
        ld      e,b                     ; @0867
        ld      (bc),a                  ; @0868
        ret     po                      ; @0869

        ld      bc,#0168                ; @086A
        ret     p                       ; @086D

        nop                             ; @086E
        ld      a,b                     ; @086F
        nop                             ; @0870
        ld      bc,#f000                ; @0871
        nop                             ; @0874
        ret     p                       ; @0875

        nop                             ; @0876
        or      h                       ; @0877
        nop                             ; @0878
        ld      hl,#4e09                ; @0879
        xor     a                       ; @087C
        ld      b,#0b                   ; @087D
        rst     #8                      ; @087F
        call    #24c9                   ; @0880
        ld      hl,(#4e73)              ; @0883
        ld      (#4e0a),hl              ; @0886
        ld      hl,#4e0a                ; @0889
        ld      de,#4e38                ; @088C
        ld      bc,#002e                ; @088F
        ldir                            ; @0892
        ld      hl,#4e04                ; @0894
        inc     (hl)                    ; @0897
        ret                             ; @0898

        ld      a,(#4e00)               ; @0899
        dec     a                       ; @089C
        jr      nz,#08a5                ; @089D  (6)
        ld      a,#09                   ; @089F
        ld      (#4e04),a               ; @08A1
        ret                             ; @08A4

        rst     #28                     ; @08A5
        ld      de,#ef00                ; @08A6
        inc     e                       ; @08A9
        add     a,e                     ; @08AA
        rst     #28                     ; @08AB
        inc     b                       ; @08AC
        nop                             ; @08AD
        rst     #28                     ; @08AE
        dec     b                       ; @08AF
        nop                             ; @08B0
        rst     #28                     ; @08B1
        djnz    #08b4                   ; @08B2  (0)
        rst     #28                     ; @08B4
        ld      a,(de)                  ; @08B5
        nop                             ; @08B6
        rst     #30                     ; @08B7
        ld      d,h                     ; @08B8
        nop                             ; @08B9
        nop                             ; @08BA
        rst     #30                     ; @08BB
        ld      d,h                     ; @08BC
        ld      b,#00                   ; @08BD
        ld      a,(#4e72)               ; @08BF
        ld      b,a                     ; @08C2
        ld      a,(#4e09)               ; @08C3
        and     b                       ; @08C6
        ld      (#5003),a               ; @08C7
        jp      #0894                   ; @08CA
        ld      a,(#5000)               ; @08CD
        bit     4,a                     ; @08D0
        jp      nz,#08de                ; @08D2
        ld      hl,#4e04                ; @08D5
        ld      (hl),#0e                ; @08D8
        rst     #28                     ; @08DA
        inc     de                      ; @08DB
        nop                             ; @08DC
        ret                             ; @08DD

        ld      a,(#4e0e)               ; @08DE
        cp      #f4                     ; @08E1
        jr      nz,#08eb                ; @08E3  (6)
        ld      hl,#4e04                ; @08E5
        ld      (hl),#0c                ; @08E8
        ret                             ; @08EA

        call    #1017                   ; @08EB
        call    #1017                   ; @08EE
        call    #13dd                   ; @08F1
        call    #0c42                   ; @08F4
        call    #0e23                   ; @08F7
        call    #0e36                   ; @08FA
        call    #0ac3                   ; @08FD
        call    #0bd6                   ; @0900
        call    #0c0d                   ; @0903
        call    #0e6c                   ; @0906
        call    #0ead                   ; @0909
        ret                             ; @090C

        ld      a,#01                   ; @090D
        ld      (#4e12),a               ; @090F
        call    #2487                   ; @0912
        ld      hl,#4e04                ; @0915
        inc     (hl)                    ; @0918
        ld      a,(#4e14)               ; @0919
        and     a                       ; @091C
        jr      nz,#093e                ; @091D  (31)
        ld      a,(#4e70)               ; @091F
        and     a                       ; @0922
        jr      z,#093e                 ; @0923  (25)
        ld      a,(#4e42)               ; @0925
        and     a                       ; @0928
        jr      z,#093e                 ; @0929  (19)
        ld      a,(#4e09)               ; @092B
        add     a,#03                   ; @092E
        ld      c,a                     ; @0930
        ld      b,#1c                   ; @0931
        call    #0042                   ; @0933
        rst     #28                     ; @0936
        inc     e                       ; @0937
        dec     b                       ; @0938
        rst     #30                     ; @0939
        ld      d,h                     ; @093A
        nop                             ; @093B
        nop                             ; @093C
        ret                             ; @093D

        inc     (hl)                    ; @093E
        ret                             ; @093F

        ld      a,(#4e70)               ; @0940
        and     a                       ; @0943
        jr      z,#094c                 ; @0944  (6)
        ld      a,(#4e42)               ; @0946
        and     a                       ; @0949
        jr      nz,#0961                ; @094A  (21)
        ld      a,(#4e14)               ; @094C
        and     a                       ; @094F
        jr      nz,#096c                ; @0950  (26)
        call    #2ba1                   ; @0952
        rst     #28                     ; @0955
        inc     e                       ; @0956
        dec     b                       ; @0957
        rst     #30                     ; @0958
        ld      d,h                     ; @0959
        nop                             ; @095A
        nop                             ; @095B
        ld      hl,#4e04                ; @095C
        inc     (hl)                    ; @095F
        ret                             ; @0960

        call    #0aa6                   ; @0961
        ld      a,(#4e09)               ; @0964
        xor     #01                     ; @0967
        ld      (#4e09),a               ; @0969
        ld      a,#09                   ; @096C
        ld      (#4e04),a               ; @096E
        ret                             ; @0971

        xor     a                       ; @0972
        ld      (#4e02),a               ; @0973
        ld      (#4e04),a               ; @0976
        ld      (#4e70),a               ; @0979
        ld      (#4e09),a               ; @097C
        ld      (#5003),a               ; @097F
        ld      a,#01                   ; @0982
        ld      (#4e00),a               ; @0984
        ret                             ; @0987

        rst     #28                     ; @0988
        nop                             ; @0989
        ld      bc,#01ef                ; @098A
        ld      bc,#02ef                ; @098D
        nop                             ; @0990
        rst     #28                     ; @0991
        ld      de,#ef00                ; @0992
        inc     de                      ; @0995
        nop                             ; @0996
        rst     #28                     ; @0997
        inc     bc                      ; @0998
        nop                             ; @0999
        rst     #28                     ; @099A
        inc     b                       ; @099B
        nop                             ; @099C
        rst     #28                     ; @099D
        dec     b                       ; @099E
        nop                             ; @099F
        rst     #28                     ; @09A0
        djnz    #09a3                   ; @09A1  (0)
        rst     #28                     ; @09A3
        ld      a,(de)                  ; @09A4
        nop                             ; @09A5
        rst     #28                     ; @09A6
        inc     e                       ; @09A7
        ld      b,#3a                   ; @09A8
        nop                             ; @09AA
        ld      c,(hl)                  ; @09AB
        cp      #03                     ; @09AC
        jr      z,#09b6                 ; @09AE  (6)
        rst     #28                     ; @09B0
        inc     e                       ; @09B1
        dec     b                       ; @09B2
        rst     #28                     ; @09B3
        dec     e                       ; @09B4
        nop                             ; @09B5
        rst     #30                     ; @09B6
        ld      d,h                     ; @09B7
        nop                             ; @09B8
        nop                             ; @09B9
        ld      a,(#4e00)               ; @09BA
        dec     a                       ; @09BD
        jr      z,#09c4                 ; @09BE  (4)
        rst     #30                     ; @09C0
        ld      d,h                     ; @09C1
        ld      b,#00                   ; @09C2
        ld      a,(#4e72)               ; @09C4
        ld      b,a                     ; @09C7
        ld      a,(#4e09)               ; @09C8
        and     b                       ; @09CB
        ld      (#5003),a               ; @09CC
        jp      #0894                   ; @09CF
        ld      a,#03                   ; @09D2
        ld      (#4e04),a               ; @09D4
        ret                             ; @09D7

        rst     #30                     ; @09D8
        ld      d,h                     ; @09D9
        nop                             ; @09DA
        nop                             ; @09DB
        ld      hl,#4e04                ; @09DC
        inc     (hl)                    ; @09DF
        xor     a                       ; @09E0
        ld      (#4eac),a               ; @09E1
        ld      (#4ebc),a               ; @09E4
        ret                             ; @09E7

        ld      c,#02                   ; @09E8
        ld      b,#01                   ; @09EA
        call    #0042                   ; @09EC
        rst     #30                     ; @09EF
        ld      b,d                     ; @09F0
        nop                             ; @09F1
        nop                             ; @09F2
        ld      hl,#0000                ; @09F3
        call    #267e                   ; @09F6
        ld      hl,#4e04                ; @09F9
        inc     (hl)                    ; @09FC
        ret                             ; @09FD

        ld      c,#00                   ; @09FE
        jr      #09ea                   ; @0A00  (-24)
        jr      #09e8                   ; @0A02  (-28)
        jr      #09fe                   ; @0A04  (-8)
        jr      #09e8                   ; @0A06  (-32)
        jr      #09fe                   ; @0A08  (-12)
        jr      #09e8                   ; @0A0A  (-36)
        jr      #09fe                   ; @0A0C  (-16)
        rst     #28                     ; @0A0E
        nop                             ; @0A0F
        ld      bc,#06ef                ; @0A10
        nop                             ; @0A13
        rst     #28                     ; @0A14
        ld      de,#ef00                ; @0A15
        inc     de                      ; @0A18
        nop                             ; @0A19
        rst     #28                     ; @0A1A
        inc     b                       ; @0A1B
        ld      bc,#05ef                ; @0A1C
        ld      bc,#10ef                ; @0A1F
        inc     de                      ; @0A22
        rst     #30                     ; @0A23
        ld      b,e                     ; @0A24
        nop                             ; @0A25
        nop                             ; @0A26
        ld      hl,#4e04                ; @0A27
        inc     (hl)                    ; @0A2A
        ret                             ; @0A2B

        xor     a                       ; @0A2C
        ld      (#4eac),a               ; @0A2D
        ld      (#4ebc),a               ; @0A30
        ld      a,#02                   ; @0A33
        ld      (#4ecc),a               ; @0A35
        ld      (#4edc),a               ; @0A38
        ld      a,(#4e13)               ; @0A3B
        cp      #14                     ; @0A3E
        jr      c,#0a44                 ; @0A40  (2)
        ld      a,#14                   ; @0A42
        rst     #20                     ; @0A44
        ld      l,a                     ; @0A45
        ld      a,(bc)                  ; @0A46
        ex      af,af'                  ; @0A47
        ld      hl,#0a6f                ; @0A48
        ld      l,a                     ; @0A4B
        ld      a,(bc)                  ; @0A4C
        sbc     a,(hl)                  ; @0A4D
        ld      hl,#0a6f                ; @0A4E
        ld      l,a                     ; @0A51
        ld      a,(bc)                  ; @0A52
        ld      l,a                     ; @0A53
        ld      a,(bc)                  ; @0A54
        sub     a                       ; @0A55
        ld      (#0a6f),hl              ; @0A56
        ld      l,a                     ; @0A59
        ld      a,(bc)                  ; @0A5A
        ld      l,a                     ; @0A5B
        ld      a,(bc)                  ; @0A5C
        sub     a                       ; @0A5D
        ld      (#0a6f),hl              ; @0A5E
        ld      l,a                     ; @0A61
        ld      a,(bc)                  ; @0A62
        ld      l,a                     ; @0A63
        ld      a,(bc)                  ; @0A64
        sub     a                       ; @0A65
        ld      (#0a6f),hl              ; @0A66
        ld      l,a                     ; @0A69
        ld      a,(bc)                  ; @0A6A
        ld      l,a                     ; @0A6B
        ld      a,(bc)                  ; @0A6C
        ld      l,a                     ; @0A6D
        ld      a,(bc)                  ; @0A6E
        ld      hl,#4e04                ; @0A6F
        inc     (hl)                    ; @0A72
        inc     (hl)                    ; @0A73
        xor     a                       ; @0A74
        ld      (#4ecc),a               ; @0A75
        ld      (#4edc),a               ; @0A78
        ret                             ; @0A7B

        xor     a                       ; @0A7C
        ld      (#4ecc),a               ; @0A7D
        ld      (#4edc),a               ; @0A80
        ld      b,#07                   ; @0A83
        ld      hl,#4e0c                ; @0A85
        rst     #8                      ; @0A88
        call    #24c9                   ; @0A89
        ld      hl,#4e04                ; @0A8C
        inc     (hl)                    ; @0A8F
        ld      hl,#4e13                ; @0A90
        inc     (hl)                    ; @0A93
        ld      hl,(#4e0a)              ; @0A94
        ld      a,(hl)                  ; @0A97
        cp      #14                     ; @0A98
        ret     z                       ; @0A9A

        inc     hl                      ; @0A9B
        ld      (#4e0a),hl              ; @0A9C
        ret                             ; @0A9F

        jp      #0988                   ; @0AA0
        jp      #09d2                   ; @0AA3
        ld      b,#2e                   ; @0AA6
        ld      ix,#4e0a                ; @0AA8
        ld      iy,#4e38                ; @0AAC
        ld      d,(ix+#00)              ; @0AB0
        ld      e,(iy+#00)              ; @0AB3
        ld      (iy+#00),d              ; @0AB6
        ld      (ix+#00),e              ; @0AB9
        inc     ix                      ; @0ABC
        inc     iy                      ; @0ABE
        djnz    #0ab0                   ; @0AC0  (-18)
        ret                             ; @0AC2

        ld      a,(#4da4)               ; @0AC3
        and     a                       ; @0AC6
        ret     nz                      ; @0AC7

        ld      ix,#4c00                ; @0AC8
        ld      iy,#4dc8                ; @0ACC
        ld      de,#0100                ; @0AD0
        cp      (iy+#00)                ; @0AD3
        jp      nz,#0bd2                ; @0AD6
        ld      (iy+#00),#0e            ; @0AD9
        ld      a,(#4da6)               ; @0ADD
        and     a                       ; @0AE0
        jr      z,#0afe                 ; @0AE1  (27)
        ld      hl,(#4dcb)              ; @0AE3
        and     a                       ; @0AE6
        sbc     hl,de                   ; @0AE7
        jr      nc,#0afe                ; @0AE9  (19)
        ld      hl,#4eac                ; @0AEB
        set     7,(hl)                  ; @0AEE
        ld      a,#09                   ; @0AF0
        cp      (ix+#0b)                ; @0AF2
        jr      nz,#0afb                ; @0AF5  (4)
        res     7,(hl)                  ; @0AF7
        ld      a,#09                   ; @0AF9
        ld      (#4c0b),a               ; @0AFB
        ld      a,(#4da7)               ; @0AFE
        and     a                       ; @0B01
        jr      z,#0b21                 ; @0B02  (29)
        ld      hl,(#4dcb)              ; @0B04
        and     a                       ; @0B07
        sbc     hl,de                   ; @0B08
        jr      nc,#0b33                ; @0B0A  (39)
        ld      a,#11                   ; @0B0C
        cp      (ix+#03)                ; @0B0E
        jr      z,#0b1a                 ; @0B11  (7)
        ld      (ix+#03),#11            ; @0B13
        jp      #0b33                   ; @0B17
        ld      (ix+#03),#12            ; @0B1A
        jp      #0b33                   ; @0B1E
        ld      a,#01                   ; @0B21
        cp      (ix+#03)                ; @0B23
        jr      z,#0b2f                 ; @0B26  (7)
        ld      (ix+#03),#01            ; @0B28
        jp      #0b33                   ; @0B2C
        ld      (ix+#03),#01            ; @0B2F
        ld      a,(#4da8)               ; @0B33
        and     a                       ; @0B36
        jr      z,#0b56                 ; @0B37  (29)
        ld      hl,(#4dcb)              ; @0B39
        and     a                       ; @0B3C
        sbc     hl,de                   ; @0B3D
        jr      nc,#0b68                ; @0B3F  (39)
        ld      a,#11                   ; @0B41
        cp      (ix+#05)                ; @0B43
        jr      z,#0b4f                 ; @0B46  (7)
        ld      (ix+#05),#11            ; @0B48
        jp      #0b68                   ; @0B4C
        ld      (ix+#05),#12            ; @0B4F
        jp      #0b68                   ; @0B53
        ld      a,#03                   ; @0B56
        cp      (ix+#05)                ; @0B58
        jr      z,#0b64                 ; @0B5B  (7)
        ld      (ix+#05),#03            ; @0B5D
        jp      #0b68                   ; @0B61
        ld      (ix+#05),#03            ; @0B64
        ld      a,(#4da9)               ; @0B68
        and     a                       ; @0B6B
        jr      z,#0b8b                 ; @0B6C  (29)
        ld      hl,(#4dcb)              ; @0B6E
        and     a                       ; @0B71
        sbc     hl,de                   ; @0B72
        jr      nc,#0b9d                ; @0B74  (39)
        ld      a,#11                   ; @0B76
        cp      (ix+#07)                ; @0B78
        jr      z,#0b84                 ; @0B7B  (7)
        ld      (ix+#07),#11            ; @0B7D
        jp      #0b9d                   ; @0B81
        ld      (ix+#07),#12            ; @0B84
        jp      #0b9d                   ; @0B88
        ld      a,#05                   ; @0B8B
        cp      (ix+#07)                ; @0B8D
        jr      z,#0b99                 ; @0B90  (7)
        ld      (ix+#07),#05            ; @0B92
        jp      #0b9d                   ; @0B96
        ld      (ix+#07),#05            ; @0B99
        ld      a,(#4daa)               ; @0B9D
        and     a                       ; @0BA0
        jr      z,#0bc0                 ; @0BA1  (29)
        ld      hl,(#4dcb)              ; @0BA3
        and     a                       ; @0BA6
        sbc     hl,de                   ; @0BA7
        jr      nc,#0bd2                ; @0BA9  (39)
        ld      a,#11                   ; @0BAB
        cp      (ix+#09)                ; @0BAD
        jr      z,#0bb9                 ; @0BB0  (7)
        ld      (ix+#09),#11            ; @0BB2
        jp      #0bd2                   ; @0BB6
        ld      (ix+#09),#12            ; @0BB9
        jp      #0bd2                   ; @0BBD
        ld      a,#07                   ; @0BC0
        cp      (ix+#09)                ; @0BC2
        jr      z,#0bce                 ; @0BC5  (7)
        ld      (ix+#09),#07            ; @0BC7
        jp      #0bd2                   ; @0BCB
        ld      (ix+#09),#07            ; @0BCE
        dec     (iy+#00)                ; @0BD2
        ret                             ; @0BD5

        ld      b,#19                   ; @0BD6
        ld      a,(#4e02)               ; @0BD8
        cp      #22                     ; @0BDB
        jp      nz,#0be2                ; @0BDD
        ld      b,#00                   ; @0BE0
        ld      ix,#4c00                ; @0BE2
        ld      a,(#4dac)               ; @0BE6
        and     a                       ; @0BE9
        jp      z,#0bf0                 ; @0BEA
        ld      (ix+#03),b              ; @0BED
        ld      a,(#4dad)               ; @0BF0
        and     a                       ; @0BF3
        jp      z,#0bfa                 ; @0BF4
        ld      (ix+#05),b              ; @0BF7
        ld      a,(#4dae)               ; @0BFA
        and     a                       ; @0BFD
        jp      z,#0c04                 ; @0BFE
        ld      (ix+#07),b              ; @0C01
        ld      a,(#4daf)               ; @0C04
        and     a                       ; @0C07
        ret     z                       ; @0C08

        ld      (ix+#09),b              ; @0C09
        ret                             ; @0C0C

        ld      hl,#4dcf                ; @0C0D
        inc     (hl)                    ; @0C10
        ld      a,#0a                   ; @0C11
        cp      (hl)                    ; @0C13
        ret     nz                      ; @0C14

        ld      (hl),#00                ; @0C15
        ld      a,(#4e04)               ; @0C17
        cp      #03                     ; @0C1A
        jr      nz,#0c33                ; @0C1C  (21)
        ld      hl,#4464                ; @0C1E
        ld      a,#10                   ; @0C21
        cp      (hl)                    ; @0C23
        jr      nz,#0c28                ; @0C24  (2)
        ld      a,#00                   ; @0C26
        ld      (hl),a                  ; @0C28
        ld      (#4478),a               ; @0C29
        ld      (#4784),a               ; @0C2C
        ld      (#4798),a               ; @0C2F
        ret                             ; @0C32

        ld      hl,#4732                ; @0C33
        ld      a,#10                   ; @0C36
        cp      (hl)                    ; @0C38
        jr      nz,#0c3d                ; @0C39  (2)
        ld      a,#00                   ; @0C3B
        ld      (hl),a                  ; @0C3D
        ld      (#4678),a               ; @0C3E
        ret                             ; @0C41

        ld      a,(#4da4)               ; @0C42
        and     a                       ; @0C45
        ret     nz                      ; @0C46

        ld      a,(#4d94)               ; @0C47
        rlca                            ; @0C4A
        ld      (#4d94),a               ; @0C4B
        ret     nc                      ; @0C4E

        ld      a,(#4da0)               ; @0C4F
        and     a                       ; @0C52
        jp      nz,#0c90                ; @0C53
        ld      ix,#3305                ; @0C56
        ld      iy,#4d00                ; @0C5A
        call    #2000                   ; @0C5E
        ld      (#4d00),hl              ; @0C61
        ld      a,#03                   ; @0C64
        ld      (#4d28),a               ; @0C66
        ld      (#4d2c),a               ; @0C69
        ld      a,(#4d00)               ; @0C6C
        cp      #64                     ; @0C6F
        jp      nz,#0c90                ; @0C71
        ld      hl,#2e2c                ; @0C74
        ld      (#4d0a),hl              ; @0C77
        ld      hl,#0100                ; @0C7A
        ld      (#4d14),hl              ; @0C7D
        ld      (#4d1e),hl              ; @0C80
        ld      a,#02                   ; @0C83
        ld      (#4d28),a               ; @0C85
        ld      (#4d2c),a               ; @0C88
        ld      a,#01                   ; @0C8B
        ld      (#4da0),a               ; @0C8D
        ld      a,(#4da1)               ; @0C90
        cp      #01                     ; @0C93
        jp      z,#0cfb                 ; @0C95
        cp      #00                     ; @0C98
        jp      nz,#0cc1                ; @0C9A
        ld      a,(#4d02)               ; @0C9D
        cp      #78                     ; @0CA0
        call    z,#1f2e                 ; @0CA2
        cp      #80                     ; @0CA5
        call    z,#1f2e                 ; @0CA7
        ld      a,(#4d2d)               ; @0CAA
        ld      (#4d29),a               ; @0CAD
        ld      ix,#4d20                ; @0CB0
        ld      iy,#4d02                ; @0CB4
        call    #2000                   ; @0CB8
        ld      (#4d02),hl              ; @0CBB
        jp      #0cfb                   ; @0CBE
        ld      ix,#3305                ; @0CC1
        ld      iy,#4d02                ; @0CC5
        call    #2000                   ; @0CC9
        ld      (#4d02),hl              ; @0CCC
        ld      a,#03                   ; @0CCF
        ld      (#4d2d),a               ; @0CD1
        ld      (#4d29),a               ; @0CD4
        ld      a,(#4d02)               ; @0CD7
        cp      #64                     ; @0CDA
        jp      nz,#0cfb                ; @0CDC
        ld      hl,#2e2c                ; @0CDF
        ld      (#4d0c),hl              ; @0CE2
        ld      hl,#0100                ; @0CE5
        ld      (#4d16),hl              ; @0CE8
        ld      (#4d20),hl              ; @0CEB
        ld      a,#02                   ; @0CEE
        ld      (#4d29),a               ; @0CF0
        ld      (#4d2d),a               ; @0CF3
        ld      a,#01                   ; @0CF6
        ld      (#4da1),a               ; @0CF8
        ld      a,(#4da2)               ; @0CFB
        cp      #01                     ; @0CFE
        jp      z,#0d93                 ; @0D00
        cp      #00                     ; @0D03
        jp      nz,#0d2c                ; @0D05
        ld      a,(#4d04)               ; @0D08
        cp      #78                     ; @0D0B
        call    z,#1f55                 ; @0D0D
        cp      #80                     ; @0D10
        call    z,#1f55                 ; @0D12
        ld      a,(#4d2e)               ; @0D15
        ld      (#4d2a),a               ; @0D18
        ld      ix,#4d22                ; @0D1B
        ld      iy,#4d04                ; @0D1F
        call    #2000                   ; @0D23
        ld      (#4d04),hl              ; @0D26
        jp      #0d93                   ; @0D29
        ld      a,(#4da2)               ; @0D2C
        cp      #03                     ; @0D2F
        jp      nz,#0d59                ; @0D31
        ld      ix,#32ff                ; @0D34
        ld      iy,#4d04                ; @0D38
        call    #2000                   ; @0D3C
        ld      (#4d04),hl              ; @0D3F
        xor     a                       ; @0D42
        ld      (#4d2a),a               ; @0D43
        ld      (#4d2e),a               ; @0D46
        ld      a,(#4d05)               ; @0D49
        cp      #80                     ; @0D4C
        jp      nz,#0d93                ; @0D4E
        ld      a,#02                   ; @0D51
        ld      (#4da2),a               ; @0D53
        jp      #0d93                   ; @0D56
        ld      ix,#3305                ; @0D59
        ld      iy,#4d04                ; @0D5D
        call    #2000                   ; @0D61
        ld      (#4d04),hl              ; @0D64
        ld      a,#03                   ; @0D67
        ld      (#4d2a),a               ; @0D69
        ld      (#4d2e),a               ; @0D6C
        ld      a,(#4d04)               ; @0D6F
        cp      #64                     ; @0D72
        jp      nz,#0d93                ; @0D74
        ld      hl,#2e2c                ; @0D77
        ld      (#4d0e),hl              ; @0D7A
        ld      hl,#0100                ; @0D7D
        ld      (#4d18),hl              ; @0D80
        ld      (#4d22),hl              ; @0D83
        ld      a,#02                   ; @0D86
        ld      (#4d2a),a               ; @0D88
        ld      (#4d2e),a               ; @0D8B
        ld      a,#01                   ; @0D8E
        ld      (#4da2),a               ; @0D90
        ld      a,(#4da3)               ; @0D93
        cp      #01                     ; @0D96
        ret     z                       ; @0D98

        cp      #00                     ; @0D99
        jp      nz,#0dc0                ; @0D9B
        ld      a,(#4d06)               ; @0D9E
        cp      #78                     ; @0DA1
        call    z,#1f7c                 ; @0DA3
        cp      #80                     ; @0DA6
        call    z,#1f7c                 ; @0DA8
        ld      a,(#4d2f)               ; @0DAB
        ld      (#4d2b),a               ; @0DAE
        ld      ix,#4d24                ; @0DB1
        ld      iy,#4d06                ; @0DB5
        call    #2000                   ; @0DB9
        ld      (#4d06),hl              ; @0DBC
        ret                             ; @0DBF

        ld      a,(#4da3)               ; @0DC0
        cp      #03                     ; @0DC3
        jp      nz,#0dea                ; @0DC5
        ld      ix,#3303                ; @0DC8
        ld      iy,#4d06                ; @0DCC
        call    #2000                   ; @0DD0
        ld      (#4d06),hl              ; @0DD3
        ld      a,#02                   ; @0DD6
        ld      (#4d2b),a               ; @0DD8
        ld      (#4d2f),a               ; @0DDB
        ld      a,(#4d07)               ; @0DDE
        cp      #80                     ; @0DE1
        ret     nz                      ; @0DE3

        ld      a,#02                   ; @0DE4
        ld      (#4da3),a               ; @0DE6
        ret                             ; @0DE9

        ld      ix,#3305                ; @0DEA
        ld      iy,#4d06                ; @0DEE
        call    #2000                   ; @0DF2
        ld      (#4d06),hl              ; @0DF5
        ld      a,#03                   ; @0DF8
        ld      (#4d2b),a               ; @0DFA
        ld      (#4d2f),a               ; @0DFD
        ld      a,(#4d06)               ; @0E00
        cp      #64                     ; @0E03
        ret     nz                      ; @0E05

        ld      hl,#2e2c                ; @0E06
        ld      (#4d10),hl              ; @0E09
        ld      hl,#0100                ; @0E0C
        ld      (#4d1a),hl              ; @0E0F
        ld      (#4d24),hl              ; @0E12
        ld      a,#02                   ; @0E15
        ld      (#4d2b),a               ; @0E17
        ld      (#4d2f),a               ; @0E1A
        ld      a,#01                   ; @0E1D
        ld      (#4da3),a               ; @0E1F
        ret                             ; @0E22

        ld      hl,#4dc4                ; @0E23
        inc     (hl)                    ; @0E26
        ld      a,#08                   ; @0E27
        cp      (hl)                    ; @0E29
        ret     nz                      ; @0E2A

        ld      (hl),#00                ; @0E2B
        ld      a,(#4dc0)               ; @0E2D
        xor     #01                     ; @0E30
        ld      (#4dc0),a               ; @0E32
        ret                             ; @0E35

        ld      a,(#4da6)               ; @0E36
        and     a                       ; @0E39
        ret     nz                      ; @0E3A

        ld      a,(#4dc1)               ; @0E3B
        cp      #07                     ; @0E3E
        ret     z                       ; @0E40

        add     a,a                     ; @0E41
        ld      hl,(#4dc2)              ; @0E42
        inc     hl                      ; @0E45
        ld      (#4dc2),hl              ; @0E46
        ld      e,a                     ; @0E49
        ld      d,#00                   ; @0E4A
        ld      ix,#4d86                ; @0E4C
        add     ix,de                   ; @0E50
        ld      e,(ix+#00)              ; @0E52
        ld      d,(ix+#01)              ; @0E55
        and     a                       ; @0E58
        sbc     hl,de                   ; @0E59
        ret     nz                      ; @0E5B

        srl     a                       ; @0E5C
        inc     a                       ; @0E5E
        ld      (#4dc1),a               ; @0E5F
        ld      hl,#0101                ; @0E62
        ld      (#4db1),hl              ; @0E65
        ld      (#4db3),hl              ; @0E68
        ret                             ; @0E6B

        ld      a,(#4da5)               ; @0E6C
        and     a                       ; @0E6F
        jr      z,#0e77                 ; @0E70  (5)
        xor     a                       ; @0E72
        ld      (#4eac),a               ; @0E73
        ret                             ; @0E76

        ld      hl,#4eac                ; @0E77
        ld      b,#e0                   ; @0E7A
        ld      a,(#4e0e)               ; @0E7C
        cp      #e4                     ; @0E7F
        jr      c,#0e89                 ; @0E81  (6)
        ld      a,b                     ; @0E83
        and     (hl)                    ; @0E84
        set     4,a                     ; @0E85
        ld      (hl),a                  ; @0E87
        ret                             ; @0E88

        cp      #d4                     ; @0E89
        jr      c,#0e93                 ; @0E8B  (6)
        ld      a,b                     ; @0E8D
        and     (hl)                    ; @0E8E
        set     3,a                     ; @0E8F
        ld      (hl),a                  ; @0E91
        ret                             ; @0E92

        cp      #b4                     ; @0E93
        jr      c,#0e9d                 ; @0E95  (6)
        ld      a,b                     ; @0E97
        and     (hl)                    ; @0E98
        set     2,a                     ; @0E99
        ld      (hl),a                  ; @0E9B
        ret                             ; @0E9C

        cp      #74                     ; @0E9D
        jr      c,#0ea7                 ; @0E9F  (6)
        ld      a,b                     ; @0EA1
        and     (hl)                    ; @0EA2
        set     1,a                     ; @0EA3
        ld      (hl),a                  ; @0EA5
        ret                             ; @0EA6

        ld      a,b                     ; @0EA7
        and     (hl)                    ; @0EA8
        set     0,a                     ; @0EA9
        ld      (hl),a                  ; @0EAB
        ret                             ; @0EAC

        ld      a,(#4da5)               ; @0EAD
        and     a                       ; @0EB0
        ret     nz                      ; @0EB1

        ld      a,(#4dd4)               ; @0EB2
        and     a                       ; @0EB5
        ret     nz                      ; @0EB6

        ld      a,(#4e0e)               ; @0EB7
        cp      #46                     ; @0EBA
        jr      z,#0ecc                 ; @0EBC  (14)
        cp      #aa                     ; @0EBE
        ret     nz                      ; @0EC0

        ld      a,(#4e0d)               ; @0EC1
        and     a                       ; @0EC4
        ret     nz                      ; @0EC5

        ld      hl,#4e0d                ; @0EC6
        inc     (hl)                    ; @0EC9
        jr      #0ed5                   ; @0ECA  (9)
        ld      a,(#4e0c)               ; @0ECC
        and     a                       ; @0ECF
        ret     nz                      ; @0ED0

        ld      hl,#4e0c                ; @0ED1
        inc     (hl)                    ; @0ED4
        ld      hl,#8094                ; @0ED5
        ld      (#4dd2),hl              ; @0ED8
        ld      hl,#0efd                ; @0EDB
        ld      a,(#4e13)               ; @0EDE
        cp      #14                     ; @0EE1
        jr      c,#0ee7                 ; @0EE3  (2)
        ld      a,#14                   ; @0EE5
        ld      b,a                     ; @0EE7
        add     a,a                     ; @0EE8
        add     a,b                     ; @0EE9
        rst     #10                     ; @0EEA
        ld      (#4c0c),a               ; @0EEB
        inc     hl                      ; @0EEE
        ld      a,(hl)                  ; @0EEF
        ld      (#4c0d),a               ; @0EF0
        inc     hl                      ; @0EF3
        ld      a,(hl)                  ; @0EF4
        ld      (#4dd4),a               ; @0EF5
        rst     #30                     ; @0EF8
        adc     a,d                     ; @0EF9
        inc     b                       ; @0EFA
        nop                             ; @0EFB
        ret                             ; @0EFC

        nop                             ; @0EFD
        inc     d                       ; @0EFE
        ld      b,#01                   ; @0EFF
        rrca                            ; @0F01
        rlca                            ; @0F02
        ld      (bc),a                  ; @0F03
        dec     d                       ; @0F04
        ex      af,af'                  ; @0F05
        ld      (bc),a                  ; @0F06
        dec     d                       ; @0F07
        ex      af,af'                  ; @0F08
        inc     b                       ; @0F09
        inc     d                       ; @0F0A
        add     hl,bc                   ; @0F0B
        inc     b                       ; @0F0C
        inc     d                       ; @0F0D
        add     hl,bc                   ; @0F0E
        dec     b                       ; @0F0F
        rla                             ; @0F10
        ld      a,(bc)                  ; @0F11
        dec     b                       ; @0F12
        rla                             ; @0F13
        ld      a,(bc)                  ; @0F14
        ld      b,#09                   ; @0F15
        dec     bc                      ; @0F17
        ld      b,#09                   ; @0F18
        dec     bc                      ; @0F1A
        inc     bc                      ; @0F1B
        ld      d,#0c                   ; @0F1C
        inc     bc                      ; @0F1E
        ld      d,#0c                   ; @0F1F
        rlca                            ; @0F21
        ld      d,#0d                   ; @0F22
        rlca                            ; @0F24
        ld      d,#0d                   ; @0F25
        rlca                            ; @0F27
        ld      d,#0d                   ; @0F28
        rlca                            ; @0F2A
        ld      d,#0d                   ; @0F2B
        rlca                            ; @0F2D
        ld      d,#0d                   ; @0F2E
        rlca                            ; @0F30
        ld      d,#0d                   ; @0F31
        rlca                            ; @0F33
        ld      d,#0d                   ; @0F34
        rlca                            ; @0F36
        ld      d,#0d                   ; @0F37
        rlca                            ; @0F39
        ld      d,#0d                   ; @0F3A
        nop                             ; @0F3C
        nop                             ; @0F3D
        nop                             ; @0F3E
        nop                             ; @0F3F
        nop                             ; @0F40
        nop                             ; @0F41
        nop                             ; @0F42
        nop                             ; @0F43
        nop                             ; @0F44
        nop                             ; @0F45
        nop                             ; @0F46
        nop                             ; @0F47
        nop                             ; @0F48
        nop                             ; @0F49
        nop                             ; @0F4A
        nop                             ; @0F4B
        nop                             ; @0F4C
        nop                             ; @0F4D
        nop                             ; @0F4E
        nop                             ; @0F4F
        nop                             ; @0F50
        nop                             ; @0F51
        nop                             ; @0F52
        nop                             ; @0F53
        nop                             ; @0F54
        nop                             ; @0F55
        nop                             ; @0F56
        nop                             ; @0F57
        nop                             ; @0F58
        nop                             ; @0F59
        nop                             ; @0F5A
        nop                             ; @0F5B
        nop                             ; @0F5C
        nop                             ; @0F5D
        nop                             ; @0F5E
        nop                             ; @0F5F
        nop                             ; @0F60
        nop                             ; @0F61
        nop                             ; @0F62
        nop                             ; @0F63
        nop                             ; @0F64
        nop                             ; @0F65
        nop                             ; @0F66
        nop                             ; @0F67
        nop                             ; @0F68
        nop                             ; @0F69
        nop                             ; @0F6A
        nop                             ; @0F6B
        nop                             ; @0F6C
        nop                             ; @0F6D
        nop                             ; @0F6E
        nop                             ; @0F6F
        nop                             ; @0F70
        nop                             ; @0F71
        nop                             ; @0F72
        nop                             ; @0F73
        nop                             ; @0F74
        nop                             ; @0F75
        nop                             ; @0F76
        nop                             ; @0F77
        nop                             ; @0F78
        nop                             ; @0F79
        nop                             ; @0F7A
        nop                             ; @0F7B
        nop                             ; @0F7C
        nop                             ; @0F7D
        nop                             ; @0F7E
        nop                             ; @0F7F
        nop                             ; @0F80
        nop                             ; @0F81
        nop                             ; @0F82
        nop                             ; @0F83
        nop                             ; @0F84
        nop                             ; @0F85
        nop                             ; @0F86
        nop                             ; @0F87
        nop                             ; @0F88
        nop                             ; @0F89
        nop                             ; @0F8A
        nop                             ; @0F8B
        nop                             ; @0F8C
        nop                             ; @0F8D
        nop                             ; @0F8E
        nop                             ; @0F8F
        nop                             ; @0F90
        nop                             ; @0F91
        nop                             ; @0F92
        nop                             ; @0F93
        nop                             ; @0F94
        nop                             ; @0F95
        nop                             ; @0F96
        nop                             ; @0F97
        nop                             ; @0F98
        nop                             ; @0F99
        nop                             ; @0F9A
        nop                             ; @0F9B
        nop                             ; @0F9C
        nop                             ; @0F9D
        nop                             ; @0F9E
        nop                             ; @0F9F
        nop                             ; @0FA0
        nop                             ; @0FA1
        nop                             ; @0FA2
        nop                             ; @0FA3
        nop                             ; @0FA4
        nop                             ; @0FA5
        nop                             ; @0FA6
        nop                             ; @0FA7
        nop                             ; @0FA8
        nop                             ; @0FA9
        nop                             ; @0FAA
        nop                             ; @0FAB
        nop                             ; @0FAC
        nop                             ; @0FAD
        nop                             ; @0FAE
        nop                             ; @0FAF
        nop                             ; @0FB0
        nop                             ; @0FB1
        nop                             ; @0FB2
        nop                             ; @0FB3
        nop                             ; @0FB4
        nop                             ; @0FB5
        nop                             ; @0FB6
        nop                             ; @0FB7
        nop                             ; @0FB8
        nop                             ; @0FB9
        nop                             ; @0FBA
        nop                             ; @0FBB
        nop                             ; @0FBC
        nop                             ; @0FBD
        nop                             ; @0FBE
        nop                             ; @0FBF
        nop                             ; @0FC0
        nop                             ; @0FC1
        nop                             ; @0FC2
        nop                             ; @0FC3
        nop                             ; @0FC4
        nop                             ; @0FC5
        nop                             ; @0FC6
        nop                             ; @0FC7
        nop                             ; @0FC8
        nop                             ; @0FC9
        nop                             ; @0FCA
        nop                             ; @0FCB
        nop                             ; @0FCC
        nop                             ; @0FCD
        nop                             ; @0FCE
        nop                             ; @0FCF
        nop                             ; @0FD0
        nop                             ; @0FD1
        nop                             ; @0FD2
        nop                             ; @0FD3
        nop                             ; @0FD4
        nop                             ; @0FD5
        nop                             ; @0FD6
        nop                             ; @0FD7
        nop                             ; @0FD8
        nop                             ; @0FD9
        nop                             ; @0FDA
        nop                             ; @0FDB
        nop                             ; @0FDC
        nop                             ; @0FDD
        nop                             ; @0FDE
        nop                             ; @0FDF
        nop                             ; @0FE0
        nop                             ; @0FE1
        nop                             ; @0FE2
        nop                             ; @0FE3
        nop                             ; @0FE4
        nop                             ; @0FE5
        nop                             ; @0FE6
        nop                             ; @0FE7
        nop                             ; @0FE8
        nop                             ; @0FE9
        nop                             ; @0FEA
        nop                             ; @0FEB
        nop                             ; @0FEC
        nop                             ; @0FED
        nop                             ; @0FEE
        nop                             ; @0FEF
        nop                             ; @0FF0
        nop                             ; @0FF1
        nop                             ; @0FF2
        nop                             ; @0FF3
        nop                             ; @0FF4
        nop                             ; @0FF5
        nop                             ; @0FF6
        nop                             ; @0FF7
        nop                             ; @0FF8
        nop                             ; @0FF9
        nop                             ; @0FFA
        nop                             ; @0FFB
        nop                             ; @0FFC
        nop                             ; @0FFD
        ld      c,b                     ; @0FFE
        ld      (hl),#af                ; @0FFF
        assert  $ == #1001
        ld      (#4dd4),a               ; @1001
        ld      hl,#0000                ; @1004
        ld      (#4dd2),hl              ; @1007
        ret                             ; @100A

        rst     #28                     ; @100B
        inc     e                       ; @100C
        sbc     a,e                     ; @100D
        ld      a,(#4e00)               ; @100E
        dec     a                       ; @1011
        ret     z                       ; @1012

        rst     #28                     ; @1013
        inc     e                       ; @1014
        and     d                       ; @1015
        ret                             ; @1016

        call    #1291                   ; @1017
        ld      a,(#4da5)               ; @101A
        and     a                       ; @101D
        ret     nz                      ; @101E

        call    #1066                   ; @101F
        call    #1094                   ; @1022
        call    #109e                   ; @1025
        call    #10a8                   ; @1028
        call    #10b4                   ; @102B
        ld      a,(#4da4)               ; @102E
        and     a                       ; @1031
        jp      z,#1039                 ; @1032
        call    #1235                   ; @1035
        ret                             ; @1038

        call    #171d                   ; @1039
        call    #1789                   ; @103C
        ld      a,(#4da4)               ; @103F
        and     a                       ; @1042
        ret     nz                      ; @1043

        call    #1806                   ; @1044
        call    #1b36                   ; @1047
        call    #1c4b                   ; @104A
        call    #1d22                   ; @104D
        call    #1df9                   ; @1050
        ld      a,(#4e04)               ; @1053
        cp      #03                     ; @1056
        ret     nz                      ; @1058

        call    #1376                   ; @1059
        call    #2069                   ; @105C
        call    #208c                   ; @105F
        call    #20af                   ; @1062
        ret                             ; @1065

        ld      a,(#4dab)               ; @1066
        and     a                       ; @1069
        ret     z                       ; @106A

        dec     a                       ; @106B
        jr      nz,#1076                ; @106C  (8)
        ld      (#4dab),a               ; @106E
        inc     a                       ; @1071
        ld      (#4dac),a               ; @1072
        ret                             ; @1075

        dec     a                       ; @1076
        jr      nz,#1081                ; @1077  (8)
        ld      (#4dab),a               ; @1079
        inc     a                       ; @107C
        ld      (#4dad),a               ; @107D
        ret                             ; @1080

        dec     a                       ; @1081
        jr      nz,#108c                ; @1082  (8)
        ld      (#4dab),a               ; @1084
        inc     a                       ; @1087
        ld      (#4dae),a               ; @1088
        ret                             ; @108B

        ld      (#4daf),a               ; @108C
        dec     a                       ; @108F
        ld      (#4dab),a               ; @1090
        ret                             ; @1093

        ld      a,(#4dac)               ; @1094
        rst     #20                     ; @1097
        inc     c                       ; @1098
        nop                             ; @1099
        ret     nz                      ; @109A

        djnz    #106f                   ; @109B  (-46)
        djnz    #10d9                   ; @109D  (58)
        xor     l                       ; @109F
        ld      c,l                     ; @10A0
        rst     #20                     ; @10A1
        inc     c                       ; @10A2
        nop                             ; @10A3
        jr      #10b7                   ; @10A4  (17)
        ld      hl,(#3a11)              ; @10A6
        xor     (hl)                    ; @10A9
        ld      c,l                     ; @10AA
        rst     #20                     ; @10AB
        inc     c                       ; @10AC
        nop                             ; @10AD
        ld      e,h                     ; @10AE
        ld      de,#116e                ; @10AF
        adc     a,a                     ; @10B2
        ld      de,#af3a                ; @10B3
        ld      c,l                     ; @10B6
        rst     #20                     ; @10B7
        inc     c                       ; @10B8
        nop                             ; @10B9
        ret                             ; @10BA

        ld      de,#11db                ; @10BB
        call    m,#cd11                 ; @10BE
        ret     c                       ; @10C1

        dec     de                      ; @10C2
        ld      hl,(#4d00)              ; @10C3
        ld      de,#8064                ; @10C6
        and     a                       ; @10C9
        sbc     hl,de                   ; @10CA
        ret     nz                      ; @10CC

        ld      hl,#4dac                ; @10CD
        inc     (hl)                    ; @10D0
        ret                             ; @10D1

        ld      ix,#3301                ; @10D2
        ld      iy,#4d00                ; @10D6
        call    #2000                   ; @10DA
        ld      (#4d00),hl              ; @10DD
        ld      a,#01                   ; @10E0
        ld      (#4d28),a               ; @10E2
        ld      (#4d2c),a               ; @10E5
        ld      a,(#4d00)               ; @10E8
        cp      #80                     ; @10EB
        ret     nz                      ; @10ED

        ld      hl,#2e2f                ; @10EE
        ld      (#4d0a),hl              ; @10F1
        ld      (#4d31),hl              ; @10F4
        xor     a                       ; @10F7
        ld      (#4da0),a               ; @10F8
        ld      (#4dac),a               ; @10FB
        ld      (#4da7),a               ; @10FE
        ld      ix,#4dac                ; @1101
        or      (ix+#00)                ; @1105
        or      (ix+#01)                ; @1108
        or      (ix+#02)                ; @110B
        or      (ix+#03)                ; @110E
        ret     nz                      ; @1111

        ld      hl,#4eac                ; @1112
        res     6,(hl)                  ; @1115
        ret                             ; @1117

        call    #1caf                   ; @1118
        ld      hl,(#4d02)              ; @111B
        ld      de,#8064                ; @111E
        and     a                       ; @1121
        sbc     hl,de                   ; @1122
        ret     nz                      ; @1124

        ld      hl,#4dad                ; @1125
        inc     (hl)                    ; @1128
        ret                             ; @1129

        ld      ix,#3301                ; @112A
        ld      iy,#4d02                ; @112E
        call    #2000                   ; @1132
        ld      (#4d02),hl              ; @1135
        ld      a,#01                   ; @1138
        ld      (#4d29),a               ; @113A
        ld      (#4d2d),a               ; @113D
        ld      a,(#4d02)               ; @1140
        cp      #80                     ; @1143
        ret     nz                      ; @1145

        ld      hl,#2e2f                ; @1146
        ld      (#4d0c),hl              ; @1149
        ld      (#4d33),hl              ; @114C
        xor     a                       ; @114F
        ld      (#4da1),a               ; @1150
        ld      (#4dad),a               ; @1153
        ld      (#4da8),a               ; @1156
        jp      #1101                   ; @1159
        call    #1d86                   ; @115C
        ld      hl,(#4d04)              ; @115F
        ld      de,#8064                ; @1162
        and     a                       ; @1165
        sbc     hl,de                   ; @1166
        ret     nz                      ; @1168

        ld      hl,#4dae                ; @1169
        inc     (hl)                    ; @116C
        ret                             ; @116D

        ld      ix,#3301                ; @116E
        ld      iy,#4d04                ; @1172
        call    #2000                   ; @1176
        ld      (#4d04),hl              ; @1179
        ld      a,#01                   ; @117C
        ld      (#4d2a),a               ; @117E
        ld      (#4d2e),a               ; @1181
        ld      a,(#4d04)               ; @1184
        cp      #80                     ; @1187
        ret     nz                      ; @1189

        ld      hl,#4dae                ; @118A
        inc     (hl)                    ; @118D
        ret                             ; @118E

        ld      ix,#3303                ; @118F
        ld      iy,#4d04                ; @1193
        call    #2000                   ; @1197
        ld      (#4d04),hl              ; @119A
        ld      a,#02                   ; @119D
        ld      (#4d2a),a               ; @119F
        ld      (#4d2e),a               ; @11A2
        ld      a,(#4d05)               ; @11A5
        cp      #90                     ; @11A8
        ret     nz                      ; @11AA

        ld      hl,#302f                ; @11AB
        ld      (#4d0e),hl              ; @11AE
        ld      (#4d35),hl              ; @11B1
        ld      a,#01                   ; @11B4
        ld      (#4d2a),a               ; @11B6
        ld      (#4d2e),a               ; @11B9
        xor     a                       ; @11BC
        ld      (#4da2),a               ; @11BD
        ld      (#4dae),a               ; @11C0
        ld      (#4da9),a               ; @11C3
        jp      #1101                   ; @11C6
        call    #1e5d                   ; @11C9
        ld      hl,(#4d06)              ; @11CC
        ld      de,#8064                ; @11CF
        and     a                       ; @11D2
        sbc     hl,de                   ; @11D3
        ret     nz                      ; @11D5

        ld      hl,#4daf                ; @11D6
        inc     (hl)                    ; @11D9
        ret                             ; @11DA

        ld      ix,#3301                ; @11DB
        ld      iy,#4d06                ; @11DF
        call    #2000                   ; @11E3
        ld      (#4d06),hl              ; @11E6
        ld      a,#01                   ; @11E9
        ld      (#4d2b),a               ; @11EB
        ld      (#4d2f),a               ; @11EE
        ld      a,(#4d06)               ; @11F1
        cp      #80                     ; @11F4
        ret     nz                      ; @11F6

        ld      hl,#4daf                ; @11F7
        inc     (hl)                    ; @11FA
        ret                             ; @11FB

        ld      ix,#32ff                ; @11FC
        ld      iy,#4d06                ; @1200
        call    #2000                   ; @1204
        ld      (#4d06),hl              ; @1207
        xor     a                       ; @120A
        ld      (#4d2b),a               ; @120B
        ld      (#4d2f),a               ; @120E
        ld      a,(#4d07)               ; @1211
        cp      #70                     ; @1214
        ret     nz                      ; @1216

        ld      hl,#2c2f                ; @1217
        ld      (#4d10),hl              ; @121A
        ld      (#4d37),hl              ; @121D
        ld      a,#01                   ; @1220
        ld      (#4d2b),a               ; @1222
        ld      (#4d2f),a               ; @1225
        xor     a                       ; @1228
        ld      (#4da3),a               ; @1229
        ld      (#4daf),a               ; @122C
        ld      (#4daa),a               ; @122F
        jp      #1101                   ; @1232
        ld      a,(#4dd1)               ; @1235
        rst     #20                     ; @1238
        ccf                             ; @1239
        ld      (de),a                  ; @123A
        inc     c                       ; @123B
        nop                             ; @123C
        ccf                             ; @123D
        ld      (de),a                  ; @123E
        ld      hl,#4c00                ; @123F
        ld      a,(#4da4)               ; @1242
        add     a,a                     ; @1245
        ld      e,a                     ; @1246
        ld      d,#00                   ; @1247
        add     hl,de                   ; @1249
        ld      a,(#4dd1)               ; @124A
        and     a                       ; @124D
        jr      nz,#1277                ; @124E  (39)
        ld      a,(#4dd0)               ; @1250
        ld      b,#27                   ; @1253
        add     a,b                     ; @1255
        ld      b,a                     ; @1256
        ld      a,(#4e72)               ; @1257
        ld      c,a                     ; @125A
        ld      a,(#4e09)               ; @125B
        and     c                       ; @125E
        jr      z,#1265                 ; @125F  (4)
        set     6,b                     ; @1261
        set     7,b                     ; @1263
        ld      (hl),b                  ; @1265
        inc     hl                      ; @1266
        ld      (hl),#18                ; @1267
        ld      a,#00                   ; @1269
        ld      (#4c0b),a               ; @126B
        rst     #30                     ; @126E
        ld      c,d                     ; @126F
        inc     bc                      ; @1270
        nop                             ; @1271
        ld      hl,#4dd1                ; @1272
        inc     (hl)                    ; @1275
        ret                             ; @1276

        ld      (hl),#20                ; @1277
        ld      a,#09                   ; @1279
        ld      (#4c0b),a               ; @127B
        ld      a,(#4da4)               ; @127E
        ld      (#4dab),a               ; @1281
        xor     a                       ; @1284
        ld      (#4da4),a               ; @1285
        ld      (#4dd1),a               ; @1288
        ld      hl,#4eac                ; @128B
        set     6,(hl)                  ; @128E
        ret                             ; @1290

        ld      a,(#4da5)               ; @1291
        rst     #20                     ; @1294
        inc     c                       ; @1295
        nop                             ; @1296
        or      a                       ; @1297
        ld      (de),a                  ; @1298
        or      a                       ; @1299
        ld      (de),a                  ; @129A
        or      a                       ; @129B
        ld      (de),a                  ; @129C
        or      a                       ; @129D
        ld      (de),a                  ; @129E
        rl      d                       ; @129F
        ld      sp,hl                   ; @12A1
        ld      (de),a                  ; @12A2
        ld      b,#13                   ; @12A3
        ld      c,#13                   ; @12A5
        ld      d,#13                   ; @12A7
        ld      e,#13                   ; @12A9
        ld      h,#13                   ; @12AB
        ld      l,#13                   ; @12AD
        ld      (hl),#13                ; @12AF
        ld      a,#13                   ; @12B1
        ld      b,(hl)                  ; @12B3
        inc     de                      ; @12B4
        ld      d,e                     ; @12B5
        inc     de                      ; @12B6
        ld      hl,(#4dc5)              ; @12B7
        inc     hl                      ; @12BA
        ld      (#4dc5),hl              ; @12BB
        ld      de,#0078                ; @12BE
        and     a                       ; @12C1
        sbc     hl,de                   ; @12C2
        ret     nz                      ; @12C4

        ld      a,#05                   ; @12C5
        ld      (#4da5),a               ; @12C7
        ret                             ; @12CA

        ld      hl,#0000                ; @12CB
        call    #267e                   ; @12CE
        ld      a,#34                   ; @12D1
        ld      de,#00b4                ; @12D3
        ld      c,a                     ; @12D6
        ld      a,(#4e72)               ; @12D7
        ld      b,a                     ; @12DA
        ld      a,(#4e09)               ; @12DB
        and     b                       ; @12DE
        jr      z,#12e5                 ; @12DF  (4)
        ld      a,#c0                   ; @12E1
        or      c                       ; @12E3
        ld      c,a                     ; @12E4
        ld      a,c                     ; @12E5
        ld      (#4c0a),a               ; @12E6
        ld      hl,(#4dc5)              ; @12E9
        inc     hl                      ; @12EC
        ld      (#4dc5),hl              ; @12ED
        and     a                       ; @12F0
        sbc     hl,de                   ; @12F1
        ret     nz                      ; @12F3

        ld      hl,#4da5                ; @12F4
        inc     (hl)                    ; @12F7
        ret                             ; @12F8

        ld      hl,#4ebc                ; @12F9
        set     4,(hl)                  ; @12FC
        ld      a,#35                   ; @12FE
        ld      de,#00c3                ; @1300
        jp      #12d6                   ; @1303
        ld      a,#36                   ; @1306
        ld      de,#00d2                ; @1308
        jp      #12d6                   ; @130B
        ld      a,#37                   ; @130E
        ld      de,#00e1                ; @1310
        jp      #12d6                   ; @1313
        ld      a,#38                   ; @1316
        ld      de,#00f0                ; @1318
        jp      #12d6                   ; @131B
        ld      a,#39                   ; @131E
        ld      de,#00ff                ; @1320
        jp      #12d6                   ; @1323
        ld      a,#3a                   ; @1326
        ld      de,#010e                ; @1328
        jp      #12d6                   ; @132B
        ld      a,#3b                   ; @132E
        ld      de,#011d                ; @1330
        jp      #12d6                   ; @1333
        ld      a,#3c                   ; @1336
        ld      de,#012c                ; @1338
        jp      #12d6                   ; @133B
        ld      a,#3d                   ; @133E
        ld      de,#013b                ; @1340
        jp      #12d6                   ; @1343
        ld      hl,#4ebc                ; @1346
        ld      (hl),#20                ; @1349
        ld      a,#3e                   ; @134B
        ld      de,#0159                ; @134D
        jp      #12d6                   ; @1350
        ld      a,#3f                   ; @1353
        ld      (#4c0a),a               ; @1355
        ld      hl,(#4dc5)              ; @1358
        inc     hl                      ; @135B
        ld      (#4dc5),hl              ; @135C
        ld      de,#01b8                ; @135F
        and     a                       ; @1362
        sbc     hl,de                   ; @1363
        ret     nz                      ; @1365

        ld      hl,#4e14                ; @1366
        dec     (hl)                    ; @1369
        ld      hl,#4e15                ; @136A
        dec     (hl)                    ; @136D
        call    #2675                   ; @136E
        ld      hl,#4e04                ; @1371
        inc     (hl)                    ; @1374
        ret                             ; @1375

        ld      a,(#4da6)               ; @1376
        and     a                       ; @1379
        ret     z                       ; @137A

        ld      ix,#4da7                ; @137B
        ld      a,(ix+#00)              ; @137F
        or      (ix+#01)                ; @1382
        or      (ix+#02)                ; @1385
        or      (ix+#03)                ; @1388
        jp      z,#1398                 ; @138B
        ld      hl,(#4dcb)              ; @138E
        dec     hl                      ; @1391
        ld      (#4dcb),hl              ; @1392
        ld      a,h                     ; @1395
        or      l                       ; @1396
        ret     nz                      ; @1397

        ld      hl,#4c0b                ; @1398
        ld      (hl),#09                ; @139B
        ld      a,(#4dac)               ; @139D
        and     a                       ; @13A0
        jp      nz,#13a7                ; @13A1
        ld      (#4da7),a               ; @13A4
        ld      a,(#4dad)               ; @13A7
        and     a                       ; @13AA
        jp      nz,#13b1                ; @13AB
        ld      (#4da8),a               ; @13AE
        ld      a,(#4dae)               ; @13B1
        and     a                       ; @13B4
        jp      nz,#13bb                ; @13B5
        ld      (#4da9),a               ; @13B8
        ld      a,(#4daf)               ; @13BB
        and     a                       ; @13BE
        jp      nz,#13c5                ; @13BF
        ld      (#4daa),a               ; @13C2
        xor     a                       ; @13C5
        ld      (#4dcb),a               ; @13C6
        ld      (#4dcc),a               ; @13C9
        ld      (#4da6),a               ; @13CC
        ld      (#4dc8),a               ; @13CF
        ld      (#4dd0),a               ; @13D2
        ld      hl,#4eac                ; @13D5
        res     5,(hl)                  ; @13D8
        res     7,(hl)                  ; @13DA
        ret                             ; @13DC

        ld      hl,#4d9e                ; @13DD
        ld      a,(#4e0e)               ; @13E0
        cp      (hl)                    ; @13E3
        jp      z,#13ee                 ; @13E4
        ld      hl,#0000                ; @13E7
        ld      (#4d97),hl              ; @13EA
        ret                             ; @13ED

        ld      hl,(#4d97)              ; @13EE
        inc     hl                      ; @13F1
        ld      (#4d97),hl              ; @13F2
        ld      de,(#4d95)              ; @13F5
        and     a                       ; @13F9
        sbc     hl,de                   ; @13FA
        ret     nz                      ; @13FC

        ld      hl,#0000                ; @13FD
        ld      (#4d97),hl              ; @1400
        ld      a,(#4da1)               ; @1403
        and     a                       ; @1406
        push    af                      ; @1407
        call    z,#2086                 ; @1408
        pop     af                      ; @140B
        ret     z                       ; @140C

        ld      a,(#4da2)               ; @140D
        and     a                       ; @1410
        push    af                      ; @1411
        call    z,#20a9                 ; @1412
        pop     af                      ; @1415
        ret     z                       ; @1416

        ld      a,(#4da3)               ; @1417
        and     a                       ; @141A
        call    z,#20d1                 ; @141B
        ret                             ; @141E

        ld      a,(#4e72)               ; @141F
        ld      b,a                     ; @1422
        ld      a,(#4e09)               ; @1423
        and     b                       ; @1426
        ret     z                       ; @1427

        ld      b,a                     ; @1428
        ld      ix,#4c00                ; @1429
        ld      e,#08                   ; @142D
        ld      c,#08                   ; @142F
        ld      d,#07                   ; @1431
        ld      a,(#4d00)               ; @1433
        add     a,e                     ; @1436
        ld      (ix+#13),a              ; @1437
        ld      a,(#4d01)               ; @143A
        cpl                             ; @143D
        add     a,d                     ; @143E
        ld      (ix+#12),a              ; @143F
        ld      a,(#4d02)               ; @1442
        add     a,e                     ; @1445
        ld      (ix+#15),a              ; @1446
        ld      a,(#4d03)               ; @1449
        cpl                             ; @144C
        add     a,d                     ; @144D
        ld      (ix+#14),a              ; @144E
        ld      a,(#4d04)               ; @1451
        add     a,e                     ; @1454
        ld      (ix+#17),a              ; @1455
        ld      a,(#4d05)               ; @1458
        cpl                             ; @145B
        add     a,c                     ; @145C
        ld      (ix+#16),a              ; @145D
        ld      a,(#4d06)               ; @1460
        add     a,e                     ; @1463
        ld      (ix+#19),a              ; @1464
        ld      a,(#4d07)               ; @1467
        cpl                             ; @146A
        add     a,c                     ; @146B
        ld      (ix+#18),a              ; @146C
        ld      a,(#4d08)               ; @146F
        add     a,e                     ; @1472
        ld      (ix+#1b),a              ; @1473
        ld      a,(#4d09)               ; @1476
        cpl                             ; @1479
        add     a,c                     ; @147A
        ld      (ix+#1a),a              ; @147B
        ld      a,(#4dd2)               ; @147E
        add     a,e                     ; @1481
        ld      (ix+#1d),a              ; @1482
        ld      a,(#4dd3)               ; @1485
        cpl                             ; @1488
        add     a,c                     ; @1489
        ld      (ix+#1c),a              ; @148A
        jp      #14fe                   ; @148D
        ld      a,(#4e72)               ; @1490
        ld      b,a                     ; @1493
        ld      a,(#4e09)               ; @1494
        and     b                       ; @1497
        ret     nz                      ; @1498

        ld      b,a                     ; @1499
        ld      e,#09                   ; @149A
        ld      c,#07                   ; @149C
        ld      d,#06                   ; @149E
        ld      ix,#4c00                ; @14A0
        ld      a,(#4d00)               ; @14A4
        cpl                             ; @14A7
        add     a,e                     ; @14A8
        ld      (ix+#13),a              ; @14A9
        ld      a,(#4d01)               ; @14AC
        add     a,d                     ; @14AF
        ld      (ix+#12),a              ; @14B0
        ld      a,(#4d02)               ; @14B3
        cpl                             ; @14B6
        add     a,e                     ; @14B7
        ld      (ix+#15),a              ; @14B8
        ld      a,(#4d03)               ; @14BB
        add     a,d                     ; @14BE
        ld      (ix+#14),a              ; @14BF
        ld      a,(#4d04)               ; @14C2
        cpl                             ; @14C5
        add     a,e                     ; @14C6
        ld      (ix+#17),a              ; @14C7
        ld      a,(#4d05)               ; @14CA
        add     a,c                     ; @14CD
        ld      (ix+#16),a              ; @14CE
        ld      a,(#4d06)               ; @14D1
        cpl                             ; @14D4
        add     a,e                     ; @14D5
        ld      (ix+#19),a              ; @14D6
        ld      a,(#4d07)               ; @14D9
        add     a,c                     ; @14DC
        ld      (ix+#18),a              ; @14DD
        ld      a,(#4d08)               ; @14E0
        cpl                             ; @14E3
        add     a,e                     ; @14E4
        ld      (ix+#1b),a              ; @14E5
        ld      a,(#4d09)               ; @14E8
        add     a,c                     ; @14EB
        ld      (ix+#1a),a              ; @14EC
        ld      a,(#4dd2)               ; @14EF
        cpl                             ; @14F2
        add     a,e                     ; @14F3
        ld      (ix+#1d),a              ; @14F4
        ld      a,(#4dd3)               ; @14F7
        add     a,c                     ; @14FA
        ld      (ix+#1c),a              ; @14FB
        ld      a,(#4da5)               ; @14FE
        and     a                       ; @1501
        jp      nz,#154b                ; @1502
        ld      a,(#4da4)               ; @1505
        and     a                       ; @1508
        jp      nz,#15b4                ; @1509
        ld      hl,#151c                ; @150C
        push    hl                      ; @150F
        ld      a,(#4d30)               ; @1510
        rst     #20                     ; @1513
        adc     a,h                     ; @1514
        ld      d,#b1                   ; @1515
        ld      d,#d6                   ; @1517
        ld      d,#f7                   ; @1519
        ld      d,#78                   ; @151B
        and     a                       ; @151D
        jr      z,#154b                 ; @151E  (43)
        ld      c,#c0                   ; @1520
        ld      a,(#4c0a)               ; @1522
        ld      d,a                     ; @1525
        and     c                       ; @1526
        jr      nz,#152e                ; @1527  (5)
        ld      a,d                     ; @1529
        or      c                       ; @152A
        jp      #1548                   ; @152B
        ld      a,(#4d30)               ; @152E
        cp      #02                     ; @1531
        jr      nz,#153e                ; @1533  (9)
        bit     7,d                     ; @1535
        jr      z,#154b                 ; @1537  (18)
        ld      a,d                     ; @1539
        xor     c                       ; @153A
        jp      #1548                   ; @153B
        cp      #03                     ; @153E
        jr      nz,#154b                ; @1540  (9)
        bit     6,d                     ; @1542
        jr      z,#154b                 ; @1544  (5)
        ld      a,d                     ; @1546
        xor     c                       ; @1547
        ld      (#4c0a),a               ; @1548
        ld      hl,#4dc0                ; @154B
        ld      d,(hl)                  ; @154E
        ld      a,#1c                   ; @154F
        add     a,d                     ; @1551
        ld      (ix+#02),a              ; @1552
        ld      (ix+#04),a              ; @1555
        ld      (ix+#06),a              ; @1558
        ld      (ix+#08),a              ; @155B
        ld      c,#20                   ; @155E
        ld      a,(#4dac)               ; @1560
        and     a                       ; @1563
        jr      nz,#156c                ; @1564  (6)
        ld      a,(#4da7)               ; @1566
        and     a                       ; @1569
        jr      nz,#1575                ; @156A  (9)
        ld      a,(#4d2c)               ; @156C
        add     a,a                     ; @156F
        add     a,d                     ; @1570
        add     a,c                     ; @1571
        ld      (ix+#02),a              ; @1572
        ld      a,(#4dad)               ; @1575
        and     a                       ; @1578
        jr      nz,#1581                ; @1579  (6)
        ld      a,(#4da8)               ; @157B
        and     a                       ; @157E
        jr      nz,#158a                ; @157F  (9)
        ld      a,(#4d2d)               ; @1581
        add     a,a                     ; @1584
        add     a,d                     ; @1585
        add     a,c                     ; @1586
        ld      (ix+#04),a              ; @1587
        ld      a,(#4dae)               ; @158A
        and     a                       ; @158D
        jr      nz,#1596                ; @158E  (6)
        ld      a,(#4da9)               ; @1590
        and     a                       ; @1593
        jr      nz,#159f                ; @1594  (9)
        ld      a,(#4d2e)               ; @1596
        add     a,a                     ; @1599
        add     a,d                     ; @159A
        add     a,c                     ; @159B
        ld      (ix+#06),a              ; @159C
        ld      a,(#4daf)               ; @159F
        and     a                       ; @15A2
        jr      nz,#15ab                ; @15A3  (6)
        ld      a,(#4daa)               ; @15A5
        and     a                       ; @15A8
        jr      nz,#15b4                ; @15A9  (9)
        ld      a,(#4d2f)               ; @15AB
        add     a,a                     ; @15AE
        add     a,d                     ; @15AF
        add     a,c                     ; @15B0
        ld      (ix+#08),a              ; @15B1
        call    #15e6                   ; @15B4
        call    #162d                   ; @15B7
        call    #1652                   ; @15BA
        ld      a,b                     ; @15BD
        and     a                       ; @15BE
        ret     z                       ; @15BF

        ld      c,#c0                   ; @15C0
        ld      a,(#4c02)               ; @15C2
        or      c                       ; @15C5
        ld      (#4c02),a               ; @15C6
        ld      a,(#4c04)               ; @15C9
        or      c                       ; @15CC
        ld      (#4c04),a               ; @15CD
        ld      a,(#4c06)               ; @15D0
        or      c                       ; @15D3
        ld      (#4c06),a               ; @15D4
        ld      a,(#4c08)               ; @15D7
        or      c                       ; @15DA
        ld      (#4c08),a               ; @15DB
        ld      a,(#4c0c)               ; @15DE
        or      c                       ; @15E1
        ld      (#4c0c),a               ; @15E2
        ret                             ; @15E5

        ld      a,(#4e06)               ; @15E6
        sub     #05                     ; @15E9
        ret     c                       ; @15EB

        ld      a,(#4d09)               ; @15EC
        and     #0f                     ; @15EF
        cp      #0c                     ; @15F1
        jr      c,#15f9                 ; @15F3  (4)
        ld      d,#18                   ; @15F5
        jr      #160b                   ; @15F7  (18)
        cp      #08                     ; @15F9
        jr      c,#1601                 ; @15FB  (4)
        ld      d,#14                   ; @15FD
        jr      #160b                   ; @15FF  (10)
        cp      #04                     ; @1601
        jr      c,#1609                 ; @1603  (4)
        ld      d,#10                   ; @1605
        jr      #160b                   ; @1607  (2)
        ld      d,#14                   ; @1609
        ld      (ix+#04),d              ; @160B
        inc     d                       ; @160E
        ld      (ix+#06),d              ; @160F
        inc     d                       ; @1612
        ld      (ix+#08),d              ; @1613
        inc     d                       ; @1616
        ld      (ix+#0c),d              ; @1617
        ld      (ix+#0a),#3f            ; @161A
        ld      d,#16                   ; @161E
        ld      (ix+#05),d              ; @1620
        ld      (ix+#07),d              ; @1623
        ld      (ix+#09),d              ; @1626
        ld      (ix+#0d),d              ; @1629
        ret                             ; @162C

        ld      a,(#4e07)               ; @162D
        and     a                       ; @1630
        ret     z                       ; @1631

        ld      d,a                     ; @1632
        ld      a,(#4d3a)               ; @1633
        sub     #3d                     ; @1636
        jr      nz,#163e                ; @1638  (4)
        ld      (ix+#0b),#00            ; @163A
        ld      a,d                     ; @163E
        cp      #0a                     ; @163F
        ret     c                       ; @1641

        ld      (ix+#02),#32            ; @1642
        ld      (ix+#03),#1d            ; @1646
        cp      #0c                     ; @164A
        ret     c                       ; @164C

        ld      (ix+#02),#33            ; @164D
        ret                             ; @1651

        ld      a,(#4e08)               ; @1652
        and     a                       ; @1655
        ret     z                       ; @1656

        ld      d,a                     ; @1657
        ld      a,(#4d3a)               ; @1658
        sub     #3d                     ; @165B
        jr      nz,#1663                ; @165D  (4)
        ld      (ix+#0b),#00            ; @165F
        ld      a,d                     ; @1663
        cp      #01                     ; @1664
        ret     c                       ; @1666

        ld      a,(#4dc0)               ; @1667
        ld      e,#08                   ; @166A
        add     a,e                     ; @166C
        ld      (ix+#02),a              ; @166D
        ld      a,d                     ; @1670
        cp      #03                     ; @1671
        ret     c                       ; @1673

        ld      a,(#4d01)               ; @1674
        and     #08                     ; @1677
        rrca                            ; @1679
        rrca                            ; @167A
        rrca                            ; @167B
        ld      e,#0a                   ; @167C
        add     a,e                     ; @167E
        ld      (ix+#0c),a              ; @167F
        inc     a                       ; @1682
        inc     a                       ; @1683
        ld      (ix+#02),a              ; @1684
        ld      (ix+#0d),#1e            ; @1687
        ret                             ; @168B

        ld      a,(#4d09)               ; @168C
        and     #07                     ; @168F
        cp      #06                     ; @1691
        jr      c,#169a                 ; @1693  (5)
        ld      (ix+#0a),#30            ; @1695
        ret                             ; @1699

        cp      #04                     ; @169A
        jr      c,#16a3                 ; @169C  (5)
        ld      (ix+#0a),#2e            ; @169E
        ret                             ; @16A2

        cp      #02                     ; @16A3
        jr      c,#16ac                 ; @16A5  (5)
        ld      (ix+#0a),#2c            ; @16A7
        ret                             ; @16AB

        ld      (ix+#0a),#2e            ; @16AC
        ret                             ; @16B0

        ld      a,(#4d08)               ; @16B1
        and     #07                     ; @16B4
        cp      #06                     ; @16B6
        jr      c,#16bf                 ; @16B8  (5)
        ld      (ix+#0a),#2f            ; @16BA
        ret                             ; @16BE

        cp      #04                     ; @16BF
        jr      c,#16c8                 ; @16C1  (5)
        ld      (ix+#0a),#2d            ; @16C3
        ret                             ; @16C7

        cp      #02                     ; @16C8
        jr      c,#16d1                 ; @16CA  (5)
        ld      (ix+#0a),#2f            ; @16CC
        ret                             ; @16D0

        ld      (ix+#0a),#30            ; @16D1
        ret                             ; @16D5

        ld      a,(#4d09)               ; @16D6
        and     #07                     ; @16D9
        cp      #06                     ; @16DB
        jr      c,#16e7                 ; @16DD  (8)
        ld      e,#2e                   ; @16DF
        set     7,e                     ; @16E1
        ld      (ix+#0a),e              ; @16E3
        ret                             ; @16E6

        cp      #04                     ; @16E7
        jr      c,#16ef                 ; @16E9  (4)
        ld      e,#2c                   ; @16EB
        jr      #16e1                   ; @16ED  (-14)
        cp      #02                     ; @16EF
        jr      nc,#16df                ; @16F1  (-20)
        ld      e,#30                   ; @16F3
        jr      #16e1                   ; @16F5  (-22)
        ld      a,(#4d08)               ; @16F7
        and     #07                     ; @16FA
        cp      #06                     ; @16FC
        jr      c,#1705                 ; @16FE  (5)
        ld      (ix+#0a),#30            ; @1700
        ret                             ; @1704

        cp      #04                     ; @1705
        jr      c,#1711                 ; @1707  (8)
        ld      e,#2f                   ; @1709
        set     6,e                     ; @170B
        ld      (ix+#0a),e              ; @170D
        ret                             ; @1710

        cp      #02                     ; @1711
        jr      c,#1719                 ; @1713  (4)
        ld      e,#2d                   ; @1715
        jr      #170b                   ; @1717  (-14)
        ld      e,#2f                   ; @1719
        jr      #170b                   ; @171B  (-18)
        ld      b,#04                   ; @171D
        ld      de,(#4d39)              ; @171F
        ld      a,(#4daf)               ; @1723
        and     a                       ; @1726
        jr      nz,#1732                ; @1727  (9)
        ld      hl,(#4d37)              ; @1729
        and     a                       ; @172C
        sbc     hl,de                   ; @172D
        jp      z,#1763                 ; @172F
        dec     b                       ; @1732
        ld      a,(#4dae)               ; @1733
        and     a                       ; @1736
        jr      nz,#1742                ; @1737  (9)
        ld      hl,(#4d35)              ; @1739
        and     a                       ; @173C
        sbc     hl,de                   ; @173D
        jp      z,#1763                 ; @173F
        dec     b                       ; @1742
        ld      a,(#4dad)               ; @1743
        and     a                       ; @1746
        jr      nz,#1752                ; @1747  (9)
        ld      hl,(#4d33)              ; @1749
        and     a                       ; @174C
        sbc     hl,de                   ; @174D
        jp      z,#1763                 ; @174F
        dec     b                       ; @1752
        ld      a,(#4dac)               ; @1753
        and     a                       ; @1756
        jr      nz,#1762                ; @1757  (9)
        ld      hl,(#4d31)              ; @1759
        and     a                       ; @175C
        sbc     hl,de                   ; @175D
        jp      z,#1763                 ; @175F
        dec     b                       ; @1762
        ld      a,b                     ; @1763
        ld      (#4da4),a               ; @1764
        ld      (#4da5),a               ; @1767
        and     a                       ; @176A
        ret     z                       ; @176B

        ld      hl,#4da6                ; @176C
        ld      e,a                     ; @176F
        ld      d,#00                   ; @1770
        add     hl,de                   ; @1772
        ld      a,(hl)                  ; @1773
        and     a                       ; @1774
        ret     z                       ; @1775

        xor     a                       ; @1776
        ld      (#4da5),a               ; @1777
        ld      hl,#4dd0                ; @177A
        inc     (hl)                    ; @177D
        ld      b,(hl)                  ; @177E
        inc     b                       ; @177F
        call    #2a5a                   ; @1780
        ld      hl,#4ebc                ; @1783
        set     3,(hl)                  ; @1786
        ret                             ; @1788

        ld      a,(#4da4)               ; @1789
        and     a                       ; @178C
        ret     nz                      ; @178D

        ld      a,(#4da6)               ; @178E
        and     a                       ; @1791
        ret     z                       ; @1792

        ld      c,#04                   ; @1793
        ld      b,#04                   ; @1795
        ld      ix,#4d08                ; @1797
        ld      a,(#4daf)               ; @179B
        and     a                       ; @179E
        jr      nz,#17b4                ; @179F  (19)
        ld      a,(#4d06)               ; @17A1
        sub     (ix+#00)                ; @17A4
        cp      c                       ; @17A7
        jr      nc,#17b4                ; @17A8  (10)
        ld      a,(#4d07)               ; @17AA
        sub     (ix+#01)                ; @17AD
        cp      c                       ; @17B0
        jp      c,#1763                 ; @17B1
        dec     b                       ; @17B4
        ld      a,(#4dae)               ; @17B5
        and     a                       ; @17B8
        jr      nz,#17ce                ; @17B9  (19)
        ld      a,(#4d04)               ; @17BB
        sub     (ix+#00)                ; @17BE
        cp      c                       ; @17C1
        jr      nc,#17ce                ; @17C2  (10)
        ld      a,(#4d05)               ; @17C4
        sub     (ix+#01)                ; @17C7
        cp      c                       ; @17CA
        jp      c,#1763                 ; @17CB
        dec     b                       ; @17CE
        ld      a,(#4dad)               ; @17CF
        and     a                       ; @17D2
        jr      nz,#17e8                ; @17D3  (19)
        ld      a,(#4d02)               ; @17D5
        sub     (ix+#00)                ; @17D8
        cp      c                       ; @17DB
        jr      nc,#17e8                ; @17DC  (10)
        ld      a,(#4d03)               ; @17DE
        sub     (ix+#01)                ; @17E1
        cp      c                       ; @17E4
        jp      c,#1763                 ; @17E5
        dec     b                       ; @17E8
        ld      a,(#4dac)               ; @17E9
        and     a                       ; @17EC
        jr      nz,#1802                ; @17ED  (19)
        ld      a,(#4d00)               ; @17EF
        sub     (ix+#00)                ; @17F2
        cp      c                       ; @17F5
        jr      nc,#1802                ; @17F6  (10)
        ld      a,(#4d01)               ; @17F8
        sub     (ix+#01)                ; @17FB
        cp      c                       ; @17FE
        jp      c,#1763                 ; @17FF
        dec     b                       ; @1802
        jp      #1763                   ; @1803
        ld      hl,#4d9d                ; @1806
        ld      a,#ff                   ; @1809
        cp      (hl)                    ; @180B
        jp      z,#1811                 ; @180C
        dec     (hl)                    ; @180F
        ret                             ; @1810

        ld      a,(#4da6)               ; @1811
        and     a                       ; @1814
        jp      z,#182f                 ; @1815
        ld      hl,(#4d4c)              ; @1818
        add     hl,hl                   ; @181B
        ld      (#4d4c),hl              ; @181C
        ld      hl,(#4d4a)              ; @181F
        adc     hl,hl                   ; @1822
        ld      (#4d4a),hl              ; @1824
        ret     nc                      ; @1827

        ld      hl,#4d4c                ; @1828
        inc     (hl)                    ; @182B
        jp      #1843                   ; @182C
        ld      hl,(#4d48)              ; @182F
        add     hl,hl                   ; @1832
        ld      (#4d48),hl              ; @1833
        ld      hl,(#4d46)              ; @1836
        adc     hl,hl                   ; @1839
        ld      (#4d46),hl              ; @183B
        ret     nc                      ; @183E

        ld      hl,#4d48                ; @183F
        inc     (hl)                    ; @1842
        ld      a,(#4e0e)               ; @1843
        ld      (#4d9e),a               ; @1846
        ld      a,(#4e72)               ; @1849
        ld      c,a                     ; @184C
        ld      a,(#4e09)               ; @184D
        and     c                       ; @1850
        ld      c,a                     ; @1851
        ld      hl,#4d3a                ; @1852
        ld      a,(hl)                  ; @1855
        ld      b,#21                   ; @1856
        sub     b                       ; @1858
        jr      c,#1864                 ; @1859  (9)
        ld      a,(hl)                  ; @185B
        ld      b,#3b                   ; @185C
        sub     b                       ; @185E
        jr      nc,#1864                ; @185F  (3)
        jp      #18ab                   ; @1861
        ld      a,#01                   ; @1864
        ld      (#4dbf),a               ; @1866
        ld      a,(#4e00)               ; @1869
        cp      #01                     ; @186C
        jp      z,#1a19                 ; @186E
        ld      a,(#4e04)               ; @1871
        cp      #10                     ; @1874
        jp      nc,#1a19                ; @1876
        ld      a,c                     ; @1879
        and     a                       ; @187A
        jr      z,#1883                 ; @187B  (6)
        ld      a,(#5040)               ; @187D
        jp      #1886                   ; @1880
        ld      a,(#5000)               ; @1883
        bit     1,a                     ; @1886
        jp      nz,#1899                ; @1888
        ld      hl,(#3303)              ; @188B
        ld      a,#02                   ; @188E
        ld      (#4d30),a               ; @1890
        ld      (#4d1c),hl              ; @1893
        jp      #1950                   ; @1896
        bit     2,a                     ; @1899
        jp      nz,#1950                ; @189B
        ld      hl,(#32ff)              ; @189E
        xor     a                       ; @18A1
        ld      (#4d30),a               ; @18A2
        ld      (#4d1c),hl              ; @18A5
        jp      #1950                   ; @18A8
        ld      a,(#4e00)               ; @18AB
        cp      #01                     ; @18AE
        jp      z,#1a19                 ; @18B0
        ld      a,(#4e04)               ; @18B3
        cp      #10                     ; @18B6
        jp      nc,#1a19                ; @18B8
        ld      a,c                     ; @18BB
        and     a                       ; @18BC
        jr      z,#18c5                 ; @18BD  (6)
        ld      a,(#5040)               ; @18BF
        jp      #18c8                   ; @18C2
        ld      a,(#5000)               ; @18C5
        bit     1,a                     ; @18C8
        jp      z,#1ac9                 ; @18CA
        bit     2,a                     ; @18CD
        jp      z,#1ad9                 ; @18CF
        bit     0,a                     ; @18D2
        jp      z,#1ae8                 ; @18D4
        bit     3,a                     ; @18D7
        jp      z,#1af8                 ; @18D9
        ld      hl,(#4d1c)              ; @18DC
        ld      (#4d26),hl              ; @18DF
        ld      b,#01                   ; @18E2
        ld      ix,#4d26                ; @18E4
        ld      iy,#4d39                ; @18E8
        call    #200f                   ; @18EC
        and     #c0                     ; @18EF
        sub     #c0                     ; @18F1
        jr      nz,#1940                ; @18F3  (75)
        dec     b                       ; @18F5
        jp      nz,#1916                ; @18F6
        ld      a,(#4d30)               ; @18F9
        rrca                            ; @18FC
        jp      c,#190b                 ; @18FD
        ld      a,(#4d09)               ; @1900
        and     #07                     ; @1903
        cp      #04                     ; @1905
        ret     z                       ; @1907

        jp      #1940                   ; @1908
        ld      a,(#4d08)               ; @190B
        and     #07                     ; @190E
        cp      #04                     ; @1910
        ret     z                       ; @1912

        jp      #1940                   ; @1913
        ld      ix,#4d1c                ; @1916
        call    #200f                   ; @191A
        and     #c0                     ; @191D
        sub     #c0                     ; @191F
        jr      nz,#1950                ; @1921  (45)
        ld      a,(#4d30)               ; @1923
        rrca                            ; @1926
        jp      c,#1935                 ; @1927
        ld      a,(#4d09)               ; @192A
        and     #07                     ; @192D
        cp      #04                     ; @192F
        ret     z                       ; @1931

        jp      #1950                   ; @1932
        ld      a,(#4d08)               ; @1935
        and     #07                     ; @1938
        cp      #04                     ; @193A
        ret     z                       ; @193C

        jp      #1950                   ; @193D
        ld      hl,(#4d26)              ; @1940
        ld      (#4d1c),hl              ; @1943
        dec     b                       ; @1946
        jp      z,#1950                 ; @1947
        ld      a,(#4d3c)               ; @194A
        ld      (#4d30),a               ; @194D
        ld      ix,#4d1c                ; @1950
        ld      iy,#4d08                ; @1954
        call    #2000                   ; @1958
        ld      a,(#4d30)               ; @195B
        rrca                            ; @195E
        jp      c,#1975                 ; @195F
        ld      a,l                     ; @1962
        and     #07                     ; @1963
        cp      #04                     ; @1965
        jp      z,#1985                 ; @1967
        jp      c,#1971                 ; @196A
        dec     l                       ; @196D
        jp      #1985                   ; @196E
        inc     l                       ; @1971
        jp      #1985                   ; @1972
        ld      a,h                     ; @1975
        and     #07                     ; @1976
        cp      #04                     ; @1978
        jp      z,#1985                 ; @197A
        jp      c,#1984                 ; @197D
        dec     h                       ; @1980
        jp      #1985                   ; @1981
        inc     h                       ; @1984
        ld      (#4d08),hl              ; @1985
        call    #2018                   ; @1988
        ld      (#4d39),hl              ; @198B
        ld      ix,#4dbf                ; @198E
        ld      a,(ix+#00)              ; @1992
        ld      (ix+#00),#00            ; @1995
        and     a                       ; @1999
        ret     nz                      ; @199A

        ld      a,(#4dd2)               ; @199B
        and     a                       ; @199E
        jr      z,#19cd                 ; @199F  (44)
        ld      a,(#4dd4)               ; @19A1
        and     a                       ; @19A4
        jr      z,#19cd                 ; @19A5  (38)
        ld      hl,(#4d08)              ; @19A7
        ld      de,#8094                ; @19AA
        and     a                       ; @19AD
        sbc     hl,de                   ; @19AE
        jr      nz,#19cd                ; @19B0  (27)
        ld      b,#19                   ; @19B2
        ld      c,a                     ; @19B4
        call    #0042                   ; @19B5
        ld      c,#15                   ; @19B8
        add     a,c                     ; @19BA
        ld      c,a                     ; @19BB
        ld      b,#1c                   ; @19BC
        call    #0042                   ; @19BE
        call    #1004                   ; @19C1
        rst     #30                     ; @19C4
        ld      d,h                     ; @19C5
        dec     b                       ; @19C6
        nop                             ; @19C7
        ld      hl,#4ebc                ; @19C8
        set     2,(hl)                  ; @19CB
        ld      a,#ff                   ; @19CD
        ld      (#4d9d),a               ; @19CF
        ld      hl,(#4d39)              ; @19D2
        call    #0065                   ; @19D5
        ld      a,(hl)                  ; @19D8
        cp      #10                     ; @19D9
        jr      z,#19e0                 ; @19DB  (3)
        cp      #14                     ; @19DD
        ret     nz                      ; @19DF

        ld      ix,#4e0e                ; @19E0
        inc     (ix+#00)                ; @19E4
        and     #0f                     ; @19E7
        srl     a                       ; @19E9
        ld      b,#40                   ; @19EB
        ld      (hl),b                  ; @19ED
        ld      b,#19                   ; @19EE
        ld      c,a                     ; @19F0
        srl     c                       ; @19F1
        call    #0042                   ; @19F3
        inc     a                       ; @19F6
        cp      #01                     ; @19F7
        jp      z,#19fd                 ; @19F9
        add     a,a                     ; @19FC
        ld      (#4d9d),a               ; @19FD
        call    #1b08                   ; @1A00
        call    #1a6a                   ; @1A03
        ld      hl,#4ebc                ; @1A06
        ld      a,(#4e0e)               ; @1A09
        rrca                            ; @1A0C
        jr      c,#1a14                 ; @1A0D  (5)
        set     0,(hl)                  ; @1A0F
        res     1,(hl)                  ; @1A11
        ret                             ; @1A13

        res     0,(hl)                  ; @1A14
        set     1,(hl)                  ; @1A16
        ret                             ; @1A18

        ld      hl,#4d1c                ; @1A19
        ld      a,(hl)                  ; @1A1C
        and     a                       ; @1A1D
        jp      z,#1a2e                 ; @1A1E
        ld      a,(#4d08)               ; @1A21
        and     #07                     ; @1A24
        cp      #04                     ; @1A26
        jp      z,#1a38                 ; @1A28
        jp      #1a5c                   ; @1A2B
        ld      a,(#4d09)               ; @1A2E
        and     #07                     ; @1A31
        cp      #04                     ; @1A33
        jp      nz,#1a5c                ; @1A35
        ld      a,#05                   ; @1A38
        call    #1ed0                   ; @1A3A
        jr      c,#1a42                 ; @1A3D  (3)
        rst     #28                     ; @1A3F
        rla                             ; @1A40
        nop                             ; @1A41
        ld      ix,#4d26                ; @1A42
        ld      iy,#4d12                ; @1A46
        call    #2000                   ; @1A4A
        ld      (#4d12),hl              ; @1A4D
        ld      hl,(#4d26)              ; @1A50
        ld      (#4d1c),hl              ; @1A53
        ld      a,(#4d3c)               ; @1A56
        ld      (#4d30),a               ; @1A59
        ld      ix,#4d1c                ; @1A5C
        ld      iy,#4d08                ; @1A60
        call    #2000                   ; @1A64
        jp      #1985                   ; @1A67
        ld      a,(#4d9d)               ; @1A6A
        cp      #06                     ; @1A6D
        ret     nz                      ; @1A6F

        ld      hl,(#4dbd)              ; @1A70
        ld      (#4dcb),hl              ; @1A73
        ld      a,#01                   ; @1A76
        ld      (#4da6),a               ; @1A78
        ld      (#4da7),a               ; @1A7B
        ld      (#4da8),a               ; @1A7E
        ld      (#4da9),a               ; @1A81
        ld      (#4daa),a               ; @1A84
        ld      (#4db1),a               ; @1A87
        ld      (#4db2),a               ; @1A8A
        ld      (#4db3),a               ; @1A8D
        ld      (#4db4),a               ; @1A90
        ld      (#4db5),a               ; @1A93
        xor     a                       ; @1A96
        ld      (#4dc8),a               ; @1A97
        ld      (#4dd0),a               ; @1A9A
        ld      ix,#4c00                ; @1A9D
        ld      (ix+#02),#1c            ; @1AA1
        ld      (ix+#04),#1c            ; @1AA5
        ld      (ix+#06),#1c            ; @1AA9
        ld      (ix+#08),#1c            ; @1AAD
        ld      (ix+#03),#11            ; @1AB1
        ld      (ix+#05),#11            ; @1AB5
        ld      (ix+#07),#11            ; @1AB9
        ld      (ix+#09),#11            ; @1ABD
        ld      hl,#4eac                ; @1AC1
        set     5,(hl)                  ; @1AC4
        res     7,(hl)                  ; @1AC6
        ret                             ; @1AC8

        ld      hl,(#3303)              ; @1AC9
        ld      a,#02                   ; @1ACC
        ld      (#4d3c),a               ; @1ACE
        ld      (#4d26),hl              ; @1AD1
        ld      b,#00                   ; @1AD4
        jp      #18e4                   ; @1AD6
        ld      hl,(#32ff)              ; @1AD9
        xor     a                       ; @1ADC
        ld      (#4d3c),a               ; @1ADD
        ld      (#4d26),hl              ; @1AE0
        ld      b,#00                   ; @1AE3
        jp      #18e4                   ; @1AE5
        ld      hl,(#3305)              ; @1AE8
        ld      a,#03                   ; @1AEB
        ld      (#4d3c),a               ; @1AED
        ld      (#4d26),hl              ; @1AF0
        ld      b,#00                   ; @1AF3
        jp      #18e4                   ; @1AF5
        ld      hl,(#3301)              ; @1AF8
        ld      a,#01                   ; @1AFB
        ld      (#4d3c),a               ; @1AFD
        ld      (#4d26),hl              ; @1B00
        ld      b,#00                   ; @1B03
        jp      #18e4                   ; @1B05
        ld      a,(#4e12)               ; @1B08
        and     a                       ; @1B0B
        jp      z,#1b14                 ; @1B0C
        ld      hl,#4d9f                ; @1B0F
        inc     (hl)                    ; @1B12
        ret                             ; @1B13

        ld      a,(#4da3)               ; @1B14
        and     a                       ; @1B17
        ret     nz                      ; @1B18

        ld      a,(#4da2)               ; @1B19
        and     a                       ; @1B1C
        jp      z,#1b25                 ; @1B1D
        ld      hl,#4e11                ; @1B20
        inc     (hl)                    ; @1B23
        ret                             ; @1B24

        ld      a,(#4da1)               ; @1B25
        and     a                       ; @1B28
        jp      z,#1b31                 ; @1B29
        ld      hl,#4e10                ; @1B2C
        inc     (hl)                    ; @1B2F
        ret                             ; @1B30

        ld      hl,#4e0f                ; @1B31
        inc     (hl)                    ; @1B34
        ret                             ; @1B35

        ld      a,(#4da0)               ; @1B36
        and     a                       ; @1B39
        ret     z                       ; @1B3A

        ld      a,(#4dac)               ; @1B3B
        and     a                       ; @1B3E
        ret     nz                      ; @1B3F

        call    #20d7                   ; @1B40
        ld      hl,(#4d31)              ; @1B43
        ld      bc,#4d99                ; @1B46
        call    #205a                   ; @1B49
        ld      a,(#4d99)               ; @1B4C
        and     a                       ; @1B4F
        jp      z,#1b6a                 ; @1B50
        ld      hl,(#4d60)              ; @1B53
        add     hl,hl                   ; @1B56
        ld      (#4d60),hl              ; @1B57
        ld      hl,(#4d5e)              ; @1B5A
        adc     hl,hl                   ; @1B5D
        ld      (#4d5e),hl              ; @1B5F
        ret     nc                      ; @1B62

        ld      hl,#4d60                ; @1B63
        inc     (hl)                    ; @1B66
        jp      #1bd8                   ; @1B67
        ld      a,(#4da7)               ; @1B6A
        and     a                       ; @1B6D
        jp      z,#1b88                 ; @1B6E
        ld      hl,(#4d5c)              ; @1B71
        add     hl,hl                   ; @1B74
        ld      (#4d5c),hl              ; @1B75
        ld      hl,(#4d5a)              ; @1B78
        adc     hl,hl                   ; @1B7B
        ld      (#4d5a),hl              ; @1B7D
        ret     nc                      ; @1B80

        ld      hl,#4d5c                ; @1B81
        inc     (hl)                    ; @1B84
        jp      #1bd8                   ; @1B85
        ld      a,(#4db7)               ; @1B88
        and     a                       ; @1B8B
        jp      z,#1ba6                 ; @1B8C
        ld      hl,(#4d50)              ; @1B8F
        add     hl,hl                   ; @1B92
        ld      (#4d50),hl              ; @1B93
        ld      hl,(#4d4e)              ; @1B96
        adc     hl,hl                   ; @1B99
        ld      (#4d4e),hl              ; @1B9B
        ret     nc                      ; @1B9E

        ld      hl,#4d50                ; @1B9F
        inc     (hl)                    ; @1BA2
        jp      #1bd8                   ; @1BA3
        ld      a,(#4db6)               ; @1BA6
        and     a                       ; @1BA9
        jp      z,#1bc4                 ; @1BAA
        ld      hl,(#4d54)              ; @1BAD
        add     hl,hl                   ; @1BB0
        ld      (#4d54),hl              ; @1BB1
        ld      hl,(#4d52)              ; @1BB4
        adc     hl,hl                   ; @1BB7
        ld      (#4d52),hl              ; @1BB9
        ret     nc                      ; @1BBC

        ld      hl,#4d54                ; @1BBD
        inc     (hl)                    ; @1BC0
        jp      #1bd8                   ; @1BC1
        ld      hl,(#4d58)              ; @1BC4
        add     hl,hl                   ; @1BC7
        ld      (#4d58),hl              ; @1BC8
        ld      hl,(#4d56)              ; @1BCB
        adc     hl,hl                   ; @1BCE
        ld      (#4d56),hl              ; @1BD0
        ret     nc                      ; @1BD3

        ld      hl,#4d58                ; @1BD4
        inc     (hl)                    ; @1BD7
        ld      hl,#4d14                ; @1BD8
        ld      a,(hl)                  ; @1BDB
        and     a                       ; @1BDC
        jp      z,#1bed                 ; @1BDD
        ld      a,(#4d00)               ; @1BE0
        and     #07                     ; @1BE3
        cp      #04                     ; @1BE5
        jp      z,#1bf7                 ; @1BE7
        jp      #1c36                   ; @1BEA
        ld      a,(#4d01)               ; @1BED
        and     #07                     ; @1BF0
        cp      #04                     ; @1BF2
        jp      nz,#1c36                ; @1BF4
        ld      a,#01                   ; @1BF7
        call    #1ed0                   ; @1BF9
        jr      c,#1c19                 ; @1BFC  (27)
        ld      a,(#4da7)               ; @1BFE
        and     a                       ; @1C01
        jp      z,#1c0b                 ; @1C02
        rst     #28                     ; @1C05
        inc     c                       ; @1C06
        nop                             ; @1C07
        jp      #1c19                   ; @1C08
        ld      hl,(#4d0a)              ; @1C0B
        call    #2052                   ; @1C0E
        ld      a,(hl)                  ; @1C11
        cp      #1a                     ; @1C12
        jr      z,#1c19                 ; @1C14  (3)
        rst     #28                     ; @1C16
        ex      af,af'                  ; @1C17
        nop                             ; @1C18
        call    #1efe                   ; @1C19
        ld      ix,#4d1e                ; @1C1C
        ld      iy,#4d0a                ; @1C20
        call    #2000                   ; @1C24
        ld      (#4d0a),hl              ; @1C27
        ld      hl,(#4d1e)              ; @1C2A
        ld      (#4d14),hl              ; @1C2D
        ld      a,(#4d2c)               ; @1C30
        ld      (#4d28),a               ; @1C33
        ld      ix,#4d14                ; @1C36
        ld      iy,#4d00                ; @1C3A
        call    #2000                   ; @1C3E
        ld      (#4d00),hl              ; @1C41
        call    #2018                   ; @1C44
        ld      (#4d31),hl              ; @1C47
        ret                             ; @1C4A

        ld      a,(#4da1)               ; @1C4B
        cp      #01                     ; @1C4E
        ret     nz                      ; @1C50

        ld      a,(#4dad)               ; @1C51
        and     a                       ; @1C54
        ret     nz                      ; @1C55

        ld      hl,(#4d33)              ; @1C56
        ld      bc,#4d9a                ; @1C59
        call    #205a                   ; @1C5C
        ld      a,(#4d9a)               ; @1C5F
        and     a                       ; @1C62
        jp      z,#1c7d                 ; @1C63
        ld      hl,(#4d6c)              ; @1C66
        add     hl,hl                   ; @1C69
        ld      (#4d6c),hl              ; @1C6A
        ld      hl,(#4d6a)              ; @1C6D
        adc     hl,hl                   ; @1C70
        ld      (#4d6a),hl              ; @1C72
        ret     nc                      ; @1C75

        ld      hl,#4d6c                ; @1C76
        inc     (hl)                    ; @1C79
        jp      #1caf                   ; @1C7A
        ld      a,(#4da8)               ; @1C7D
        and     a                       ; @1C80
        jp      z,#1c9b                 ; @1C81
        ld      hl,(#4d68)              ; @1C84
        add     hl,hl                   ; @1C87
        ld      (#4d68),hl              ; @1C88
        ld      hl,(#4d66)              ; @1C8B
        adc     hl,hl                   ; @1C8E
        ld      (#4d66),hl              ; @1C90
        ret     nc                      ; @1C93

        ld      hl,#4d68                ; @1C94
        inc     (hl)                    ; @1C97
        jp      #1caf                   ; @1C98
        ld      hl,(#4d64)              ; @1C9B
        add     hl,hl                   ; @1C9E
        ld      (#4d64),hl              ; @1C9F
        ld      hl,(#4d62)              ; @1CA2
        adc     hl,hl                   ; @1CA5
        ld      (#4d62),hl              ; @1CA7
        ret     nc                      ; @1CAA

        ld      hl,#4d64                ; @1CAB
        inc     (hl)                    ; @1CAE
        ld      hl,#4d16                ; @1CAF
        ld      a,(hl)                  ; @1CB2
        and     a                       ; @1CB3
        jp      z,#1cc4                 ; @1CB4
        ld      a,(#4d02)               ; @1CB7
        and     #07                     ; @1CBA
        cp      #04                     ; @1CBC
        jp      z,#1cce                 ; @1CBE
        jp      #1d0d                   ; @1CC1
        ld      a,(#4d03)               ; @1CC4
        and     #07                     ; @1CC7
        cp      #04                     ; @1CC9
        jp      nz,#1d0d                ; @1CCB
        ld      a,#02                   ; @1CCE
        call    #1ed0                   ; @1CD0
        jr      c,#1cf0                 ; @1CD3  (27)
        ld      a,(#4da8)               ; @1CD5
        and     a                       ; @1CD8
        jp      z,#1ce2                 ; @1CD9
        rst     #28                     ; @1CDC
        dec     c                       ; @1CDD
        nop                             ; @1CDE
        jp      #1cf0                   ; @1CDF
        ld      hl,(#4d0c)              ; @1CE2
        call    #2052                   ; @1CE5
        ld      a,(hl)                  ; @1CE8
        cp      #1a                     ; @1CE9
        jr      z,#1cf0                 ; @1CEB  (3)
        rst     #28                     ; @1CED
        add     hl,bc                   ; @1CEE
        nop                             ; @1CEF
        call    #1f25                   ; @1CF0
        ld      ix,#4d20                ; @1CF3
        ld      iy,#4d0c                ; @1CF7
        call    #2000                   ; @1CFB
        ld      (#4d0c),hl              ; @1CFE
        ld      hl,(#4d20)              ; @1D01
        ld      (#4d16),hl              ; @1D04
        ld      a,(#4d2d)               ; @1D07
        ld      (#4d29),a               ; @1D0A
        ld      ix,#4d16                ; @1D0D
        ld      iy,#4d02                ; @1D11
        call    #2000                   ; @1D15
        ld      (#4d02),hl              ; @1D18
        call    #2018                   ; @1D1B
        ld      (#4d33),hl              ; @1D1E
        ret                             ; @1D21

        ld      a,(#4da2)               ; @1D22
        cp      #01                     ; @1D25
        ret     nz                      ; @1D27

        ld      a,(#4dae)               ; @1D28
        and     a                       ; @1D2B
        ret     nz                      ; @1D2C

        ld      hl,(#4d35)              ; @1D2D
        ld      bc,#4d9b                ; @1D30
        call    #205a                   ; @1D33
        ld      a,(#4d9b)               ; @1D36
        and     a                       ; @1D39
        jp      z,#1d54                 ; @1D3A
        ld      hl,(#4d78)              ; @1D3D
        add     hl,hl                   ; @1D40
        ld      (#4d78),hl              ; @1D41
        ld      hl,(#4d76)              ; @1D44
        adc     hl,hl                   ; @1D47
        ld      (#4d76),hl              ; @1D49
        ret     nc                      ; @1D4C

        ld      hl,#4d78                ; @1D4D
        inc     (hl)                    ; @1D50
        jp      #1d86                   ; @1D51
        ld      a,(#4da9)               ; @1D54
        and     a                       ; @1D57
        jp      z,#1d72                 ; @1D58
        ld      hl,(#4d74)              ; @1D5B
        add     hl,hl                   ; @1D5E
        ld      (#4d74),hl              ; @1D5F
        ld      hl,(#4d72)              ; @1D62
        adc     hl,hl                   ; @1D65
        ld      (#4d72),hl              ; @1D67
        ret     nc                      ; @1D6A

        ld      hl,#4d74                ; @1D6B
        inc     (hl)                    ; @1D6E
        jp      #1d86                   ; @1D6F
        ld      hl,(#4d70)              ; @1D72
        add     hl,hl                   ; @1D75
        ld      (#4d70),hl              ; @1D76
        ld      hl,(#4d6e)              ; @1D79
        adc     hl,hl                   ; @1D7C
        ld      (#4d6e),hl              ; @1D7E
        ret     nc                      ; @1D81

        ld      hl,#4d70                ; @1D82
        inc     (hl)                    ; @1D85
        ld      hl,#4d18                ; @1D86
        ld      a,(hl)                  ; @1D89
        and     a                       ; @1D8A
        jp      z,#1d9b                 ; @1D8B
        ld      a,(#4d04)               ; @1D8E
        and     #07                     ; @1D91
        cp      #04                     ; @1D93
        jp      z,#1da5                 ; @1D95
        jp      #1de4                   ; @1D98
        ld      a,(#4d05)               ; @1D9B
        and     #07                     ; @1D9E
        cp      #04                     ; @1DA0
        jp      nz,#1de4                ; @1DA2
        ld      a,#03                   ; @1DA5
        call    #1ed0                   ; @1DA7
        jr      c,#1dc7                 ; @1DAA  (27)
        ld      a,(#4da9)               ; @1DAC
        and     a                       ; @1DAF
        jp      z,#1db9                 ; @1DB0
        rst     #28                     ; @1DB3
        ld      c,#00                   ; @1DB4
        jp      #1dc7                   ; @1DB6
        ld      hl,(#4d0e)              ; @1DB9
        call    #2052                   ; @1DBC
        ld      a,(hl)                  ; @1DBF
        cp      #1a                     ; @1DC0
        jr      z,#1dc7                 ; @1DC2  (3)
        rst     #28                     ; @1DC4
        ld      a,(bc)                  ; @1DC5
        nop                             ; @1DC6
        call    #1f4c                   ; @1DC7
        ld      ix,#4d22                ; @1DCA
        ld      iy,#4d0e                ; @1DCE
        call    #2000                   ; @1DD2
        ld      (#4d0e),hl              ; @1DD5
        ld      hl,(#4d22)              ; @1DD8
        ld      (#4d18),hl              ; @1DDB
        ld      a,(#4d2e)               ; @1DDE
        ld      (#4d2a),a               ; @1DE1
        ld      ix,#4d18                ; @1DE4
        ld      iy,#4d04                ; @1DE8
        call    #2000                   ; @1DEC
        ld      (#4d04),hl              ; @1DEF
        call    #2018                   ; @1DF2
        ld      (#4d35),hl              ; @1DF5
        ret                             ; @1DF8

        ld      a,(#4da3)               ; @1DF9
        cp      #01                     ; @1DFC
        ret     nz                      ; @1DFE

        ld      a,(#4daf)               ; @1DFF
        and     a                       ; @1E02
        ret     nz                      ; @1E03

        ld      hl,(#4d37)              ; @1E04
        ld      bc,#4d9c                ; @1E07
        call    #205a                   ; @1E0A
        ld      a,(#4d9c)               ; @1E0D
        and     a                       ; @1E10
        jp      z,#1e2b                 ; @1E11
        ld      hl,(#4d84)              ; @1E14
        add     hl,hl                   ; @1E17
        ld      (#4d84),hl              ; @1E18
        ld      hl,(#4d82)              ; @1E1B
        adc     hl,hl                   ; @1E1E
        ld      (#4d82),hl              ; @1E20
        ret     nc                      ; @1E23

        ld      hl,#4d84                ; @1E24
        inc     (hl)                    ; @1E27
        jp      #1e5d                   ; @1E28
        ld      a,(#4daa)               ; @1E2B
        and     a                       ; @1E2E
        jp      z,#1e49                 ; @1E2F
        ld      hl,(#4d80)              ; @1E32
        add     hl,hl                   ; @1E35
        ld      (#4d80),hl              ; @1E36
        ld      hl,(#4d7e)              ; @1E39
        adc     hl,hl                   ; @1E3C
        ld      (#4d7e),hl              ; @1E3E
        ret     nc                      ; @1E41

        ld      hl,#4d80                ; @1E42
        inc     (hl)                    ; @1E45
        jp      #1e5d                   ; @1E46
        ld      hl,(#4d7c)              ; @1E49
        add     hl,hl                   ; @1E4C
        ld      (#4d7c),hl              ; @1E4D
        ld      hl,(#4d7a)              ; @1E50
        adc     hl,hl                   ; @1E53
        ld      (#4d7a),hl              ; @1E55
        ret     nc                      ; @1E58

        ld      hl,#4d7c                ; @1E59
        inc     (hl)                    ; @1E5C
        ld      hl,#4d1a                ; @1E5D
        ld      a,(hl)                  ; @1E60
        and     a                       ; @1E61
        jp      z,#1e72                 ; @1E62
        ld      a,(#4d06)               ; @1E65
        and     #07                     ; @1E68
        cp      #04                     ; @1E6A
        jp      z,#1e7c                 ; @1E6C
        jp      #1ebb                   ; @1E6F
        ld      a,(#4d07)               ; @1E72
        and     #07                     ; @1E75
        cp      #04                     ; @1E77
        jp      nz,#1ebb                ; @1E79
        ld      a,#04                   ; @1E7C
        call    #1ed0                   ; @1E7E
        jr      c,#1e9e                 ; @1E81  (27)
        ld      a,(#4daa)               ; @1E83
        and     a                       ; @1E86
        jp      z,#1e90                 ; @1E87
        rst     #28                     ; @1E8A
        rrca                            ; @1E8B
        nop                             ; @1E8C
        jp      #1e9e                   ; @1E8D
        ld      hl,(#4d10)              ; @1E90
        call    #2052                   ; @1E93
        ld      a,(hl)                  ; @1E96
        cp      #1a                     ; @1E97
        jr      z,#1e9e                 ; @1E99  (3)
        rst     #28                     ; @1E9B
        dec     bc                      ; @1E9C
        nop                             ; @1E9D
        call    #1f73                   ; @1E9E
        ld      ix,#4d24                ; @1EA1
        ld      iy,#4d10                ; @1EA5
        call    #2000                   ; @1EA9
        ld      (#4d10),hl              ; @1EAC
        ld      hl,(#4d24)              ; @1EAF
        ld      (#4d1a),hl              ; @1EB2
        ld      a,(#4d2f)               ; @1EB5
        ld      (#4d2b),a               ; @1EB8
        ld      ix,#4d1a                ; @1EBB
        ld      iy,#4d06                ; @1EBF
        call    #2000                   ; @1EC3
        ld      (#4d06),hl              ; @1EC6
        call    #2018                   ; @1EC9
        ld      (#4d37),hl              ; @1ECC
        ret                             ; @1ECF

        add     a,a                     ; @1ED0
        ld      c,a                     ; @1ED1
        ld      b,#00                   ; @1ED2
        ld      hl,#4d09                ; @1ED4
        add     hl,bc                   ; @1ED7
        ld      a,(hl)                  ; @1ED8
        cp      #1d                     ; @1ED9
        jp      nz,#1ee3                ; @1EDB
        ld      (hl),#3d                ; @1EDE
        jp      #1efc                   ; @1EE0
        cp      #3e                     ; @1EE3
        jp      nz,#1eed                ; @1EE5
        ld      (hl),#1e                ; @1EE8
        jp      #1efc                   ; @1EEA
        ld      b,#21                   ; @1EED
        sub     b                       ; @1EEF
        jp      c,#1efc                 ; @1EF0
        ld      a,(hl)                  ; @1EF3
        ld      b,#3b                   ; @1EF4
        sub     b                       ; @1EF6
        jp      nc,#1efc                ; @1EF7
        and     a                       ; @1EFA
        ret                             ; @1EFB

        scf                             ; @1EFC
        ret                             ; @1EFD

        ld      a,(#4db1)               ; @1EFE
        and     a                       ; @1F01
        ret     z                       ; @1F02

        xor     a                       ; @1F03
        ld      (#4db1),a               ; @1F04
        ld      hl,#32ff                ; @1F07
        ld      a,(#4d28)               ; @1F0A
        xor     #02                     ; @1F0D
        ld      (#4d2c),a               ; @1F0F
        ld      b,a                     ; @1F12
        rst     #18                     ; @1F13
        ld      (#4d1e),hl              ; @1F14
        ld      a,(#4e02)               ; @1F17
        cp      #22                     ; @1F1A
        ret     nz                      ; @1F1C

        ld      (#4d14),hl              ; @1F1D
        ld      a,b                     ; @1F20
        ld      (#4d28),a               ; @1F21
        ret                             ; @1F24

        ld      a,(#4db2)               ; @1F25
        and     a                       ; @1F28
        ret     z                       ; @1F29

        xor     a                       ; @1F2A
        ld      (#4db2),a               ; @1F2B
        ld      hl,#32ff                ; @1F2E
        ld      a,(#4d29)               ; @1F31
        xor     #02                     ; @1F34
        ld      (#4d2d),a               ; @1F36
        ld      b,a                     ; @1F39
        rst     #18                     ; @1F3A
        ld      (#4d20),hl              ; @1F3B
        ld      a,(#4e02)               ; @1F3E
        cp      #22                     ; @1F41
        ret     nz                      ; @1F43

        ld      (#4d16),hl              ; @1F44
        ld      a,b                     ; @1F47
        ld      (#4d29),a               ; @1F48
        ret                             ; @1F4B

        ld      a,(#4db3)               ; @1F4C
        and     a                       ; @1F4F
        ret     z                       ; @1F50

        xor     a                       ; @1F51
        ld      (#4db3),a               ; @1F52
        ld      hl,#32ff                ; @1F55
        ld      a,(#4d2a)               ; @1F58
        xor     #02                     ; @1F5B
        ld      (#4d2e),a               ; @1F5D
        ld      b,a                     ; @1F60
        rst     #18                     ; @1F61
        ld      (#4d22),hl              ; @1F62
        ld      a,(#4e02)               ; @1F65
        cp      #22                     ; @1F68
        ret     nz                      ; @1F6A

        ld      (#4d18),hl              ; @1F6B
        ld      a,b                     ; @1F6E
        ld      (#4d2a),a               ; @1F6F
        ret                             ; @1F72

        ld      a,(#4db4)               ; @1F73
        and     a                       ; @1F76
        ret     z                       ; @1F77

        xor     a                       ; @1F78
        ld      (#4db4),a               ; @1F79
        ld      hl,#32ff                ; @1F7C
        ld      a,(#4d2b)               ; @1F7F
        xor     #02                     ; @1F82
        ld      (#4d2f),a               ; @1F84
        ld      b,a                     ; @1F87
        rst     #18                     ; @1F88
        ld      (#4d24),hl              ; @1F89
        ld      a,(#4e02)               ; @1F8C
        cp      #22                     ; @1F8F
        ret     nz                      ; @1F91

        ld      (#4d1a),hl              ; @1F92
        ld      a,b                     ; @1F95
        ld      (#4d2b),a               ; @1F96
        ret                             ; @1F99

        nop                             ; @1F9A
        nop                             ; @1F9B
        nop                             ; @1F9C
        nop                             ; @1F9D
        nop                             ; @1F9E
        nop                             ; @1F9F
        nop                             ; @1FA0
        nop                             ; @1FA1
        nop                             ; @1FA2
        nop                             ; @1FA3
        nop                             ; @1FA4
        nop                             ; @1FA5
        nop                             ; @1FA6
        nop                             ; @1FA7
        nop                             ; @1FA8
        nop                             ; @1FA9
        nop                             ; @1FAA
        nop                             ; @1FAB
        nop                             ; @1FAC
        nop                             ; @1FAD
        nop                             ; @1FAE
        nop                             ; @1FAF
        nop                             ; @1FB0
        nop                             ; @1FB1
        nop                             ; @1FB2
        nop                             ; @1FB3
        nop                             ; @1FB4
        nop                             ; @1FB5
        nop                             ; @1FB6
        nop                             ; @1FB7
        nop                             ; @1FB8
        nop                             ; @1FB9
        nop                             ; @1FBA
        nop                             ; @1FBB
        nop                             ; @1FBC
        nop                             ; @1FBD
        nop                             ; @1FBE
        nop                             ; @1FBF
        nop                             ; @1FC0
        nop                             ; @1FC1
        nop                             ; @1FC2
        nop                             ; @1FC3
        nop                             ; @1FC4
        nop                             ; @1FC5
        nop                             ; @1FC6
        nop                             ; @1FC7
        nop                             ; @1FC8
        nop                             ; @1FC9
        nop                             ; @1FCA
        nop                             ; @1FCB
        nop                             ; @1FCC
        nop                             ; @1FCD
        nop                             ; @1FCE
        nop                             ; @1FCF
        nop                             ; @1FD0
        nop                             ; @1FD1
        nop                             ; @1FD2
        nop                             ; @1FD3
        nop                             ; @1FD4
        nop                             ; @1FD5
        nop                             ; @1FD6
        nop                             ; @1FD7
        nop                             ; @1FD8
        nop                             ; @1FD9
        nop                             ; @1FDA
        nop                             ; @1FDB
        nop                             ; @1FDC
        nop                             ; @1FDD
        nop                             ; @1FDE
        nop                             ; @1FDF
        nop                             ; @1FE0
        nop                             ; @1FE1
        nop                             ; @1FE2
        nop                             ; @1FE3
        nop                             ; @1FE4
        nop                             ; @1FE5
        nop                             ; @1FE6
        nop                             ; @1FE7
        nop                             ; @1FE8
        nop                             ; @1FE9
        nop                             ; @1FEA
        nop                             ; @1FEB
        nop                             ; @1FEC
        nop                             ; @1FED
        nop                             ; @1FEE
        nop                             ; @1FEF
        nop                             ; @1FF0
        nop                             ; @1FF1
        nop                             ; @1FF2
        nop                             ; @1FF3
        nop                             ; @1FF4
        nop                             ; @1FF5
        nop                             ; @1FF6
        nop                             ; @1FF7
        nop                             ; @1FF8
        nop                             ; @1FF9
        nop                             ; @1FFA
        nop                             ; @1FFB
        nop                             ; @1FFC
        nop                             ; @1FFD
        ld      e,l                     ; @1FFE
        pop     hl                      ; @1FFF
        assert  $ == #2000
        ld      a,(iy+#00)              ; @2000
        add     a,(ix+#00)              ; @2003
        ld      l,a                     ; @2006
        ld      a,(iy+#01)              ; @2007
        add     a,(ix+#01)              ; @200A
        ld      h,a                     ; @200D
        ret                             ; @200E

        call    #2000                   ; @200F
        call    #0065                   ; @2012
        ld      a,(hl)                  ; @2015
        and     a                       ; @2016
        ret                             ; @2017

        ld      a,l                     ; @2018
        srl     a                       ; @2019
        srl     a                       ; @201B
        srl     a                       ; @201D
        add     a,#20                   ; @201F
        ld      l,a                     ; @2021
        ld      a,h                     ; @2022
        srl     a                       ; @2023
        srl     a                       ; @2025
        srl     a                       ; @2027
        add     a,#1e                   ; @2029
        ld      h,a                     ; @202B
        ret                             ; @202C

        push    af                      ; @202D
        push    bc                      ; @202E
        ld      a,l                     ; @202F
        sub     #20                     ; @2030
        ld      l,a                     ; @2032
        ld      a,h                     ; @2033
        sub     #20                     ; @2034
        ld      h,a                     ; @2036
        ld      b,#00                   ; @2037
        sla     h                       ; @2039
        sla     h                       ; @203B
        sla     h                       ; @203D
        sla     h                       ; @203F
        rl      b                       ; @2041
        sla     h                       ; @2043
        rl      b                       ; @2045
        ld      c,h                     ; @2047
        ld      h,#00                   ; @2048
        add     hl,bc                   ; @204A
        ld      bc,#4040                ; @204B
        add     hl,bc                   ; @204E
        pop     bc                      ; @204F
        pop     af                      ; @2050
        ret                             ; @2051

        call    #0065                   ; @2052
        ld      de,#0400                ; @2055
        add     hl,de                   ; @2058
        ret                             ; @2059

        call    #2052                   ; @205A
        ld      a,(hl)                  ; @205D
        cp      #1b                     ; @205E
        jr      nz,#2066                ; @2060  (4)
        ld      a,#01                   ; @2062
        ld      (bc),a                  ; @2064
        ret                             ; @2065

        xor     a                       ; @2066
        ld      (bc),a                  ; @2067
        ret                             ; @2068

        ld      a,(#4da1)               ; @2069
        and     a                       ; @206C
        ret     nz                      ; @206D

        ld      a,(#4e12)               ; @206E
        and     a                       ; @2071
        jp      z,#207e                 ; @2072
        ld      a,(#4d9f)               ; @2075
        cp      #07                     ; @2078
        ret     nz                      ; @207A

        jp      #2086                   ; @207B
        ld      hl,#4db8                ; @207E
        ld      a,(#4e0f)               ; @2081
        cp      (hl)                    ; @2084
        ret     c                       ; @2085

        ld      a,#02                   ; @2086
        ld      (#4da1),a               ; @2088
        ret                             ; @208B

        ld      a,(#4da2)               ; @208C
        and     a                       ; @208F
        ret     nz                      ; @2090

        ld      a,(#4e12)               ; @2091
        and     a                       ; @2094
        jp      z,#20a1                 ; @2095
        ld      a,(#4d9f)               ; @2098
        cp      #11                     ; @209B
        ret     nz                      ; @209D

        jp      #20a9                   ; @209E
        ld      hl,#4db9                ; @20A1
        ld      a,(#4e10)               ; @20A4
        cp      (hl)                    ; @20A7
        ret     c                       ; @20A8

        ld      a,#03                   ; @20A9
        ld      (#4da2),a               ; @20AB
        ret                             ; @20AE

        ld      a,(#4da3)               ; @20AF
        and     a                       ; @20B2
        ret     nz                      ; @20B3

        ld      a,(#4e12)               ; @20B4
        and     a                       ; @20B7
        jp      z,#20c9                 ; @20B8
        ld      a,(#4d9f)               ; @20BB
        cp      #20                     ; @20BE
        ret     nz                      ; @20C0

        xor     a                       ; @20C1
        ld      (#4e12),a               ; @20C2
        ld      (#4d9f),a               ; @20C5
        ret                             ; @20C8

        ld      hl,#4dba                ; @20C9
        ld      a,(#4e11)               ; @20CC
        cp      (hl)                    ; @20CF
        ret     c                       ; @20D0

        ld      a,#03                   ; @20D1
        ld      (#4da3),a               ; @20D3
        ret                             ; @20D6

        ld      a,(#4da3)               ; @20D7
        and     a                       ; @20DA
        ret     z                       ; @20DB

        ld      hl,#4e0e                ; @20DC
        ld      a,(#4db6)               ; @20DF
        and     a                       ; @20E2
        jp      nz,#20f4                ; @20E3
        ld      a,#f4                   ; @20E6
        sub     (hl)                    ; @20E8
        ld      b,a                     ; @20E9
        ld      a,(#4dbb)               ; @20EA
        sub     b                       ; @20ED
        ret     c                       ; @20EE

        ld      a,#01                   ; @20EF
        ld      (#4db6),a               ; @20F1
        ld      a,(#4db7)               ; @20F4
        and     a                       ; @20F7
        ret     nz                      ; @20F8

        ld      a,#f4                   ; @20F9
        sub     (hl)                    ; @20FB
        ld      b,a                     ; @20FC
        ld      a,(#4dbc)               ; @20FD
        sub     b                       ; @2100
        ret     c                       ; @2101

        ld      a,#01                   ; @2102
        ld      (#4db7),a               ; @2104
        ret                             ; @2107

        ld      a,(#4e06)               ; @2108
        rst     #20                     ; @210B
        ld      a,(de)                  ; @210C
        ld      hl,#2140                ; @210D
        ld      c,e                     ; @2110
        ld      hl,#000c                ; @2111
        ld      (hl),b                  ; @2114
        ld      hl,#217b                ; @2115
        add     a,(hl)                  ; @2118
        ld      hl,#3a3a                ; @2119
        ld      c,l                     ; @211C
        sub     #21                     ; @211D
        jr      nz,#2130                ; @211F  (15)
        inc     a                       ; @2121
        ld      (#4da0),a               ; @2122
        ld      (#4db7),a               ; @2125
        call    #0506                   ; @2128
        ld      hl,#4e06                ; @212B
        inc     (hl)                    ; @212E
        ret                             ; @212F

        call    #1806                   ; @2130
        call    #1806                   ; @2133
        call    #1b36                   ; @2136
        call    #1b36                   ; @2139
        call    #0e23                   ; @213C
        ret                             ; @213F

        ld      a,(#4d3a)               ; @2140
        sub     #1e                     ; @2143
        jp      nz,#2130                ; @2145
        jp      #212b                   ; @2148
        ld      a,(#4d32)               ; @214B
        sub     #1e                     ; @214E
        jp      nz,#2136                ; @2150
        call    #1a70                   ; @2153
        xor     a                       ; @2156
        ld      (#4eac),a               ; @2157
        ld      (#4ebc),a               ; @215A
        call    #05a5                   ; @215D
        ld      (#4d1c),hl              ; @2160
        ld      a,(#4d3c)               ; @2163
        ld      (#4d30),a               ; @2166
        rst     #30                     ; @2169
        ld      b,l                     ; @216A
        rlca                            ; @216B
        nop                             ; @216C
        jp      #212b                   ; @216D
        ld      a,(#4d32)               ; @2170
        sub     #2f                     ; @2173
        jp      nz,#2136                ; @2175
        jp      #212b                   ; @2178
        ld      a,(#4d32)               ; @217B
        sub     #3d                     ; @217E
        jp      nz,#2130                ; @2180
        jp      #212b                   ; @2183
        call    #1806                   ; @2186
        call    #1806                   ; @2189
        ld      a,(#4d3a)               ; @218C
        sub     #3d                     ; @218F
        ret     nz                      ; @2191

        ld      (#4e06),a               ; @2192
        rst     #30                     ; @2195
        ld      b,l                     ; @2196
        nop                             ; @2197
        nop                             ; @2198
        ld      hl,#4e04                ; @2199
        inc     (hl)                    ; @219C
        ret                             ; @219D

        ld      a,(#4e07)               ; @219E
        ld      iy,#41d2                ; @21A1
        rst     #20                     ; @21A5
        jp      nz,#0c21                ; @21A6
        nop                             ; @21A9
        pop     hl                      ; @21AA
        ld      hl,#21f5                ; @21AB
        inc     c                       ; @21AE
        ld      (#221e),hl              ; @21AF
        ld      b,h                     ; @21B2
        ld      (#225d),hl              ; @21B3
        inc     c                       ; @21B6
        nop                             ; @21B7
        ld      l,d                     ; @21B8
        ld      (#000c),hl              ; @21B9
        add     a,(hl)                  ; @21BC
        ld      (#000c),hl              ; @21BD
        adc     a,l                     ; @21C0
        ld      (#013e),hl              ; @21C1
        ld      (#45d2),a               ; @21C4
        ld      (#45d3),a               ; @21C7
        ld      (#45f2),a               ; @21CA
        ld      (#45f3),a               ; @21CD
        call    #0506                   ; @21D0
        ld      (iy+#00),#60            ; @21D3
        ld      (iy+#01),#61            ; @21D7
        rst     #30                     ; @21DB
        ld      b,e                     ; @21DC
        ex      af,af'                  ; @21DD
        nop                             ; @21DE
        jr      #21f0                   ; @21DF  (15)
        ld      a,(#4d3a)               ; @21E1
        sub     #2c                     ; @21E4
        jp      nz,#2130                ; @21E6
        inc     a                       ; @21E9
        ld      (#4da0),a               ; @21EA
        ld      (#4db7),a               ; @21ED
        ld      hl,#4e07                ; @21F0
        inc     (hl)                    ; @21F3
        ret                             ; @21F4

        ld      a,(#4d01)               ; @21F5
        cp      #77                     ; @21F8
        jr      z,#2201                 ; @21FA  (5)
        cp      #78                     ; @21FC
        jp      nz,#2130                ; @21FE
        ld      hl,#2084                ; @2201
        ld      (#4d4e),hl              ; @2204
        ld      (#4d50),hl              ; @2207
        jr      #21f0                   ; @220A  (-28)
        ld      a,(#4d01)               ; @220C
        sub     #78                     ; @220F
        jp      nz,#2237                ; @2211
        ld      (iy+#00),#62            ; @2214
        ld      (iy+#01),#63            ; @2218
        jr      #21f0                   ; @221C  (-46)
        ld      a,(#4d01)               ; @221E
        sub     #7b                     ; @2221
        jr      nz,#2237                ; @2223  (18)
        ld      (iy+#00),#64            ; @2225
        ld      (iy+#01),#65            ; @2229
        ld      (iy+#20),#66            ; @222D
        ld      (iy+#21),#67            ; @2231
        jr      #21f0                   ; @2235  (-71)
        call    #1806                   ; @2237
        call    #1806                   ; @223A
        call    #1b36                   ; @223D
        call    #0e23                   ; @2240
        ret                             ; @2243

        ld      a,(#4d01)               ; @2244
        sub     #7e                     ; @2247
        jr      nz,#2237                ; @2249  (-20)
        ld      (iy+#00),#68            ; @224B
        ld      (iy+#01),#69            ; @224F
        ld      (iy+#20),#6a            ; @2253
        ld      (iy+#21),#6b            ; @2257
        jr      #21f0                   ; @225B  (-109)
        ld      a,(#4d01)               ; @225D
        sub     #80                     ; @2260
        jr      nz,#2237                ; @2262  (-45)
        rst     #30                     ; @2264
        ld      c,a                     ; @2265
        ex      af,af'                  ; @2266
        nop                             ; @2267
        jr      #21f0                   ; @2268  (-122)
        ld      hl,#4d01                ; @226A
        inc     (hl)                    ; @226D
        inc     (hl)                    ; @226E
        ld      (iy+#00),#6c            ; @226F
        ld      (iy+#01),#6d            ; @2273
        ld      (iy+#20),#40            ; @2277
        ld      (iy+#21),#40            ; @227B
        rst     #30                     ; @227F
        ld      c,d                     ; @2280
        ex      af,af'                  ; @2281
        nop                             ; @2282
        jp      #21f0                   ; @2283
        rst     #30                     ; @2286
        ld      d,h                     ; @2287
        ex      af,af'                  ; @2288
        nop                             ; @2289
        jp      #21f0                   ; @228A
        xor     a                       ; @228D
        ld      (#4e07),a               ; @228E
        ld      hl,#4e04                ; @2291
        inc     (hl)                    ; @2294
        inc     (hl)                    ; @2295
        ret                             ; @2296

        ld      a,(#4e08)               ; @2297
        rst     #20                     ; @229A
        and     a                       ; @229B
        ld      (#22be),hl              ; @229C
        inc     c                       ; @229F
        nop                             ; @22A0
        ld      (#22f5),ix              ; @22A1
        cp      #22                     ; @22A5
        ld      a,(#4d3a)               ; @22A7
        sub     #25                     ; @22AA
        jp      nz,#2130                ; @22AC
        inc     a                       ; @22AF
        ld      (#4da0),a               ; @22B0
        ld      (#4db7),a               ; @22B3
        call    #0506                   ; @22B6
        ld      hl,#4e08                ; @22B9
        inc     (hl)                    ; @22BC
        ret                             ; @22BD

        ld      a,(#4d01)               ; @22BE
        cp      #ff                     ; @22C1
        jr      z,#22ca                 ; @22C3  (5)
        cp      #fe                     ; @22C5
        jp      nz,#2130                ; @22C7
        inc     a                       ; @22CA
        inc     a                       ; @22CB
        ld      (#4d01),a               ; @22CC
        ld      a,#01                   ; @22CF
        ld      (#4db1),a               ; @22D1
        call    #1efe                   ; @22D4
        rst     #30                     ; @22D7
        ld      c,d                     ; @22D8
        add     hl,bc                   ; @22D9
        nop                             ; @22DA
        jr      #22b9                   ; @22DB  (-36)
        ld      a,(#4d32)               ; @22DD
        sub     #2d                     ; @22E0
        jr      z,#22b9                 ; @22E2  (-43)
        ld      a,(#4d00)               ; @22E4
        ld      (#4dd2),a               ; @22E7
        ld      a,(#4d01)               ; @22EA
        sub     #08                     ; @22ED
        ld      (#4dd3),a               ; @22EF
        jp      #2130                   ; @22F2
        ld      a,(#4d32)               ; @22F5
        sub     #1e                     ; @22F8
        jr      z,#22b9                 ; @22FA  (-67)
        jr      #22e4                   ; @22FC  (-26)
        xor     a                       ; @22FE
        ld      (#4e08),a               ; @22FF
        rst     #30                     ; @2302
        ld      b,l                     ; @2303
        nop                             ; @2304
        nop                             ; @2305
        ld      hl,#4e04                ; @2306
        inc     (hl)                    ; @2309
        ret                             ; @230A

;; RAM/ROM test

;; Clear 74ls259 contents (irq off, sound off, flip off, etc...)

startup_tests:
        ld      hl,#5000                ; @230B
        ld      b,#08                   ; @230E
        xor     a                       ; @2310  a=0
        ld      (hl),a                  ; @2311
        inc     l                       ; @2312
        djnz    #2311                   ; @2313  (-4)

;; Set 4000-43ff to 0x40 (video ram)
        ld      hl,#4000                ; @2315
        ld      b,#04                   ; @2318
        ld      (#50c0),a               ; @231A  Kick the dog
        ld      (#5007),a               ; @231D  Clear coin
        ld      a,#40                   ; @2320
        ld      (hl),a                  ; @2322
        inc     l                       ; @2323
        jr      nz,#2322                ; @2324  (-4)
        inc     h                       ; @2326
        djnz    #231a                   ; @2327  (-15)

;; Set 4400-47ff to 0x0f (color ram)
        ld      b,#04                   ; @2329
        ld      (#50c0),a               ; @232B  Kick the dog
        xor     a                       ; @232E  a=0
        ld      (#5007),a               ; @232F  Clear coin
        ld      a,#0f                   ; @2332
        ld      (hl),a                  ; @2334
        inc     l                       ; @2335
        jr      nz,#2334                ; @2336  (-4)
        inc     h                       ; @2338
        djnz    #232b                   ; @2339  (-16)

        im      2                       ; @233B  interrupt mode 2
        ld      a,#fa                   ; @233D
        out     (#00),a                 ; @233F  interrupt vector -> 0xfa
        xor     a                       ; @2341  a=0
        ld      (#5007),a               ; @2342  Clear coin
        inc     a                       ; @2345  a=1
        ld      (#5000),a               ; @2346  Enable interrupts
        ei                              ; @2349  Enable interrupts
        halt                            ; @234A  Wait for interrupt

;; Start the game ?
        ld      (#50c0),a               ; @234B  Kick the dog
        ld      sp,#4fc0                ; @234E  Set stack pointer to 0x4fc0

        xor     a                       ; @2351  a=0
        ld      hl,#5000                ; @2352
        ld      bc,#0808                ; @2355
        rst     #8                      ; @2358  Restart at 0x08 (disable all)

;; Clear ram
        ld      hl,#4c00                ; @2359
        ld      b,#be                   ; @235C
        rst     #8                      ; @235E
        rst     #8                      ; @235F
        rst     #8                      ; @2360
        rst     #8                      ; @2361

;; Clear sound registers, sprite positions
        ld      hl,#5040                ; @2362
        ld      b,#40                   ; @2365
        rst     #8                      ; @2367

        ld      (#50c0),a               ; @2368  Kick the dog
        call    #240d                   ; @236B  Clear color ram
        ld      (#50c0),a               ; @236E  Kick the dog
        ld      b,#00                   ; @2371
        call    #23ed                   ; @2373
        ld      (#50c0),a               ; @2376  Kick the dog
        ld      hl,#4cc0                ; @2379
        ld      (#4c80),hl              ; @237C
        ld      (#4c82),hl              ; @237F
;; 0xff -> 4cc0-4cff
        ld      a,#ff                   ; @2382
        ld      b,#40                   ; @2384
        rst     #8                      ; @2386
        ld      a,#01                   ; @2387
        ld      (#5000),a               ; @2389  enable interrupts
        ei                              ; @238C  enable interrupts
        ld      hl,(#4c82)              ; @238D
        ld      a,(hl)                  ; @2390
        and     a                       ; @2391
        jp      m,#238d                 ; @2392
        ld      (hl),#ff                ; @2395
        inc     l                       ; @2397
        ld      b,(hl)                  ; @2398
        ld      (hl),#ff                ; @2399
        inc     l                       ; @239B
        jr      nz,#23a0                ; @239C  (2)
        ld      l,#c0                   ; @239E
        ld      (#4c82),hl              ; @23A0
        ld      hl,#238d                ; @23A3
        push    hl                      ; @23A6
        rst     #20                     ; @23A7
        db      #ed, #23                ; @23A8  Undocumented 8 T-State NOP
        rst     #10                     ; @23AA
        inc     h                       ; @23AB
        add     hl,de                   ; @23AC
        inc     h                       ; @23AD
        ld      c,b                     ; @23AE
        inc     h                       ; @23AF
        dec     a                       ; @23B0
        dec     h                       ; @23B1
        adc     a,e                     ; @23B2
        ld      h,#0d                   ; @23B3
        inc     h                       ; @23B5
        sbc     a,b                     ; @23B6
        ld      h,#30                   ; @23B7
        daa                             ; @23B9
        ld      l,h                     ; @23BA
        daa                             ; @23BB
        xor     c                       ; @23BC
        daa                             ; @23BD
        pop     af                      ; @23BE
        daa                             ; @23BF
        dec     sp                      ; @23C0
        jr      z,#2428                 ; @23C1  (101)
        jr      z,#2354                 ; @23C3  (-113)
        jr      z,#2380                 ; @23C5  (-71)
        jr      z,#23d6                 ; @23C7  (13)
        nop                             ; @23C9
        and     d                       ; @23CA
        ld      h,#c9                   ; @23CB
        inc     h                       ; @23CD
        dec     (hl)                    ; @23CE
        ld      hl,(#26d0)              ; @23CF
        add     a,a                     ; @23D2
        inc     h                       ; @23D3
        ret     pe                      ; @23D4

        inc     hl                      ; @23D5
        ex      (sp),hl                 ; @23D6
        jr      z,#23b9                 ; @23D7  (-32)
        ld      hl,(#2a5a)              ; @23D9
        ld      l,d                     ; @23DC
        dec     hl                      ; @23DD
        jp      pe,#5e2b                ; @23DE
        inc     l                       ; @23E1
        and     c                       ; @23E2
        dec     hl                      ; @23E3
        ld      (hl),l                  ; @23E4
        ld      h,#b2                   ; @23E5
        ld      h,#21                   ; @23E7
        inc     b                       ; @23E9
        ld      c,(hl)                  ; @23EA
        inc     (hl)                    ; @23EB
        ret                             ; @23EC

;; ?!?
        ld      a,b                     ; @23ED
        rst     #20                     ; @23EE
        di                              ; @23EF
        inc     hl                      ; @23F0
        nop                             ; @23F1
        inc     h                       ; @23F2
        ld      a,#40                   ; @23F3
        ld      bc,#0004                ; @23F5
        ld      hl,#4000                ; @23F8
        rst     #8                      ; @23FB
        dec     c                       ; @23FC
        jr      nz,#23fb                ; @23FD  (-4)
        ret                             ; @23FF

        ld      a,#40                   ; @2400
        ld      hl,#4040                ; @2402
        ld      bc,#8004                ; @2405
        rst     #8                      ; @2408
        dec     c                       ; @2409
        jr      nz,#2408                ; @240A  (-4)
        ret                             ; @240C

;; Set Color ram to 0x00
        xor     a                       ; @240D
        ld      bc,#0004                ; @240E
        ld      hl,#4400                ; @2411
        rst     #8                      ; @2414
        dec     c                       ; @2415
        jr      nz,#2414                ; @2416  (-4)
        ret                             ; @2418

        ld      hl,#4000                ; @2419
        ld      bc,#3435                ; @241C
        ld      a,(bc)                  ; @241F
        and     a                       ; @2420
        ret     z                       ; @2421

        jp      m,#242c                 ; @2422
        ld      e,a                     ; @2425
        ld      d,#00                   ; @2426
        add     hl,de                   ; @2428
        dec     hl                      ; @2429
        inc     bc                      ; @242A
        ld      a,(bc)                  ; @242B
        inc     hl                      ; @242C
        ld      (hl),a                  ; @242D
        push    af                      ; @242E
        push    hl                      ; @242F
        ld      de,#83e0                ; @2430
        ld      a,l                     ; @2433
        and     #1f                     ; @2434
        add     a,a                     ; @2436
        ld      h,#00                   ; @2437
        ld      l,a                     ; @2439
        add     hl,de                   ; @243A
        pop     de                      ; @243B
        and     a                       ; @243C
        sbc     hl,de                   ; @243D
        pop     af                      ; @243F
        xor     #01                     ; @2440
        ld      (hl),a                  ; @2442
        ex      de,hl                   ; @2443
        inc     bc                      ; @2444
        jp      #241f                   ; @2445
        ld      hl,#4000                ; @2448
        ld      ix,#4e16                ; @244B
        ld      iy,#35b5                ; @244F
        ld      d,#00                   ; @2453
        ld      b,#1e                   ; @2455
        ld      c,#08                   ; @2457
        ld      a,(ix+#00)              ; @2459
        ld      e,(iy+#00)              ; @245C
        add     hl,de                   ; @245F
        rlca                            ; @2460
        jr      nc,#2465                ; @2461  (2)
        ld      (hl),#10                ; @2463
        inc     iy                      ; @2465
        dec     c                       ; @2467
        jr      nz,#245c                ; @2468  (-14)
        inc     ix                      ; @246A
        dec     b                       ; @246C
        jr      nz,#2457                ; @246D  (-24)
        ld      hl,#4e34                ; @246F
        ld      de,#4064                ; @2472
        ldi                             ; @2475
        ld      de,#4078                ; @2477
        ldi                             ; @247A
        ld      de,#4384                ; @247C
        ldi                             ; @247F
        ld      de,#4398                ; @2481
        ldi                             ; @2484
        ret                             ; @2486

        ld      hl,#4000                ; @2487
        ld      ix,#4e16                ; @248A
        ld      iy,#35b5                ; @248E
        ld      d,#00                   ; @2492
        ld      b,#1e                   ; @2494
        ld      c,#08                   ; @2496
        ld      e,(iy+#00)              ; @2498
        add     hl,de                   ; @249B
        ld      a,(hl)                  ; @249C
        cp      #10                     ; @249D
        scf                             ; @249F
        jr      z,#24a3                 ; @24A0  (1)
        ccf                             ; @24A2
        rl      (ix+#00)                ; @24A3
        inc     iy                      ; @24A7
        dec     c                       ; @24A9
        jr      nz,#2498                ; @24AA  (-20)
        inc     ix                      ; @24AC
        dec     b                       ; @24AE
        jr      nz,#2496                ; @24AF  (-27)
        ld      hl,#4064                ; @24B1
        ld      de,#4e34                ; @24B4
        ldi                             ; @24B7
        ld      hl,#4078                ; @24B9
        ldi                             ; @24BC
        ld      hl,#4384                ; @24BE
        ldi                             ; @24C1
        ld      hl,#4398                ; @24C3
        ldi                             ; @24C6
        ret                             ; @24C8

        ld      hl,#4e16                ; @24C9
        ld      a,#ff                   ; @24CC
        ld      b,#1e                   ; @24CE
        rst     #8                      ; @24D0
        ld      a,#14                   ; @24D1
        ld      b,#04                   ; @24D3
        rst     #8                      ; @24D5
        ret                             ; @24D6

        ld      e,b                     ; @24D7
        ld      a,b                     ; @24D8
        cp      #02                     ; @24D9
        ld      a,#1f                   ; @24DB
        jr      z,#24e1                 ; @24DD  (2)
        ld      a,#10                   ; @24DF
        ld      hl,#4440                ; @24E1
        ld      bc,#8004                ; @24E4
        rst     #8                      ; @24E7
        dec     c                       ; @24E8
        jr      nz,#24e7                ; @24E9  (-4)
        ld      a,#0f                   ; @24EB
        ld      b,#40                   ; @24ED
        ld      hl,#47c0                ; @24EF
        rst     #8                      ; @24F2
        ld      a,e                     ; @24F3
        cp      #01                     ; @24F4
        ret     nz                      ; @24F6

        ld      a,#1a                   ; @24F7
        ld      de,#0020                ; @24F9
        ld      b,#06                   ; @24FC
        ld      ix,#45a0                ; @24FE
        ld      (ix+#0c),a              ; @2502
        ld      (ix+#18),a              ; @2505
        add     ix,de                   ; @2508
        djnz    #2502                   ; @250A  (-10)
        ld      a,#1b                   ; @250C
        ld      b,#05                   ; @250E
        ld      ix,#4440                ; @2510
        ld      (ix+#0e),a              ; @2514
        ld      (ix+#0f),a              ; @2517
        ld      (ix+#10),a              ; @251A
        add     ix,de                   ; @251D
        djnz    #2514                   ; @251F  (-13)
        ld      b,#05                   ; @2521
        ld      ix,#4720                ; @2523
        ld      (ix+#0e),a              ; @2527
        ld      (ix+#0f),a              ; @252A
        ld      (ix+#10),a              ; @252D
        add     ix,de                   ; @2530
        djnz    #2527                   ; @2532  (-13)
        ld      a,#18                   ; @2534
        ld      (#45ed),a               ; @2536
        ld      (#460d),a               ; @2539
        ret                             ; @253C

        ld      ix,#4c00                ; @253D
        ld      (ix+#02),#20            ; @2541
        ld      (ix+#04),#20            ; @2545
        ld      (ix+#06),#20            ; @2549
        ld      (ix+#08),#20            ; @254D
        ld      (ix+#0a),#2c            ; @2551
        ld      (ix+#0c),#3f            ; @2555
        ld      (ix+#03),#01            ; @2559
        ld      (ix+#05),#03            ; @255D
        ld      (ix+#07),#05            ; @2561
        ld      (ix+#09),#07            ; @2565
        ld      (ix+#0b),#09            ; @2569
        ld      (ix+#0d),#00            ; @256D
        ld      a,b                     ; @2571
        and     a                       ; @2572
        jp      nz,#260f                ; @2573
        ld      hl,#8064                ; @2576
        ld      (#4d00),hl              ; @2579
        ld      hl,#807c                ; @257C
        ld      (#4d02),hl              ; @257F
        ld      hl,#907c                ; @2582
        ld      (#4d04),hl              ; @2585
        ld      hl,#707c                ; @2588
        ld      (#4d06),hl              ; @258B
        ld      hl,#80c4                ; @258E
        ld      (#4d08),hl              ; @2591
        ld      hl,#2e2c                ; @2594
        ld      (#4d0a),hl              ; @2597
        ld      (#4d31),hl              ; @259A
        ld      hl,#2e2f                ; @259D
        ld      (#4d0c),hl              ; @25A0
        ld      (#4d33),hl              ; @25A3
        ld      hl,#302f                ; @25A6
        ld      (#4d0e),hl              ; @25A9
        ld      (#4d35),hl              ; @25AC
        ld      hl,#2c2f                ; @25AF
        ld      (#4d10),hl              ; @25B2
        ld      (#4d37),hl              ; @25B5
        ld      hl,#2e38                ; @25B8
        ld      (#4d12),hl              ; @25BB
        ld      (#4d39),hl              ; @25BE
        ld      hl,#0100                ; @25C1
        ld      (#4d14),hl              ; @25C4
        ld      (#4d1e),hl              ; @25C7
        ld      hl,#0001                ; @25CA
        ld      (#4d16),hl              ; @25CD
        ld      (#4d20),hl              ; @25D0
        ld      hl,#00ff                ; @25D3
        ld      (#4d18),hl              ; @25D6
        ld      (#4d22),hl              ; @25D9
        ld      hl,#00ff                ; @25DC
        ld      (#4d1a),hl              ; @25DF
        ld      (#4d24),hl              ; @25E2
        ld      hl,#0100                ; @25E5
        ld      (#4d1c),hl              ; @25E8
        ld      (#4d26),hl              ; @25EB
        ld      hl,#0102                ; @25EE
        ld      (#4d28),hl              ; @25F1
        ld      (#4d2c),hl              ; @25F4
        ld      hl,#0303                ; @25F7
        ld      (#4d2a),hl              ; @25FA
        ld      (#4d2e),hl              ; @25FD
        ld      a,#02                   ; @2600
        ld      (#4d30),a               ; @2602
        ld      (#4d3c),a               ; @2605
        ld      hl,#0000                ; @2608
        ld      (#4dd2),hl              ; @260B
        ret                             ; @260E

        ld      hl,#0094                ; @260F
        ld      (#4d00),hl              ; @2612
        ld      (#4d02),hl              ; @2615
        ld      (#4d04),hl              ; @2618
        ld      (#4d06),hl              ; @261B
        ld      hl,#1e32                ; @261E
        ld      (#4d0a),hl              ; @2621
        ld      (#4d0c),hl              ; @2624
        ld      (#4d0e),hl              ; @2627
        ld      (#4d10),hl              ; @262A
        ld      (#4d31),hl              ; @262D
        ld      (#4d33),hl              ; @2630
        ld      (#4d35),hl              ; @2633
        ld      (#4d37),hl              ; @2636
        ld      hl,#0100                ; @2639
        ld      (#4d14),hl              ; @263C
        ld      (#4d16),hl              ; @263F
        ld      (#4d18),hl              ; @2642
        ld      (#4d1a),hl              ; @2645
        ld      (#4d1e),hl              ; @2648
        ld      (#4d20),hl              ; @264B
        ld      (#4d22),hl              ; @264E
        ld      (#4d24),hl              ; @2651
        ld      (#4d1c),hl              ; @2654
        ld      (#4d26),hl              ; @2657
        ld      hl,#4d28                ; @265A
        ld      a,#02                   ; @265D
        ld      b,#09                   ; @265F
        rst     #8                      ; @2661
        ld      (#4d3c),a               ; @2662
        ld      hl,#0894                ; @2665
        ld      (#4d08),hl              ; @2668
        ld      hl,#1f32                ; @266B
        ld      (#4d12),hl              ; @266E
        ld      (#4d39),hl              ; @2671
        ret                             ; @2674

        ld      hl,#0000                ; @2675
        ld      (#4dd2),hl              ; @2678
        ld      (#4d08),hl              ; @267B
        ld      (#4d00),hl              ; @267E
        ld      (#4d02),hl              ; @2681
        ld      (#4d04),hl              ; @2684
        ld      (#4d06),hl              ; @2687
        ret                             ; @268A

        ld      a,#55                   ; @268B
        ld      (#4d94),a               ; @268D
        dec     b                       ; @2690
        ret     z                       ; @2691

        ld      a,#01                   ; @2692
        ld      (#4da0),a               ; @2694
        ret                             ; @2697

        ld      a,#01                   ; @2698
        ld      (#4e00),a               ; @269A
        xor     a                       ; @269D
        ld      (#4e01),a               ; @269E
        ret                             ; @26A1

        xor     a                       ; @26A2
        ld      de,#4d00                ; @26A3
        ld      hl,#4e00                ; @26A6
        ld      (de),a                  ; @26A9
        inc     de                      ; @26AA
        and     a                       ; @26AB
        sbc     hl,de                   ; @26AC
        jp      nz,#26a6                ; @26AE
        ret                             ; @26B1

        ld      ix,#4136                ; @26B2
        ld      a,(#4e71)               ; @26B6
        and     #0f                     ; @26B9
        add     a,#30                   ; @26BB
        ld      (ix+#00),a              ; @26BD
        ld      a,(#4e71)               ; @26C0
        rrca                            ; @26C3
        rrca                            ; @26C4
        rrca                            ; @26C5
        rrca                            ; @26C6
        and     #0f                     ; @26C7
        ret     z                       ; @26C9

        add     a,#30                   ; @26CA
        ld      (ix+#20),a              ; @26CC
        ret                             ; @26CF

        ld      a,(#5080)               ; @26D0
        ld      b,a                     ; @26D3
        and     #03                     ; @26D4
        jp      nz,#26de                ; @26D6
        ld      hl,#4e6e                ; @26D9
        ld      (hl),#ff                ; @26DC
        ld      c,a                     ; @26DE
        rra                             ; @26DF
        adc     a,#00                   ; @26E0
        ld      (#4e6b),a               ; @26E2
        and     #02                     ; @26E5
        xor     c                       ; @26E7
        ld      (#4e6d),a               ; @26E8
        ld      a,b                     ; @26EB
        rrca                            ; @26EC
        rrca                            ; @26ED
        and     #03                     ; @26EE
        inc     a                       ; @26F0
        cp      #04                     ; @26F1
        jr      nz,#26f6                ; @26F3  (1)
        inc     a                       ; @26F5
        ld      (#4e6f),a               ; @26F6
        ld      a,b                     ; @26F9
        rrca                            ; @26FA
        rrca                            ; @26FB
        rrca                            ; @26FC
        rrca                            ; @26FD
        and     #03                     ; @26FE
        ld      hl,#2728                ; @2700
        rst     #10                     ; @2703
        ld      (#4e71),a               ; @2704
        ld      a,b                     ; @2707
        rlca                            ; @2708
        cpl                             ; @2709
        and     #01                     ; @270A
        ld      (#4e75),a               ; @270C
        ld      a,b                     ; @270F
        rlca                            ; @2710
        rlca                            ; @2711
        cpl                             ; @2712
        and     #01                     ; @2713
        ld      b,a                     ; @2715
        ld      hl,#272c                ; @2716
        rst     #18                     ; @2719
        ld      (#4e73),hl              ; @271A
        ld      a,(#5040)               ; @271D
        rlca                            ; @2720
        cpl                             ; @2721
        and     #01                     ; @2722
        ld      (#4e72),a               ; @2724
        ret                             ; @2727

        djnz    #273f                   ; @2728  (21)
        jr      nz,#272b                ; @272A  (-1)
        ld      l,b                     ; @272C
        nop                             ; @272D
        ld      a,l                     ; @272E
        nop                             ; @272F
        ld      a,(#4dc1)               ; @2730
        bit     0,a                     ; @2733
        jp      nz,#2758                ; @2735
        ld      a,(#4db6)               ; @2738
        and     a                       ; @273B
        jr      nz,#2758                ; @273C  (26)
        ld      a,(#4e04)               ; @273E
        cp      #03                     ; @2741
        jr      nz,#2758                ; @2743  (19)
        ld      hl,(#4d0a)              ; @2745
        ld      a,(#4d2c)               ; @2748
        ld      de,#221d                ; @274B
        call    #2966                   ; @274E
        ld      (#4d1e),hl              ; @2751
        ld      (#4d2c),a               ; @2754
        ret                             ; @2757

        ld      hl,(#4d0a)              ; @2758
        ld      de,(#4d39)              ; @275B
        ld      a,(#4d2c)               ; @275F
        call    #2966                   ; @2762
        ld      (#4d1e),hl              ; @2765
        ld      (#4d2c),a               ; @2768
        ret                             ; @276B

        ld      a,(#4dc1)               ; @276C
        bit     0,a                     ; @276F
        jp      nz,#278e                ; @2771
        ld      a,(#4e04)               ; @2774
        cp      #03                     ; @2777
        jr      nz,#278e                ; @2779  (19)
        ld      hl,(#4d0c)              ; @277B
        ld      a,(#4d2d)               ; @277E
        ld      de,#391d                ; @2781
        call    #2966                   ; @2784
        ld      (#4d20),hl              ; @2787
        ld      (#4d2d),a               ; @278A
        ret                             ; @278D

        ld      de,(#4d39)              ; @278E
        ld      hl,(#4d1c)              ; @2792
        add     hl,hl                   ; @2795
        add     hl,hl                   ; @2796
        add     hl,de                   ; @2797
        ex      de,hl                   ; @2798
        ld      hl,(#4d0c)              ; @2799
        ld      a,(#4d2d)               ; @279C
        call    #2966                   ; @279F
        ld      (#4d20),hl              ; @27A2
        ld      (#4d2d),a               ; @27A5
        ret                             ; @27A8

        ld      a,(#4dc1)               ; @27A9
        bit     0,a                     ; @27AC
        jp      nz,#27cb                ; @27AE
        ld      a,(#4e04)               ; @27B1
        cp      #03                     ; @27B4
        jr      nz,#27cb                ; @27B6  (19)
        ld      hl,(#4d0e)              ; @27B8
        ld      a,(#4d2e)               ; @27BB
        ld      de,#2040                ; @27BE
        call    #2966                   ; @27C1
        ld      (#4d22),hl              ; @27C4
        ld      (#4d2e),a               ; @27C7
        ret                             ; @27CA

        ld      bc,(#4d0a)              ; @27CB
        ld      de,(#4d39)              ; @27CF
        ld      hl,(#4d1c)              ; @27D3
        add     hl,hl                   ; @27D6
        add     hl,de                   ; @27D7
        ld      a,l                     ; @27D8
        add     a,a                     ; @27D9
        sub     c                       ; @27DA
        ld      l,a                     ; @27DB
        ld      a,h                     ; @27DC
        add     a,a                     ; @27DD
        sub     b                       ; @27DE
        ld      h,a                     ; @27DF
        ex      de,hl                   ; @27E0
        ld      hl,(#4d0e)              ; @27E1
        ld      a,(#4d2e)               ; @27E4
        call    #2966                   ; @27E7
        ld      (#4d22),hl              ; @27EA
        ld      (#4d2e),a               ; @27ED
        ret                             ; @27F0

        ld      a,(#4dc1)               ; @27F1
        bit     0,a                     ; @27F4
        jp      nz,#2813                ; @27F6
        ld      a,(#4e04)               ; @27F9
        cp      #03                     ; @27FC
        jr      nz,#2813                ; @27FE  (19)
        ld      hl,(#4d10)              ; @2800
        ld      a,(#4d2f)               ; @2803
        ld      de,#3b40                ; @2806
        call    #2966                   ; @2809
        ld      (#4d24),hl              ; @280C
        ld      (#4d2f),a               ; @280F
        ret                             ; @2812

        ld      ix,#4d39                ; @2813
        ld      iy,#4d10                ; @2817
        call    #29ea                   ; @281B
        ld      de,#0040                ; @281E
        and     a                       ; @2821
        sbc     hl,de                   ; @2822
        jp      c,#2800                 ; @2824
        ld      hl,(#4d10)              ; @2827
        ld      de,(#4d39)              ; @282A
        ld      a,(#4d2f)               ; @282E
        call    #2966                   ; @2831
        ld      (#4d24),hl              ; @2834
        ld      (#4d2f),a               ; @2837
        ret                             ; @283A

        ld      a,(#4dac)               ; @283B
        and     a                       ; @283E
        jp      z,#2855                 ; @283F
        ld      de,#2e2c                ; @2842
        ld      hl,(#4d0a)              ; @2845
        ld      a,(#4d2c)               ; @2848
        call    #2966                   ; @284B
        ld      (#4d1e),hl              ; @284E
        ld      (#4d2c),a               ; @2851
        ret                             ; @2854

        ld      hl,(#4d0a)              ; @2855
        ld      a,(#4d2c)               ; @2858
        call    #291e                   ; @285B
        ld      (#4d1e),hl              ; @285E
        ld      (#4d2c),a               ; @2861
        ret                             ; @2864

        ld      a,(#4dad)               ; @2865
        and     a                       ; @2868
        jp      z,#287f                 ; @2869
        ld      de,#2e2c                ; @286C
        ld      hl,(#4d0c)              ; @286F
        ld      a,(#4d2d)               ; @2872
        call    #2966                   ; @2875
        ld      (#4d20),hl              ; @2878
        ld      (#4d2d),a               ; @287B
        ret                             ; @287E

        ld      hl,(#4d0c)              ; @287F
        ld      a,(#4d2d)               ; @2882
        call    #291e                   ; @2885
        ld      (#4d20),hl              ; @2888
        ld      (#4d2d),a               ; @288B
        ret                             ; @288E

        ld      a,(#4dae)               ; @288F
        and     a                       ; @2892
        jp      z,#28a9                 ; @2893
        ld      de,#2e2c                ; @2896
        ld      hl,(#4d0e)              ; @2899
        ld      a,(#4d2e)               ; @289C
        call    #2966                   ; @289F
        ld      (#4d22),hl              ; @28A2
        ld      (#4d2e),a               ; @28A5
        ret                             ; @28A8

        ld      hl,(#4d0e)              ; @28A9
        ld      a,(#4d2e)               ; @28AC
        call    #291e                   ; @28AF
        ld      (#4d22),hl              ; @28B2
        ld      (#4d2e),a               ; @28B5
        ret                             ; @28B8

        ld      a,(#4daf)               ; @28B9
        and     a                       ; @28BC
        jp      z,#28d3                 ; @28BD
        ld      de,#2e2c                ; @28C0
        ld      hl,(#4d10)              ; @28C3
        ld      a,(#4d2f)               ; @28C6
        call    #2966                   ; @28C9
        ld      (#4d24),hl              ; @28CC
        ld      (#4d2f),a               ; @28CF
        ret                             ; @28D2

        ld      hl,(#4d10)              ; @28D3
        ld      a,(#4d2f)               ; @28D6
        call    #291e                   ; @28D9
        ld      (#4d24),hl              ; @28DC
        ld      (#4d2f),a               ; @28DF
        ret                             ; @28E2

        ld      a,(#4da7)               ; @28E3
        and     a                       ; @28E6
        jp      z,#28fe                 ; @28E7
        ld      hl,(#4d12)              ; @28EA
        ld      de,(#4d0c)              ; @28ED
        ld      a,(#4d3c)               ; @28F1
        call    #2966                   ; @28F4
        ld      (#4d26),hl              ; @28F7
        ld      (#4d3c),a               ; @28FA
        ret                             ; @28FD

        ld      hl,(#4d39)              ; @28FE
        ld      bc,(#4d0c)              ; @2901
        ld      a,l                     ; @2905
        add     a,a                     ; @2906
        sub     c                       ; @2907
        ld      l,a                     ; @2908
        ld      a,h                     ; @2909
        add     a,a                     ; @290A
        sub     b                       ; @290B
        ld      h,a                     ; @290C
        ex      de,hl                   ; @290D
        ld      hl,(#4d12)              ; @290E
        ld      a,(#4d3c)               ; @2911
        call    #2966                   ; @2914
        ld      (#4d26),hl              ; @2917
        ld      (#4d3c),a               ; @291A
        ret                             ; @291D

        ld      (#4d3e),hl              ; @291E
        xor     #02                     ; @2921
        ld      (#4d3d),a               ; @2923
        call    #2a23                   ; @2926
        and     #03                     ; @2929
        ld      hl,#4d3b                ; @292B
        ld      (hl),a                  ; @292E
        add     a,a                     ; @292F
        ld      e,a                     ; @2930
        ld      d,#00                   ; @2931
        ld      ix,#32ff                ; @2933
        add     ix,de                   ; @2937
        ld      iy,#4d3e                ; @2939
        ld      a,(#4d3d)               ; @293D
        cp      (hl)                    ; @2940
        jp      z,#2957                 ; @2941
        call    #200f                   ; @2944
        and     #c0                     ; @2947
        sub     #c0                     ; @2949
        jr      z,#2957                 ; @294B  (10)
        ld      l,(ix+#00)              ; @294D
        ld      h,(ix+#01)              ; @2950
        ld      a,(#4d3b)               ; @2953
        ret                             ; @2956

        inc     ix                      ; @2957
        inc     ix                      ; @2959
        ld      hl,#4d3b                ; @295B
        ld      a,(hl)                  ; @295E
        inc     a                       ; @295F
        and     #03                     ; @2960
        ld      (hl),a                  ; @2962
        jp      #293d                   ; @2963
        ld      (#4d3e),hl              ; @2966
        ld      (#4d40),de              ; @2969
        ld      (#4d3b),a               ; @296D
        xor     #02                     ; @2970
        ld      (#4d3d),a               ; @2972
        ld      hl,#ffff                ; @2975
        ld      (#4d44),hl              ; @2978
        ld      ix,#32ff                ; @297B
        ld      iy,#4d3e                ; @297F
        ld      hl,#4dc7                ; @2983
        ld      (hl),#00                ; @2986
        ld      a,(#4d3d)               ; @2988
        cp      (hl)                    ; @298B
        jp      z,#29c6                 ; @298C
        call    #2000                   ; @298F
        ld      (#4d42),hl              ; @2992
        call    #0065                   ; @2995
        ld      a,(hl)                  ; @2998
        and     #c0                     ; @2999
        sub     #c0                     ; @299B
        jr      z,#29c6                 ; @299D  (39)
        push    ix                      ; @299F
        push    iy                      ; @29A1
        ld      ix,#4d40                ; @29A3
        ld      iy,#4d42                ; @29A7
        call    #29ea                   ; @29AB
        pop     iy                      ; @29AE
        pop     ix                      ; @29B0
        ex      de,hl                   ; @29B2
        ld      hl,(#4d44)              ; @29B3
        and     a                       ; @29B6
        sbc     hl,de                   ; @29B7
        jp      c,#29c6                 ; @29B9
        ld      (#4d44),de              ; @29BC
        ld      a,(#4dc7)               ; @29C0
        ld      (#4d3b),a               ; @29C3
        inc     ix                      ; @29C6
        inc     ix                      ; @29C8
        ld      hl,#4dc7                ; @29CA
        inc     (hl)                    ; @29CD
        ld      a,#04                   ; @29CE
        cp      (hl)                    ; @29D0
        jp      nz,#2988                ; @29D1
        ld      a,(#4d3b)               ; @29D4
        add     a,a                     ; @29D7
        ld      e,a                     ; @29D8
        ld      d,#00                   ; @29D9
        ld      ix,#32ff                ; @29DB
        add     ix,de                   ; @29DF
        ld      l,(ix+#00)              ; @29E1
        ld      h,(ix+#01)              ; @29E4
        srl     a                       ; @29E7
        ret                             ; @29E9

        ld      a,(ix+#00)              ; @29EA
        ld      b,(iy+#00)              ; @29ED
        sub     b                       ; @29F0
        jp      nc,#29f9                ; @29F1
        ld      a,b                     ; @29F4
        ld      b,(ix+#00)              ; @29F5
        sub     b                       ; @29F8
        call    #2a12                   ; @29F9
        push    hl                      ; @29FC
        ld      a,(ix+#01)              ; @29FD
        ld      b,(iy+#01)              ; @2A00
        sub     b                       ; @2A03
        jp      nc,#2a0c                ; @2A04
        ld      a,b                     ; @2A07
        ld      b,(ix+#01)              ; @2A08
        sub     b                       ; @2A0B
        call    #2a12                   ; @2A0C
        pop     bc                      ; @2A0F
        add     hl,bc                   ; @2A10
        ret                             ; @2A11

        ld      h,a                     ; @2A12
        ld      e,a                     ; @2A13
        ld      l,#00                   ; @2A14
        ld      d,l                     ; @2A16
        ld      c,#08                   ; @2A17
        add     hl,hl                   ; @2A19
        jp      nc,#2a1e                ; @2A1A
        add     hl,de                   ; @2A1D
        dec     c                       ; @2A1E
        jp      nz,#2a19                ; @2A1F
        ret                             ; @2A22

        ld      hl,(#4dc9)              ; @2A23
        ld      d,h                     ; @2A26
        ld      e,l                     ; @2A27
        add     hl,hl                   ; @2A28
        add     hl,hl                   ; @2A29
        add     hl,de                   ; @2A2A
        inc     hl                      ; @2A2B
        ld      a,h                     ; @2A2C
        and     #1f                     ; @2A2D
        ld      h,a                     ; @2A2F
        ld      a,(hl)                  ; @2A30
        ld      (#4dc9),hl              ; @2A31
        ret                             ; @2A34

        ld      de,#4040                ; @2A35
        ld      hl,#43c0                ; @2A38
        and     a                       ; @2A3B
        sbc     hl,de                   ; @2A3C
        ret     z                       ; @2A3E

        ld      a,(de)                  ; @2A3F
        cp      #10                     ; @2A40
        jp      z,#2a53                 ; @2A42
        cp      #12                     ; @2A45
        jp      z,#2a53                 ; @2A47
        cp      #14                     ; @2A4A
        jp      z,#2a53                 ; @2A4C
        inc     de                      ; @2A4F
        jp      #2a38                   ; @2A50
        ld      a,#40                   ; @2A53
        ld      (de),a                  ; @2A55
        inc     de                      ; @2A56
        jp      #2a38                   ; @2A57
        ld      a,(#4e00)               ; @2A5A
        cp      #01                     ; @2A5D
        ret     z                       ; @2A5F

        ld      hl,#2b17                ; @2A60
        rst     #18                     ; @2A63
        ex      de,hl                   ; @2A64
        call    #2b0b                   ; @2A65
        ld      a,e                     ; @2A68
        add     a,(hl)                  ; @2A69
        daa                             ; @2A6A
        ld      (hl),a                  ; @2A6B
        inc     hl                      ; @2A6C
        ld      a,d                     ; @2A6D
        adc     a,(hl)                  ; @2A6E
        daa                             ; @2A6F
        ld      (hl),a                  ; @2A70
        ld      e,a                     ; @2A71
        inc     hl                      ; @2A72
        ld      a,#00                   ; @2A73
        adc     a,(hl)                  ; @2A75
        daa                             ; @2A76
        ld      (hl),a                  ; @2A77
        ld      d,a                     ; @2A78
        ex      de,hl                   ; @2A79
        add     hl,hl                   ; @2A7A
        add     hl,hl                   ; @2A7B
        add     hl,hl                   ; @2A7C
        add     hl,hl                   ; @2A7D
        ld      a,(#4e71)               ; @2A7E
        dec     a                       ; @2A81
        cp      h                       ; @2A82
        call    c,#2b33                 ; @2A83
        call    #2aaf                   ; @2A86
        inc     de                      ; @2A89
        inc     de                      ; @2A8A
        inc     de                      ; @2A8B
        ld      hl,#4e8a                ; @2A8C  High score?
        ld      b,#03                   ; @2A8F
        ld      a,(de)                  ; @2A91
        cp      (hl)                    ; @2A92
        ret     c                       ; @2A93

        jr      nz,#2a9b                ; @2A94  (5)
        dec     de                      ; @2A96
        dec     hl                      ; @2A97
        djnz    #2a91                   ; @2A98  (-9)
        ret                             ; @2A9A

        call    #2b0b                   ; @2A9B
        ld      de,#4e88                ; @2A9E
        ld      bc,#0003                ; @2AA1
        ldir                            ; @2AA4
        dec     de                      ; @2AA6
        ld      bc,#0304                ; @2AA7
        ld      hl,#43f2                ; @2AAA
        jr      #2abe                   ; @2AAD  (15)
        ld      a,(#4e09)               ; @2AAF
        ld      bc,#0304                ; @2AB2
        ld      hl,#43fc                ; @2AB5
        and     a                       ; @2AB8
        jr      z,#2abe                 ; @2AB9  (3)
        ld      hl,#43e9                ; @2ABB

;; Draw score, (b) bytes
        ld      a,(de)                  ; @2ABE
        rrca                            ; @2ABF
        rrca                            ; @2AC0
        rrca                            ; @2AC1
        rrca                            ; @2AC2
        call    #2ace                   ; @2AC3
        ld      a,(de)                  ; @2AC6
        call    #2ace                   ; @2AC7
        dec     de                      ; @2ACA
        djnz    #2abe                   ; @2ACB  (-15)
        ret                             ; @2ACD

;;  Draw digit (discard leading 0's)
        and     #0f                     ; @2ACE
        jr      z,#2ad6                 ; @2AD0  a=0?
        ld      c,#00                   ; @2AD2
        jr      #2add                   ; @2AD4
        ld      a,c                     ; @2AD6  c->a
        and     a                       ; @2AD7
        jr      z,#2add                 ; @2AD8  (3)
        ld      a,#40                   ; @2ADA
        dec     c                       ; @2ADC
        ld      (hl),a                  ; @2ADD
        dec     hl                      ; @2ADE
        ret                             ; @2ADF

        ld      b,#00                   ; @2AE0  Draw 'High Score'
        call    #2c5e                   ; @2AE2

        xor     a                       ; @2AE5  Clear P1 score
        ld      hl,#4e80                ; @2AE6
        ld      b,#08                   ; @2AE9
        rst     #8                      ; @2AEB

;2aec  010403    ld      bc,#0304	; Draw Score P1
;2aef  11824e    ld      de,#4e82
        ld      bc,#0304                ; @2AEC  3 bytes, suppress up to 4 leading zeroes
        ld      de,#4e82                ; @2AEF
        ld      hl,#43fc                ; @2AF2  location
        call    #2abe                   ; @2AF5

;2af8  010403    ld      bc,#0304	; Draw Score P2
;2afb  11864e    ld      de,#4e86
        ld      bc,#0304                ; @2AF8
        ld      de,#4e86                ; @2AFB
        ld      hl,#43e9                ; @2AFE
        ld      a,(#4e70)               ; @2B01
        and     a                       ; @2B04
        jr      nz,#2abe                ; @2B05  score needed

        ld      c,#06                   ; @2B07
        jr      #2abe                   ; @2B09  draw blanks

        ld      a,(#4e09)               ; @2B0B
        ld      hl,#4e80                ; @2B0E
        and     a                       ; @2B11
        ret     z                       ; @2B12

        ld      hl,#4e84                ; @2B13
        ret                             ; @2B16

;; SCORING TABLE

score_table:
        db      #10,#00                 ; @2B17  dot
        db      #50,#00                 ; @2B19  pellet
        db      #00,#02                 ; @2B1B  ghost 1
        db      #00,#04                 ; @2B1D  ghost 2
        db      #00,#08                 ; @2B1F  ghost 3
        db      #00,#16                 ; @2B21  ghost 4
        db      #00,#01                 ; @2B23  fruit
        db      #00,#03                 ; @2B25  fruit
        db      #00,#05                 ; @2B27  fruit
        db      #00,#07                 ; @2B29  fruit
        db      #00,#10                 ; @2B2B  fruit
        db      #00,#20                 ; @2B2D  fruit
        db      #00,#30                 ; @2B2F  fruit
        db      #00,#50                 ; @2B31  fruit

        inc     de                      ; @2B33
        ld      l,e                     ; @2B34
        ld      h,d                     ; @2B35
        dec     de                      ; @2B36
        bit     0,(hl)                  ; @2B37
        ret     nz                      ; @2B39

        set     0,(hl)                  ; @2B3A
        ld      hl,#4e9c                ; @2B3C
        set     0,(hl)                  ; @2B3F
        ld      hl,#4e14                ; @2B41
        inc     (hl)                    ; @2B44
        ld      hl,#4e15                ; @2B45
        inc     (hl)                    ; @2B48
        ld      b,(hl)                  ; @2B49
        ld      hl,#401a                ; @2B4A
        ld      c,#05                   ; @2B4D
        ld      a,b                     ; @2B4F
        and     a                       ; @2B50
        jr      z,#2b61                 ; @2B51  (14)
        cp      #06                     ; @2B53
        jr      nc,#2b61                ; @2B55  (10)
        ld      a,#20                   ; @2B57
        call    #2b8f                   ; @2B59
        dec     hl                      ; @2B5C
        dec     hl                      ; @2B5D
        dec     c                       ; @2B5E
        djnz    #2b57                   ; @2B5F  (-10)
        dec     c                       ; @2B61
        ret     m                       ; @2B62

        call    #2b7e                   ; @2B63
        dec     hl                      ; @2B66
        dec     hl                      ; @2B67
        jr      #2b61                   ; @2B68  (-9)
        ld      a,(#4e00)               ; @2B6A
        cp      #01                     ; @2B6D
        ret     z                       ; @2B6F

        call    #2bcd                   ; @2B70
        ld      (de),a                  ; @2B73
        ld      b,h                     ; @2B74
        add     hl,bc                   ; @2B75
        ld      a,(bc)                  ; @2B76
        ld      (bc),a                  ; @2B77
        ld      hl,#4e15                ; @2B78
        ld      b,(hl)                  ; @2B7B
        jr      #2b4a                   ; @2B7C  (-52)
        ld      a,#40                   ; @2B7E
;; Draw [a] to a 2x2 char square
        push    hl                      ; @2B80
        push    de                      ; @2B81
        ld      (hl),a                  ; @2B82
        inc     hl                      ; @2B83
        ld      (hl),a                  ; @2B84
        ld      de,#001f                ; @2B85
        add     hl,de                   ; @2B88
        ld      (hl),a                  ; @2B89
        inc     hl                      ; @2B8A
        ld      (hl),a                  ; @2B8B
        pop     de                      ; @2B8C
        pop     hl                      ; @2B8D
        ret                             ; @2B8E

;; Used to draw fruit
        push    hl                      ; @2B8F
        push    de                      ; @2B90
        ld      de,#001f                ; @2B91
        ld      (hl),a                  ; @2B94
        inc     a                       ; @2B95
        inc     hl                      ; @2B96
        ld      (hl),a                  ; @2B97
        inc     a                       ; @2B98
        add     hl,de                   ; @2B99
        ld      (hl),a                  ; @2B9A
        inc     a                       ; @2B9B
        inc     hl                      ; @2B9C
        ld      (hl),a                  ; @2B9D
        pop     de                      ; @2B9E
        pop     hl                      ; @2B9F
        ret                             ; @2BA0

;; Draw # credits/free play on bottom of screen
        ld      a,(#4e6e)               ; @2BA1  Check # credits
        cp      #ff                     ; @2BA4
        jr      nz,#2bad                ; @2BA6  (5)
        ld      b,#02                   ; @2BA8
        jp      #2c5e                   ; @2BAA
        ld      b,#01                   ; @2BAD
        call    #2c5e                   ; @2BAF
        ld      a,(#4e6e)               ; @2BB2
        and     #f0                     ; @2BB5
        jr      z,#2bc2                 ; @2BB7  (9)
        rrca                            ; @2BB9
        rrca                            ; @2BBA
        rrca                            ; @2BBB
        rrca                            ; @2BBC
        add     a,#30                   ; @2BBD
        ld      (#4034),a               ; @2BBF
        ld      a,(#4e6e)               ; @2BC2
        and     #0f                     ; @2BC5
        add     a,#30                   ; @2BC7
        ld      (#4033),a               ; @2BC9
        ret                             ; @2BCC

        pop     hl                      ; @2BCD
        ld      e,(hl)                  ; @2BCE
        inc     hl                      ; @2BCF
        ld      d,(hl)                  ; @2BD0
        inc     hl                      ; @2BD1
        ld      c,(hl)                  ; @2BD2
        inc     hl                      ; @2BD3
        ld      b,(hl)                  ; @2BD4
        inc     hl                      ; @2BD5
        ld      a,(hl)                  ; @2BD6
        inc     hl                      ; @2BD7
        push    hl                      ; @2BD8
        ex      de,hl                   ; @2BD9
        ld      de,#0020                ; @2BDA
        push    hl                      ; @2BDD
        push    bc                      ; @2BDE
        ld      (hl),c                  ; @2BDF
        inc     hl                      ; @2BE0
        djnz    #2bdf                   ; @2BE1  (-4)
        pop     bc                      ; @2BE3
        pop     hl                      ; @2BE4
        add     hl,de                   ; @2BE5
        dec     a                       ; @2BE6
        jr      nz,#2bdd                ; @2BE7  (-12)
        ret                             ; @2BE9

        ld      a,(#4e00)               ; @2BEA
        cp      #01                     ; @2BED
        ret     z                       ; @2BEF

        ld      a,(#4e13)               ; @2BF0  Load level #
        inc     a                       ; @2BF3  Increment
        cp      #08                     ; @2BF4  >= 8?
        jp      nc,#2c2e                ; @2BF6  No -> 0x2c2e
        ld      de,#3b08                ; @2BF9  Fruit table?
        ld      b,a                     ; @2BFC
        ld      c,#07                   ; @2BFD  Fruit count
        ld      hl,#4004                ; @2BFF  Starting loc
        ld      a,(de)                  ; @2C02
        call    #2b8f                   ; @2C03  Draw fruit

        ld      a,#04                   ; @2C06  v
        add     a,h                     ; @2C08  v
        ld      h,a                     ; @2C09  v
        inc     de                      ; @2C0A  v
        ld      a,(de)                  ; @2C0B  v
        call    #2b80                   ; @2C0C  Erase next fruit
        ld      a,#fc                   ; @2C0F
        add     a,h                     ; @2C11
        ld      h,a                     ; @2C12
        inc     de                      ; @2C13
        inc     hl                      ; @2C14
        inc     hl                      ; @2C15
        dec     c                       ; @2C16
        djnz    #2c02                   ; @2C17  (-23)
        dec     c                       ; @2C19
        ret     m                       ; @2C1A

        call    #2b7e                   ; @2C1B
        ld      a,#04                   ; @2C1E
        add     a,h                     ; @2C20
        ld      h,a                     ; @2C21
        xor     a                       ; @2C22
        call    #2b80                   ; @2C23
        ld      a,#fc                   ; @2C26
        add     a,h                     ; @2C28
        ld      h,a                     ; @2C29
        inc     hl                      ; @2C2A
        inc     hl                      ; @2C2B
        jr      #2c19                   ; @2C2C  (-21)

        cp      #13                     ; @2C2E
        jr      c,#2c34                 ; @2C30  (2)
        ld      a,#13                   ; @2C32
        sub     #07                     ; @2C34
        ld      c,a                     ; @2C36
        ld      b,#00                   ; @2C37
        ld      hl,#3b08                ; @2C39
        add     hl,bc                   ; @2C3C
        add     hl,bc                   ; @2C3D
        ex      de,hl                   ; @2C3E
        ld      b,#07                   ; @2C3F
        jp      #2bfd                   ; @2C41

        ld      b,a                     ; @2C44
        and     #0f                     ; @2C45
        add     a,#00                   ; @2C47
        daa                             ; @2C49
        ld      c,a                     ; @2C4A
        ld      a,b                     ; @2C4B
        and     #f0                     ; @2C4C
        jr      z,#2c5b                 ; @2C4E  (11)
        rrca                            ; @2C50
        rrca                            ; @2C51
        rrca                            ; @2C52
        rrca                            ; @2C53
        ld      b,a                     ; @2C54
        xor     a                       ; @2C55
        add     a,#16                   ; @2C56
        daa                             ; @2C58
        djnz    #2c56                   ; @2C59  (-5)
        add     a,c                     ; @2C5B
        daa                             ; @2C5C
        ret                             ; @2C5D

;; This gets called a lot...
;; Appears to draw messages from a table with
;;   coordinates and message data
;;   b=message # in table

        ld      hl,#36a5                ; @2C5E
        rst     #18                     ; @2C61  (hl+2*b) -> hl
        ld      e,(hl)                  ; @2C62
        inc     hl                      ; @2C63
        ld      d,(hl)                  ; @2C64
        ld      ix,#4400                ; @2C65  Start of Color RAM
        add     ix,de                   ; @2C69  Calculate starting pos in CRAM
        push    ix                      ; @2C6B  4400 + (hl) -> stack
        ld      de,#fc00                ; @2C6D
        add     ix,de                   ; @2C70  Calculate starting pos in VRAM
        ld      de,#ffff                ; @2C72  Offset for normal text
        bit     7,(hl)                  ; @2C75
        jr      nz,#2c7c                ; @2C77  (3)
        ld      de,#ffe0                ; @2C79  Offset for top + bottom 2 lines
        inc     hl                      ; @2C7C
        ld      a,b                     ; @2C7D  b -> a
        ld      bc,#0000                ; @2C7E  0 -> b,c
        add     a,a                     ; @2C81  2*a -> a
        jr      c,#2cac                 ; @2C82  Special Draw routine for entries 80+
        ld      a,(hl)                  ; @2C84  Read next char
        cp      #2f                     ; @2C85  #2f = end of text
        jr      z,#2c92                 ; @2C87  Done with VRAM
        ld      (ix+#00),a              ; @2C89  Write char to screen
        inc     hl                      ; @2C8C  Next char
        add     ix,de                   ; @2C8D  Calc next VRAM pos
        inc     b                       ; @2C8F  Inc char count
        jr      #2c84                   ; @2C90  loop
        inc     hl                      ; @2C92
        pop     ix                      ; @2C93  Get CRAM start pos
        ld      a,(hl)                  ; @2C95  Get color
        and     a                       ; @2C96
        jp      m,#2ca4                 ; @2C97  Jump if > #80
        ld      a,(hl)                  ; @2C9A  Get color
        ld      (ix+#00),a              ; @2C9B  Drop in CRAM
        inc     hl                      ; @2C9E  Next color
        add     ix,de                   ; @2C9F  Calc next CRAM pos
        djnz    #2c9a                   ; @2CA1  Loop until b=0
        ret                             ; @2CA3

;; Same as above, but all the same color
        ld      (ix+#00),a              ; @2CA4  Drop in CRAM
        add     ix,de                   ; @2CA7  Calc next CRAM pos
        djnz    #2ca4                   ; @2CA9  Loop until b=0
        ret                             ; @2CAB

;; Message # > 80 (erase previous message?!), use 2nd color code
        ld      a,(hl)                  ; @2CAC  Read next char
        cp      #2f                     ; @2CAD
        jr      z,#2cbb                 ; @2CAF  Done with VRAM
        ld      (ix+#00),#40            ; @2CB1  Write 40 to VRAM?
        inc     hl                      ; @2CB5  Next char
        add     ix,de                   ; @2CB6  Next screen pos
        inc     b                       ; @2CB8  Inc char count
        jr      #2cac                   ; @2CB9  Loop
        inc     hl                      ; @2CBB  Next char
        inc     b                       ; @2CBC  Inc char count
        cpir                            ; @2CBD  Loop until [hl] = 2f
        jr      #2c93                   ; @2CBF  Do CRAM

;;
        ld      hl,#3bc8                ; @2CC1
        ld      ix,#4ecc                ; @2CC4
        ld      iy,#4e8c                ; @2CC8
        call    #2d44                   ; @2CCC
        ld      b,a                     ; @2CCF
        ld      a,(#4ecc)               ; @2CD0
        and     a                       ; @2CD3
        jr      z,#2cda                 ; @2CD4  (4)
        ld      a,b                     ; @2CD6
        ld      (#4e91),a               ; @2CD7
        ld      hl,#3bcc                ; @2CDA
        ld      ix,#4edc                ; @2CDD
        ld      iy,#4e92                ; @2CE1
        call    #2d44                   ; @2CE5
        ld      b,a                     ; @2CE8
        ld      a,(#4edc)               ; @2CE9
        and     a                       ; @2CEC
        jr      z,#2cf3                 ; @2CED  (4)
        ld      a,b                     ; @2CEF
        ld      (#4e96),a               ; @2CF0
        ld      hl,#3bd0                ; @2CF3
        ld      ix,#4eec                ; @2CF6
        ld      iy,#4e97                ; @2CFA
        call    #2d44                   ; @2CFE
        ld      b,a                     ; @2D01
        ld      a,(#4eec)               ; @2D02
        and     a                       ; @2D05
        ret     z                       ; @2D06

        ld      a,b                     ; @2D07
        ld      (#4e9b),a               ; @2D08
        ret                             ; @2D0B

        ld      hl,#3b30                ; @2D0C
        ld      ix,#4e9c                ; @2D0F
        ld      iy,#4e8c                ; @2D13
        call    #2dee                   ; @2D17
        ld      (#4e91),a               ; @2D1A
        ld      hl,#3b40                ; @2D1D
        ld      ix,#4eac                ; @2D20
        ld      iy,#4e92                ; @2D24
        call    #2dee                   ; @2D28
        ld      (#4e96),a               ; @2D2B
        ld      hl,#3b80                ; @2D2E
        ld      ix,#4ebc                ; @2D31
        ld      iy,#4e97                ; @2D35
        call    #2dee                   ; @2D39
        ld      (#4e9b),a               ; @2D3C
        xor     a                       ; @2D3F
        ld      (#4e90),a               ; @2D40
        ret                             ; @2D43

        ld      a,(ix+#00)              ; @2D44
        and     a                       ; @2D47
        jp      z,#2df4                 ; @2D48
        ld      c,a                     ; @2D4B
        ld      b,#08                   ; @2D4C
        ld      e,#80                   ; @2D4E
        ld      a,e                     ; @2D50
        and     c                       ; @2D51
        jr      nz,#2d59                ; @2D52  (5)
        srl     e                       ; @2D54
        djnz    #2d50                   ; @2D56  (-8)
        ret                             ; @2D58

        ld      a,(ix+#02)              ; @2D59
        and     e                       ; @2D5C
        jr      nz,#2d66                ; @2D5D  (7)
        ld      (ix+#02),e              ; @2D5F
        dec     b                       ; @2D62
        rst     #18                     ; @2D63
        jr      #2d72                   ; @2D64  (12)
        dec     (ix+#0c)                ; @2D66
        jp      nz,#2dd7                ; @2D69
        ld      l,(ix+#06)              ; @2D6C
        ld      h,(ix+#07)              ; @2D6F
        ld      a,(hl)                  ; @2D72
        inc     hl                      ; @2D73
        ld      (ix+#06),l              ; @2D74
        ld      (ix+#07),h              ; @2D77
        cp      #f0                     ; @2D7A
        jr      c,#2da5                 ; @2D7C  (39)
        ld      hl,#2d6c                ; @2D7E
        push    hl                      ; @2D81
        and     #0f                     ; @2D82
        rst     #20                     ; @2D84
        ld      d,l                     ; @2D85
        cpl                             ; @2D86
        ld      h,l                     ; @2D87
        cpl                             ; @2D88
        ld      (hl),a                  ; @2D89
        cpl                             ; @2D8A
        adc     a,c                     ; @2D8B
        cpl                             ; @2D8C
        sbc     a,e                     ; @2D8D
        cpl                             ; @2D8E
        inc     c                       ; @2D8F
        nop                             ; @2D90
        inc     c                       ; @2D91
        nop                             ; @2D92
        inc     c                       ; @2D93
        nop                             ; @2D94
        inc     c                       ; @2D95
        nop                             ; @2D96
        inc     c                       ; @2D97
        nop                             ; @2D98
        inc     c                       ; @2D99
        nop                             ; @2D9A
        inc     c                       ; @2D9B
        nop                             ; @2D9C
        inc     c                       ; @2D9D
        nop                             ; @2D9E
        inc     c                       ; @2D9F
        nop                             ; @2DA0
        inc     c                       ; @2DA1
        nop                             ; @2DA2
        xor     l                       ; @2DA3
        cpl                             ; @2DA4
        ld      b,a                     ; @2DA5
        and     #1f                     ; @2DA6
        jr      z,#2dad                 ; @2DA8  (3)
        ld      (ix+#0d),b              ; @2DAA
        ld      c,(ix+#09)              ; @2DAD
        ld      a,(ix+#0b)              ; @2DB0
        and     #08                     ; @2DB3
        jr      z,#2db9                 ; @2DB5  (2)
        ld      c,#00                   ; @2DB7
        ld      (ix+#0f),c              ; @2DB9
        ld      a,b                     ; @2DBC
        rlca                            ; @2DBD
        rlca                            ; @2DBE
        rlca                            ; @2DBF
        and     #07                     ; @2DC0
        ld      hl,#3bb0                ; @2DC2
        rst     #10                     ; @2DC5
        ld      (ix+#0c),a              ; @2DC6
        ld      a,b                     ; @2DC9
        and     #1f                     ; @2DCA
        jr      z,#2dd7                 ; @2DCC  (9)
        and     #0f                     ; @2DCE
        ld      hl,#3bb8                ; @2DD0
        rst     #10                     ; @2DD3
        ld      (ix+#0e),a              ; @2DD4
        ld      l,(ix+#0e)              ; @2DD7
        ld      h,#00                   ; @2DDA
        ld      a,(ix+#0d)              ; @2DDC
        and     #10                     ; @2DDF
        jr      z,#2de5                 ; @2DE1  (2)
        ld      a,#01                   ; @2DE3
        add     a,(ix+#04)              ; @2DE5
        jp      z,#2ee8                 ; @2DE8
        jp      #2ee4                   ; @2DEB
        ld      a,(ix+#00)              ; @2DEE
        and     a                       ; @2DF1
        jr      nz,#2e1b                ; @2DF2  (39)
        ld      a,(ix+#02)              ; @2DF4
        and     a                       ; @2DF7
        ret     z                       ; @2DF8

        ld      (ix+#02),#00            ; @2DF9
        ld      (ix+#0d),#00            ; @2DFD
        ld      (ix+#0e),#00            ; @2E01
        ld      (ix+#0f),#00            ; @2E05
        ld      (iy+#00),#00            ; @2E09
        ld      (iy+#01),#00            ; @2E0D
        ld      (iy+#02),#00            ; @2E11
        ld      (iy+#03),#00            ; @2E15
        xor     a                       ; @2E19
        ret                             ; @2E1A

        ld      c,a                     ; @2E1B
        ld      b,#08                   ; @2E1C
        ld      e,#80                   ; @2E1E
        ld      a,e                     ; @2E20
        and     c                       ; @2E21
        jr      nz,#2e29                ; @2E22  (5)
        srl     e                       ; @2E24
        djnz    #2e20                   ; @2E26  (-8)
        ret                             ; @2E28

        ld      a,(ix+#02)              ; @2E29
        and     e                       ; @2E2C
        jr      nz,#2e6e                ; @2E2D  (63)
        ld      (ix+#02),e              ; @2E2F
        dec     b                       ; @2E32
        ld      a,b                     ; @2E33
        rlca                            ; @2E34
        rlca                            ; @2E35
        rlca                            ; @2E36
        ld      c,a                     ; @2E37
        ld      b,#00                   ; @2E38
        push    hl                      ; @2E3A
        add     hl,bc                   ; @2E3B
        push    ix                      ; @2E3C
        pop     de                      ; @2E3E
        inc     de                      ; @2E3F
        inc     de                      ; @2E40
        inc     de                      ; @2E41
        ld      bc,#0008                ; @2E42
        ldir                            ; @2E45
        pop     hl                      ; @2E47
        ld      a,(ix+#06)              ; @2E48
        and     #7f                     ; @2E4B
        ld      (ix+#0c),a              ; @2E4D
        ld      a,(ix+#04)              ; @2E50
        ld      (ix+#0e),a              ; @2E53
        ld      a,(ix+#09)              ; @2E56
        ld      b,a                     ; @2E59
        rrca                            ; @2E5A
        rrca                            ; @2E5B
        rrca                            ; @2E5C
        rrca                            ; @2E5D
        and     #0f                     ; @2E5E
        ld      (ix+#0b),a              ; @2E60
        and     #08                     ; @2E63
        jr      nz,#2e6e                ; @2E65  (7)
        ld      (ix+#0f),b              ; @2E67
        ld      (ix+#0d),#00            ; @2E6A
        dec     (ix+#0c)                ; @2E6E
        jr      nz,#2ecd                ; @2E71  (90)
        ld      a,(ix+#08)              ; @2E73
        and     a                       ; @2E76
        jr      z,#2e89                 ; @2E77  (16)
        dec     (ix+#08)                ; @2E79
        jr      nz,#2e89                ; @2E7C  (11)
        ld      a,e                     ; @2E7E
        cpl                             ; @2E7F
        and     (ix+#00)                ; @2E80
        ld      (ix+#00),a              ; @2E83
        jp      #2dee                   ; @2E86
        ld      a,(ix+#06)              ; @2E89
        and     #7f                     ; @2E8C
        ld      (ix+#0c),a              ; @2E8E
        bit     7,(ix+#06)              ; @2E91
        jr      z,#2ead                 ; @2E95  (22)
        ld      a,(ix+#05)              ; @2E97
        neg                             ; @2E9A
        ld      (ix+#05),a              ; @2E9C
        bit     0,(ix+#0d)              ; @2E9F
        set     0,(ix+#0d)              ; @2EA3
        jr      z,#2ecd                 ; @2EA7  (36)
        res     0,(ix+#0d)              ; @2EA9
        ld      a,(ix+#04)              ; @2EAD
        add     a,(ix+#07)              ; @2EB0
        ld      (ix+#04),a              ; @2EB3
        ld      (ix+#0e),a              ; @2EB6
        ld      a,(ix+#09)              ; @2EB9
        add     a,(ix+#0a)              ; @2EBC
        ld      (ix+#09),a              ; @2EBF
        ld      b,a                     ; @2EC2
        ld      a,(ix+#0b)              ; @2EC3
        and     #08                     ; @2EC6
        jr      nz,#2ecd                ; @2EC8  (3)
        ld      (ix+#0f),b              ; @2ECA
        ld      a,(ix+#0e)              ; @2ECD
        add     a,(ix+#05)              ; @2ED0
        ld      (ix+#0e),a              ; @2ED3
        ld      l,a                     ; @2ED6
        ld      h,#00                   ; @2ED7
        ld      a,(ix+#03)              ; @2ED9
        and     #70                     ; @2EDC
        jr      z,#2ee8                 ; @2EDE  (8)
        rrca                            ; @2EE0
        rrca                            ; @2EE1
        rrca                            ; @2EE2
        rrca                            ; @2EE3
        ld      b,a                     ; @2EE4
        add     hl,hl                   ; @2EE5
        djnz    #2ee5                   ; @2EE6  (-3)
        ld      (iy+#00),l              ; @2EE8
        ld      a,l                     ; @2EEB
        rrca                            ; @2EEC
        rrca                            ; @2EED
        rrca                            ; @2EEE
        rrca                            ; @2EEF
        ld      (iy+#01),a              ; @2EF0
        ld      (iy+#02),h              ; @2EF3
        ld      a,h                     ; @2EF6
        rrca                            ; @2EF7
        rrca                            ; @2EF8
        rrca                            ; @2EF9
        rrca                            ; @2EFA
        ld      (iy+#03),a              ; @2EFB
        ld      a,(ix+#0b)              ; @2EFE
        rst     #20                     ; @2F01
        ld      (#262f),hl              ; @2F02
        cpl                             ; @2F05
        dec     hl                      ; @2F06
        cpl                             ; @2F07
        inc     a                       ; @2F08
        cpl                             ; @2F09
        ld      b,e                     ; @2F0A
        cpl                             ; @2F0B
        ld      c,d                     ; @2F0C
        cpl                             ; @2F0D
        ld      c,e                     ; @2F0E
        cpl                             ; @2F0F
        ld      c,h                     ; @2F10
        cpl                             ; @2F11
        ld      c,l                     ; @2F12
        cpl                             ; @2F13
        ld      c,(hl)                  ; @2F14
        cpl                             ; @2F15
        ld      c,a                     ; @2F16
        cpl                             ; @2F17
        ld      d,b                     ; @2F18
        cpl                             ; @2F19
        ld      d,c                     ; @2F1A
        cpl                             ; @2F1B
        ld      d,d                     ; @2F1C
        cpl                             ; @2F1D
        ld      d,e                     ; @2F1E
        cpl                             ; @2F1F
        ld      d,h                     ; @2F20
        cpl                             ; @2F21
        ld      a,(ix+#0f)              ; @2F22
        ret                             ; @2F25

        ld      a,(ix+#0f)              ; @2F26
        jr      #2f34                   ; @2F29  (9)
        ld      a,(#4c84)               ; @2F2B
        and     #01                     ; @2F2E
        ld      a,(ix+#0f)              ; @2F30
        ret     nz                      ; @2F33

        and     #0f                     ; @2F34
        ret     z                       ; @2F36

        dec     a                       ; @2F37
        ld      (ix+#0f),a              ; @2F38
        ret                             ; @2F3B

        ld      a,(#4c84)               ; @2F3C
        and     #03                     ; @2F3F
        jr      #2f30                   ; @2F41  (-19)
        ld      a,(#4c84)               ; @2F43
        and     #07                     ; @2F46
        jr      #2f30                   ; @2F48  (-26)
        ret                             ; @2F4A

        ret                             ; @2F4B

        ret                             ; @2F4C

        ret                             ; @2F4D

        ret                             ; @2F4E

        ret                             ; @2F4F

        ret                             ; @2F50

        ret                             ; @2F51

        ret                             ; @2F52

        ret                             ; @2F53

        ret                             ; @2F54

        ld      l,(ix+#06)              ; @2F55
        ld      h,(ix+#07)              ; @2F58
        ld      a,(hl)                  ; @2F5B
        ld      (ix+#06),a              ; @2F5C
        inc     hl                      ; @2F5F
        ld      a,(hl)                  ; @2F60
        ld      (ix+#07),a              ; @2F61
        ret                             ; @2F64

        ld      l,(ix+#06)              ; @2F65
        ld      h,(ix+#07)              ; @2F68
        ld      a,(hl)                  ; @2F6B
        inc     hl                      ; @2F6C
        ld      (ix+#06),l              ; @2F6D
        ld      (ix+#07),h              ; @2F70
        ld      (ix+#03),a              ; @2F73
        ret                             ; @2F76

        ld      l,(ix+#06)              ; @2F77
        ld      h,(ix+#07)              ; @2F7A
        ld      a,(hl)                  ; @2F7D
        inc     hl                      ; @2F7E
        ld      (ix+#06),l              ; @2F7F
        ld      (ix+#07),h              ; @2F82
        ld      (ix+#04),a              ; @2F85
        ret                             ; @2F88

        ld      l,(ix+#06)              ; @2F89
        ld      h,(ix+#07)              ; @2F8C
        ld      a,(hl)                  ; @2F8F
        inc     hl                      ; @2F90
        ld      (ix+#06),l              ; @2F91
        ld      (ix+#07),h              ; @2F94
        ld      (ix+#09),a              ; @2F97
        ret                             ; @2F9A

        ld      l,(ix+#06)              ; @2F9B
        ld      h,(ix+#07)              ; @2F9E
        ld      a,(hl)                  ; @2FA1
        inc     hl                      ; @2FA2
        ld      (ix+#06),l              ; @2FA3
        ld      (ix+#07),h              ; @2FA6
        ld      (ix+#0b),a              ; @2FA9
        ret                             ; @2FAC

        ld      a,(ix+#02)              ; @2FAD
        cpl                             ; @2FB0
        and     (ix+#00)                ; @2FB1
        ld      (ix+#00),a              ; @2FB4
        jp      #2df4                   ; @2FB7
        nop                             ; @2FBA
        nop                             ; @2FBB
        nop                             ; @2FBC
        nop                             ; @2FBD
        nop                             ; @2FBE
        nop                             ; @2FBF
        nop                             ; @2FC0
        nop                             ; @2FC1
        nop                             ; @2FC2
        nop                             ; @2FC3
        nop                             ; @2FC4
        nop                             ; @2FC5
        nop                             ; @2FC6
        nop                             ; @2FC7
        nop                             ; @2FC8
        nop                             ; @2FC9
        nop                             ; @2FCA
        nop                             ; @2FCB
        nop                             ; @2FCC
        nop                             ; @2FCD
        nop                             ; @2FCE
        nop                             ; @2FCF
        nop                             ; @2FD0
        nop                             ; @2FD1
        nop                             ; @2FD2
        nop                             ; @2FD3
        nop                             ; @2FD4
        nop                             ; @2FD5
        nop                             ; @2FD6
        nop                             ; @2FD7
        nop                             ; @2FD8
        nop                             ; @2FD9
        nop                             ; @2FDA
        nop                             ; @2FDB
        nop                             ; @2FDC
        nop                             ; @2FDD
        nop                             ; @2FDE
        nop                             ; @2FDF
        nop                             ; @2FE0
        nop                             ; @2FE1
        nop                             ; @2FE2
        nop                             ; @2FE3
        nop                             ; @2FE4
        nop                             ; @2FE5
        nop                             ; @2FE6
        nop                             ; @2FE7
        nop                             ; @2FE8
        nop                             ; @2FE9
        nop                             ; @2FEA
        nop                             ; @2FEB
        nop                             ; @2FEC
        nop                             ; @2FED
        nop                             ; @2FEE
        nop                             ; @2FEF
        nop                             ; @2FF0
        nop                             ; @2FF1
        nop                             ; @2FF2
        nop                             ; @2FF3
        nop                             ; @2FF4
        nop                             ; @2FF5
        nop                             ; @2FF6
        nop                             ; @2FF7
        nop                             ; @2FF8
        nop                             ; @2FF9
        nop                             ; @2FFA
        nop                             ; @2FFB
        nop                             ; @2FFC
        nop                             ; @2FFD
        add     a,e                     ; @2FFE
        ld      c,h                     ; @2FFF

;; Interrupt routine for vector #3ffa

;; Check rom checksums
        assert  $ == #3000
        ld      hl,#0000                ; @3000
        ld      bc,#1000                ; @3003
        ld      (#50c0),a               ; @3006  Kick the dog
        ld      a,c                     ; @3009  a=0
        add     a,(hl)                  ; @300A
        ld      c,a                     ; @300B
        ld      a,l                     ; @300C
        add     a,#02                   ; @300D
        ld      l,a                     ; @300F
        cp      #02                     ; @3010
        jp      nc,#3009                ; @3012
        inc     h                       ; @3015
        djnz    #3006                   ; @3016  (-18)
        ld      a,c                     ; @3018
        and     a                       ; @3019
        jr      nz,#3031                ; @301A  Rom checksum bad (?)

        ld      (#5007),a               ; @301C  Clear coin
        ld      a,h                     ; @301F
        cp      #30                     ; @3020
        jp      nz,#3003                ; @3022  Continue for other roms
        ld      h,#00                   ; @3025
        inc     l                       ; @3027
        ld      a,l                     ; @3028
        cp      #02                     ; @3029
        jp      c,#3003                 ; @302B
        jp      #3042                   ; @302E

;; Bad rom checksum (?)
        dec     h                       ; @3031
        ld      a,h                     ; @3032
        and     #f0                     ; @3033
        ld      (#5007),a               ; @3035  Clear coin
        rrca                            ; @3038
        rrca                            ; @3039
        rrca                            ; @303A
        rrca                            ; @303B
        ld      e,a                     ; @303C  Failed rom -> e (?)
        ld      b,#00                   ; @303D
        jp      #30bd                   ; @303F

;; RAM test (4c00)
        ld      sp,#3154                ; @3042
        ld      b,#ff                   ; @3045
        pop     hl                      ; @3047  4c00 (first time)
        pop     de                      ; @3048  040f (first time)
        ld      c,b                     ; @3049  0xff -> c

;; Write crap to ram
        ld      (#50c0),a               ; @304A  Kick the dog
        ld      a,c                     ; @304D  0xff -> a
        and     e                       ; @304E  e -> a
        ld      (hl),a                  ; @304F
        add     a,#33                   ; @3050
        ld      c,a                     ; @3052
        inc     l                       ; @3053
        ld      a,l                     ; @3054
        and     #0f                     ; @3055
        jp      nz,#304d                ; @3057
        ld      a,c                     ; @305A
        add     a,a                     ; @305B
        add     a,a                     ; @305C
        add     a,c                     ; @305D
        add     a,#31                   ; @305E
        ld      c,a                     ; @3060
        ld      a,l                     ; @3061
        and     a                       ; @3062
        jp      nz,#304d                ; @3063
        inc     h                       ; @3066
        dec     d                       ; @3067
        jp      nz,#304a                ; @3068
        dec     sp                      ; @306B
        dec     sp                      ; @306C
        dec     sp                      ; @306D
        dec     sp                      ; @306E
        pop     hl                      ; @306F  4c00
        pop     de                      ; @3070  040f
        ld      c,b                     ; @3071

;; Check crap in ram
        ld      (#50c0),a               ; @3072  Kick the dog
        ld      a,c                     ; @3075
        and     e                       ; @3076
        ld      c,a                     ; @3077
        ld      a,(hl)                  ; @3078
        and     e                       ; @3079
        cp      c                       ; @307A
        jp      nz,#30b5                ; @307B  Ram test failed
        add     a,#33                   ; @307E
        ld      c,a                     ; @3080
        inc     l                       ; @3081
        ld      a,l                     ; @3082
        and     #0f                     ; @3083
        jp      nz,#3075                ; @3085
        ld      a,c                     ; @3088
        add     a,a                     ; @3089
        add     a,a                     ; @308A
        add     a,c                     ; @308B
        add     a,#31                   ; @308C
        ld      c,a                     ; @308E
        ld      a,l                     ; @308F
        and     a                       ; @3090
        jp      nz,#3075                ; @3091
        inc     h                       ; @3094
        dec     d                       ; @3095
        jp      nz,#3072                ; @3096
        dec     sp                      ; @3099
        dec     sp                      ; @309A
        dec     sp                      ; @309B
        dec     sp                      ; @309C
        ld      a,b                     ; @309D
        sub     #10                     ; @309E
        ld      b,a                     ; @30A0
        djnz    #3047                   ; @30A1  (-92)

        pop     af                      ; @30A3  4c00
        pop     de                      ; @30A4
        cp      #44                     ; @30A5
        jp      nz,#3045                ; @30A7  Check if 0x44xx done
        ld      a,e                     ; @30AA
        xor     #f0                     ; @30AB
        jp      nz,#3045                ; @30AD  Check if totally done
        ld      b,#01                   ; @30B0
        jp      #30bd                   ; @30B2

;; Display bad ram (?)
        ld      a,e                     ; @30B5
        and     #01                     ; @30B6
        xor     #01                     ; @30B8
        ld      e,a                     ; @30BA
        ld      b,#00                   ; @30BB

;; Display bad rom (?)
        ld      sp,#4fc0                ; @30BD
        exx                             ; @30C0  Swap register pairs

;; Clear all program ram
        ld      hl,#4c00                ; @30C1
        ld      b,#04                   ; @30C4
        ld      (#50c0),a               ; @30C6  Kick watchdog
        ld      (hl),#00                ; @30C9
        inc     l                       ; @30CB
        jr      nz,#30c9                ; @30CC  (-5)
        inc     h                       ; @30CE
        djnz    #30c6                   ; @30CF  (-11)

;; Set all video ram to 0x40
        ld      hl,#4000                ; @30D1
        ld      b,#04                   ; @30D4
        ld      (#50c0),a               ; @30D6  Kick watchdog
        ld      a,#40                   ; @30D9
        ld      (hl),a                  ; @30DB
        inc     l                       ; @30DC
        jr      nz,#30db                ; @30DD  (-4)
        inc     h                       ; @30DF
        djnz    #30d6                   ; @30E0  (-12)

;; Set all color ram to 0x0f
        ld      b,#04                   ; @30E2
        ld      (#50c0),a               ; @30E4
        ld      a,#0f                   ; @30E7
        ld      (hl),a                  ; @30E9
        inc     l                       ; @30EA
        jr      nz,#30e9                ; @30EB  (-4)
        inc     h                       ; @30ED
        djnz    #30e4                   ; @30EE  (-12)

        exx                             ; @30F0  Reswap register pairs
        djnz    #30fb                   ; @30F1  b=1 -> no errors
        ld      b,#23                   ; @30F3
        call    #2c5e                   ; @30F5
        jp      #3174                   ; @30F8  Run code ?!?!?

        ld      a,e                     ; @30FB  Bad rom # -> a
        add     a,#30                   ; @30FC
        ld      (#4184),a               ; @30FE  Write to screen  [31] [30]
        push    bc                      ; @3101  [ff0f]
        push    hl                      ; @3102  [4c00]
        ld      b,#24                   ; @3103
        call    #2c5e                   ; @3105  <=- gets called.
        pop     hl                      ; @3108
        ld      a,h                     ; @3109
        cp      #40                     ; @310A
        ld      hl,(#316c)              ; @310C
        jr      c,#3122                 ; @310F  (17)
        cp      #4c                     ; @3111
        ld      hl,(#316e)              ; @3113
        jr      nc,#3122                ; @3116  (10)
        cp      #44                     ; @3118
        ld      hl,(#3170)              ; @311A
        jr      c,#3122                 ; @311D  (3)
        ld      hl,(#3172)              ; @311F
        ld      a,l                     ; @3122
        ld      (#4204),a               ; @3123
        ld      a,h                     ; @3126
        ld      (#4264),a               ; @3127
        ld      a,(#5000)               ; @312A
        ld      b,a                     ; @312D
        ld      a,(#5040)               ; @312E
        or      b                       ; @3131
        and     #01                     ; @3132
        jr      nz,#3147                ; @3134  (17)
        pop     bc                      ; @3136
        ld      a,c                     ; @3137
        and     #0f                     ; @3138
        ld      b,a                     ; @313A
        ld      a,c                     ; @313B
        and     #f0                     ; @313C
        rrca                            ; @313E
        rrca                            ; @313F
        rrca                            ; @3140
        rrca                            ; @3141
        ld      c,a                     ; @3142
        ld      (#4185),bc              ; @3143
        ld      (#50c0),a               ; @3147
        ld      a,(#5040)               ; @314A
        and     #10                     ; @314D
        jr      z,#3147                 ; @314F  (-10)
        jp      #230b                   ; @3151

;; Stack stuff used in ram test (?)
        db      #00,#4C                 ; @3154
        db      #0F,#04                 ; @3156

        db      #00,#4C                 ; @3158
        db      #F0,#04                 ; @315A

        db      #00,#40                 ; @315C
        db      #0F,#04                 ; @315E

        db      #00,#40                 ; @3160
        db      #F0,#04                 ; @3162

        db      #00,#44                 ; @3164
        db      #0F,#04                 ; @3166

        db      #00,#44                 ; @3168
        db      #F0,#04                 ; @316A

;; RAM Error data
        db      #4F,#40                 ; @316C  O _ -> BAD   ROM
        db      #41,#57                 ; @316E  A W -> BAD W RAM
        db      #41,#56                 ; @3170  A V -> BAD V RAM
        db      #41,#43                 ; @3172  A C -> BAD C RAM

;; Start the game ?!?!?
        ld      hl,#5006                ; @3174
        ld      a,#01                   ; @3177
        ld      (hl),a                  ; @3179  Enable all
        dec     l                       ; @317A
        jr      nz,#3179                ; @317B  (-4)
        xor     a                       ; @317D  0x00->a
        ld      (#5003),a               ; @317E  unflip screen
        sub     #04                     ; @3181  0xfc->a
        out     (#00),a                 ; @3183  set vector
        ld      sp,#4fc0                ; @3185
        ld      (#50c0),a               ; @3188  Kick the dog
        xor     a                       ; @318B  0x00->a
        ld      (#4e00),a               ; @318C
        inc     a                       ; @318F  0x01->a
        ld      (#4e01),a               ; @3190
        ld      (#5000),a               ; @3193  enable interrupts
        ei                              ; @3196  enable interrupts

;; Test mode sound checks
        ld      a,(#5000)               ; @3197
        cpl                             ; @319A
        ld      b,a                     ; @319B
        and     #e0                     ; @319C  Check coin/credit inputs
        jr      z,#31a5                 ; @319E  (5)
        ld      a,#02                   ; @31A0
        ld      (#4e9c),a               ; @31A2  Choose sound 2

        ld      a,(#5040)               ; @31A5
        cpl                             ; @31A8
        ld      c,a                     ; @31A9
        and     #60                     ; @31AA  Check p1/p2 start
        jr      z,#31b3                 ; @31AC  (5)
        ld      a,#01                   ; @31AE
        ld      (#4e9c),a               ; @31B0  Choose sound 1

        ld      a,b                     ; @31B3
        or      c                       ; @31B4
        and     #01                     ; @31B5  Check up
        jr      z,#31be                 ; @31B7  (5)
        ld      a,#08                   ; @31B9
        ld      (#4ebc),a               ; @31BB  Choose sound 8

        ld      a,b                     ; @31BE
        or      c                       ; @31BF
        and     #02                     ; @31C0  Check left
        jr      z,#31c9                 ; @31C2  (5)
        ld      a,#04                   ; @31C4
        ld      (#4ebc),a               ; @31C6  Choose sound 4

        ld      a,b                     ; @31C9
        or      c                       ; @31CA
        and     #04                     ; @31CB  Check right
        jr      z,#31d4                 ; @31CD  (5)
        ld      a,#10                   ; @31CF
        ld      (#4ebc),a               ; @31D1  Choose sound 16

        ld      a,b                     ; @31D4
        or      c                       ; @31D5
        and     #08                     ; @31D6  Check down
        jr      z,#31df                 ; @31D8  (5)
        ld      a,#20                   ; @31DA
        ld      (#4ebc),a               ; @31DC  Choose sound 32

        ld      a,(#5080)               ; @31DF  Read dips
        and     #03                     ; @31E2  Mask coin info
        add     a,#25                   ; @31E4
        ld      b,a                     ; @31E6
        call    #2c5e                   ; @31E7

        ld      a,(#5080)               ; @31EA  Read dips
        rrca                            ; @31ED
        rrca                            ; @31EE
        rrca                            ; @31EF
        rrca                            ; @31F0
        and     #03                     ; @31F1  Mask extras
        cp      #03                     ; @31F3
        jr      nz,#31ff                ; @31F5  (8)
        ld      b,#2a                   ; @31F7
        call    #2c5e                   ; @31F9
        jp      #321c                   ; @31FC
        rlca                            ; @31FF
        ld      e,a                     ; @3200
        push    de                      ; @3201
        ld      b,#2b                   ; @3202
        call    #2c5e                   ; @3204
        ld      b,#2e                   ; @3207
        call    #2c5e                   ; @3209
        pop     de                      ; @320C
        ld      d,#00                   ; @320D
        ld      hl,#32f9                ; @320F
        add     hl,de                   ; @3212
        ld      a,(hl)                  ; @3213
        ld      (#422a),a               ; @3214
        inc     hl                      ; @3217
        ld      a,(hl)                  ; @3218
        ld      (#424a),a               ; @3219
        ld      a,(#5080)               ; @321C
        rrca                            ; @321F
        rrca                            ; @3220
        and     #03                     ; @3221
        add     a,#31                   ; @3223
        cp      #34                     ; @3225
        jr      nz,#322a                ; @3227  (1)
        inc     a                       ; @3229
        ld      (#420c),a               ; @322A
        ld      b,#29                   ; @322D
        call    #2c5e                   ; @322F
        ld      a,(#5040)               ; @3232
        rlca                            ; @3235
        and     #01                     ; @3236
        add     a,#2c                   ; @3238
        ld      b,a                     ; @323A
        call    #2c5e                   ; @323B
        ld      a,(#5040)               ; @323E
        and     #10                     ; @3241
        jp      z,#3188                 ; @3243
        xor     a                       ; @3246
        ld      (#5000),a               ; @3247
        di                              ; @324A
        ld      hl,#5007                ; @324B
        xor     a                       ; @324E
        ld      (hl),a                  ; @324F
        dec     l                       ; @3250
        jr      nz,#324f                ; @3251  (-4)
        ld      sp,#3ae2                ; @3253
        ld      b,#03                   ; @3256
        exx                             ; @3258
        pop     hl                      ; @3259
        pop     de                      ; @325A
        ld      (#50c0),a               ; @325B
        pop     bc                      ; @325E
        ld      a,#3c                   ; @325F
        ld      (hl),a                  ; @3261
        inc     hl                      ; @3262
        ld      (hl),d                  ; @3263
        inc     hl                      ; @3264
        djnz    #325f                   ; @3265  (-8)
        dec     sp                      ; @3267
        dec     sp                      ; @3268
        pop     bc                      ; @3269
        ld      (hl),c                  ; @326A
        inc     hl                      ; @326B
        ld      a,#3f                   ; @326C
        ld      (hl),a                  ; @326E
        inc     hl                      ; @326F
        djnz    #326a                   ; @3270  (-8)
        dec     sp                      ; @3272
        dec     sp                      ; @3273
        dec     e                       ; @3274
        jp      nz,#325b                ; @3275
        pop     af                      ; @3278
        exx                             ; @3279
        djnz    #3258                   ; @327A  (-36)
        ld      sp,#4fc0                ; @327C
        ld      b,#08                   ; @327F
        call    #32ed                   ; @3281
        djnz    #3281                   ; @3284  (-5)
        ld      (#50c0),a               ; @3286  Kick the dog
        ld      a,(#5040)               ; @3289
        and     #10                     ; @328C
        jr      z,#3286                 ; @328E  Wait until test switch is off

        ld      a,(#5040)               ; @3290  Check P1/P2 start
        and     #60                     ; @3293
        jp      nz,#234b                ; @3295
        ld      b,#08                   ; @3298
        call    #32ed                   ; @329A
        djnz    #329a                   ; @329D  (-5)
        ld      a,(#5040)               ; @329F
        and     #10                     ; @32A2
        jp      nz,#234b                ; @32A4
        ld      e,#01                   ; @32A7
        ld      b,#04                   ; @32A9
        ld      (#50c0),a               ; @32AB
        call    #32ed                   ; @32AE
        ld      a,(#5000)               ; @32B1
        and     e                       ; @32B4
        jr      nz,#32ab                ; @32B5  (-12)
        call    #32ed                   ; @32B7
        ld      (#50c0),a               ; @32BA
        ld      a,(#5000)               ; @32BD
        xor     #ff                     ; @32C0
        jr      nz,#32b7                ; @32C2  (-13)
        djnz    #32ab                   ; @32C4  (-27)
        rlc     e                       ; @32C6
        ld      a,e                     ; @32C8
        cp      #10                     ; @32C9
        jp      c,#32a9                 ; @32CB
        ld      hl,#4000                ; @32CE
        ld      b,#04                   ; @32D1
        ld      a,#40                   ; @32D3
        ld      (hl),a                  ; @32D5
        inc     l                       ; @32D6
        jr      nz,#32d5                ; @32D7  (-4)
        inc     h                       ; @32D9
        djnz    #32d3                   ; @32DA  (-9)
        call    #3af4                   ; @32DC
        ld      (#50c0),a               ; @32DF
        ld      a,(#5040)               ; @32E2
        and     #10                     ; @32E5
        jp      z,#32df                 ; @32E7
        jp      #234b                   ; @32EA
        ld      (#50c0),a               ; @32ED
        ld      hl,#2800                ; @32F0
        dec     hl                      ; @32F3
        ld      a,h                     ; @32F4
        or      l                       ; @32F5
        jr      nz,#32f3                ; @32F6  (-5)
        ret                             ; @32F8

        db      #30,#31,#35,#31,#30,#32,#00  ; @32F9
        db      #FF,#01,#00,#00,#01,#FF,#00,#00,#FF,#01,#00,#00,#01,#FF,#00,#55  ; @3300
        db      #2A,#55,#2A,#55,#55,#55,#55,#55,#2A,#55,#2A,#52,#4A,#A5,#94,#25  ; @3310
        db      #25,#25,#25,#22,#22,#22,#22,#01,#01,#01,#01,#58,#02,#08,#07,#60  ; @3320
        db      #09,#10,#0E,#68,#10,#70,#17,#14,#19,#52,#4A,#A5,#94,#AA,#2A,#55  ; @3330
        db      #55,#55,#2A,#55,#2A,#52,#4A,#A5,#94,#92,#24,#25,#49,#48,#24,#22  ; @3340
        db      #91,#01,#01,#01,#01,#00,#00,#00,#00,#00,#00,#00,#00,#00,#00,#00  ; @3350
        db      #00,#00,#00,#55,#2A,#55,#2A,#55,#55,#55,#55,#AA,#2A,#55,#55,#55  ; @3360
        db      #2A,#55,#2A,#52,#4A,#A5,#94,#48,#24,#22,#91,#21,#44,#44,#08,#58  ; @3370
        db      #02,#34,#08,#D8         ; @3380

        db      #09,#B4,#0F,#58,#11,#08,#16,#34,#17,#55,#55,#55  ; @3384
        db      #55,#D5,#6A,#D5,#6A,#AA,#6A,#55,#D5,#55,#55,#55,#55,#AA,#2A,#55  ; @3390
        db      #55,#92,#24,#92,#24,#22,#22,#22,#22,#A4,#01,#54,#06,#F8,#07,#A8  ; @33A0
        db      #0C,#D4,#0D,#84,#12,#B0,#13,#D5,#6A,#D5,#6A,#D6,#5A,#AD,#B5,#D6  ; @33B0
        db      #5A,#AD,#B5,#D5,#6A,#D5,#6A,#AA,#6A,#55,#D5,#92,#24,#25,#49,#48  ; @33C0
        db      #24,#22,#91,#A4,#01,#54,#06,#F8  ; @33D0

        db      #07,#A8,#0C,#D4,#0D,#FE,#FF,#FF  ; @33D8
        db      #FF,#6D,#6D,#6D,#6D,#6D,#6D,#6D,#6D,#B6,#6D,#6D,#DB,#6D,#6D,#6D  ; @33E0
        db      #6D,#D6,#5A,#AD,#B5,#25,#25,#25,#25,#92,#24,#92,#24,#2C,#01,#DC  ; @33F0
        db      #05,#08,#07,#B8,#0B,#E4,#0C,#FE,#FF,#FF,#FF,#D5,#6A,#D5,#6A,#D5  ; @3400
        db      #6A,#D5,#6A,#B6,#6D,#6D,#DB,#6D,#6D,#6D,#6D,#D6,#5A,#AD,#B5,#48  ; @3410
        db      #24,#22,#91,#92,#24,#92,#24,#2C,#01,#DC,#05,#08,#07,#B8,#0B,#E4  ; @3420
        db      #0C,#FE,#FF,#FF,#FF,#40,#FC,#D0,#D2,#D2,#D2,#D2,#D2,#D2,#D2,#D2  ; @3430
        db      #D4,#FC,#FC,#FC,#DA,#02,#DC,#FC,#FC,#FC,#D0,#D2,#D2,#D2,#D2,#D6  ; @3440
        db      #D8,#D2,#D2,#D2,#D2,#D4,#FC,#DA,#09,#DC,#FC,#FC,#FC,#DA,#02,#DC  ; @3450
        db      #FC,#FC,#FC,#DA,#05,#DE,#E4,#05,#DC,#FC,#DA,#02,#E6,#E8,#EA,#02  ; @3460
        db      #E6,#EA,#02,#DC,#FC,#FC,#FC,#DA,#02,#DC,#FC,#FC,#FC,#DA,#02,#E6  ; @3470
        db      #EA,#02,#E7,#EB,#02,#E6,#EA,#02,#DC,#FC,#DA,#02,#DE,#FC,#E4,#02  ; @3480
        db      #DE,#E4,#02,#DC,#FC,#FC,#FC,#DA,#02,#DC,#FC,#FC,#FC,#DA,#02,#DE  ; @3490
        db      #E4,#05,#DE,#E4,#02,#DC,#FC,#DA,#02,#DE,#FC,#E4,#02,#DE,#E4,#02  ; @34A0
        db      #DC,#FC,#FC,#FC,#DA,#02,#DC,#FC,#FC,#FC,#DA,#02,#DE,#F2,#E8,#E8  ; @34B0
        db      #EA,#02,#DE,#E4,#02,#DC,#FC,#DA,#02,#E7,#E9,#EB,#02,#E7,#EB,#02  ; @34C0
        db      #E7,#D2,#D2,#D2,#EB,#02,#E7,#D2,#D2,#D2,#EB,#02,#E7,#E9,#E9,#E9  ; @34D0
        db      #EB,#02,#DE,#E4,#02,#DC,#FC,#DA,#1B,#DE,#E4,#02,#DC,#FC,#DA,#02  ; @34E0
        db      #E6,#E8,#F8             ; @34F0

        db      #02,#F6,#E8,#E8         ; @34F3

        db      #E8                     ; @34F7

        db      #E8                     ; @34F8

        db      #E8                     ; @34F9

        db      #E8                     ; @34FA

        db      #F8                     ; @34FB

        db      #02,#F6,#E8,#E8         ; @34FC

        db      #E8                     ; @3500

        db      #EA,#02,#E6,#F8         ; @3501

        db      #02,#F6,#E8,#E8         ; @3505

        db      #F4,#E4,#02,#DC,#FC,#DA,#02  ; @3509
        db      #DE,#FC,#E4,#02,#F7,#E9,#E9,#F5,#F3,#E9,#E9,#F9,#02,#F7,#E9,#E9  ; @3510
        db      #E9,#EB,#02,#DE,#E4,#02,#F7,#E9,#E9,#F5,#E4,#02,#DC,#FC,#DA,#02  ; @3520
        db      #DE,#FC,#E4,#05,#DE,#E4,#0B,#DE,#E4,#05,#DE,#E4,#02,#DC,#FC,#DA  ; @3530
        db      #02,#DE,#FC,#E4,#02,#E6,#EA,#02,#DE,#E4,#02,#EC,#D3,#D3,#D3,#EE  ; @3540
        db      #02,#E6,#EA,#02,#DE,#E4,#02,#E6,#EA,#02,#DE,#E4,#02,#DC,#FC,#DA  ; @3550
        db      #02,#E7,#E9,#EB,#02,#DE,#E4,#02,#E7,#EB,#02,#DC,#FC,#FC,#FC,#DA  ; @3560
        db      #02,#DE,#E4,#02,#E7,#EB,#02,#DE,#E4,#02,#E7,#EB,#02,#DC,#FC,#DA  ; @3570
        db      #06,#DE,#E4,#05,#F0,#FC,#FC,#FC,#DA,#02,#DE,#E4,#05,#DE,#E4,#05  ; @3580
        db      #DC,#FC,#FA,#E8,#E8     ; @3590

        db      #E8                     ; @3595

        db      #EA,#02,#DE,#F2,#E8,#E8,#EA,#02,#CE,#FC  ; @3596
        db      #FC,#FC,#DA,#02,#DE,#F2,#E8,#E8,#EA,#02,#DE,#F2,#E8,#E8,#EA,#02  ; @35A0
        db      #DC,#00,#00,#00,#00,#62,#01,#02,#01,#01,#01,#01,#0C,#01,#01,#04  ; @35B0
        db      #01,#01,#01,#04,#04,#03,#0C,#03,#03,#03,#04,#04,#03,#0C,#03,#01  ; @35C0
        db      #01,#01,#03,#04,#04,#03,#0C,#06,#03,#04,#04,#03,#0C,#06,#03,#04  ; @35D0
        db      #01,#01,#01,#01,#01,#01,#01,#01,#01,#01,#01,#01,#01,#01,#01,#01  ; @35E0
        db      #01,#01,#01,#01,#01,#01,#01,#01,#01,#03,#04,#04,#0F,#03,#06,#04  ; @35F0
        db      #04,#0F,#03,#06,#04,#04,#01,#01,#01,#0C,#03,#01,#01,#01,#03,#04  ; @3600
        db      #04,#03,#0C,#03,#03,#03,#04,#04,#03,#0C,#03,#03,#03,#04,#01,#01  ; @3610
        db      #01,#01,#03,#0C,#01,#01,#01,#03,#01,#01,#01,#08,#18,#08,#18,#04  ; @3620
        db      #01,#01,#01,#01,#03,#0C,#01,#01,#01,#03,#01,#01,#01,#04,#04,#03  ; @3630
        db      #0C,#03,#03,#03,#04,#04,#03,#0C,#03,#03,#03,#04,#04,#01,#01,#01  ; @3640
        db      #0C,#03,#01,#01,#01,#03,#04,#04,#0F,#03,#06,#04,#04,#0F,#03,#06  ; @3650
        db      #04,#01,#01,#01,#01,#01,#01,#01,#01,#01,#01,#01,#01,#01,#01,#01  ; @3660
        db      #01,#01,#01,#01,#01,#01,#01,#01,#01,#01,#03,#04,#04,#03,#0C,#06  ; @3670
        db      #03,#04,#04,#03,#0C,#06,#03,#04,#04,#03,#0C,#03,#01,#01,#01,#03  ; @3680
        db      #04,#04,#03,#0C,#03,#03,#03,#04,#01,#02,#01,#01,#01,#01,#0C,#01  ; @3690
        db      #01,#04,#01,#01,#01     ; @36A0

;; Indirect Lookup table for 2c5e routine  (0x48 entries)

message_table:
        dw      #3713                   ; @36A5  0         HIGH SCORE
        dw      #3723                   ; @36A7  1	    CREDIT
        dw      #3732                   ; @36A9  2	    FREE PLAY
        dw      #3741                   ; @36AB  3         PLAYER ONE
        dw      #375A                   ; @36AD  4         PLAYER TWO
        dw      #376A                   ; @36AF  5         GAME  OVER
        dw      #377A                   ; @36B1  6         READY?
        dw      #3786                   ; @36B3  7	    PUSH START BUTTON
        dw      #379D                   ; @36B5  8         1 PLAYER ONLY
        dw      #37B1                   ; @36B7  9         1 OR 2 PLAYERS
        dw      #3D00                   ; @36B9  a  c837   BONUS PAC-MAN FOR   000 Pts
        dw      #3D21                   ; @36BB  b  e937   @ 1980 MIDWAY MFG.CO.
        dw      #37FD                   ; @36BD  c         CHARACTER / NICKNAME
        dw      #3D67                   ; @36BF  d  1738   "BLINKY"
        dw      #3DE3                   ; @36C1  e  2538   "BBBBBBBB"
        dw      #3D86                   ; @36C3  f  3238   "PINKY"
        dw      #3E02                   ; @36C5  10 3f38   "DDDDDDDD"
        dw      #384C                   ; @36C7  11        . 10 Pts
        dw      #385A                   ; @36C9  12        o 50 Pts
        dw      #3D3C                   ; @36CB  13 6838   @ 1980 MIDWAY MFG.CO.
        dw      #3D57                   ; @36CD  14 7538   -SHADOW
        dw      #3DD3                   ; @36CF  15 8638   "AAAAAAAA"
        dw      #3D76                   ; @36D1  16 9838   -SPEEDY
        dw      #3DF2                   ; @36D3  17 aa38   "CCCCCCCC"
        dw      #0001                   ; @36D5  18
        dw      #0002                   ; @36D7  19
        dw      #0003                   ; @36D9  1a
        dw      #38BC                   ; @36DB  1b ce38    100
        dw      #38C4                   ; @36DD  1c d838    300
        dw      #38CE                   ; @36DF  1d e238    500
        dw      #38D8                   ; @36E1  1e ec38    700
        dw      #38E2                   ; @36E3  1f f638    1000
        dw      #38EC                   ; @36E5  20 0039    2000
        dw      #38F6                   ; @36E7  21 0039    3000
        dw      #3900                   ; @36E9  22 0039    5000
        dw      #390A                   ; @36EB  23         MEMORY  OK
        dw      #391A                   ; @36ED  24         BAD    R M
        dw      #396F                   ; @36EF  25         FREE  PLAY
        dw      #392A                   ; @36F1  26         1 COIN  1 CREDIT
        dw      #3958                   ; @36F3  27         1 COIN  2 CREDITS
        dw      #3941                   ; @36F5  28         2 COINS 1 CREDIT
        dw      #3E4F                   ; @36F7  29 a339    PAC-MAN
        dw      #3986                   ; @36F9  2a	     BONUS  NONE
        dw      #3997                   ; @36FB  2b         BONUS
        dw      #39B0                   ; @36FD  2c         TABLE
        dw      #39BD                   ; @36FF  2d         UPRIGHT
        dw      #39CA                   ; @3701  2e	     000
        dw      #3DA5                   ; @3703  2f d339    "INKY"
        dw      #3E21                   ; @3705  30 e139    "FFFFFFFF"
        dw      #3DC4                   ; @3707  31 ee39    "CLYDE"
        dw      #3E40                   ; @3709  32 fc39    "HHHHHHHH"
        dw      #3D95                   ; @370B  33 093a    -BASHFUL
        dw      #3E11                   ; @370D  34 1a3a    "EEEEEEEE"
        dw      #3DB4                   ; @370F  35 2c3a    -POKEY
        dw      #3E30                   ; @3711  36 3d3a    "GGGGGGGG"

;; 36a5 Table Entry 0
        db      #D4,#83,#48,#49,#47,#48,#40,#53,#43,#4F,#52,#45,#2F  ; @3713
        db      #8F,#2F,#80             ; @3720

;; 36a5 Table Entry 1
        db      #3B,#80,#43,#52,#45,#44,#49,#54,#40,#40,#40,#2F,#8F  ; @3723
        db      #2F,#80                 ; @3730

;; 36a5 Table Entry 2
        db      #3B,#80,#46,#52,#45,#45,#40,#50,#4C,#41,#59,#2F,#8F,#2F  ; @3732
        db      #80                     ; @3740

;; 36a5 Table Entry 3
        db      #8C,#02,#50,#4C,#41,#59,#45,#52,#40,#4F,#4E,#45,#2F,#85,#2F  ; @3741
        db      #10,#10,#1A,#1A,#1A,#1A,#1A,#1A,#10,#10  ; @3750

;; 36a5 Table Entry 4
        db      #8C,#02,#50,#4C,#41,#59 ; @375A
        db      #45,#52,#40,#54,#57,#4F,#2F,#85,#2F,#80  ; @3760

;; 36a5 Table Entry 5
        db      #92,#02,#47,#41,#4D,#45 ; @376A
        db      #40,#40,#4F,#56,#45,#52,#2F,#81,#2F,#80  ; @3770

;; 36a5 Table Entry 6
        db      #52,#02,#52,#45,#41,#44 ; @377A
        db      #59,#5B,#2F,#89,#2F,#90 ; @3780

;; 36a5 Table Entry 7
        db      #EE,#02,#50,#55,#53,#48,#40,#53,#54,#41  ; @3786
        db      #52,#54,#40,#42,#55,#54,#54,#4F,#4E,#2F,#87,#2F,#80,#B2  ; @3790

;; 36a5 Table Entry 8
        db      #02,#31                 ; @379E
        db      #40,#50,#4C,#41,#59,#45,#52,#40,#4F,#4E,#4C,#59,#40,#2F,#85,#2F  ; @37A0
        db      #80                     ; @37B0

;; 36a5 Table Entry 9
        db      #B2,#02,#31,#40,#4F,#52,#40,#32,#40,#50,#4C,#41,#59,#45,#52  ; @37B1
        db      #53,#2F,#85,#00,#2F,#00,#80  ; @37C0

;; 36a5 Table Entry ??
        db      #00,#96,#03,#42,#4F,#4E,#55,#53,#40  ; @37C7
        db      #50,#55,#43,#4B,#4D,#41,#4E,#40,#46,#4F,#52,#40,#40,#40,#30,#30  ; @37D0
        db      #30,#40,#5D,#5E,#5F,#2F,#8E,#2F,#80,#BA  ; @37E0

        db      #02,#5C,#40,#28,#29,#2A ; @37EA
        db      #2B,#2C,#2D,#2E,#40,#31,#39,#38,#30,#2F,#83,#2F,#80  ; @37F0

;; 36a5 Table Entry c
        db      #C3,#02,#43             ; @37FD
        db      #48,#41,#52,#41,#43,#54,#45,#52,#40,#3A,#40,#4E,#49,#43,#4B,#4E  ; @3800
        db      #41,#4D,#45,#2F,#8F,#2F,#80  ; @3810

        db      #65,#01,#26,#41,#4B,#41,#42,#45,#49  ; @3817
        db      #26,#2F,#81,#2F,#80,#45,#01,#26,#4D,#41,#43,#4B,#59,#26,#2F,#81  ; @3820
        db      #2F,#80,#48,#01,#26,#50,#49,#4E,#4B,#59,#26,#2F,#83,#2F,#80,#48  ; @3830
        db      #01,#26,#4D,#49,#43,#4B,#59,#26,#2F,#83,#2F,#80  ; @3840

;; 36a5 Table Entry 11
        db      #76,#02,#10,#40         ; @384C
        db      #31,#30,#40,#5D,#5E,#5F,#2F,#9F,#2F,#80  ; @3850

;; 36a5 Table Entry 12
        db      #78,#02,#14,#40,#35,#30 ; @385A
        db      #40,#5D,#5E,#5F,#2F,#9F,#2F,#80  ; @3860

        db      #5D,#02,#28,#29,#2A,#2B,#2C,#2D  ; @3868
        db      #2E,#2F,#83,#2F,#80,#C5,#02,#40,#4F,#49,#4B,#41,#4B,#45,#3B,#3B  ; @3870
        db      #3B,#3B,#2F,#81,#2F,#80,#C5,#02,#40,#55,#52,#43,#48,#49,#4E,#3B  ; @3880
        db      #3B,#3B,#3B,#3B,#2F,#81,#2F,#80,#C8,#02,#40,#4D,#41,#43,#48,#49  ; @3890
        db      #42,#55,#53,#45,#3B,#3B,#2F,#83,#2F,#80,#C8,#02,#40,#52,#4F,#4D  ; @38A0
        db      #50,#3B,#3B,#3B,#3B,#3B,#3B,#3B,#2F,#83,#2F,#80  ; @38B0

;; 36a5 Table Entry 21
        db      #12,#02,#81,#85         ; @38BC
        db      #2F,#83,#2F,#90         ; @38C0

;; 36a5 Table Entry 22
        db      #32,#02,#40,#82,#85,#40,#2F,#83,#2F,#90  ; @38C4

;; 36a5 Table Entry 23
        db      #32,#02                 ; @38CE
        db      #40,#83,#85,#40,#2F,#83,#2F,#90  ; @38D0

;; 36a5 Table Entry 24
        db      #32,#02,#40,#84,#85,#40,#2F,#83  ; @38D8
        db      #2F,#90                 ; @38E0

        db      #32,#02,#40,#86,#8D,#8E,#2F,#83,#2F,#90,#32,#02,#87,#88  ; @38E2
        db      #8D,#8E,#2F,#83,#2F,#90,#32,#02,#89,#8A,#8D,#8E,#2F,#83,#2F,#90  ; @38F0
        db      #32,#02,#8B,#8C,#8D,#8E,#2F,#83,#2F,#90  ; @3900

;; 36a5 Table Entry 23
        db      #04,#03,#4D,#45,#4D,#4F ; @390A
        db      #52,#59,#40,#40,#4F,#4B,#2F,#8F,#2F,#80  ; @3910

;; 36a5 Table Entry 24
        db      #04,#03,#42,#41,#44,#40 ; @391A
        db      #40,#40,#40,#52,#40,#4D,#2F,#8F,#2F,#80  ; @3920

;; 36a5 Table Entry 26
        db      #08,#03,#31,#40,#43,#4F ; @392A
        db      #49,#4E,#40,#40,#31,#40,#43,#52,#45,#44,#49,#54,#40,#2F,#8F,#2F  ; @3930
        db      #80                     ; @3940

;; 36a5 Table Entry 28
        db      #08,#03,#32,#40,#43,#4F,#49,#4E,#53,#40,#31,#40,#43,#52,#45  ; @3941
        db      #44,#49,#54,#40,#2F,#8F,#2F,#80  ; @3950

;; 36a5 Table Entry 27
        db      #08,#03,#31,#40,#43,#4F,#49,#4E  ; @3958
        db      #40,#40,#32,#40,#43,#52,#45,#44,#49,#54,#53,#2F,#8F,#2F,#80  ; @3960

;; 36a5 Table Entry 25
        db      #08                     ; @396F
        db      #03,#46,#52,#45,#45,#40,#40,#50,#4C,#41,#59,#40,#40,#40,#40,#40  ; @3970
        db      #40,#40,#2F,#8F,#2F,#80 ; @3980

;; 36a5 Table Entry 2a
        db      #0A,#03,#42,#4F,#4E,#55,#53,#40,#40,#4E  ; @3986
        db      #4F,#4E,#45,#2F,#8F,#2F,#80  ; @3990

;; 36a5 Table Entry 2b
        db      #0A,#03,#42,#4F,#4E,#55,#53,#40,#2F  ; @3997
        db      #8F,#2F,#80             ; @39A0

        db      #0C,#03,#50,#55,#43,#4B,#4D,#41,#4E,#2F,#8F,#2F,#80  ; @39A3

;; 36a5 Table Entry 2c
        db      #0E,#03,#54,#41,#42,#4C,#45,#40,#40,#2F,#8F,#2F,#80  ; @39B0

;; 36a5 Table Entry 2d
        db      #0E,#03,#55             ; @39BD
        db      #50,#52,#49,#47,#48,#54,#2F,#8F,#2F,#80  ; @39C0

;; 36a5 Table Entry 2e
        db      #0A,#02,#30,#30,#30,#2F ; @39CA
        db      #8F,#2F,#80             ; @39D0

;; 36a5 Table Entry
        db      #6B,#01,#26,#41,#4F,#53,#55,#4B,#45,#26,#2F,#85,#2F  ; @39D3
        db      #80,#4B,#01,#26,#4D,#55,#43,#4B,#59,#26,#2F,#85,#2F,#80,#6E,#01  ; @39E0
        db      #26,#47,#55,#5A,#55,#54,#41,#26,#2F,#87,#2F,#80,#4E,#01,#26,#4D  ; @39F0
        db      #4F,#43,#4B,#59,#26,#2F,#87,#2F,#80,#CB,#02,#40,#4B,#49,#4D,#41  ; @3A00
        db      #47,#55,#52,#45,#3B,#3B,#2F,#85,#2F,#80,#CB,#02,#40,#53,#54,#59  ; @3A10
        db      #4C,#49,#53,#54,#3B,#3B,#3B,#3B,#2F,#85,#2F,#80,#CE,#02,#40,#4F  ; @3A20
        db      #54,#4F,#42,#4F,#4B,#45,#3B,#3B,#3B,#2F,#87,#2F,#80,#CE,#02,#40  ; @3A30
        db      #43,#52,#59,#42,#41,#42,#59,#3B,#3B,#3B,#3B,#2F,#87,#2F,#80,#01  ; @3A40
        db      #01,#03,#01,#01,#01,#03,#02,#02,#02,#01,#01,#01,#01,#02,#04,#04  ; @3A50
        db      #04,#06,#02,#02,#02,#02,#04,#02,#04,#04,#04,#06,#02,#02,#02,#02  ; @3A60
        db      #01,#01,#01,#01,#02,#04,#04,#04,#06,#02,#02,#02,#02,#06,#04,#05  ; @3A70
        db      #01,#01,#03,#01,#01,#01,#04,#01,#01,#01,#03,#01,#01,#04,#01,#01  ; @3A80
        db      #01,#6C,#05,#01,#01,#01,#18,#04,#04,#18,#05,#01,#01,#01,#17,#02  ; @3A90
        db      #03,#04,#16,#04,#03,#01,#01,#01,#76,#01,#01,#01,#01,#03,#01,#01  ; @3AA0
        db      #01,#02,#04,#02,#04,#0E,#02,#04,#02,#04,#02,#04,#0B,#01,#01,#01  ; @3AB0
        db      #02,#04,#02,#01,#01,#01,#01,#02,#02,#02,#0E,#02,#04,#02,#04,#02  ; @3AC0
        db      #01,#02,#01,#0A,#01,#01,#01,#01,#03,#01,#01,#01,#03,#01,#01,#03  ; @3AD0
        db      #04,#00,#02,#40,#01,#3E,#3D,#10,#40,#40,#0E,#3D,#3E,#10,#C2,#43  ; @3AE0
        db      #01,#3E,#3D,#10         ; @3AF0

draw_test_pattern:
        ld      hl,#40a2                ; @3AF4
        ld      de,#3a4f                ; @3AF7
        ld      (hl),#14                ; @3AFA
        ld      a,(de)                  ; @3AFC
        and     a                       ; @3AFD
        ret     z                       ; @3AFE

        inc     de                      ; @3AFF
        add     a,l                     ; @3B00
        ld      l,a                     ; @3B01
        jp      nc,#3afa                ; @3B02
        inc     h                       ; @3B05
        jr      #3afa                   ; @3B06  (-14)
        db      #90,#14,#94,#0F,#98,#15,#98,#15  ; @3B08
        db      #A0,#14,#A0,#14,#A4,#17,#A4,#17,#A8,#09,#A8,#09,#9C,#16,#9C,#16  ; @3B10
        db      #AC,#16,#AC,#16,#AC,#16,#AC,#16,#AC,#16,#AC,#16,#AC,#16,#AC,#16  ; @3B20
        db      #73,#20,#00,#0C,#00,#0A,#1F,#00,#72,#20,#FB,#87,#00,#02,#0F,#00  ; @3B30
        db      #36,#20,#04,#8C,#00,#00,#06,#00,#36,#28,#05,#8B,#00,#00,#06,#00  ; @3B40
        db      #36,#30,#06,#8A,#00,#00,#06,#00,#36,#3C,#07,#89,#00,#00,#06,#00  ; @3B50
        db      #36,#48,#08,#88,#00,#00,#06,#00,#24,#00,#06,#08,#00,#00,#0A,#00  ; @3B60
        db      #40,#70,#FA,#10,#00,#00,#0A,#00,#70,#04,#00,#00,#00,#00,#08,#00  ; @3B70
        db      #42,#18,#FD,#06,#00,#01,#0C,#00,#42,#04,#03,#06,#00,#01,#0C,#00  ; @3B80
        db      #56,#0C,#FF,#8C,#00,#02,#0F,#00,#05,#00,#02,#20,#00,#01,#0C,#00  ; @3B90
        db      #41,#20,#FF,#86,#FE,#1C,#0F,#FF,#70,#00,#01,#0C,#00,#01,#08,#00  ; @3BA0
        db      #01,#02,#04,#08,#10,#20,#40,#80,#00,#57,#5C,#61,#67,#6D,#74,#7B  ; @3BB0
        db      #82,#8A,#92,#9A,#A3,#AD,#B8,#C3  ; @3BC0

; Sound sequence data from the supplied pacman.6j, offsets $BC8-$CFF.
        db      #D4,#3B,#F3,#3B,#58,#3C,#95,#3C  ; @3BC8
        db      #DE,#3C,#DF,#3C,#F1,#02,#F2,#03,#F3,#0F,#F4,#01,#82,#70,#69,#82  ; @3BD0
        db      #70,#69,#83,#70,#6A,#83,#70,#6A,#82,#70,#69,#82,#70,#69,#89,#8B  ; @3BE0
        db      #8D,#8E,#FF,#F1,#02,#F2,#03,#F3,#0F,#F4,#01,#67,#50,#30,#47,#30  ; @3BF0
        db      #67,#50,#30,#47,#30,#67,#50,#30,#47,#30,#4B,#10,#4C,#10,#4D,#10  ; @3C00
        db      #4E,#10,#67,#50,#30,#47,#30,#67,#50,#30,#47,#30,#67,#50,#30,#47  ; @3C10
        db      #30,#4B,#10,#4C,#10,#4D,#10,#4E,#10,#67,#50,#30,#47,#30,#67,#50  ; @3C20
        db      #30,#47,#30,#67,#50,#30,#47,#30,#4B,#10,#4C,#10,#4D,#10,#4E,#10  ; @3C30
        db      #77,#20,#4E,#10,#4D,#10,#4C,#10,#4A,#10,#47,#10,#46,#10,#65,#30  ; @3C40
        db      #66,#30,#67,#40,#70,#F0 ; @3C50

        db      #FB,#3B,#F1,#00,#F2,#02,#F3,#0F,#F4,#00  ; @3C56
        db      #42,#50,#4E,#50,#49,#50,#46,#50,#4E,#49,#70,#66,#70,#43,#50,#4F  ; @3C60
        db      #50,#4A,#50,#47,#50,#4F,#4A,#70,#67,#70,#42,#50,#4E,#50,#49,#50  ; @3C70
        db      #46,#50,#4E,#49,#70,#66,#70,#45,#46,#47,#50,#47,#48,#49,#50,#49  ; @3C80
        db      #4A,#4B,#50,#6E,#FF,#F1,#01,#F2,#01,#F3,#0F,#F4,#00,#26,#67,#26  ; @3C90
        db      #67,#26,#67,#23,#44,#42,#47,#30,#67,#2A,#8B,#70,#26,#67,#26,#67  ; @3CA0
        db      #26,#67,#23,#44,#42,#47,#30,#67,#23,#84,#70,#26,#67,#26,#67,#26  ; @3CB0
        db      #67,#23,#44,#42,#47,#30,#67,#29,#6A,#2B,#6C,#30,#2C,#6D,#40,#2B  ; @3CC0
        db      #6C,#29,#6A,#67,#20,#29,#6A,#40,#26,#87,#70,#F0  ; @3CD0

        db      #9D,#3C,#00,#00         ; @3CDC
        defs    32,0                    ; @3CE0

;; 36a5 Table Entry a

; Additional text records
        db      #96,#03,#42,#4F,#4E,#55,#53,#40,#50,#41,#43,#3B,#4D,#41,#4E,#40  ; @3D00
        db      #46,#4F,#52,#40,#40,#40,#30,#30,#30,#40,#5D,#5E,#5F,#2F,#8E,#2F  ; @3D10
        db      #80                     ; @3D20

;; 36a5 Table Entry b
        db      #3A,#03,#5C,#40,#31,#39,#38,#30,#40,#4D,#49,#44,#57,#41,#59  ; @3D21
        db      #40,#4D,#46,#47,#25,#43,#4F,#25,#2F,#83,#2F,#80  ; @3D30

;; 36a5 Table Entry 13
        db      #3D,#03,#5C,#40         ; @3D3C
        db      #31,#39,#38,#30,#40,#4D,#49,#44,#57,#41,#59,#40,#4D,#46,#47,#25  ; @3D40
        db      #43,#4F,#25,#2F,#83,#2F,#80  ; @3D50

;; 36a5 Table Entry 14
        db      #C5,#02,#3B,#53,#48,#41,#44,#4F,#57  ; @3D57
        db      #40,#40,#40,#2F,#81,#2F,#80  ; @3D60

;; 36a5 Table Entry d
        db      #65,#01,#26,#42,#4C,#49,#4E,#4B,#59  ; @3D67
        db      #26,#40,#2F,#81,#2F,#80 ; @3D70

;; 36a5 Table Entry 16
        db      #C8,#02,#3B,#53,#50,#45,#45,#44,#59,#40  ; @3D76
        db      #40,#40,#2F,#83,#2F,#80 ; @3D80

;; 36a5 Table Entry f
        db      #68,#01,#26,#50,#49,#4E,#4B,#59,#26,#40  ; @3D86
        db      #40,#2F,#83,#2F,#80     ; @3D90

;; 36a5 Table Entry 33
        db      #CB,#02,#3B,#42,#41,#53,#48,#46,#55,#4C,#40  ; @3D95
        db      #40,#2F,#85,#2F,#80     ; @3DA0

;; 36a5 Table Entry 2f
        db      #6B,#01,#26,#49,#4E,#4B,#59,#26,#40,#40,#40  ; @3DA5
        db      #2F,#85,#2F,#80         ; @3DB0

;; 36a5 Table Entry 35
        db      #CE,#02,#3B,#50,#4F,#4B,#45,#59,#40,#40,#40,#40  ; @3DB4
        db      #2F,#87,#2F,#80         ; @3DC0

;; 36a5 Table Entry 31
        db      #6E,#01,#26,#43,#4C,#59,#44,#45,#26,#40,#40,#2F  ; @3DC4
        db      #87,#2F,#80             ; @3DD0

;; 36a5 Table Entry 15
        db      #C5,#02,#3B,#41,#41,#41,#41,#41,#41,#41,#41,#3B,#2F  ; @3DD3
        db      #81,#2F,#80             ; @3DE0

;; 36a5 Table Entry e
        db      #65,#01,#26,#42,#42,#42,#42,#42,#42,#42,#26,#2F,#81  ; @3DE3
        db      #2F,#80                 ; @3DF0

;; 36a5 Table Entry 17
        db      #C8,#02,#3B,#43,#43,#43,#43,#43,#43,#43,#43,#3B,#2F,#83  ; @3DF2
        db      #2F,#80                 ; @3E00

;; 36a5 Table Entry 10
        db      #68,#01,#26,#44,#44,#44,#44,#44,#44,#44,#26,#2F,#83,#2F  ; @3E02
        db      #80                     ; @3E10

;; 36a5 Table Entry 34
        db      #CB,#02,#3B,#45,#45,#45,#45,#45,#45,#45,#45,#3B,#2F,#85,#2F  ; @3E11
        db      #80                     ; @3E20

;; 36a5 Table Entry 30
        db      #6B,#01,#26,#46,#46,#46,#46,#46,#46,#46,#26,#2F,#85,#2F,#80  ; @3E21

;; 36a5 Table Entry 36
        db      #CE,#02,#3B,#47,#47,#47,#47,#47,#47,#47,#47,#3B,#2F,#87,#2F,#80  ; @3E30

;; 36a5 Table Entry 32
        db      #6E,#01,#26,#48,#48,#48,#48,#48,#48,#48,#26,#2F,#87,#2F,#80  ; @3E40

;; 36a5 Table Entry 29
        db      #0C                     ; @3E4F
        db      #03,#50,#41,#43,#3B,#4D,#41,#4E,#2F,#8F,#2F,#80  ; @3E50

        defs    414,0                   ; @3E5C

vectors:
        dw      #3000                   ; @3FFA  Interrupt Vector 3000
        dw      #008D                   ; @3FFC  Interrupt Vector 008d

        db      #75                     ; @3FFE  Checksum data
        db      #73                     ; @3FFF
        assert  $ == #4000
