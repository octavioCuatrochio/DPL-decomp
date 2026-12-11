# 1. Build overview

## Disc contents

| File | Size | Notes |
|---|---:|---|
| `SYSTEM.CNF` | 56 B | `BOOT2 = cdrom0:\SLES_535.56;1`, `VER = 1.00`, `VMODE = PAL` (file dated 2006-01-12) |
| `SLES_535.56` | 97,551,316 B | Main EE executable, **unstripped**, full debug info (dated 2006-02-06) |
| `DRIVER4.IMG` | 4,293,918,720 B | Game data archive, magic `IMG44`, proprietary and high-entropy (compressed/encrypted?). Not an ISO. |
| `DRIVER4.IM0` | 197,922,816 B | Companion archive to `DRIVER4.IMG` |
| `MODULES/` | | IOP modules, see below |

The folder name says "DONGLED": this is a review build that was meant to run
with a hardware dongle. Nothing about the dongle has been investigated yet.

## Main executable

| | |
|---|---|
| Format | ELF32 LE, `EM_MIPS`, flags `0x20924001` (noreorder, R5900, eabi64, mips3) |
| Entry | `0x001001a8` (`_start`, from `crt0.s`) |
| `.text` | starts at `0x00100000`, 2,991,752 bytes |
| SHA-256 | `024b78b2ed45ecebfe094fb17ea5a20f1ec1e0b40d2c7dcf20c8cd2565a71b7c` |

Notable sections: `.text`, `.data`, `.rodata`, `.sdata`, `.sbss`, `.bss`,
`.vudata`, `.vubss`, `.gcc_except_table`, `.debug_str`, 23 × `.DVP.overlay.*`
(VU microcode overlay stubs) + `.DVP.ovlytab`, and the debug sections
`.mdebug` (92.8 MB), `.stab`, `.stabstr`, `.symtab`, `.strtab`.

Build-machine traces: source root `z:/Projects/...`, SDK root
`Z:/SDK/PS2/PS2DK/3.02/...`, temp file
`C:/DOCUME~1/mrowley/LOCALS~1/Temp/crtD7D8.tmp`.

## IOP modules (`MODULES/`)

| Module | Likely role |
|---|---|
| `IOPRP300.IMG` | IOP replacement image (SDK 3.0.x) |
| `SIO2MAN`, `SIO2D`, `DBCMAN`, `DS2O_D`, `DS2O_S1` | Controller / SIO2 stack (`DS2O_*` probably DualShock 2 drivers, unverified) |
| `MCMAN`, `MCSERV` | Memory card |
| `LIBSD`, `SOUND`, `SOUNDM` | Sound (Sony `libsd` + the game's own sound modules) |
| `ILINK` | i.LINK (FireWire) |
| `SNPROFIL` | SN Systems profiler |

All IRX modules have empty symbol tables, **except `SNPROFIL.IRX`**, which
has a small `.mdebug` (3 functions, 2 source files; see `symbols/snprofil.json`).
`SOUND.IRX`/`SOUNDM.IRX` are the only game-specific IOP code, and they are stripped.

## Not covered by the symbols

- Anything loaded at runtime from `DRIVER4.IMG` (data, any code overlays).
- IOP modules (stripped).
