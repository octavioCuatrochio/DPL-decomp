#!/usr/bin/env python3
"""Rank every source file by how ready it is for the PC port.

Inputs (decomp/ layout):
  symbols/functions.csv          address -> name, size, original source file
  work/FUNCTIONS.txt             Ghidra decompiler output ("@function <hex>" blocks)
  work/FUNCTIONS.txt.errors.tsv  functions that failed to decompile
  work/triage.funcs.tsv          per-function VU0/MMI/hardware-register counts
  work/triage.calls.tsv          call graph

Outputs:
  work/triage_functions.csv  one row per function with its flags
  work/triage_files.csv      one row per source file with its bucket
  stdout                     summary

Buckets (per file):
  runtime   SDK / libgcc / newlib / Sony libs: replace with PC equivalents, don't port
  platform  PS2-specific folder (…/Ps2/…) or mostly hardware code: rewrite for PC
  auto      every function decompiled cleanly, no PS2 instructions, no hardware access,
            no calls into PS2 libraries: candidates for automatic conversion
  vecmath   like auto, but uses VU0 macro / MMI instructions (usually inlined vector
            math): mechanical replacement with a portable vector library
  manual    decompiled, but has decompiler artefacts or calls PS2 libraries
  broken    at least one function failed to decompile or has bad-data/jumptable errors
"""
import csv, os, re, sys, collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SYM = os.path.join(ROOT, "symbols")
WORK = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, "work")

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))


def rel_path(p):
    """Same mapping as make_sources_txt.py."""
    p = (p or "").replace("\\", "/")
    if not p:
        return "(no file)"
    m = re.search(r"(?i)^[a-z]:/projects/(.*)$", p)
    if m:
        return "Projects/" + m.group(1)
    if "/usr/local/sce/" in p:
        return "sce/" + p.split("/usr/local/sce/", 1)[1]
    if re.match(r"(?i)^[a-z]:/", p):
        return "other/" + p[3:]
    return "sce/unknown/" + p.lstrip("./")


def is_runtime(path):
    return path.startswith("sce/") or path == "(no file)"


def is_ps2_folder(path):
    return re.search(r"(?i)/ps2(/|_)", path) is not None or "/PS2_Renderer/" in path


SONY_LIB_FILES_RE = re.compile(r"^sce/unknown/")
HARD_RE = re.compile(r"halt_baddata|Bad instruction|Could not recover jumptable|BADSPACEBASE|"
                     r"Unable to track spacebase|Removing unreachable block")
SOFT_RE = re.compile(r"\b(unaff_\w+|in_[a-z0-9]+\w*|extraout_\w+)\b")


def load_functions():
    funcs = {}
    with open(os.path.join(SYM, "functions.csv"), newline="") as f:
        for r in csv.DictReader(f):
            if not r["address"]:
                continue
            a = int(r["address"], 16)
            funcs[a] = {
                "address": a, "name": r["name"], "size": int(r["size"] or 0),
                "file": rel_path(r["source_file"]),
                "n_locals": int(r["n_locals"] or 0),
            }
    return funcs


def load_bodies():
    bodies, cur, buf = {}, None, []
    path = os.path.join(WORK, "FUNCTIONS.txt")
    with open(path, errors="replace") as f:
        for line in f:
            if line.startswith("@function "):
                if cur is not None:
                    bodies[cur] = "".join(buf)
                cur, buf = int(line.split()[1], 16), []
            else:
                buf.append(line)
    if cur is not None:
        bodies[cur] = "".join(buf)
    return bodies


def load_tsv(name):
    path = os.path.join(WORK, name)
    if not os.path.exists(path):
        return []
    with open(path, newline="") as f:
        return list(csv.DictReader(f, delimiter="\t"))


