#!/usr/bin/env python3
"""autoport: deterministic translator from Ghidra's C (work/round8, round 7 fallback) into the port
skeletons in src/. No AI: fixed rewrite rules, then clang decides. Run it twice, get the same output.

  autoport.py translate [FILE...|--all] [-j N] [--out DIR]   fill skeletons still '// STATUS: NOT STARTED'
  autoport.py stats                                          summary of work/autoport/report.tsv

Per function:
  1. take Ghidra's body for the skeleton's '// 0xADDR' marker;
  2. rewrite names/types/calls (rules below) into dpl.h C++;
  3. if a known-untranslatable pattern is left (in_*, raw vtable thunks, ...), stub it:
     the body becomes AUTOPORT_FAIL("reason");
  4. compile the whole file (clang++ -fsyntax-only, the same flags as agent.py check); every function
     with an error is stubbed the same way; repeat until the file compiles.
Ghidra's original text of each file goes to work/autoport/ghidra/<FILE>.c (kept out of src/ so the
artefact names it contains don't trip agent.py check). Results: work/autoport/report.tsv.
"""
import csv, os, re, subprocess, sys, tempfile
import multiprocessing

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)
sys.path.insert(0, TOOLS)
from gen_port_headers import flat, ident  # noqa: E402  (pure functions, no side effects)
import tidy  # noqa: E402  (readability passes)

R8, R7 = os.path.join(ROOT, "work/round8"), os.path.join(ROOT, "work/round7")
INC = os.path.join(ROOT, "port/include")
EXTRA_INC = INC                                         # autoport_extra.h
DPL_H = os.path.join(INC, "dpl.h")
WORK = os.path.join(ROOT, "work/autoport")
STATUS = "// STATUS: AUTO autoport r8"
GAME_BUCKETS = {"auto", "vecmath", "manual", "broken"}


# ----------------------------------------------------------------------------------------- inputs
def read_functions(path):
    out, cur, buf = {}, None, []
    with open(path, errors="replace") as f:
        for line in f:
            if line.startswith("@function "):
                if cur is not None:
                    out[cur] = "".join(buf)
                cur, buf = int(line.split()[1], 16), []
            elif cur is not None:
                buf.append(line)
    if cur is not None:
        out[cur] = "".join(buf)
    return out


def rows(path, delim=","):
    with open(path, newline="") as f:
        return list(csv.DictReader(f, delimiter=delim))


