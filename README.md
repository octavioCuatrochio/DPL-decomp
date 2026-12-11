# Driver: Parallel Lines (PS2) — decompilation workspace

Workspace for decompiling the **PS2 review build of Driver: Parallel Lines**
(`SLES_535.56`, dated 2006-02-06, PAL), located at:

```
~/Desktop/DPL/Driver - Parallel Lines (Feb 6, 2006 20/Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)/
```

**Main finding:** the executable was never stripped. It still contains the full
`.mdebug`/STABS debug database: function names, C++ signatures, parameters,
local variables, struct/class/enum layouts, globals and source line numbers for
956 original source files. 98.8% of the code is covered by named, sized functions.

## Status (2026-12-05, end of session 2)

**Ready to start the PC port.** Current state in detail: [`docs/09-status.md`](docs/09-status.md).

| Step | State |
|---|---|
| Debug info identified and extracted | Done → [`symbols/`](symbols/) |
| Ghidra PS2 extension installed (Desktop Ghidra 12.2) | Done, plus a language patch (VU0/MMI semantics, `__vec128` convention) |
| Ghidra project with all symbols and fixes applied | Done (pipeline round 8) → `~/ghidra_proj/driver4.gpr`, see [`docs/05-ghidra.md`](docs/05-ghidra.md) |
| Decompiled bodies for every function | Done → `work/round8/FUNCTIONS.txt`. 96% of game functions have no artefacts |
| Per-file triage (what can be ported directly) | Done → `work/round8/triage_files.csv`, `bad_functions.tsv` |
| C++ source skeleton (original file layout, types, signatures) | Done → [`src/`](src/) (913 `.c/.cpp`, 914 `.h`), bodies still empty |
| Round 9 (4 more fixes, written and staged) | Not run yet; 11 round-8 timeouts to decide on first |
| Per-file exporter (compilable `.cpp` per original file) | Not started |
| Compiler identified exactly | Open (not needed for the port) |
| `DRIVER4.IMG` data archive unpacked | Not started (custom `IMG44` format) |

## Layout

| Path | Contents |
|---|---|
| [`docs/`](docs/) | All documentation (start with the index below) |
| [`symbols/`](symbols/) | Extracted debug database: `all.json`, `functions.cpp`, `types.cpp`, `globals.cpp`, CSV indexes, line tables |
| [`src/`](src/) | Generated C++ skeleton in the original `Projects/...` folder layout (`uncc` output) |
| [`tools/bin/`](tools/bin/) | Built `ccc` tools: `stdump`, `uncc`, `demangle` (Linux x86-64) |
| [`tools/ghidra_scripts/`](tools/ghidra_scripts/) | All Ghidra scripts (pipeline pre/post scripts, exporters, debug helpers) |
| [`tools/run_ghidra_pipeline.sh`](tools/run_ghidra_pipeline.sh) | Rebuilds the whole Ghidra project and exports everything (see docs/05) |
| [`tools/`](tools/) `*.py`, `*.sh`, `*.patch` | STABS fixer, vtable map, VU/MMI language patch, decompiler BITCAST patch, triage, artefact stats |
| [`work/`](work/) | Output of each pipeline round (`baseline`, `round2`...`round8`) |
| [`compile/`](compile/) | `ghidra_helpers.h` (Ghidra helper macros for compiling decompiled C) |
| [`tools/make_sources_txt.py`](tools/make_sources_txt.py) | Builds `src/SOURCES.txt` for `uncc` |
| [`tools/opencode_scripts/`](tools/opencode_scripts/) | Scripts from the earlier OpenCode session (mdebug parsing, extraction, collection) |

## Documentation

1. [Build overview](docs/01-build-overview.md): what's on the disc, ELF identity, IOP modules, data archives
2. [Debug info](docs/02-debug-info.md): what the `.mdebug` contains, counts, caveats
3. [Code map](docs/03-code-map.md): subsystems by function count and code size
4. [Toolchain](docs/04-toolchain.md): compiler evidence, SDK version
5. [Ghidra](docs/05-ghidra.md): extension, project, symbol import, known issues
6. [Source skeleton](docs/06-source-skeleton.md): how `src/` was generated and how to add bodies
7. [Roadmap](docs/07-roadmap.md): matching vs non-matching, next steps
8. [History](docs/08-history.md): what was done, in which session, and why
9. [Status](docs/09-status.md): output quality per round, triage, problem functions, gaps, work in progress, how to start the port
