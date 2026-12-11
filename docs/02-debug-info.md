# 2. Debug info

## Where it lives

| Section | Size | Contents |
|---|---:|---|
| `.mdebug` | 92,779,648 | SGI-style mdebug with embedded **STABS**: 956 file descriptors, 18,371 procedure descriptors, 1,330,576 local symbols, 14,582 external symbols, 74.6 MB strings |
| `.symtab` / `.strtab` | 354,032 / 827,917 | 22,127 ELF symbols: 13,357 `FUNC` with sizes, 3,428 `OBJECT` |
| `.stab` / `.stabstr` | 58,836 / 338 | **VU microcode line info only** (`vu0.dsm`, `vurenderer0-5.vsm`, ...) |

Note: `.mdebug` file offsets are absolute to the ELF file, not the section
(known quirk, handled by `ccc`). Anything that relocates the section breaks it.

## What was recovered

| Category | Count |
|---|---:|
| Function records | 18,502 |
| …with address + size | 13,357 |
| …with parameters | 15,689 |
| …with local variables | 8,478 |
| …with line info | 14,764 |
| Address → line entries | 213,675 |
| Parameters (named, typed, register/stack) | 31,209 |
| Local variables | 83,924 |
| Data types | 6,773 |
| Structs / unions | 5,970 (13,351 fields with offsets) |
| Member functions | 41,108 |
| Enums / constants | 407 / 5,799 |
| Typedefs | 571 |
| Globals | 9,600 (4,992 with address) |
| Source files | 956 (926 unique paths) |
| `.text` covered by sized functions | 2,956,272 / 2,991,752 B = **98.8%** |

Example (from `symbols/functions.cpp`):

```c
/* 00100008 000000dc */ float physics::line_test::GetClosestCollisionDistance(
    MAv4ref start, MAv4ref end, PHobject *ignore, PHushort test_type,
    PHint terrain_check, float expand, water_test_enum water_test) {
	MAv4 direction;
	float length;
	PHLineCollisionResult collision_result;
	PHLineCollisionParameters params;
}
```

## Files in `symbols/`

| File | Description |
|---|---|
| `all.json` | Complete database (`stdump json`, CCC JSON format v15) |
| `functions.cpp` / `types.cpp` / `globals.cpp` / `labels.cpp` | `stdump` C++ dumps |
| `functions.csv` | address, size, name, source file, frame size, param/local/line counts |
| `lines.csv` | 213,675 rows: address, line, function, file |
| `sources.txt` | 956 translation units with first address |
| `symtab_funcs.txt` | raw ELF `FUNC` symbols (mangled) |
| `vu_lines.csv` | VU microcode line map |
| `stats.json` | numbers above, machine-readable |
| `README.md` | original summary from the OpenCode session |
| `snprofil.json`, `irx/` | IOP module dumps |

## Caveats

- 5,145 function records have no address (declarations, inlined or not linked in).
- 3,738 defined functions have no line info.
- About 9,000 functions have no recorded locals, so they need more manual work.
- 2 functions get their addresses discarded by `ccc` as suspicious (local
  static helpers inside `IVehicle::Draw`).
- 94 "Type lookup failed" warnings on Ghidra import: types only ever referenced
  by name (`PHbaseObj` ×44, `ReleaseInfo` ×12, `PHengine` ×5, `STask`, `BPRegion`, …).
  These get placeholder types.
- Review build: retail code may differ.
