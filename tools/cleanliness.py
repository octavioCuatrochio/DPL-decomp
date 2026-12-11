#!/usr/bin/env python3
"""Cleanliness of the translated source: how much of each ok function is still decompiler output rather than code a
person would write. Counts, per translated function (stubs excluded), the artefact kinds below; prints totals and
per-100-lines rates, and writes work/autoport/clean.tsv (one row per function) for comparisons between runs.

  python3 -I tools/cleanliness.py                  # summary of src/
  python3 -I tools/cleanliness.py --compare OLD.tsv # the same, with the change against an earlier clean.tsv
  python3 -I tools/cleanliness.py --worst KIND     # the functions with the most of one kind
"""
import argparse
import csv
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "src")
OUT = os.path.join(ROOT, "work/autoport/clean.tsv")

SCALARS = r"(?:unsigned |signed |const )*(?:int|uint|short|ushort|char|uchar|byte|long|float|double|bool|u?int(?:8|16|32|64)_t|undefined\d?|long128|__int128)"
KINDS = [
    # (name, regex, what it is)
    ("temps", r"\b[a-z]{1,4}[A-Z]{0,3}[a-z]{0,2}Var\d+(?:_\d+)?\b", "Ghidra temporaries (uVar1, pMVar7) uses"),
    ("in_regs", r"\b(?:in|unaff|extraout)_\w+", "register artefacts"),
    ("lanes", r"\bAP_F4\(", "long128 lane views AP_F4(v)[i]"),
    ("pieces", r"\bAP_LN(?:SET)?<", "128-bit register pieces AP_LN / AP_LNSET"),
    ("vec_scaffold", r"\bAP_(?:VEC|VU0_SIN|VU0_COS)\b", "vector bit-casts / microprogram wrappers"),
    ("helpers", r"\b(?:CONCAT\d+|SUB\d+|ZEXT\d+|SEXT\d+|BITCAST|CARRY\d|SCARRY\d|SBORROW\d|POPCOUNT)\(", "Ghidra helper calls"),
    ("ptr_casts", r"\((?:const )?(?:struct )?[A-Za-z_][\w:]*(?: \*+| \*const)\)", "pointer casts"),
    ("scalar_casts", r"\(" + SCALARS + r"\)(?=\s*[\w(*&-])", "scalar casts"),
    ("int_ptr", r"\((?:u?int|uint32_t)\)\s*&?\w+(?:->\w+)*\s*[+|-]\s*(?:0x)?[0-9a-f]+\b", "pointer arithmetic through int"),
    ("raw_fields", r"\bfield\d*_0x[0-9a-f]+\b", "unnamed fields (field_0xN)"),
    ("aliases", r"\b\w+__(?:p|s\d+|rv[0-9a-f]+)\b", "synthetic locals (x__p, x__s4, __rvN)"),
    ("gotos", r"\bgoto\b", "gotos"),
    ("labels", r"^\s*LAB_\w+:", "Ghidra labels"),
    ("raw_nulls", r"\([\w:]+ \*\)0x0\b", "typed null literals ((T *)0x0)"),
]
RX = [(n, re.compile(r, re.M)) for n, r, _ in KINDS]
RE_FUNC = re.compile(r"^// 0x([0-9a-f]+) (.*)$", re.M)


def functions(path):
    text = open(path, errors="replace").read()
    if not text.startswith("// STATUS: AUTO"):
        return
    ms = list(RE_FUNC.finditer(text))
    for i, m in enumerate(ms):
        body = text[m.end():ms[i + 1].start() if i + 1 < len(ms) else len(text)]
        if "AUTOPORT_FAIL(" in body or "PS2_STUB(" in body:
            continue
        # code lines only: drop the PS2 locals comments and blank lines
        code = "\n".join(l for l in body.split("\n") if l.strip() and not l.lstrip().startswith("//"))
        yield m.group(1), m.group(2), code


def scan():
    rows = []
    for d, _, fs in os.walk(SRC):
        for f in sorted(fs):
            if not f.endswith((".cpp", ".h", ".c")):
                continue
            p = os.path.join(d, f)
            rel = os.path.relpath(p, SRC)
            for addr, name, code in functions(p):
                r = {"file": rel, "addr": addr, "name": name, "lines": code.count("\n") + 1}
                for n, rx in RX:
                    r[n] = len(rx.findall(code))
                r["clean"] = int(all(r[n] == 0 for n, _ in RX))
                rows.append(r)
    rows.sort(key=lambda r: (r["file"], r["addr"]))
    return rows


def totals(rows):
    t = {"functions": len(rows), "lines": sum(r["lines"] for r in rows), "clean": sum(r["clean"] for r in rows)}
    for n, _ in RX:
        t[n] = sum(r[n] for r in rows)
    return t


def load(path):
    with open(path) as fh:
        rows = list(csv.DictReader(fh, delimiter="\t"))
    for r in rows:
        for k in list(r):
            if k not in ("file", "addr", "name"):
                r[k] = int(r[k])
    return rows


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--compare", help="an earlier clean.tsv")
    ap.add_argument("--worst", help="list the functions with the most of this kind")
    ap.add_argument("-n", type=int, default=20)
    ap.add_argument("--out", default=OUT)
    a = ap.parse_args()
    rows = scan()
    if a.worst:
        for r in sorted(rows, key=lambda r: -r[a.worst])[:a.n]:
            print(f"{r[a.worst]:6}  {r['file']}  {r['addr']}  {r['name']}")
        return
    os.makedirs(os.path.dirname(a.out), exist_ok=True)
    cols = ["file", "addr", "name", "lines", "clean"] + [n for n, _ in RX]
    with open(a.out, "w", newline="") as fh:
        w = csv.DictWriter(fh, cols, delimiter="\t")
        w.writeheader()
        w.writerows(rows)
    t = totals(rows)
    old = totals(load(a.compare)) if a.compare else None
    per = lambda tt, k: 100.0 * tt[k] / max(tt["lines"], 1)
    print(f"{'translated functions':28}{t['functions']:>9}" + (f"   ({t['functions'] - old['functions']:+})" if old else ""))
    print(f"{'code lines':28}{t['lines']:>9}" + (f"   ({t['lines'] - old['lines']:+})" if old else ""))
    print(f"{'artefact-free functions':28}{t['clean']:>9}  {100.0 * t['clean'] / max(t['functions'], 1):5.1f}%"
          + (f"   ({t['clean'] - old['clean']:+})" if old else ""))
    print(f"\n{'kind':14}{'count':>9}{'/100 lines':>12}" + ("   change" if old else "") + "   what")
    for n, _, what in KINDS:
        ch = f"   {t[n] - old[n]:+7}" if old else ""
        print(f"{n:14}{t[n]:>9}{per(t, n):>12.2f}{ch}   {what}")
    print(f"\n-> {os.path.relpath(a.out, ROOT)}")


if __name__ == "__main__":
    sys.exit(main())
