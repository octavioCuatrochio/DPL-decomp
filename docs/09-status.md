# 9. Status of the Ghidra output, and what is left (2026-12-05)

Short answer: **the port can start now.** 96% of the game-code functions
decompile with no artefacts. The rest are listed below with what to do about
each. Nothing on this page blocks porting the clean files.

## Where the output is

| File | What it is |
|---|---|
| `work/round8/FUNCTIONS.txt` | Decompiled C for every function (latest full run, round 8) |
| `work/round8/FUNCTIONS.txt.errors.tsv` | Functions that failed to decompile in round 8 |
| `work/round8/triage_files.csv` | One row per original source file, with its bucket (see below) |
| `work/round8/triage_functions.csv` | One row per function: file, size, artefact counts, VU0/MMI use, hardware access |
| `work/round8/bad_functions.tsv` | Every function with a failure or a hard warning, and the reason |
| `work/round8/ghidra_export/dpl.c` | Ghidra's whole-program C export (types + bodies) |
| `work/round7/FUNCTIONS.txt` | Round 7 output. Use it for the 11 functions that time out in round 8 |
| `~/ghidra_proj/driver4.gpr` | The Ghidra project these came from (saved after round 8) |

Regenerate the triage with `python3 -I tools/triage.py work/round8`.

## Quality per pipeline round

Counted by `tools/artifact_stats.py` over all ~13,360 functions (game,
platform and runtime code together):

| Artefact | Baseline | Round 5 | Round 6 | Round 7 | Round 8 |
|---|---:|---:|---:|---:|---:|
| Mangled names in calls | 21,952 | 10 | 10 | 10 | 10 |
| `in_*` registers (unknown inputs) | 15,227 | 3,508 | 2,483 | 2,483 | 2,394 |
| ...of which `in_vf0` | 6,243 | 0 | 0 | 0 | 0 |
| `extraout_*` (unknown call results) | 1,863 | 1,600 | 1,593 | 1,558 | 1,078 |
| `unaff_*` | 1,064 | 547 | 548 | 548 | 558 |
| Raw `*(T *)(p + 0x..)` accesses | 4,465 | 5,805 | 5,754 | 5,729 | 5,571 |
| `undefinedN` types | 48,408 | 18,833 | 15,360 | 15,322 | 14,713 |
| CONCAT/SUB/ZEXT | 1,102 | 703 | 1,560 | 1,557 | 1,516 |
| Unknown calling convention | 1,152 | 0 | 0 | 0 | 0 |
| Jump tables not recovered | 29 | 30 | 30 | 30 | 30 |
| Functions that failed | 4 | 4 | 4 | 4 | 16 |

Notes:
- Raw accesses went *up* after the baseline because broken struct types were
  fixed: code that used to be wrong but looked typed now shows plain offsets.
  67% of them are in the physics middleware (see "Gaps").
- CONCAT/SUB went up in round 6 because MMI instructions got real semantics:
  calls that used to be opaque (`_pextlw(...)`) are now visible bit packing.
- Round 8 added typed virtual calls (6,296 vtable slots typed, up from 3,447),
  which removed about 480 `extraout_*`, but caused 12 new timeouts
  (see "Work in progress").

## Files by bucket (round 8)

| Bucket | Files | Functions | Code | Meaning / what to do |
|---|---:|---:|---:|---|
| auto | 462 | 2,568 | 9.9% | Every function clean, no PS2 instructions or hardware. Convert directly |
| vecmath | 184 | 1,822 | 11.3% | Clean, but uses VU0/MMI vector instructions (inlined vector math). Swap in a PC vector library |
| manual | 212 | 4,761 | 36.5% | Decompiled, but has artefacts (`in_*`, `extraout_*`...) or calls PS2 libraries. Needs reading |
| broken | 49 | 1,597 | 20.5% | At least one bad function (1–7 per file). **The other functions in these files are fine** |
| platform | 98 | 853 | 8.2% | PS2 renderer / hardware code. Rewrite for PC rather than port |
| runtime | 151 | 1,756 | 13.6% | Sony SDK, libgcc, C library. Use PC equivalents, don't port |

Game code only (auto + vecmath + manual + broken), per function:

