# 7. Roadmap

## Why this build is a big shortcut

On a normal PS2 decomp, most early time goes into finding function boundaries,
naming things and working out struct layouts. Here those are mostly given:

- Names, sizes, signatures, parameters and locals for ~13k functions.
- ~6,000 struct/class layouts with field offsets.
- Original file layout (956 translation units), so you can split the binary
  per file without guessing.
- Line tables (213k entries) give statement order and show inlining.

## Decision (2026-12-05)

**Goal: a PC port, as fast as possible, through a hand decomp of this PS2 build
(option 3, non-matching).** Other options considered and set aside: using these
symbols to annotate the 2007 PC executable (option 1), and static recompilation
of the PS2 ELF (option 2).

Speed-up strategy: **triage every source file by how cleanly it decompiles**,
and auto-convert the clean, platform-independent files first. Messy or
PS2-hardware files get queued for manual work or for the platform layer.
See [09-triage.md](09-triage.md).

## Two kinds of decomp

### A. Non-matching (functionally equivalent C++, e.g. for a PC port or mods)

Fastest path.

1. Finish Ghidra analysis → export bodies → fill `src/` (see [06](06-source-skeleton.md)).
2. Clean up per subsystem, starting with self-contained ones (FelonySystem,
   Settings, Menu, Data) before Simulation/Life.
3. Replace `PlatformCore/Ps2` (renderer, VU, DMA) and the IOP sound stack with
   PC equivalents. This is rewriting, not decompiling.
4. Unpack `DRIVER4.IMG` to get data (and any overlay code) to test with.

### B. Matching (recompiles to identical bytes)

Slower, still much faster than without symbols.

1. **Identify the compiler and flags exactly** ([04-toolchain.md](04-toolchain.md)). Nothing else can start until this is done.
2. Set up a split/build/diff project (e.g. splat-style config generated from
   `symbols/sources.txt` + `functions.csv`, with per-function asm diffing).
3. Match file by file. The SDK/libgcc/newlib parts (~16% of code) can be
   linked from originals or matched first as a toolchain check.

## Open tasks

Done:
- [x] Ghidra auto-analysis with all symbols, plus the fix pipeline (8 rounds).
- [x] Function bodies exported (`work/round8/FUNCTIONS.txt`).
- [x] Per-file triage (`work/round8/triage_files.csv`).
- [x] Decided: non-matching decomp for a PC port (A), clean files first.

Open (details in [09-status.md](09-status.md)):
- [ ] Round 8 timeouts (11 functions, `__vec128` slot types): find the decompiler
      loop, or leave `__vec128` slots untyped in `FixVtables.java`.
- [ ] Run round 9 (staged: template vtables, physics structs from locals,
      20 MMI ops, small-struct returns) and compare with round 8.
- [ ] Remaining `in_*` causes: upper half of `v0_qw`, 128-bit registers across calls.
- [ ] 23 jump tables in game code, written by hand.
- [ ] Per-file exporter: one `.cpp` per original file, PS2-layout headers,
      bodies into `src/` (only files still marked `// STATUS: NOT STARTED`),
      clang compile loop with `compile/ghidra_helpers.h`.
- [ ] PC platform layer (renderer, input, files, memory, timing).
- [ ] VU0 microprograms (349 `vcallms` sites).
- [ ] Reverse the `IMG44` archive format (`DRIVER4.IMG` / `.IM0`).
- [ ] Look at the dongle check ("DONGLED" build) and `DevelopmentCode/DebugMenus`.
- [ ] Confirm the compiler and version (only for a matching decomp).
