* The arcade bonus item stays below the ghost house until it is eaten
* or the timer expires. Its score remains valid until expiry.
FRUIT_TABLE	equ	$0EFD

release_fruit
	lda	pac_death_anim
	ora	fruit_points
	bne	:done
	lda	dots_eaten
	cmp	#70
	bne	:second
	lda	fruit1_released
	bne	:done
	inc	fruit1_released
	bra	:show
:second	cmp	#170
	bne	:done
	lda	fruit2_released
	bne	:done
	inc	fruit2_released
:show	lda	level_number
	cmp	#20
	bcc	:level
	lda	#20
:level	jsr	mul3
	rep	#$20
	and	#$00FF
	tax
	lda	#$8094
	sta	fruit_pos
	lda	|FRUIT_TABLE,x
	sta	sprite+12
	sep	#$20
	lda	|FRUIT_TABLE+2,x
	sta	fruit_points
	lda	#$8A
	ldx	#4
	ldy	#0
	jmp	queue_timed
:done	rts

clear_fruit
	stz	fruit_points
clear_fruit_pos
	stz	fruit_pos
	stz	fruit_pos_x
	rts

erase_fruit_score
	QT	TASK_TEXT;$9B
	lda	game_mode
	cmp	#1
	beq	:done
	QT	TASK_TEXT;$A2
:done	rts
