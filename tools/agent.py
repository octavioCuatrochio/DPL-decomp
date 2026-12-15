#!/usr/bin/env python3
"""Per-file helper for porting agents (see AGENTS.md).

  agent.py show  FILE   bucket, src path, functions, known problems
  agent.py body  FILE   decompiled bodies of FILE's functions (round 8, round 7 for timeouts)
  agent.py body  ADDR   one function's body (hex address)
  agent.py asm   ADDR   disassembly of one function
  agent.py type  NAME   dpl.h definition (PS2 offsets in comments); NAME = port, original or Ghidra name
  agent.py check FILE   status line, every function present, compiles (clang++ -fsyntax-only)
  agent.py next  [AGENT]          claim the next free file for AGENT (default: $DPL_AGENT or "default");
                                  re-prints AGENT's current claim if it has one
  agent.py done  FILE             tick FILE in port/todo.md and release the claim
  agent.py block FILE REASON...   append " BLOCKED: REASON" to FILE's line and release the claim
  agent.py release FILE           drop a claim without touching port/todo.md
  agent.py unblock FILE           drop the " BLOCKED: ..." text of FILE's line (its cause is gone: queued again)
  agent.py claims                 list who holds what

FILE = path as in work/round8/triage_files.csv (e.g. Projects/Driver4/Menu/MenuGui.cpp).
"""
import csv, os, re, subprocess, sys

_P = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "port/ps2_only.txt")
PS2_ONLY = {int(l.split()[0], 16) for l in open(_P) if l.strip()} if os.path.exists(_P) else set()
_V = os.path.join(os.path.dirname(_P), "vu0_micro.txt")
VU0_MICRO = {int(l.split()[0], 16): l.split()[1] for l in open(_V) if l.strip()} if os.path.exists(_V) else {}

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
R8, R7 = os.path.join(ROOT, "work/round8"), os.path.join(ROOT, "work/round7")
ELF = os.path.expanduser("~/Desktop/DPL/Driver - Parallel Lines (Feb 6, 2006 20/"
                         "Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)/SLES_535.56")
SRC = os.path.join(ROOT, "src")


def rows(path, delim=","):
    with open(path, newline="") as f:
        return list(csv.DictReader(f, delimiter=delim))


def _marker_addrs(file):
    """Addresses of the `// 0xADDR name` markers of FILE's skeleton (extra files: triage lists them under sce/...)."""
    p = os.path.join(SRC, os.path.normpath(file))
    if not os.path.exists(p):
        return set()
    return {int(m.group(1), 16) for m in re.finditer(r"^// 0x([0-9a-fA-F]+) ", open(p, errors="replace").read(), re.M)}


def funcs_of(file):
    file = os.path.normpath(file)
    allr = rows(os.path.join(R8, "triage_functions.csv"))
    out = [r for r in allr if os.path.normpath(r["file"]) == file]
    if not out:                                     # game header outside the triage buckets (port/extra_files.tsv)
        want = _marker_addrs(file)
        out = [r for r in allr if int(r["address"], 16) in want]
    return out


def bodies(path, want):
    out, cur, buf = {}, None, []
    with open(path, errors="replace") as f:
        for line in f:
            if line.startswith("@function "):
                if cur in want:
                    out[cur] = "".join(buf)
                cur, buf = int(line.split()[1], 16), []
            elif cur in want:
                buf.append(line)
    if cur in want:
        out[cur] = "".join(buf)
    return out


def failed_r8():
    return {int(r["address"], 16): r["error"] for r in rows(os.path.join(R8, "FUNCTIONS.txt.errors.tsv"), "\t")}


def resolve(file):
    return os.path.join(SRC, os.path.normpath(file))


PCH = os.path.join(ROOT, "port/build/pch.pch")
INC = os.path.join(ROOT, "port/include")


