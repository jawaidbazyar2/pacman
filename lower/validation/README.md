# 65816 validation

**All 224 routines passed with zero mismatches.** The final game ran
69,544 regular ticks and 63,002 additional ticks through the board counter
rollover. Both the completed-tick and original arcade timing checks passed.

Reproduce the checks from the project root with the [build inputs](../README.md#build-inputs).

```sh
make -j8 lower-test lower-long
shasum -a 256 -c c/validation/stages.sha256
```

## Conversion order and coverage

The [stage results](stages.tsv) cover all 220 game functions in the C
units and four inline helpers in `game.h`. Each stage enables one more
routine, leaving all earlier entries in assembly. Every new routine was
exercised. The 224 passes made 10,481,879 direct C/65816 comparisons
and 15,577,856 frame comparisons on the same eight sessions.

The last stage runs the full assembly loop through `game_tick`. A second
executable, `pacman-lower-only`, repeats the replays with the C game
definitions omitted from the link. The [routine results](routines.tsv)
cover a separate comparison at 86 original arcade entry points. The
regular runs checked 2,971,068 returns and the rollover added 973,249.
All 5,003 independent [boundary cases](../../tests/idiom/edges.c) also
passed against the original Z80 program.

| Session | Arcade frames | Game ticks | Interrupted draws |
| --- | ---: | ---: | ---: |
| attract | 4,800 | 4,506 | 8 |
| human-20261227-211636 | 23,748 | 23,454 | 54 |
| human-20261227-212500 | 16,510 | 16,216 | 39 |
| play1 | 4,800 | 4,506 | 17 |
| 2p | 6,000 | 5,706 | 26 |
| rack | 8,072 | 7,778 | 201 |
| cocktail | 7,000 | 6,706 | 35 |
| service | 1,400 | 672 | 4 |
| **Regular suite** | **72,330** | **69,544** | **384** |
| Board rollover | 63,296 | 63,002 | 2,565 |

## What was compared

The [reference builder](../../tests/idiom/reference.c) checks every
original frame with the cycle-accurate C port. That includes the 294
power-on diagnostic frames in each recording and the service diagnostic
interval. The 65816 follows the idiomatic C contract, starting at game
initialization (`$234B`) and handling a service restart in one tick.

1. **Completed ticks.** A second copy of the cycle-accurate port finishes
   the foreground queue each tick using the observed switch samples.
   The mixed and 65816-only executables play from reset and compare against
   this reference every tick.
2. **Original refresh boundaries.** The separate [probe](../../tests/lower/runner.c)
   calls assembly through the [arcade timing test](../../tests/idiom/candidate.c).
   On an interrupted draw the test uses the number of tasks started and
   cell writes completed to defer the remaining assembly-generated writes
   across the next interrupt. It supplies no expected screen or RAM bytes
   to the running game.

The [frame comparison](../../idiom/corpus.c) checks 2,951 of the 3,176
bytes in each MSPF v3 record, plus input consumption. This includes work
RAM and scratch state, tiles, colors, both sprite tables, all 32 audio
registers, latches and watchdog. Only the 34 Z80 processor bytes at
offsets 8–41 and 191 Z80 stack bytes at `$4F01–$4FBF` are masked.

The [rollover test](../../tests/lower/rollover.py) uses the rack switch for
256 board transitions, including the split screen and wrap to board 1.
This covers level progression. Joystick completion of every maze was
outside this test.

## Repeat individual checks

| Target | Check and output |
| --- | --- |
| `make lower-selftest` | CPU calls, register widths, BCD arithmetic, memory mapping and fault handling |
| `make lower-stages` | All cumulative passes in `build/lower/stages.tsv` |
| `make lower-check` | Complete assembly tick audited against C on all regular sessions |
| `make lower-only-check` | Assembly-only game, per-tick cycles in `build/lower/frames.tsv`, cold starts and a 600-frame recording round trip |
| `make lower-probe` | Arcade timing, return-state checks in `build/lower/probe.log` and direct Z80 boundary tests |
| `make lower-negative` | Every frame mask byte, corrupted recordings, short inputs, queue wrap and invalid tasks |
| `make lower-long` | Both executables and arcade timing through rollover, with counts in `build/lower/rollover.log` |

The standalone host and CPU core also passed the regular suite under
AddressSanitizer and UndefinedBehaviorSanitizer. The original [recording
checksums](../../c/validation/stages.sha256) all matched.

## Image and cycle counts

The tested `build/lower/lower.bin` is 12,059 bytes including the entry
table and self-tests. Its SHA-256 is
`66df6adb463359bb3a1f473f2643559c22b66a4d883971246ef7aa2a8b88096d`.
The host used the local GSSquared tree at `79e495ed` with existing local
edits. The SHA-256 of `src/cpus/base_6502.cpp` was
`8c77188dc0e8d1aa1b804d915a9c1b8cb373c77159c7c548ef660df5642cc52f`.

The 69,544 regular ticks used 656,062,302 CPU cycles, averaging 9,434
cycles per tick. The 99th percentile was 16,377 and the maximum was
106,606 at zero-based tick 1,215 of `attract`. The stage totals also
include resets outside the frame loop. Counts include the host call stub
on a zero-wait-state bus. They do not measure IIgs display or audio costs.
