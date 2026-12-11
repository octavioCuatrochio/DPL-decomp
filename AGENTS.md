# AGENTS.md: Driver: Parallel Lines (PS2) → PC port

Goal: for each file in the TODO list, write C++ whose **behaviour is exactly the PS2 function's**: same
results, same side effects, same order, for every input. Byte-matching is NOT a goal; any code
shape the compiler likes is fine. Everything you need is in this file and the `agent.py` output; don't read `docs/`.

## Scope (strict)
- PORT only game systems + engine: the 1105 files below (triage buckets auto, vecmath, manual, broken, plus 199 game headers: extra).
- DO NOT port PS2 code. Leave it apart:
  - Sony SDK, C library, PS2 renderer/hardware (`sce/`, `/Ps2/`, `_PS2`, `PS2_Renderer`): not in the list, never touch.
  - In a listed file, a function `agent.py show` marks `PS2-ONLY` (DMA/VIF/GS/IOP hardware registers, Sony SDK /
    kernel calls: `sce*`, `sif*`...; list in `port/ps2_only.txt`, 16 game functions): keep the signature, body =
    `PS2_STUB("reason");` + a neutral return. `#include "ps2_stub.h"`. Don't translate it. Nothing else is PS2-only.
  - `vcallms 0x478` / `vcallms 0x530` (VU0 microprograms = table sine / cosine) are game maths, NOT PS2-only:
    `#include "vu0_math.h"`, call `vu0_micro_sin/cos(vf21, vf22, vf23)` (or `vu0_sin/cos(x)` if only vf21.x is
    read after). Never `sinf/cosf`: different values, the test FAILs.

## Layout
| Path | What |
|---|---|
| `src/<file>` | One skeleton per listed file: `#include "dpl.h"`, then every function with a `// 0xADDR name` marker, the correct signature, an empty body, and the PS2 locals as comments. **The only files you edit.** |
| `port/include/dpl.h` | GENERATED (`tools/gen_port_headers.py`): every type, method, global, prototype. Compiles. Don't edit it. |
| `port/include/` | `ghidra_helpers.h` (CONCAT/SUB/... semantics), `ps2_stub.h`, `vu0_math.h` (VU0 microprograms). Put new PC glue headers here. |
| `ref/uncc_src/` | Old uncc skeleton (read-only): original names, global initial data (tables!), `vtable[N]` indices. |
| `work/round8/` | Ghidra output; read it through `agent.py`, not directly. |

## Names in dpl.h (flattened; STABS has no template/namespace code)
- `A::B` → `A__B`; `CAutoPtr<CMenuScreen,int>` → `CAutoPtr_CMenuScreen_int_`; free functions in namespaces
  likewise (`physics::line_test::GetClosestCollisionDistance` → `physics__line_test__GetClosestCollisionDistance`).
- Classes use their FULL name: `AI::Civilian::Journey::Class` → `AI__Civilian__Journey__Class`. Ghidra writes
  same-named types as `Class__6_13465`: `agent.py type Class__6_13465` gives the dpl.h name (`port/ghidra_names.tsv`).
- Methods stay members of the flattened class. Struct comments give the original name and PS2 size.
- `name__c`: second overload differing only in return type (the `const` overload; STABS lost `const`).
- `unusedN` parameter: unnamed in the original source (unused); the type comes from the mangled name. Keep it.
- `uint32_t x /* type lost: same name as parent */`: two types shared a name; keep the bits, cast as needed.
- `enum X : int {}` / `struct X { unsigned char _opaque[N]; }`: type only forward-declared on PS2.
- Ghidra uses original names; translate them with `agent.py type NAME` (accepts both).

## Tools (run from repo root)
```
python3 -I tools/agent.py next  AGENT    # claim your next file (AGENT = your worker name, e.g. haiku); re-prints your current claim
python3 -I tools/agent.py done  FILE     # after RESULT: OK: ticks FILE in port/todo.md and frees the claim
python3 -I tools/agent.py block FILE REASON...   # stuck: appends ` BLOCKED: REASON` and frees the claim
python3 -I tools/agent.py unblock FILE    # coordinator only: drops the BLOCKED text once its cause is fixed
python3 -I tools/agent.py show  FILE    # bucket, functions, problems, PS2-ONLY flags
python3 -I tools/agent.py body  FILE    # Ghidra C of all its functions (round 7 used for round-8 timeouts)
python3 -I tools/agent.py body  ADDR    # one function
python3 -I tools/agent.py asm   ADDR    # MIPS R5900 disassembly: GROUND TRUTH (EE-only ops decoded; # notes give the string literal / global a constant address points to)
python3 -I tools/agent.py type  NAME    # dpl.h definition, with PS2 offsets /* 0xNN */
python3 -I tools/agent.py check FILE    # compile + static rules: must print OK
python3 -I tools/agent.py test  FILE    # BEHAVIOUR test vs the PS2 code: must print RESULT: OK
```
FILE is the path exactly as in the TODO list (`Projects/...`, no `src/` prefix). Use only these commands: never run
`tools/difftest-rs` (the Rust tester behind `test`) directly, never read the tools' or `port/test/` source, never write helper scripts.
`test` runs each function of FILE on random inputs, the same inputs on both sides (objects reachable from the arguments,
globals it touches): the original MIPS code in an emulator, your port natively. It compares the return value,
every field of every object, every global, and the calls made (callee, order, arguments). Ints/pointers/enums/bools:
exact. Floats: within 1e-5 relative (PS2 rounds toward zero). Callees that are not ported yet are mocked on both
sides (same results replayed); callees in files ticked `[x]` (and marked PORTED) run for real, so port leaf files first.
Output per function: `PASS`, `FAIL` (first differing fields: `path: PS2 <v>  port <v>`), `UNTESTED <why>`
(the PS2 code crashed on every random input), `PS2-ONLY` (not ported, see Scope), `SAME` (same code as another address), `STUB` (an `AUTOPORT_FAIL(...)` body is left: port it; `RESULT` is not OK while one remains).

