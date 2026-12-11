# 6. Source skeleton (`src/`)

`src/` is a C++ source tree in the **original folder layout**, generated
from the debug info with `uncc` (from chaoticgd/ccc, commit
`359f25a77819099db4ee37ceccf584aeeccd93a5`).

- 913 `.c/.cpp/.cc` + 914 `.h` files, ~22 MB.
- Every file starts with `// STATUS: NOT STARTED`.
- Contains enums, structs/classes with field names and access specifiers,
  member function declarations with vtable indices, globals (with initial
  data), and function definitions with parameters and recovered locals.
  **Function bodies are empty** for now.
- `src/lost+found.h`: 925 types that couldn't be assigned to a single file.
- `src/uncc.log`: generation log (4 warnings, all harmless).

Example: `src/Projects/Driver4/Ai/FelonySystem/AIFelonySystemFelonyManager/AIFelonySystemFelonyManager.cpp`.

## How it was generated

```bash
E=".../SLES_535.56"
tools/bin/stdump files "$E" | python3 tools/make_sources_txt.py > src/SOURCES.txt
cd src && ../tools/bin/uncc "$E" .
```

`SOURCES.txt` has one line per translation unit, **in symbol-table order**
(`uncc` pairs them up in sequence by file name). Path mapping:

| Original | In `src/` |
|---|---|
| `Z:/Projects/X/...` | `Projects/X/...` |
| `/usr/local/sce/...`, `Z:/SDK/PS2/PS2DK/3.02/usr/local/sce/...` | `sce/...` |
| bare names (`graphdev.c`, `../eecdvd.c`) | `sce/unknown/...` |

Spaces become `_` (uncc splits on whitespace).

## Overwrite rule

`uncc` only overwrites files that are empty or still start with
`// STATUS: NOT STARTED`. **Change that first line when you start working on
a file**, and regenerating won't touch it.

## Adding function bodies (next step)

1. Wait for the Ghidra analysis to finish and save.
2. Run `CCCDecompileAllFunctions.java` (in `tools/ghidra_scripts/`, copied to
   `~/ghidra_scripts/`) on the program. It writes the decompiler output of
   every function to a file. Save it as `src/FUNCTIONS.txt`.
3. Rerun `uncc`. Bodies get filled in. Recovered locals are listed first, then
   Ghidra's.
4. Optionally run `clang-format` over the tree.

Result: a fully annotated pseudo-C++ tree. It is **not compilable** as-is, but
it's the starting point for a non-matching decomp.
