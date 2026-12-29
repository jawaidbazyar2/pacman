# Pac-Man in idiomatic C

Run these commands from the project root with SDL3 and sjasmplus available.

```sh
make idiom
build/idiom/pacman-idiom
```

The executable links only the C files in this directory and SDL3. It reads
`build/pacman.bin` as data for the maze, messages, difficulty, scoring, sound
and random stream. Graphics and sound PROMs come from `pacman/`.

Use keypad **8 / 4 / 6 / 2** to move, **0** to insert a coin and **Enter**
to start. For two players, insert two credits and press **keypad +** or
**top-row 2**. **Esc** quits. **F9** starts a fresh recording from reset
under `corpus/idiom/session-*`. Press it again to close the recording.
These sessions stay separate from the original cabinet recordings.

## Replays

```sh
make idiom-check
build/idiom/pacman-idiom --replay build/idiom/reference/human-20261227-211636 --video
```

Omit `--video` to run headless. The first command prepares the saved arcade
plays for the game loop. To check just one new arcade recording, run
`make idiom-check SESSIONS=corpus/NAME`. The derived session goes to
`build/idiom/reference/NAME`. The originals in `corpus/` stay untouched.

Recordings made by this build replay directly.

```sh
build/idiom/pacman-idiom --record build/idiom/example --frames 3600 --play1
build/idiom/pacman-idiom --replay build/idiom/example
```

## How the game runs

[game_tick](sched.c) starts at the original game initialization routine
(`$234B`). A normal tick publishes the buffered sprites and voice registers,
advances the clocks and game mode, samples switches and prepares the next
outputs in [vblank.c](vblank.c). It then drains the foreground queue. A
service restart returns to initialization. The ROM/RAM diagnostics remain
in the [cycle-accurate C port](../c/README.md).

| Code | Responsibility |
| --- | --- |
| [ram.h](ram.h), [ram.c](ram.c) | Typed work RAM, compile-time address checks and replay diagnostics |
| [game.h](game.h), [task.c](task.c), [clock.c](clock.c) | Shared game constants, 32 foreground slots and 16 timed tasks |
| [mode.c](mode.c), [start.c](start.c), [attract.c](attract.c), [cutscene.c](cutscene.c) | Startup, credits, player turns, demo, board changes and three intermissions |
| [play.c](play.c), [pac.c](pac.c), [ghost.c](ghost.c), [fright.c](fright.c) | Movement, collisions, ghost house, frightened state and death |
| [target.c](target.c), [actor.c](actor.c), [difficulty.c](difficulty.c), [rng.c](rng.c) | Targeting, tile coordinates, movement patterns and random choices |
| [maze.c](maze.c), [draw.c](draw.c), [fruit.c](fruit.c), [sprite.c](sprite.c) | Maze, pellets, lettering, fruit and animation |
| [coin.c](coin.c), [score.c](score.c), [hud.c](hud.c) | Coinage, DIP switches, scores, lives and cabinet lamps |
| [sound.c](sound.c), [siren.c](siren.c) | Effect requests, sequencer, envelopes and voice buffers |
| [bus.c](bus.c), [board.c](board.c), [corpus.c](corpus.c), [main.c](main.c) | Cabinet devices, frame I/O, replays and the SDL host |

`Board.ram` overlays `$4C00–$4FEF` on little-endian hosts. The map preserves
scratch fields, queue pointers and per-player pellet maps. A turn change
swaps two complete 46-byte `Player` records. The counters and speed patterns
retain the original byte order and wrap behavior. Game calls pass parameters
and results directly. Addresses in comments identify the corresponding
routines in the disassembly.

## Verification

`make idiom-test` runs ROM verification and all four checks below.

| Command | Scope |
| --- | --- |
| `make idiom-check` | All saved arcade sessions, two cold starts and a 600-frame record/replay check |
| `make idiom-extra` | Fresh Z80 recordings for two players, rack advance, cocktail/free play and service restart |
| `make idiom-probe` | Per-call comparisons, replay at original arcade timing and direct Z80 boundary cases |
| `make idiom-negative` | Every byte of the comparison mask, deliberately damaged frames, short inputs and queue boundaries |

`make idiom-long` drives the Z80 rack switch through all 256 boards and wraps
to board 1. Both timing checks run on the result. The temporary recordings
are discarded automatically. `make idiom-cov` uses Clang and LLVM to report
game and whole-host coverage under `build/idiom/cov/`.

### Why there are two timing checks

The saved recordings begin with hardware tests. Board setup can also cross
a refresh in the middle of a drawing call. As in the Ms. Pac-Man idiomatic
pass, the playable game starts after diagnostics and finishes each task list
before the next tick. This changes the timing of some setup frames.

1. [reference.c](../tests/idiom/reference.c) runs two independent copies
   of the previous C port. One checks every original frame, including all
   processor and stack bytes. The other starts from reset at game
   initialization and finishes the task list on each tick. They share only
   cabinet settings and observed switch samples. A switch keeps its last
   value on ticks when the arcade did not read it. This second copy writes
   the reference for the standalone executable.
2. [probe.c](../tests/idiom/probe.c) also checks the new game at the original
   arcade boundaries. The test starts from cleared memory and drives the
   physical ports. Whenever drawing spans a refresh, [arcade.c](../tests/idiom/arcade.c)
   counts tasks started and video writes in the last task. A [test-only
   buffer](../tests/idiom/candidate.c) delays the remaining C-generated writes
   until the next refresh, after the interrupt. No expected tile, color,
   sound or game-state bytes are supplied to the running game. This preserves
   details such as a color fill resuming over the start prompt.

Both frame checks compare work RAM including scratch variables, tiles, colors,
sprite codes and positions, all 32 voice registers, latches, watchdog and
input consumption. Only the 34 processor bytes at offsets 8–41 and 191
return-stack bytes at `$4F01–$4FBF` are excluded from the MSPF v3 comparison.
The game has no processor register file, instruction dispatcher or emulated
return stack.

The [routine probes](../tests/idiom/points.def) run separately on disposable
copies of each call's entry state. They compare the resulting memory, device
state and input reads at return. [Boundary cases](../tests/idiom/edges.c)
use the supplied ROM and Z80 core directly. Neither test harness is linked
into the game. See [validation results](validation/README.md).
