# 32X gameplay on the R36SX

For the newer MIPS layout, see [d39i04 versus a fresh p3x001 run](d39i04.md).

These are short tests on a 900 MHz R36SX running X7 Game 0.6.0-rc4,
not uncapped core benchmarks. RetroArch scaled the picture for the screen,
played sound through the speaker and skipped frames automatically.
The optional PWM IRQ optimization was off. We compared the installed
**rc4** core with two builds of this fork:

* **r36r2**: [`a9192c46`](https://github.com/X7-Game/picodrive/commit/a9192c46f318d1446b8d681a87930bc081772cb3),
  `GIT_REVISION=-r36r2`.
* **p3x001**: [`6bdc7294`](https://github.com/X7-Game/picodrive/commit/6bdc7294f65ad4c090b439c7471eca9c34d76fae),
  `GIT_REVISION=-p3x001`.

## How to read the tables

* **rc4**, **r36r2** and **p3x001** show pictures drawn per second, with
  the total drawn in parentheses. We count pictures submitted to RetroArch,
  not LCD refreshes. A skipped frame repeats the last picture and does not
  count. A game can also draw identical pictures without skipping a frame.
* **Steps/s** and **Changed/s** are for **p3x001**. Steps include skipped
  frames. To estimate how often the picture changed we sampled every
  eighth pixel on every fourth line. We count the first picture as a
  change, and can miss small changes between samples.
* **Recoveries** lists ALSA underrun recovery calls in rc4 / r36r2 / p3x001
  order. Fewer is better. This is not a count of audible clicks.

## 900 steps per scene

Each scene covers about 15 seconds of game time at 60 steps/s, or 18
seconds at 50 steps/s for Darxide and Stellar Assault. For After Burner,
Star Wars and Golf we took the median of three runs per build, separately
for each measurement. The other games had one run per build.

| Game | rc4 | r36r2 | p3x001 | Steps/s | Changed/s | Recoveries |
|---|---:|---:|---:|---:|---:|---:|
| After Burner Complete | 18.57 (332) | 50.24 (760) | 53.86 (812) | 59.82 | 41.62 | 38 / 1 / 0 |
| Star Wars Arcade | 22.15 (430) | 48.27 (744) | 49.78 (756) | 59.12 | 42.80 | 57 / 5 / 3 |
| Mortal Kombat II | 37.58 (569) | 60.04 (900) | 59.98 (900) | 59.98 | 39.12 | 1 / 0 / 0 |
| Virtua Fighter | 36.56 (554) | 60.04 (900) | 59.89 (900) | 59.89 | 59.89 | 1 / 0 / 0 |
| Darxide | 43.75 (797) | 50.08 (900) | 50.08 (900) | 50.08 | 21.93 | 1 / 0 / 0 |
| Metal Head | 36.98 (559) | 60.04 (900) | 60.04 (900) | 60.04 | 15.81 | 1 / 0 / 0 |
| Kolibri | 38.43 (582) | 60.05 (900) | 60.04 (900) | 60.04 | 60.04 | 1 / 0 / 0 |
| Primal Rage | 41.15 (623) | 59.91 (900) | 59.98 (900) | 59.98 | 48.38 | 1 / 0 / 0 |
| Space Harrier | 29.83 (454) | 59.91 (900) | 60.05 (900) | 60.05 | 60.05 | 2 / 0 / 0 |
| Spider-Man - Web of Fire | 42.04 (633) | 60.05 (900) | 60.04 (900) | 60.04 | 48.17 | 0 / 0 / 0 |
| Motocross Championship | 57.72 (868) | 59.98 (900) | 59.91 (900) | 59.91 | 14.91 | 0 / 0 / 0 |
| Cosmic Carnage | 51.33 (825) | 60.04 (900) | 60.04 (900) | 60.04 | 25.48 | 11 / 0 / 0 |
| Virtua Racing Deluxe | 60.09 (900) | 60.04 (900) | 59.98 (900) | 59.98 | 19.93 | 0 / 0 / 0 |
| T-MEK | 59.84 (899) | 59.91 (900) | 60.04 (900) | 60.04 | 33.49 | 0 / 0 / 0 |
| Knuckles' Chaotix | 59.91 (900) | 60.05 (900) | 60.05 (900) | 60.05 | 58.04 | 0 / 0 / 0 |
| WWF WrestleMania - The Arcade Game | 59.79 (899) | 59.98 (900) | 60.04 (900) | 60.04 | 44.50 | 0 / 0 / 0 |
| BC Racers | 60.04 (900) | 59.98 (900) | 60.04 (900) | 60.04 | 29.55 | 0 / 0 / 0 |
| World Series Baseball | 59.96 (899) | 59.97 (900) | 60.03 (900) | 60.03 | 28.35 | 0 / 0 / 0 |
| RBI Baseball '95 | 60.02 (900) | 60.05 (900) | 60.04 (900) | 60.04 | 21.28 | 0 / 0 / 0 |
| FIFA Soccer 96 | 59.84 (898) | 60.04 (900) | 60.05 (900) | 60.05 | 17.08 | 0 / 0 / 0 |
| Zaxxon's Motherbase 2000 | 59.91 (900) | 60.04 (900) | 60.04 (900) | 60.04 | 31.42 | 0 / 0 / 0 |
| Star Trek - Starfleet Academy | 60.04 (900) | 60.05 (900) | 60.04 (900) | 60.04 | 32.62 | 0 / 0 / 0 |
| Pitfall - The Mayan Adventure | 59.91 (900) | 60.05 (900) | 59.98 (900) | 59.98 | 42.98 | 0 / 0 / 0 |
| Tempo | 59.91 (900) | 60.04 (900) | 60.04 (900) | 60.04 | 60.04 | 0 / 0 / 0 |
| WWF Raw | 59.91 (900) | 59.98 (900) | 60.04 (900) | 60.04 | 15.74 | 0 / 0 / 0 |
| NFL Quarterback Club | 60.04 (900) | 60.05 (900) | 59.98 (900) | 59.98 | 20.06 | 0 / 0 / 0 |
| Brutal - Above the Claw | 59.97 (900) | 59.91 (900) | 59.98 (900) | 59.98 | 47.92 | 0 / 0 / 0 |
| NBA Jam - Tournament Edition | 60.04 (900) | 60.05 (900) | 60.04 (900) | 60.04 | 60.04 | 0 / 0 / 0 |
| Toughman Contest | 60.04 (900) | 60.04 (900) | 60.04 (900) | 60.04 | 41.83 | 0 / 0 / 0 |
| Stellar Assault | 50.13 (900) | 50.13 (900) | 50.13 (900) | 50.13 | 30.08 | 0 / 0 / 0 |
| Doom | 60.04 (900) | 60.05 (900) | 60.05 (900) | 60.05 | 21.08 | 0 / 0 / 0 |
| Blackthorne | 60.04 (900) | 60.04 (900) | 60.04 (900) | 60.04 | 19.15 | 0 / 0 / 0 |
| Golf Magazine Presents | 59.49 (894) | 59.82 (899) | 59.89 (899) | 59.95 | 18.45 | 0 / 0 / 0 |

Summing one result per game (the median where repeated) gives 29,700
steps per build:

| Build | Pictures drawn | Skipped | Audio recoveries | Scenes with neither skips nor recoveries |
|---|---:|---:|---:|---:|
| rc4 | 26,115 (87.9%) | 3,585 | 114 | 16/33 |
| r36r2 | 29,403 (99.0%) | 297 | 6 | 30/33 |
| p3x001 | 29,467 (99.2%) | 233 | 3 | 30/33 |

Only Star Wars needed an audio recovery on p3x001. After Burner needed
none in any of its three runs. Both fork builds skipped one picture in
each Golf run.

Drawing every frame does not make the game itself update at 60 Hz.
For example, all three builds drew 900 pictures in Doom, but the sampled
picture changed only about 21 times per second on each build.

Compared with r36r2, the median draw rate rose by 7.2% in After Burner
and 3.1% in Star Wars. A higher average does not guarantee smoother
motion. The median longest stretch of consecutive skips fell from 27
to 19 steps in After Burner but **rose from 17 to 33** in Star Wars.
The three Star Wars runs had stretches of 44, 15 and 17 skips on r36r2
and 39, 31 and 33 on p3x001.

## 3,600 steps per scene

About a minute of game time. After Burner and Star Wars start earlier
in the action than in the short tests. We took the median of three runs
of each fork build for those games. The other five games extend their
short tests from the same starting point. All other measurements here,
including rc4, are from one run each.

| Game | rc4 | r36r2 | p3x001 | Steps/s | Changed/s | Recoveries |
|---|---:|---:|---:|---:|---:|---:|
| After Burner Complete | 19.57 (1407) | 53.24 (3210) | 55.19 (3324) | 59.75 | 45.01 | 160 / 3 / 2 |
| Star Wars Arcade | 18.80 (1304) | 52.54 (3197) | 54.95 (3333) | 59.44 | 48.09 | 124 / 11 / 6 |
| Virtua Fighter | 36.95 (2231) | 59.98 (3600) | 59.98 (3600) | 59.98 | 56.87 | 2 / 0 / 0 |
| Metal Head | 37.19 (2246) | 59.97 (3600) | 59.98 (3600) | 59.98 | 15.65 | 2 / 0 / 0 |
| Kolibri | 37.40 (2259) | 59.98 (3600) | 59.98 (3600) | 59.98 | 59.83 | 2 / 0 / 0 |
| Cosmic Carnage | 54.35 (3392) | 60.05 (3600) | 60.05 (3600) | 60.05 | 21.73 | 26 / 0 / 0 |
| Doom | 60.02 (3600) | 60.03 (3600) | 60.03 (3600) | 60.03 | 20.78 | 0 / 0 / 0 |

Across the seven scenes (25,200 steps per build):

| Build | Pictures drawn | Skipped | Audio recoveries | Scenes with neither skips nor recoveries |
|---|---:|---:|---:|---:|
| rc4 | 16,439 (65.2%) | 8,761 | 316 | 1/7 |
| r36r2 | 24,407 (96.9%) | 793 | 14 | 5/7 |
| p3x001 | 24,657 (97.8%) | 543 | 8 | 5/7 |

Compared with r36r2, p3x001 drew 3.7% more pictures per second in After
Burner and 4.6% more in Star Wars. Here the median longest stretch of
consecutive skips fell in both games, from 29 to 21 steps in After
Burner and from 42 to 25 in Star Wars. Both still needed audio
recoveries in every run.

## Method

We loaded the same state and sent the same sequence of controller inputs
to each build, including during 420 warm-up steps before timing. We divided
picture counts by elapsed time on the handheld. We inspected sample
pictures and compared replays with and without input under MIPS QEMU to
check that the selected scenes responded to the controller.

We ran all 40 scenes on p3x001. We retested r36r2 alongside p3x001 for
the repeated measurements. The other r36r2 runs and the rc4 results
are from the [earlier comparison](https://github.com/X7-Game/picodrive/blob/f0c10bdc8a6acedbfe8fc46b3b02db395fcdefb6/tools/32x-test/README.md).

We changed nine starting points from the uncapped tests to catch more
gameplay, and adjusted the inputs for Mortal Kombat II, Space Harrier
and Golf. The original Chaotix, NFL and Golf scenes showed no response
to input. The games can still reach a transition or finish a round.
These results describe the tested scenes, not entire games.

The core requested 128 ms of audio latency. For each reported run we
confirmed that ALSA accepted nonzero audio, PCM was running at 48 kHz and
the speaker amplifier was on with headphones unplugged. We counted calls
to `snd_pcm_recover` for `-EPIPE` during the timed steps, not during warm-up.
An underrun may also show up as a failed write; we did not count it twice.
The checks confirm the output path, not the sound quality.
