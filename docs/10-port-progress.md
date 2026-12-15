# 10. Port progress: coordinated porting session (2026-12-09)

Record of the multi-agent porting session of 2026-12-09 (goal: 0 `AUTOPORT_FAIL` stubs, every listed
file ticked). Everything was stopped at 13:36 on user request. Raw notes, logs and the uninstalled
tester work are in `work/coord_2026-12-09/` (copied out of the session scratchpad, which is temporary).

## Numbers

| | Session start | Stop (13:36) |
|---|---:|---:|
| Files in `port/todo.md` | 906 | 1105 (+199 game headers, bucket `extra`) |
| Ticked `[x]` | 575 | **697** |
| Open, BLOCKED | 297 | 215 |
| Open, not blocked | 34 | 193 |
| `AUTOPORT_FAIL` stubs in open files | 189 (58 files) | 615 (126 files) |

The stub count rose because the 199 `extra` headers brought 572 stubs (566 left, in 115 files); on the original
906 files the stubs fell from 189 to 49 (11 files). 29 stray autoport scratch files (`src/**/tmp*.cpp`, `src/**/.autoport_*.cpp`, holding
~330 stubs) were deleted with the user's approval; none was a todo entry.

## Infrastructure changes (installed)

### `tools/agent.py`
- `next`: hands out fresh skeletons first, then started / unblocked files.
- `test` / `check` take a shared `flock` on `port/.infra.lock`. Writers (header regen, tester install) take it
  exclusive: `touch port/.infra.want; flock -x port/.infra.lock -c '...'; rm -f port/.infra.want`, with
  `DPL_INFRA_LOCKED=1` inside. While `.infra.want` exists (< 30 min old) new tests wait, so writers are not starved.
- Files outside `triage_files.csv` (the `extra` bucket) work: functions are found from the skeleton's
  `// 0xADDR` markers; `show` prints `bucket: extra`.
- Commands `claims` / `release FILE` list and free claims.

### `port/todo.md` / `AGENTS.md`
- New section `### extra (game headers outside the triage buckets: port/extra_files.tsv)`, 199 entries.
- `AGENTS.md` counts updated to 1105 files.

### dpl.h (two generator passes, `tools/gen_port_headers.py`, `tools/physics_layouts.py`)
Details: `work/coord_2026-12-09/dpl_fixes.md`, `dpl_fixes2.md`. Main points:
- virtual destructors, interface slots, missing prototypes (e.g. `NetworkCharacterDamage`,
  `phEnginePreCollisionCallBackSet`), function-pointer typedefs, static members, container storage types,
  physics pointers that were `int` are real pointers, `cGarageCamera` ctor, list end-marker statics.
- **Design decision:** PS2 data-blob words that are relocated to pointers in place stay `uint32_t`; ports use
  `port/include/ps2_data.h` (`dpl_reloc32`, `dpl_ptr32`, `dpl_word32`, `dpl_store32`, `dpl_load32`). The real
  PC build must load data chunks below 4 GB.
- Not fixable in the header (left as BLOCKED): OneTimeSound `SoundCallback` int userParam, DistanceOverlay
  int args holding `char*`, chunk_registration `set_facade`, CageHandler ChamferArc header word, `SHamsterNew`,
  bind/mem_fn member-function-pointer sizes, `fixed_list.hpp` 0x397990 (`push_front<attractor::Store...>`: the node
  allocator is `a4[1000]` with no node type).
- `port/include/vu0_math.h`: VU0 exp microprogram (CMSAR0 0x79) added, bit-exact (`vu0_exp`); used by `maMath.cpp`.

### Behaviour tester (first shift, installed 11:33–11:41)
Details: `work/coord_2026-12-09/tester_fixes.md`. Per-object build lock + parallel compile (tests had taken
20+ min after a header regen), qualified destructor thunks, cleanup of `port/build/test/run/<pid>` (the disk
had filled to 100%), consistent random containers, skipping impossible inputs, sign-extended returns, more
pointer mapping. One fix (dropping native-local ctor/dtor calls) hid real bugs and was reverted.

