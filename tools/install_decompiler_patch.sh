#!/usr/bin/env bash
# Rebuild Ghidra's native decompiler with tools/decompiler_bitcast.patch and
# install it. The patch prints a CAST between a float and an integer of the same
# size (a bit reinterpretation, e.g. after mfc1/mtc1) as BITCAST(type, expr),
# because a C cast would convert the value instead. compile/ghidra_helpers.h
# defines BITCAST. The original binary is kept in tools/decompiler_original/.
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
G="$HOME/Desktop/ghidra_12.2_PUBLIC"
B="$HOME/ghidra_proj/decompiler_build"
OS="$G/Ghidra/Features/Decompiler/os/linux_x86_64"
rm -rf "$B"; mkdir -p "$B"
cp -r "$G/Ghidra/Features/Decompiler/src/decompile/cpp" "$B/"
cd "$B/cpp"
patch -p0 printc.cc < "$HERE/decompiler_bitcast.patch"
make -j8 ghidra_opt
mkdir -p "$HERE/decompiler_original"
[ -f "$HERE/decompiler_original/decompile" ] || cp -p "$OS/decompile" "$HERE/decompiler_original/decompile"
cp ghidra_opt "$OS/decompile"
echo "installed patched decompiler: $OS/decompile"