class Model:
    """Everything the rewrite rules need, loaded once (then shared with the worker processes by fork)."""

    def __init__(self):
        r8 = read_functions(os.path.join(R8, "FUNCTIONS.txt"))
        failed = {int(r["address"], 16) for r in rows(os.path.join(R8, "FUNCTIONS.txt.errors.tsv"), "\t")}
        redo = failed | {a for a, b in r8.items() if "{" not in b}
        r7 = read_functions(os.path.join(R7, "FUNCTIONS.txt")) if redo else {}
        self.ghidra = {a: (b, 8) for a, b in r8.items()}
        for a in redo:
            if a in r7 and "{" in r7[a]:
                self.ghidra[a] = (r7[a], 7)
            elif a in failed:
                self.ghidra.pop(a, None)
        self.ps2_only = {int(l.split()[0], 16): l.split(None, 1)[1].strip()
                         for l in open(os.path.join(ROOT, "port/ps2_only.txt")) if l.strip()}
        self.vu0_micro = {int(l.split()[0], 16): l.split()[1]
                          for l in open(os.path.join(ROOT, "port/vu0_micro.txt")) if l.strip()}
        # tools/vf0_scan.py: VU0 code reading vf0.w (1.0 on hardware, 0 in Ghidra's model)
        p = os.path.join(WORK, "vf0w.tsv")
        self.vf0w = {int(l.split()[0], 16): l.split()[2] for l in open(p) if l.strip()} if os.path.exists(p) else {}
        p = os.path.join(WORK, "cvtw.tsv")                  # cvt.w.s count per function
        self.cvtw = {int(l.split()[0], 16): int(l.split()[1]) for l in open(p) if l.strip()} if os.path.exists(p) else {}
        self.gnames = {r["ghidra"]: r["port"] for r in rows(os.path.join(ROOT, "port/ghidra_names.tsv"), "\t")}
        self.orig2port = {}
        for r in rows(os.path.join(ROOT, "port/ghidra_names.tsv"), "\t"):
            self.orig2port.setdefault(r["original"], r["port"])
        for k, v in list(self.orig2port.items()):          # 'void hamster::SHamsterDelete' is written 'hamster::SHamsterDelete'
            if k.startswith("void ") and k[5:] not in self.orig2port:
                self.orig2port[k[5:]] = v
        self.parse_dpl_h()
        # g_aSingletons[i] -> class, voted from typed uses in all of Ghidra's output
        votes = {}
        rx = re.compile(r"\(\(?([A-Za-z_][\w:]*) \*\)\s*hamster::g_aSingletons\[(0x[0-9a-f]+|\d+)\]"
                        r"|([A-Za-z_][\w:]*)::\w+\(hamster::g_aSingletons\[(0x[0-9a-f]+|\d+)\]")
        for txt, _ in self.ghidra.values():
            for m in rx.finditer(txt):
                c, i = (m.group(1), m.group(2)) if m.group(1) else (m.group(3), m.group(4))
                c = self.orig2port.get(c, flat(c))
                if c in self.types:
                    votes.setdefault(int(i, 0), {}).setdefault(c, 0)
                    votes[int(i, 0)][c] += 1
        self.singleton = {i: max(v.items(), key=lambda kv: (kv[1], kv[0]))[0] for i, v in votes.items()}
        # (class, vtable slot) -> method name, from implementing functions (tools/gen_vtable_impls.py)
        name_at = {int(r["address"], 16): r["name"] for r in rows(os.path.join(R8, "triage_functions.csv"))}
        name_at.update({int(r["address"], 16): r["name"] for r in rows(os.path.join(ROOT, "symbols/functions.csv"))
                        if r["address"]})
        self.vslot, nparams = {}, {}
        for r in rows(os.path.join(ROOT, "symbols/functions.csv")):
            if r["address"]:
                nparams[int(r["address"], 16)] = int(r["n_params"] or 0)
        arity, slots_of = {}, {}
        for line in open(os.path.join(ROOT, "work/vtable_impls.tsv")):
            c, n, a = line.rstrip("\n").split("\t")
            nm = name_at.get(int(a, 16))
            if nm:
                c = self.orig2port.get(c, flat(c))
                self.vslot[(c, int(n))] = nm.rsplit("::", 1)[-1]
                arity[(c, int(n))] = nparams.get(int(a, 16))
                slots_of.setdefault(c, set()).add(int(n))
        self.infer_singletons(arity, slots_of)

    def parse_dpl_h(self):
        self.types, self.globals, self.funcs, self.typedef = set(), set(), set(), {}
        self.ptr_typedef = set()
        self.methods, self.bases = {}, {}          # class -> {name: is_static}, class -> [base]
        self.virtuals = {}                         # class -> names declared virtual in it
        cur = None
        for line in open(DPL_H):
            if cur is not None:
                if line.startswith("};"):
                    cur = None
                    continue
                m = re.match(r"\t(static |virtual )?(?:[^(/]*?[\s*&])?(~?\w+)\(", line)
                if m and not line.lstrip().startswith("/*"):
                    self.methods[cur].setdefault(m.group(2), m.group(1) == "static ")
                    if m.group(1) == "virtual ":
                        self.virtuals.setdefault(cur, set()).add(m.group(2))
                continue
            m = re.match(r"(?:struct|union|class) (\w+)(?: : ([^{]+))? \{", line)
            if m:
                cur = m.group(1)
                self.types.add(cur)
                one_line = line.rstrip().endswith("};") or re.search(r"\};\s*//", line)
                self.methods.setdefault(cur, {})
                self.bases[cur] = [b.split()[-1] for b in (m.group(2) or "").split(",") if b.strip()]
                if one_line:
                    cur = None
                continue
            m = re.match(r"(?:struct|union|class|enum) (\w+)", line)
            if m:
                self.types.add(m.group(1))
                continue
            m = re.match(r"typedef (?:const )?(?:struct |union )?[\w ]+? ?\*(\w+); //", line)
            if m:
                self.ptr_typedef.add(m.group(1))             # 'typedef void *creator_function_return_type;'
            m = re.match(r"typedef (?:struct |enum |union )?([\w ]+?) (\w+); //", line)
            if m:
                self.typedef[m.group(2)] = re.sub(r"\s+", "", m.group(1))
            m = re.match(r"typedef .*?\(?\**(\w+)\)?(\[[^\]]*\])*(\([^)]*\))?; //", line)
            if m:
                self.types.add(m.group(1))
                continue
            m = re.match(r"extern .*?\b(\w+)(\[[^\]]*\])*;", line)
            if m:
                self.globals.add(m.group(1))
                continue
            m = re.match(r"[A-Za-z_].*?\b(\w+)\(.*\);", line)
            if m:
                self.funcs.add(m.group(1))
        self.parse_layout()
        self.enums = {}
        for m in re.finditer(r"^enum (\w+) : (unsigned int|int|short|unsigned short|char|unsigned char)\b",
                             open(DPL_H).read(), re.M):
            self.enums[m.group(1)] = {"int": 4, "unsigned int": 4, "short": 2, "unsigned short": 2, "char": 1,
                                      "unsigned char": 1}[m.group(2)]
        # fields of type long128 (Ghidra: float[4]) -> True if the field is itself an array
        kinds = {}
        for m in re.finditer(r"^\t/\* 0x[0-9a-f]+ \*/ (.+?) (\w+)((?:\[\d+\])*);", open(DPL_H).read(), re.M):
            kinds.setdefault(m.group(2), []).append((m.group(1) in ("long128", "__int128"), bool(m.group(3))))
        # a name counts when most fields called that are vectors (m_Vector: 2 of 3; the third is a union)
        self.v128 = {n: k[0][1] for n, k in ((n, [x for x in k if x[0]]) for n, k in kinds.items())
                     if k and 2 * len(k) > len(kinds[n])}
        self.autoptr, self.autoptr_to = set(), {}
        for m in re.finditer(r"^struct (\w+) \{ //[^\n]*\n\t/\* 0x0 \*/ ([^\n]*?)\s*\*m_pPointer;\n\};", open(DPL_H).read(), re.M):
            self.autoptr.add(m.group(1))
            self.autoptr_to[m.group(1)] = re.sub(r"\b(struct|class|const)\b|\s+", "", m.group(2))
        # Ghidra writes GCC 2 static members / namespace globals as 'ns::name'; dpl.h has the
        # mangled-then-identified form ('_7hamster_g_aSingletons', '_Q22ns3sub_name').
        self.gmap = {}
        for g in sorted(self.globals):
            q = demangle_data(g)
            if q:
                self.gmap.setdefault(q, g)
        # Ghidra drops the namespaces it is already inside: 'cage_detail::F' inside 'hamster'.
        # Every proper suffix of an original qualified name -> port name, when unambiguous.
        self.fn_orig = {}
        for m in re.finditer(r"^[A-Za-z_][^\n]*?\b(\w+)\([^\n]*\); // (\S+) 0x[0-9a-f]+$", open(DPL_H).read(), re.M):
            if "::" in m.group(2):
                self.fn_orig[m.group(2)] = m.group(1)
        self.suffix = {}
        for table in (self.fn_orig, self.orig2port, self.gmap):
            for q, port in table.items():
                parts = q.split("::")
                for k in range(1, len(parts)):
                    suf = "::".join(parts[k:])
                    if self.suffix.get(suf, port) != port:
                        self.suffix[suf] = None          # ambiguous
                    else:
                        self.suffix[suf] = port

    def parse_layout(self):
        """class -> {size (PS2), bases, fields [(offset, type, name, dims)], union}: from dpl.h's offset comments."""
        self.layout = {}
        cur = nest = None
        for line in open(DPL_H):
            if cur is not None:
                if line.startswith("};"):
                    cur = None
                    continue
                m = re.match(r"\t/\* 0x([0-9a-f]+) \*/ (?:union|struct) \{$", line.rstrip("\n"))
                if m:
                    nest = int(m.group(1), 16)
                m = re.match(r"\t?\} (_anon\w*);$", line.rstrip("\n"))
                if m and nest is not None:
                    cur.setdefault("anon", {})[nest] = m.group(1)     # an anonymous union/struct member at PS2 offset 'nest'
                m = re.match(r"\t/\* 0x([0-9a-f]+) \*/ (.+?)\s*\b(\w+)((?:\[\d+\])*);(?: //.*)?$", line.rstrip("\n"))
                if m:
                    cur["fields"].append((int(m.group(1), 16), m.group(2).strip(), m.group(3),
                                          [int(x) for x in re.findall(r"\[(\d+)\]", m.group(4))]))
                elif line.startswith("\t") and not line.startswith("\t/*") and re.match(r"\t[^/]*;\s*(//.*)?$", line) \
                        and not re.match(r"\t(?:static |virtual |friend )?[^(]*\(", line):
                    cur["odd"] = True          # a field without an offset comment (bitfield...): layout unknown
                continue
            m = re.match(r"(struct|union|class) (\w+)(?: : ([^{]+))? \{ // [^\n]*?, 0x([0-9a-f]+)\s*$", line)
            if m:
                cur = {"size": int(m.group(4), 16), "union": m.group(1) == "union", "fields": [],
                       "bases": [b.split()[-1] for b in (m.group(3) or "").split(",") if b.strip()]}
                self.layout[m.group(2)] = cur

    SCALAR = {"char": 1, "signedchar": 1, "unsignedchar": 1, "bool": 1, "uint8_t": 1, "int8_t": 1, "uint8": 1, "int8": 1,
              "short": 2, "unsignedshort": 2, "uint16_t": 2, "int16_t": 2, "uint16": 2, "int16": 2,
              "int": 4, "unsignedint": 4, "uint": 4, "uint32_t": 4, "int32_t": 4, "uint32": 4, "int32": 4,
              "float": 4, "size_t": 4, "MAreal": 4,
              "double": 8, "longlong": 8, "unsignedlonglong": 8, "uint64_t": 8, "int64_t": 8, "long128": 16}

    def ps2_scalar(self, t):
        """(size, kind) of a PS2 scalar field type: kind 'ptr', 'enum' or 'num'; None for anything else."""
        t = re.sub(r"\b(struct|class|enum|union|const)\b", "", t)
        t = re.sub(r"\s+", "", t)
        if t.endswith("*"):
            return 4, "ptr"
        if t in self.ptr_typedef:
            return 4, "ptr"
        for _ in range(4):
            if t in self.SCALAR:
                return self.SCALAR[t], "num"
            if t in self.typedef:
                t = re.sub(r"\s+", "", self.typedef[t])
                if t.endswith("*"):
                    return 4, "ptr"
            else:
                break
        if t in self.enums:
            return self.enums[t], "enum"
        return None

    def ps2_size(self, t, dims=()):
        t0 = re.sub(r"\b(struct|class|union)\b", "", t).strip()
        sz = None
        if t0 in self.layout and not self.layout[t0].get("odd"):
            sz = self.layout[t0]["size"]
        else:
            sc = self.ps2_scalar(t)
            sz = sc[0] if sc else None
        if sz is None:
            return None
        for d in dims:
            sz *= d
        return sz

    def resolve(self, cls, off, size=None, depth=0):
        """(path, leaf type) of the member of 'cls' at PS2 offset 'off' (relative to the object), reached through named
        members, nested structs, arrays and the primary base chain. 'size' (access width) must equal the scalar leaf's
        size; None = the member starting exactly at 'off' (any type). Anything not landing exactly -> None."""
        L = self.layout.get(cls)
        if not L or L.get("odd") or depth > 8:
            return None
        cands = []
        for (fo, ft, fn, dims) in L["fields"]:
            fs = self.ps2_size(ft, dims)
            if fs is None:
                continue
            if fo <= off < fo + fs:
                cands.append((fo, ft, fn, dims, fs))
        # an unsizable field in front of 'off' could hide it: only trust fields whose size is known
        if len(cands) > 1:
            return None
        if not cands:
            first = min((f[0] for f in L["fields"]), default=L["size"])
            if L["bases"] and off < first and not L["union"]:
                return self.resolve(L["bases"][0], off, size, depth + 1)
            return None
        fo, ft, fn, dims, fs = cands[0]
        rel, path = off - fo, fn
        if dims:
            el = fs
            for d in dims:
                el //= d
            for k, d in enumerate(dims):
                sub = el
                for d2 in dims[k + 1:]:
                    sub *= d2
                path += f"[{rel // sub}]"
                rel %= sub
            fs = el
        t0 = re.sub(r"\b(struct|class|union)\b", "", ft).strip()
        if t0 in self.layout:
            if rel == 0 and size is None:
                return path, t0
            r = self.resolve(t0, rel, size, depth + 1)
            return (path + "." + r[0], r[1]) if r else None
        sc = self.ps2_scalar(ft)
        if not sc:
            return None
        if rel == 0 and (size is None or size == sc[0]):
            return path, ft
        return None

    def is_empty(self, t):
        """A stateless functor/tag struct (size 1, no members, no bases): Ghidra's '(T)0x0' is T()."""
        l = self.layout.get(t)
        return bool(l) and l["size"] == 1 and not l["fields"] and not l["bases"] and not l.get("odd") \
            and not l["union"]

    def infer_singletons(self, arity, slots_of):
        """Singletons never cast to a type: pick the class whose vtable has every slot used through
        it, with matching argument counts (n_params counts 'this'). Ties within one hierarchy give
        the same method names, so the smallest class is taken; several hierarchies -> unknown."""
        uses = {}
        rx = re.compile(r"\(\*\*\(code \*\*\)\(\*\(int \*\)hamster::g_aSingletons\[(0x[0-9a-f]+|\d+)\] \+ (0x[0-9a-f]+)\)\)\s*\(")
        for txt, _ in self.ghidra.values():
            txt = re.sub(r"\)\n\s+\(", ")(", txt)
            for m in rx.finditer(txt):
                i, off = int(m.group(1), 0), int(m.group(2), 16)
                if i in self.singleton or (off - 4) % 8:
                    continue
                e = match_paren(txt, m.end() - 1)
                n = len(split_args(txt[m.end():e]))       # incl. the this-adjust argument
                uses.setdefault(i, set()).add(((off - 4) // 8, n))
        self.singleton_inferred = {}
        # ESingletonType names the slots ('ESingletonType_TaskManager = 9'): a tie-breaker among the classes
        # whose vtable fits, for the indices the slot usage alone leaves open
        enum = {}
        m = re.search(r"^enum ESingletonType : int \{[^\n]*\n(.*?)^\};", open(DPL_H).read(), re.M | re.S)
        for e in re.finditer(r"^\t(?:ESingletonType|EObjectType)_(\w+) = (\d+),?$", m.group(1) if m else "", re.M):
            enum.setdefault(int(e.group(2)), e.group(1))

        # CHamsterObject<Concrete,hamster::ESingletonType,ESingletonType_X,Interface,...>: X's classes, exactly
        hobj = {}
        for e in re.finditer(r"// CHamsterObject<([\w:]+),hamster::ESingletonType,(?:ESingletonType|EObjectType)_(\w+),"
                             r"([\w:]+),", open(DPL_H).read()):
            hobj.setdefault(e.group(2), {self.orig2port.get(x, flat(x)) for x in (e.group(1), e.group(3))})

        def norm(c):
            c = c.split("__")[-1]
            if len(c) > 1 and c[0] in "IC" and c[1].isupper():
                c = c[1:]
            return re.sub(r"Class$", "", c).replace("_", "").lower()
        for i, us in uses.items():
            cands = [c for c, sl in slots_of.items()
                     if all(k in sl and arity.get((c, k)) in (None, n) for k, n in us)]
            names = {tuple(self.vslot.get((c, k)) for k, _ in sorted(us)) for c in cands}
            if not cands or len({k for k, _ in us}) < 2 or len(names) != 1:     # one slot proves too little
                want = enum.get(i, "")
                if want in hobj:                          # exact classes: only the slots must exist (Ghidra
                    cands = [c for c, sl in slots_of.items()     # sometimes misses a call's argument)
                             if c in hobj[want] and all(k in sl for k, _ in us)]
                else:
                    want = want.replace("_", "").lower()
                    cands = [c for c in cands if want and norm(c) == want]
                names = {tuple(self.vslot.get((c, k)) for k, _ in sorted(us)) for c in cands}
                if not cands or len(names) != 1:
                    continue
            best = min(cands, key=lambda c: (len(slots_of[c]), c))
            self.singleton[i] = best
            self.singleton_inferred[i] = best

    def is_virtual(self, cls, meth, seen=None):
        seen = seen or set()
        if cls in seen:
            return False
        seen.add(cls)
        return meth in self.virtuals.get(cls, ()) or any(self.is_virtual(b, meth, seen) for b in self.bases.get(cls, []))

    def fixed_node_map(self):
        """element type -> (fixed_node type, PS2 offset of its 'value'), for fixed_node<T, fixed_list_node_pointers>."""
        if not hasattr(self, "_fixed_nodes"):
            out, dup = {}, set()
            for m in re.finditer(r"^struct (fixed_node_\w+_fuz__fixed_list_node_pointers_) : public fixed_list_node_pointers "
                                 r"\{[^\n]*\n\t/\* 0x([0-9a-f]+) \*/ (?:struct )?(\w+) value;$", open(DPL_H).read(), re.M):
                t = m.group(3)
                if t in out:
                    dup.add(t)
                out[t] = (m.group(1), int(m.group(2), 16))
            self._fixed_nodes = {k: v for k, v in out.items() if k not in dup}
        return self._fixed_nodes

    def all_methods(self, cls, seen=None):
        """{name: is_static} of cls and its bases."""
        seen = seen or set()
        if cls in seen or cls not in self.methods:
            return {}
        seen.add(cls)
        out = {}
        for b in self.bases.get(cls, []):
            out.update(self.all_methods(b, seen))
        out.update(self.methods[cls])
        return out


def demangle_data(g):
    """'_7hamster_g_aSingletons' -> 'hamster::g_aSingletons' (GCC 2 '_<len>Name$member' / '_Q<n>...')."""
    s = g[1:] if g.startswith("_") else None
    if not s:
        return None
    parts = []
    if s.startswith("Q") and len(s) > 2:
        n = int(s[1]) if s[1].isdigit() else 0
        s = s[2:]
        for _ in range(n):
            m = re.match(r"(\d+)", s)
            if not m:
                return None
            k = int(m.group(1)); s = s[len(m.group(1)):]
            parts.append(s[:k]); s = s[k:]
    else:
        m = re.match(r"(\d+)", s)
        if not m:
            return None
        k = int(m.group(1)); s = s[len(m.group(1)):]
        parts.append(s[:k]); s = s[k:]
    if not s.startswith("_") or len(s) < 2:
        return None
    return "::".join(parts + [s[1:]])


M = None   # the Model, set in main() before the pool forks
DEBUG = bool(os.environ.get("AUTOPORT_DEBUG"))   # keep the failed translation under '#if 0' (never in src/)
DRAFTS = {}
ERRLINES = []


# ------------------------------------------------------------------------------- text helpers
def match_paren(s, i):
    """s[i] is '(' / '<' / '[': index of its partner."""
    pairs = {"(": ")", "[": "]", "<": ">", "{": "}"}
    o, c, d = s[i], pairs[s[i]], 0
    j = i
    while j < len(s):
        ch = s[j]
        if ch == '"' or ch == "'":
            j = skip_str(s, j)
            continue
        if ch == o:
            d += 1
        elif ch == c:
            d -= 1
            if d == 0:
                return j
        j += 1
    return -1


def skip_str(s, j):
    q, j = s[j], j + 1
    while j < len(s) and s[j] != q:
        j += 2 if s[j] == "\\" else 1
    return j + 1


def split_args(s, angle=False):
    """'a,(b,c),d' -> ['a', '(b,c)', 'd'] (top level only; angle: also '<...>', for declarations)."""
    op, cl = ("([{<", ")]}>") if angle else ("([{", ")]}")
    out, d, cur, j = [], 0, [], 0
    while j < len(s):
        ch = s[j]
        if ch in "\"'":
            k = skip_str(s, j); cur.append(s[j:k]); j = k; continue
        if ch in op:
            d += 1
        elif ch in cl:
            d -= 1
        if ch == "," and d == 0:
            out.append("".join(cur).strip()); cur = []
        else:
            cur.append(ch)
        j += 1
    if "".join(cur).strip():
        out.append("".join(cur).strip())
    return out


# ------------------------------------------------------------------------------ Ghidra parsing
def parse_ghidra(text):
    """-> (signature text, body text inside the outer braces) or None."""
    lines = text.split("\n")
    try:
        ob = next(i for i, l in enumerate(lines) if l == "{")
        cb = max(i for i, l in enumerate(lines) if l == "}")
    except (StopIteration, ValueError):
        return None
    head = "\n".join(lines[:ob])
    head = re.sub(r"/\*.*?\*/", "", head, flags=re.S).strip()
    return " ".join(head.split()), "\n".join(lines[ob + 1:cb])


def sig_params(sig):
    """Parameters of a Ghidra signature: [(type, name)]."""
    j = sig.rfind(")")
    i = j
    d = 0
    while i >= 0:
        if sig[i] == ")":
            d += 1
        elif sig[i] == "(":
            d -= 1
            if d == 0:
                break
        i -= 1
    inner = sig[i + 1:j].strip()
    if inner in ("", "void"):
        return []
    out = []
    for p in split_args(inner, angle=True):
        m = re.match(r"(.*?)(\w+)\s*$", p)
        out.append((m.group(1).strip(), m.group(2)) if m else (p, ""))
    return out


# ------------------------------------------------------------------------------- rewrite rules
UNTRANSLATABLE = [
    (re.compile(r"\b(in|unaff|extraout)_\w+"), "decompiler artefact (in_/unaff_/extraout_)"),
    (re.compile(r"\bhalt_baddata\b|\bhalt_unimplemented\b"), "bad data / unimplemented instruction"),
    (re.compile(r"\bPTR_LAB_[0-9a-f]+|switchD_|caseD_"), "jump table"),
    (re.compile(r"\bundefined[3567]\b"), "odd-size undefined type"),
    (re.compile(r"\bcode\s*\*"), "raw function pointer (unresolved vtable/indirect call)"),
    (re.compile(r"\b_?(vcallms|vu0_\w+|__vu0\w*|vclip|vsqi|vlqi|vsqd|vlqd|vilwr|viswr)\b"), "VU0 instruction"),
    (re.compile(r"\b(ppac5|plzcw)\b"), "opaque MMI instruction"),
    (re.compile(r"\*\(\w+\s*\*\)\s*\(\s*\(int\)"), "raw PS2 offset access"),
    (re.compile(r"\(int\)\s*&?\s*\w+(->|\.)"), "pointer truncated to int"),
]

UNDEF = {"undefined": "uint8_t", "undefined1": "uint8_t", "undefined2": "uint16_t",
         "undefined4": "uint32_t", "undefined8": "uint64_t", "unsigned_int": "unsigned int",
         "unsigned_char": "unsigned char", "unsigned_short": "unsigned short", "unsigned_long": "unsigned long",
         "float10": "long double", "short_unsigned_int": "unsigned short", "short_int": "short",
         "signed_char": "signed char", "long_unsigned_int": "unsigned long", "long_int": "long",
         "long_long_int": "long long", "long_long_unsigned_int": "unsigned long long",
         "unsigned_short_int": "unsigned short", "unsigned_long_int": "unsigned long"}

RE_TEMPLATE_START = re.compile(r"\b([A-Za-z_]\w*(?:::\w+)*)<")
RE_QUAL = re.compile(r"\b((?:[A-Za-z_]\w*::)+~?[A-Za-z_]\w*)")
RE_FLOAT = re.compile(r"(?<![\w.])(\d+\.\d*(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+)(?![\w.])")
RE_VCALL = re.compile(r"\(\*(?:\(code \*\))?\(")


class Ctx:
    skel_body = ""
    qname = ""          # the function's original qualified name ('AI::Road::Lane::Class::roadPtr')

    def __init__(self, cls, method):
        self.cls, self.method = cls, method
        self.cmethods = M.all_methods(cls) if cls else {}


def rw_templates(s):
    """'fixed_vector<A::B<C,int>,64,x>' -> its dpl.h flattened name, when that is a known type."""
    out, pos = [], 0
    for m in RE_TEMPLATE_START.finditer(s):
        if m.start() < pos:
            continue
        lt = m.end() - 1
        gt = match_paren(s, lt)
        if gt < 0:
            continue
        full = s[m.start():gt + 1]
        if re.search(r"[;(){}]|\s[<>=]", full):
            continue
        name = flat(full.replace(" ", ""))
        name2 = re.sub(r"_+$", "_", name)
        cand = next((c for c in (name, name2, M.orig2port.get(full)) if c and c in M.types), None)
        if cand:
            out.append(s[pos:m.start()]); out.append(cand); pos = gt + 1
    out.append(s[pos:])
    return "".join(out)


def rw_vcalls(s):
    """(*(X->__vtable->M).__pfn)(thisadj, args) -> X->M(args)  (GCC 2 vtable thunk call)."""
    for _ in range(200):
        m = RE_VCALL.search(s)
        if not m:
            return s
        a = m.end() - 1                                  # '(' of '(X->__vtable->M)'
        b = match_paren(s, a)
        inner = s[a + 1:b]
        mm = re.match(r"(.*)->__vtable->(\w+)$", inner.strip(), re.S)
        tail = s[b + 1:]
        tm = re.match(r"\.__pfn\)\s*\(", tail)
        if not mm or not tm:
            return s
        callp = b + 1 + tm.end() - 1
        e = match_paren(s, callp)
        if e < 0:
            return s
        args = [rw_vcalls(x) for x in split_args(s[callp + 1:e])]
        obj, meth = mm.group(1).strip(), mm.group(2)
        new = vcall_text(obj, None, meth, args[1:])
        s = s[:m.start()] + new + s[e + 1:]
    return s


RE_SLABEL = re.compile(r"\bs_\w*?_([0-9a-f]{8})\b")
_ELF = {}


def string_at(addr):
    """C string literal at a .rodata/.data address of the PS2 ELF, as C++ source ('(char *)"..."')."""
    import agent
    b = agent._read(addr, 4096)
    if b is None or b"\0" not in b:
        return None
    raw = b.split(b"\0", 1)[0]
    lit = "".join(chr(c) if 32 <= c < 127 and c not in (34, 92, 63) else f"\\{c:03o}" for c in raw)
    return f'(char *)"{lit}"'


RE_DATSTR = re.compile(r"(?<=[(,])(\s*)&DAT_([0-9a-f]{8})(?=\s*[,)])")


def rw_dat_strings(s):
    """'F(&DAT_00437ae8, ...)': the address of read-only data (.rodata, never written) holding a printable C string of
    3+ characters, passed as a call argument, is that string literal (Ghidra missed the string type)."""
    def sub(m):
        a = int(m.group(2), 16)
        if not 0x42ad80 <= a < 0x452120:
            return m.group(0)
        import agent
        b = agent._read(a, 256)
        raw = b.split(b"\0", 1)[0] if b and b"\0" in b else b""
        if len(raw) < 3 or not all(32 <= c < 127 for c in raw):
            return m.group(0)
        return m.group(1) + string_at(a)
    return RE_DATSTR.sub(sub, s)


RE_DATF = re.compile(r"\bDAT_([0-9a-f]{8})\b")


def rw_dat_floats(s):
    """A read of read-only data 'DAT_xxxxxxxx' (.rodata: constant for the whole run) combined with a local declared
    'float' (assigned to it, or compared with it) is that 4-byte constant read as a float. Only when the bits are
    finite."""
    import math
    import struct
    fl = set(re.findall(r"^  float (\w+);$", s, re.M))
    if not fl:
        return s
    def lit(h):
        a = int(h, 16)
        if not 0x42ad80 <= a < 0x452120 - 3:
            return None
        import agent
        b = agent._read(a, 4)
        if not b or len(b) < 4:
            return None
        v = struct.unpack("<f", b)[0]
        if not math.isfinite(v):
            return None
        t = f"{v:.9g}"
        return t + ("" if any(c in t for c in ".e") else ".0") + "f"
    def asg(m):
        if m.group(1) not in fl:
            return m.group(0)
        v = lit(m.group(2))
        return f"{m.group(1)} = {v};" if v else m.group(0)
    s = re.sub(r"(?<![\w.>])(\w+) = DAT_([0-9a-f]{8});", asg, s)
    def cmp1(m):
        v = lit(m.group(3)) if m.group(1) in fl else None
        return f"{m.group(1)} {m.group(2)} {v}" if v else m.group(0)
    s = re.sub(r"(?<![\w.>])(\w+) (<=|>=|<|>|==|!=) DAT_([0-9a-f]{8})\b", cmp1, s)
    def cmp2(m):
        v = lit(m.group(1)) if m.group(3) in fl else None
        return f"{v} {m.group(2)} {m.group(3)}" if v else m.group(0)
    return re.sub(r"\bDAT_([0-9a-f]{8}) (<=|>=|<|>|==|!=) (\w+)\b(?![\w.>(])", cmp2, s)


RE_VTVAR = re.compile(r"^  (\w+__vtable) \*(\w+);\n", re.M)


def rw_split_vcalls(s):
    """'pIVar2 = X->__vtable; ... (*(pIVar2->M).__pfn)((int)&X->__vtable + d, a)' -> X->M(a).
    The object is taken from the this-adjust argument of each call."""
    vars_ = [m.group(2) for m in RE_VTVAR.finditer(s)]
    for v in vars_:
        rx = re.compile(r"\(\*(?:\(code \*\))?\(" + v + r"->(\w+)\)\.__pfn\)\s*\(")
        for _ in range(200):
            m = rx.search(s)
            if not m:
                break
            p = m.end() - 1
            e = match_paren(s, p)
            args = split_args(s[p + 1:e])
            # the object: the last 'v = X->__vtable;' before the call
            asg = [a for a in re.finditer(r"\b" + v + r" = (.+?)->__vtable;", s[:m.start()])]
            if not asg or not args:
                break
            s = s[:m.start()] + vcall_text(asg[-1].group(1), None, m.group(1), args[1:]) + s[e + 1:]
        if not re.search(r"\(\*(?:\(code \*\))?\(" + v + "->", s):
            s = re.sub(r"^\s*" + v + r" = [^;]*;\n", "", s, flags=re.M)
            s = re.sub(r"^  \w+__vtable \*" + v + r";\n", "", s, flags=re.M)
    return s


def vcall_text(obj, cls, meth, args):
    """A virtual call. GCC 2 names the destructor slot after the class; its last argument is
    __in_chrg (bit 0: delete the object too)."""
    o = f"(({cls} *)({obj}))" if cls else f"({obj})"
    base = re.sub(r"_\d+$", "", meth)
    if base != meth and (not cls or meth not in M.all_methods(cls)):
        meth = base
    if meth.startswith("~") or (meth in M.types and not (cls and meth in M.all_methods(cls))):
        flag = args[-1].strip() if args else "0"
        if flag in ("1", "3"):
            return f"delete {o}"
        return f"{o}->~{meth.lstrip('~')}()"
    return f"{o}->{meth}({', '.join(args)})"


RE_UVCALL = re.compile(r"\(\*\*\(code \*\*\)\((?:\*\(int \*\)|\*(?=\w))(hamster::g_aSingletons\[(?:0x[0-9a-f]+|\d+)\]|this->\w+|\w+)"
                       r" \+ (0x[0-9a-f]+)\)\)\s*\(")


def decl_types(body, gparams, ctx):
    """name -> pointee class, for 'T *name' locals/params whose T is a known class."""
    out = {}
    if ctx.cls:
        out["this"] = ctx.cls
    for t, n in gparams:
        out[n] = t
    for m in re.finditer(r"^  ([A-Za-z_][\w:<>, ]*?) \*(\w+);$", body, re.M):
        out[m.group(2)] = m.group(1)
    res = {}
    for n, t in out.items():
        t = t.rstrip("* ").strip()
        t = M.orig2port.get(t, M.gnames.get(t, flat(t)))
        if t in M.types:
            res[n] = t
    return res


def rw_hoisted_vtables(s):
    """'v = *(int *)G;' (the vtable pointer, loaded once by the compiler) followed by '(**(code **)(v + 0xN))(..)' and
    '*(short *)(v + 0xM)': the uses read '*(int *)G' again (the object is not reassigned after the load, and the
    vtable pointer is not rewritten between them)."""
    for m in list(re.finditer(r"^(\s*)(\w+) = \*\(int \*\)(\w+|this->\w+|(?:_7hamster_g_aSingletons|hamster::g_aSingletons)\[\w+\]);$",
                              s, re.M)):
        v, g = m.group(2), m.group(3)
        if len(re.findall(rf"(?<![\w.>]){v}\s*=(?!=)", s)) != 1:
            continue
        if re.fullmatch(r"[\w]+", g) and re.search(rf"(?<![\w.>]){g}\s*=(?!=)", s[m.end():]):
            continue
        if not re.fullmatch(r"\w+", g) and "g_aSingletons" not in g:
            continue
        use = re.compile(rf"(?<=\()\s*{v} \+ (0x[0-9a-f]+|\d+)(?=\))")
        n_vt = len(use.findall(s[m.end():]))
        if n_vt:
            tail = use.sub(lambda u: f"*(int *){g} + {u.group(1)}", s[m.end():])
            s = s[:m.end()] + tail
    return s


def rw_untyped_vcalls(s, types):
    """(**(code **)(*(int *)G + 0xNC))(G + delta, args...) -> ((Cls *)G)->Slot(args)."""
    s = rw_hoisted_vtables(s)
    for _ in range(200):
        for m in RE_UVCALL.finditer(s):
            g, off = m.group(1), int(m.group(2), 16)
            sm = re.match(r"hamster::g_aSingletons\[(0x[0-9a-f]+|\d+)\]", g)
            cls = M.singleton.get(int(sm.group(1), 0)) if sm else types.get(g)
            if not cls or (off - 4) % 8:
                continue
            meth = M.vslot.get((cls, (off - 4) // 8))
            p = m.end() - 1
            e = match_paren(s, p)
            if e < 0:
                continue
            args = split_args(s[p + 1:e])
            if not meth and off == 0xc and len(args) == 2 and re.fullmatch(r"[0-3]", args[1].strip()) \
                    and "~" + cls in M.all_methods(cls):
                meth = "~" + cls        # vtable slot 1 is the virtual destructor (every typed use in Ghidra's output)
            if not meth:
                continue
            s = s[:m.start()] + vcall_text(g, cls, meth, args[1:]) + s[e + 1:]
            break
        else:
            return s
    return s


def scoped(q, ctx):
    """C++ name lookup from inside the function: 'theRoadArray' in AI::Road::Lane::Class::f is the first of
    AI::Road::Lane::Class::theRoadArray, AI::Road::Lane::theRoadArray, AI::Road::theRoadArray, ... that exists."""
    scope = ctx.qname.split("::")[:-1] if ctx and ctx.qname else []
    for k in range(len(scope), 0, -1):
        cand = "::".join(scope[:k] + [q])
        if cand in M.gmap:
            return M.gmap[cand]
        if cand in M.fn_orig:
            return M.fn_orig[cand]
        if cand in M.orig2port and M.orig2port[cand] in M.types:
            return M.orig2port[cand]
    return None


def rw_qualified(s, ctx):
    """Qualified names: types, globals, free functions, method calls."""
    out, pos = [], 0
    for m in RE_QUAL.finditer(s):
        if m.start() < pos:
            continue
        q = m.group(1)
        after = s[m.end():m.end() + 1]
        rep = None
        if q in M.gmap:
            rep = M.gmap[q]
        elif flat(q) in M.types or q in M.orig2port:
            rep = M.orig2port.get(q, flat(q))
        elif q in M.fn_orig:
            rep = M.fn_orig[q]
        elif flat(q) in M.funcs or flat(q) in M.globals:
            rep = flat(q)
        elif M.suffix.get(q) and (M.suffix[q] in M.funcs or M.suffix[q] in M.globals or M.suffix[q] in M.types):
            rep = M.suffix[q]
        elif scoped(q, ctx):
            rep = scoped(q, ctx)
        else:
            cls_q, meth = q.rsplit("::", 1)
            cls = M.orig2port.get(cls_q, flat(cls_q))
            if cls not in M.types and M.suffix.get(cls_q) in M.types:
                cls = M.suffix[cls_q]
            ms = M.all_methods(cls)
            om = re.match(r"(==|!=|=)\(", s[m.end():]) if meth == "operator" else None
            if om:
                # 'C::operator!=(p, (NullType *)0)': the comparison with the null literal, which STABS names
                # __ne__<len>C<...>NullType_i (__eq__ / __as__ likewise) and declares without the dummy parameter
                kind = {"==": "eq", "!=": "ne", "=": "as"}[om.group(1)]
                p = m.end() + len(om.group(1))
                e = match_paren(s, p)
                args = [rw_qualified(x, ctx) for x in split_args(s[p + 1:e])] if e > 0 else []
                cand = [n for n in ms if re.fullmatch(rf"__{kind}__\d+\w+POQ2\d+\w+8NullType_i", n)]
                if len(args) == 2 and len(cand) == 1 and \
                        re.fullmatch(r"\(\s*_func_int_\w*NullType\w*\s*\*\)\s*0x0", args[1].strip()):
                    out.append(s[pos:m.start()])
                    out.append(f"({args[0]})->{cand[0]}()")
                    pos = e + 1
                    continue
            if meth == "operator" and s.startswith("()(", m.end()) and "operator" in ms:
                # a functor call 'Cls::operator()(&obj, args)' -> '(&obj)->operator()(args)'
                p = m.end() + 2
                e = match_paren(s, p)
                args = [rw_qualified(x, ctx) for x in split_args(s[p + 1:e])]
                if e > 0 and args:
                    out.append(s[pos:m.start()])
                    out.append(f"({args[0]})->operator()({', '.join(args[1:])})")
                    pos = e + 1
                    continue
            if after == "(" and cls in M.types and meth.lstrip("~") == cls.split("__")[-1] and \
                    meth.lstrip("~") in (cls, cls_q.split("::")[-1]):
                p = m.end()
                e = match_paren(s, p)
                args = [rw_qualified(x, ctx) for x in split_args(s[p + 1:e])]
                if args:
                    out.append(s[pos:m.start()])
                    if meth.startswith("~"):
                        flag = args[1].strip() if len(args) > 1 else "2"
                        out.append(f"delete (({cls} *)({args[0]}))" if flag in ("1", "3")
                                   else f"(({cls} *)({args[0]}))->~{cls}()")
                    else:
                        out.append(f"new ((void *)({args[0]})) {cls}({', '.join(args[1:])})")
                    pos = e + 1
                    continue
            if after == "(" and meth in ms:
                if ms[meth]:
                    rep = f"{cls}::{meth}"
                else:
                    p = m.end()
                    e = match_paren(s, p)
                    args = split_args(s[p + 1:e])
                    if args:
                        args = [rw_qualified(x, ctx) for x in args]
                        out.append(s[pos:m.start()])
                        out.append(f"(({cls} *)({args[0]}))->{cls}::{meth}({', '.join(args[1:])})")
                        pos = e + 1
                        continue
        if rep is not None:
            out.append(s[pos:m.start()]); out.append(rep); pos = m.end()
    out.append(s[pos:])
    return "".join(out)


def rw_own_calls(s, ctx):
    """Unqualified calls Ghidra writes for methods of the current class: 'F(this,...)' -> 'this->F(...)'."""
    if not ctx.cmethods:
        return s
    out, pos = [], 0
    for m in re.finditer(r"(?<![\w.>:])(\w+)\(", s):
        if m.start() < pos:
            continue
        f = m.group(1)
        if f not in ctx.cmethods or ctx.cmethods[f]:
            continue
        p = m.end() - 1
        e = match_paren(s, p)
        args = [rw_own_calls(x, ctx) for x in split_args(s[p + 1:e])]
        if not args:
            continue
        out.append(s[pos:m.start()])
        out.append(f"({args[0]})->{ctx.cls}::{f}({', '.join(args[1:])})" if args[0] != "this"
                   else f"this->{f}({', '.join(args[1:])})")
        pos = e + 1
    out.append(s[pos:])
    return "".join(out)


RE_TEMP = re.compile(r"^(?:[a-z]{1,4}[A-Z]?Var\d+|[a-zA-Z]+Stack_\w+|local_\w+|this_0\d)$")


INT_CLASS = {"int": "i32", "unsignedint": "i32", "uint": "i32", "uint32": "i32", "int32": "i32", "uint32_t": "i32",
             "int32_t": "i32", "size_t": "i32", "dword": "i32", "unsigned": "i32",
             "short": "i16", "unsignedshort": "i16", "ushort": "i16", "uint16": "i16", "int16": "i16",
             "uint16_t": "i16", "int16_t": "i16", "word": "i16",
             "char": "i8", "unsignedchar": "i8", "signedchar": "i8", "uchar": "i8", "byte": "i8", "sbyte": "i8",
             "uint8": "i8", "int8": "i8", "uint8_t": "i8", "int8_t": "i8"}


def norm_type(t):
    """Type for name matching: typedefs resolved, same-size integers equal (Ghidra loses signedness)."""
    t = re.sub(r"\s+", "", re.sub(r"\b(struct|union|enum|const)\b", "", t))
    stars = len(t) - len(t.rstrip("*&"))
    base = t.rstrip("*&")
    for _ in range(8):
        if base in INT_CLASS or base not in M.typedef:
            break
        base = M.typedef[base]
    return INT_CLASS.get(base, base) + "*" * stars


def rename_temps(s, ctx, taken_extra, params):
    """Give Ghidra's temporaries (iVar1, pfVar2...) their PS2 names: a temporary is renamed when it is
    the only temporary of its type and exactly one PS2 local of that type is not in use yet."""
    stabs = {}
    for m in re.finditer(r"^\t// (.+?)\s*\b(\w+)((?:\[\w*\])*);$", ctx.skel_body or "", re.M):
        t, n = norm_type(m.group(1)), m.group(2)
        if m.group(3) or n == "this":
            continue
        stabs.setdefault(n, set()).add(t)
    used = set(re.findall(r"\b[A-Za-z_]\w*\b", s)) | set(taken_extra) | set(params)
    by_type = {}
    for n, ts in stabs.items():
        if len(ts) == 1 and n not in used and n not in M.types and n not in M.globals and n not in M.funcs:
            by_type.setdefault(next(iter(ts)), []).append(n)
    temps = {}
    for m in re.finditer(r"^  ([^\n;=()\[\]]+?)\s*(\**)(\w+);$", s, re.M):
        if RE_TEMP.match(m.group(3)):
            temps.setdefault(norm_type(m.group(1) + m.group(2)), []).append(m.group(3))
    for t, ts in temps.items():
        cands = by_type.get(t, [])
        if len(ts) == 1 and len(cands) == 1:
            s = re.sub(r"\b" + ts[0] + r"\b", cands[0], s)
    return s


def fix_cvt(s, ncvt):
    """Ghidra shows the R5900 float->int conversion (cvt.w.s, truncating) as BITCAST(int, x). Each one not
    directly inside BITCAST(float, ...) (the max/min bit trick, where the bit view is right) becomes
    (int)(x), when the machine code has at least that many cvt.w.s."""
    hits = []
    for m in re.finditer(r"\bBITCAST\(int,", s):
        d, k = 0, m.start() - 1                      # innermost call around this one
        while k >= 0:
            if s[k] == ")":
                d += 1
            elif s[k] == "(":
                if d == 0:
                    break
                d -= 1
            k -= 1
        if k >= 7 and s[k - 7:k + 1] == "BITCAST(" and s.startswith("float,", k + 1):
            continue
        hits.append(m)
    if not hits or len({s[m.end():match_paren(s, m.start() + 7)].strip() for m in hits}) > ncvt:
        return s                                     # (Ghidra repeats one conversion's expression: count distinct)
    for m in reversed(hits):
        e = match_paren(s, m.start() + 7)
        if e < 0:
            return s
        s = s[:m.start()] + "(int)(" + s[m.end():e].strip() + ")" + s[e + 1:]
    return s


STMT_KW = {"return", "goto", "break", "continue", "delete", "throw", "case", "else", "do"}


def drop_unused_locals(s):
    """Ghidra's declarations whose variable no rule left in use (vtable temporaries...)."""
    for m in list(re.finditer(r"^  ([A-Za-z_][\w:<>, *&]*?)\b([A-Za-z_]\w*)(?:\[\w*\])?;\n", s, re.M)):
        if m.group(1).split()[0] in STMT_KW:            # 'return x;', 'goto LAB;': statements, not declarations
            continue
        if len(re.findall(r"\b" + re.escape(m.group(2)) + r"\b", s)) == 1:
            s = s.replace(m.group(0), "", 1)
    return s


def postfix_start(s, i):
    """Start of the postfix expression ending just before s[i] (identifiers, '.', '->', (...), [...])."""
    j = i
    while j > 0:
        c = s[j - 1]
        if c.isalnum() or c == "_" or c == ".":
            j -= 1
        elif c == ">" and j > 1 and s[j - 2] == "-":
            j -= 2
        elif c in ")]":
            o = {")": "(", "]": "["}[c]
            d, k = 0, j - 1
            while k >= 0:
                if s[k] == c:
                    d += 1
                elif s[k] == o:
                    d -= 1
                    if d == 0:
                        break
                k -= 1
            if k < 0:
                break
            j = k
        else:
            break
    return j


def rw_vec_index(s):
    """X.m_Vector[i] / X.col[r][i] on long128 fields (Ghidra: float[4]) -> AP_F4(X.m_Vector)[i]."""
    if not M.v128:
        return s
    rx = re.compile(r"(?:\.|->)(" + "|".join(sorted(M.v128, key=len, reverse=True)) + r")\[")
    pos = 0
    for _ in range(5000):
        m = rx.search(s, pos)
        if not m:
            return s
        b = postfix_start(s, m.start())
        e = m.end() - 1
        if M.v128[m.group(1)]:                        # array of vectors: keep the row index inside
            e = match_paren(s, e) + 1
            if s[e:e + 1] != "[":
                pos = e
                continue
        s = s[:b] + "AP_F4(" + s[b:e] + ")" + s[e:]
        pos = e + 7
    return s


def operand_end(s, i):
    """End (exclusive) of the cast operand / unary expression starting at s[i]."""
    while i < len(s) and s[i] == " ":
        i += 1
    if i < len(s) and s[i] in "&*-!~":
        return operand_end(s, i + 1)
    if i < len(s) and s[i] == "(":
        e = match_paren(s, i)
        inner = s[i + 1:e]
        if re.fullmatch(r"\s*[A-Za-z_][\w:<>, ]*\s*\**\s*", inner):   # a cast: '(T *)expr'
            return operand_end(s, e + 1)
        i = e + 1
    else:
        m = re.match(r"[\w.]+", s[i:])
        if not m:
            return i
        i += m.end()
    while i < len(s):                                   # postfix chain
        if s.startswith("->", i):
            m = re.match(r"->\s*\w+", s[i:]); i += m.end() if m else 2
        elif s[i] == ".":
            m = re.match(r"\.\w+", s[i:]); i += m.end() if m else 1
        elif s[i] in "([":
            i = match_paren(s, i) + 1
        else:
            break
    return i


def arg_end(s, i):
    d = 0
    while i < len(s):
        c = s[i]
        if c in "([{":
            d += 1
        elif c in ")]}":
            if d == 0:
                return i
            d -= 1
        elif c == "," and d == 0:
            return i
        i += 1
    return i


def onefield(t):
    """The member name of a struct that is exactly one integer word (a handle: CAutoPtr-like, PI_MATERIAL_HANDLE...)."""
    L = M.layout.get(t)
    if L and len(L["fields"]) == 1 and not L["bases"] and not L["union"] and not L.get("odd") and \
            L["fields"][0][0] == 0 and not L["fields"][0][3] and M.ps2_size(L["fields"][0][1]) == L["size"] and \
            (M.ps2_scalar(L["fields"][0][1]) or (0, ""))[1] in ("num", "enum") and \
            M.ps2_scalar(L["fields"][0][1])[0] <= 4 and "float" not in L["fields"][0][1]:
        return L["fields"][0][2]
    return None


def fix_line(line, col, msg):
    """Repair one line for one clang diagnostic. -> new line, or None (no rule)."""
    c = col - 1
    m = (re.match(r"assigning to '(.+?)'(?: \(aka '.*?'\))? from incompatible type", msg)
         or re.match(r"incompatible (?:pointer|integer to pointer|pointer to integer) types? assigning to '(.+?)'", msg)
         or re.match(r"cannot initialize a variable of type '(.+?)'", msg))
    if m:
        t = m.group(1)
        a = re.match(r"^(\s*.*?[^=!<>+\-*/&|^%]=)\s*(.+?);\s*$", line)
        if a and "(" + t + ")" not in a.group(2):
            return f"{a.group(1)} ({t})({a.group(2)});"
        return None
    m = re.match(r"cannot initialize return object of type '(.+?)'", msg)
    if m:
        a = re.match(r"^(\s*return)\s+(.+?);\s*$", line)
        if a:
            return f"{a.group(1)} ({m.group(1)})({a.group(2)});"
        return None
    m = re.match(r"non-const lvalue reference to type '(.+?)'(?: \(aka '.*?'\))? cannot bind to a "
                 r"(?:temporary of type|value of unrelated type) '(.+?)'", msg)
    if m and m.group(2).rstrip().endswith("*"):
        e = arg_end(line, c)
        arg = line[c:e]
        tail = line[e:]
        if arg.rstrip().endswith(";"):             # 'return expr;': the ';' ends the statement, it is not part of the operand
            arg, tail = arg.rstrip()[:-1], ";" + tail
        new = arg.strip()[1:] if arg.strip().startswith("&") else f"*({arg.strip()})"
        return line[:c] + new + tail
    m = re.match(r"member reference (?:base )?type '.*' (?:\(aka '.*'\) )?is not a pointer; did you mean to use '\.'\?", msg)
    if m and line.startswith("->", c):
        return line[:c] + "." + line[c + 2:]          # the object itself, not a pointer to it
    m = re.match(r"member reference type '.*' (?:\(aka '.*'\) )?is a pointer; did you mean to use '->'\?", msg)
    if m and line.startswith(".", c):
        return line[:c] + "->" + line[c + 1:]
    m = re.match(r"too many arguments to function call, expected (?:single argument '\w+'|\d+)", msg)
    if m:
        # Ghidra passes a register the callee's STABS signature does not take (the callee never reads it): drop the
        # surplus arguments, but only side-effect-free ones (names, member paths, literals)
        k = c
        while k > 0 and line[k - 1] in " \t":
            k -= 1
        if k == 0 or line[k - 1] not in ",(":
            return None
        end = c
        extra = []
        while True:
            e = arg_end(line, end)
            extra.append(line[end:e])
            if e < len(line) and line[e] == ",":
                end = e + 1
                continue
            break
        if not all(re.fullmatch(r"\s*(?:[\w.\[\]]|->)+\s*", a) for a in extra):
            return None
        return (line[:k - 1] if line[k - 1] == "," else line[:k]) + line[e:]
    m = re.match(r"cannot initialize a parameter of type '(\w+)' with an (?:rvalue|lvalue) of type "
                 r"'(int|unsigned int|uint|short|unsigned short|char|unsigned char|uint8_t|uint16_t|uint32_t|int32_t|bool)'", msg)
    if m and m.group(1) in M.enums:
        # an integer where the parameter is an enumeration: the same value
        e = arg_end(line, c)
        arg = line[c:e]
        tail = line[e:]
        if arg.rstrip().endswith(";"):
            arg, tail = arg.rstrip()[:-1], ";" + tail
        if arg.strip().startswith("(" + m.group(1) + ")"):
            return None
        return line[:c] + f"({m.group(1)})({arg.strip()})" + tail
    m = re.match(r"no matching (?:member )?function for call to '(\w+)' @@(\d+)@@(.+?)@@(?:struct )?(\w+)$", msg)
    if m and m.group(4) in M.autoptr and m.group(3).rstrip().endswith("*"):
        # a smart pointer parameter given the raw pointer Ghidra shows (CAutoPtr<T> is one pointer-sized word)
        k = [x.start() for x in re.finditer(r"\b" + m.group(1) + r"\(", line)]
        if len(k) != 1:
            return None
        p0 = k[0] + len(m.group(1))
        e0 = match_paren(line, p0)
        args = split_args(line[p0 + 1:e0])
        n = int(m.group(2)) - 1
        if e0 < 0 or n >= len(args):
            return None
        t = m.group(4)
        args[n] = f"{t}{{(decltype({t}::m_pPointer))({args[n].strip()})}}"
        return line[:p0 + 1] + ", ".join(args) + line[e0:]
    m = re.match(r"no viable conversion from '(.+?)'(?: \(aka '.*?'\))? to '(?:struct )?(\w+)'$", msg)
    if m and m.group(2) in M.autoptr and m.group(1).rstrip().endswith("*"):
        e = arg_end(line, c)
        arg = line[c:e]
        tail = line[e:]
        if arg.rstrip().endswith(";"):
            arg, tail = arg.rstrip()[:-1], ";" + tail
        t = m.group(2)
        return line[:c] + f"{t}{{(decltype({t}::m_pPointer))({arg.strip()})}}" + tail
    m = re.match(r"cannot cast from type '(?:struct )?([\w:]+)' to pointer type '(?:struct )?([\w:]+) \*'$", msg)
    if m and m.group(1) == m.group(2) and m.group(1) in M.layout:
        # a struct returned by value that Ghidra shows as a pointer to the (hidden) result: 'p = (T *)(call());'
        # -> the result is kept in a local and p points at it
        pre = f"({m.group(2)} *)"
        a = re.match(r"^(\s*)(\w+) = $", line[:c])
        if not (a and line.startswith(pre, c)):
            return None
        e = operand_end(line, c + len(pre))
        if line[e:].strip() != ";":
            return None
        import zlib
        tmp = f"__rv{zlib.crc32(line.encode()) & 0xffffff:06x}"
        return f"{a.group(1)}{m.group(1)} {tmp} = {line[c + len(pre):e].strip()};\n{a.group(1)}{a.group(2)} = &{tmp};"
    m = re.match(r"cannot cast from type '(?:struct )?(\w+)' to pointer type '(?:struct )?([\w:]+) \*'", msg)
    if m and M.autoptr_to.get(m.group(1)) == re.sub(r"\bconst\b|\s+", "", m.group(2)):
        # a smart pointer Ghidra shows as the raw pointer: '(T *)(p)' -> '(T *)((p).m_pPointer)'
        pre = f"({m.group(2)} *)"
        k = c if line.startswith(pre, c) else -1          # clang's caret is at the cast expression itself
        if k >= 0:
            ce = k + len(pre)
            e = operand_end(line, ce)
            return line[:ce] + f"(({line[ce:e].strip()}).m_pPointer)" + line[e:]
        return None
    m = re.match(r"no matching conversion for C-style cast from '(?:long128|(?:unsigned )?__int128)'(?: \(aka '(?:unsigned )?__int128'\))? to '(?:struct )?(\w+)'", msg)
    if m and line[c] == "(":
        # a 16-byte vector struct from the raw 128-bit value: the same bytes
        ce = match_paren(line, c)
        e = operand_end(line, ce + 1)
        return line[:c] + f"AP_VEC<{line[c + 1:ce].strip()}>({line[ce + 1:e].strip()})" + line[e:]
    INTS = r"(?:int|unsigned int|uint|int32_t|uint32_t|uint32|int32|short|unsigned short|char|unsigned char|uint8_t|uint16_t|bool)"
    m = re.match(r"no matching conversion for C-style cast from '" + INTS + r"'(?: \(aka '.*?'\))? to '(?:struct )?(\w+)'", msg)
    if m and line.startswith("(", c) and onefield(m.group(1)):
        # a one-word handle struct built from its integer value: the word travels in a register as the integer
        t, f = m.group(1), onefield(m.group(1))
        ce = match_paren(line, c)
        e = operand_end(line, ce + 1)
        return line[:c] + f"{t}{{(decltype({t}::{f}))({line[ce + 1:e].strip()})}}" + line[e:]
    m = re.match(r"(?:no viable conversion from '" + INTS + r"'(?: \(aka '.*?'\))? to '(?:struct )?(\w+)'|"
                 r"cannot initialize a parameter of type '(?:struct )?(\w+)' with an rvalue of type '" + INTS + r"')$", msg)
    if m and onefield(m.group(1) or m.group(2)):
        t = m.group(1) or m.group(2)
        e = arg_end(line, c)
        arg, tail = line[c:e], line[e:]
        if arg.rstrip().endswith(";"):
            arg, tail = arg.rstrip()[:-1], ";" + tail
        return line[:c] + f"{t}{{(decltype({t}::{onefield(t)}))({arg.strip()})}}" + tail
    m = re.match(r"no matching conversion for C-style cast from '(.+?)' to '(?:struct )?(\w+)'", msg)
    if m and m.group(2) in M.autoptr:
        t = m.group(2)
        if line[c] != "(":
            return None
        ce = match_paren(line, c)
        e = operand_end(line, ce + 1)
        return line[:c] + f"{t}{{(decltype({t}::m_pPointer))({line[ce + 1:e].strip()})}}" + line[e:]
    return None


def rw_tokens(s, renames, local_names=frozenset(), ctx=None):
    def tok(m):
        w = m.group(0)
        if w in renames:
            return renames[w]
        if w in UNDEF:
            return UNDEF[w]
        if w in M.gnames:
            return M.gnames[w]
        if w not in M.funcs and w not in M.globals and w not in M.types and w not in local_names:
            r = M.suffix.get(w)
            if r and (r in M.funcs or r in M.globals or r in M.types):
                return r
            r = scoped(w, ctx)
            if r:
                return r
        return w
    def tok2(m):
        k = m.start()
        if k and (s[k - 1] == "." or s[max(0, k - 2):k] in ("->", "::")):
            return m.group(0)
        return tok(m)
    return re.sub(r"\b[A-Za-z_]\w*\b", tok2, s)


def rw_floats(s):
    # PS2 game code is single precision; Ghidra prints float constants without 'f'.
    return RE_FLOAT.sub(lambda m: m.group(1) + ("f" if "." in m.group(1) or "e" in m.group(1).lower() else ""), s)


def strip_strings(s):
    """Copy of s with string/char literal contents blanked (for pattern checks)."""
    return re.sub(r'"(\\.|[^"\\])*"', '""', s)


RE_VTSTORE = re.compile(r"^\s*[^;\n]*(?:__vtable|\b_vb\w*)\s*=[^;]*;\s*$|^\s*[^;\n]*=\s*\(\w+\)\s*:*\w+_virtual_table;\s*$", re.M)
RE_DELETE_THIS = re.compile(r"^\s*if \(\(__in_chrg & 1U?\) != 0\) \{\n\s*__builtin_delete\(this\);\n\s*\}\n", re.M)
RE_SUBOBJ_CALL = re.compile(r"^\s*([\w:]+)::(~?)(\w+)\(((?:\(\w[\w:]* \*\))?\s*(?:this|&this->[\w.]+|&\(this->[\w.]+\)[\w.]*))"
                            r"\s*(?:,\s*([^;]*))?\);\s*$", re.M)


def ctor_dtor_body(body, is_dtor):
    """GCC 2 constructor/destructor body -> the C++ body: C++ itself sets the vtables, runs base and
    member constructors/destructors, and frees the object for 'delete'."""
    body = RE_DELETE_THIS.sub("", body)
    body = RE_VTSTORE.sub("", body)
    bad = []

    def sub(m):
        cls, tilde, name, extra = m.group(1).split("::")[-1], m.group(2), m.group(3), (m.group(5) or "").strip()
        if cls != name:
            return m.group(0)                            # an ordinary method call
        if tilde or extra in ("", "__in_chrg", "0", "1", "2", "3"):
            return ""
        bad.append(f"{cls} constructed with arguments")
        return m.group(0)
    body = RE_SUBOBJ_CALL.sub(sub, body)
    if bad:
        return body, "base/member " + bad[0]
    body = re.sub(r"^\s*return this;\s*$", "", body, flags=re.M)
    body = re.sub(r"\b__in_chrg\b", "1", body)
    return body, None


RE_VPTR_STORE = re.compile(r"^(\s*)(?:\*(\w+)|(\w+)\[(\d+|0x[0-9a-f]+)\]|\*\(__vtbl_ptr_type \*\*\)\(\(int\)(\w+) \+ (\d+|0x[0-9a-f]+)\))"
                           r" = ([\w:<>, ]+?)_virtual_table;$", re.M)


def rw_inline_new(body, ctx=None):
    """An inlined 'new X' (constructor inlined into a factory function): 'P = (uint *)__builtin_new(N); *P = X_virtual_table;
    P[k] = 0; ...'. The vtable symbol names the class being constructed (the allocation size agrees with it): P is
    an 'X *', the allocation is cast to it, the vtable store is the placement construction and the remaining stores
    are field stores, resolved to member names by offset (rw_ps2_offsets)."""
    stores = {}
    for m in RE_VPTR_STORE.finditer(body):
        pv = m.group(2) or m.group(3) or m.group(5)
        off = 0 if m.group(2) else (int(m.group(4), 0) * 4 if m.group(3) else int(m.group(6), 0))
        cls = M.orig2port.get(m.group(7).strip(), flat(m.group(7).strip()))
        stores.setdefault(pv, []).append((m, off, cls))
    cm = re.search(r"Creator<\s*([\w:]+)\s*[,>]", ctx.qname or "") if ctx else None
    if cm and not stores:
        # hamster::C[Caged]ObjectCreator<A, I...>::Create: allocates an A, initialises its members (the inlined
        # constructor) and returns it: the returned local is an 'A *'
        rv = re.findall(r"^\s*return (\w+);$", body, re.M)
        cls = M.orig2port.get(cm.group(1), flat(cm.group(1)))
        if len(set(rv)) == 1 and cls in M.layout:
            stores = {rv[0]: [(None, 0, cls)]}
    for pv, lst in stores.items():
        if len(lst) != 1:
            continue
        m, off, cls = lst[0]
        L = M.layout.get(cls)
        dm = re.search(rf"^  (uint32_t|uint|undefined4|uint32|void|int|u?int32_t) \*{pv};$", body, re.M)
        am = re.search(rf"^(\s*){pv} = (.*\b(\w+)\(.*\));$", body, re.M)
        if not (L and dm and am) or (m and am.start() > m.start()) or L.get("odd"):
            continue
        n = re.search(r"__builtin_new\((0x[0-9a-f]+|\d+)\)", am.group(2))
        if n and int(n.group(1), 0) != L["size"]:
            continue
        if not n and (off != 0 or am.group(3) == "__builtin_new"):
            continue
        if m is not None and m.group(3) and dm.group(1) in ("void", "int"):
            continue                                       # P[k]: element size unknown
        if len(re.findall(rf"(?<![\w.>]){pv}\s*=(?!=)", body)) != 1:
            continue
        b = body
        b = b.replace(am.group(0), f"{am.group(1)}{pv} = ({cls} *)({am.group(2)});", 1)
        b = b.replace(dm.group(0), f"  {cls} *{pv};", 1)
        if m is not None:
            b = b.replace(m.group(0), f"{m.group(1)}new ((void *)({pv})) {cls};", 1)
        if dm.group(1) not in ("void", "int"):                 # 'P[k]', 'P + k' of a 4-byte element type
            b = re.sub(rf"(?<![\w.>]){pv}\[(\d+|0x[0-9a-f]+)\]",
                       lambda u: f"*(uint32_t *)((int){pv} + {int(u.group(1), 0) * 4})", b)
            b = re.sub(rf"\(\s*{pv} \+ (\d+|0x[0-9a-f]+)\)", lambda u: f"((int){pv} + {int(u.group(1), 0) * 4})", b)
        # P was scaled as a 4-byte-element pointer: any other arithmetic on it would change meaning as an X *
        chk = re.sub(rf"\(int\){pv} \+ ", "", re.sub(rf"^  {cls} \*{pv};$", "", b, flags=re.M))
        if re.search(rf"(?<![\w.>]){pv}\s*(?:[-+]|\[|\+\+|--)|\*\s*{pv}\b", chk):
            continue
        body = b
    return body


def retype_locals(body, ctx):
    """Ghidra often types a local 'int *p' that the STABS locals (skeleton comments) know as
    'struct X *p'. When the name is unique in the comments and X is a known class, use X."""
    real = {}
    for l in (ctx.skel_body or "").split("\n"):
        m = re.match(r"\t// (?:struct |class )?([\w:]+) \*(\w+);$", l)
        if m:
            real.setdefault(m.group(2), set()).add(M.orig2port.get(m.group(1), flat(m.group(1))))
    def arith(n):
        """Ghidra scaled the pointer arithmetic by its guessed pointee: any use that depends on it blocks the retype
        (only whole-pointer uses, and the vtable load '*p + 0xN' of a virtual call, are allowed)."""
        body_ = body.replace(f"*{n} + ", "VTLOAD ").replace(f"(int){n} + (int)*(short *)", "THISADJ ")
        body_ = re.sub(rf"^  [\w ]+ \*{n};$", "", body_, flags=re.M)
        return re.search(rf"(?<![\w.>]){n}\s*(?:[-+]|\[|\+\+|--)|(?:\+\+|--|\*)\s*{n}\b|\*\s*\(\s*\w+\s*\*\)\s*{n}\b", body_)
    def sub(m):
        t = real.get(m.group(1), set())
        if len(t) == 1 and next(iter(t)) in M.types and not arith(m.group(1)):
            return f"  {next(iter(t))} *{m.group(1)};"
        return m.group(0)
    return re.sub(r"^  (?:int|uint|undefined4|void) \*(\w+);$", sub, body, flags=re.M)


RE_SLOT = re.compile(r"\(\s*((?:const\s+)?[A-Za-z_][\w ]*?(?:\s*\*)*)\s*\*\s*\)\s*\(\s*\((?:uint|int|unsigned int)\)\s*&(\w+)\s*\|\s*(\d+)\s*\)")


def rw_stack_slots(body):
    """Ghidra merged neighbouring stack variables: '(int *)((uint)&x | 4)' is the address of the variable that
    follows the 4-byte local x. Each such slot (x, k) becomes a separate local 'x__sK' of the pointee type, provided
    k lies beyond x's PS2 size, every use of '&x |' is of this form, the pointee types agree and fit before the
    next slot. The slots are independent storage on the PS2 too, so their layout is irrelevant."""
    uses = {}
    for m in RE_SLOT.finditer(body):
        uses.setdefault(m.group(2), {}).setdefault(int(m.group(3)), set()).add(re.sub(r"\s+", " ", m.group(1)))
    out = body
    for x, slots in uses.items():
        d = re.search(rf"^  ([A-Za-z_][\w:<>, ]*?) {x};$", body, re.M)
        if not d or len(re.findall(rf"&{x}\s*\|", body)) != sum(len(re.findall(rf"&{x}\s*\|\s*{k}\s*\)", body)) for k in slots):
            continue
        sz = M.ps2_size(d.group(1)) or M.ps2_size(flat(d.group(1)))
        ks = sorted(slots)
        ok = sz is not None and ks[0] >= sz and all(len(t) == 1 for t in slots.values())
        for i, k in enumerate(ks):
            t = next(iter(slots[k]))
            ts = M.ps2_size(t)
            if ts is None or ts > (ks[i + 1] - k if i + 1 < len(ks) else 16):
                ok = False
        if not ok:
            continue
        decl = d.group(0)
        names = {}
        if len(ks) == 1 and len(uses) == 1:
            # Ghidra may also declare the neighbour under its own name, never written directly, only read: when it is
            # the one such scalar of the pointee's size, the slot is that variable
            t = next(iter(slots[ks[0]]))
            cand = []
            for dm in re.finditer(r"^  ([A-Za-z_][\w ]*?) (\w+);$", body, re.M):
                y = dm.group(2)
                if y == x or M.ps2_size(dm.group(1)) != M.ps2_size(t) or not M.ps2_scalar(dm.group(1)):
                    continue
                uses_y = re.findall(rf"(?<![\w.>]){y}\b", body)
                if len(uses_y) >= 2 and not re.search(rf"(?<![\w.>]){y}\s*(?:[-+*/|&^]|<<|>>)?=(?!=)|&\s*{y}\b|{y}\s*(?:\+\+|--)|(?:\+\+|--)\s*{y}\b|{y}\s*\[", body):
                    cand.append(y)
            if len(cand) == 1:
                names[ks[0]] = cand[0]
        out = out.replace(decl, decl + "".join(f"\n  {next(iter(slots[k]))} {x}__s{k};" for k in ks if k not in names), 1)
        for k in ks:
            out = re.sub(rf"\(\s*(?:const\s+)?[A-Za-z_][\w ]*?(?:\s*\*)*\s*\*\s*\)\s*\(\s*\((?:uint|int|unsigned int)\)\s*&{x}\s*\|\s*{k}\s*\)",
                         f"&{names.get(k, x + '__s' + str(k))}", out)
    return out


WORD4 = {"undefined4", "int", "uint", "unsigned int", "uint32", "int32", "uint32_t", "int32_t"}
RE_PSDEREF = re.compile(r"\*\(\s*([A-Za-z_][\w ]*?)\s*(\**)\s*\)\s*\(\s*\(int\)")
RE_PSADDR = re.compile(r"(?<![\w*)\]])\(\s*([A-Za-z_][\w ]*?)\s*(\*+)\s*\)\s*\(\s*\(int\)")
RE_CHAIN = re.compile(r"&?\s*(\w+)((?:\s*(?:->|\.)\s*\w+)*)")


def ptr_env(s, skel, ctx):
    """name -> class for 'T *name' locals / parameters (T a known struct) and 'this'."""
    env = {}
    if ctx.cls:
        env["this"] = ctx.cls
    for t, n in skel:
        m = re.fullmatch(r"(?:struct |class )?([\w:]+) \*", t.strip())
        if m and n and m.group(1) in M.layout:
            env[n] = m.group(1)
    for m in re.finditer(r"^  (?:struct |class )?([A-Za-z_][\w:]*) \*(\w+);$", s, re.M):
        if m.group(1) in M.layout:
            env[m.group(2)] = m.group(1)
    return env


def chain_offset(base, env):
    """'P', '&P->a.b', '(&this->a).b' -> (root name, class of the object at the chain's end, PS2 offset from the
    start of root's pointee, path)."""
    b = re.sub(r"[()\s]", "", base)
    g = re.fullmatch(r"(_7hamster_g_aSingletons|hamster::g_aSingletons)\[(0x[0-9a-f]+|\d+)\]", b)
    if g and M.singleton.get(int(g.group(2), 0)) in M.layout:
        # a singleton of known class: the object is 'g_aSingletons[N]'
        cls = M.singleton[int(g.group(2), 0)]
        return f"(({cls} *)({g.group(1)}[{g.group(2)}]))", cls, 0, ""
    m = re.fullmatch(r"(&?)(\w+)((?:(?:->|\.)\w+)*)", b)
    if not m or m.group(2) not in env:
        return None
    amp, root, rest = m.groups()
    cls, off, path = env[root], 0, ""
    members = re.findall(r"(?:->|\.)(\w+)", rest)
    if members and not amp:
        return None                    # 'P->a' read as a value: its type is a field's, not an address
    if amp and not members:
        return None
    if not amp and not members:
        return root, cls, 0, ""
    for k, mem in enumerate(members):
        found = None
        c = cls
        while c and not found:
            for (fo, ft, fn, dims) in M.layout.get(c, {}).get("fields", []):
                if fn == mem and not dims:
                    found = (fo, ft)
                    break
            else:
                bs = M.layout.get(c, {}).get("bases", [])
                c = bs[0] if bs else None
        if not found:
            return None
        t0 = re.sub(r"\b(struct|class|union)\b", "", found[1]).strip()
        off += found[0]
        path += ("->" if k == 0 else ".") + mem
        if k + 1 < len(members) and t0 not in M.layout:
            return None
        cls = t0
    return root, env[root], off, path


def rw_pieces(s):
    """Ghidra's 128-bit register temporaries: 'undefined auVar [16]' is an unsigned __int128, '(undefined [16])x' a cast
    to it, and 'v._8_4_' the 4 bytes at byte offset 8. Writes become AP_LNSET<8,4>(v, e), reads AP_LN<8,4>(v)
    (autoport_extra.h: a same-size bit copy, or an integer zero-extension / truncation, chosen by the context)."""
    s = re.sub(r"^(  )(?:undefined\d?|uint8_t) (auVar\d+) ?\[16\];$", r"\1unsigned __int128 \2;", s, flags=re.M)
    s = re.sub(r"\((?:undefined\d?|uint8_t)\s+\[16\]\)", "(unsigned __int128)", s)
    s = re.sub(r"\(float\s+\[4\]\)(?=\(?\s*auVar)", "(long128)", s)
    pc = re.compile(r"\b(_(\d+)_(\d+)_)\b")
    out = []
    # writes: a statement 'X._o_n_ = rhs;'
    pos = cur = 0
    rx = re.compile(r"(?m)(?:^|(?<=[;{}]))(\s*)([A-Za-z_][\w.\[\]]*(?:->\w+)*)\._(\d+)_(\d+)_\s*=(?!=)\s*")
    semi = s.replace(";", ",")
    while True:
        m = rx.search(s, cur)
        if not m:
            break
        e = arg_end(semi, m.end())          # up to the statement's ';'
        if e >= len(s) or s[e] != ";":
            cur = m.end()                   # not a plain statement: left as it is (and kept)
            continue
        out.append(s[pos:m.start()])
        out.append(f"{m.group(1)}AP_LNSET<{m.group(3)},{m.group(4)}>({m.group(2)}, {s[m.end():e].strip()})")
        pos = cur = e
    out.append(s[pos:])
    s = "".join(out)
    # reads
    pos, out = 0, []
    for m in re.finditer(r"\._(\d+)_(\d+)_(?!\w)", s):
        if m.start() < pos:
            continue
        b = postfix_start(s, m.start())
        if b < pos or b == m.start():
            continue
        out.append(s[pos:b])
        out.append(f"AP_LN<{m.group(1)},{m.group(2)}>({s[b:m.start()]})")
        pos = m.end()
    out.append(s[pos:])
    return "".join(out)


STR_ARGS = {"sprintf": (1,), "printf": (0,), "fprintf": (1,), "sscanf": (0, 1), "strcmp": (0, 1), "strcasecmp": (0, 1),
            "strncmp": (0, 1), "strncasecmp": (0, 1), "strcpy": (1,), "strncpy": (1,), "strcat": (1,), "strstr": (1,),
            "strchr": (0,), "strlen": (0,)}


def rw_str_args(s):
    """A C string function's string parameter given as an integer address (Ghidra did not see a string there): the
    NUL-terminated printable text at that address of the ELF, as a literal. Only the parameter positions that
    are 'const char *' by the function's C prototype."""
    out, pos = [], 0
    for m in re.finditer(r"(?<![\w.>:])(" + "|".join(STR_ARGS) + r")\(", s):
        if m.start() < pos:
            continue
        p = m.end() - 1
        e = match_paren(s, p)
        if e < 0:
            continue
        args = split_args(s[p + 1:e])
        new, changed = [], False
        for i, a in enumerate(args):
            a2 = a.strip()
            if i in STR_ARGS[m.group(1)] and re.fullmatch(r"0x[0-9a-f]{5,8}", a2):
                lit = string_at(int(a2, 16))
                if lit and re.fullmatch(r'\(char \*\)"(?:[ -~]|\\\d{3})*"', lit) and lit != '(char *)""' \
                        and not re.search(r"\\(?!011|012|015)\d{3}", lit):
                    a = a.replace(a2, lit)
                    changed = True
            new.append(a)
        if changed:
            out.append(s[pos:p + 1]); out.append(",".join(new)); pos = e
    out.append(s[pos:])
    return "".join(out)


def rw_ps2_offsets(s, skel, ctx):
    """*(T *)((int)P + 0xOFF) -> P->field (the member of P's class at that PS2 offset, exactly), and
    (T *)((int)P + 0xOFF) -> (T *)&P->member. P: a typed local/parameter/this or '&P->a.b'. Offsets that do
    not land exactly on a member of matching size are left alone (the translation then stubs)."""
    env = ptr_env(s, skel, ctx)
    # '&P->field_0xN' (a member Ghidra's struct has no name for, at PS2 offset N of P's class): the address
    # '(int)P + N', which the resolver below maps to the real member (or leaves, and the function stays a stub)
    s = re.sub(r"&\s*(\w+)->field\d*_0x([0-9a-f]+)\b(?!\s*[\[.])",
               lambda m: f"((int){m.group(1)} + 0x{m.group(2)})" if m.group(1) in env else m.group(0), s)
    # 'P->fieldN_0xOFF': Ghidra's name for the unnamed (anonymous union / struct) member at PS2 offset OFF
    def anon(m):
        cls = env.get(m.group(1))
        a = M.layout.get(cls, {}).get("anon", {}).get(int(m.group(2), 16)) if cls else None
        return f"{m.group(1)}->{a}" if a else m.group(0)
    s = re.sub(r"(?<![\w.>])(\w+)->field\d+_0x([0-9a-f]+)\b", anon, s)
    out, pos = [], 0
    for rx, deref in ((RE_PSDEREF, True), (RE_PSADDR, False)):
        out, pos = [], 0
        for m in rx.finditer(s):
            if m.start() < pos:
                continue
            # position of the '(' that opens '((int)BASE + OFF)'
            q = re.search(r"\(\s*\(int\)$", m.group(0))
            ps = m.start() + q.start()
            pe = match_paren(s, ps)
            if pe < 0:
                continue
            inner = s[ps + 1:pe]
            mm = re.fullmatch(r"\s*\(int\)\s*(.+?)\s*\+\s*(0x[0-9a-f]+|\d+)\s*", inner, re.S)
            if not mm:
                continue
            ch = chain_offset(mm.group(1), env)
            if not ch:
                continue
            root, cls, off0, path0 = ch
            off = off0 + int(mm.group(2), 0)
            tname = re.sub(r"\b(struct|class|const)\b", "", m.group(1)).strip()
            if deref:
                # the cast type is 'tname' + group(2) stars; the value read is that type minus one star
                vst = m.group(2)[1:]
                sc = M.ps2_scalar(tname + vst) if (vst or tname not in M.layout) else None
                if not sc and not vst and tname in WORD4 and re.match(r"\s*=\s*(?:0|0x0)\s*;", s[pe + 1:]):
                    sc = (4, "num")                  # a 4-byte store of the constant 0
                if not sc:
                    continue
                r = M.resolve(cls, off, sc[0])
            else:
                r = M.resolve(cls, off, None)
            if not r:
                continue
            path, leaf = r
            lsc = M.ps2_scalar(leaf)
            lval = f"{root}->{path}"
            if deref:
                if lsc and lsc[1] == "ptr" and sc[1] == "ptr":  # a pointer member read as a pointer type
                    new = f"(*({tname} {m.group(2)})&{lval})"
                elif lsc and lsc[1] == "ptr" and not vst and tname in WORD4:
                    new = lval                                   # '*(word *)&ptrmember = 0': the null pointer
                elif lsc and lsc[1] != "ptr" and (re.sub(r"\s+", "", leaf) == re.sub(r"\s+", "", tname)):
                    new = lval
                elif lsc and lsc[1] != "ptr":
                    new = f"(*({tname} *)&{lval})"
                else:
                    continue
            else:
                new = f"(({tname} {m.group(2)})&{lval})"
            out.append(s[pos:m.start()]); out.append(new); pos = pe + 1
        out.append(s[pos:])
        s = "".join(out)
    return s


INT_SCALARS = {"int", "unsigned int", "uint", "short", "unsigned short", "ushort", "char", "unsigned char", "uchar",
               "bool", "long", "unsigned long", "uint8_t", "int8_t", "uint16_t", "int16_t", "uint32_t", "int32_t",
               "size_t", "uint8", "int8", "uint16", "int16", "uint32", "int32", "wchar_t", "byte", "word", "dword"}


def intlike(t):
    """A parameter type passed in one integer register: scalar ints, enums, pointers, references."""
    t = re.sub(r"\b(struct|class|enum|const|union)\b", "", t).strip()
    if t.endswith("*") or t.endswith("&"):
        return True
    t = re.sub(r"\s+", " ", t)
    return t in INT_SCALARS or M.typedef.get(t) in INT_SCALARS or (t in M.types and t not in M.layout)


def rw_in_regs(s, full_skel, ctx, is_ctor_dtor):
    """in_aN / in_tN (EE ABI integer argument registers a0-a3 = slots 0-3, t0-t3 = slots 4-7): Ghidra shows the entry
    value of the register when it missed that parameter. Slot k is the k-th parameter of the skeleton (counting 'this',
    and a hidden struct-return pointer, as slots). Only when every parameter up to it travels in one integer register."""
    if is_ctor_dtor:
        return s
    ms = ctx.cmethods.get(ctx.method) if ctx.cls and ctx.method else None
    base = 1 if (ctx.cls and ms is not True) else 0
    rt = re.sub(r"\b(struct|class|const)\b", "", ctx.ret or "void").strip()
    if rt in M.layout:                                   # a struct returned in memory: hidden pointer in a0
        base += 1
    def sub(m):
        slot = int(m.group(2)) + (4 if m.group(1) == "t" else 0)
        k = slot - base
        if k < 0 or k >= len(full_skel) or not all(intlike(t) and n for t, n in full_skel[:k + 1]):
            return m.group(0)
        t, n = full_skel[k]
        return f"(&{n})" if t.rstrip().endswith("&") else n
    return re.sub(r"\bin_([at])(\d)(?:_lo)?\b", sub, s)


def translate_body(gtext, skel_params, ctx):
    """-> (body, None) or (None, reason)."""
    p = parse_ghidra(gtext)
    if not p:
        return None, "no Ghidra body"
    sig, body = p
    gparams = sig_params(sig)
    renames, prologue = {}, []
    if gparams and gparams[0][1] == "__return_storage_ptr__":
        # a struct returned through a hidden pointer: write into a local, return it
        gparams = gparams[1:]
        prologue.append(f"\t{ctx.ret} __ret;\n\t{ctx.ret} *__return_storage_ptr__ = &__ret;")
        body = re.sub(r"\breturn __return_storage_ptr__;", "return __ret;", body)
    if gparams and gparams[0][1] == "this" and ctx.cls:
        gparams = gparams[1:]
    is_ctor = bool(ctx.method and ctx.cls and ctx.method == ctx.cls)
    is_dtor = bool(ctx.method and ctx.method.startswith("~"))
    if is_ctor or is_dtor:
        gparams = [(t, n) for t, n in gparams if n != "__in_chrg"]
        body, why = ctor_dtor_body(body, is_dtor)
        if why:
            return None, why
    full_skel = list(skel_params)
    if len(gparams) != len(skel_params):
        # parameters unnamed in the original source are unused: Ghidra often doesn't see them
        used = [p for p in skel_params if not re.fullmatch(r"unused\d+", p[1])]
        if len(gparams) == len(used):
            skel_params = used
        elif len(gparams) < len(skel_params) and all(re.fullmatch(r"unused\d+", p[1])
                                                      for p in skel_params[len(gparams):]):
            skel_params = skel_params[:len(gparams)]
        elif len(gparams) > len(skel_params) and all(
                not re.search(r"\b" + re.escape(n) + r"\b", body) for _, n in gparams[len(skel_params):]):
            gparams = gparams[:len(skel_params)]         # trailing parameters Ghidra declares but nothing reads
        else:
            return None, f"parameter count differs (Ghidra {len(gparams)}, skeleton {len(skel_params)})"
    for (gt, gn), (st, sn) in zip(gparams, skel_params):
        if not sn:
            return None, "unnamed skeleton parameter"
        if "&" in st and gt.endswith("*"):
            # Ghidra shows a C++ reference as a pointer: keep Ghidra's pointer view in a local.
            renames[gn] = gn + "__p" if gn == sn else gn
            prologue.append(f"\tauto *{renames[gn]} = &{sn};")
        elif gn != sn:
            renames[gn] = sn
    body = re.sub(r"([\w>)\]]|operator(?:==|!=|=))\n\s+\(", r"\1(", body)          # 'Cls::F\n      (args' -> 'Cls::F(args'
    if not (is_ctor or is_dtor):
        # an inlined constructor (after 'new'): the vtable store becomes a placement new of that class,
        # default-initialised (no '()': fields are not zeroed; the stores that follow fill them)
        def vt(m):
            cls = M.orig2port.get(m.group(3), flat(m.group(3)))
            return f"{m.group(1)}new ((void *)({m.group(2)})) {cls};" if cls in M.types else m.group(0)
        body = re.sub(r"^(\s*)(.+?)->__vtable = \(\w+ \*\)\s*:*([\w:]+?)_virtual_table;", vt, body, flags=re.M)
    if re.search(r"^  [\w:<>, ]+ \*this;$", body, re.M):          # inlined method: a local called 'this'
        body = re.sub(r"\bthis\b", "this_", body)
    body = rw_stack_slots(body)
    body = rw_inline_new(body, ctx)
    body = retype_locals(body, ctx)
    body = rw_split_vcalls(body)
    body = rw_dat_strings(body)
    body = rw_dat_floats(body)
    body = RE_SLABEL.sub(lambda m: string_at(int(m.group(1), 16)) or m.group(0), body)
    s = rw_vcalls(body)
    s = re.sub(r"&\s*(\w+|\(\w+\))->__vtable\b", r"\1", s)     # '(IBase *)&p->__vtable' -> '(IBase *)p'
    s = rw_untyped_vcalls(s, decl_types(body, gparams, ctx))
    s = rw_templates(s)
    s = rw_qualified(s, ctx)
    s = rw_own_calls(s, ctx)
    locs = set(re.findall(r"^  [^\n;=()]*?\b(\w+)(?:\[\w*\])?;$", body, re.M)) | {n for _, n in gparams} | \
        {n for _, n in skel_params}
    s = rw_tokens(s, renames, locs, ctx)
    s = rw_floats(s)
    s = rw_pieces(s)
    s = rw_str_args(s)
    s = re.sub(r"\((?:int|uint|undefined4|void) \*\)\s*0x0\b(?!\.)", "0", s)    # a null pointer constant, whatever its pointee
    s = re.sub(r"\((\w+)\)\s*0x0\b", lambda m: m.group(1) + "()" if M.is_empty(m.group(1)) else m.group(0), s)
    s = rw_ps2_offsets(s, full_skel, ctx)
    s = rw_in_regs(s, full_skel, ctx, is_ctor or is_dtor)
    s = rw_vec_index(s)
    s = drop_unused_locals(s)
    s = rename_temps(s, ctx, renames.values(), [n for _, n in skel_params])
    s = re.sub(r"\n(\s*\n){2,}", "\n\n", s)
    DRAFTS[ctx.addr] = s
    plain = strip_strings(s)
    for rx, why in UNTRANSLATABLE:
        if rx.search(plain):
            return None, why
    if re.search(r"\w::\w", strip_strings(s).replace("::~", "::")):
        left = re.search(r"[\w:~]+::[\w~]+", strip_strings(s)).group(0)
        if not re.fullmatch(r"\w+::~?\w+", left) or left.split("::")[0] not in M.types:
            return None, f"unresolved qualified name {left}"
    loc = [l for l in (ctx.skel_body or "").split("\n") if l.startswith("\t//")]
    return "\n".join(loc + prologue + [s.rstrip()]), None


# --------------------------------------------------------------------------------- skeletons
RE_MARK = re.compile(r"^// 0x([0-9a-f]+) (.*)$", re.M)


def parse_skeleton(text):
    """-> (preamble, [dict(addr, name, marker, sig, body, rest)])."""
    parts = RE_MARK.split(text)
    pre, funcs = parts[0], []
    for i in range(1, len(parts) - 2, 3):
        addr, name, chunk = int(parts[i], 16), parts[i + 1], parts[i + 2]
        m = re.match(r"\n(.*?\{)\n(?:(.*?)\n)?\}\n(.*)$", chunk, re.S)
        if not m:
            funcs.append(dict(addr=addr, name=name, raw=chunk))
            continue
        funcs.append(dict(addr=addr, name=name, sig=m.group(1), body=m.group(2) or "", rest=m.group(3)))
    return pre, funcs


def skel_params(sig):
    j = sig.rfind(")")
    d, i = 0, j
    while i >= 0:
        if sig[i] == ")":
            d += 1
        elif sig[i] == "(":
            d -= 1
            if d == 0:
                break
        i -= 1
    inner = sig[i + 1:j].strip()
    if not inner or inner == "void":
        return [], i, j
    out = []
    for p in split_args(inner):
        m = re.match(r"(.*?)(\w+)\s*(\[[^\]]*\])?\s*$", p)
        out.append((m.group(1).strip(), m.group(2)) if m else (p, ""))
    return out, i, j


def sig_class_method(sig):
    m = re.search(r"\b(\w+)::(~?\w+|operator\s*(?:\(\)|[^\s(\w]+))\s*\(", sig)
    return (m.group(1), m.group(2)) if m else (None, None)


def emit(pre, funcs, results):
    """Whole file text, and each function's (first, last) line, 1-based."""
    buf, lines_of = [pre.rstrip("\n") + "\n\n"], {}
    nl = buf[0].count("\n")
    for f in funcs:
        chunk = f"// 0x{f['addr']:x} {f['name']}\n"
        if "raw" in f:
            chunk += f["raw"].lstrip("\n")
            buf.append(chunk); nl += chunk.count("\n")
            continue
        body, why = results[f["addr"]]
        if body is None:
            why_c = why.replace("\\", "/").replace('"', "'")
            loc = "".join(l + "\n" for l in f["body"].split("\n") if l.startswith("\t//"))
            body = loc + f'\tAUTOPORT_FAIL("{why_c}");'
            if DEBUG and f["addr"] in DRAFTS:
                body += "\n#if 0\n" + DRAFTS[f["addr"]] + "\n#endif"
            if f["addr"] in M.ps2_only:
                body = f'\tPS2_STUB("{M.ps2_only[f["addr"]]}");\n' + body
        start = nl + 2                                   # line of the signature
        chunk += f"{f['sig']}\n{body}\n}}\n"
        lines_of[f["addr"]] = (start, nl + chunk.count("\n"))
        chunk += f["rest"]
        buf.append(chunk); nl += chunk.count("\n")
    return "".join(buf), lines_of


def fix_preamble(pre):
    lines = pre.split("\n")
    lines[0] = STATUS
    pre = "\n".join(lines)
    if '#include "autoport.h"' not in pre:
        pre = pre.replace('#include "dpl.h"', '#include "dpl.h"\n#include "autoport.h"\n#include "ps2_stub.h"', 1)
    if '#include "autoport_extra.h"' not in pre:
        pre = pre.replace('#include "autoport.h"', '#include "autoport.h"\n#include "autoport_extra.h"', 1)
    return pre


def compile_errors(text, path):
    import agent
    with tempfile.NamedTemporaryFile("w", suffix=".cpp", dir=os.path.dirname(path), delete=False) as t:
        t.write(text)
    try:
        cmd = ["clang++", "-std=gnu++17", "-fsyntax-only", "-ferror-limit=0", "-x", "c++",
               "-Werror=return-type", "-Werror=uninitialized", "-Werror=sometimes-uninitialized",
               "-include-pch", agent.pch(), "-I", INC, "-I", EXTRA_INC, t.name]
        p = subprocess.run(cmd, capture_output=True, text=True)
    finally:
        os.unlink(t.name)
    errs = []
    ms = list(re.finditer(r"^[^:\n]*:(\d+):(\d+): (?:fatal )?error: (.*)$", p.stderr, re.M))
    for i, m in enumerate(ms):
        msg = m.group(3)
        if re.match(r"no matching (?:member )?function for call to", msg):
            # the one candidate's 'no known conversion from A to B for Nth argument' note, for fix_line
            seg = p.stderr[m.end():ms[i + 1].start() if i + 1 < len(ms) else len(p.stderr)]
            notes = set(re.findall(r"note: candidate (?:function|constructor)[^\n]*?not viable: no known conversion from '(.+?)'"
                                   r"(?: \(aka '.*?'\))? to '(.+?)'(?: \(aka '.*?'\))? for (\d+)(?:st|nd|rd|th) argument", seg))
            others = len(re.findall(r"note: candidate[^\n]*not viable: requires (?:at least |single |)\d*\s*(?:arguments?|argument)", seg))
            if len(notes) == 1 and len(re.findall(r"note: candidate", seg)) == 1 + others:
                a, b, n = next(iter(notes))
                msg += f" @@{n}@@{a}@@{b}"
        errs.append((int(m.group(1)), int(m.group(2)), msg))
    return p.returncode, errs, p.stderr


def tidy_body(body, ctx, params):
    """tools/tidy.py passes, fed from the model."""
    ptr = {}
    for t, n in params:
        t = re.sub(r"^(?:const )?struct ", "", t.strip())
        if re.fullmatch(r"\w+ \*", t):
            ptr[n] = t
    for m in re.finditer(r"^  (\w+) \*(\w+);$", body, re.M):
        ptr.setdefault(m.group(2), m.group(1) + " *")
    nodes = {n for n, t in ptr.items() if t == "fixed_list_node_pointers *"}
    cm = ctx.cmethods or {}
    taken = lambda n: n in M.globals or n in M.funcs or n in M.types or n in M.typedef or n in cm
    nonvirtual = lambda c, meth: c in M.types and meth in M.all_methods(c) and not M.is_virtual(c, meth)
    return tidy.tidy(body, ctx.cls, ptr, nonvirtual, taken, M.fixed_node_map(), nodes)


def translate_file(rel, write=True, outdir=None):
    path = os.path.join(ROOT, "src", rel)
    text = open(path, errors="replace").read()
    if not text.startswith("// STATUS: NOT STARTED") and not text.startswith(STATUS):
        return rel, [], "skipped (hand-ported)"
    # the pristine skeleton is saved on first use, so autoport can be re-run with better rules
    skel = os.path.join(WORK, "skel", rel)
    if text.startswith("// STATUS: NOT STARTED"):
        if not os.path.exists(skel) or open(skel, errors="replace").read() != text:
            os.makedirs(os.path.dirname(skel), exist_ok=True)
            open(skel, "w").write(text)
    elif os.path.exists(skel):
        text = open(skel, errors="replace").read()
    else:
        return rel, [], "skipped (autoported, no saved skeleton)"
    pre, funcs = parse_skeleton(text)
    pre = fix_preamble(pre)
    results, gdump, untidy = {}, [], {}
    for f in funcs:
        if "raw" in f:
            continue
        a = f["addr"]
        cls, meth = sig_class_method(f["sig"])
        ctx = Ctx(cls, meth)
        ctx.addr = a
        ctx.qname = f["name"]
        ctx.skel_body = f["body"]
        ctx.ret = re.sub(r"\s*\b(?:\w+::)?~?\w+\s*\(.*$", "", f["sig"], flags=re.S).strip() or "void"
        if a in M.ps2_only:
            results[a] = (None, "PS2-only")
            continue
        if a in M.vu0_micro:
            results[a] = (None, f"VU0 microprogram {M.vu0_micro[a]}")
            continue
        g = M.ghidra.get(a)
        if not g:
            results[a] = (None, "Ghidra failed in round 8 and round 7")
            continue
        gdump.append(f"@function {a:x} (round {g[1]})\n{g[0]}")
        if M.vf0w.get(a) == "other":
            results[a] = (None, "VU0 reads vf0.w (1.0 on hardware, 0 in Ghidra)")
            continue
        params, _, _ = skel_params(f["sig"])
        try:
            results[a] = translate_body(g[0], params, ctx)
        except Exception as e:                       # a rule crashed on odd input: stub, keep going
            results[a] = (None, f"autoport error {type(e).__name__}")
        if a in M.cvtw and results[a][0] is not None:
            results[a] = (fix_cvt(results[a][0], M.cvtw[a]), None)
        if M.vf0w.get(a) == "div" and results[a][0] is not None:
            # vdiv/vrsqrt Q, vf0w, x: Ghidra prints 0.0 / x for 1.0 / x
            results[a] = (re.sub(r"(?<![\w.])0\.0f / ", "1.0f / ", results[a][0]), None)
        if results[a][0] is not None:
            t = tidy_body(results[a][0], ctx, params)
            if t != results[a][0]:
                untidy[a] = results[a][0]
                results[a] = (t, None)
    # compile loop: stub every function clang complains about, until the file compiles
    out, rc, stderr = None, 1, ""
    nfix = {}
    for _ in range(40):
        out, lines_of = emit(pre, funcs, results)
        rc, errs, stderr = compile_errors(out, path)
        if rc == 0:
            break
        hit = False
        fixed = set()
        for ln, col, msg in errs:
            for a, (s, e) in lines_of.items():
                if s <= ln <= e and a in untidy and a not in fixed:
                    results[a] = (untidy.pop(a), None)      # a readability pass broke it: plain body
                    fixed.add(a)
                    hit = True
                    continue
                if s <= ln <= e and results[a][0] is not None and a not in fixed:
                    bl = results[a][0].split("\n")
                    k = ln - s - 1
                    nl = fix_line(bl[k], col, msg) if 0 <= k < len(bl) and nfix.get(a, 0) < 40 else None
                    if nl is not None and nl != bl[k]:
                        bl[k] = nl
                        results[a] = ("\n".join(bl), None)
                        nfix[a] = nfix.get(a, 0) + 1
                        fixed.add(a)       # one fix per function per round: columns shift
                        hit = True
                        break
                if s <= ln <= e and results[a][0] is not None and a not in fixed:
                    DRAFTS[a] = results[a][0]
                    if DEBUG:
                        ERRLINES.append(f"{a:x}\t{msg}\t{out.split(chr(10))[ln - 1].strip()[:200]}")
                    results[a] = (None, "compile: " + msg.split(" @@")[0][:150])
                    hit = True
        if not hit:
            break
    if outdir:
        op = os.path.join(outdir, rel)
        os.makedirs(os.path.dirname(op), exist_ok=True)
        open(op, "w").write(out)
    if write:
        open(path, "w").write(out)
        gp = os.path.join(WORK, "ghidra", rel + ".c")
        os.makedirs(os.path.dirname(gp), exist_ok=True)
        open(gp, "w").write("\n".join(gdump))
    if DEBUG:
        with open(os.path.join(outdir or WORK, "errlines.tsv"), "a") as fh:
            fh.write("".join(l + "\n" for l in ERRLINES))
        ERRLINES.clear()
    rep = [(f"{a:x}", "ok" if b is not None else "stub", w or "") for a, (b, w) in sorted(results.items())]
    return rel, rep, "compiles" if rc == 0 else "DOES NOT COMPILE: " + stderr[-300:].replace("\n", " | ")


TRIALS = 40


def _difftest_run(rel, timeout, func=None, native_timeout=60):
    crate = os.path.join(TOOLS, "difftest-rs")          # Rust tester (built on first use)
    subprocess.run(["cargo", "build", "--release", "--offline", "-q", "--manifest-path",
                    os.path.join(crate, "Cargo.toml")], check=True)
    cmd = [os.path.join(crate, "target/release/difftest"), rel, "--trials", str(TRIALS)] + \
        (["--func", func] if func else [])
    env = dict(os.environ, DPL_NATIVE_TIMEOUT=str(native_timeout))
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout, cwd=ROOT, env=env)
        return p.stdout + p.stderr, ""
    except subprocess.TimeoutExpired as e:
        out = e.stdout.decode(errors="replace") if isinstance(e.stdout, bytes) else (e.stdout or "")
        return out, "timeout"


RE_VERDICT = re.compile(r"^(PASS|FAIL|UNTESTED|PS2-ONLY|SAME|STUB)\s+0x([0-9a-f]+)\s+(\S+)\s*(.*)\n?((?:[ ]{9}.*\n?)?)", re.M)


def _verdicts(out):
    return [(m.group(2), m.group(1), (m.group(4).strip() + " " + m.group(5).strip()).strip()[:200])
            for m in RE_VERDICT.finditer(out)]


def _test_key(rel):
    """Verdicts depend only on the file, the headers, the test tools and the trial count."""
    import hashlib
    h = hashlib.sha1(f"trials={TRIALS}".encode())
    for p in [os.path.join(ROOT, "src", rel)] + sorted(os.path.join(TOOLS, "difftest-rs/src", f) for f in os.listdir(os.path.join(TOOLS, "difftest-rs/src"))) + [os.path.join(ROOT, "port/test/rt.cpp")] + \
            [os.path.join(INC, f) for f in sorted(os.listdir(INC)) if f.endswith(".h")]:
        h.update(open(p, "rb").read())
    return h.hexdigest()


def difftest_file(rel, timeout):
    """Cached run_difftest: an unchanged file (and test setup) is never tested twice."""
    import json
    key = _test_key(rel)
    cp = os.path.join(WORK, "testcache", key[:2], key + ".json")
    if os.path.exists(cp):
        r = json.load(open(cp))
        return rel, [tuple(x) for x in r["res"]], 0.0, (r["note"] + " (cached)").strip()
    out = run_difftest(rel, timeout)
    if out[3] != "timeout":
        os.makedirs(os.path.dirname(cp), exist_ok=True)
        json.dump({"res": out[1], "note": out[3]}, open(cp, "w"))
    return out


def run_difftest(rel, timeout):
    """Run the behaviour test on one file. -> (file, [(addr, verdict, detail)], seconds, note).
    All functions run in one native binary; when it hangs (a port that never returns), the functions
    left without output are re-run one at a time, so one bad function can't sink the whole file."""
    import time
    t0 = time.time()
    out, note = _difftest_run(rel, timeout)
    res = _verdicts(out)
    redo = [a for a, v, d in res if v == "FAIL" and "missing output" in d]
    if redo:
        note = f"native run hung; {len(redo)} function(s) re-run alone"
        got = dict((a, (v, d)) for a, v, d in res)
        for a in redo:
            o1, n1 = _difftest_run(rel, 300, func="0x" + a, native_timeout=20)
            r1 = [x for x in _verdicts(o1) if x[0] == a]
            got[a] = (r1[0][1], r1[0][2]) if r1 else ("FAIL", "hangs (no output in 20 s)" if not n1 else n1)
        res = [(a, v, d) for a, (v, d) in got.items()]
    if not res and not note:
        tail = [l for l in out.strip().split("\n") if l.strip()][-1:] or [""]
        note = "no result: " + tail[0][:200]
    return rel, res, round(time.time() - t0, 1), note


def run_tests(files, jobs, timeout):
    import time
    out = os.path.join(WORK, "difftest.tsv")
    done = {}
    if os.path.exists(out):
        for r in rows(out, "\t"):
            done.setdefault(r["file"], []).append(r)
    todo = [f for f in files if f not in done]
    print(f"{len(todo)} files to test ({len(done)} already in {os.path.relpath(out, ROOT)}), {jobs} workers",
          flush=True)
    new = not os.path.exists(out)
    with open(out, "a", newline="") as fh, multiprocessing.get_context("fork").Pool(jobs) as pool:
        w = csv.writer(fh, delimiter="\t")
        if new:
            w.writerow(["file", "addr", "verdict", "detail", "seconds", "note"])
        t0 = time.time()
        for i, (rel, res, sec, note) in enumerate(pool.imap_unordered(
                _difftest_star, [(f, timeout) for f in todo]), 1):
            if not res:
                w.writerow([rel, "", "", "", sec, note])
            for a, v, d in res:
                w.writerow([rel, a, v, d, sec, note])
            fh.flush()
            print(f"[{i}/{len(todo)} {time.time() - t0:.0f}s] {rel}: "
                  f"{sum(v == 'PASS' for _, v, _ in res)} pass / {len(res)} {note}", flush=True)


def _difftest_star(a):
    return difftest_file(*a)


def game_files():
    seen, out = set(), []
    for r in rows(os.path.join(R8, "triage_files.csv")):
        f = os.path.normpath(r["file"])
        if r["bucket"] in GAME_BUCKETS and f not in seen and os.path.exists(os.path.join(ROOT, "src", f)):
            seen.add(f); out.append((f, r["bucket"]))
    return out


def main():
    global M
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=["translate", "stats", "test"])
    ap.add_argument("--timeout", type=int, default=1200)
    ap.add_argument("--trials", type=int, default=40, help="test: random worlds per function (8 = quick)")
    ap.add_argument("--fresh", action="store_true", help="test: new difftest.tsv (cached verdicts still reused)")
    ap.add_argument("files", nargs="*")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--out", help="also write each translated file under this folder")
    ap.add_argument("-j", type=int, default=os.cpu_count())
    a = ap.parse_args()
    rep_path = os.path.join(WORK, "report.tsv")
    if a.cmd == "stats":
        return stats(rep_path)
    if a.cmd == "test":
        global TRIALS
        TRIALS = a.trials
        if a.fresh and os.path.exists(os.path.join(WORK, "difftest.tsv")):
            os.remove(os.path.join(WORK, "difftest.tsv"))
        files = [os.path.normpath(f) for f in a.files] or sorted(
            f for f, _ in game_files() if open(os.path.join(ROOT, "src", f)).readline().startswith(STATUS))
        return run_tests(files, a.j, a.timeout)
    M = Model()
    buckets = dict(game_files())
    files = list(buckets) if a.all else [os.path.normpath(f) for f in a.files]
    import agent
    agent.pch()
    os.makedirs(WORK, exist_ok=True)
    with multiprocessing.get_context("fork").Pool(a.j) as pool:
        res = pool.starmap(translate_file, [(f, not a.dry_run, a.out) for f in files], chunksize=1)
    old = {}
    if os.path.exists(rep_path):
        for r in rows(rep_path, "\t"):
            old[(r["file"], r["addr"])] = r
    for rel, rep, st in res:
        for k in [k for k in old if k[0] == rel]:
            del old[k]
        for addr, status, why in rep:
            old[(rel, addr)] = dict(file=rel, bucket=buckets.get(rel, ""), addr=addr, status=status,
                                    reason=why, file_state=st)
        if not rep:
            print(f"{rel}: {st}")
        elif not st.startswith("compiles"):
            print(f"{rel}: {st}")
    if not a.dry_run:
        with open(rep_path, "w", newline="") as f:
            w = csv.DictWriter(f, ["file", "bucket", "addr", "status", "reason", "file_state"], delimiter="\t")
            w.writeheader()
            for k in sorted(old):
                w.writerow(old[k])
    else:
        for rel, rep, st in res:
            for addr, status, why in rep:
                print(f"{rel}\t{addr}\t{status}\t{why}")
    stats(rep_path) if not a.dry_run else None


def stats(rep_path):
    import collections
    rs = rows(rep_path, "\t")
    by = collections.Counter((r["bucket"], r["status"]) for r in rs)
    print("bucket      ok    stub")
    for b in ["auto", "vecmath", "manual", "broken"]:
        print(f"{b:8} {by[(b, 'ok')]:6} {by[(b, 'stub')]:6}")
    print(f"total    {sum(v for (b, s), v in by.items() if s == 'ok'):6} {sum(v for (b, s), v in by.items() if s == 'stub'):6}")
    why = collections.Counter(re.sub(r"'[^']*'", "'X'", r["reason"])[:90] for r in rs if r["status"] == "stub")
    print("\ntop stub reasons:")
    for w, n in why.most_common(30):
        print(f"{n:6}  {w}")
    bad = {r["file"] for r in rs if not r["file_state"].startswith("compiles")}
    print(f"\nfiles not compiling: {len(bad)}")


if __name__ == "__main__":
    main()
