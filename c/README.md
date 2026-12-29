# Pac-Man in C

From the project root, run `make c` and then `build/c/pacman-c`.
The runtime needs SDL3, the assembled 16 KiB program image for data reads,
and the original graphics and sound files in `pacman/`. No Python or Z80
library is needed by the executable. The `--c-only` option is accepted for
compatibility with the Ms. Pac-Man workflow. C is the only execution mode.

| Action | Command |
| --- | --- |
| Play | `build/c/pacman-c` |
| Watch a saved game | `build/c/pacman-c --replay corpus/human-20261227-211636 --video` |
| Compare a saved game headlessly | `build/c/pacman-c --replay corpus/human-20261227-212500` |
| Check all completed sessions and two cold starts | `make c-only-check` |
| Check just the two-player session | `make c-check SESSIONS=corpus/human-20261227-212500` |
| Record a new C run in a fresh directory | `build/c/pacman-c --record "corpus/c-$(date +%Y%m%d-%H%M%S)"` |

Use keypad **0** for coin, **Enter** for one player, **+** for two players
and **8/4/6/2** for up/left/right/down. Top-row **2** also starts two players.
Insert two credits for 2P. The upright cabinet shares the controls between turns.
**Esc** saves and exits. F9 starts a fresh recording at reset or stops the
current one. Finish recording before replaying the directory.

## How the C game works

This is the register-oriented stage of the port. The checked-in
[game sources](game/) are compiled directly. Each routine is named for
its original entry address. For example, [j_008d](game/vblank.c) publishes
sound and sprites and advances the game on vertical blank. The foreground
[task loop](game/tasks.c) consumes the ring buffer. [j_08eb](game/level.c)
runs one active gameplay tick, including the two passes through j_1017.
[ram.h](game/ram.h) names shared addresses, including ports whose meanings
depend on whether the game reads or writes them.

- Calls use C functions and preserve the board's observable return addresses.
  Some routines take arguments from the bytes following a call. The two
  task restarts consume two or three inline bytes, the rectangle fill consumes
  five, and the table dispatcher takes an inline array of handler addresses.
- [machine.h](machine.h) handles arithmetic flags, stack access and timing.
  `AT`, `EXT` and `INDEX` mark resumable time boundaries. A routine's entry
  switch lets it resume after a frame ends mid-loop. Once inside, ordinary
  C statements, branches and loops determine what runs. Direct calls in the
  C build use the named callee. Tail transfers, computed destinations and
  resumed calls use [dispatch.c](game/dispatch.c). An unknown address fails.
- [board.c](board.c) models the 50,688-clock frame budget, interrupt
  acknowledgement, watchdog and idle stop. Boot and self-test run from
  reset. The IM 2 vectors select self-test at $3000 and gameplay at $008D.
  The game reads the program image for tables, inline data, startup checksum
  and its ROM-based random stream. Changing code bytes in that image alone
  cannot change the compiled C routines.
- [devices.c](devices.c) reuses the reference SDL, video and sound devices.
  [corpus.c](corpus.c) connects the register fields to the same MSPF v3
  packing and comparison code as the Z80. Replay uses the DIP setting and
  logged input reads. Expected state is read only by the comparator after
  each frame. No frame, register or stack bytes are skipped or masked.

## Verifying the conversion

The [validation run](validation/stages.tsv) compared 72,330 frames after
each of 338 conversions. The four saved games contributed 49,858 frames
and four switch tests contributed 22,472. All 24,447,540 comparisons
passed. The last replay executed zero instructions on the reference CPU.
The recordings reached 319 routines and 5,253 of 5,434 instruction boundaries.
To check the original test inputs, run `make c-fixtures` and then
`shasum -a 256 -c c/validation/stages.sha256`.

The commands below use the reference emulator for testing only. Run them
separately from one another because the incremental run checks the input
files for changes.

- `make c-extra` creates disposable recordings under `build/c/` with the
  Z80 and checks them against both executables. These exercise two-player
  credit handling, the rack advance switch through level index 20 and all
  three intermissions, free-play cocktail mode with player changes, and the
  service switch and return to normal operation.
- `make c-sites` compares the C continuation at every identified instruction
  boundary with one step on the unmodified Z80 core. It checks 32 sets of
  inputs per address, including flag and byte limits. For indexed operations
  it also stops at the prefix and verifies the continuation. The test
  also runs the 19 entries missed by the recordings with 256 inputs each.
  It compares the state and elapsed clocks at return, or after one frame
  for the watchdog loop.
- `make c-negative` deliberately corrupts a temporary recording and checks
  that the comparator identifies each changed field at the expected frame.
  It also tests truncated files and extra input records.
- `make c-stages` repeats the slower conversion test. It verifies the ROM,
  creates the extra fixtures and runs [stages.py](../py/raise_z80/stages.py)
  with Python 3.11+ and the C compiler. The script generates and compiles
  **one** new function, links it with all previously accepted functions,
  and replays the complete set from reset. It stops on the first failure.
  It checks that the final replay executes zero interpreted instructions
  and that the recording hashes are unchanged. Make then compares the
  regenerated modules under `build/c/raised/` with [game/](game/).
  This target never overwrites the checked-in game sources.

The offline [control-flow analysis](../py/raise_z80/flow.py) walks the
verified build from reset, interrupt vectors, software restarts, jump tables
and synthetic return addresses. This avoids following the original listing
through embedded data. The [emitter](../py/raise_z80/emit.py) preserves
byte wrapping, instruction timing and side effects. Only the incremental
test uses a pre-fetch stop in a private build copy of the Z80 core.

See the [per-routine test log](validation/stages.tsv) and
[recording checksums](validation/stages.sha256). Each row counts the
new routine's distinct sites reached by that run, and the total number of
Z80 instructions still required across all sessions. A zero site count
means the plays did not visit that routine. Passing a finite corpus cannot establish
every possible input sequence.
