# difftest (Rust): behaviour tester

Runs each function of a ported file on random inputs twice, with the same inputs on both sides:
- the original MIPS code, in an R5900 + VU0 emulator;
- the native port, compiled with clang++ against `port/test/rt.cpp`.

It then compares return values, objects, globals and calls. Agents run it through
`python3 -I tools/agent.py test FILE`, which builds the crate first; cargo does nothing when the crate is up to date.

It replaces `tools/difftest.py`, `tools/eecpu.py` and `tools/vu0.py`, removed on 2026-12-08. Their output was
byte-identical on every ticked file: same random worlds, same report text. Speed: 132 s → 27 s on
`CLifeInstance_Character.cpp`.

```
cargo build --release --offline                       # target/release/difftest
difftest FILE [--trials 40] [--seed 1] [--func 0xADDR]
difftest --build-support                              # rebuild rt.o / tables.o / mocks.o (after gen_test_tables.py)
difftest --ps2-only                                   # rebuild port/ps2_only.txt
difftest --sweep [--trials 3] [--jobs 6] [--limit N]  # PS2-side dry run of every game function -> port/build/test/sweep.txt
```

Environment variables:
- `DPL_ROOT`: repository root.
- `DPL_PS2_ELF`: the game ELF.
- `DPL_NATIVE_TIMEOUT`: seconds, default 600.
- `DPL_KEEP_RUN=1`: keep `port/build/test/run/<pid>/` with the thunks, binary and world file.

| Module | Role |
|---|---|
| `pyrand.rs` / `pyfmt.rs` | CPython's MT19937 `random` and float `repr`/`round`/`:g`, reproduced exactly so the worlds and the report text stay those of the old Python tester |
| `layout.rs` | `port/test/gen/layout.json`: PS2 types, functions, globals |
| `elf.rs`, `mem.rs` | ELF loading; EE memory (RAM, scratchpad, VU0 memory), with dirty-page snapshot and restore |
| `cpu.rs`, `vu0.rs` | R5900 interpreter (MMI, COP1, VU0 macro mode, VIF0 DMA for the microcode upload) and VU0 micro mode |
| `ps2.rs` | EE ABI, stubs and mocks, random PS2-layout world generation |
| `native.rs` | Thunks, autoport-stub mocks, clang++ build, native run, parsing its output |
| `tester.rs` | Trials, comparison, report, `--ps2-only`, `--sweep` |
