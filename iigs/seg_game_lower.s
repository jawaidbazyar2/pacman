* The Game segment is bank aligned. Data is at arcade offsets and
* the separate code image is assembled for $A000 in the same bank.
	rel
	ent	GAME
GAME
	putbin	pacman.bin
	ds	$A000-*
	putbin	lower_a000.bin
	ds	$10000-*
