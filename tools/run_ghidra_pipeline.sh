#!/usr/bin/env bash
# Full Ghidra pipeline for SLES_535.56 (see docs/05-ghidra.md for why each step exists):
#   1. stdump JSON (extension's own stdump) -> fix base-class offsets (bits, not bytes)
#   2. import with analysis options set (demangler v2/GNU, no data archives, no param ID)
#   3. constant registers (zero_qw, vf0, gp) before analysis
#   4. STABS import from the fixed JSON; replace legacy root typedefs (reopen crash);
#      default calling convention; rebuild parameter storage with the real ABI
#      (128-bit vector args, missing unnamed params) and demangled names;
#      math types (MAv4/MAm4...) retyped from 128-bit ints to floats
#   (language: VU0 semantics installed by tools/install_vu_semantics.sh)
#   5. auto-analysis
#   6. export triage facts + all decompiled function bodies (uncc format)
#   7. export the whole program as C (header with all types/prototypes + .c bodies)
# Usage: tools/run_ghidra_pipeline.sh [project_name]   (default: driver4)
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(dirname "$HERE")"
PROJ_DIR="$HOME/ghidra_proj"
PROJ="${1:-driver4}"
GHIDRA="$HOME/Desktop/ghidra_12.2_PUBLIC"
STDUMP="$GHIDRA/Ghidra/Extensions/ghidra-emotionengine-reloaded/os/linux_x86_64/stdump"
ELF="$HOME/Desktop/DPL/Driver - Parallel Lines (Feb 6, 2006 20/Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)/SLES_535.56"
W="$ROOT/work"
mkdir -p "$W" "$PROJ_DIR/${PROJ}_logs" "$ROOT/compile/ghidra_export"

"$STDUMP" json "$ELF" > "$W/stabs_plugin.json" 2> "$W/stabs_plugin.err"
python3 -I "$HERE/fix_stabs_json.py" "$W/stabs_plugin.json" "$W/stabs_fixed.json"
awk '{print $1"\t"$3}' "$ROOT/symbols/symtab_funcs.txt" | sed 's/^0*//' > "$W/mangled.tsv"
python3 -I "$HERE/gen_vtable_impls.py" "$ELF" "$W/stabs_fixed.json" "$W/vtable_impls.tsv"

# /tmp is a 15 GB RAM disk that fills up: keep Ghidra's database temp files on disk.
mkdir -p "$HOME/ghidra_proj/tmp"
export _JAVA_OPTIONS="-Djava.io.tmpdir=$HOME/ghidra_proj/tmp"
GHIDRA_HEADLESS_MAXMEM="${GHIDRA_HEADLESS_MAXMEM:-6G}" "$GHIDRA/support/analyzeHeadless" \
  "$PROJ_DIR" "$PROJ" -import "$ELF" -processor "r5900:LE:32:default" -overwrite \
  -scriptPath "$HERE/ghidra_scripts" \
  -preScript ConfigureAnalysis.java \
  -preScript SetConstantRegisters.java 0x0045a270 \
  -preScript RunStabsImport.java "$ELF" "$W/stabs_fixed.json" \
  -preScript FixLegacyTypedefs.java \
  -preScript RetypeVectorTypes.java \
  -preScript SetDefaultCallingConvention.java \
  -preScript FixSignatures.java "$W/mangled.tsv" \
  -postScript FixVtables.java "$W/vtable_impls.tsv" \
  -postScript FillOpaqueStructs.java \
  -postScript ExportPs2Triage.java "$W/triage" \
  -postScript CCCDecompileAllParallel.java "$W/FUNCTIONS.txt" 120 \
  -postScript ExportCompilableC.java "$ROOT/compile/ghidra_export/dpl.c" \
  -analysisTimeoutPerFile 7200 \
  > "$PROJ_DIR/${PROJ}_logs/pipeline.log" 2>&1
echo "done: $PROJ_DIR/${PROJ}_logs/pipeline.log"
