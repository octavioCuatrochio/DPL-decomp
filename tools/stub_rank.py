#!/usr/bin/env python3
"""Rank the TODO files by how many of their functions are still AUTOPORT_FAIL stubs.

Usage: python3 -I tools/stub_rank.py [-n N] [--all] [--blocked] [--by bytes|stubs|pct]
       python3 -I tools/stub_rank.py --functions [-n N] [--all] [--blocked] [--md FILE]

  -n N        show the top N (default 30; 0 = all)
  --all       include ticked [x] files too
  --blocked   include BLOCKED files (hidden by default: they wait on something else)
  --by        sort key: stubs (default) = stubbed function count, bytes = PS2 code size of the stubs,
              pct = share of the file's functions that are stubs, leaf = callees first: level 0 = every
              file it calls (jal, from the ELF) is ticked; level k = it calls only ticked and level < k files.
              A ticked callee runs for real in the caller's test instead of being mocked. Within a level:
              most calling files first (it unblocks most), then stub bytes.

  --functions rank single stubbed functions by PS2 code size instead of files
  --md FILE   write the ranking (files, or functions with --functions) as a Markdown checklist to FILE

Columns: stub functions / all functions of the file, PS2 bytes of the stubbed functions, status line."""
import argparse, csv, json, os, re, struct

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MARK = re.compile(r"^// 0x([0-9a-f]+) (\S+)")
NAMES = {}


def functions(path):
    """addr -> body text, for every '// 0xADDR name' marker followed by a body."""
    out, cur, body, depth = {}, None, [], 0
    for line in open(path, errors="replace"):
        m = MARK.match(line)
        if m and depth == 0:
            cur, body = int(m.group(1), 16), []
            NAMES[cur] = m.group(2)
            continue
        if cur is not None:
            body.append(line)
            depth += line.count("{") - line.count("}")
            if depth <= 0 and "{" in "".join(body):
                out[cur] = "".join(body)
                cur, depth = None, 0
    return out


ELF = os.path.join(os.path.expanduser("~"), "Desktop/DPL/Driver - Parallel Lines (Feb 6, 2006 20/"
                   "Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)/SLES_535.56")


def text_reader(path):
    """addr -> 32-bit word reader over the ELF's executable sections."""
    b = open(os.environ.get("DPL_PS2_ELF", path), "rb").read()
    shoff, = struct.unpack_from("<I", b, 0x20)
    shentsize, shnum = struct.unpack_from("<HH", b, 0x2E)
    secs = []
    for i in range(shnum):
        _, typ, flags, addr, off, size = struct.unpack_from("<IIIIII", b, shoff + i * shentsize)
        if typ == 1 and flags & 4:                      # PROGBITS, executable
            secs.append((addr, off, size))
    def word(a):
        for addr, off, size in secs:
            if addr <= a < addr + size:
                return struct.unpack_from("<I", b, off + a - addr)[0]
        return None
    return word


