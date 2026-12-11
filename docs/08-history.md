# 8. History

## Session 1: OpenCode (2026-12-05, "PS2 build debug info for decomp")

Model: DeepSeek v4.1 flash via OpenRouter. Task: "use REA and notify me if this
PS2 build has debug info I can use in a decomp, get ALL info."

- Found the ELF unstripped: 92 MB `.mdebug`, 22k ELF symbols, `.stab` (VU only).
- Hand-parsed the mdebug header/FDRs (`tools/opencode_scripts/mdbg*.py`), then
  switched to chaoticgd/ccc and built it in `/tmp/opencode/ccc`.
- Dumped everything with `stdump` into `_DEBUG_SYMBOLS/` next to the game
  (now copied to `symbols/`).
- Downloaded and installed ghidra-emotionengine-reloaded v2.1.39 into Desktop Ghidra 12.2.
- Started a headless import (2 GB heap). Found that the STABS analyzer doesn't
  enable itself because `.mdebug` isn't a memory block. The session ended while
  working out a fix.

## Session 2: Claude Code (2026-12-05)

- Read the OpenCode session from `~/.local/share/opencode/opencode.db`
  (`session_v2` id `ses_db90468eeffeaJmo2wmQfpN1ef`) and continued from there.
- Confirmed the PS2 extension is the latest release and is loaded. No other PS2
  extension was worth adding (the older fork conflicts, and no IRX-specific loader exists).
- Wrote `RunStabsImport.java`, stopped the 2 GB run, and re-imported with a 6 GB
  heap and the STABS pre-script. Symbols applied (13,357 functions).
- Compiler check: `gcc2_compiled.` appears in only 2 of 956 translation units,
  so the game code isn't ee-gcc. Metrowerks is the working assumption.
- Generated `src/` with `uncc`, plus `tools/make_sources_txt.py`.
- Created this `decomp/` folder and the docs.
- Built the Ghidra fix pipeline (`tools/run_ghidra_pipeline.sh`) and ran it
  8 times, measuring each round with `tools/artifact_stats.py`. Fixes, in
  order: STABS base offsets (bits vs bytes), the reopen crash, constant
  registers (`gp`, `vf0`), calling conventions (`__vec128`, 16-byte returns),
  demangled names and missing parameters, VU0/MMI semantics in the language,
  the BITCAST decompiler patch, vtable layout and typed virtual calls
  (interfaces, multiple inheritance), physics struct inference.
  Numbers per round: [09-status.md](09-status.md).
- Round 8 brought 12 new decompiler timeouts (typed `__vec128` vtable slots);
  investigation stopped partway, notes in 09-status.md.
- Wrote round-9 fixes (not run yet).
- Ran the per-file triage: 96% of game functions decompile with no artefacts.
- Freed space on `/tmp` (old scratch folders) after round 4 failed with
  "No space left on device".

## Notes

- `/tmp/opencode/` (ccc source/build, extension zip, intermediate files) is
  temporary and may be cleared on reboot. Everything needed was copied here
  (`tools/bin`, `tools/ghidra_scripts`, `tools/opencode_scripts`, `symbols/`).
  To rebuild ccc: `git clone https://github.com/chaoticgd/ccc && cmake -B bin -DCMAKE_BUILD_TYPE=Release && cmake --build bin`.
- The original `_DEBUG_SYMBOLS/` folder next to the game files was left in place.