| | Functions |
|---|---:|
| Clean, no artefacts | 10,317 (96%) |
| Decompiled, with artefacts | 364 (3%) |
| Failed or hard warning | 67 (0.6%) |

## The 67 problem functions in game code

All are in `work/round8/bad_functions.tsv` (101 rows including platform and
runtime code).

| Kind | Count | What to do |
|---|---:|---|
| Only "Removing unreachable block" warnings | 30 | Ghidra decided some branches can never run and dropped them. Usually that's real dead code (constant-folded checks), but compare the dropped addresses (listed in the warning) with the disassembly before trusting the function |
| Jump table not recovered ("Too many branches") | 23 | A `switch` compiled to a jump table. The rest of the function is fine. The table address is in the output (e.g. `PTR_LAB_00431bf0`); write the cases by hand from it |
| Decompiler timeout | 12 | 11 are new in round 8 (all of `AIHelicopterClass`, `AICopCarAIClass::CopControl`, `CLifeActor_Helicopter::GetPosition`, `Life::Node::Character::getActorPositionChangePerGameStep`). **They decompile fine in round 7**: take them from `work/round7/FUNCTIONS.txt`. `CBikeHandling::StepSfx` has always timed out (very large function) |
| Decompiler error | 2 | `CLookAround::GetAngle` (new: "Free varnode with multiple reads") and `CCarHandling::CoreInitialise` ("Backward normalization not implemented"). Write from the disassembly |

Outside game code: `RuntimeModel::update` (platform, decompiler crash in lane
splitting) and `_IO_strtod` (C library, not needed).

## Gaps that remain in the output

- **`in_*` registers (2,394).** Concentrated in AI (23%), PlatformCore (21%) and
  physics (15%). Causes found so far:
  - `__vec128` functions where the decompiler reads the upper half of `v0_qw`
    as an input (e.g. `AIVehicleClass::position`, 0x101e88).
  - Small structs returned in memory (e.g. `MAv2`, two floats): GCC returns
    those through a hidden pointer, so `this` was read from the wrong register
    (`in_a1_lo` in `AIVehicleClass::residentAreaDependantPosition`). **Fix
    written, not yet run** (see below).
  - 128-bit registers that survive calls (`in_a3_qw` in
    `AIFelonySystemFelonyManagerClass::Step`). Not investigated yet.
  - Hand-written assembly in `PlatformCore/Ps2`.
- **Physics middleware structs** (`OBobject`, `DYdynamics`, `PHbaseObj`,
  `PHengine`, ...). STABS only has forward declarations, so their fields are
  inferred from use and named `field_0xNN`. The real names don't exist in this
  build.
- **VU0 microprograms.** 349 `vcallms` calls jump into VU0 micro-code, which is
  a separate program. Not decompiled; each needs a hand-written replacement.
  Opaque VU0 instructions left: `vclip`, `vlqi/vlqd/vsqi/vsqd`, `vilwr/viswr`,
  `vr*`. Opaque MMI left: `ppac5`, `plzcw`.
- **`DRIVER4.IMG`.** Code loaded at runtime and all game data are inside it,
  in the custom `IMG44` format. Not unpacked yet.
- **No per-file exporter yet.** The output is one big dump plus a whole-program
  C export. Nothing is split into compilable per-file `.cpp`, and `src/` still
  has empty bodies. Ghidra's own C export does not compile on a PC as-is
  (8-byte pointers, wrong 128-bit types, names like `A::B`).
- **Compiler not identified.** Only matters for a matching decomp; not needed
  for the port.

## Work in progress (stopped 2026-12-05)

### Round 8 timeouts: investigation so far

- The 12 new timeouts are caused by the **typed vtable slots** added in
  round 8. Test (`TestHeliVariants.java`, read-only on the saved project):
  with `AIHelicopterClass__vtable` slots untyped, `GetMatrix` and
  `GetCurrentMainRotorMatrix` decompile in ~200 ms; typed, they time out.
- Untyping slots one at a time: only untyping slot 3 (`GetPosition`,
  `MAv4 (AIHelicopterClass *)`, `__vec128` convention) removes the timeout.
  Changing `this` to `void *` in all slots does not help, so the trigger is the
  `__vec128` 16-byte return on an indirect call.
