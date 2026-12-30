picodrive, X7 Game's fork
=========================

This fork of [libretro/picodrive](https://github.com/libretro/picodrive) is
for [X7 Game](https://github.com/MarsInsanity/X7Game) on the R36SX handheld
(one MIPS 74Kc at 900 MHz). It includes changes from
[irixxxx/picodrive](https://github.com/irixxxx/picodrive) through `ea492cc`.

In uncapped tests, build p3x001 ran 32X games **1.61 times as fast** on
average as the core in X7 Game 0.6.0-rc4. With the screen and speaker on,
the MIPS layout in d39i04 reduced skipped pictures from 531 to 363
across seven minute-long scenes compared with p3x001. In a follow-up
test, [d39o01](tools/32x-test/d39o01.md) more than halved After Burner's
skips compared with d39i04. Star Wars Arcade still stalled.

The original's readme is [below](#the-originals-readme).

## Speed

### R36SX measurements

We compared `a9192c46` (r36r2) and `6bdc7294` (p3x001) on the handheld
with the same 33 scripted scenes as in the earlier rc4 test. Each run
started from a save state. After 421 warm-up frames we timed 600 frames,
drawing every picture and generating sound, without sending either to
the screen or speaker.

| Uncapped frames per second | X7 Game rc4 | r36r2 | p3x001 |
|---|---:|---:|---:|
| After Burner Complete | 44.2 | 66.0 | 68.0 |
| Star Wars Arcade | 43.9 | 64.3 | 66.2 |
| Kolibri | 54.9 | 85.3 | 89.5 |
| Virtua Fighter | 56.3 | 82.1 | 82.3 |
| Cosmic Carnage | 68.6 | 143.2 | 144.9 |
| Mean of all 33 scenes | 70.6 | 113.2 | 114.2 |

Averaging the speedup of each game gives **+61.4% over rc4** (33 faster)
and **+1.1% over r36r2** (31 faster). We took the median of three runs
per fork build for After Burner, Star Wars, Kolibri, Doom and Golf, and
one run otherwise. Golf measured 1.9% slower and WWF Raw 0.4% slower
than r36r2. Small differences can be run-to-run variation.

### RetroArch with sound on

In two minute-long runs per build, the SH2 changes in `ab1abd0b` (d39o01)
raised After Burner Complete from 56.14 to 58.21 pictures/s. Star Wars
Arcade was nearly unchanged at 57.11 versus 57.05 pictures/s. Neither
game drew every frame. See the [three-game comparison](tools/32x-test/d39o01.md)
for skips, audio recoveries and save-state checks.

### Simulations with audio generation

The next builds were tested off the handheld. After
[d39ae3](tools/32x-test/d39ae3.md), [d39an8](tools/32x-test/d39an8.md)
and [d39av3](tools/32x-test/d39av3.md), [d39bf1](tools/32x-test/d39bf1.md)
batched FM writes. Compared with d39av3, steps over 15 million simulated
cycles fell from 50 to 46 out of 192 in Star Wars Arcade and from 21 to
20 out of 96 in After Burner. These counts are not measured frame skips
or audio recoveries on the R36SX.

### Previous 33-game comparison

We retested p3x001 alongside `e74c6d1e` (d39i04) with automatic frame
skipping. Both drew all 900 pictures without an audio recovery in every
run of 30 of the 33 scenes. Golf skipped one picture in one of three runs
on each build, bringing the count to 31 of 33 by median.
After Burner and Star Wars still skipped frames and needed audio recoveries
in every minute-long run.

| Game (3,600 steps) | Pictures/s, p3x001 → d39i04 | Longest skip (steps) | Audio recoveries |
|---|---:|---:|---:|
| After Burner Complete | 55.57 → 56.44 | 19 → 15 | 2 → 2 |
| Star Wars Arcade | 54.90 → 57.03 | 24 → 31 | 6 → 2 |

These are medians of three runs. Star Wars drew more pictures, but its
longest pause grew. See the [paired tests of all 33 games](tools/32x-test/d39i04.md)
and the [earlier comparison with rc4](tools/32x-test/README.md).

Under MIPS QEMU, d39i04 matched p3x001 in all 49 replay windows
(pictures, sound, final RAM and save state). The same frames were skipped
in 40 tests with simulated audio buffer pressure. Each build played back
the other's states identically in all 33 games. This does not imply
identical rc4 playback.

### Earlier measurements with and without PWM IRQ optimization

Frames per second with no frame limit, every frame drawn, and nothing going to
the screen or the speaker, measured on the R36SX. A script played into each of
the 33 32X games. The table has the place in each game where the original was
slowest, 600 frames with the buttons moving, for the 15 slowest games.
"Original" is libretro/picodrive at `1890c29`. The option is
`picodrive_pwm_irq_opt`, see below. The same scene can differ by up to 4% from
one measurement to the next.

| Game | Original | Fork | | With the option | |
|---|---|---|---|---|---|
| Star Wars Arcade | 43 | 59 | +37% | 66 | +52% |
| After Burner Complete | 44 | 60 | +37% | 58 | +33% |
| Kolibri | 52 | 84 | +62% | 100 | +93% |
| Darxide | 52 | 80 | +52% | 80 | +53% |
| Metal Head | 54 | 73 | +37% | 74 | +38% |
| Mortal Kombat II | 54 | 97 | +80% | 110 | +104% |
| Virtua Fighter | 56 | 77 | +39% | 78 | +40% |
| Primal Rage | 56 | 97 | +74% | 99 | +76% |
| Spider-Man - Web of Fire | 56 | 78 | +39% | 81 | +44% |
| Space Harrier | 62 | 96 | +56% | 96 | +56% |
| Motocross Championship | 62 | 111 | +79% | 108 | +75% |
| WWF WrestleMania | 64 | 108 | +67% | 107 | +67% |
| RBI Baseball '95 | 65 | 152 | +134% | 152 | +134% |
| Virtua Racing Deluxe | 66 | 93 | +41% | 94 | +42% |
| Knuckles' Chaotix | 68 | 102 | +50% | 105 | +55% |
| **Average of all 33 games** | | | **+54%** | | **+56%** |

The same-value-write and block-reuse changes were timed on the console before
the function order was retuned. In that build they lifted the average over the
33 console scenes from 108.5 to 110.9 frames per second (+2.0%): Cosmic Carnage
went from 103 to 144 fps (+40%), Virtua Racing Deluxe from 94 to 102 (+9%), and
Virtua Fighter from 77 to 81 (+4%). The other changes were within the 4%
variation of repeated runs on the console.

## What is different

* **SH2:** the translated code reads and writes memory with short MIPS helpers
  instead of calls to C functions. A translated block whose input bytes have
  not changed is reused without being built again. When an SH2 waits for the
  other one, the turns of its loop that can only read the same again are left
  out. A second cache speeds up lookups of translated blocks that compete
  for the same slot in the first cache.
* **68000 and Z80:** short waits in main RAM and jumps to the same instruction
  can skip whole turns without crossing an interrupt check.
* **32X picture:** it is joined with the Mega Drive's while that is drawn, four
  pixels at a time, or 16 for solid spans in packed pixel mode. Fills of the
  frame buffer work in whole cache lines.
* **Sound:** the FM chip has a loop for each of its eight algorithms, and
  writes that change nothing no longer cut the sound into small pieces. Silent
  PSG channels cost nothing.
* **Mega Drive picture:** a row of a tile is drawn four pixels at once with the
  DSP instructions.
* **Memory:** some tables are a lot smaller, 580 KB in all.
* **Order:** functions and variables lie in memory in an order that suits the
  caches of the MIPS 74K (`platform/libretro/order-mips.ld`). The best order
  depends on the exact build, so measure again after code or compiler changes.
* **Core options:** "Input Device 1" and "2" still work; the author's newest
  version has dropped them. New is **PWM IRQ optimization**
  (`picodrive_pwm_irq_opt`), off by default: 32X games that fill the whole
  sound buffer may prepare up to three samples per interrupt. The menu of the
  standalone version has it too. In a test with 33 games the sound came a few
  milliseconds earlier or later in 11 of them, and was the same otherwise.
* **Save states** have the format of libretro/picodrive at `1890c29`, in both
  directions. States of Sega Pico games no longer crash after a restart.
* **Fixed:** BC Racers froze during a race in 5 of 15 test runs with the
  original, and in none of 45 with the fork. 68000 sums of 64 bits lost a
  carry. QuackShot (World) (Rev A) starts, and on the Game Gear Micro Machines
  2, The Majors Pro Baseball, World Series Baseball (Rev A) and World Series
  Baseball '95.

Pictures, sound and memory were compared bit by bit with the version before
the speedups, in 335 games of all systems but the Sega CD. That was only tried
with a test disc.

## Building the libretro core

    git submodule update --init --recursive
    make -f Makefile.libretro platform=unix CC="mipsel-linux-gcc -mtune=74kf2_1 -mdspr2 -DMIPS_PREF30"

Leave out `-mdspr2` for a CPU without revision 2 of the DSP ASE, and
`-DMIPS_PREF30` for one whose cache lines aren't 32 bytes. The order of the
functions needs GNU ld 2.43 or later; the makefile leaves it out with an older
one. Other CPUs get the author's code where the new parts are only for MIPS.

## Licence

PicoDrive's own licence, see [COPYING](COPYING). It doesn't allow commercial
use, and neither does MAME's old licence, which the SH2 core is under. The
changes in this fork are under the same licences.

The original's readme
=====================

This is yet another SEGA 8 bit and 16 bit console emulator.

It can run games developed for most consumer hardware released
by SEGA, up to and including the 32X:
- **16 bit systems:** Mega Drive/Genesis, Sega/Mega CD, 32X, Pico
- **8 bit systems**: SG-1000, SC-3000, Master System/Mark III, Game Gear

PicoDrive was originally created with ARM-based handheld devices
in mind, but later received various cross-platform improvements
such as SH2 recompilers for MIPS (mips32r2), ARM64 (armv8), RISC-V (RV64IM)
and PowerPC (G4/2.03).

PicoDrive was the first software to properly emulate Virtua Racing and
its SVP chip.

At present, most development activity occurs in
[irixxxx's fork](https://github.com/irixxxx/picodrive);
[notaz's repo](https://github.com/notaz/picodrive) is updated less frequently.

### Using MSU, MD+/32X+, and Mode 1 on Sega/Mega CD

PicoDrive supports using CD audio enhanced cartridge games in all 3 formats.
To start an enhanced cartridge, load the .cue or .chd file. The cartridge
file should have the same base name and be placed in the same directory.
Further instructions can be found in `platform/base_readme.txt`.

### Sega Pico and Storyware Pages

PicoDrive can use Storyware pages and pad overlays in png format in the same
directory as the cartridge image. The selected page is displayed automatically
if the pen is used on the storyware or pad. Details about how to correctly name
the pages can be found in `platform/base_readme.txt`.

### Sega Pico Pen and Sega Mouse

On all platforms with physical mouse support, PicoDrive can use real mouse
input to emulate a Sega Mouse or the Pico Pen. A physical mouse can be operated
in either a captured or uncaptured state, selectable via the `Capture mouse`
hotkey. Mouse mode can be activated by setting `mouse` as the input device for
one of the pads. It depends on the game as to which pad should be used for mouse
input. More information is located in `platform/base_readme.txt`.

### Sega Menacer and Light Phaser and Konami Justifier

PicoDrive can use a physical mouse for light gun emulation on all platforms
with mouse support. This can be activated by selecting an input device of
either `light gun` or `justifier`. The `light gun` setting represents the Sega
Menacer for the Mega Drive or the Light Phaser for the Master System; it may
be attached to either pad input port. The `justifier` is only available on
input 2. Supplementary information is provided in `platform/base_readme.txt`.

### XE-1AP Controller

PicoDrive supports the XE-1AP, a Sega Mega Drive analogue controller produced by
Micomsoft. The controller features an analogue stick for directional control, a
rotatable throttle stick, and a total of twelve buttons. The physical mouse is
used to control both sticks. To activate, select `XE-1AP` as input device for
one of the pad ports. Further details are provided in `platform/base_readme.txt`.

### Sega Pico and SC-3000 Keyboards

PicoDrive provides support for the Pico and SC-3000 keyboards. This can be
enabled in the `Controls` configuration menu. Once enabled, keyboard input may
be activated via the `Keyboard` emulator hotkey.

Both physical keyboard support and a virtual keyboard overlay are available.
Physical keyboards are assigned a default key mapping corresponding to an
American PC layout, but the mapping can be redefined in the `Controls`
configuration menu. Note that only 'unmodified' physical key presses (e.g.
`a`, `1` etc) can be mapped to emulated keyboard input; special characters
entered via modifier/meta keys (e.g. `Ctrl`, `Shift` etc) will not work.
Additional information may be found in `platform/base_readme.txt`.

### Sega SC-3000 Cassette Drive

In addition to keyboard support, PicoDrive emulates the SC-3000 cassette tape
drive which may be used in conjunction with BASIC cartridges. Tape emulation
includes an automatic start/stop feature, where the tape is only advanced when
it is accessed by the SC-3000; manual pausing of the tape is unnecessary for
multi-part loading or saving.

PicoDrive supports tape files in `WAV` and `bitstream` format.

### Gallery

Some images of demos and homebrew software:

| ![Titan Overdrive 2](https://github.com/irixxxx/picodrive/assets/31696370/02a4295b-ac9d-4114-bcd1-b5dd6e5930d0) | ![Raycast Demo](https://github.com/irixxxx/picodrive/assets/31696370/6e9c0bfe-49a9-45aa-bad7-544de065e388) | ![OpenLara](https://github.com/irixxxx/picodrive/assets/31696370/8a00002a-5c10-4d1d-a948-739bf978282a) |
| --- | --- | --- |
| [_MegaDrive: Titan Overdrive 2_](https://demozoo.org/productions/170767/) | [_MegaCD: RaycastDemo_](https://github.com/matteusbeus/RaycastDemo) | [_32X: OpenLara_](https://github.com/XProger/OpenLara/releases) |
|![Titan Overdrive 2](https://github.com/irixxxx/picodrive/assets/31696370/2e263e81-51c8-4daa-ab16-0b2cd5554f84)|![DMA David](https://github.com/irixxxx/picodrive/assets/31696370/fbbeac15-8665-4d3e-9729-d1f8c35e417a)|![Doom Resurrection](https://github.com/irixxxx/picodrive/assets/31696370/db7b7153-b917-4850-8442-a748c2fbb968)|
| [_MegaDrive: Titan Overdrive 2_](https://www.pouet.net/prod.php?which=69648) | [_MegaDrive: DMA David_](http://www.mode5.net/DMA_David.html) | [_32X: Doom Resurrection_](https://archive.org/details/doom-32x-all-versions) |

| ![Cheril Perils Classics](https://github.com/irixxxx/picodrive/assets/31696370/653914a4-9f90-45f8-bd91-56e784df7550) | ![Stygian Quest](https://github.com/irixxxx/picodrive/assets/31696370/8196801b-85c8-4d84-97e1-ae57ab3d577f) | ![Sword of Stone](https://github.com/irixxxx/picodrive/assets/31696370/3c4a8f40-dad6-4fa4-b188-46b428a4b8c6) |
| --- | --- | --- |
| [_SG-1000: Cheril Perils Classic_](https://www.smspower.org/Homebrew/CherilPerilsClassic-SG) | [_MasterSystem: Stygian Quest_](https://www.smspower.org/Homebrew/StygianQuest-SMS) | [_GameGear: The Sword of Stone_](https://www.smspower.org/Homebrew/SwordOfStone-GG) |
| ![Nyan Cat](https://github.com/irixxxx/picodrive/assets/31696370/6fe0d38b-549d-4faa-9351-b260a89dc745) | ![Anguna the Prison Dungeon](https://github.com/irixxxx/picodrive/assets/31696370/3264b962-7da2-4257-9ff7-1b509bd50cdf) | ![Turrican](https://github.com/irixxxx/picodrive/assets/31696370/c4eb2f2c-806e-4f4b-ac94-5c2cda82e962) |
| [_SG-1000: Nyan Cat_](https://www.smspower.org/Homebrew/NyanCat-SG) | [_MS: Anguna the Prison Dungeon_](https://www.smspower.org/Homebrew/AngunaThePrisonDungeon-SMS) | [_GameGear: Turrican_](https://www.smspower.org/Homebrew/GGTurrican-GG) |

### Compiling

For platforms where release builds are provided, the simplest method is to
use the release script `tools/release.sh`. See the script itself for details.
To create platform builds run the command:

```
tools/release.sh [version] [platforms...]
```

This will generate a file for each platform in the `release-[version]` directory.
A list of supported platforms can be found in the release script.

These commands should create an executable for a unixoid platform not included in the list:

```
configure --platform=generic
make
```

To compile PicoDrive as a libretro core, use this command:

```
make -f Makefile.libretro
```

### Helix MP3 decoder for ARM

For 32 bit ARM platforms, the optimized helix MP3 decoder can be used to play
MP3 audio files with CD games. Due to licensing issues, the helix source files
cannot be provided here; if you have obtained the sources legally, place them in
the `platform/common/helix` directory.

To compile the helix sources:

- Set the environment variable `CROSS_COMPILE` to your cross compiler prefix
(e.g. `arm-linux-gnueabi-`)
- Set the environment variable `LIBGCC` to your cross compiler's `libgcc.a`
(e.g. `/usr/lib/gcc-cross/arm-linux-gnueabi/4.7/libgcc.a`)
- Run the command:
```
make -C platform/common/helix CROSS_COMPILE=$CROSS_COMPILE LIBGCC=$LIBGCC
```
- Copy the resulting shared library named `${CROSS_COMPILE}helix_mp3.so` as
`libhelix.so` to the directory containing the PicoDrive binary on the target device.

In addition, helix support must be enabled in PicoDrive itself by compiling with:

```
make PLATFORM_MP3=1
```

This switch is enabled automatically for Gamepark Holdings devices (`gp2x`,
`caanoo` and `wiz`). Without installing `libhelix.so`, these devices will not play
MP3 audio.

### Installing

The release script produces packages or zip archives which have to be installed
manually on the target device. Usually this involves unpacking the archive or 
copying the package to a directory on either the internal device storage or an
SD card. Device-specific instructions can be found on the internet.


Send bug reports, fixes etc. to <derkub@gmail.com>
