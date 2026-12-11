# Driver: Parallel Lines (PS2) — full debug symbol recovery

**Verdict: YES. This build is fully symbolized and is excellent for a decompilation.**

`SLES_535.56` is not a stripped retail binary. It is a Metrowerks CodeWarrior PS2
build that still contains the complete `.mdebug` STABS database: function names,
C++ signatures, parameters, locals, struct/union/enum layouts, globals, and
address→source-line mappings. 98.8% of `.text` is covered by sized functions.

---

## Build identity

| | |
|---|---|
| Executable | `SLES_535.56` (97,551,316 bytes) |
| SHA-256 | `024b78b2ed45ecebfe094fb17ea5a20f1ec1e0b40d2c7dcf20c8cd2565a71b7c` |
| Format | ELF32, little-endian, `EM_MIPS`, flags `0x20924001` (noreorder, **5900**, eabi64, mips3) |
| Entry point | `0x001001a8` (`_start`) |
| Boot config | `SYSTEM.CNF`: `BOOT2 = cdrom0:\SLES_535.56;1`, `VER = 1.00`, `VMODE = PAL` |
| Build date | 2006-02-06 (review code) |
| Compiler | Metrowerks CodeWarrior for PS2 (`@stabs` marker, `Name__Q2...` mangling, `.mdebug`, `.DVP.overlay*` sections) |
| Source roots | `z:/Projects/Driver4` (664 files), `PlatformCore` (38), `Vehicles` (29), `Ai` (27), `Hamster` (18), `Animation` (6), `Shared-D4` (2), `Shared-All` (1), `Maths` (1), plus newlib/libm/gcc (170) |

Build-machine artefacts that survive in the file include
`C:/DOCUME~1/mrowley/LOCALS~1/Temp/crtD7D8.tmp` and
`z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/instrumentation.s`.

---

## Debug sections present

| Section | Size | Contents |
|---|---:|---|
| `.mdebug` | 92,779,648 | Metrowerks mdebug + STABS: 956 file descriptors, 18,371 procedure descriptors, 1,330,576 local symbols, 14,582 external symbols, 74.6 MB of string table |
| `.symtab` | 354,032 | 22,127 ELF symbols — 13,357 `FUNC` (with sizes), 3,428 `OBJECT`, 8 `FILE` |
| `.strtab` | 827,917 | ELF symbol names (Metrowerks-mangled) |
| `.stab` | 58,836 | 4,862 `N_SLINE` + 27 `N_SOL` + 7 `N_SO` — **VU microcode only** |
| `.stabstr` | 338 | VU source names (`vu0.dsm`, `vurenderer0-5.vsm`, ...) |

The main game line info is **not** in `.stab`; it is encoded in the `.mdebug`
STABS stream (213,675 address→line entries were recovered).

---

## What was recovered

| Category | Count |
|---|---:|
| Function records | 18,502 |
| Functions with real address + size | 13,357 |
| Functions with source file | 17,331 |
| Functions with parameter lists | 15,689 |
| Functions with locals | 8,478 |
| Address→line entries | 213,675 |
| Parameters (named + typed) | 31,209 |
| Local variables (named + typed) | 83,924 |
| Data types | 6,773 |
| Structs / unions | 5,970 |
| Struct fields (with byte offsets) | 13,351 |
| Member functions | 41,108 |
| Enums / enum constants | 407 / 5,799 |
| Typedefs | 571 |
| Global variables | 9,600 (4,992 with addresses) |
| Source files | 956 |
| Labels | 1,461 |
| `.text` coverage by sized functions | 2,956,272 / 2,991,752 bytes = **98.8%** |

Example (from `functions.cpp`):

```c
/* 00100008 000000dc */ float physics::line_test::GetClosestCollisionDistance(
    /* BADREGISTER 82 */ MAv4ref start, /* a1 5 */ MAv4ref end,
    /* a2 6 */ PHobject *ignore, /* v1 3 */ PHushort test_type,
    /* t0 8 */ PHint terrain_check, /* f12 50 */ float expand,
    /* s0 16 */ water_test_enum water_test) {
	/* BADREGISTER 81 */ MAv4 direction;
	/* f0 38 */ float length;
	/* 0x50(sp) */ PHLineCollisionResult collision_result;
	/* 0x0(sp)  */ PHLineCollisionParameters params;
}
```