def pch():
    """Precompiled port/include/pch.h (dpl.h + ghidra_helpers.h); rebuilt when a header changes."""
    srcs = [os.path.join(INC, f) for f in ("pch.h", "dpl.h", "ghidra_helpers.h")]
    if not os.path.exists(PCH) or os.path.getmtime(PCH) < max(map(os.path.getmtime, srcs)):
        os.makedirs(os.path.dirname(PCH), exist_ok=True)
        subprocess.run(["clang++", "-std=gnu++17", "-x", "c++-header", "-w", "-I", INC, srcs[0], "-o", PCH], check=True)
    return PCH


def show(file):
    tf = {os.path.normpath(r["file"]): r for r in rows(os.path.join(R8, "triage_files.csv"))}
    file = os.path.normpath(file)
    if file not in tf:                              # extra file: synthesize the summary from its functions
        fs = funcs_of(file)
        if not fs:
            sys.exit(f"not in triage_files.csv: {file}")
        tf[file] = {"bucket": "extra", "functions": str(len(fs)), "code_bytes": str(sum(int(r["size"]) for r in fs))}
    t, path = tf[file], resolve(file)
    status = open(path).readline().strip() if os.path.exists(path) else "(missing: create it)"
    print(f"bucket={t['bucket']} functions={t['functions']} bytes={t['code_bytes']}")
    print(f"src={os.path.relpath(path, ROOT)}  first line: {status}")
    bad = {int(r["address"], 16): r["reason"] for r in rows(os.path.join(R8, "bad_functions.tsv"), "\t")
           if r["address"]}
    fail = failed_r8()
    print("address  size  vu0 mmi soft  name  [problem]")
    for r in funcs_of(file):
        a = int(r["address"], 16)
        note = bad.get(a, "")
        if int(r["address"], 16) in PS2_ONLY:
            note = ("PS2-ONLY: stub it, don't port. " + note).strip()
        elif a in VU0_MICRO:
            note = (f"vcallms {VU0_MICRO[a]}: use vu0_math.h vu0_micro_{VU0_MICRO[a].split(',')[0]}(). " + note).strip()
        if a in fail:
            note = f"R8 FAILED ({fail[a]}) -> use round 7 body" if "timeout" in fail[a] else f"FAILED ({fail[a]}) -> write from asm"
        print(f"{r['address']} {r['size']:>5} {r['n_vu0']:>3} {r['n_mmi']:>3} "
              f"{r['soft_artifacts']:>4}  {r['name']}  {note}")


def body(arg):
    if re.fullmatch(r"(0x)?[0-9a-fA-F]{5,8}", arg):
        want = {int(arg, 16)}
    else:
        want = {int(r["address"], 16) for r in funcs_of(arg)}
    got = bodies(os.path.join(R8, "FUNCTIONS.txt"), want)
    fail = failed_r8()
    redo = {a for a in want if a in fail or not got.get(a, "").strip()}
    if redo:
        got.update({a: "/* FROM ROUND 7 */\n" + b for a, b in bodies(os.path.join(R7, "FUNCTIONS.txt"), redo).items()})
    for a in sorted(want):
        print(f"@function {a:x}\n{_literal_notes(got.get(a, '/* NO BODY: write from asm */'))}")


def _literal_notes(text):
    """Ghidra names string literals by a truncated prefix (s_z__Projects_Driver4_Data_Sound_S_0042d718) or shows
    their address (0x43b330, &DAT_0044ab40): add the full text the address holds, once per line."""
    def note(m):
        addr = int(m.group(2), 16)
        d = data_at(addr) if 0x400000 <= addr < 0x800000 else None
        if not d or not d.startswith('"'):
            return m.group(0)
        return f"{m.group(0)} /* 0x{addr:x} = {d} */"
    return re.sub(r"\b(s_\w*?_|DAT_|0x)(00[0-9a-f]{6}|[0-9a-f]{6})\b", note, text)


_SECTIONS = None


def _sections():
    """[(addr, size, file offset)] of the ELF's data sections (.rodata, .data, .sdata...)."""
    global _SECTIONS
    if _SECTIONS is None:
        _SECTIONS = []
        txt = subprocess.run(["readelf", "-SW", ELF], capture_output=True, text=True).stdout
        for m in re.finditer(r"\]\s+(\.\S*(?:data|rodata|lit\S*)\S*)\s+PROGBITS\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)", txt):
            _SECTIONS.append((int(m.group(2), 16), int(m.group(4), 16), int(m.group(3), 16)))
    return _SECTIONS