## Reading the R5900 asm (the traps)
- Branch delay slot: the instruction after a branch/jump ALWAYS runs, before the jump lands.
- Branch-likely (`beql bnel beqzl bnezl blezl bgtzl bltzl bgezl`): the delay slot runs ONLY if the branch is taken.
- `movn rd, rs, rt` = `if (rt != 0) rd = rs`; `movz` = `if (rt == 0) rd = rs`.
- `div`/`divu rs, rt` → `mflo` = quotient, `mfhi` = remainder; `divu` = unsigned. Truncates toward zero. Ghidra often
  shows `%`/`/` without the signedness: check `div` vs `divu`. Division by zero: no trap (LO = -1 or 1, HI = rs).
- Unsigned: `sltu sltiu divu multu srl lbu lhu`. Signed: `slt slti div mult sra lb lh`. `addiu`/`slti` sign-extend
  the 16-bit immediate. `lw` sign-extends into the 64-bit register; `lwu` doesn't.
- 32-bit maths stays 32-bit (`addu`, `subu`, `sll` wrap at 32 bits); `daddu dsll dsra` are 64-bit.
- `lq sq` / `pcpyld` / `paddw`... (MMI) are 128-bit; `lwc1 swc1 mtc1 add.s c.lt.s bc1t` are the float unit.

## Loop per file
1. `next AGENT` → `show` → `body`. Open `src/FILE`. Several agents work at once: port ONLY the file `next` gave you,
   one file at a time; never edit port/todo.md by hand: use `done` / `block`.
2. Line 1: `// STATUS: PORTED` (or `// STATUS: PARTIAL <why>`). Never leave `NOT STARTED`: regeneration overwrites those files.
3. Fill every body under its `// 0xADDR` marker. **Never delete or edit marker lines.** A marker that says
   `same signature as 0x...` needs nothing. A PS2 function that really is empty: put `// empty in original` in its body.
