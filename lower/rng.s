* rom_random ($2A23): rng_rom_ptr = (ptr * 5 + 1) & $1FFF, then the ROM
* byte there. Reads/writes rng_rom_ptr/hi. -> A.
rom_random
	rep	#$20
	lda	rng_rom_ptr
	sta	T0
	asl
	asl
	clc
	adc	T0
	inc
	and	#$1FFF
	sta	rng_rom_ptr
	tax
	sep	#$20
	lda	|$0000,x
	rts