Example type (`types.cpp`): `CCharacter` = 0x1010 bytes, 7 direct fields,
238 member functions; `CVehicle` = 1552 bytes with base class and field offsets.

---

## Files in this folder

| File | Description |
|---|---|
| `all.json` | Complete symbol database (58 MB, CCC JSON v15): types, functions, params, locals, globals, labels, line numbers, source files |
| `functions.cpp` | All functions as C++ with signatures, register/stack locations and locals (6.6 MB) |
| `types.cpp` | All structs/unions/enums/typedefs as C++ with offsets and member functions (3.7 MB) |
| `globals.cpp` | All global variables as C++ (790 KB) |
| `labels.cpp` | 1,461 labels |
| `functions.csv` | Index, address, size, demangled name, source file, stack size, param/local/line counts, line range |
| `lines.csv` | 213,675 rows: address, line, function, source file |
| `sources.txt` | 956 translation units with first code address and function count |
| `symtab_funcs.txt` | Raw ELF symbols: address, size, mangled name (13,357) |
| `vu_lines.csv` | VU microcode line map: address, line, `.vsm`/`.dsm` source |
| `stats.json` | Machine-readable summary of the above |

---

## Using it in Ghidra

The **Ghidra Emotion Engine: Reloaded** extension (v2.1.39, built for Ghidra 12.2)
was installed at:

```
~/Desktop/ghidra_12.2_PUBLIC/Ghidra/Extensions/ghidra-emotionengine-reloaded
```

It adds the `r5900:LE:32:default` language and a **STABS Analyzer** that reads
`.mdebug` during import and recreates data types, functions, parameters, locals
and globals.

A headless import was started into:

```
~/ghidra_proj/driver4.gpr   (project "driver4")
```

Manual route if you prefer the GUI:

1. `File → Import File…` → `SLES_535.56`.
2. Format: *Executable and Linking Format (ELF)*; Language: **r5900:LE:32:default**.
3. Keep the **STABS** analyzer enabled (Analysis → Auto Analyze).
4. If names come out mangled, enable *Use Deprecated Demangler* in the
   `Demangler GNU` analyzer options.

Notes:
- The ELF loads at its linked addresses (`.text` at `0x00100000`), which is what
  the STABS/line data references.
- `stdump` (from the CCC project) is what the analyzer uses; the extension ships
  its own copy in `.../ghidra-emotionengine-reloaded/os/linux_x86_64/stdump`.

---

## Regenerating / verifying

The extraction was produced with `chaoticgd/ccc` (`stdump`), which parses the
Metrowerks `.mdebug`/STABS format:

```bash
stdump identify SLES_535.56        # -> ".mdebug .symtab"
stdump json --compact SLES_535.56  # -> all.json
stdump functions SLES_535.56       # -> functions.cpp
stdump types SLES_535.56           # -> types.cpp
stdump globals SLES_535.56         # -> globals.cpp
```

---

## Limitations / caveats

- **Overlays are not in this ELF.** `DRIVER4.IMG` (4,293,918,720 bytes) starts
  with the magic `IMG44` and is a proprietary, high-entropy archive — not an ISO.
  Runtime overlay modules inside it are not covered by these symbols. The
  23 `.DVP.overlay.*` sections in the ELF are only ~2 KB stubs/descriptors.
- **IOP modules are stripped.** `MODULES/*.IRX` contain only a null `.symtab`,
  except `SNPROFIL.IRX`, which has `.mdebug` for 3 functions and 2 source files.
- 5,145 function records have no address (declarations/prototypes without a
  definition in this link), and 3,738 defined functions have no line info.
- `.stab`/`.stabstr` describe VU microcode only; do not use them for EE code.
- Debug info reflects the **review build**; final retail code may differ.
- The symbol database is a static recovery. It does not prove runtime behavior.

---

*Generated from the shipped ELF with REA + CCC; all counts above are reproducible
from `stats.json` and `all.json`.*
