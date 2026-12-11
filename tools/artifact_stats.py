#!/usr/bin/env python3
"""Count decompiler artefacts in one or more FUNCTIONS.txt files, side by side.
Usage: artifact_stats.py label1=path1 [label2=path2 ...]"""
import re, sys
PAT = {
    "mangled names (calls)": r"\b\w+__(?:Q\d|F|C?\d)\w*\(",
    "in_* registers": r"\bin_[a-z0-9]+\w*",
    "  in_vf0": r"\bin_vf0\b",
    "  in_zero": r"\bin_zero\b",
    "extraout_*": r"\bextraout_\w+",
    "unaff_*": r"\bunaff_\w+",
    "raw ptr+offset derefs": r"\*\([a-z0-9_ ]+\*\)\([a-zA-Z_]\w* \+ 0x[0-9a-f]+\)",
    "undefinedN types": r"\bundefined\d*\b",
    "CONCAT/SUB/ZEXT ops": r"\b(?:CONCAT|SUB|ZEXT|SEXT)\d+",
    "WARNING comments": r"WARNING",
    "  unknown calling conv": r"Unknown calling convention",
    "jumptable not recovered": r"Could not recover jumptable",
}
cols = []
for arg in sys.argv[1:]:
    label, path = arg.split("=", 1)
    txt = open(path, errors="replace").read()
    nf = txt.count("@function ")
    cols.append((label, nf, {k: len(re.findall(p, txt)) for k, p in PAT.items()}))
print(f"{'':28}" + "".join(f"{c[0]:>14}" for c in cols))
print(f"{'functions':28}" + "".join(f"{c[1]:>14,}" for c in cols))
for k in PAT:
    print(f"{k:28}" + "".join(f"{c[2][k]:>14,}" for c in cols))
