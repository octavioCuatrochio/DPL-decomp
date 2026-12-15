#!/usr/bin/env python3
"""Tables for the behaviour tester (tools/difftest-rs), generated from the same data as dpl.h.

  port/test/gen/layout.json   PS2 layout of every type, globals, functions (for the emulator side)
  port/test/gen/tables.cpp    native layout of the same types (offsetof/sizeof), type ids, globals
  port/test/gen/mocks.cpp     a weak mock for every function in dpl.h (replays the emulator's results)

Type references ("tref") are small dicts:
  {"k":"i","s":4,"u":1}  integer (PS2 size, unsigned)     {"k":"b"} bool      {"k":"f","s":4} float/double
  {"k":"e","t":key}       enum                             {"k":"q"} 128-bit integer
  {"k":"p","to":tref}     pointer   {"k":"r","to":tref} reference
  {"k":"s","t":key}       struct/union by value            {"k":"a","n":N,"of":tref} array
  {"k":"o","s":N}         opaque bytes                     {"k":"v"} void   {"k":"fn"} function
"""
import collections, json, os, re, struct, subprocess, sys

sys.path.insert(0, os.environ.get("DPL_TOOLS") or os.path.dirname(os.path.abspath(__file__)))
import gen_port_headers as G  # noqa: E402
import physics_layouts as PL  # noqa: E402


def g_keys(g):
    return set(g.by_name)

ROOT = G.ROOT
if os.environ.get("DPL_OUT_H"):          # a development run: leave port/include/dpl.h alone
    G.OUT_H = os.environ["DPL_OUT_H"]
OUT = os.environ.get("DPL_TEST_GEN") or os.path.join(ROOT, "port/test/gen")
ELF = os.path.expanduser("~/Desktop/DPL/Driver - Parallel Lines (Feb 6, 2006 20/"
                         "Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)/SLES_535.56")

SYS_SCALARS = {"size_t": ("i", 4, 1), "ssize_t": ("i", 4, 0), "ptrdiff_t": ("i", 4, 0), "wchar_t": ("i", 4, 0),
               "int8_t": ("i", 1, 0), "uint8_t": ("i", 1, 1), "int16_t": ("i", 2, 0), "uint16_t": ("i", 2, 1),
               "int32_t": ("i", 4, 0), "uint32_t": ("i", 4, 1), "int64_t": ("i", 8, 0), "uint64_t": ("i", 8, 1),
               "intptr_t": ("i", 4, 0), "uintptr_t": ("i", 4, 1), "time_t": ("i", 4, 0), "clock_t": ("i", 4, 0),
               "off_t": ("i", 4, 0)}


# ---- GCC 2 class-name demangler (from gen_vtable_impls.py) ----------------------------------
class Demangle:
    BUILTIN = {"i": "int", "c": "char", "s": "short", "l": "long", "x": "long long", "f": "float",
               "d": "double", "b": "bool", "v": "void", "w": "wchar_t", "r": "long double"}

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
                self.i += 1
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
                else:
                    self.type()
                    neg = self.s[self.i] == "m"
                    if neg:
                        self.i += 1
                    args.append(("-" if neg else "") + str(self.num()))
            return f"{base}<{','.join(args)}>"
        return self.source_name()

    def type(self):
        c = self.s[self.i]
        if c in "CUPR":
            self.i += 1
            t = self.type()
            return {"C": "const " + t, "U": "unsigned " + t, "P": t + " *", "R": t + " &"}[c]
        if c in self.BUILTIN:
            self.i += 1
            return self.BUILTIN[c]
        return self.class_name(True)


def parse_names(s, qualified):
    out = []
    try:
        d = Demangle(s)
        while d.i < len(s):
            out.append(d.class_name(qualified))
            if d.i < len(s):
                if s[d.i] != "$":
                    return None
                d.i += 1
    except (AttributeError, IndexError, ValueError):
        return None
    return out


