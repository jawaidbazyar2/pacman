# Pac-Man on the Apple IIgs

From the project root, run the following to build the GS/OS disk and boot
it on a ROM 01 IIgs in GSSquared.

```sh
make -j4 iigs
make iigs-run
```

The bootable 800 KB image is **`build/iigs/PacMan.2mg`**. It contains
`PACMAN.SYS16` (type $B3, auxiliary type $0000). A standalone copy is in
`build/iigs/gsos/`. Each disk build starts from a copy of
`assets/template.2mg`. The template and mounted disks are left alone.

On startup, the title card shows the controls for ten seconds. Press
any key to dismiss it early. The game consumes that press, including
auto-repeat. Release the key before using it for a game action.

| Key | Action |
| --- | --- |
| **5** or **C** | Insert one credit |
| **1** | Start one player |
| **2** | Start two players after inserting two credits |
| Arrows, **WASD** or keypad **8 / 4 / 6 / 2** | Steer in keyboard mode (default) |
| **Control-J** | Steer with the analog joystick on paddles 0 and 1 |
| **Control-K** | Return to keyboard steering |
| **Esc** | Pause with sound muted and PAUSED below CREDIT, or resume |
| **Control-S** | Use the rack test switch to clear the board |
| **Open Apple-Q** | Stop the voices, restore interrupt, video and speed settings, and quit to GS/OS |

Use the number row for credits and starts. Both players share the upright
display and controls. The active player's label blinks. A direction tapped
during a dot pause stays latched until the next steering read.

## Joystick timing

Select an Apple analog joystick in GSSquared. Only steering changes
with **Control-J**. Credits, start, pause, rack test and quit stay on
the keyboard. The IIgs gives Control-J and Control-K the same character
codes as Down and Up. The host checks the Control modifier before
clearing the key strobe and suppresses the held command.

[joystick.s](joystick.s) uses three SHR scan-line interrupts per refresh.
The two thresholds are 20% and 80% of a 2.8 ms timer, rounded to the
nearest NTSC line. Both readings finish before VBL at line 192.

| Line | Time from strobe | Action |
| --- | --- | --- |
| 151 | 0 | Start both timers with one read of `$C070` |
| 160 | 9 lines, about 0.57 ms | A clear bit 7 on `$C064` or `$C065` means left or up |
| 186 | 35 lines, about 2.23 ms | A set bit 7 means right or down |

An axis that expires between reads is centered. The handler publishes
both axes together. The game applies its usual horizontal priority to
diagonals. Changing modes clears the previous turn latch. Keyboard mode
leaves all three scan-line requests off.

The host masks interrupts while saving and replacing the four-byte
interrupt manager jump at `$E1/0010`. It masks Mega II, ADB, VGC and
DOC interrupts and only enables scan-line interrupts for joystick input.
It leaves slot devices and the serial controller's write-only master
enable alone. The handler passes unexpected device IRQs and native BRK
to the saved jump. On exit the host restores the jump, interrupt
enables, oscillator controls and both the shadow and VGC scan-line
control bytes before restoring the caller's processor status.

## Build inputs

