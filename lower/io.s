* Input reads consume one switch sample. Reading the interrupt-enable
* latch through its host mirror leaves the input sequence untouched.
* All four return the byte in A with N and Z set and X and Y preserved.

read_in0
	lda	IN0
	rts

read_in1
	lda	IN1
	rts

read_dsw1
	lda	DSW1
	rts

* latch[0], the interrupt enable.
read_latch0
	lda	HB_LATCH
	rts

* The IIgs I/O implementation reports playfield writes to its renderer.
* The CPU harness already observes the entire bus.
VIDFULL	MAC
	mx	%10
	<<<
VIDMAZE	MAC
	mx	%10
	<<<
VIDCELL	MAC
	mx	%10
	<<<
VIDOFF	MAC
	mx	%10
	<<<
VIDROW	MAC
	mx	%10
	<<<