## Tester work NOT installed (second shift, stopped mid-way)
Saved in `work/coord_2026-12-09/tester_dev/`: full `difftest-rs-src/`, `gen_test_tables.py`, `port-test/rt.cpp`,
`dpl_test.h`, and diffs against the installed copies (`tester_dev.diff`, `gen_test_tables.diff`,
`port_test.diff`). Description of each change, marked RELAXATION where it skips or accepts more:
`work/coord_2026-12-09/tester_fixes2.md`:
1. pointer provenance in the R5900 emulator (skip trials whose garbage index leaves the object) [relaxation]
2. PS2 in-place 32-bit pointer words (`w32` fields) get real coverage [new coverage]
3. inlined base destructors dropped from the call comparison when the PS2 dtor has no `jal` to them [relaxation]
4. indexed overrun past an array field inside one object skips the trial [relaxation]
5. returned string literals compared by text [representation]
6. small values (< 0x100000) map back to themselves [no relaxation]

To install: review the relaxations, copy into `tools/difftest-rs/src`, `tools/gen_test_tables.py`,
`port/test/`, rebuild under the exclusive infra lock, then re-test only the files the fixes target plus a
small sample of ticked files.

## Real port bugs found (patterns)
- Wrong string literal text (`"pWireCollection"`, spaces vs underscores). The tester compares `char*` args by text.
- Reference-returning getter copied into a local, or a reference returned to a local copy.
- Wrong virtual-call receiver; missing calls (e.g. physics callbacks in `CSimulation.cpp`, `CDataManager.cpp`,
  ParticleEffectData calls in `StaticNonPhysical.cpp`); Ghidra garbage indexes (`p[-0xffffffff00000001]` = `p[-1]`).
- **Return-type overloads `name` / `name__c`.** In dpl.h the plain name is the one returning const iterators =
  the PS2 const method (`__C` in the mangled name); `name__c` is the non-const one. `CVehicleSpecificationManager.cpp`
  (ticked) had 5 wrong calls of `equal_range`, all in functions the tester cannot run (PS2 crashes on random
  input); fixed at 13:30, `check` OK, **re-test not finished**. 62 files use `__c` overloads; wrong choices in
  UNTESTED functions are not caught. See "Open items".

## Known tester gaps (most BLOCKED reasons)
Collected per file in `work/coord_2026-12-09/notes_for_tester.txt`. Categories:
- garbage random input state (~86 files), PC vs PS2 layout / stride (~55), port-only crashes on garbage objects
  where the PS2 survives through a mock (~40), stack locals passed to mocks (~23), QueryInterface interior
  pointers (~13), function pointers (~11);
- call args that are PS2 scratchpad addresses (0x70000xxx → port 0xffffffff): sfxParticlesEmitter, sfx3dDebris;
- `lq`/`sq` masking unaligned random pointers with `&~15`: DrawVehicle, CTank;
- raw vtable bytes / placement-new into PS2-sized raw buffers: CMenuElement_Base, CTowTruck, CRuntimeModelModule;
- 32-bit stored pointers not mapped back (port 0x4000xxxx): cMutableCollision, CageHandler;
- mocked member constructors leave random field values (VehicleSoundManager);
- natively-run ticked callees diverging on float rounding (C3rdPersonCamera, CDeadPlayerCamera:
  `CameraCollision.cpp` itself passes 150 trials).

## Regression state of ticked files
Full regression (old tester agent, stopped at 548 of ~697): 517 OK. Of the first 14 failures, 12 passed on
re-run (they ran while the header and tables were out of step). Still failing:
- `SceneDataModule.cpp` RegisterData 0x163cb8: raw byte blob differs (1 trial);
- `ActorFactory.cpp` InitialiseActors 0x1a3348: call #6 `CLifeActor_TestVolume::Initialise` arg 2 differs (1 trial);
- not re-checked yet: `LifeEventDataManager.cpp`, `AICharacterInvestigate.cpp`, `PedestrianRouteClass.cpp`,
  `SuspensionSound.cpp`, `StepSound.cpp`;
- 12 files show NO RESULT (killed at the stop), e.g. `CCharacter.h`, `AICop.cpp`, `AIVehicle.h`.
Summaries: `regression_ticked_summary.tsv`, `regression_recheck_summary.tsv`; blocked re-test (98 of 214, 18 OK;
the 13 still-open ones were unblocked and mostly ticked): `retest_blocked_summary.tsv`.

