# 4. Toolchain

## SDK

Sony PS2 SDK **3.0.2**: paths `Z:/SDK/PS2/PS2DK/3.02/usr/local/sce/...`,
`IOPRP300.IMG`. The runtime libraries (libgcc, newlib, libio, libstdc++ `g++-2`
headers) come from the SDK's **ee-gcc 2.9x**.

## Compiler for the game code: not confirmed

The exact compiler and version matter for a **matching** decomp, and they are not confirmed.

Evidence so far:

| Observation | Points to |
|---|---|
| GCC writes `gcc2_compiled.` into **every** translation unit's STABS. It appears only **2 times** in the whole ELF (in `crt0` and a build-machine temp file `crtD7D8.tmp`), versus 956 translation units. | Game code **not** compiled by ee-gcc |
| `__gnu_compiled_c` only in libgcc/newlib units | Runtime libs are GCC (expected) |
| STABS-in-`.mdebug` with GCC 2.x mangling (`Name__Q2...`, `_25nVehicleHardcodedDefaults$static_true`), `.gcc_except_table` | Compatible with **Metrowerks CodeWarrior for PS2**, which emitted GCC-compatible ABI and debug format |
| Single `@stabs` marker after the first source file | Consistent with Metrowerks' output |
| No version string (`Metrowerks`, `mwcc`, `CodeWarrior`, `SN`, `ProDG`, `snc`) anywhere in the ELF | Version must be inferred from code generation |
| `SNPROFIL.IRX` (SN Systems profiler) present | SN tools were in use (debugger/profiler), which doesn't settle the compiler |

**Working assumption:** Metrowerks CodeWarrior for PS2 (version unknown, ~2005
era, probably 3.x), with ee-gcc runtime libraries.

### How to confirm

1. Pick a few small leaf functions with known source lines (e.g. getters in
   `AIFelonySystemFelonyDataClass`) and compare the prologues/epilogues, register
   allocation and `nop`/delay-slot scheduling against known MWCC-PS2 and ee-gcc output.
2. Try them on decomp.me with each PS2 compiler it offers, and see which can
   produce an exact match.
3. Look for MWCC-specific runtime helpers (`__ptmf_*`, `__destroy_*`,
   Metrowerks `__start` patterns) in `symbols/symtab_funcs.txt`.