4. Translate, don't paste:
   - `*(T*)(p + 0x34)` → the named field at PS2 offset 0x34 (`type NAME`). The PC build is 64-bit:
     raw offsets and `sizeof` from the PS2 are WRONG. Pointer-size maths (`p + 4` to the next pointer) → array/field.
   - `in_*`, `unaff_*`, `extraout_*`, `undefinedN`, `field_0xNN` → resolve with `asm`. None may remain.
   - `CONCATxy/SUBxy/ZEXT/SEXT/CARRY/BITCAST` → plain C++ (shifts, masks, `memcpy`); semantics in `ghidra_helpers.h`.
   - VU0 macro / MMI (vecmath): 128-bit regs = `float[4]` / `int32_t[4]`; write each lane op explicitly.
   - `(**(code **)(*p + 0xNN))(p, ...)` → virtual call: slot = 0xNN/4 → method with that `vtable[N]` in `ref/uncc_src`.
   - `long` on the PS2 is 64-bit (same as PC). `int` 32-bit. `float` math stays `float` (`1.0f`; no double promotion).
   - Code the PS2 compiler inlined (a callee's body pasted into this function, e.g. `HamsterRandomClass::asInt32`)
     stays inline in your port: calling the real function adds a call the test sees, so the test FAILs. A `static`
     helper in the same file is fine.
   - String literal args (`0x43b330`): `asm`/`body` print the exact text (`/* 0x43b330 = "..." */`); write that exact
     literal: the test compares char* by text. A FAIL `port 0xffffffff (not a ... literal ...)` = your text differs.
   - A pointer stored in a 32-bit int (callbacks, `AddTask(..., (int)this)`): `(int)(intptr_t)p` is mapped back. A
     function returning `T &` (`GetLifeProgression()`): bind `T &x = f();`, never copy it into a local.
   - PS2 data blobs whose 32-bit offsets are relocated to pointers in place (chunk headers): keep the 4-byte field,
     use `#include "ps2_data.h"` (`dpl_reloc32` / `dpl_ptr32` / `dpl_reloc`), never write an 8-byte pointer there.
5. Problem functions (`show` lists them):
   - `Removing unreachable block` → compare the dropped addresses against `asm`; restore live code.
   - jump table not recovered → write the `switch` from `asm` and the table at `PTR_LAB_xxxxxxxx`.
   - round 8 timeout → `body` gives round 7. `FAILED` without a body (`CBikeHandling::StepSfx`,
     `CLookAround::GetAngle`, `CCarHandling::CoreInitialise`) → write from `asm`.
6. Behaviour review for EACH function. Ghidra vs `asm` disagree → asm wins:
   - every branch: same condition, signed vs unsigned compare, `<` vs `<=`, float NaN behaviour (`!(a<b)` ≠ `a>=b`).
   - integer widths and wraparound (`uint8`, `short`, `>>` on signed), division by zero / truncation toward zero.
   - constants exact (hex float bits: `0x3f800000` = `1.0f`; use `BITCAST` if unsure).
   - same calls, same arguments, same order, same side effects (globals, out-params, `this` fields).
   - same return value on every path; loops: same bounds and exit conditions.
   - PS2 FPU has no denormals/NaN/Inf (flush to zero, clamps to ±max): note `// PS2 FPU:` where it matters, don't emulate.
7. `check FILE` until `OK` (it rejects empty bodies, removed markers, compile errors, missing returns, uninitialised
   vars, Ghidra artefact names, raw offsets).
8. `test FILE` until `RESULT: OK`. One function only, faster: `test FILE --func 0xADDR`; more inputs: `--trials 200`.
   - A `FAIL` prints the differing fields, then `inputs of that trial`: the arguments and every object's
     starting field values. Work out by hand what the `asm` does with exactly those inputs, find where your code
     differs, fix, re-run. Usual causes: signed vs unsigned (`div`/`divu`, `slt`/`sltu`, `sra`/`srl`), integer width,
     a missed branch, wrong call order, a field written on a path where the PS2 doesn't write it.
   - Never change the test, the tools or dpl.h, and never "fix" a FAIL by special-casing inputs.
   - Don't write your own debug scripts: the `test` output has what you need.
   - Skipped trials are normal and need nothing. `PS2 crashed` = the original crashes on that garbage input too: null
     pointer, `out-of-bounds access` or `out-of-bounds pointer` (a random index/pointer pointing outside every object).
     Static arrays (`theXxxArray`) are real arrays in the test, so `theArray + index` is tested normally.
   - A `port 0xffffffff` pointer means the tester could not map your pointer back to the PS2 world. If your code
     matches the `asm`, that is a tester gap: mark `BLOCKED: tester:` (below) and stop. Never write probe values,
     hard-coded addresses or experiments into `src/FILE` to investigate the tester, and never read `docs/` or the
     tools to work out how the tester works.
   - Sure the port matches `asm` and the FAIL comes from the tester (e.g. it reads memory no valid input could reach)?
     Leave the file unticked, append ` BLOCKED: tester: <function> <why, with the trial inputs>` and stop.
   - Same FAIL after 3 fix attempts: re-read the `asm` of that function from the top, line by line, once. Still
     failing: ` BLOCKED: <function> FAIL <field>: PS2 <v> port <v>` and stop. Don't keep guessing.
   - `UNTESTED` functions: review them twice by hand (step 6) and list them in the status line:
     `// STATUS: PORTED untested: 0xADDR(reason) ...`.
   Then `agent.py done FILE` (ticks `- [x]`). Stuck → `agent.py block FILE <reason>` (the ` BLOCKED: ...` texts above
   are the REASON). Then `next AGENT` again.

## Worked example (already done, copy its style)
`src/Projects/AI/Dev/AI/Civilian/Journey/AICivilianJourney.h`: inlined template code (`fuz::fixed_list` ctor)
became a small helper; the deleting-destructor `__in_chrg & 1 → delete` was dropped (C++ `delete` does it);
a surprising PS2 behaviour (copy-ctor swaps with rhs) was kept and commented.

## Rules
- One file per task. Edit only `src/FILE` (and a new header in `port/include/` if PC glue is needed).
- dpl.h wrong (missing method, wrong type)? Don't edit it and don't work around it with casts: mark `BLOCKED: dpl.h <what>`.
- Don't invent behaviour. Unknown → `// TODO(asm 0xADDR): ...` and `// STATUS: PARTIAL`.
- Rename Ghidra locals (`iVar3`) to meaningful names; keep original names everywhere else.

## TODO
1105 files (order: auto → vecmath → manual → broken → extra), kept in `port/todo.md`. Don't read it: `agent.py next AGENT`
gives you your file, `done` / `block` update it.