## Open items (in order)
1. Review and install the second-shift tester work (above); then re-test the BLOCKED files it targets.
2. Re-test `CVehicleSpecificationManager.cpp` (overload fix).
3. Audit `name` vs `name__c` in UNTESTED functions of ticked files (62 files).
4. Re-check the 5 regression failures and the 12 NO RESULT files listed above.
5. `CCharacter.cpp` (187 functions): 0 stubs; `TakeDamage` enabled and reviewed vs asm; needs a full test run.
   Line 1 holds a `[coordinator: ...]` note with the remaining checks.
6. `AISearchAStar.h` (9 stubs, A* search, ~2 KB functions): unblocked, unstarted; give it a dedicated worker.
7. `MenuManager.cpp` (19 stubs) needs a dedicated worker; `CFont.cpp` needs its `MakeString` calls redone.
8. Continue the worker loop on the 193 open files.

## How the session ran (rules that worked)
- At most 4 agents at once (user rule). Workers: Sonnet, 4–6 files each via `agent.py next wN`, default
  test trials only, `--func 0xADDR` while fixing.
- No bulk re-tests (user rule): test only the files a change targets plus a small sample; at most one full
  regression at the end of a batch, at most 2 jobs. A forgotten 6-job regression and a 2-job blocked re-test
  kept the 8-core machine at load ~20 and slowed every worker.
- Worker reports are model output: claims of "tester gap" were spot-checked (e.g. `CameraCollision.cpp`
  re-tested); real bugs still turned up in ticked files.
- The auto-mode permission classifier sometimes denied a worker's `next` call or a `sed -i`; workers used the
  Edit tool instead. Denied commands were not re-run on a worker's behalf.

## Session 2026-12-14 (FPU accuracy, PCSX2 lockstep, failure re-verification)

Stopped by the user. Nothing committed. Result files: `work/coord_2026-12-14/`; PCSX2 lockstep scripts and data:
`~/Desktop/DPL/ps2iso/dongle_free/tools/lockstep/`.

### Tester (tools/difftest-rs, port/test/rt.cpp)
- `div.s` / `sqrt.s` round to nearest (`ff_rn`, as PCSX2); `rsqrt.s` and VU `vrsqrt` = root truncated to a float, then
  a truncated division (two roundings).
- Ported sources compiled with the `ps2fpu` pass plugin (`ported/*.fp.o`); trials run under MXCSR RZ+FTZ+DAZ.
- Random worlds zero every `cage_handler_data` `m_cage_ptr` slot (both sides) so cage functions stop following garbage.
- `explain()` prints struct-by-value arguments.
- Known gaps (not fixed): objects created during a call (heap pointers from a mocked allocator cannot be mapped
  back), HAwheel marshalling, IZoneInstance, deleter_list_begin, raw-pool / SFX-pool recording, rodata stand-ins
  zeroed instead of the ELF's bytes (e.g. 0x443ee0 in `get_registered_size_and_alignment`), structs passed by hidden
  reference (FindExplodees::AddResult).

### Port fixes (src/, port/include/)
- **Whole-program FPU mode, 2 bugs.** `port/include/ps2_softfp.h` `ps2_round_nearest` saved `fegetround()` (the x87
  word: always nearest) and restored it into MXCSR, so the PC game ran round-to-nearest after its first config
  parse; now saves/restores MXCSR. `pc/rt/pc_rt.cpp` snapshot-load path never called `pcfp::enter_ps2_mode()`.
- **rsqrt.** 76 sites in total now use `vu0_rsqrt(num, x)` (36 earlier in the session, 40 `1.0f / SQRT(x)` sites
  later, all checked to be rsqrt.s / vrsqrt in the asm): two truncated roundings, and +-max instead of inf at x=0
  (inf became NaN downstream). `ps2fpu` plugin: every float sqrt operand wrapped in fabs.
- **div.s.** `port/include/ee_fpu.h` `ee_div` (+-max on /0, else rounded to nearest by the plugin): InteriorFrustum,
  animKeys, CInterpolator, canimationinterpolator, CDeadPlayerCamera.
