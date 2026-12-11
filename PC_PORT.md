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

## Build and run
```
cmake -S pc -B pc/build -G Ninja -DCMAKE_CXX_COMPILER=clang++ && ninja -C pc/build
cd "<disc folder>" && /path/to/pc/build/dpl_pc        # DPL_PS2_ELF / DPL_DISC_DIR override the defaults
```
Env: `DPL_PC_VERBOSE=1` (start-up and SDK stub log), `DPL_PC_TRACE_CD=1` (every disc read).

## Status (2026-12-11)
- **P0 done**: `dpl_pc` links (1102 game files + generated glue), zero undefined symbols.
- **P1 done**: the 453 PS2 static constructors run, `InitPlatform` / framework / `CDriver4::StartGame` /
  front-end start-up run, and `IFramework::Run` loops (headless, nothing drawn yet).

How the PC build stands in for the PS2 (all in `pc/`, nothing in `src/` bodies):
| PS2 | PC build |
|---|---|
| ELF `.data`/`.sdata`/`.rodata` | `pc/rt/pc_rt.cpp` copies each global's PS2 bytes into the PC global (tester type tables, `marshal_in`), pointers relocated to PC globals / functions / image copies |
| `_start` → `HeapInitPS2` → `main` → `__main` (`__CTOR_LIST__`) | PC `main`: heap, then the PS2 constructor list in gcc2 order (PS2 address → PC function via `dpl_all_fns`), then the game's `main` (`-Dmain=dpl_ps2_main`) |
| class-typed globals constructed by the PS2 constructors | raw storage (`pc/gen/globals_pc.cpp`), no C++ construction |
| functions nobody ports | weak traps naming the function (`pc/gen/pc_glue.cpp`, from the tester's mocks) |
| `IChunkDataReceiverTemplate<IChunkDataModule>` methods | real bodies (shared template instance, 4 one-liners) |
| STL template instances (52 called) | `pc/stl/sgi_algo.h` (SGI STL 2.95 algorithms) + `pc/gen/stl_instances.cpp` with the inlined functors |
| EE scratchpad 0x70000000 | mapped at 0x70000000 (32-bit scratchpad addresses kept in ints work) |
| big/small heap (`HeapBig`/`HeapSmall`/`HeapPS2`) | `pc/rt/pc_alloc.cpp` (their headers mix PC sizeof with PS2 literals); malloc & co. of game objects wrapped onto it (`--wrap`), 2x+64 slack per block |
| Sony SDK (`ps2_sdk.h`) | `pc/platform/sdk.cpp`: virtual CD over the disc folder (IMG + IM0 contiguous), sifdev files, IOP heap, RPC binds, stubs |
| EE / GS registers (`ps2_hw.h`) | `pc/platform/hw.cpp`: DMA completes at once, GS CSR signal/finish/field |

Lesson: a PS2 busy-wait on a value nothing changes (`while (sceSifSyncIop() == 0);`, `while (CHCR & STR);`) is an
infinite loop without side effects: undefined behaviour, and clang deletes everything after it. Every polled SDK
call / register must report completion in the PC layer.

## Milestones
**P0. It links.** `pc/` build (CMake + Ninja) compiling `src/**` with the PC flags, plus the three generated files
above. Exit: `dpl_pc` links with zero undefined symbols; `main` runs until the first missing platform call.

**P1. It boots.** PS2 SDK calls the game makes at start-up (`sce*`, `sif*`, IOP module loads, CD/FS) become a
host layer (`pc/platform/`): `cdrom0:` paths → the disc folder; `DRIVER4.IMG` streaming through `CFilePS2`;
threads/semaphores → host; VSync/timers → host clock. Exit: the framework reaches the front-end state loop
with rendering and sound stubbed (logged, not drawn).

**P2. Memory and data.** PS2 data blobs with 32-bit offsets (`ps2_data.h`), the renderer's PS2-stride walks,
alignment assumptions, 32 MB heap layout. Exit: a level loads (models, textures, physics, life events) headless.

**P3. Native OpenGL renderer.** The PS2_Renderer layer (PS2Renderer / PS2Viewport / Model / SubModel / Tsc /
materials) is re-implemented natively in OpenGL 3.3 core: the game's model, texture and material data are
decoded once into GL buffers/textures (GS PSMT8/PSMT4 + CLUT unswizzle, PS2 strip/packet geometry → indexed
meshes) and drawn with GLSL shaders that reproduce the VU1 lighting/fog/shadow paths. No GS/VIF/DMA packet
emulation: the game-facing interfaces (`IRenderer`, `IViewport_Draw`, `IModelContainer`...) get a GL
implementation behind the same signatures. Exit: front end and in-game world drawn.

**P4. Input, audio, video, saves.** Pad → SDL gamepad/keyboard; IOP sound (`SOUND.IRX` RPC, VAG ADPCM) → SDL
audio mixer; PSS movies → ffmpeg; memory card → files. Exit: playable.

**P5. Hardening.** Run the tester's replay/regression against the PC build's game logic, fix 64-bit issues
found in play, Windows build.

## Rules
- Game files in `src/` keep behaviour-exactness: PC-only code goes in `pc/` (platform layer, generated glue),
  never into `src/` function bodies. A `src/` fix found while bringing the game up must keep the tester green.
- PS2-only functions (`PS2_STUB`) are reimplemented in `pc/platform/` behind the same signature, not edited in place.
