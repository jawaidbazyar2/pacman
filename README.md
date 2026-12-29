# Pac-Man for the Apple IIgs

**[Download PacMan.2mg](https://github.com/jawaidbazyar2/pacman/releases/download/v1.0/PacMan.2mg)** · [Release 1.0](https://github.com/jawaidbazyar2/pacman/releases/tag/v1.0) · [Build and test guide](docs/development.md)

Arcade Pac-Man runs natively on the Apple IIgs. The 65816 executes the game logic, the Super Hi-Res display draws the maze and actors, and the Ensoniq DOC plays the three arcade voices. The bootable 800 KB GS/OS disk includes everything needed to play.

![Title card with keyboard and joystick controls](docs/title.png) ![Two-player game on the Apple IIgs](docs/gameplay.png)

## Play

Boot **PacMan.2mg** on an Apple IIgs or mount it as the startup disk in [GSSquared](https://github.com/jawaidbazyar2/gssquared). The control card stays up for ten seconds. To dismiss it early, press and release any key. Then press **5** for a credit and **1** to start.

For two players, insert two credits and press **2**. Both players share the same controls. The blinking player label tells you whose turn it is.

| Action | Keys |
| --- | --- |
| Insert a credit | **5** or **C** |
| Start one or two players | **1** or **2** on the number row |
| Steer | Arrow keys, **WASD**, or numeric keypad **8 / 4 / 6 / 2** |
| Switch to an analog joystick | **Control-J** |
| Return to keyboard steering | **Control-K** |
| Pause or resume | **Esc** |
| Skip to the end of the board | **Control-S** |
| Quit to GS/OS | **Open Apple-Q** |

Keyboard steering is the default. With a joystick, use the keyboard for credits, starts and shortcuts. The game selects 60 Hz on startup and restores the previous display settings on exit.

## How the port works

The project follows the [Ms. Pac-Man IIgs](https://github.com/jawaidbazyar2/mspacman) porting process. Each time a routine was converted, recorded games were replayed from reset to check the result. The recordings include input reads, game variables, tile and sprite memory, and sound registers.

| Stage | Source and checks |
| --- | --- |
| Arcade reference | [Z80 assembly](src/pacman.asm) and [board emulator](lift/) |
| Register-oriented C | [C port](c/README.md) and [338 conversion steps](c/validation/stages.tsv) |
| Idiomatic C | [Named state and game routines](idiom/README.md) and [validation](idiom/validation/README.md) |
| Native 65816 | [Assembly and mixed replay harness](lower/README.md) and [224 conversion steps](lower/validation/README.md) |
| Apple IIgs | [Renderer, sound, input and GS/OS startup](iigs/README.md) |

The IIgs renderer fits a 168 × 186 playfield between the score and status displays on a 320 × 200 screen. Movement and collisions use the original arcade coordinates. The renderer scales positions at draw time.

## Building from source

To build the disk, use GNU Make, Python 3.11 or later, a C++17 compiler, [sjasmplus](https://github.com/z00m128/sjasmplus), [Merlin32](https://brutaldeluxe.fr/products/crossdevtools/merlin/) with its macro library, `dwebp` from libwebp, and [CiderPress II](https://github.com/fadden/CiderPress2) for `cp2`. See [tool paths](iigs/README.md#build-inputs) for overrides.

Place your own arcade files in a directory named `pacman/` at the repository root. The raw ROM files are excluded from Git.

| Purpose | Files |
| --- | --- |
| IIgs disk build | `82s123.7f`, `82s126.4a`, `82s126.1m` |
| Verify the Z80 image and run the full test suite | `pacman.6e`, `pacman.6f`, `pacman.6h`, `pacman.6j` |
| Original arcade graphics in the SDL hosts | `pacman.5e`, `pacman.5f` |

```sh
make -j4 iigs
make iigs-run
```

The first command creates `build/iigs/PacMan.2mg` and `build/iigs/gsos/PACMAN.SYS16`. The second boots the disk in GSSquared. The checked-in [disk template](assets/template.2mg) supplies the boot environment. Profiling builds go in `build/iigs/profile/`.

## Verification

The host tests also need SDL3 and the [GSSquared source tree and debugger client](lower/README.md#build-inputs). Run the following commands separately.

```sh
make verify
make recordings
make -j4 iigs-check
make -j4 iigs-irq-check
make -j4 iigs-long
```

For Release 1.0, the IIgs comparison passed **69,544 ticks across eight sessions** and **63,002 more through board 256 and back to board 1**, with zero mismatches. Checks cover switch reads, game state, screen pixels, palette and DOC wave memory and registers. The [IIgs test guide](iigs/README.md#replay-checks) also covers booting the disk, joystick timing, pause and quit.

## Credits

- Apple IIgs port by Jawaid Bazyar. The project builds on the earlier Ms. Pac-Man port, including hand-edited sprite and tile artwork by **fatdog**.
- Original arcade game by Namco. The [Cubeman disassembly](http://cubeman.org/arcade-source/pacman.asm) provided the starting point for the Z80 source.
- The reference harness includes Manuel Sainz de Baranda y Goñi’s [Z80](lift/third_party/Z80/) and [Zeta](lift/third_party/Zeta/) sources with their license files. GSSquared supplies the 65816 CPU core for the host tests.

This is an unofficial educational port. Pac-Man and the original arcade artwork belong to their respective owners.
