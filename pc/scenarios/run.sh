#!/bin/sh
# usage: pc/scenarios/run.sh NAME [VAR=VALUE ...]
# Runs scenario NAME (pc/scenarios/NAME.press) with DPL_PC_FIXED_TIME, from its snapshot when it has one, on a fresh
# memory card (a copy of the scenario's card when it names one), until its exit frame. Extra VAR=VALUE pairs are
# passed through (e.g. DPL_PC_SHOT=7100,7200  DPL_PC_COVERAGE_OUT=/tmp/x.txt  DPL_PC_HASH_ARENA=portable).
# Env: DPL_PC_EXE (default pc/build/dpl_pc), DPL_GAME_DIR (folder with SLES_535.56), SCEN_WORK (card/shot folder,
# default /tmp/dpl_scenario_NAME).
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
N=$1; shift
F=$HERE/$N.press
[ -f "$F" ] || { echo "no scenario $F" >&2; exit 2; }
field() { sed -n "s/^# $1: *//p" "$F"; }
SNAP=$(field snapshot); EX=$(field exit); MC=$(field memcard)
PRESS=$(grep -v '^#' "$F" | tr -d ' ' | paste -sd,)
EXE=${DPL_PC_EXE:-$HERE/../build/dpl_pc}
GAME=${DPL_GAME_DIR:-"$HOME/Desktop/DPL/Driver - Parallel Lines (Feb 6, 2006 20/Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)"}
W=${SCEN_WORK:-/tmp/dpl_scenario_$N}
rm -rf "$W/mc"; mkdir -p "$W/shots"
[ -n "$MC" ] && cp -r "$HERE/$MC" "$W/mc"
SL=""; [ -n "$SNAP" ] && [ "$SNAP" != none ] && SL="DPL_PC_SNAPSHOT_LOAD=$HERE/../snapshots/$SNAP"
cd "$GAME"
exec env DPL_PC_FIXED_TIME=1 DPL_PC_MEMCARD="$W/mc" DPL_PC_SHOT_DIR="$W/shots" DPL_PC_PRESS="$PRESS" \
	DPL_PC_EXIT_AFTER="$EX" $SL "$@" "$EXE"
