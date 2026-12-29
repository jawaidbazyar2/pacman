# Building and testing the port

Run these commands from the repository root. See the [build inputs](../README.md#building-from-source) and the [IIgs guide](../iigs/README.md) for the disk build.

## Reproducing the recordings

Run `make recordings` once, then run replay targets in a separate make invocation. The Z80 harness regenerates the two scripted runs and both human playthroughs from [recorded switch settings](../tests/recordings/). Each line in a human recording contains a frame count and two hexadecimal masks for the active-low IN0 and IN1 switches. The recorder verifies the original [SHA-256 hashes](../c/validation/stages.sha256) of the frames and inputs before installing each missing session under `corpus/`. Existing sessions are checked in place.

`make c-fixtures` creates the four additional switch tests in `build/c/`. The IIgs replay targets run that step automatically.

## 65816 game and replay harness

Run `make lower-only` and launch `build/lower/pacman-lower-only` from this
directory. The game runs on GSSquared's 65816 CPU core with a small MMU
and the SDL cabinet. `make lower` also builds the mixed C/65816 harness.
See the [run instructions](../lower/README.md) and [validation results](../lower/validation/README.md).
Use `make -j8 lower-test lower-long` to repeat the 224 conversion stages,
original arcade timing checks and board 256 rollover.

## Idiomatic C game

Run `make idiom` and launch `build/idiom/pacman-idiom` from this directory.
The [idiomatic C pass](../idiom/README.md) uses named game state and ordinary C
calls. Run `make idiom-test` for saved sessions, arcade-timing comparisons,
routine checks and switch tests. The optional `make idiom-long` covers the
board 256 rollover.

## Cycle-accurate C game

Run `make c` and launch `build/c/pacman-c` from this directory.
Use `make c-only-check` to compare every recorded frame against the C game.
See [the C port guide](../c/README.md) for controls, implementation details
and the per-routine validation process.

## Z80 ROM build

Run `make` to assemble [src/pacman.asm](../src/pacman.asm) into
`build/pacman.bin` and write the assembler listing to `build/pacman.lst`.
The Makefile uses the sibling Ms. Pac-Man checkout's sjasmplus build if
present, then falls back to PATH. Override with `make SJASMPLUS=/path/to/sjasmplus`.
Tested with sjasmplus 1.24.0.

Run `make verify` to compare the 16 KiB image against four 4 KiB files
in `pacman/`, in CPU address order. The build itself reads no ROM files.

| CPU range | Program ROM |
| --- | --- |
| 0000–0FFF | pacman.6e |
| 1000–1FFF | pacman.6f |
| 2000–2FFF | pacman.6h |
| 3000–3FFF | pacman.6j |

The [original Cubeman listing](http://cubeman.org/arcade-source/pacman.asm)
was the starting point for the port. The editable source preserves address comments,
corrects listing typos and score operands, restores the packed BCD score
table, and treats data tables as data. The instruction at 3AF4 starts inside
a misidentified branch in the listing. Sound data at 3BC8–3CFF was taken
from the supplied `pacman.6j` during conversion.

To reproduce the source import, save the original listing as `pacman.lst` in the project root and run `python3 py/raise_z80/import_listing.py`. Compare the result with `cmp build/imported.asm src/pacman.asm`. The normal build uses the checked-in assembly directly.

## Z80 board and frame recordings

`make lift` builds `build/lift/pacman-lift` using SDL3 and the vendored Z80
core. Run it from the project root. The CPU executes the assembled 16 KiB
image. The graphics and sound PROMs come from `pacman/`. Port 0 selects
the IM 2 interrupt vector for self-test and normal operation.

- `make replay` checks all saved sessions byte for byte without opening a window.
- `make lift-check` tests two cold starts and a 600-frame disk round trip.
- `make record` replaces both 4,800-frame baselines. Both start at power-on.
  `corpus/attract` has no inputs. `corpus/play1` inserts a coin, presses
  one-player start and supplies directional inputs through the game.
- `build/lift/pacman-lift --record corpus/manual` records a live session.
  Use keypad 8/4/6/2 to move and keypad 0 for a coin. Keypad Enter starts
  one player. Insert two credits and press keypad + or top-row 2 to start
  two players. Esc ends the recording. Append `--frames 1200` to record unattended instead.
- `build/lift/pacman-lift --replay corpus/play1 --video` displays a replay.
- `python3 py/corpus_peek.py corpus/play1 585 590` inspects frame summaries.

As in the Ms. Pac-Man harness, a frame ends at the post-interrupt idle
loop or the 50,688-cycle budget. The `inputs` file stores each IN0/IN1
read in order. The `frames` file has a 24-byte MSPF v3 header followed by
3,176-byte little-endian records. See [lift/corpus.c](../lift/corpus.c) for
offsets. Each record contains Z80 registers (including R), latches,
watchdog, tile and color RAM ($4000–$47FF), all work and sprite RAM
($4C00–$4FFF), sound registers ($5040–$505F) and sprite coordinates
($5060–$506F). The legacy generator field stays at 1. Pac-Man runs its
own random-number routine without the Ms. Pac-Man substitutions.