- In the debug decompiler (`decomp_dbg`, replaying
  `~/ghidra_proj/decompiler_build/heli.xml`) the time is spent inside
  `RulePtrsubUndo::getExtraOffset` → `Varnode::loneDescend`. Capping how many
  times the rule applies, and bounding the loop in `getExtraOffset`, did
  **not** stop it. A trace showed no rule *applying* more than 200,000 times,
  so it's endless rule *testing* without changes. The next step was to trace
  rule tests to find the cycle; stopped there.
- `por rd, zero, rt` was also changed to a plain 128-bit copy (it's the EE's
  register move); confirmed in the p-code, but it did not fix the timeouts.
- Simplest workaround if the cause isn't found: in `FixVtables.java`, leave
  slots untyped when their function uses the `__vec128` convention. That gives
  back round 7's behaviour for exactly those calls.

### Fixes written but not yet run (round 9)

Run `tools/run_ghidra_pipeline.sh` to apply them all (about 45 minutes):

1. **Template and namespaced vtables.** `tools/gen_vtable_impls.py` now
   decodes all 900 `_vt$` symbols (was 631) with a GCC 2 demangler for
   qualified (`Q`) and template (`t`) names.
2. **Physics structs from locals.** `FillOpaqueStructs.java` now also uses
   local variables, not just parameters, and only fills bytes that are still
   unknown.
3. **20 more MMI instructions** with real semantics (`paddw`, `psubw`,
   `paddb`, `psubb`, `pmaxw`, `pminw`, `pceqw`, `pcgtw`, `psllw`, `psrlw`,
   `psraw`, `pcpyh`, `pexew`, `pexcw`, `ppacw`, `ppach`, `ppacb`, `pinteh`,
   `pextlh`, `pextlb`), plus `por` with `zero` as a copy. **Already installed**
   into the extension's language files, so the saved project uses them as soon
   as it is opened; the round 8 output doesn't have them.
4. **Small structs returned in memory.** `FixSignatures.java`: an aggregate of
   1–16 bytes whose size isn't 1/2/4/8/16, or whose alignment is smaller than
   its size (e.g. `MAv2`), has no register mode in GCC and is returned through
   a hidden pointer in a0, with `this` in a1. 16-byte structs of plain floats
   are also treated that way; structs holding one 16-byte `long128`
   (`MAv4`/`MAv3`/`MAq`) keep the register return.

Round 9 should be run after deciding about the timeouts, or the 11 functions
will time out again.

### Decompiler build state

- **Installed** decompiler (`os/linux_x86_64/decompile` in Ghidra): BITCAST patch
  only (`tools/decompiler_bitcast.patch`). The original is in
  `tools/decompiler_original/`.
- **Build folder** `~/ghidra_proj/decompiler_build/cpp` also contains the
  timeout experiments (rule cap, loop bound, rule trace). They're only in the
  debug binary `decomp_dbg`, never installed. Full diff against Ghidra's source:
  `tools/decompiler_build_state.diff`. `tools/install_decompiler_patch.sh`
  starts from a fresh copy of the source, so it won't pick them up.

## Starting the port

Suggested order:

1. **Platform layer first** (rendering, input, file I/O, memory, timing). The
   98 `platform` files show what the game expects from it; they're a reference,
   not code to port.
2. **`auto` files** (462): convert directly. `compile/ghidra_helpers.h` covers
   Ghidra's helper macros (`CONCAT`, `SUB`, `CARRY`, `BITCAST`...).
3. **`vecmath` files** (184): same, with a PC vector library standing in for
   the VU0/MMI code. Read the VU0 sequences as `float[4]` lane maths.
4. **`manual` and `broken` files**: function by function, using the problem
   list above. Use round 7 output for the timed-out helicopter functions.
5. **Game data:** unpack `DRIVER4.IMG` before anything can run end to end.

Keep the PS2 memory layout in mind when porting structs: pointers are 4 bytes
on the PS2, so any struct with pointers changes size on a 64-bit PC. Field
offsets in the decompiled code (`p + 0x34`) are PS2 offsets.
