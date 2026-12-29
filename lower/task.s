* Foreground task ring, $4CC0..$4CFF. X is a 16-bit bus address.

* X=cursor -> X=slot (or NULL), Y=next cursor. Invalid pointers never
* touch the cabinet bus.
next_slot
	cpx	#MAIN_TASK_LIST
	bcc	:bad
	cpx	#MAIN_TASK_LIST+64
	bcs	:bad
	txa
	and	#1
	bne	:bad
	txy
	iny
	iny
	cpy	#MAIN_TASK_LIST+64
	bcc	:done
	ldy	#MAIN_TASK_LIST
:done	rts
:bad	lda	#FAIL_BAD_POINTER
	wdm	#$02
	txy
	ldx	#0
	rts

* $0042. A=id, X=parameter.
queue_task
	sta	T0
	txa
	sta	T1
	ldx	task_tail
	jsr	next_slot
	cpx	#0
	beq	:done
	rep	#$20
	lda	T0
	sta	|$0000,x
	sep	#$20
	sty	task_tail
:done	rts

* $238D. Return A=1 and X=id | param<<8. The high bit of a task id
* indicates an unused slot. Only a successful pop advances the head.
take_task
	ldx	task_head
	jsr	next_slot
	cpx	#0
	beq	:empty
	lda	|$0000,x
	bmi	:empty
	rep	#$20
	lda	|$0000,x
	sta	T0
	lda	#$FFFF
	sta	|$0000,x
	sep	#$20
	sty	task_head
	ldx	T0
	lda	#1
	rts
:empty	lda	#0
	rts
