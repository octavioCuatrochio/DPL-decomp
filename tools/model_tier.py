#!/usr/bin/env python3
"""Classify TODO files by the model they need: haiku, sonnet or opus.

Usage: python3 -I tools/model_tier.py [FILE...] [-n N] [--all] [--explain]
       python3 -I tools/model_tier.py --summary

  FILE        classify these files (paths as in port/todo.md); default: every unticked, unblocked file
  -n N        show N files (default: all)
  --all       include ticked [x] files
  --explain   print each file's functions with their score and the reasons
  --summary   only the count of files and stubbed functions per tier

What is scored: the functions still to port (AUTOPORT_FAIL stubs; for a file with none, every function, since it
is a written-but-failing [-] file being finished). Each function gets points from the triage data
(work/round8/triage_functions.csv) and the skeleton:

  size        1 point per 100 bytes of PS2 code
  vecmath     +3 if it has 8+ VU0 macro / MMI instructions (+1 below 8), +1 per 20 of them (lane-by-lane work)
  hard        +6 if Ghidra had hard problems (unreachable blocks, lost jump tables, round-8 timeouts):
              the asm has to be read directly
  asm only    +8 if Ghidra did not decompile it at all
  artifacts   +1 per 10 soft artifacts (in_/unaff_/CONCAT... to resolve from asm)
  inlined     +3 if its locals show inlined fuz containers (fixed_list/fixed_node/fixed_vector) or
              HamsterRandom: code that must stay inline and match node layouts exactly
  hw          +4 if it touches PS2 hardware addresses (decide PS2-ONLY vs game code)

Function tier: haiku < 4 points <= sonnet < 18 points <= opus. A file takes its hardest function's tier, and moves
up one tier when the work adds up: haiku -> sonnet at 12+ points in all; sonnet -> opus at 10 KB+ of PS2 code to
port, or 3+ functions of 12+ points (a long file whose context has to be managed). Many small, similar
functions (template instances) don't move a file up by count alone.

The thresholds are a first guess; tune them when results come in (a file that came back [-] or BLOCKED from a
tier is evidence that it belongs one tier up)."""
import argparse, csv, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from stub_rank import functions  # noqa: E402

TIERS = ("haiku", "sonnet", "opus")
LIMITS = (4, 18)                     # function points: < 4 haiku, < 18 sonnet, else opus
HAIKU_UP = 12                        # total points: haiku file -> sonnet
OPUS_BYTES, OPUS_NEAR = 10000, 3       # sonnet file -> opus: PS2 bytes to port, or this many 12+ point functions
INLINED = re.compile(r"fixed_list|fixed_node|fixed_vector|fixed_map|HamsterRandom", re.I)


def load_triage():
    t = {}
    for r in csv.DictReader(open(os.path.join(ROOT, "work/round8/triage_functions.csv"))):
        t[int(r["address"], 16)] = r
    return t


def score(addr, body, tri):
    """(points, reasons) of one function."""
    r = tri.get(addr, {})
    num = lambda k: int(r.get(k) or 0)
    pts, why = 0.0, []
    size = num("size")
    pts += size / 100
    why.append(f"{size}B")
    vm = num("n_vu0") + num("n_mmi")
    if vm:
        pts += (3 if vm >= 8 else 1) + vm / 20
        why.append(f"vecmath {vm}")
    if num("hard_issues"):
        pts += 6
        why.append(f"hard {num('hard_issues')}")
    if r.get("decompiled") == "False":
        pts += 8
        why.append("asm only")
    if num("soft_artifacts"):
        pts += num("soft_artifacts") / 10
        why.append(f"artifacts {num('soft_artifacts')}")
    locals_ = "".join(l for l in body.splitlines() if l.lstrip().startswith("//"))
    if INLINED.search(locals_):
        pts += 3
        why.append("inlined containers")
    if num("n_hwref"):
        pts += 4
        why.append(f"hw {num('n_hwref')}")
    return pts, why


def tier_of(pts):
    return 0 if pts < LIMITS[0] else 1 if pts < LIMITS[1] else 2


def classify(rel, tri):
    """(tier name, total points, [(addr, points, reasons, is_stub)]) of one file, or None."""
    path = os.path.join(ROOT, "src", rel)
    if not os.path.exists(path):
        return None
    fs = functions(path)
    stubs = {a for a, b in fs.items() if "AUTOPORT_FAIL(" in b}
    work = stubs or set(fs)
    rows = []
    for a in sorted(work):
        p, why = score(a, fs[a], tri)
        rows.append((a, p, why, a in stubs))
    if not rows:
        return None
    t = max(tier_of(p) for _, p, _, _ in rows)
    total = sum(p for _, p, _, _ in rows)
    nbytes = sum(int(tri.get(a, {}).get("size") or 0) for a, _, _, _ in rows)
    if t == 0 and total >= HAIKU_UP:
        t = 1
    elif t == 1 and (nbytes >= OPUS_BYTES or sum(1 for _, p, _, _ in rows if p >= 12) >= OPUS_NEAR):
        t = 2
    return TIERS[t], total, rows


def todo_files(include_ticked):
    out = []
    for line in open(os.path.join(ROOT, "port/todo.md")):
        m = re.match(r"^- \[([ x])\] (\S+)(.*)$", line)
        if not m or "BLOCKED" in m.group(3) or (m.group(1) == "x" and not include_ticked):
            continue
        out.append(m.group(2))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*")
    ap.add_argument("-n", type=int, default=0)
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--explain", action="store_true")
    ap.add_argument("--summary", action="store_true")
    a = ap.parse_args()
    tri = load_triage()
    files = a.files or todo_files(a.all)
    res = [(rel, classify(rel, tri)) for rel in files]
    res = [(rel, c) for rel, c in res if c]
    if a.summary:
        for t in TIERS:
            sel = [c for _, c in res if c[0] == t]
            nstub = sum(sum(1 for r in c[2] if r[3]) for c in sel)
            print(f"{t:<7} {len(sel):>4} files  {nstub:>5} stubbed functions")
        return
    order = {t: i for i, t in enumerate(TIERS)}
    res.sort(key=lambda x: (order[x[1][0]], x[1][1]))
    print(f"{'tier':<7} {'points':>7}  file")
    for rel, (t, total, rows) in res[:a.n or None]:
        print(f"{t:<7} {total:>7.1f}  {rel}")
        if a.explain:
            for addr, p, why, stub in rows:
                print(f"           0x{addr:06x} {p:>5.1f} {TIERS[tier_of(p)]:<6} {'stub ' if stub else ''}{', '.join(why)}")


if __name__ == "__main__":
    main()