def main():
    funcs = load_functions()
    bodies = load_bodies()
    failed = {int(r["address"], 16) for r in load_tsv("FUNCTIONS.txt.errors.tsv")}
    hw = {int(r["address"], 16): r for r in load_tsv("triage.funcs.tsv")}
    calls = collections.defaultdict(set)
    for r in load_tsv("triage.calls.tsv"):
        calls[int(r["caller"], 16)].add(int(r["callee"], 16))

    def is_ps2_lib(addr):
        f = funcs.get(addr)
        name = f["name"] if f else (hw.get(addr, {}).get("name") or "")
        if re.match(r"_?sce", name):
            return True
        return bool(f) and (SONY_LIB_FILES_RE.match(f["file"]) or is_ps2_folder(f["file"]))

    rows = []
    for a, f in sorted(funcs.items()):
        body = bodies.get(a)
        h = hw.get(a, {})
        r = dict(f)
        r["address"] = "%08x" % a
        r["decompiled"] = body is not None and a not in failed
        r["hard_issues"] = len(HARD_RE.findall(body)) if body else 0
        r["soft_artifacts"] = len(SOFT_RE.findall(body)) if body else 0
        r["n_vu0"] = int(h.get("n_vu0") or 0)
        r["n_mmi"] = int(h.get("n_mmi") or 0)
        r["n_hwref"] = int(h.get("n_hwref") or 0) + int(h.get("n_scratchpad") or 0)
        r["ps2_lib_calls"] = sum(1 for c in calls.get(a, ()) if is_ps2_lib(c))
        rows.append(r)

    with open(os.path.join(WORK, "triage_functions.csv"), "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
        w.writeheader()
        w.writerows(rows)

    by_file = collections.defaultdict(list)
    for r in rows:
        by_file[r["file"]].append(r)

    files = []
    for path, rs in by_file.items():
        n = len(rs)
        size = sum(r["size"] for r in rs)
        dec = sum(r["decompiled"] for r in rs)
        hard = sum(r["hard_issues"] for r in rs)
        soft = sum(r["soft_artifacts"] for r in rs)
        vec = sum(r["n_vu0"] + r["n_mmi"] for r in rs)
        hwr = sum(r["n_hwref"] for r in rs)
        libc = sum(r["ps2_lib_calls"] for r in rs)
        hw_funcs = sum(1 for r in rs if r["n_hwref"])
        if is_runtime(path):
            bucket = "runtime"
        elif is_ps2_folder(path) or hw_funcs * 3 > n:
            bucket = "platform"
        elif dec < n or hard:
            bucket = "broken"
        elif hwr or libc or soft > n:
            bucket = "manual"
        elif vec:
            bucket = "vecmath"
        else:
            bucket = "auto"
        files.append({
            "file": path, "bucket": bucket, "functions": n, "code_bytes": size,
            "decompiled": dec, "hard_issues": hard, "soft_artifacts": soft,
            "vu0_mmi_insns": vec, "hw_refs": hwr, "ps2_lib_calls": libc,
        })

    order = ["auto", "vecmath", "manual", "broken", "platform", "runtime"]
    files.sort(key=lambda x: (order.index(x["bucket"]), -x["code_bytes"]))
    with open(os.path.join(WORK, "triage_files.csv"), "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(files[0].keys()))
        w.writeheader()
        w.writerows(files)

    tot_bytes = sum(x["code_bytes"] for x in files)
    print(f"functions: {len(rows)}  decompiled: {sum(r['decompiled'] for r in rows)}  "
          f"failed: {sum(not r['decompiled'] for r in rows)}")
    print(f"{'bucket':10} {'files':>6} {'funcs':>7} {'bytes':>10} {'share':>6}")
    for b in order:
        xs = [x for x in files if x["bucket"] == b]
        nb = sum(x["code_bytes"] for x in xs)
        print(f"{b:10} {len(xs):6} {sum(x['functions'] for x in xs):7} {nb:10,} "
              f"{100 * nb / tot_bytes:5.1f}%")


if __name__ == "__main__":
    main()