def _read(addr, n):
    for a, size, off in _sections():
        if a <= addr < a + size:
            with open(ELF, "rb") as f:
                f.seek(off + addr - a)
                return f.read(min(n, a + size - addr))
    return None


def data_at(addr):
    """What a constant address holds: a C string (quoted) or the address of initialised data."""
    b = _read(addr, 4096)
    if b is None:
        return None
    s = b.split(b"\0", 1)[0]
    if not s and addr >= 0x42ad80 and _read(addr - 1, 1) in (b"\0", None):
        return '"" (empty string)' + (f" = {_symbol_at(addr)}" if _symbol_at(addr) else "")
    if len(s) >= 1 and len(b) > len(s) and all(32 <= c < 127 or c in (9, 10, 13) for c in s) \
            and (len(s) >= 2 or _read(addr - 1, 1) in (b"\0", None)):
        return '"' + s.decode("latin-1").encode("unicode_escape").decode().replace('"', '\\"') + '"'
    return _symbol_at(addr) or f"data 0x{addr:x}"


_SYMS = None


def _symbol_at(addr):
    """Name of the data symbol at addr, or containing it (`name+0xN`)."""
    global _SYMS
    if _SYMS is None:
        _SYMS = []
        txt = subprocess.run(["readelf", "-sW", ELF], capture_output=True, text=True).stdout
        for line in txt.splitlines():
            p = line.split()
            if len(p) >= 8 and p[3] == "OBJECT" and p[7] and not p[7].startswith("_vt$"):
                _SYMS.append((int(p[1], 16), int(p[2], 0) if p[2].isdigit() else int(p[2], 16), p[7]))
        _SYMS.sort()
    import bisect
    i = bisect.bisect_right(_SYMS, (addr, 1 << 40, "")) - 1
    if i >= 0:
        a, size, name = _SYMS[i]
        if a == addr:
            return name
        if addr < a + max(size, 1):
            return f"{name}+0x{addr - a:x}"
    return None