- **Real bugs:** CVehicleManager signed->unsigned division (RegistrationCompleted, CancelNominatedRelease);
  LifeNode_PropMove uninitialised CAutoPtr (+79 `CAutoPtr_ILifeActor_int_` locals null-initialised in 53 files);
  CTextStrings::GetString and PauseMapHandler `(UTF16 *)""` -> `u""` (a 1-byte literal read the next PC byte);
  CCarHandling::UpdatePhysicsValues massTensor.w = sign word of TweakVals[0x10] (register leftover);
  8 constructors' virtual-base setup no longer gated on `unused0` (it is `__in_chrg` in $5).

### Test numbers (targeted, no full sweep)
- 75 affected files rerun: 2497 functions, PASS 1966, FAIL 58, UNTESTED 472, SAME 1.
- All 58 FAILs re-verified against the asm (`work/coord_2026-12-14/failures58_classify.txt`): 5 real bugs (fixed,
  PASS), 52 not port bugs (PC sizes by user decision, garbage inputs, tester gaps), 1 open:
  **CDeadPlayerCamera::Step 0x29b520** fails 1/40 trials (m_matAdjusted PS2 valid rotation, port 0; cause not found,
  noted in the file).
- 27 rsqrt functions retested: 24 PASS, 2 UNTESTED, 1 FAIL (the same camera function).
- Whole port: 12192 functions, 1105/1105 files ticked (24 PARTIAL, 4 ticked with BLOCKED notes), no stubs left.

### PCSX2 lockstep
- With the FPU fixes, frames 1..247 match PCSX2 exactly (frame, Count reads, render time, every CLoop time frame;
  CSound 50 Hz step 5898239, CMusic 19660800).
- Frame 247 is a disc load: the PS2 presents 34 passes there, the PC 9 (disc timing; Count is held on both sides,
  game time still flows per pass at the renderer's 1000 Hz cap). New harness option `DPL_PC_FROZEN_PASSES=frame:passes,...`
  (pc/render/gl_hooks.cpp, with DPL_PC_FREEZE_LOADING) keeps the frame frozen for the PS2's pass count: with
  `247:34`, all 127 traced passes 240..333 are identical to PCSX2 (`tools/lockstep/ps2_ring_240_333.txt`).
- Not finished: the PS2 pass counts of later loads (up to the drive at frame 7000). `tools/lockstep/extra.pnach`
  patches the installed inject blob into a 64-entry wrap ring with a running count (0x2b0f70, 0x2b0f74, 0x2b0f9c)
  and adds the drive presses (5260..6950) to the press table at 0x2b1410; `pass_poll.py` polls it. The first run
  hung (HOLD at 0x2b13f0 starts equal to frame 0: write it first, now done); the second hung on PINE after ~17 min
  (a new connection per read: keep one connection open). The active PCSX2 patch file is restored to the original.
- The installed `inject.pnach` is not a plain build of the current `inject.c` (press table at 0x2b1410, ring cap
  in one `srl`/`sltiu`): patch words, do not rebuild.

### Snapshots and scenarios
- All five snapshots remade (pc/snapshots/README): portable arena hashes equal save vs load. With correct rounding a
  tutorial message shows at ~7010-7040: the foot/devmenu presses and 8 scenario scripts were retimed.
- All 11 scenarios run (rc 0). `car_reenter` retuned (back in the car from cover). Open: **foot_busted**: after leaving
  the car under fire the player stays in cover and barely moves, so the arrest is not reached (PS2 behaviour or port
  bug: needs PCSX2 lockstep to frame ~7500). d-pad down switches to a cinematic (no-HUD) camera.
- `profile_load` / `profile_save` (boot runs) changed with the rounding fix (traffic and pedestrians elsewhere).

### Open items
1. PCSX2 pass counts for loads after frame 333 (finish `pass_poll.py`), then compare the drive at ~7000.
2. foot_busted outcome (depends on 1).
3. CDeadPlayerCamera::Step 1/40 trial.
4. Tester/recorder gaps listed above.
5. No full test sweep since 2026-12-11 (not run: no bulk retests without the user's go-ahead).