def call_graph(size, file_of):
    """file -> {called file} from every function's jal targets."""
    word = text_reader(ELF)
    starts = sorted(size)
    edges = {}
    for a in starts:
        f = file_of.get(a)
        if not f:
            continue
        for pc in range(a, a + size[a], 4):
            w = word(pc)
            if w is None or w >> 26 != 3:
                continue
            t = (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            g = file_of.get(t)
            if g and g != f:
                edges.setdefault(f, set()).add(g)
    return edges


def leaf_levels(files, edges, done):
    """file -> (level, number of listed files calling it)."""
    pending = set(files)
    level, lv = {}, 0
    while pending:
        ready = {f for f in pending if all(g in done or g in level for g in edges.get(f, ()) if g != f)}
        if not ready:                                   # a cycle: take the files with the fewest open callees
            fewest = min(len([g for g in edges.get(f, ()) if g not in done and g not in level]) for f in pending)
            ready = {f for f in pending if len([g for g in edges.get(f, ()) if g not in done and g not in level]) == fewest}
        for f in ready:
            level[f] = lv
        pending -= ready
        lv += 1
    callers = {f: sum(1 for c, gs in edges.items() if f in gs and c not in done) for f in files}
    return {f: (level[f], callers[f]) for f in files}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-n", type=int, default=30)
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--blocked", action="store_true")
    ap.add_argument("--by", choices=("stubs", "bytes", "pct", "leaf"), default="stubs")
    ap.add_argument("--functions", action="store_true")
    ap.add_argument("--md")
    a = ap.parse_args()
    size = {int(r["address"], 16): int(r["size"] or 0)
            for r in csv.DictReader(open(os.path.join(ROOT, "work/round8/triage_functions.csv")))}
    rows, funcs, done = [], [], set()
    for line in open(os.path.join(ROOT, "port/todo.md")):
        m = re.match(r"^- \[x\] (\S+)", line)
        if m:
            done.add(m.group(1))
    for line in open(os.path.join(ROOT, "port/todo.md")):
        m = re.match(r"^- \[([ x])\] (\S+)(.*)$", line)
        if not m:
            continue
        ticked, rel, rest = m.group(1) == "x", m.group(2), m.group(3)
        blocked = "BLOCKED" in rest
        if (ticked and not a.all) or (blocked and not a.blocked):
            continue
        path = os.path.join(ROOT, "src", rel)
        if not os.path.exists(path):
            continue
        fs = functions(path)
        stubs = [x for x, b in fs.items() if "AUTOPORT_FAIL(" in b]
        if not stubs:
            continue
        first = open(path, errors="replace").readline().strip()
        status = first[len("// STATUS: "):] if first.startswith("// STATUS: ") else "?"
        flag = "[x] " if ticked else ("BLOCKED " if blocked else "")
        funcs += [(size.get(x, 0), x, NAMES.get(x, "?"), rel, flag) for x in stubs]
        rows.append((len(stubs), len(fs), sum(size.get(x, 0) for x in stubs), rel, flag + status.split(" ")[0]))
    if a.functions:
        funcs.sort(key=lambda f: (f[0], f[3]), reverse=True)
        shown = funcs[:a.n or None]
        if a.md:
            with open(a.md, "w") as o:
                o.write("# Stubbed functions, biggest first\n\n"
                        f"Generated by `python3 -I tools/stub_rank.py --functions --md {a.md}`: "
                        f"{len(funcs)} AUTOPORT_FAIL stubs in {len(rows)} unticked, unblocked files. "
                        "Ticks are by hand; regenerate to drop finished ones.\n\n"
                        "| | bytes | address | function | file |\n|---|---:|---|---|---|\n")
                for b, x, nm, rel, fl in shown:
                    o.write(f"| [ ] | {b} | `0x{x:x}` | `{nm}` | `{fl}{rel}` |\n")
            print(f"wrote {len(shown)} functions to {a.md}")
            return
        print(f"{'bytes':>7}  address   function / file")
        for b, x, nm, rel, fl in shown:
            print(f"{b:>7}  0x{x:06x}  {nm}  ({fl}{rel})")
        print(f"-- {len(funcs)} stubbed functions in {len(rows)} files")
        return
    lv = {}
    if a.by == "leaf":
        layout = json.load(open(os.path.join(ROOT, "port/test/gen/layout.json")))["funcs"]
        file_of = {int(k, 16): os.path.normpath(v.get("pfile") or v.get("file") or "") for k, v in layout.items()}
        file_of = {k: v for k, v in file_of.items() if v and v != "."}
        lv = leaf_levels([r[3] for r in rows], call_graph(size, file_of), done)
        rows.sort(key=lambda r: (lv[r[3]][0], -lv[r[3]][1], -r[2]))
    else:
        key = {"stubs": lambda r: (r[0], r[2]), "bytes": lambda r: (r[2], r[0]),
               "pct": lambda r: (r[0] / max(r[1], 1), r[0])}[a.by]
        rows.sort(key=key, reverse=True)
    marks, tier = {}, {}
    if a.md and os.path.exists(a.md):                   # keep the hand marks ([-] tried, failed some trials)
        for line in open(a.md):
            m = re.match(r"^\| \[(.)\] \|.*`([^`]+)` \|$", line)
            if m:
                marks[m.group(2)] = m.group(1)
    if a.md:
        import sys
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import model_tier                                # suggested model per file (tools/model_tier.py)
        tri = model_tier.load_triage()
        for rel in [r[3] for r in rows] + list(marks):
            c = model_tier.classify(rel, tri)
            if c:
                tier[rel] = c[0]
        with open(a.md, "w") as o:
            o.write(f"# Files with stubbed functions, ranked by {a.by}\n\n"
                    f"Generated by `python3 -I tools/stub_rank.py --by {a.by} --md {a.md}`: {len(rows)} unticked, unblocked "
                    f"files, {sum(r[0] for r in rows)} AUTOPORT_FAIL stubs. Tick by hand; regenerate to drop finished ones.\n\n"
                    + ("Level 0: every file it calls is ticked. Level k: it calls only ticked and lower-level files; "
                       "callers = listed files that call it. model: tools/model_tier.py (haiku / sonnet / opus).\n\n"
                       "| | level | callers | model | stubs / functions | stub bytes | file |\n"
                       "|---|---:|---:|---|---:|---:|---|\n" if lv else
                       "| | stubs / functions | stub bytes | file |\n|---|---:|---:|---|\n"))
            for s_, n, b, rel, st in rows[:a.n or None]:
                mk = marks.get(rel, " ")
                if lv:
                    o.write(f"| [{mk}] | {lv[rel][0]} | {lv[rel][1]} | {tier.get(rel, '?')} | {s_} / {n} | {b} | `{rel}` |\n")
                else:
                    o.write(f"| [{mk}] | {s_} / {n} | {b} | `{rel}` |\n")
            # files marked before that have no stub left (fully written) and are not ticked: still to finish
            listed = {r[3] for r in rows}
            rest = [(rel, mk) for rel, mk in marks.items() if rel not in listed and rel not in done and mk != "x"]
            if rest:
                o.write("\n## Written, not ticked (no stub left; `[-]`: some trials fail)\n\n| | model | file |\n|---|---|---|\n")
                for rel, mk in sorted(rest):
                    o.write(f"| [{mk}] | {tier.get(rel, '?')} | `{rel}` |\n")
        print(f"wrote {len(rows[:a.n or None])} files to {a.md}")
        return
    print(f"{'lvl callers ' if lv else ''}{'stubs':>11} {'bytes':>7}  status   file")
    for s, n, b, rel, st in rows[:a.n or None]:
        pre = f"{lv[rel][0]:>3} {lv[rel][1]:>7} " if lv else ""
        print(f"{pre}{s:>5}/{n:<5} {b:>7}  {st:<8} {rel}")
    print(f"-- {len(rows)} files, {sum(r[0] for r in rows)} stubbed functions")


if __name__ == "__main__":
    main()
