#!/usr/bin/env python3
"""Original names for Ghidra's register temporaries, from the STABS locals.

STABS records each local's register and the pc range of its block; tools/ghidra_scripts/DumpVarStorage.java records,
for each variable of the decompiled C, the registers its instances live in and the pcs that define / read them. A
temporary (uVar3, fVar12...) gets a STABS name when every one of its register instances that some STABS local covers
is covered by the same name, and no instance sits in a register that holds other STABS locals but none at that pc:

  vote(reg, pc) = the names of the STABS locals held in reg whose block contains pc (blocks with a range), or, when
                  the function has no ranged local in reg, the one name ever held there (empty-range blocks: inlined
                  code).

Renaming changes no behaviour; this only decides which name is right. Only functions whose decompiled C (SHA-1) is
byte-identical to the text the translator uses get names: the dump must describe the same decompilation.

  python3 -I tools/stabs_names.py   ->  work/autoport/stabs_names.tsv  (addr, ghidra_name, stabs_name)
"""
import collections
import hashlib
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import autoport  # noqa: E402

ROOT = autoport.ROOT
DUMP = os.path.join(ROOT, "work/autoport/varstorage.tsv")
DUMP_REDO = os.path.join(ROOT, "work/autoport/varstorage_redo.tsv")   # functions re-decompiled (redo_ghidra.sh)
STABS = os.path.join(ROOT, "work/stabs_fixed.json")
OUT = os.path.join(ROOT, "work/autoport/stabs_names.tsv")
RE_TEMP = re.compile(r"^[a-z]{1,4}[A-Z]{0,3}[a-z]{0,2}Var\d+(?:_\d+)?$")
RE_IDENT = re.compile(r"^[A-Za-z_]\w*$")


def ghidra_reg(st):
    """Ghidra storage -> STABS register name, or None (upper halves, VU registers, stack, temporaries)."""
    if st.endswith("_lo"):
        st = st[:-3]
    if re.fullmatch(r"(?:zero|at|v[01]|a[0-3]|t\d|s[0-8]|k[01]|gp|sp|fp|ra|f\d+)", st):
        return st
    return None


def stabs_locals():
    """function address -> [(register, low, high, name)]"""
    out = collections.defaultdict(list)
    for f in json.load(open(STABS))["files"]:
        for fn in f.get("functions", []):
            lo = (fn.get("address_range") or {}).get("low")
            if lo is None:
                continue
            for v in fn.get("locals", []):
                st = v.get("storage") or {}
                if v.get("class") != "local" or st.get("type") != "register" or not v.get("name"):
                    continue
                if st.get("register_class") not in ("gpr", "fpu") or not RE_IDENT.match(v["name"]):
                    continue
                out[lo].append((st["register"], v.get("block_low", -1), v.get("block_high", -1), v["name"]))
    return out


def main():
    M = autoport.Model()
    locs = stabs_locals()
    dump = collections.defaultdict(lambda: collections.defaultdict(list))
    hashes = {}
    redo = set()
    for path in (DUMP_REDO, DUMP):
        if not os.path.exists(path):
            continue
        this = set()
        for line in open(path):
            a, h, name, st, _size, pcs = line.rstrip("\n").split("\t")
            a = int(a, 16)
            if a in redo:
                continue
            this.add(a)
            hashes[a] = h
            dump[a][name].append((st, [int(x, 16) for x in pcs.split(",") if x]))
        redo |= this
    stats = collections.Counter()
    rows = []
    for a in sorted(dump):
        g = M.ghidra.get(a)
        if not g:
            continue
        text = g[0][:-1] if g[0].endswith("\n") else g[0]
        if hashlib.sha1(text.encode()).hexdigest() != hashes[a]:
            stats["function text differs (skipped)"] += 1
            continue
        stats["functions checked"] += 1
        L = locs.get(a, [])
        ranged = collections.defaultdict(list)
        empty = collections.defaultdict(set)
        for reg, lo, hi, n in L:
            if lo >= 0 and hi > lo:
                ranged[reg].append((lo, hi, n))
            else:
                empty[reg].add(n)
        chosen = {}
        for var, insts in dump[a].items():
            if not RE_TEMP.match(var):
                continue
            stats["temporaries"] += 1
            votes, seen_regs, bad = collections.Counter(), [], False
            for st, pcs in insts:
                reg = ghidra_reg(st)
                if reg is None:
                    continue
                for pc in pcs:
                    if ranged.get(reg):
                        ns = frozenset(n for lo, hi, n in ranged[reg] if lo <= pc < hi)
                    else:
                        ns = frozenset(empty[reg]) if len(empty.get(reg, ())) == 1 else frozenset()
                    if len(ns) > 1:
                        bad = True
                    elif ns:
                        votes[next(iter(ns))] += 1
                    # a pc whose register holds other STABS locals but none here: Ghidra merged an unrelated value
                    seen_regs.append((reg in ranged or reg in empty) and not ns)
            if bad or len(votes) != 1 or any(seen_regs):
                continue
            chosen[var] = next(iter(votes))
        # one STABS name for two Ghidra variables: Ghidra split it; number the later ones
        seen = collections.Counter()
        for var in sorted(chosen, key=lambda v: (len(v), v)):
            n = chosen[var]
            seen[n] += 1
            rows.append((a, var, n if seen[n] == 1 else f"{n}{seen[n]}"))
            stats["named"] += 1
    with open(OUT, "w") as fh:
        fh.write("addr\tghidra\tstabs\n")
        for a, v, n in rows:
            fh.write(f"{a:x}\t{v}\t{n}\n")
    for k, v in stats.items():
        print(f"{k:34}{v:>8}")
    print(f"-> {os.path.relpath(OUT, ROOT)}")


if __name__ == "__main__":
    main()
