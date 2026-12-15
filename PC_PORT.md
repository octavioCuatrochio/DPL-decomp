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

## Status (2026-12-12)
- **P0 done**: `dpl_pc` links (1102 game files + generated glue), zero undefined symbols.
- **P1 done**: the 453 PS2 static constructors run, `InitPlatform` / framework / `CDriver4::StartGame` /
  front-end start-up run, and `IFramework::Run` loops.
- **P2 done**: levels load (models, textures, physics, life events); the first mission is playable.
- **P3 mostly done**: native GL renderer (`pc/render/`): VU1 programs (D4DL, DLC, CAR/D4CAR/D4SCAR env map, D4PED
  skinning) decoded to GL meshes and lit in GLSL, GS texture formats/CLUTs, 2D (sprites, strips, fonts), particles,
  shadow volumes, fog, lighting buffer, post passes (motion/zoom blur, trippy), movies (IPU). Open: whether the GS
  frame alpha written by ordinary texture-pass draws must be tracked for DATE (the sea sparkles' mask).
- **P4 done (to verify further)**: SDL3 pad/keyboard (`platform/input.cpp`), SPU2 emulation with reverb mixed to
  SDL audio (`platform/spu2.cpp`, `iop.cpp`), memory card as files (`platform/memcard.cpp`), PSS movies via the
  IPU decoder. Verified: menus, tutorial, driving, on-foot, arrest/busted screen.
- **P5 in progress**: `DPL_PC_FIXED_TIME` runs replay bit-exactly (host TSC / host fds / glibc rand / driver
  allocations removed from game state). 2026-12-12: frame alpha kept as on the PS2 (DATE draws such as the sea
  sparkles test it), car env-map passes routed to the lighting buffer / frame as GeometryChain::init does, F12
  screenshot key. Waiting on user checks: car shading, sparkles over water. Not started (on hold): Windows build.

Debug env (all off by default): `DPL_PC_PRESS` (scripted pad), `DPL_PC_SHOT`, `DPL_PC_EXIT_AFTER`,
`DPL_PC_DUMP_DRAWS=frame`, `DPL_PC_DUMP_TEX=dir`, `DPL_PC_HASH_ARENA=1|portable`, `DPL_PC_HASH_FROM=frame`, `DPL_PC_DUMP_ARENA=frame`,
`DPL_PC_TRACE_{CAR,CARS,PEDS,COP0,EXACT}`, `DPL_PC_SHOW_{NORMALS,FRAME_ALPHA,STENCIL}`, `DPL_PC_CAR_PASS=lit|env`,
`DPL_PC_NO_PARTICLES`, `DPL_PC_NO_AUDIO`, `DPL_PC_TELEPORT=frame:x:y:z[;...]` (the pause map's teleport: stresses
streaming), `DPL_PC_TRACE_BIN=n` (call stack of the first sprite draws in bin n), `DPL_PC_TRACE_VERTS=n` (call stack of the first models with n vertices), `DPL_PC_DEPTH_PROBE=frame:x:y` (depth and colour of one screenshot pixel after every 2D/3D draw that changes it), `DPL_PC_PED_BONES=frame` (ped skinning: bone ranges, skinned height, skeleton bind pose), `DPL_PC_PED_NODEPTH`, `DPL_PC_CHECK_NORMALS` (car / world
normal statistics). F12 saves `shot_<frame>.png` in the game folder.

Fast test runs: `DPL_PC_FAST_UNTIL=N` skips the host-side work of frames before N (no window, no GL, no draw
recording, no audio device output; the game, the IOP / SPU2 emulation and everything the game sees run as before:
arena hashes identical); screenshots only from N on. Snapshots (`pc/rt/pc_snapshot.cpp`; needs `DPL_PC_FIXED_TIME`):
`DPL_PC_SNAPSHOT_SAVE=frame:path` writes the game state at the top of the game loop the first time after that frame;
`DPL_PC_SNAPSHOT_LOAD=path` starts the game from it (the frame counter, the clock and `DPL_PC_PRESS`'s absolute frame
numbers carry on). A snapshot is the game arena, the scratchpad, the game's globals / statics (by symbol), the PS2
image sections and the pc/ modules' state (IOP, SPU2, SDK, memory card contents, pending draw lists). It loads in a
rebuilt executable (src/ or pc/ edited, code added): the image is laid out for it (`pc/CMakeLists.txt`, "Image
layout"): the game's .data/.bss sit at fixed low addresses (0x100000 / 0x110000; the game keeps pointers to its
globals in 32-bit fields, PS2 renderer data and `dpl_ptr32`, which cannot be told from integers), the text segment
(code, .rodata, vtables) far above at 0x7a000000 with 80 MB of room, and the PS2 image's section copies (targets of
32-bit DMA-tag addresses) at a fixed 0x40000 (`pc_rt.cpp`). 8-byte pointers into the text segment are saved as
symbol + offset (a function's entry; inside a data object, 4-aligned) or as string literal text (also the tail of a
merged string) and found again by name / text; values in that range that are none of these stay as they are (in
0x7a......, packed game data rarely looks like an address: the old 7-20 MB range corrupted vertex data this way).
Not relocated: 32-bit fields holding code addresses (the game allocators' records of their callers' return
addresses, values derived from code addresses: in the check below they changed nothing in the screenshots or the
rest of the game state; the save lists the 32-bit function entries it finds). The load stops when game data moved
(a static added or resized in src/ or a game header moves the later ones; pc/ statics come after the game's and do
not; `DPL_PC_SNAPSHOT_FORCE=1` goes on anyway, not exact). Load messages
list what did not restore (symbols gone or resized, new statics at their start-up value). Checked 2026-12-13: a
snapshot loaded in a build with 1 MB more code (everything in the text segment moved) gives the saving run's
`DPL_PC_HASH_ARENA=portable` hashes for 295 frames and the same screenshots. `DPL_PC_HASH_ARENA=portable` hashes
relocated words by what they point at, values in the text segment's range as a constant (slow: `DPL_PC_HASH_FROM=N`
hashes from frame N on; `DPL_PC_HASH_BLOCKS=file` / `DPL_PC_HASH_WORDS=hexaddr` list each block's hash / one block's
hashed values). The recorder build (`-DDPL_PC_RECORD=ON`, arena at 0x1a00000) saves and loads its own snapshots
(not the normal build's, nor the other way round: the arena base differs).
Ready-made ones: `pc/snapshots/` (README). For the arena to depend on the game alone (not on the press script's
length, drawing, debug variables): PC-side allocations never use it (`pcrt::SysHeapScope`, `pc/rt/sys_alloc.h`), and
the game runs on its own stack at a fixed address (`pc_rt.cpp`; the game keeps stack addresses in its memory), the
vsync handler at the same depth in drawn and fast frames. Debug: `DPL_PC_SNAPSHOT_SITES=1` (on save: arena blocks
allocated from PC / std:: code), `DPL_PC_SNAPSHOT_DUMP=dir` (arena / data / scratchpad as saved and as loaded, to
diff), `DPL_PC_SNAPSHOT_DEBUG=1` (the game loop's stack pointer at save and resume).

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
| Sony SDK (`ps2_sdk.h`) | `pc/platform/sdk.cpp`: virtual CD over the disc folder (IMG + IM0 contiguous; only ISO 9660 names, A-Z 0-9 _ and one dot: host files in the folder such as `arena_N.bin` / `shot_N.png` would shift the sector numbers the game keeps), sifdev files, IOP heap, RPC binds, stubs |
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
