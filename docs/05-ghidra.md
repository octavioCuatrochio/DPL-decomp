# 5. Ghidra

## Install

- Ghidra **12.2** at `~/Desktop/ghidra_12.2_PUBLIC`.
- Extension: **ghidra-emotionengine-reloaded v2.1.39**, the build for 12.2 (latest as of
  2026-12-05; github.com/chaoticgd/ghidra-emotionengine-reloaded), installed in
  `~/Desktop/ghidra_12.2_PUBLIC/Ghidra/Extensions/ghidra-emotionengine-reloaded`.
  Adds the `r5900:LE:32:default` language, the STABS analyzer, PCSX2 save-state
  import, the constant-reference analyzer, and DVP overlay handling.
  - The first time the Ghidra window opens after install, it may say it found
    new plugins. Answer **Yes**.
- The older `ghidra-emotionengine` (beardypig/astrelsky) was **not** installed:
  it defines the same processor and would conflict.
- Your other user extensions (`dw1-emoose`, `GameCubeLoader`) are in
  `~/.config/ghidra/ghidra_12.2_PUBLIC/Extensions`. GameCubeLoader causes
  harmless "Unable to load REL/RSO file" errors when importing the ELF.

## Project

`~/ghidra_proj/driver4.gpr`, program `SLES_535.56`.

### Why the symbols needed a script

The extension's STABS analyzer only switches itself on when the program has a
`.mdebug` **memory block**. `.mdebug` isn't a loaded section, so Ghidra's ELF
loader never creates that block, and the analyzer silently never runs.

Fix: `tools/ghidra_scripts/RunStabsImport.java` (also in `~/ghidra_scripts/`)
creates the extension's `StabsImporter` directly, with `overrideElfPath`
set by reflection (the field is package-private) to the ELF on disk. Run as a
**pre-script** so the symbols exist before auto-analysis.

### Command used

```bash
D="$HOME/Desktop/DPL/Driver - Parallel Lines (Feb 6, 2006 20/Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)"
GHIDRA_HEADLESS_MAXMEM=6G ~/Desktop/ghidra_12.2_PUBLIC/support/analyzeHeadless \
  ~/ghidra_proj driver4 -import "$D/SLES_535.56" \
  -processor "r5900:LE:32:default" -overwrite \
  -scriptPath ~/ghidra_scripts -preScript RunStabsImport.java "$D/SLES_535.56" \
  -analysisTimeoutPerFile 7200 \
  > ~/ghidra_proj/driver4_logs/import2.log 2>&1
```

Result of the pre-script: `STABS import ... OK`, **13,357 functions**, 94
"Type lookup failed" warnings (see [02-debug-info.md](02-debug-info.md)).
Auto-analysis was still running when this was written. Check the end of
`~/ghidra_proj/driver4_logs/import2.log` for `REPORT` / `Save succeeded`.

The first attempt (OpenCode session, log `import.log`) used the 2 GB default
heap and no pre-script. It got no symbols and was stopped.

### GUI-only route

`File → Import File → SLES_535.56`, language `r5900:LE:32:default`. After
import, before analysis: Script Manager → category **PS2** → `RunStabsImport.java`,
then Auto Analyze. With no argument the script uses the program's original
executable path.

## Known issues / tips

- If a function fails to decompile, turn off the **Decompiler Parameter ID** analyzer
  (from the extension README).
- Don't open `driver4` in the Ghidra window while a headless run is using it (project lock).
- `.DVP.overlay.*` blocks: "not byte-mapped, skipping" warnings are expected.

## The full pipeline (current way to build the project)

Everything above is now automated by **`tools/run_ghidra_pipeline.sh`**. It
re-imports the ELF from scratch (`-overwrite`), applies every fix below, runs
auto-analysis, exports, and saves `~/ghidra_proj/driver4`. Run it with
`setsid tools/run_ghidra_pipeline.sh driver4 < /dev/null` (takes 10–20 min);
log in `~/ghidra_proj/driver4_logs/pipeline.log`. Don't edit the script while
it runs (bash reads it as it goes).

Before the first run (and after reinstalling Ghidra or the extension) run once:
`tools/install_vu_semantics.sh` (language patch, see "VU0 semantics") and
`tools/install_decompiler_patch.sh` (decompiler patch, see "BITCAST").

Steps, in order:

| Step | Script | What it fixes |
|---|---|---|
| 0 | `stdump json` + `tools/fix_stabs_json.py` | base-class offsets in bits, not bytes (below) |
| 1 | `ConfigureAnalysis.java` | analyzer options: no data archives, no Decompiler Parameter ID, GNU v2 demangler |
| 2 | `SetConstantRegisters.java 0x0045a270` | `gp`, `zero_qw`, `vf0` = (0,0,0,1) as known constants |
| 3 | `RunStabsImport.java ELF stabs_fixed.json` | all names/types/params/locals from STABS |
| 4 | `FixLegacyTypedefs.java` | reopen crash (below) |
| 5 | `RetypeVectorTypes.java` | `MAv4`/`MAv3`/`MAq`/`_m_Matrix` hold floats, not 128-bit ints |
| 6 | `SetDefaultCallingConvention.java` | 1,152 functions with unknown convention |
| 7 | `FixSignatures.java mangled.tsv` | 128-bit argument/return registers (`__vec128`), 16-byte returns in v0, missing params, demangled names |
| post | `FixVtables.java` | vtable slot layout (8-byte slots) and typed virtual calls (post: the `X_virtual_table` names only exist after analysis) |
| post | `FillOpaqueStructs.java` | infers fields of the physics library's empty structs |
| post | `ExportPs2Triage`, `CCCDecompileAllParallel`, `ExportCompilableC` | outputs in `work/` and `compile/ghidra_export/` |

### Problems found and how they are fixed

- **Base-class offsets.** For game code, STABS stores a base class's offset in
  **bits**; stdump passes the number through as bytes. 294 classes with
  multiple inheritance got their second/third base at 8× the right offset, and
  Ghidra couldn't fit 146 structs (embedded fields became raw bytes).
  `fix_stabs_json.py` decides per base: divide by 8 if the byte value collides
  with fields and the bit value fits. 303 offsets fixed; 3 SDK iostream classes
  still don't fit (SDK only, ignored).
- **Reopen crash** ("Attempted to modify sorted datatypes without write lock").
  Ghidra 12.2 bug: on opening a program in UPGRADE mode (always, headless
  `-process`) it swaps root-level types named `bool`/`int`/`wchar_t`/... for
  built-ins without holding the lock. The STABS import creates `/wchar_t`.
  `FixLegacyTypedefs.java` does that swap once at import, so reopen works
  (tested).
- **Calling convention.** The extension's cspec only has `__stdcall` with 8-byte
  GPR slots. This compiler passes 9–16-byte values (`MAv4` by value etc.) in
  **one 128-bit GPR**, and >16 bytes by reference. `FixSignatures.java` sets
  custom storage (a0..a3, t0..t3, f12..f19) only on the 312 functions that
  need it; all others keep normal storage, which knows about 64-bit
  sign-extension (custom storage everywhere caused thousands of `in_a0`).
- **16-byte return values.** A function returning `MAv4`/`MAv3`/`MAq` returns
  it in the 128-bit `v0`. The STABS import used the generic hidden-pointer form
  (`MAv4 *f(MAv4 *__return_storage_ptr__, this, ...)`), which shifted every
  argument by one register (283 functions). Larger structs (`MAm4`, 64 bytes)
  really do use a hidden pointer: a0, with `this` in a1.
- **`__vec128` calling convention.** Added to `r5900.cspec` by
  `gen_vu_semantics.py`: like `__stdcall` but each GPR slot is the full
  128-bit register (a0_qw..t3_qw, return v0_qw). `FixSignatures.java` uses it
  for functions with 9–16-byte arguments or returns, instead of custom storage,
  so function-pointer types (vtables) can describe them too.
- **Vtables (wrong method names on virtual calls).** The importer laid out
  every `Class__vtable` with the 24-byte `__vtbl_ptr_type` from the SDK files;
  game code uses the 8-byte one (`short __delta; short __index; void *__pfn`).
  Slot N was at 24·N instead of 8·N, so the decompiler named virtual calls
  after the wrong method (e.g. `ChamferArc::tangentDirectionUnit` appeared to
  call `closestParameter`; it calls `normalDirectionUnit`, verified against
  `_vt$10ChamferArc` in the ELF). `FixVtables.java` re-lays out 861 vtables
  (8,834 slots) and types each slot's `__pfn` with the real target's signature
  from `Class_virtual_table`.
  - **Interfaces** (`IVehicle`, ...) have no vtable data of their own.
    `tools/gen_vtable_impls.py` decodes every `_vt$D` / `_vt$D$B` table in
    the ELF (secondary tables are laid out like base B; a primary table also
    serves D's chain of primary bases), and maps each (class, slot) to an
    implementing function whose symbol name matches the slot's method (STABS
    `vtable_index` = slot). STABS member records have no parameters, so the
    signature comes from that implementation, with `this` changed to the
    interface. Unmatched slots (and `__pure_virtual` stubs) stay untyped.
  - **Multiple inheritance**: the importer typed every vtable pointer of a
    class as that class's vtable. The pointer at offset o belongs to the base
    at o; `FixVtables` retypes it as that base's vtable (315 pointers), using
    `work/vtable_impls.bases.tsv` (transitive base offsets from STABS).
  Example result: `pIVar1->__vtable->GetWheelContactPosition.__pfn(this, wheelIndex)`
  returning a whole `MAv4`.
- **Physics library structs.** `OBobject`, `DYdynamics`, `PHbaseObj`,
  `PHengine`... are only forward-declared in STABS (the middleware was built
  without full debug types), so 77% of the remaining raw `*(T *)(p + 0x..)`
  accesses were in `Physics/Dev`. `FillOpaqueStructs.java` runs Ghidra's
  FillOutStructureHelper on every parameter pointing to an empty struct and
  merges the fields: 33 structs, 458 fields, named `field_0xNN`.
