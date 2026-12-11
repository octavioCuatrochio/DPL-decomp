#!/usr/bin/env bash
# Patch ghidra-emotionengine-reloaded's r5900 language with real VU0 semantics
# (tools/gen_vu_semantics.py) and recompile the .sla. Originals stay in
# tools/ee_languages_original; to undo, copy them back and recompile.
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
LANG="$HOME/Desktop/ghidra_12.2_PUBLIC/Ghidra/Extensions/ghidra-emotionengine-reloaded/data/languages"
python3 -I "$HERE/gen_vu_semantics.py" "$LANG"
cd "$LANG"
"$HOME/Desktop/ghidra_12.2_PUBLIC/support/sleigh" r5900.slaspec r5900.sla
echo "installed: $LANG/r5900.sla"