The [IIgs makefile](Makefile) uses the [65816 tool settings](../lower/README.md#build-inputs)
and Python 3. Building the title card requires a C++17 compiler and the
`dwebp` utility from libwebp. The disk build also needs CiderPress II's
`cp2`. All tool paths are overridable on the make command line.

| Variable | Default |
| --- | --- |
| `DWEBP` | `dwebp` on PATH |
| `CP2` | `~/src/cp2_1.0.5_osx-x64_sc/cp2` |
| `GSSQUARED` | `~/src/gssquared/build/GSSquared` |
| `GS2_PY` | `~/src/gssquared/clients/python/src` |

`make iigs-lower-gsos` builds just the disk and application.
`make iigs-lower` builds the fixed-address images for testing.
`make iigs-lower-demo` loads those images into a new GSSquared instance
without a disk. Press Return in the terminal to close the direct demo.
For ordinary play use `make iigs-run`.

## Timing and the 5.25-inch drive

The direct loader can interrupt the boot ROM while it is polling the 5.25-inch
drive. In that state the IWM motor was on and `$C036` read `$04`. The CPU
was at 1 MHz. The slot 6 motor latch can also hold the CPU at slow speed
when the fast bit is set. The direct startup now reads `$E0C0E8` once to
release that latch. The GS/OS startup leaves the disk controller to GS/OS.

[InitSHR](shr_body.s) saves the original settings, sets bit 7 of `$C036`
for fast CPU operation and clears only bit 4 of `$C02B` for NTSC. This
preserves the character set and the slot speed controls. The game synchronizes
to the leading edge of vertical blank via `$E1C019`. Open Apple-Q restores
the saved speed, language and refresh selection, shadow register, video
mode and border color.

```sh
make iigs-timing IIGS_PROFILE_ARGS="--two --frames 600 --samples 32"
make iigs-profile
make iigs-run GSOS_PROD=0
make iigs-handoff
```

`iigs-timing` boots the production disk, starts a game and counts emulated
master ticks between `FrameDone` breakpoints. Each NTSC refresh is
262 × 912 = 238,944 ticks, about 59.93 Hz. The separate wall-clock rate
includes debugger overhead. A watchpoint catches any read or write of the
motor-on switch `$C0E9`. The test also checks the IWM motor status.

`iigs-profile` builds and measures a second disk under
`build/iigs/profile/`. The colored border marks the phases of a frame.
The profiler measures the time between writes to `$C034` for one complete
loop and saves `phases.tsv`. Black shows the time available before VBL.

| Border | Work |
| --- | --- |
| Orange ($9) | 65816 game tick |
| Gray ($5), blue ($6), pink ($B), yellow ($D) | Find tile changes, publish sprite positions, update the HUD, sort actors |
| Black ($0) | Wait for VBL |
| Purple ($3), aqua ($E), green ($C) | Restore old sprite backgrounds, apply changed tiles, draw new sprites |
| Light blue ($7), deep red ($1) | Remember positions, update sound and scan keys |

Both timing commands use the GSSquared video scanner breakpoint at line
191, slot 63 by default. The crossing instruction and nearest Merlin label
are recorded in `raster.tsv` and the frame counts and rates in `timing.tsv`.
The reported stop can be a few slots later.
Use `IIGS_PROFILE_ARGS="--line 128 --slot 0 --samples 60"` to sample elsewhere,
or `--platform 6` for ROM 03. The output directory also contains
`display.png` with the emulator border, and raw SHR captures
`profile-start.png` and `profile-end.png`.

### Measured behavior

[The handoff test](../tests/iigs/handoff.py) runs a diskless ROM 01 machine.
If the firmware left the motor on, the debugger first steps past the
single motor-off read, then reloads the unmodified program and lets it run
normally. Both trials set `SPEED=$84` and `LANGSEL=$08` and compare the same
portion of the `play1` recording. Results go to `build/iigs/handoff.tsv`
and `handoff-*-raster.tsv`.

| ROM handoff | Game ticks | NTSC refreshes | Game frames/s | Samples in WaitVBL |
| --- | ---: | ---: | ---: | ---: |
| Motor left on | 180 | 360 | 29.964 | 16 / 32 |
| Normal startup, motor released | 180 | 180 | 59.927 | 32 / 32 |

With the latch held, half the pre-VBL samples were still in the game,
most often in ghost movement. The test isolates the latch on the current
renderer. It does not reproduce the exact rate of the earlier build.

The production GS/OS disk ran 600 ticks in 600 refreshes on ROM 01 in
two-player mode and 540 in 540 on ROM 03 in one-player mode. All 56
pre-VBL samples landed in `WaitVBL`. No motor-on accesses were observed.
One instrumented play frame spent 23.4% of the refresh in the game tick,
11.4% erasing sprites, 9.4% drawing them, and 42.2% waiting for VBL.
Costs vary with the number of actors, scoring and tile updates.

## Replay checks

```sh
make -j4 iigs-check
make -j4 iigs-irq-check
make -j4 iigs-long
make iigs-title
make iigs-controls
make iigs-joystick
make iigs-joystick IIGS_JOYSTICK_ARGS="--rom03 --seed-irqs"
make lower-iigs-check LOWER_IIGS_FRAMES=600
```

* `iigs-check` runs the fixed-address host and game on GSSquared's 65816
  CPU with a [small test MMU](../tests/iigs/mmu.cpp). Every tick starts
  from the preceding tick's result. Only the recorded switch reads and DIP
  setting are supplied. It checks the input cursor, arcade work RAM and
  devices, tile and sprite state, all 320 × 200 SHR pixels, palette,
  Ensoniq waveform RAM and oscillator settings. The [reference renderer](../tests/iigs/video.py)
  draws directly from the recorded state and pen sheets. Each
  `build/iigs/SESSION-cycles.tsv` lists the board, game mode, level state,
  changed tile count and CPU cycles per tick. These counts exclude device
  waits and VBL polling. Frame 0 includes startup.
* `iigs-irq-check` runs the same recorded inputs and comparisons while
  injecting native scan-line IRQs at varying instruction boundaries.
  It checks every CPU register after each return. These interruptions
  deliberately reach code that normally finishes before the strobe.
  Use `iigs-joystick` below to measure the actual raster timing.
* `iigs-long` repeats the comparison through 256 board changes including
  the split screen and wrap to board 1. The temporary recordings are removed
  when the test exits.
* `iigs-title` compares the title in both SHR banks to the generated page,
  measures its duration on disk boot and checks dismissal with held Esc
  and 5 in the direct build. It saves the native screen as
  `build/iigs/title.png` and the full emulator output as `title-display.png`.
* `iigs-controls` boots the disk and exercises two-player start, pause,
  audio, arrows, WASD, keypad 2, the C coin key, the rack switch and
  the GS/OS quit path.
* `iigs-joystick` boots a disposable disk copy offscreen. It measures
  each timer read in GSSquared, substitutes just the returned timer bit
  to exercise all nine stick positions, tests both shortcuts and arrows,
  times 600 active ticks and checks interrupt restoration on quit.
  The second command runs on ROM 03 with all three system interrupt
  masks enabled and a silent DOC timer on oscillator 31 at entry.
* `lower-iigs-check` uses the full emulator and checks board and Ensoniq
  state at every debugger stop. Set `LOWER_IIGS_FRAMES=0` for all frames.
  Use `LOWER_IIGS_SESSIONS=build/idiom/reference/play1` to select one
  session. Per-frame stops are slow and VBL waits are skipped in this test.

To time an entire saved game with VBL waits enabled, first run
`make iigs-check` to prepare the references. Then run one session at a time.

```sh
make iigs-timing IIGS_PROFILE_ARGS="--direct --session build/idiom/reference/human-20261227-211636 --active"
make iigs-timing IIGS_PROFILE_ARGS="--direct --session build/idiom/reference/human-20261227-212500 --active"
```

The timing file for each session records the intervals between the first
and last frame of every continuous run where `game_mode` and `level_state`
are both 3. The debugger checks the switch cursor, board and DOC at the
boundaries. Full-screen redraws at board changes can span several refreshes.
Those transitions, intermissions and the title screen are outside the
active-play measurement.

| Recording | Timed intervals | Missed refreshes | Median CPU cycles | Peak CPU cycles (frame) |
| --- | ---: | ---: | ---: | ---: |
| `human-20261227-211636` | 17,926 | 0 | 25,069 | 37,864 (15,124) |
| `human-20261227-212500` | 14,938 | 0 | 24,840 | 37,647 (13,490) |

The first two numeric columns come from the video clock in GSSquared.
The last two are zero-wait CPU counts from `iigs-check`. For comparison,
redrawing 730 cells as board 3 loaded took 517,891 zero-wait cycles.
All 69,544 ticks across eight standard sessions and the 63,002 ticks of
the separate rollover run passed the frame comparisons. The full-emulator
check also passed the first 600 ticks of each of the eight sessions,
4,800 debugger stops with zero input, game-state or Ensoniq mismatches.

## Game, renderer and sound

[assemble.py](../py/iigs/assemble.py) stages two copies of the validated
[65816 game](../lower/). Each uses [lower_io.s](lower_io.s) in place of
the cabinet bus interface. The hooks on video writes emit no bytes in
the original CPU-only build. The GS/OS loader relocates Main, Game, Bck,
Assets and Work. Game is bank aligned with the arcade data at offset
`$0000`, writable game state at `$4000` and native code at `$A000`.
The IIgs calls `game_tick` directly. No C game logic or Z80 emulator runs
on the IIgs.

For direct loading, the fixed map places the SHR shadow in bank `$01`,
host in `$02`, artwork in `$03`, backing strip and work RAM in `$04`,
code in `$05`, game data in `$06` and recorded input at `$07:0000`.
Merlin listings and symbols are under `stage/static/` and `stage/gsos/`
in the selected output directory.

* [tiles.s](tiles.s) resolves changed tile or color bytes into a precolored
  6 × 6 atlas. The normal path visits only logged cells. Bulk writes and
  log overflow trigger a comparison of the full playfield. The end-of-board
  flash changes a dedicated wall palette entry and checks the gate and
  fruit-score cells. Board 256 uses the general comparison.
* [sprites.s](sprites.s) maps the six arcade actor slots onto a centered
  168 × 186 playfield. Compiled even and odd blits handle 14 × 12 cells.
  The renderer restores old sprite backgrounds in increasing Y order
  from a 90-byte-wide strip. Positions are clipped before touching SHR.
* [hud_body.s](hud_body.s) caches individual digits. This keeps updates
  to the player and high scores from repainting unchanged digits.
* [lower_sound.s](lower_sound.s) loads the eight supplied `82s126.1m`
  waveforms into 32 KB of DOC RAM. It converts the arcade sound registers
  to frequency, volume and waveform for oscillators 0–2. The Control
  Panel volume is preserved.

## Editable artwork

### Title card

`make gfx` renders [pac_marquee.webp](../pac_marquee.webp) at its original
aspect ratio above the control diagrams in [title.cpp](title.cpp).
`build/gfx/title.shr` is a 32 KB, 320 × 200 screen with one 16-color palette.
[pack_title.py](../py/iigs/pack_title.py) stores the palette and run-length
encoded pixels in `build/gfx/title.bin`. GS/OS loads this data in the
18,000-byte Bck segment. The direct loader uses `$04/2000`.

[ShowTitle](title.s) unpacks the card while palette zero is black, then
reveals it at vertical blank. After 600 NTSC refreshes or a keypress,
the host clears the screen and backing strip and loads the game palette.
Recorded sessions skip the title so their first tick stays at game reset.

### Tiles and sprites

The build reads [tiles_6x6_clean.ppm](../assets/tiles_6x6_clean.ppm) and
[sprites_14x12_clean.ppm](../assets/sprites_14x12_clean.ppm) directly.
Keep the 4× blocks, gutters and four pen colors intact. Run `make gfx` to
check a sheet edit and regenerate `build/gfx/`. The game uses the Pac-Man
palette and lookup PROMs to color the pens.

The fruit awards below the ghost house use [fruit_score_tiles](../py/iigs/graphics.py)
in place of sheet cells `$81`–`$8E`. The build lays out each number in
3×5 digits with a one-pixel gap before splitting it into 6×6 tiles.
100 and 1000 share a two-pixel-wide 1 with a hook at the top and no base.
`make iigs-check` checks all eight awards against the arcade message layout.

Pac-Man's five walking poses (`$2C`–`$30`) and spare-life icons use the
same 10×10 footprint as the ghosts. Edit their mouth shapes in the sheet.
At build time [`read_sprite_sheet`](../py/iigs/sheets.py) rounds the corners
of that outline using pens 1 and 2. [graphics.py](../py/iigs/graphics.py)
maps those pens to two spare SHR slots (`$8` and `$A`) for darker yellows.
Pen 3 keeps the original yellow.

Edit the 11 death poses in [death_poses.txt](../assets/death_poses.txt).
Each column is a 10×12 sprite, in animation order from `$34` to `$3E`.
Use `.` for transparent pixels, `:` and `+` for the two edge shades, and
`#` for full yellow. These columns replace the corresponding PPM cells
at build time. This preserves the one-pixel-wide streak at `$3D`, which
the original scaling pass skipped. The burst at `$3E` uses the last row.
`$3F` stays blank.

For the first intermission, [`giant_pacman_cells`](../py/iigs/sheets.py)
draws each 24×24 pose as a single disc, sampling a 4×4 grid per pixel.
It splits the result into four 12×12 quarters in the order used by
[`cutscene1_sprites`](../idiom/cutscene.c). This replaces sheet cells
`$10`–`$1B` at build time. In color bank `$16`, those cells keep pen 1
for yellow and use pens 2 and 3 for the same edge shades. The frightened
ghost at `$1C` retains its original color mapping.

The four portraits beside the names use the right-facing ghost from
sprite cell `$20`. In the arcade ROMs, the six tiles drawn by
[`$05BF`](../src/pacman.asm#L884) reproduce that frame pixel for pixel.
[graphics.py](../py/iigs/graphics.py) splits the edited IIgs sprite into
tiles `$B0`–`$B5` at build time. Edit sprite `$20` to change both the
moving ghosts and their portraits. The build ignores those six cells
on the tile sheet.

[import_art.py](../py/iigs/import_art.py) matched complete ROM cells from
the supplied graphics sets, including cells that moved to other codes.
It reused 23 of fatdog's hand-edited sprite cells and 156 nonempty tile
cells, including 57 hand edits. The importer scaled the maze walls,
death sequence, intermission art and other unique cells from the Pac-Man
graphics ROMs to the same grid. To reproduce the original import for
comparison, choose a new directory.

```sh
python3 py/iigs/import_art.py --ms ~/src/mspacman --out build/gfx/compare
```

The importer refuses to overwrite existing sheets. Ordinary builds never
run it.