- **Missing parameters.** STABS omits unnamed parameters. They are filled from
  the mangled name (850 functions). The GNU v2 demangler only works if
  `setDemangleOnlyKnownPatterns(false)`; otherwise it silently returns null.
- **Names.** 11,756 functions get a demangled name and namespace
  (`CGunSoundManager::GetBulletSampleData`), so calls no longer show mangled
  names.
- **Constant registers.** `vf0` is hard-wired (0,0,0,1) on the VU0 and
  `zero_qw` is 0. Without telling Ghidra, 6,243 `in_vf0` appeared.

### VU0 semantics (language patch)

The extension models every VU0 macro instruction (32% of instructions in
1,069 functions) as an opaque call (`_vadd(...)`), reverses the lane names
(offset 0 is named w; it is really x), and has a few wrong operands
(`vaddi` reads fd, `vsubai` uses Q). `tools/gen_vu_semantics.py` rewrites
`base.sinc`, `cop2.sinc` and `vuupper.sinc` so 71 instructions become real
lane-wise float p-code honoring the dest mask (`lqc2`/`sqc2`/`qmfc2`/`qmtc2`
become plain moves; add/sub/mul/madd/msub/max/mini with vector, broadcast,
I and Q forms; ACC; abs, move, mr32, ftoi/itof, opmula/opmsub cross product,
div/sqrt/rsqrt into Q, mfir/mtir, integer vi ops). Still opaque: vclip,
vlqi/vlqd/vsqi/vsqd, vilwr/viswr, vr* random, vcallms (calls a VU0
microprogram; 349 call sites).

The same generator gives exact semantics to the MMI (128-bit integer SIMD) ops
the compiler uses to pack floats into vectors: `pextlw`, `pextuw`, `pcpyld`,
`pcpyud`, `prot3w`, `qfsrv` (funnel shift by `fsa`), `por`, `pand`, `pxor`
(over 9,000 call sites). Rarer MMI ops stay opaque.
`tools/install_vu_semantics.sh` installs it into the extension and recompiles
`r5900.sla` with Ghidra's `support/sleigh`. The original files are in
`tools/ee_languages_original/` (copy back and recompile to undo).

### BITCAST (decompiler patch)

Ghidra prints a bit reinterpretation the same way as a value conversion:
`(float)(int)x` may mean "the float whose bits are x" (a CAST p-code op, e.g.
after `mfc1`/`mtc1` or MMI packing) or "convert x to float" (INT2FLOAT). The
C text loses which one, and compiled as C a cast always converts, so the
result would be wrong. Cast tokens in Ghidra's markup carry no p-code op, so
this cannot be fixed in a Java exporter.

`tools/decompiler_bitcast.patch` changes `PrintC::opTypeCast` in the native
decompiler: a CAST between a float and a non-float of the same size prints as
`BITCAST(float, x)`. `tools/install_decompiler_patch.sh` rebuilds the decompiler
from the source that ships with Ghidra and installs it (original binary kept in
`tools/decompiler_original/`). `compile/ghidra_helpers.h` defines
`BITCAST(T, v)` with `memcpy`.

### Known decompiler failures

| Function | Error | Notes |
|---|---|---|
| `CBikeHandling::StepSfx` (0x2cf580) | timeout | very large function |
| `CCarHandling::CoreInitialise` (0x2da218) | Backward normalization not implemented | Ghidra limitation |
| `_IO_strtod` (0x377d48) | Bad relative branch | SDK libc, hand-written |
| 11 functions, mostly `AIHelicopterClass` (round 8 only) | timeout | Caused by typed `__vec128` vtable slots. Fine in round 7. See [09-status.md](09-status.md) |
| `CLookAround::GetAngle` (round 8) | Free varnode with multiple reads | new in round 8 |
| `RuntimeModel::update` (0x325ef8) | decompiler process died | Ghidra bug in `ActionLaneDivide` (lane splitting of vf registers), triggered since the MMI semantics. A replaced op's output stays referenced by a rewritten SUBPIECE. Reproduced with `DumpDecompilerXml.java` + `decomp_dbg`; not fixed. |

### Environment gotcha

`/tmp` on this machine is a 15 GB RAM disk that is usually almost full. Ghidra
keeps its database temp files under `java.io.tmpdir`, so the pipeline sets
`_JAVA_OPTIONS=-Djava.io.tmpdir=~/ghidra_proj/tmp`. Without it the analysis
fails with "No space left on device".

### Measuring

`tools/artifact_stats.py label=FUNCTIONS.txt ...` counts decompiler artefacts
(`in_*` registers, `extraout_*`, `unaff_*`, raw `*(T*)(p + 0x..)` accesses,
`undefinedN` types, CONCAT/SUB ops, warnings). Each round's output is kept in
`work/<round>/`. See [08-history.md](08-history.md) for the numbers per round.
