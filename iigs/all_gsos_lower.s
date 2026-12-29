*
* GS/OS lowered game: relocatable code segment (segment 1). The game
* bank, the BCK strip, the art and the renderer's work RAM are data
* segments (see link_gsos_lower.s).
*
	rel
	xc
	xc
	mx	%00

	ext	BCK_PIXELS,GAME
	ext	AST_TILES

	put	mem_gsos.s
	put	config.s
	put	equates.s
	put	entry_ids.s
	put	gsos_entry.s
	put	lower_host.s
	put	joystick.s
	put	tiles.s
	put	cell_offsets.s
	put	sprites.s
	put	lower_sound.s
	put	shr_body.s
	put	title.s
	put	render_body.s
	put	actor_publish.s
	put	compiled_sprites.s
	mx	%00
	put	hud_body.s
	put	palette_data.s
	put	wave_data.s
	end
