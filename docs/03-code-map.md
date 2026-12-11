# 3. Code map

Functions **with addresses** (13,357), grouped by original source path
(`z:/Projects/<project>/...`; `Driver4` split by its first folder).
Code bytes = sum of function sizes.

| Subsystem | Functions | Code bytes | Share |
|---|---:|---:|---:|
| SDK / libgcc / newlib / libio | 2,211 | 465,200 | 15.7% |
| Driver4/Simulation | 1,406 | 451,668 | 15.3% |
| Driver4/Ai | 868 | 350,576 | 11.9% |
| Driver4/Life | 2,029 | 333,532 | 11.3% |
| Vehicles | 1,390 | 293,936 | 9.9% |
| Hamster | 2,363 | 280,544 | 9.5% |
| PlatformCore | 405 | 145,384 | 4.9% |
| Driver4/Sfx | 396 | 113,040 | 3.8% |
| Driver4/GameState | 194 | 92,884 | 3.1% |
| Driver4/Visuals | 155 | 54,376 | 1.8% |
| Driver4/Menu | 282 | 53,760 | 1.8% |
| Ai (shared library) | 251 | 51,360 | 1.7% |
| Driver4/Overlays | 210 | 49,632 | 1.7% |
| Driver4/Spooling | 247 | 48,060 | 1.6% |
| Driver4/Data | 214 | 36,664 | 1.2% |
| Driver4/MemoryCard | 73 | 28,908 | 1.0% |
| Driver4/Settings | 69 | 19,860 | 0.7% |
| Driver4/MainState | 60 | 12,196 | 0.4% |
| Maths | 41 | 10,880 | 0.4% |
| Shared-All | 43 | 9,480 | 0.3% |
| Driver4/Attractor | 122 | 9,080 | 0.3% |
| Animation | 78 | 6,620 | 0.2% |
| Shared-D4 | 26 | 6,440 | 0.2% |
| Driver4/InitialisationData | 68 | 5,832 | 0.2% |
| Fundamental | 49 | 5,596 | 0.2% |
| Driver4/DevelopmentCode | 15 | 3,768 | 0.1% |
| (smaller groups) | | | <0.1% each |

About 16% of the code is SDK/compiler runtime that doesn't need decompiling
(Sony libraries, libgcc, newlib).

## Notable areas (by source folder, number of files)

- **`Driver4/Life/`** (~220 files, 141 in `Life/Nodes`, plus `FrameWork`, `Actors`, `Instances`, `Ai`):
  appears to be the mission/scripting system (node graph).
- **AI**: `Ai/NewCopCarAI` (33), `Ai/FelonySystem` (14, wanted/heat logic),
  `AIPedestrian`, `Civilian`, `Cop`; plus the shared `Projects/Ai/Dev` library (27).
- **Simulation**: `Characters` (21), `Audio` (24), `LitterManager`, `Fragments`,
  `InputMap`, `Vehicle`, `StaticInstances`, `AnimatedObjects`.
- **`Projects/Vehicles/Dev`** (29): vehicle handling (`CCarHandling`, `CVehicle`, …).
- **`Projects/Hamster`** (`02.28_d4` drop) and `Projects/Physics`: physics middleware
  (`PH*` types, `physics::line_test`, broadphase).
- **`PlatformCore/Ps2`** (38): PS2 renderer, VU microcode glue, low-level platform code.
- **Visuals/Camera** (29), **Sfx** + particle effects, **Menu**, **Frontend**, **Spooling** (streaming).
- **Developer-only**: `DevelopmentCode/DebugMenus`, `Network/GameObjects`,
  `MemoryCard/Pc` and `MemoryCard/Xbox` (cross-platform code compiled in).

Look anything up in `symbols/functions.csv` (by source file) or browse
`src/Projects/...`.
