# Pac-Man on the 65816

From the project root, build the game and launch the SDL cabinet.

```sh
make -j8 lower-only
build/lower/pacman-lower-only
```

The [scheduler](sched.s) handles initialization, the vertical blank
interrupt and all 32 foreground tasks. The 65816 runs the entire game
loop, including switch handling, movement, drawing and the sound sequencer.
The host supplies the CPU, memory bus, cabinet devices, SDL and recording
I/O. Its [two game entry points](host/only.c) call assembly for reset and
one tick. This build links no C game routines or Z80 interpreter.

Use keypad **8 / 4 / 6 / 2** to move and **0** to insert a coin. Press
**keypad Enter** for one player or insert two credits and press **keypad +**
or **top-row 2** for two players. **Esc** quits. **F9** starts a new
recording from reset under `corpus/lower/session-*`. Press it again to
finish. These recordings replay directly with `--replay DIR`.

## Build inputs

Use C11, C++17, Python 3, SDL3, sjasmplus, Merlin32 and the local GSSquared
source tree. [Make variables](Makefile) select the following paths.

| Variable | Default |
| --- | --- |
| `GS2_SRC` | `~/src/gssquared/src` |
| `MERLIN32` | `~/src/Merlin32_v1.2_b2/MacOs/Merlin32` |
| `MERLIN_LIB` | `~/src/Merlin32_v1.2_b2/Library` |

The [root Makefile](../Makefile) supplies `SJASMPLUS`, `SDL_CFLAGS` and
`SDL_LIBS`. After changing tool paths, use `make lower-clean` before
rebuilding. Merlin assembles [all.s](all.s) into `build/lower/lower.bin`.
The listing, symbols and generated RAM field addresses are in
`build/lower/asm/`. Field addresses come from the C port's
[checked memory map](../idiom/ram.c).

The game reads `build/pacman.bin` as data for tables, messages, the maze
and the random stream. The SDL cabinet reads the graphics and sound PROMs
from `pacman/`. This harness supplies the arcade device map. The
[Apple IIgs build](../iigs/README.md) assembles the same game routines
with IIgs input and display hooks and packages them for GS/OS.

## Fast replay

```sh
make -j8 lower-only-check
build/lower/pacman-lower-only --batch build/idiom/reference/*
build/lower/pacman-lower-only --replay build/idiom/reference/human-20261227-211636 --video
```

The make target verifies the original recordings, prepares game ticks in
`build/idiom/reference/`, runs the assembly game headless and checks two
cold starts and a 600-frame recording. It also writes per-frame CPU cycles
to `build/lower/frames.tsv`. Use `SESSIONS=corpus/NAME` to select a new saved
arcade play alongside the four generated switch tests. The original
recordings remain unchanged. Omit `--video` for headless single-session replay.

`--batch` runs unthrottled and takes one or more prepared session paths.
It prints four tab-separated fields for the selected routine, its call
count, total frames and CPU cycles. Place `--frame-log FILE` before
`--batch` to save zero-based frame numbers and cycle counts.
`--bin FILE` selects another code image with the same entry table.
`--trace FILE` single-steps the core and logs instructions and registers.
Use short inputs for tracing.

## Interleaving C and assembly

```sh
make -j8 lower lower-references
build/lower/pacman-lower --through C --batch build/idiom/reference/*
build/lower/pacman-lower --through move_ghost --audit --batch build/idiom/reference/*
make -j8 lower-stages
```

Each line of [entries.txt](entries.txt) adds one routine in dependency
order, from `rom8` through `game_tick`. The columns are C unit, C function
and optional Merlin label. The two file-local `chase` functions have
distinct names, `attract_chase` and `cutscene_chase`.
[generate.py](../py/lower/generate.py) checks dependencies and emits C
copies with call hooks in `build/lower/c/`, leaving the original
[idiomatic C](../idiom/) intact. It also emits the shared entry table,
argument assignments and wrappers for direct tests.

`--through NAME` selects assembly through that entry, with the remaining
callers in C. The default includes every routine. With `--audit`, each
call to the selected routine first runs its C definition with hooks off.
The harness saves its results, restores the incoming state and calls the
65816 implementation. It checks return values, output arguments, memory,
devices and input consumption. Only the assembly result advances the
game. Each frame is also compared against the independent reference.

[stages.py](../py/lower/stages.py) finishes all sessions at one stage
before enabling the next routine. It stops on failure and writes each
successful stage to `build/lower/stages.tsv`. To rerun a range separately,
use the mixed build and prepared sessions above.

```sh
python3 py/lower/stages.py --start move_ghost --end move_ghosts \
  --output build/lower/ghost.tsv build/idiom/reference/*
```

## CPU and memory

[cpu65.cpp](host/cpu65.cpp) instantiates GSSquared's
`CPU65816T<TraceDisabled>` with a [zero-wait clock](host/shim/NClock.hpp)
and a three-bank MMU. The core executes batches until the return trap.
Read caching covers only ranges without device side effects.

| Bank | Contents |
| --- | --- |
| `$00` | [Direct page](dp.s), call stub at `$0300`, native stack starting at `$0FFF` and fault vectors |
| `$01` | ROM data, tile and color RAM, work and sprite RAM, switch ports, latches, sound registers and watchdog |
| `$02` | Read-only 65816 image with four self-test entries followed by the game entries |

The [bus adapter](host/bridge.c) maps bank 1 to the same board used by C.
`$F001–$F003` handle restart, startup and device reset. `$F008–$F00F`
mirror the output latches without consuming switch samples. The mixed
runner passes host strings at `$F100`.

Entry number *n* starts at offset *4n* with `JSR routine` followed by
`RTL`. The host stub calls it with `JSL` and returns via `WDM #$01`.
Assembly routines call one another with `JSR` or tail jumps. Entry and exit
use native mode, an 8-bit accumulator, 16-bit indices, direct page zero,
data bank 1 and binary arithmetic. Byte results use A and word results
use X. A coordinate holds Y in the low byte and X in the high byte.
The host checks the return PC, stack and processor mode after every call.

See the [validation report](validation/README.md) for the two timing
checks, coverage and saved results.
