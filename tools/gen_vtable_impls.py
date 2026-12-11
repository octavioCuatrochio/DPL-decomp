#!/usr/bin/env python3
"""For every class X and vtable slot N, find a real function that implements
that slot, so FixVtables.java can type virtual calls through interfaces (which
have no vtable data of their own) with real parameter lists. STABS member
function records carry no parameters, so the signature has to come from an
implementation.

GCC 2 vtable symbols:
  _vt$<D>          primary vtable of D; also valid for D's chain of primary bases
                   (bases at offset 0), whose slots are a prefix of D's
  _vt$<D>$<B>      D's vtable for its secondary base B, laid out like B's
Each entry is 8 bytes: short delta, short index, function pointer.

Only simple class names (<len><name>) are decoded; template and qualified
names are skipped.

Usage: gen_vtable_impls.py ELF stabs_fixed.json OUT.tsv
Output: class <TAB> slot <TAB> hex address of an implementing function
"""
import json, re, struct, subprocess, sys
from collections import defaultdict

elf, stabs_json, out = sys.argv[1:4]
data = open(elf, "rb").read()


def loads():
    ph = subprocess.run(["readelf", "-lW", elf], capture_output=True, text=True).stdout
    return [(int(p[2], 16), int(p[1], 16), int(p[4], 16))
            for p in (l.split() for l in ph.splitlines()) if p and p[0] == "LOAD"]


SEGS = loads()


def read_u32(addr):
    for va, off, size in SEGS:
        if va <= addr < va + size:
            return struct.unpack_from("<I", data, off + addr - va)[0]
    return None


BUILTIN = {"i": "int", "c": "char", "s": "short", "l": "long", "x": "long long", "f": "float",
           "d": "double", "b": "bool", "v": "void", "w": "wchar_t", "r": "long double"}


class Demangle:
    """Minimal GCC 2 class-name demangler, output in STABS naming style:
    top-level name unqualified ('CAutoPtr<const CPropLocator,int>'), names
    inside template arguments qualified ('hamster::CAutoPtr<...>')."""

    def __init__(self, s):
        self.s, self.i = s, 0

    def num(self):
        m = re.match(r"\d+", self.s[self.i:])
        self.i += len(m.group(0))
        return int(m.group(0))

    def source_name(self):
        n = self.num()
        name = self.s[self.i:self.i + n]
        self.i += n
        return name

    def class_name(self, qualified):
        c = self.s[self.i]
        if c == "Q":
            self.i += 1
            if self.s[self.i] == "_":
                self.i += 1
                count = self.num()
                self.i += 1  # closing _
            else:
                count = int(self.s[self.i])
                self.i += 1
            parts = [self.class_name(True) for _ in range(count)]
            return "::".join(parts) if qualified else parts[-1]
        if c == "t":
            self.i += 1
            base = self.source_name()
            nargs = self.num()
            args = []
            for _ in range(nargs):
                if self.s[self.i] == "Z":
                    self.i += 1
                    args.append(self.type())
                else:  # value argument: type code, then value (m = minus)
                    self.type()
                    neg = self.s[self.i] == "m"
                    if neg:
                        self.i += 1
                    args.append(("-" if neg else "") + str(self.num()))
            return f"{base}<{','.join(args)}>"
        return self.source_name()

    def type(self):
        c = self.s[self.i]
        if c == "C":
            self.i += 1
            return "const " + self.type()
        if c == "U":
            self.i += 1
            return "unsigned " + self.type()
        if c == "P":
            self.i += 1
            return self.type() + " *"
        if c == "R":
            self.i += 1
            return self.type() + " &"
        if c in BUILTIN:
            self.i += 1
            return BUILTIN[c]
        return self.class_name(True)


def parse_names(s):
    """'14AIVehicleClass$22IPostCollisionCallBack' -> ['AIVehicleClass', ...];
    handles Q (qualified) and t (template) names; None if it can't parse."""
    out = []
    try:
        d = Demangle(s)
        while d.i < len(s):
            out.append(d.class_name(False))
            if d.i < len(s):
                if s[d.i] != "$":
                    return None
                d.i += 1
    except (AttributeError, IndexError, ValueError):
        return None
    return out


