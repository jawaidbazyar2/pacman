* game.h. These compile to loads/stores and decimal ADC at fixed addresses
* in the game. Export their general forms for individual mixed replay.
rom8
	rep	#$20
	txa
	and	#$3FFF
	tax
	sep	#$20
	lda	|$0000,x
	rts

rom16
	jsr	rom8
	sta	T0
	inx
	jsr	rom8
	sta	T1
	ldx	T0
	rts

* X=destination, A=value, Y=count. Use indirect stores to avoid
* acknowledges on the cabinet's overlapping read and write ports.
fill_bytes
	cpy	#0
	beq	:done
	cpx	#$5000
	bcc	:ram
	jmp	iofill
:ram	jmp	fillb
:done	rts

* A and X are two packed BCD bytes, Y supplies carry-in.
* Return A and the new carry in X. Always leave binary arithmetic selected.
bcd_add
	stx	T0
	cpy	#1
	sed
	adc	T0
	cld
	ldx	#0
	bcc	:done
	inx
:done	rts
