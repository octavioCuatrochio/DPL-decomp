# Play scenarios (scripted input runs for real-input testing and coverage)

Each `NAME.press` is a scripted pad input for `DPL_PC_PRESS`, written one press per line (`frame:button[:frames]`, the
frame is absolute, the default is 6 frames; button names are in pc/platform/input.cpp). The header lines say how to run it:

| Header | Meaning |
|---|---|
| `# snapshot: X.snap` | start from pc/snapshots/X.snap (`none`: start from boot) |
| `# start: N` | first frame actually played (the snapshot's resume frame) |
| `# exit: N` | `DPL_PC_EXIT_AFTER` |
| `# memcard: cards/X` | copy this memory card folder first and run on the copy (the game writes to it) |

The presses before the snapshot frame are kept, so every scenario can also be played from boot without its
snapshot. All of them were made and checked with `DPL_PC_FIXED_TIME=1` (deterministic) and a fresh, empty memory card
unless a `memcard:` line is present.

```
pc/scenarios/run.sh NAME [VAR=VALUE ...]     # e.g. DPL_PC_SHOT=8000,9000  DPL_PC_COVERAGE_OUT=/tmp/cov.txt
DPL_PC_EXE=pc/build-cov/dpl_pc pc/scenarios/run.sh NAME DPL_PC_COVERAGE_OUT=$PWD/raw_NAME.txt   # coverage
```
Snapshots made by pc/build also load in pc/build-cov (same data layout); the recorder build needs its own (`rec_*`).

## Scenarios

New functions are measured against work/coverage/merged.tsv before these runs (scenarios a and b): see
work/coverage/README.md for the numbers.

| Scenario | Start | Frames | What it reaches (checked on screenshots) |
|---|---|---|---|
| pause_menus | drive_7000 | 7005-10000 | pause map + help page, Settings (Controls, Game, Display, Audio, Cheats lists), Stats, Extras, Profiles, Development Options (Renderer / Game), Restart > YES: the mission reloads (intro cutscene) |
| drive_rampage | drive_7000 | 7005-10000 | 3000 frames of full throttle with steering, handbrake, reversing, R1: crashes, car damage and smoke, pedestrians, a cop pursuit (red radar), "You lost the cops" |
| foot_busted | foot_7500 | 7505-9200 | on foot: punch, jump, crouch, L1/R1/L2/R2 near a cop, who arrests the player (busted); mission-failed menu > Restart: the mission reloads |
| car_reenter | foot_7500 | 7505-8350 | walks back to the car, triangle: door opens, gets in, drives off |
| profile_save | boot | 0-4000 | empty card: "create a profile?" YES, name entry (AAAAA), Setup screen, autosave notice, "Save Successful", intro cutscenes. Its card is kept as cards/profile_AAAAA |
| profile_load | boot + cards/profile_AAAAA | 0-2500 | Load Profile list, AAAAA, "Are you sure?" YES, "Loading...", "Load Successful", intro, first mission start |
| quit_to_devmenu | drive_7000 | 7005-8500 | pause > Quit Game > YES: the game state is torn down and the review build's Development front end appears (Debug Options, FMV Preview, Level Select); Game debug page; the level list scrolled through all 43 levels |
| nyc2006_freeroam | devmenu_7380 | 7384-11500 | Level Select > 0 "NYC Now": the 2006 city in daytime, free roam on foot, draws a gun and shoots |
| mission_gunman | devmenu_7380 | 7384-11500 | level 8 "1.3 Gunman" (1978): on foot in an industrial yard, gun-tutorial objective |
| mission_hotwheels | devmenu_7380 | 7384-11500 | level 10 "1.4 Hot Wheels" (1978, daytime): on foot in a busy shopping street, objective marker |
| mission_gatecrasher | devmenu_7380 | 7384-11500 | level 33 "11.1 Gate Crasher" (2006): on foot by the river, phone message, shoots at cars |

`devmenu_7380.snap` (pc/snapshots) is the Development front end. It was saved at frame 7384 from drive_7000.snap with
the presses of quit_to_devmenu up to frame 7220 (pause > Quit Game > YES). Level Select starts on "1 - NYC Then"; the
mission scenarios move to their level with right/left presses (the list wraps around 0..42), go down to Start Game and
press cross. The list:

0 NYC Now, 1 NYC Then, 2 NYC Now - No Missions, 3 NYC Now - No Cops, 4 NYC Then - No Missions, 5 NYC Then - No Cops,
6 1.1 Nickel and Dime, 7 1.2 Wheelman, 8 1.3 Gunman, 9 1.35 Pay Ray, 10 1.4 Hot Wheels, 11 2.1 Bread Run/Pot 2,
12 M 2.2 Last Chance, 13 2.3 Repoman, 14 3.1 Rosalita/Pot3, 15 3.2 Circuit Breaker, 16 4.1 Paddy Wagon/Pot4,
17 4.2 Turning the Screw, 18 4.3 Jail Break, 19 5.1 Air Mail/POT5, 20 6.3 GiftWrapped, 21 7.1 Kidnap/POT7, 22 7.2 Ransom,
23 8.1 The Mexican, 24 8.2 TailGate, 25 9.2 Gauntlet, 26 9.3 Riding Shotgun, 27 9.4 Candy, 28 9.5 Attack 1/Pot9,
29 10.2 Ram Raider, 30 10.3 Rush Hour, 31 10.4 Slink, 32 10.5 Attack2/Pot 10, 33 11.1 Gate Crasher, 34 11.3 Bishop,
35 11.4 Attack3/Pot 11, 36 12.1 Homewrecker/Pot 12, 37 12.3 Bear Cage, 38 12.4 Corrigan, 39 Incidentals Then,
40 Incidentals Now, 41 Demo, 42 Vehicle Test-Then.

The after-intro part of the mission scenarios is a generic 6-step pattern repeated every 150 frames (cross held,
steering, square, circle, R1). In a car this drives; on foot it walks, aims and shoots. Mission objectives are not
played through.

## Notes
- Pause > Era Change > YES also ends in the Development front end in this build, like Quit Game, so it has no scenario
  of its own.
- The "Complete Mission" debug option (Game page) is read by no code in this build, on the PS2 too: it does nothing.
- The Renderer debug page shows only "0" rows: PS2Renderer::getNumberDebugOptions returns 0 in the PS2 code too.
- When writing press lists in zsh, write `${f}:triangle`, not `$f:triangle`: zsh reads `:t`, `:r`, `:h`, `:e` after a
  variable as modifiers.