def _data_note(w, hi):
    """Annotate `lui r,HI` + `addiu/ori/load/store ...LO(r)` pairs that build a data address: the string itself."""
    op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
    if op == 0x0F:                                     # lui
        hi[rt] = imm << 16
        hi[("last", rt)] = imm << 16
        return None
    if rs not in hi and op == 0x09 and rt == rs and ("last", rs) in hi:
        # the same `lui` reused on another path (`lui $5,HI` once, then `addiu $5,$5,LO` in two branches): a
        # tentative note, marked "?" (true if no other write to the register comes between)
        addr = (hi[("last", rs)] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF
        note = data_at(addr)
        return f"0x{addr:x} = {note} (? if ${rs} still holds the earlier lui 0x{hi[('last', rs)] >> 16:x})" if note else None
    if rs not in hi:
        if op in (0x09, 0x0D, 0x0F) or (op in range(0x20, 0x40)):
            pass
        return None
    if op == 0x09:                                     # addiu
        addr = (hi[rs] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF
    elif op == 0x0D:                                   # ori
        addr = hi[rs] | imm
    elif 0x20 <= op < 0x40:                            # loads / stores: base + offset
        addr = (hi[rs] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF
    else:
        return None
    if op in (0x09, 0x0D) and rt != rs:
        pass
    note = data_at(addr)
    if op in (0x09, 0x0D) and rt == rs:
        hi.pop(rs, None)
    return f"0x{addr:x} = {note}" if note else None


def asm(arg):
    a = int(arg, 16)
    size = next((int(r["size"]) for r in rows(os.path.join(R8, "triage_functions.csv"))
                 if int(r["address"], 16) == a), 0x100) or 0x300   # size 0 in the table (local-class methods)
    out = subprocess.run(["llvm-objdump", "-d", f"--start-address={a:#x}", f"--stop-address={a + size:#x}", ELF],
                         capture_output=True, text=True).stdout
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import eedis                                       # the EE-only instructions llvm prints as <unknown>
    hi = {}                                            # register -> value of its last `lui`
    fn = None                                          # mangled name of the function being listed
    for line in out.splitlines():
        m = re.match(r"^(\s*([0-9a-f]+):\s+)((?:[0-9a-f]{2} ){4})\s*(.*)$", line)
        if not m:
            # token diet: drop objdump's ELF-path/section header and blank lines, keep the function label
            lm = re.match(r"^[0-9a-f]+ <(.*)>:$", line)
            if lm:
                fn = lm.group(1)
                print(line)
            continue
        # token diet: `<this_function+0xNN>` branch targets -> `<+0xNN>`; llvm's labels on plain immediates
        # (`addiu $2, $zero, 0x1e <vuCode0Start+0x1e>`) are meaningless: drop them (real globals: `# note`)
        t4 = m.group(4)
        mn = t4.split(None, 1)[0] if t4.strip() else ""
        if mn.startswith(("b", "j")):
            if fn:
                t4 = t4.replace(f"<{fn}+", "<+").replace(f"<{fn}>", "<+0x0>")
        elif "<unknown>" not in t4:
            t4 = re.sub(r"\s*<[^<>]*>$", "", t4)
        line = line[:m.start(4)] + t4
        m = re.match(r"^(\s*([0-9a-f]+):\s+)((?:[0-9a-f]{2} ){4})\s*(.*)$", line)
        w = int.from_bytes(bytes.fromhex(m.group(3).replace(" ", "")), "little")
        text = m.group(4)
        op, fu = w >> 26, w & 63
        ee_only = op in (0x12, 0x1C, 0x1E, 0x1F, 0x36, 0x3E) or \
            (op == 0 and fu in (0x18, 0x19, 0x28, 0x29)) or (op == 1 and ((w >> 16) & 31) in (0x18, 0x19)) or \
            (op == 0x11 and ((w >> 21) & 31) == 0x10 and fu in (0x16, 0x18, 0x19, 0x1A, 0x1C, 0x1D, 0x1E, 0x1F, 0x28, 0x29))
        if ee_only or "<unknown>" in text or not text.strip():   # llvm decodes these as other CPUs' ops
            text = eedis.decode(w, int(m.group(2), 16)) or f"<unknown 0x{w:08x}>"
        note = _data_note(w, hi)
        print(f"{m.group(1)}\t{text}" + (f"\t# {note}" if note else ""))


def typ(name):
    """Port definition from dpl.h (PS2 offsets in comments); NAME may be the port name or the original."""
    text = open(os.path.join(INC, "dpl.h"), errors="replace").read()
    for r in rows(os.path.join(ROOT, "port/ghidra_names.tsv"), "\t"):      # Ghidra's Name__6_13465
        if name in (r["ghidra"], r["original"]):
            print(f"// {name} = {r['port']} in dpl.h"); name = r["port"]; break
    pat = re.compile(r"^(?:struct|union|enum) (?:" + re.escape(name) + r"\b[^\n]*\{|\w+[^\n]*\{ // " + re.escape(name) +
                     r"(?:,[^\n]*)?$)[^\n]*\n.*?^\};", re.M | re.S)
    hits = [m.group(0) for m in pat.finditer(text)]
    hits += re.findall(r"^typedef [^\n]*\b" + re.escape(name) + r";[^\n]*$", text, re.M)
    print("\n\n".join(hits) if hits else f"not found: {name}")


def check(file):
    path, ok = resolve(file), True
    if not os.path.exists(path):
        sys.exit(f"FAIL missing {path}")
    src = open(path, errors="replace").read()
    first = src.split("\n", 1)[0]
    if "NOT STARTED" in first or not first.startswith("// STATUS:"):
        print(f"FAIL first line is '{first}' (want '// STATUS: PORTED' or '// STATUS: PARTIAL ...')"); ok = False
    # every '// 0xADDR name' marker from the skeleton must still be there, each with a real body
    chunks = re.split(r"^// 0x([0-9a-f]+) .*$", src, flags=re.M)
    have = {int(chunks[i], 16): chunks[i + 1] for i in range(1, len(chunks) - 1, 2)}
    for r in funcs_of(file):
        a = int(r["address"], 16)
        if a not in have:
            print(f"FAIL marker '// 0x{a:x}' for {r['name']} removed"); ok = False; continue
        c = have[a]
        if "same signature as 0x" in c or "empty in original" in c:
            continue
        body = re.sub(r"//[^\n]*|/\*.*?\*/", "", c[c.find("{") + 1:c.rfind("}")], flags=re.S).strip()
        if "{" not in c or not body:
            print(f"FAIL empty body: {r['name']} (0x{a:x}); if the PS2 function is empty, add '// empty in original'")
            ok = False
    cmd = ["clang++", "-std=gnu++17", "-fsyntax-only", "-ferror-limit=20", "-x", "c++",
           "-Werror=return-type", "-Werror=uninitialized", "-Werror=sometimes-uninitialized",
           "-include-pch", pch(), "-I", INC, path]
    p = subprocess.run(cmd, capture_output=True, text=True)
    if p.returncode:
        print(p.stderr[-4000:]); print("FAIL compile"); ok = False
    for pat, msg in [(r"\b(?:in|unaff|extraout)_(?:register|stack|var|retaddr|hi|lo|[vatsf]\d|vf\d|vc\d)\w*", "decompiler artefact names left"),
                     (r"\bundefined\d*\b", "undefinedN types left"),
                     (r"\*\(\w+\s*\*\)\s*\(\s*\w+\s*\+\s*0x", "raw PS2 offset access left")]:
        n = len(re.findall(pat, src))
        if n:
            print(f"FAIL {n}x {msg}"); ok = False
    print("OK" if ok else "NOT OK")
    sys.exit(0 if ok else 1)


CLAIMS = os.path.join(ROOT, "port/claims")          # one file per claimed TODO file, content = agent name
AGENTS_MD = os.path.join(ROOT, "port/todo.md")      # the TODO list (moved out of AGENTS.md)


class _Lock:
    """Exclusive lock shared by every agent.py process (claims + port/todo.md edits)."""
    def __enter__(self):
        import fcntl
        os.makedirs(CLAIMS, exist_ok=True)
        self.f = open(os.path.join(CLAIMS, ".lock"), "w")
        fcntl.flock(self.f, fcntl.LOCK_EX)
    def __exit__(self, *_):
        self.f.close()


def _claim_path(file):
    return os.path.join(CLAIMS, re.sub(r"[^A-Za-z0-9._-]", "_", file) + ".claim")


def _owner(file):
    try:
        return open(_claim_path(file)).read().split()[0]
    except (OSError, IndexError):
        return None


def _agent(name=""):
    return re.sub(r"[^A-Za-z0-9._-]", "_", name or os.environ.get("DPL_AGENT", "") or "default")


def _open_files():
    """Unticked, not BLOCKED files of the TODO list, in order."""
    out = []
    for line in open(AGENTS_MD):
        m = re.match(r"- \[ \] (\S+)(.*)", line)
        if m and "BLOCKED" not in m.group(2):
            out.append(m.group(1))
    return out


def _started(file):
    """Someone already edited the skeleton (works for agents that predate claims)."""
    p = os.path.join(SRC, file)
    return os.path.exists(p) and "NOT STARTED" not in open(p, errors="replace").readline()


def nxt(agent=""):
    me = _agent(agent)
    with _Lock():
        todo = _open_files()
        live = {_claim_path(f) for f in todo}
        for c in os.listdir(CLAIMS):                    # drop claims on ticked / BLOCKED files
            if c.endswith(".claim") and os.path.join(CLAIMS, c) not in live:
                os.remove(os.path.join(CLAIMS, c))
        for f in todo:                                  # resume my own claim first
            if _owner(f) == me:
                print(f); return
        for started in (False, True):                   # fresh skeletons first, then started (PARTIAL / unblocked) files
            for f in todo:
                if _owner(f) is None and _started(f) == started:
                    with open(_claim_path(f), "w") as h:
                        h.write(f"{me} {f}\n")
                    print(f); return
    print("all done (or every remaining file is claimed by another agent: see `agent.py claims`)")


def _edit_line(file, fn):
    with _Lock():
        lines = open(AGENTS_MD).read().split("\n")
        for i, line in enumerate(lines):
            m = re.match(r"- \[[ x]\] (\S+)", line)
            if m and m.group(1) == file:
                lines[i] = fn(line)
                tmp = AGENTS_MD + f".tmp{os.getpid()}"
                open(tmp, "w").write("\n".join(lines))
                os.replace(tmp, AGENTS_MD)
                try:
                    os.remove(_claim_path(file))
                except OSError:
                    pass
                print(lines[i]); return
    sys.exit(f"{file}: not in the TODO list (port/todo.md)")


def done(file):
    # a ticked file is not blocked any more: its BLOCKED text goes
    _edit_line(file, lambda l: l.replace("- [ ] ", "- [x] ", 1).split(" BLOCKED: ")[0])


def unblock(file):
    """Drop the ` BLOCKED: ...` text of FILE's TODO line (the cause is gone): it is queued again."""
    _edit_line(file, lambda l: l.split(" BLOCKED: ")[0])


def block(file, reason):
    if not reason:
        sys.exit("usage: agent.py block FILE REASON...")
    _edit_line(file, lambda l: l.rstrip() + " BLOCKED: " + reason)


def release(file):
    with _Lock():
        try:
            os.remove(_claim_path(file)); print("released", file)
        except OSError:
            print("no claim on", file)


def claims(_=""):
    os.makedirs(CLAIMS, exist_ok=True)
    for c in sorted(os.listdir(CLAIMS)):
        if c.endswith(".claim"):
            print(open(os.path.join(CLAIMS, c)).read().strip())


if __name__ == "__main__":
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    for i in range(2, len(sys.argv)):                  # accept 'src/Projects/...' and './src/...' too
        sys.argv[i] = re.sub(r"^(\./)?src/", "", sys.argv[i])
    cmd, arg = sys.argv[1], (sys.argv[2] if len(sys.argv) > 2 else "")
    if cmd in ("test", "check") and not os.environ.get("DPL_INFRA_LOCKED"):
        # shared lock: header regeneration / tester rebuilds take it exclusively (flock -x port/.infra.lock)
        import fcntl, time
        _want = os.path.join(ROOT, "port/.infra.want")   # a writer is waiting: let it go first (stale after 30 min)
        while os.path.exists(_want) and time.time() - os.path.getmtime(_want) < 1800:
            time.sleep(5)
        _infra = open(os.path.join(ROOT, "port/.infra.lock"), "a")
        fcntl.flock(_infra, fcntl.LOCK_SH)
    if cmd == "test":                       # behaviour test: PS2 code (emulated) vs the port
        crate = os.path.join(ROOT, "tools/difftest-rs")   # Rust tester; cargo is a no-op when it is up to date
        if subprocess.call(["cargo", "build", "--release", "--offline", "-q", "--manifest-path",
                            os.path.join(crate, "Cargo.toml")]):
            sys.exit("difftest build failed")
        sys.exit(subprocess.call([os.path.join(crate, "target/release/difftest"), *sys.argv[2:]]))
    if cmd == "next":
        nxt(arg)
    elif cmd == "done":
        done(arg)
    elif cmd == "block":
        block(arg, " ".join(sys.argv[3:]))
    elif cmd == "release":
        release(arg)
    elif cmd == "unblock":
        unblock(arg)
    elif cmd == "claims":
        claims()
    elif cmd in ("show", "body", "asm", "type", "check"):
        {"show": show, "body": body, "asm": asm, "type": typ, "check": check}[cmd](arg)
    else:
        sys.exit(__doc__)
