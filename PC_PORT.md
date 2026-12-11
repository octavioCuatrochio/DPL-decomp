# Standalone PC build of the decomp

Goal: the 1105 ported files (`src/`) built and linked as one native program that runs Driver: Parallel Lines
from the PS2 disc data (`DRIVER4.IMG` / `DRIVER4.IM0`), with the PS2 platform layer replaced by PC backends.
The behaviour tester (`tools/difftest-rs`) stays the reference for game logic; this build must not change
behaviour, only supply what the PS2 hardware / SDK / linker supplied.

Target: Linux x86-64 first (clang, the same `dpl.h`), SDL3 for window/input/audio, OpenGL 3.3 core for
rendering. Windows later through the same code (llvm-mingw).

## Starting point (measured 2026-12-11)
All 1105 files compile; linking every per-file object together leaves **1936 undefined symbols**:

| What | Count | Fix |
|---|---|---|
| globals (data) | 1241 | generated `pc/gen/globals.cpp`: the PS2 initial bytes from the ELF `.data`/`.rodata`, converted to the PC layout from `layout.json`, pointers relocated to PC globals / functions / string literals |
| interface virtuals (pure on the PS2: `virtual` but not `= 0` in dpl.h) | 613 | generated `pc/gen/pure.cpp`: a trapping body per method (`dpl_pure_virtual("I::m")`) |
| vtable / typeinfo of classes whose key function is one of the above | 24 / 163 | resolved by `pure.cpp` |
| STL algorithm instantiations (`find_*`, `count_*`, `for_each_*`) | 40 | `pc/stl_instances.cpp` |
| tester instrumentation (`dpl::call_*`) | 12 | no-op in the PC build |
| libc / libm | 79 | host |

Entry: `main` (`Projects/Hamster/02.28_d4/Hamster/Main/PS2/main_PS2.cpp`, 0x2bfc88).

## Milestones
**P0. It links.** `pc/` build (CMake + Ninja) compiling `src/**` with the PC flags, plus the three generated files
above. Exit: `dpl_pc` links with zero undefined symbols; `main` runs until the first missing platform call.

**P1. It boots.** PS2 SDK calls the game makes at start-up (`sce*`, `sif*`, IOP module loads, CD/FS) become a
host layer (`pc/platform/`): `cdrom0:` paths → the disc folder; `DRIVER4.IMG` streaming through `CFilePS2`;
threads/semaphores → host; VSync/timers → host clock. Exit: the framework reaches the front-end state loop
with rendering and sound stubbed (logged, not drawn).

**P2. Memory and data.** PS2 data blobs with 32-bit offsets (`ps2_data.h`), the renderer's PS2-stride walks,
alignment assumptions, 32 MB heap layout. Exit: a level loads (models, textures, physics, life events) headless.

**P3. Renderer.** Replace PS2_Renderer's GS/VIF/DMA output with a GL backend: decode the VIF packets and
GS registers the game builds (textures: GS PSMT8/4 + CLUT swizzles; geometry: VU1 microcode semantics
reimplemented on the CPU/GPU). Exit: front end and in-game world drawn.

**P4. Input, audio, video, saves.** Pad → SDL gamepad/keyboard; IOP sound (`SOUND.IRX` RPC, VAG ADPCM) → SDL
audio mixer; PSS movies → ffmpeg; memory card → files. Exit: playable.

**P5. Hardening.** Run the tester's replay/regression against the PC build's game logic, fix 64-bit issues
found in play, Windows build.

## Rules
- Game files in `src/` keep behaviour-exactness: PC-only code goes in `pc/` (platform layer, generated glue),
  never into `src/` function bodies. A `src/` fix found while bringing the game up must keep the tester green.
- PS2-only functions (`PS2_STUB`) are reimplemented in `pc/platform/` behind the same signature, not edited in place.