# Vtable symbols (name -> address, size); function names by address.
tables = []
names_at = defaultdict(set)
for line in subprocess.run(["readelf", "-sW", elf], capture_output=True, text=True).stdout.splitlines():
    p = line.split()
    if len(p) >= 8 and re.fullmatch(r"[0-9a-f]{8}", p[1]):
        names_at[int(p[1], 16)].add(p[7])
    if len(p) >= 8 and p[7].startswith("_vt$") and re.fullmatch(r"[0-9a-f]{8}", p[1]):
        names = parse_names(p[7][4:])
        if names:
            tables.append((names, int(p[1], 16), int(p[2])))

# Primary base (base class at offset 0) for every class, from fixed STABS.
j = json.load(open(stabs_json))
# Names STABS uses for more than one distinct class (e.g. nested `Class`) are
# ambiguous: never attach anything to them.
name_count = defaultdict(int)
for t in j["deduplicated_types"]:
    if t.get("descriptor") == "struct" and t.get("name"):
        name_count[t["name"]] += 1
ambiguous = {n for n, c in name_count.items() if c > 1}
primary = {}
for t in j["deduplicated_types"]:
    for b in t.get("base_classes", []) or []:
        off = next((b[k] for k in ("absolute_offset_bytes", "relative_offset_bytes", "offset_bytes")
                    if b.get(k) is not None), None)
        bname = b.get("type_name") or (b.get("value_type") or {}).get("type_name")
        if off == 0 and bname and t.get("name"):
            primary.setdefault(t["name"], bname)

# Method name of each (class, slot), from STABS member functions (vtable_index
# is the slot number), so a candidate can be checked against it.
method = {}
for t in j["deduplicated_types"]:
    for mf in t.get("member_functions", []) or []:
        vi = mf.get("vtable_index", -1)
        if t.get("name") and vi is not None and vi >= 0:
            method.setdefault((t["name"], vi), mf.get("name"))


def implements(addr, name):
    """Symbol at addr is <name>__... (or a destructor _$_... for ~X)."""
    for n in names_at.get(addr, ()):
        if name and n.startswith(name + "__"):
            return True
        if name and name.startswith("~") and n.startswith("_$_"):
            return True
    return False


candidates = defaultdict(list)  # (class, slot) -> [address]
impl = {}  # (class, slot) -> address
for names, addr, size in tables:
    layout = names[-1]  # secondary table: laid out like the last base
    chain, c = [], layout
    while c and c not in chain:
        chain.append(c)
        c = primary.get(c)
    for slot in range(1, size // 8):
        target = read_u32(addr + slot * 8 + 4)
        if not target:
            continue
        for cls in chain:
            candidates[(cls, slot)].append(target)
for key, addrs in candidates.items():
    if key[0] in ambiguous:
        continue
    name = method.get(key)
    good = [a for a in addrs if implements(a, name)]
    if good:
        impl[key] = good[0]

with open(out, "w") as f:
    for (cls, slot), a in sorted(impl.items()):
        f.write(f"{cls}\t{slot}\t{a:x}\n")
classes = {c for c, _ in impl}
print(f"{len(tables)} vtables decoded, {len(impl)} (class, slot) implementations for {len(classes)} classes -> {out}")

# ---------------------------------------------------------------------------
# Also write <out>.bases.tsv: every (transitive) base class with its absolute
# offset inside the derived class, so FixVtables.java can type the secondary
# vtable pointers of multiple-inheritance classes as the right base's vtable.
direct = defaultdict(list)
for t in j["deduplicated_types"]:
    if not t.get("name"):
        continue
    for b in t.get("base_classes", []) or []:
        off = next((b[k] for k in ("absolute_offset_bytes", "relative_offset_bytes", "offset_bytes")
                    if b.get(k) is not None), None)
        bname = b.get("type_name")
        if bname is not None and off is not None and (bname, off) not in direct[t["name"]]:
            direct[t["name"]].append((bname, off))


def all_bases(cls, base_off=0, seen=None):
    seen = set() if seen is None else seen
    for b, off in direct.get(cls, []):
        key = (b, base_off + off)
        if key in seen:
            continue
        seen.add(key)
        yield key
        yield from all_bases(b, base_off + off, seen)


bases_out = out.rsplit(".", 1)[0] + ".bases.tsv"
n = 0
with open(bases_out, "w") as f:
    for cls in sorted(direct):
        for b, off in all_bases(cls):
            f.write(f"{cls}\t{b}\t{off}\n")
            n += 1
print(f"{n} (class, base, offset) rows -> {bases_out}")
