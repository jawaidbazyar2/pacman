# Phase 2.5 validation

Run `make idiom-test idiom-long idiom-cov` from the repository root.
The regular corpus consists of the four saved sessions and four disposable
switch tests. The [phase 2 input checksums](../../c/validation/stages.sha256)
still match. The [routine log](routines.tsv) records the 86 entry points
checked on this corpus. A fresh run writes `build/idiom/probe.log`.

| Recording | Original frames | Game ticks | Interrupted draws |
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
| Optional board rollover | 63,296 | 63,002 | 2,565 |

The two [timing checks](../README.md#why-there-are-two-timing-checks) each
passed all 132,546 game ticks with zero mismatches. The previous C port
separately matched the full original recordings, including 294 startup
frames per session and the service diagnostic interval. A service press
and return to game initialization count as one restart tick.

The regular suite passed 2,971,068 routine comparisons and the rollover
added 973,249. All 5,003 independent cases passed against the Z80. They
include all 256 DIP settings for both cabinet types, all 256 level indices,
the last difficulty row, score carries, both player records, every text
record, full timers and volume envelopes. Negative tests flipped every byte
of a v3 record in isolation and confirmed that exactly 2,951 bytes are
compared. The standalone build also passed all eight regular replays under
AddressSanitizer and UndefinedBehaviorSanitizer.

## Coverage of the eight regular replays

Clang reported 224 of 224 game functions, 2,513 of 2,542 executable lines
(98.86%) and 1,048 of 1,104 branches (94.93%). These numbers cover game
logic and its inline helpers. The host, devices, diagnostic name lookup
and test code are outside this count. The rollover, boundary tests and
deliberately invalid inputs run separately.

The following groups account for the branch outcomes absent from the
regular replays. `build/idiom/cov/game.txt` gives counts by file,
`report.txt` includes the host, and `show.txt` gives the individual lines.

| Code | Outcomes outside the recordings |
| --- | --- |
| Clock, queue and scheduler | All clock fields rolling over together, invalid timer IDs, full timers, malformed task entries or cursors, disabled interrupts and error exits. The game calls the pellet bitmap and level advance directly, leaving foreground task IDs 21 and 22 unused. |
| Coins, scores and start | Second coin chute, service credit, multi-coin pricing, 99-credit cap, six or more spare lives, a single-digit bonus threshold and a completely occupied timer list. |
| Game mode and fruit | Remaining player after the other is out, repeated startup while work is pending, invalid modes, final difficulty and fruit rows, repeated release requests, demo fruit-score erasure and the 256th board. |
| Ghosts and Pac-Man | Pinky's zero release threshold, the seventh reversal, side slots reserved for blue and orange, invalid collision or death states, a left turn inside the tunnel and the unused pill tile. |
| Fright and sprites | Ending fright with no blue ghosts, alternate flash colors, cocktail point sprites and less common player-two flip combinations. |
| Intermissions | Out-of-range dispatch values and the second scene's alternate boundary pixel. |
| Sound | Envelope types and command slots unused by the ROM sequences, conditional volume initialization, hold periods and reverse-sweep repeats. |

The rollover test advances boards with the rack switch. It exercises board
setup, transitions, intermissions and the wrapped fruit display. It does
not establish that every maze can be completed by joystick input.