class Tables:
    def __init__(self):
        self.g = G.Gen()
        self.g.run()                     # builds methods/finfo exactly like dpl.h
        self.types = {}                  # key -> layout dict
        self.native = []                 # (key, cname, fields-for-native) in id order
        # opaque types dpl.h gives a layout (gen_port_headers: Ghidra's + physics_layouts): short name -> key
        self.opaque_keys = {n: n if n not in g_keys(self.g) else f"opaque:{n}" for n in self.g.opaque_laid}
        self.cname_key = {c: k for k, c in self.g.cname.items()}

    # ---- opaque layouts (declaration strings, not STABS nodes) --------------------------------------
    SCALAR_TR = {"int": ("i", 4, 0), "unsigned int": ("i", 4, 1), "short": ("i", 2, 0), "unsigned short": ("i", 2, 1),
                 "char": ("i", 1, 0), "unsigned char": ("i", 1, 1), "signed char": ("i", 1, 0),
                 "long long": ("i", 8, 0), "unsigned long long": ("i", 8, 1), "float": ("f", 4, 0),
                 "double": ("f", 8, 0)}

    def decl_tref(self, decl):
        """tref of a 'TYPE [*...]NAME[[N]...]' declaration (an opaque layout's field, a physics global)."""
        base, stars, name, dims = PL.decl_parts(decl)
        if base in self.SCALAR_TR or base in SYS_SCALARS:
            c, sz, u = self.SCALAR_TR.get(base) or SYS_SCALARS[base]
            tr = {"k": c, "s": sz, "u": u} if c == "i" else {"k": c, "s": sz}
        elif base == "bool":
            tr = {"k": "b"}
        elif base == "void":
            tr = {"k": "v"}
        else:
            t = base[len("struct "):] if base.startswith("struct ") else base
            if t in self.opaque_keys:
                tr = {"k": "s", "t": self.opaque_keys[t]}
            elif t in self.cname_key and self.cname_key[t] in self.g.struct_names:
                tr = {"k": "s", "t": self.cname_key[t]}
            elif t in self.cname_key:
                tr = self.tref({"descriptor": "type_name", "type_name": self.cname_key[t]})
            else:
                tr = {"k": "o", "s": 0}                            # a type with no layout (callback 'structs')
        for _ in range(stars):
            tr = {"k": "p", "to": tr}
        for n in reversed(dims):
            tr = {"k": "a", "n": n, "of": tr}
        return name, tr

    def build_opaque(self):
        for n in self.g.opaque_laid:
            psz, flds = G.OPAQUE_LAYOUTS[n]
            fields = []
            for off, d in flds:
                nm, tr = self.decl_tref(d)
                fields.append({"n": nm, "o": off, "t": tr})
            self.types[self.opaque_keys[n]] = {"c": G.flat(n), "size": psz, "union": False, "fields": fields, "vt": {}}

    # ---- type references -----------------------------------------------------------------------
    def tref(self, node, depth=0):
        g = self.g
        if depth > 20:
            return {"k": "o", "s": 0}
        k = node.get("descriptor")
        if k == "pointer":
            return {"k": "p", "to": self.tref(node["value_type"], depth + 1)}
        if k == "reference":
            vt = node["value_type"]
            if vt.get("descriptor") == "reference":
                vt = vt["value_type"]
            return {"k": "r", "to": self.tref(vt, depth + 1)}
        if k == "array":
            return {"k": "a", "n": node.get("element_count", 0) or 1, "of": self.tref(node["element_type"], depth + 1)}
        if k == "function_type":
            return {"k": "fn"}
        if k == "bitfield":
            return self.tref(node["underlying_type"], depth + 1)
        if k in ("struct", "union"):
            return {"k": "o", "s": node.get("size_bits", 0) // 8}     # inline anonymous: flattened by caller
        if k == "enum":
            return {"k": "i", "s": 4, "u": 0}
        if k == "builtin":
            return self.builtin(node)
        # type_name
        n = node.get("type_name") or ""
        t = g.resolve(node)
        if t is not None and t["descriptor"] == "builtin":
            return self.builtin(t)
        if n in SYS_SCALARS:
            c, s, u = SYS_SCALARS[n]
            return {"k": c, "s": s, "u": u}
        key = g.key(node)
        if key is None or key not in g.by_name:
            if n in G.BUILTIN:
                return self.builtin({"name": n})
            if n.split("::")[-1] in self.opaque_keys:          # laid out in dpl.h (physics middleware ...)
                return {"k": "s", "t": self.opaque_keys[n.split("::")[-1]]}
            sz = g.opaque_size.get(n, 0)
            return {"k": "i", "s": 4, "u": 0} if sz == 4 else {"k": "o", "s": sz}
        e = g.T[g.by_name[key]]
        if e["descriptor"] in ("struct", "union"):
            return {"k": "s", "t": key}
        if e["descriptor"] == "enum":
            return {"k": "e", "t": key}
        if e["descriptor"] == "type_name" and e.get("type_name") == key:
            return {"k": "o", "s": 0}
        return self.tref(e, depth + 1)                                   # typedef: its target

    @staticmethod
    def builtin(t):
        cls, n = t.get("class", ""), t.get("name", "")
        if n == "void":
            return {"k": "v"}
        if "bool" in cls or n == "bool":
            return {"k": "b"}
        if "floating" in cls or n in ("float", "double", "long double"):
            return {"k": "f", "s": 8 if (cls.startswith("64") or n == "double") else 4}
        if cls.startswith("128"):
            return {"k": "q"}
        m = re.match(r"(\d+)-bit", cls)
        size = int(m.group(1)) // 8 if m else {"char": 1, "short int": 2, "long int": 8}.get(n, 4)
        return {"k": "i", "s": size, "u": 1 if ("unsigned" in cls or "unsigned" in n) else 0}

    # ---- struct layouts --------------------------------------------------------------------------
    def fields_of(self, t, key, prefix="", base_off=0):
        """Fields as dpl.h declares them (same names); inline anonymous structs flattened."""
        g, out, seen = self.g, [], set()
        flds = t.get("fields", [])
        if t["descriptor"] == "union" and prefix:          # inline union: keep its largest member only
            flds = sorted(flds, key=lambda f: -f.get("size_bits", 0))[:1]
        for f in flds:
            nm = G.ident(f.get("name") or "")
            if f.get("name") is None or nm == "_":
                nm = f"_anon{f.get('relative_offset_bytes', 0)}"
            if nm.startswith("_vptr"):
                continue
            while nm in seen:
                nm += "_"
            seen.add(nm)
            if f.get("storage_class") == "static":
                continue
            off = base_off + f.get("relative_offset_bytes", 0)
            path = prefix + nm
            if f.get("descriptor") in ("struct", "union"):     # inline anonymous aggregate
                out += self.fields_of(f, key, path + ".", off)
                continue
            el = f.get("element_type") if f.get("descriptor") == "array" else None
            n_el = f.get("element_count", 0) or 1
            if el is not None and el.get("descriptor") in ("struct", "union") and n_el <= 64:
                # array of an inline anonymous aggregate: each element flattened (`a[1].x`), not one opaque blob
                esz = el.get("size_bits", 0) // 8
                for i in range(n_el):
                    out += self.fields_of(el, key, f"{path}[{i}].", off + i * esz)
                continue
            fdeps = []
            g.decl(f, nm, fdeps, True)
            if key and (True, key) in fdeps:                   # dpl.h replaced it by a sized integer
                sz = max(f.get("size_bits", 32) // 8, 1)
                tr = {"k": "i", "s": sz, "u": 1} if sz in (1, 2, 4, 8) else {"k": "o", "s": sz}
            else:
                tr = self.tref(f)
            ent = {"n": path, "o": off, "t": tr}
            if f.get("descriptor") == "bitfield":
                ent["bf"] = [f.get("bitfield_offset_bits", 0), f["size_bits"]]
            if nm == "__vtable" or re.match(r"_vb\d*", nm):
                ent["skip"] = 1          # compiler-managed on the PC: not marshalled, not compared
            out.append(ent)
        return out

    def place_virtual_bases(self):
        """GCC 2 puts a virtual base (IChunkDataReceiverTemplate<X> : virtual CChunkDataReceiver, reached through
        a `_vbNNNN` pointer) after the non-virtual part of the COMPLETE object: at +16 in the template itself,
        at the end of CGadgetHandler when the template is its base. STABS lists it at offset 0. Each type with
        virtual bases (its own or its bases') places them at its end; as a base subobject it is used through a
        `KEY@nv` variant without them (the derived type lists them at its own end instead)."""
        T = self.types
        def direct_vb(k):
            t = T.get(k)
            if not t or t.get("enum"):
                return []
            bases = [f for f in t["fields"] if f.get("base")]
            if not any(f["n"].startswith("_vb") for f in t["fields"]):
                return []
            return [f for i, f in enumerate(bases) if i > 0 and f["o"] == 0]
        memo = {}
        def all_vb(k, seen=()):
            if k in memo:
                return memo[k]
            if k in seen or k not in T or T[k].get("enum"):
                return []
            out = [f["t"]["t"] for f in direct_vb(k)]
            for f in T[k]["fields"]:
                if f.get("base") and f not in direct_vb(k):
                    for v in all_vb(f["t"]["t"], seen + (k,)):
                        if v not in out:
                            out.append(v)
            memo[k] = out
            return out
        nvend_memo = {}
        def fsize(tr):
            if tr["k"] == "s" and tr["t"] in nvend_memo:
                return nvend_memo[tr["t"]]
            if tr["k"] == "s" and tr["t"].endswith("@nv") and tr["t"] not in T:
                tr = {"k": "s", "t": tr["t"][:-3]}
            try:
                return self.ps2size(tr) or 0
            except Exception:
                return 0
        amemo = {}
        def falign(tr, seen=()):
            k = tr["k"]
            if k == "q":
                return 16
            if k in ("i", "f"):
                return min(max(tr["s"], 1), 16)
            if k == "a":
                return falign(tr["of"], seen)
            if k == "s":
                key = tr["t"]
                if key in amemo:
                    return amemo[key]
                base = key[:-3] if key.endswith("@nv") and key not in T else key
                if base in seen or base not in T:
                    return 1
                r = max([falign(f["t"], seen + (base,)) for f in T[base].get("fields", [])] + [1])
                amemo[key] = r
                return r
            return 4
        def nv_end(fields):
            return max([f["o"] + fsize(f["t"]) for f in fields if not f.get("skip")] +
                       [f["o"] + 4 for f in fields if f.get("skip")] + [0])
        keys = [k for k in list(T) if not T[k].get("enum") and all_vb(k)]
        # bases before derived types: a derived type's nv size uses its bases' nv sizes
        def depth(k, seen=()):
            if k in seen or k not in T:
                return 0
            return 1 + max([depth(f["t"]["t"], seen + (k,)) for f in T[k]["fields"] if f.get("base")] + [0])
        keys.sort(key=depth)
        for k in keys:
            t = T[k]
            dv = direct_vb(k)
            nv_fields = []
            for f in t["fields"]:
                if f in dv:
                    continue                                   # placed at the end below
                if f.get("base") and all_vb(f["t"]["t"]):
                    f = dict(f, t={"k": "s", "t": f["t"]["t"] + "@nv"})
                nv_fields.append(f)
            # GCC 2 starts the virtual bases right after the non-virtual data (CGameFont: 0x46d0, then 0xc of tail
            # padding up to its 16-aligned size 0x46e0), not at the end of the object
            vbs = all_vb(k)
            a = max([falign(f["t"]) for f in nv_fields] + [4])
            start = (nv_end(nv_fields) + a - 1) & ~(a - 1)    # the non-virtual part is padded to the class alignment
            if start + sum(T[v]["size"] if v in T else 0 for v in vbs) > t["size"]:
                start = t["size"] - sum(T[v]["size"] if v in T else 0 for v in vbs)
            end, tail = start, []
            for v in vbs:
                tail.append({"n": T[v]["c"], "o": end, "t": {"k": "s", "t": v}, "base": 1})
                end += T[v]["size"] if v in T else 0
            T[k + "@nv"] = dict(t, fields=nv_fields, vt={})
            nvend_memo[k + "@nv"] = nv_end(nv_fields)
            t["fields"] = nv_fields + tail
        self.vb_variants = len(keys)

    def build(self):
        g = self.g
        vt = self.vtables()
        for key in sorted(g.struct_names):
            t = g.T[g.by_name[key]]
            c = g.cname[key]
            fields = []
            for b in t.get("base_classes", []):
                bn = g.key(b)
                if bn in g.struct_names and bn != key:
                    fields.append({"n": g.cname[bn], "o": b.get("absolute_offset_bytes", b.get("offset", 0)),
                                   "t": {"k": "s", "t": bn}, "base": 1})
            fields += self.fields_of(t, key)
            if not fields and t.get("size_bits", 0) // 8 > 1:       # see struct_body in gen_port_headers
                fields.append({"n": "_storage", "o": 0, "t": {"k": "o", "s": t["size_bits"] // 8}})
            self.types[key] = {"c": c, "size": t.get("size_bits", 0) // 8, "union": t["descriptor"] == "union",
                               "fields": fields, "vt": vt.get(key, {})}
        for key, t in self.types.items():
            # buffer<impl<4>::type,4> (IterStorage): the cell holds a fixed_list node pointer; dpl.h declares it
            # `void *x[1]` (gen_port_headers), so it is compared as a pointer, not as the raw low byte
            if re.match(r"buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type, ?4>$", key):
                t["fields"] = [{"n": "x", "o": 0, "t": {"k": "a", "n": 1, "of": {"k": "p", "to": {"k": "o", "s": 0}}}}]
        # ri::singleton<X> storage (typed_node<X>::type, a raw buffer<impl<4>::type,N>) holds the singleton object:
        # describe it as X, so the tester and the recorder convert it field by field (the factory/cage handler
        # tables: raw PC bytes made the PS2 jump through garbage creator pointers). Only when X is known and the
        # buffer's PS2 size is X's size; tables.cpp static_asserts the native buffer holds a native X.
        norm = lambda s: re.sub(r"\b\w+::", "", s).replace(" ", "")
        self.singleton_views = []
        for key, t in self.types.items():
            m = re.match(r"typed_node<(.*)>$", key.strip())
            if not m:
                continue
            for f in t["fields"]:
                if f["n"] != "type" or f["t"].get("k") != "s" or f["t"]["t"] not in self.types:
                    continue
                bsize = self.types[f["t"]["t"]].get("size")
                want = norm(m.group(1))
                cands = [k for k, x in self.types.items() if not x.get("enum") and not k.startswith("typed_node<")
                         and not k.endswith("@nv") and norm(k) == want and x.get("size") == bsize]
                if len(cands) == 1:
                    f["t"] = {"k": "s", "t": cands[0]}
                    self.singleton_views.append((t["c"], self.types[cands[0]]["c"], self.types[cands[0]]["union"]))
        # CContainedNonHamsterObject<X>::m_buffer (raw aligned storage) holds a placement-constructed X: describe it
        # as X too, or the PS2 bytes land at PS2 offsets inside the PC X (CChaseCamera_LookAround::Draw read its
        # contained CVehicleChaseCamera's m_FOVAdjust as 0). Same conditions and static_assert as the singletons.
        for key, t in self.types.items():
            m = re.match(r"CContainedNonHamsterObject<(.*)>$", key.strip())
            if not m:
                continue
            for f in t["fields"]:
                if f["n"] != "m_buffer" or f["t"].get("k") != "s" or f["t"]["t"] not in self.types:
                    continue
                bsize = self.types[f["t"]["t"]].get("size")
                want = norm(m.group(1))
                cands = [k for k, x in self.types.items() if not x.get("enum") and not k.startswith("CContainedNonHamsterObject<")
                         and not k.endswith("@nv") and norm(k) == want and x.get("size") == bsize]
                if len(cands) == 1:
                    f["t"] = {"k": "s", "t": cands[0]}
                    self.singleton_views.append((t["c"], self.types[cands[0]]["c"], self.types[cands[0]]["union"], "m_buffer"))
        self.place_virtual_bases()
        for key in sorted(g.enum_names):
            t = g.T[g.by_name[key]]
            self.types[key] = {"c": g.cname[key], "enum": 1, "size": 4,
                               "vals": sorted({c["value"] for c in t.get("constants", [])})[:64]}
            # an explicit count member (E_X_NUM_OF...): arguments at or past it index past arrays sized by it,
            # which no valid caller does; the tester draws enum arguments below it (fields keep every value)
            consts = t.get("constants", [])
            top = max((c["value"] for c in consts), default=None)
            lim = [c["value"] for c in consts
                   if re.search(r"(^|_)(NUM_?OF|NUMBER_OF)(_|$)", c["name"], re.I)
                   # a count member spelt otherwise (AIPingTypeNumberOf, E_STATE_COUNT, NUMSPOOLSTATES), as the
                   # largest value of the enum
                   or (c["value"] == top and top > 0 and re.search(
                       r"(NumberOf|NumOf|Number_Of|Num_Of)$|(^|_)(NUM|COUNT|NUMBER)$|_NUM[A-Z]+S$|[a-z](Count|Num)$",
                       c["name"]))]
            if lim:
                self.types[key]["lim"] = min(lim)
        self.build_opaque()
        for i, key in enumerate(sorted(self.types)):
            self.types[key]["id"] = i

    def vtables(self):
        """key -> {"": primary vtable addr, base key: secondary vtable addr}."""
        g, out = self.g, collections.defaultdict(dict)
        txt = subprocess.run(["readelf", "-sW", ELF], capture_output=True, text=True).stdout
        for line in txt.splitlines():
            p = line.split()
            if len(p) < 8 or not p[7].startswith("_vt$"):
                continue
            q = parse_names(p[7][4:], True)
            if not q:
                continue
            keys = [k if k in g.by_name else g.name_key.get(G.split_top(k)[-1]) for k in q]
            if keys[0] is None:
                continue
            out[keys[0]]["" if len(keys) == 1 else (keys[-1] or "?")] = int(p[1], 16)
        return out

    # ---- functions --------------------------------------------------------------------------------
    def funcs(self):
        g, out = self.g, {}
        # the source file a skeleton puts a function in (physics middleware: no STABS file, '(no file)')
        pfile = {d["F"]["addr"]: os.path.normpath(path) for path, defs in g.defs.items() for d in defs}
        # game headers STABS files under sce/unknown/ (relative path): their skeleton is the Projects/ file
        # gen_port_headers.py puts them in (same rule: the one project dir ending with those dirs, case-
        # insensitive, else Projects/Driver4/<path>)
        dirs = collections.defaultdict(set)
        for f in g.defs:
            if f.startswith("Projects/"):
                d = os.path.dirname(os.path.normpath(f))
                dirs[d.lower()].add(d)
        for path, defs in g.defs.items():
            if not path.startswith("sce/unknown/") or path.startswith(("sce/unknown/src/", "sce/unknown/include/")):
                continue
            p = os.path.normpath(path[len("sce/unknown/"):])
            dp = os.path.dirname(p).lower()
            hits = sorted(d for k, ds in dirs.items() if dp and k.endswith("/" + dp) for d in ds)
            to = os.path.join(hits[0], os.path.basename(p)) if len(hits) == 1 else os.path.join("Projects/Driver4", p)
            for d in defs:
                pfile[d["F"]["addr"]] = to
        for F in g.funcs:
            fi = g.finfo.get(F["addr"])
            if not fi:
                continue
            out[f"{F['addr']:x}"] = {
                "name": F["name"], "file": F["file"], "kind": fi["kind"], "cls": fi["clskey"],
                "params": [self.tref(p["type"]) for p in fi["real"]],
                "ret": self.tref(fi["ret"]), "canon": f"{fi['canon']:x}",
                "c": fi["cls"], "fn": fi["name"], "virtual": fi["virtual"],
                # register order: hidden parameters first, then every declared one (incl. unnamed)
                "abi": [p.get("name") for p in F["fn"]["type"].get("parameters", [])
                        if p.get("name") in ("this", "__in_chrg", "__vtt_parm")] + ["arg"] * len(fi["real"]),
                "pt": [g.decl(p["type"], "", None, False) for p in fi["real"]],
                "rt": g.decl(fi["ret"], "", None, False)}
            # physics middleware methods: no STABS parameter list, so no `this` was listed: it is $a0 all the same
            # varargs (same rule as gen_port_headers.py): the prototype ends in `...`, so the callback table's
            # static_cast must too (Pint 0x22e628), and native.rs skips variadic functions there
            if (g.dm.get(F["fn"]["name"]) or "").rstrip().rstrip(" const").endswith("...)"):
                out[f"{F['addr']:x}"]["pt"].append("...")
            ab = out[f"{F['addr']:x}"]["abi"]
            if fi["kind"] in ("method", "ctor", "dtor", "conv") and "this" not in ab:
                ab.insert(0, "this")
            # (no file): physics middleware. sce/unknown/...: a game header STABS could not place; its
            # skeleton is a Projects/... file (port/extra_files.tsv), so it is game code, not runtime.
            if (F["file"] == "(no file)" or F["file"].startswith("sce/unknown/")) and F["addr"] in pfile \
                    and pfile[F["addr"]].startswith("Projects/"):
                out[f"{F['addr']:x}"]["pfile"] = pfile[F["addr"]]
        return out

    def globals_list(self):
        g, out, seen = self.g, [], set()
        from triage import rel_path
        for f in g.files:
            rp = rel_path(f["relative_path"])
            if g.bucket.get(rp) == "runtime" or rp.startswith("sce/"):
                continue
            for v in f.get("globals", []):
                nm = v.get("name", "")
                st = v.get("storage", {})
                if "::" in nm or nm.startswith("_vt$") or nm.startswith("__vt") or "virtual table" in nm:
                    continue
                c = G.ident(nm)
                if c in seen or c in g.cname.values() or st.get("type") != "global":
                    continue
                tr = self.tref(v["type"])
                base = tr
                while base["k"] == "a":
                    base = base["of"]
                if tr["k"] == "r" or (base["k"] == "o" and not base["s"]) or base["k"] in ("v", "fn"):
                    continue
                seen.add(c)
                out.append({"n": c, "a": st.get("global_address", 0), "t": tr,
                            "decl": g.decl(v["type"], c, None, False)})
        for c, a, d in PL.GLOBALS:                                   # no STABS: typed in physics_layouts
            if c not in seen:
                seen.add(c)
                out.append({"n": c, "a": a, "t": self.decl_tref(d)[1], "decl": d})
        for c, a, d, t, _what in g.func_statics():                  # function-local statics and their guards
            if c in seen:
                continue
            tr = self.tref(t) if t is not None else self.decl_tref(d)[1]
            base = tr
            while base["k"] == "a":
                base = base["of"]
            if tr["k"] == "r" or (base["k"] == "o" and not base["s"]) or base["k"] in ("v", "fn"):
                continue
            seen.add(c)
            out.append({"n": c, "a": a, "t": tr, "decl": d})
        return out

    # ---- native side ------------------------------------------------------------------------------
    def write(self):
        os.makedirs(OUT, exist_ok=True)
        self.build()
        funcs = self.funcs()
        globs = self.globals_list()
        json.dump({"types": self.types, "funcs": funcs, "globals": [{k: v for k, v in x.items() if k != "decl"}
                                                                      for x in globs]},
                  open(os.path.join(OUT, "layout.json"), "w"))
        self.write_tables(globs)
        self.write_mocks()
        print(f"tester tables: {len(self.types)} types, {len(funcs)} functions, {len(globs)} globals", file=sys.stderr)

    def has_ref(self, key, seen=None):
        """Struct (by value, recursively) contains a reference member: can't be default-constructed."""
        seen = seen or set()
        if key in seen or key not in self.types:
            return False
        seen.add(key)
        for f in self.types[key].get("fields", []):
            t = f["t"]
            while t["k"] == "a":
                t = t["of"]
            if t["k"] == "r" or (t["k"] == "s" and self.has_ref(t["t"], seen)):
                return True
        return False

    def ps2size(self, tr):
        k = tr["k"]
        if k in ("i", "f", "o"):
            return tr["s"]
        return {"b": 1, "e": 4, "q": 16, "p": 4, "r": 4, "v": 0, "fn": 0}.get(k) if k not in ("s", "a") else \
            (self.types[tr["t"]]["size"] if k == "s" else tr["n"] * self.ps2size(tr["of"]))

    def trnode(self, tr):
        """C++ static node for a tref (hash-consed)."""
        key = json.dumps(tr, sort_keys=True)
        if key in self.tr_ids:
            return self.tr_ids[key]
        of = self.trnode(tr["of"]) if tr["k"] == "a" else self.trnode(tr["to"]) if tr["k"] in ("p", "r") else "nullptr"
        tid = self.types[tr["t"]]["id"] if tr["k"] in ("s", "e") and tr["t"] in self.types else -1
        name = f"&TR{len(self.tr_ids)}"
        self.tr_lines.append(f"static const TR TR{len(self.tr_ids)} = {{'{tr['k'][0] if tr['k'] != 'fn' else 'F'}', "
                             f"{tr.get('u', 0)}, {self.ps2size(tr) or 0}u, {tid}, {tr.get('n', 0)}u, {of}}};")
        self.tr_ids[key] = name
        return name

    def write_tables(self, globs):
        self.tr_ids, self.tr_lines = {}, []
        L = []
        order = sorted(self.types, key=lambda k: self.types[k]["id"])
        for key in order:
            T = self.types[key]
            if T.get("enum"):
                continue
            c = ("union " if T["union"] else "struct ") + T["c"]
            ent = []
            for f in T["fields"]:
                tr = self.trnode(f["t"])
                bf = f.get("bf", [0, 0])
                tail = f"{f['o']}u, {tr}, {bf[0]}, {bf[1]}, {1 if f.get('skip') else 0}, {1 if f.get('base') else 0}"
                if f.get("skip"):
                    ent.append(f"{{0, 0, nullptr, nullptr, {tail}}}")
                elif f.get("base"):
                    ent.append(f"{{base_off<{c}, {f['n']}>(), sizeof({f['n']}), nullptr, nullptr, {tail}}}")
                elif "bf" in f:
                    p = f["n"]
                    ent.append(f"{{0, 0, [](void *o) -> uint64_t {{ return (uint64_t)(({c} *)o)->{p}; }}, "
                               f"[](void *o, uint64_t v) {{ (({c} *)o)->{p} = (decltype((({c} *)o)->{p}))v; }}, {tail}}}")
                else:
                    ent.append(f"{{__builtin_offsetof({c}, {f['n']}), sizeof((({c} *)0)->{f['n']}), nullptr, nullptr, {tail}}}")
            L.append(f"static const NField F{T['id']}[] = {{{', '.join(ent) or '{}'}}};")
        for node_c, x_c, x_union, *fld in getattr(self, "singleton_views", []):
            L.append(f"static_assert(sizeof(((struct {node_c} *)0)->{fld[0] if fld else 'type'}) >= sizeof({'union' if x_union else 'struct'} {x_c}), "
                     f"\"singleton storage smaller than its object: {x_c}\");")
        L.append("const NType kTypes[] = {")
        for key in order:
            T = self.types[key]
            if T.get("enum"):
                L.append(f"\t{{4, nullptr, nullptr, 0, 4u, 0}}, // enum {T['c']}")
                continue
            c = ("union " if T["union"] else "struct ") + T["c"]
            mk = "nullptr" if self.has_ref(key) else \
                f"[](void *p) -> bool {{ if constexpr (requires {{ ::new (p) {c}(); }}) {{ ::new (p) {c}(); return true; }} else return false; }}"
            L.append(f"\t{{sizeof({c}), {mk}, F{T['id']}, {len(T['fields'])}, "
                     f"{T['size']}u, {1 if T['union'] else 0}}}, // {key}")
        L.append("};")
        L.append(f"const int kNumTypes = {len(order)};")
        gl = []
        for g_ in globs:
            gl.append(f"{{(void *)&{g_['n']}, sizeof({g_['n']}), {g_['a']}u, {self.trnode(g_['t'])}}}")
        L.append(f"const NGlobal kGlobals[] = {{{', '.join(gl) or '{}'}}};")
        L.append(f"const int kNumGlobals = {len(gl)};")
        L.append("}  // namespace dpl")
        for key in order:
            T = self.types[key]
            if not T.get("enum") and not key.endswith("@nv"):    # @nv: a base-subobject view of the same C type
                L.append(f"template <> int dpl::tid<{'union' if T['union'] else 'struct'} {T['c']}>() {{ return {T['id']}; }}")
        head = ['// Generated by tools/gen_test_tables.py -- do not edit.',
                '#include "dpl.h"', '#include "dpl_test.h"', '#include <new>', '#include <type_traits>',
                '#pragma clang diagnostic ignored "-Winvalid-offsetof"',
                '// ---- globals: weak definitions (a ported file\'s own definition wins) ----']
        head += [f"__attribute__((weak)) {g_['decl']};" for g_ in globs]
        head += ["namespace dpl {"] + self.tr_lines
        open(os.path.join(OUT, "tables.cpp"), "w").write("\n".join(head + L) + "\n")

    def write_mocks(self):
        g = self.g
        L = ['// Generated by tools/gen_test_tables.py -- do not edit.',
             '// A weak mock for every function. Ported files (and the file under test) override them.',
             '#include "dpl.h"', '#include "dpl_test.h"']
        done = set()
        fnrefs = []
        for F in g.funcs:
            fi = g.finfo.get(F["addr"])
            if not fi or fi["canon"] != F["addr"] or F["addr"] in done:
                continue
            if fi["kind"] == "free" and F["file"] != "(no file)" and g.runtime_free(F):
                continue                       # C library / SDK; the physics engine is declared without a file
                                               # (STL template instances: declared in dpl.h, mocked both sides)
            if fi["kind"] == "free" and fi["qual"] not in g.free:
                continue
            if fi["cls"] and (fi["cls"], G.ident(fi["name"] or "")) in g.clashed:
                continue
            if fi["cls"] in g.opaque_enums:    # dpl.h declares the class as a 4-byte enum: no methods
                continue
            if fi["kind"] == "ctor" and self.has_ref(fi["clskey"]):
                continue
            done.add(F["addr"])
            names, rec, outs = [], [], []
            for j, p in enumerate(fi["real"]):
                nm = G.ident(p.get("name") or f"unused{j}")
                while nm in names:
                    nm += "_"
                names.append(nm)
                tr = self.tref(p["type"])
                if tr["k"] in ("p", "r") and self.tid_expr(tr["to"]) != "-1":      # typed: array arithmetic
                    rec.append(f"M_.pt({'&' if tr['k'] == 'r' else ''}{nm}, {self.tid_expr(tr['to'])})")
                else:
                    rec.append(f"M_.ref(&{nm})" if tr["k"] == "r" else f"M_.arg({nm})")
                if tr["k"] == "r":       # out-parameter replay (ps2.rs mock_call 'o' results), in order
                    outs.append(f"M_.out(&{nm}, {self.tid_expr(tr['to'])})")
                elif self.plain_out(tr):  # a pointer to plain data: filled like a reference (ps2.rs plain_out)
                    outs.append(f"M_.out({nm}, {self.tid_expr(tr['to'])})")
            if fi["kind"] == "method" and fi.get("clskey") in self.types and not self.types[fi["clskey"]].get("vt") \
                    and self.types[fi["clskey"]].get("size", 0) > 0 and not self.types[fi["clskey"]].get("enum"):
                # `this` of plain data (a caller's local result): filled like an out-parameter (ps2.rs plain_this)
                outs.insert(0, f"M_.out(this, {self.tid_expr({'k': 's', 't': fi['clskey']})})")
            this = ""
            if fi["kind"] in ("method", "ctor", "dtor", "conv"):
                ctid = self.tid_expr({"k": "s", "t": fi["clskey"]}) if fi.get("clskey") else "-1"
                # typed: a `this` reached through a null node (&((Node *)0)->value) maps by field offset
                this = f"M_.pt(this, {ctid}); " if ctid != "-1" and fi["kind"] in ("method", "conv") else "M_.p(this); "
            rt = self.tref(fi["ret"])
            if fi["kind"] in ("ctor", "dtor"):
                ret = "M_.done();"
            elif rt["k"] == "v":
                ret = "M_.done();"
            else:
                rtype = g.decl(fi["ret"], "", None, False) if fi["kind"] != "conv" else \
                    fi["qual"].split("operator ", 1)[1].rsplit("(", 1)[0]
                ret = f"return M_.template ret<{rtype}>({self.tid_expr(rt)});"
            if fi["kind"] in ("ctor", "dtor"):
                outs = []                # not for constructors/destructors (their state replay is separate)
            body = f"{{ Mock M_(0x{F['addr']:x}); {this}{' '.join(r + ';' for r in rec)} {' '.join(o + ';' for o in outs)} {ret} }}"
            if fi["kind"] == "ctor":     # the member/base constructors C++ ran before it: not PS2 calls
                ctid = self.tid_expr({"k": "s", "t": fi["clskey"]}) if fi.get("clskey") else "-1"
                if ctid != "-1":         # the state the PS2 stub built (ps2.rs mock_call)
                    body = body.replace(" M_.done(); }", f" M_.ctor_state(this, {ctid}); }}")
                body = f"{{ dpl::ctor_mocked(this, sizeof(*this)); {body[2:]}"
            if fi["kind"] == "dtor":     # the member/base destructors C++ runs after it: not PS2 calls
                body = (f"{{ Mock M_(0x{F['addr']:x}, dpl::in_mocked_dtor(this)); M_.p(this); M_.done(); "
                        f"dpl::dtor_mocked(this, sizeof(*this)); }}")
            L.append(f"__attribute__((weak)) {fi['qual']} {body}")
            if fi["kind"] in ("free", "static") or (fi["kind"] == "method" and not fi.get("virtual")):
                fn_ref = self.fn_ref(fi, F["addr"])
                if fn_ref:
                    fnrefs.append(fn_ref)
        # Interface virtuals with no PS2 body (gen_port_headers.add_interface_virtuals): a vtable slot that
        # is never reached on a real object. Like the PS2's __pure_virtual, trap if it ever is.
        for v in getattr(g, "extra_virtuals", []):
            L.append(f"__attribute__((weak)) {v['qual']} {{ __builtin_trap(); }}")
        # Function pointers the port passes or stores (callbacks): native address -> PS2 address (rt.cpp fn_to_ps2).
        # A ported file's definition replaces the weak mock, so &f is the address the port takes either way.
        L.append('extern "C" const dpl::FnRef dpl_all_fns[] = {')
        L += fnrefs
        L.append("\t{nullptr, 0}};")
        L[4:4] = ["using dpl::Mock;"]
        open(os.path.join(OUT, "mocks.cpp"), "w").write("\n".join(L) + "\n")

    def fn_ref(self, fi, addr):
        """`{(const void *)static_cast<R (*)(P...)>(&name), 0xADDR}` for a free or static function, or None."""
        g, q = self.g, fi["qual"]
        head = q.split("(", 1)[0]
        if "operator" in q or "..." in q or "va_list" in q or "<" in head or "(*" in q.split(")", 1)[0]:
            return None
        name = head.split()[-1].lstrip("*&") if head.split() else ""
        if not name or not re.fullmatch(r"[A-Za-z_]\w*(::[A-Za-z_]\w*)*", name):
            return None
        rt = g.decl(fi["ret"], "", None, False)
        pt = [g.decl(p["type"], "", None, False) for p in fi["real"]]
        if any("(" in x for x in pt + [rt]):
            return None
        if fi["kind"] == "method":       # a pointer to member function (fuz event_list_entry pmf): its code address
            if "::" not in name:
                return None
            cls = name.rsplit("::", 1)[0]
            return f"\t{{dpl::pmf_addr(static_cast<{rt} ({cls}::*)({', '.join(pt)})>(&{name})), 0x{addr:x}u}},"
        return f"\t{{(const void *)static_cast<{rt} (*)({', '.join(pt)})>(&{name}), 0x{addr:x}u}},"

    def plain_out(self, tr):
        """Same rule as ps2.rs plain_out: a pointer to an arithmetic/enum/bool/float/int128, or to a struct of
        the table without vtables and of non-zero size."""
        if tr["k"] != "p":
            return False
        to = tr["to"]
        if to["k"] in ("i", "e", "b", "f", "q", "p"):
            return True
        if to["k"] == "s" and to.get("t") in self.types:
            T = self.types[to["t"]]
            return not T.get("vt") and T.get("size", 0) > 0
        return False

    def tid_expr(self, tr):
        if tr["k"] == "s" and tr["t"] in self.types:
            return str(self.types[tr["t"]]["id"])
        return "-1"


if __name__ == "__main__":
    Tables().write()
