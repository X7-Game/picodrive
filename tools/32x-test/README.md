# 32X gameplay on the R36SX

These are short tests on a 900 MHz R36SX running X7 Game 0.6.0-rc4,
not uncapped core benchmarks. RetroArch scaled the picture for the screen,
played sound through the speaker and skipped frames automatically. The
cores were **rc4** (installed), **Before** (`95aeca8a`) and **New**
([`a9192c46`](https://github.com/X7-Game/picodrive/commit/a9192c46f318d1446b8d681a87930bc081772cb3),
built with `GIT_REVISION=-r36r2`). The optional PWM IRQ optimization was off.

## How to read the tables

* **rc4**, **Before** and **New** show pictures drawn per second, with
  the total drawn in parentheses. We count pictures submitted to RetroArch,
  not LCD refreshes. A skipped frame repeats the last picture and does not
  count. A game can also draw identical pictures without skipping a frame.
* **Steps/s** and **Changed/s** are for **New**. Steps include skipped
  frames. To estimate how often the picture changed we sampled every
  eighth pixel on every fourth line. We count the first picture as a
  change, and can miss small changes between samples.
* **Recoveries** lists ALSA underrun recovery calls in rc4 / Before / New
  order. Fewer is better. This is not a count of audible clicks.

## 900 steps per scene

Each scene covers about 15 seconds of game time at 60 steps/s, or 18
seconds at 50 steps/s for Darxide and Stellar Assault. For After Burner,
Star Wars and Golf we took the median of three runs per build, separately
for each measurement. The other games had one run per build.

| Game | rc4 | Before | New | Steps/s | Changed/s | Recoveries |
|---|---:|---:|---:|---:|---:|---:|
| After Burner Complete | 18.57 (332) | 41.56 (634) | 50.17 (758) | 59.56 | 39.82 | 38 / 3 / 1 |
| Star Wars Arcade | 22.15 (430) | 43.18 (679) | 48.42 (747) | 58.35 | 41.48 | 57 / 10 / 6 |
| Mortal Kombat II | 37.58 (569) | 60.04 (900) | 60.04 (900) | 60.04 | 39.16 | 1 / 0 / 0 |
| Virtua Fighter | 36.56 (554) | 59.91 (900) | 60.04 (900) | 60.04 | 60.04 | 1 / 0 / 0 |
| Darxide | 43.75 (797) | 50.08 (900) | 50.08 (900) | 50.08 | 21.93 | 1 / 0 / 0 |
| Metal Head | 36.98 (559) | 59.78 (898) | 60.04 (900) | 60.04 | 15.81 | 1 / 0 / 0 |
| Kolibri | 38.43 (582) | 59.91 (900) | 60.05 (900) | 60.05 | 60.05 | 1 / 0 / 0 |
| Primal Rage | 41.15 (623) | 60.05 (900) | 59.91 (900) | 59.91 | 48.33 | 1 / 0 / 0 |
| Space Harrier | 29.83 (454) | 60.04 (900) | 59.91 (900) | 59.91 | 59.91 | 2 / 0 / 0 |
| Spider-Man - Web of Fire | 42.04 (633) | 59.91 (900) | 60.05 (900) | 60.05 | 48.17 | 0 / 0 / 0 |
| Motocross Championship | 57.72 (868) | 59.98 (900) | 59.98 (900) | 59.98 | 14.93 | 0 / 0 / 0 |
| Cosmic Carnage | 51.33 (825) | 60.04 (900) | 60.04 (900) | 60.04 | 25.49 | 11 / 0 / 0 |
| Virtua Racing Deluxe | 60.09 (900) | 60.04 (900) | 60.04 (900) | 60.04 | 19.95 | 0 / 0 / 0 |
| T-MEK | 59.84 (899) | 60.05 (900) | 59.91 (900) | 59.91 | 33.42 | 0 / 0 / 0 |
| Knuckles' Chaotix | 59.91 (900) | 60.05 (900) | 60.05 (900) | 60.05 | 58.04 | 0 / 0 / 0 |
| WWF WrestleMania - The Arcade Game | 59.79 (899) | 59.91 (900) | 59.98 (900) | 59.98 | 44.45 | 0 / 0 / 0 |
| BC Racers | 60.04 (900) | 59.91 (900) | 59.98 (900) | 59.98 | 29.52 | 0 / 0 / 0 |
| World Series Baseball | 59.96 (899) | 59.97 (900) | 59.97 (900) | 59.97 | 28.32 | 0 / 0 / 0 |
| RBI Baseball '95 | 60.02 (900) | 60.05 (900) | 60.05 (900) | 60.05 | 21.28 | 0 / 0 / 0 |
| FIFA Soccer 96 | 59.84 (898) | 60.04 (900) | 60.04 (900) | 60.04 | 17.08 | 0 / 0 / 0 |
| Zaxxon's Motherbase 2000 | 59.91 (900) | 60.04 (900) | 60.04 (900) | 60.04 | 31.42 | 0 / 0 / 0 |
| Star Trek - Starfleet Academy | 60.04 (900) | 60.04 (900) | 60.05 (900) | 60.05 | 32.62 | 0 / 0 / 0 |
| Pitfall - The Mayan Adventure | 59.91 (900) | 60.05 (900) | 60.05 (900) | 60.05 | 43.03 | 0 / 0 / 0 |
| Tempo | 59.91 (900) | 60.05 (900) | 60.04 (900) | 60.04 | 60.04 | 0 / 0 / 0 |
| WWF Raw | 59.91 (900) | 60.04 (900) | 59.98 (900) | 59.98 | 15.73 | 0 / 0 / 0 |
| NFL Quarterback Club | 60.04 (900) | 59.98 (900) | 60.05 (900) | 60.05 | 20.08 | 0 / 0 / 0 |
| Brutal - Above the Claw | 59.97 (900) | 59.98 (900) | 59.91 (900) | 59.91 | 47.86 | 0 / 0 / 0 |
| NBA Jam - Tournament Edition | 60.04 (900) | 60.05 (900) | 60.05 (900) | 60.05 | 60.05 | 0 / 0 / 0 |
| Toughman Contest | 60.04 (900) | 59.98 (900) | 60.04 (900) | 60.04 | 41.83 | 0 / 0 / 0 |
| Stellar Assault | 50.13 (900) | 50.13 (900) | 50.13 (900) | 50.13 | 30.08 | 0 / 0 / 0 |
| Doom | 60.04 (900) | 60.04 (900) | 60.05 (900) | 60.05 | 21.08 | 0 / 0 / 0 |
| Blackthorne | 60.04 (900) | 60.04 (900) | 60.04 (900) | 60.04 | 19.15 | 0 / 0 / 0 |
| Golf Magazine Presents | 59.49 (894) | 59.93 (900) | 59.88 (899) | 59.89 | 18.43 | 0 / 0 / 0 |

Summing one result per game (the median where repeated) gives 29,700
steps per build:

| Build | Pictures drawn | Skipped | Audio recoveries | Scenes with neither skips nor recoveries |
|---|---:|---:|---:|---:|
| rc4 | 26,115 (87.9%) | 3,585 | 114 | 16/33 |
| Before | 29,211 (98.4%) | 489 | 13 | 30/33 |
| New | 29,404 (99.0%) | 296 | 7 | 30/33 |

Both fork builds completed 31 of 33 scenes without an audio recovery,
up from 23 on rc4. The new build drew two more pictures in Metal Head,
but missed one in two of the three Golf runs.

Drawing every frame does not make the game itself update at 60 Hz.
For example, all three builds drew 900 pictures in Doom, but the sampled
picture changed only about 21 times per second on each build.

The new build drew 754–766 pictures in After Burner and 731–748 in
Star Wars. Compared with `95aeca8a`, the median draw rate rose by 21%
and 12%, respectively. The longest stretches of consecutive skips were
39 steps in After Burner and 25 in Star Wars. Recovery counts ranged
from 0 to 1 and 5 to 6, respectively.

## 3,600 steps per scene

One run per build, about a minute of game time. After Burner and Star Wars
start earlier in the action than in the short tests. The other five extend
their short tests from the same starting point.

| Game | rc4 | Before | New | Steps/s | Changed/s | Recoveries |
|---|---:|---:|---:|---:|---:|---:|
| After Burner Complete | 19.57 (1407) | 46.55 (2826) | 52.95 (3203) | 59.51 | 42.60 | 160 / 9 / 6 |
| Star Wars Arcade | 18.80 (1304) | 44.84 (2788) | 53.49 (3261) | 59.05 | 46.49 | 124 / 29 / 13 |
| Virtua Fighter | 36.95 (2231) | 59.98 (3600) | 59.98 (3600) | 59.98 | 56.87 | 2 / 0 / 0 |
| Metal Head | 37.19 (2246) | 59.98 (3600) | 59.97 (3600) | 59.97 | 15.64 | 2 / 0 / 0 |
| Kolibri | 37.40 (2259) | 59.98 (3600) | 59.98 (3600) | 59.98 | 59.83 | 2 / 0 / 0 |
| Cosmic Carnage | 54.35 (3392) | 60.03 (3600) | 60.05 (3600) | 60.05 | 21.73 | 26 / 0 / 0 |
| Doom | 60.02 (3600) | 60.05 (3600) | 60.03 (3600) | 60.03 | 20.78 | 0 / 0 / 0 |

Both fork builds drew all 3,600 pictures without a recovery in five
games. On rc4 only Doom did. Compared with `95aeca8a`, the new build
drew 14% more pictures per second in After Burner and 19% more in Star
Wars. The improvement was not uniform: the longest stretch of skipped
frames fell from 59 to 31 steps in After Burner but rose from 30 to 46
in Star Wars.

## Method

We loaded the same state and sent the same sequence of controller inputs
to each build, including during 420 warm-up steps before timing. We divided
picture counts by elapsed time on the handheld. We inspected sample
pictures and compared replays with and without input under MIPS QEMU to
check that the selected scenes responded to the controller.

We changed nine starting points from the uncapped tests to catch more
gameplay, and adjusted the inputs for Mortal Kombat II, Space Harrier
and Golf. The original Chaotix, NFL and Golf scenes showed no response
to input. In the original 33 windows with sound on, 17 / 30 / 31 scenes
had no skips or recoveries on rc4 / Before / New. The games can still
reach a transition or finish a round. These results describe the tested
scenes, not entire games.

The core requested 128 ms of audio latency. For each reported run we
confirmed that ALSA accepted nonzero audio, PCM was running at 48 kHz and
the speaker amplifier was on with headphones unplugged. We counted calls
to `snd_pcm_recover` for `-EPIPE` during the timed steps, not during warm-up.
An underrun may also show up as a failed write; we did not count it twice.
The checks confirm the output path, not the sound quality.

Two extra Star Wars runs on `95aeca8a` submitted 659 and 674 pictures and
had nine recoveries each, but PCM and the speaker amplifier were idle at
the only status check. We excluded those two runs from the medians.
Including them would give 674 pictures and nine recovery calls for
`95aeca8a` instead of 679 and ten.
Subsequent runs rechecked the output if it was idle at the first sample,
without pausing the timer or resetting the recovery counters.
