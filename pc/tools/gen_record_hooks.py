#!/usr/bin/env python3
"""pc/gen/record_hooks.cpp: argument recorders for the real-input tester (pc/rt/pc_record.cpp).

For every ported game function that has a plain signature (methods, static methods, free functions;
constructors, destructors, conversion operators and variadic functions left out) this writes
  - a hook with the function's own signature (`this` as first parameter for a method) that hands every argument
    to the recorder, then calls the original;
  - a table entry {PS2 address, hook, function returning the native address of the original}.
pc_record.cpp patches the original's first bytes with a jump to the hook for the functions it records.
Also: the dpl.h name and "has a vtable" flag of every layout type, by type id (dynamic type of an object).

Input: port/test/gen/layout.json (the tester's layout: params, native param types). Run from the repo root.
"""
import json
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LAYOUT = os.path.join(ROOT, "port/test/gen/layout.json")
DPL_H = os.path.join(ROOT, "port/include/dpl.h")


def ptr32_fields(cname_tid):
    """(type id, PS2 offset, pointee kind, pointee size, pointee type id) of the uint32 fields dpl.h marks as PS2
    in-place pointers (`/* PS2 in-place struct X * (32 bits) */`): top-level fields of named structs only"""
    out = []
    cur, depth = None, 0
    scal = {"uint8": ("i", 1), "unsigned char": ("i", 1), "char": ("i", 1), "uint16": ("i", 2), "unsigned short": ("i", 2),
            "short": ("i", 2), "float": ("f", 4), "int": ("i", 4), "unsigned int": ("i", 4), "uint32": ("i", 4),
            "u_long128": ("q", 16), "uint128_t": ("q", 16)}
    for line in open(DPL_H):
        m = re.match(r"^(struct|union) (\w+) \{", line)
        if m and depth == 0:
            cur, depth = m.group(2), line.count("{") - line.count("}")
            if depth <= 0:
                cur, depth = None, 0
            continue
        if cur is None:
            continue
        depth += line.count("{") - line.count("}")
        if depth <= 0:
            cur, depth = None, 0
            continue
        if depth != 1 or "PS2 in-place" not in line:
            continue
        mo = re.search(r"/\* 0x([0-9a-f]+) \*/", line)
        mp = re.search(r"PS2 in-place (.*?) \(32 bits\)", line)
        if not mo or not mp or cur not in cname_tid:
            continue
        pt = mp.group(1).strip()
        if pt.count("*") != 1:
            k, sz, t = "v", 0, -1
        elif pt.startswith("struct "):
            nm = pt[len("struct "):].rstrip(" *")
            t = cname_tid.get(nm, -1)
            k, sz = ("s", 0) if t >= 0 else ("v", 0)
        else:
            k, sz = scal.get(pt.rstrip(" *"), ("v", 0))
            t = -1
        out.append((cname_tid[cur], int(mo.group(1), 16), k, sz, t))
    return out
OUT = os.path.join(ROOT, "pc/gen/record_hooks.cpp")


# functions whose layout signature does not compile against dpl.h (found by compiling; see main)
SKIP = os.path.join(ROOT, "pc/tools/record_hooks_skip.txt")


def addr_skip(a):
    if not hasattr(addr_skip, "s"):
        addr_skip.s = set()
        if os.path.exists(SKIP):
            for line in open(SKIP):
                t = line.split("#")[0].strip()
                if t:
                    addr_skip.s.add(int(t, 16))
    return int(a, 16) in addr_skip.s


def main():
    d = json.load(open(LAYOUT))
    types, funcs = d["types"], d["funcs"]
    tid = {k: v["id"] for k, v in types.items()}
    ntypes = max(tid.values()) + 1
    names = [""] * ntypes
    poly = [0] * ntypes
    for k, v in types.items():
        names[v["id"]] = v.get("c") or ""
        poly[v["id"]] = 1 if any(f.get("n") == "__vtable" for f in v.get("fields", [])) or v.get("vt") else 0
    # polymorphic through a base too (an interface whose vtable pointer lives in its base: IMenuGUI, CISFXServer)
    memo = {}

    def is_poly(k, depth=0):
        if k in memo:
            return memo[k]
        v = types.get(k)
        r = False
        if v and depth < 32:
            r = poly[v["id"]] == 1 or any(f.get("base") and f["t"].get("k") == "s" and is_poly(f["t"].get("t"), depth + 1)
                                          for f in v.get("fields", []))
        memo[k] = r
        return r
    for k, v in types.items():
        if is_poly(k):
            poly[v["id"]] = 1

    def rec_arg(p, expr):
        """the recorder call for one parameter value `expr` described by layout param p"""
        k = p["k"]
        if k in ("p", "r"):
            to = p.get("to") or {}
            ref = "&" if k == "r" else ""
            if to.get("k") == "s" and to.get("t") in tid:
                return f"R_.pt({ref}{expr}, {tid[to['t']]});"
            tk = to.get("k", "v")
            # the PS2 size of the pointee (the layout gives none for enums, bools, pointers, quads)
            ts = to.get("s") or {"e": 4, "p": 4, "r": 4, "b": 1, "q": 16}.get(tk, 0)
            return f"R_.pk((const void *){ref}{expr}, '{tk}', {ts}, {to.get('u', 0)});"
        if k == "s":
            if p.get("t") in tid:
                return f"R_.val(&{expr}, {tid[p['t']]});"
            return "R_.x();"
        if k == "f":
            return f"R_.f({expr});"
        if k in ("i", "e", "b"):
            return f"R_.i({expr});"
        if k == "q":
            return f"R_.q(&{expr});"
        return "R_.x();"

    out = []
    w = out.append
    w("// Generated by pc/tools/gen_record_hooks.py -- do not edit.")
    w("#include \"dpl.h\"")
    w("#include \"pc_record.h\"")
    w("#include <typeinfo>")
    w("#include <type_traits>")
    w("#pragma clang diagnostic ignored \"-Wunused-parameter\"")
    w("using pcrec::Rec;")
    vt_decl = set()
    entries = []
    skipped = 0
    for a, f in sorted(funcs.items(), key=lambda kv: int(kv[0], 16)):
        kind = f["kind"]
        if kind not in ("method", "free", "static") or not f.get("fn"):
            skipped += 1
            continue
        pts = f.get("pt") or []
        if any("..." in t for t in pts) or "__in_chrg" in f["abi"] or len(pts) != len(f["params"]):
            skipped += 1
            continue
        rt = f.get("rt") or "void"
        if addr_skip(a):
            skipped += 1
            continue
        rt = f"std::type_identity_t<{rt}>"   # any type (function pointer types too) as a declaration specifier
        pts = [f"std::type_identity_t<{t}>" for t in pts]
        # hook parameters: a class the ABI passes by invisible reference is taken by reference (same ABI), so
        # neither the hook nor its call of the original copies it (an implicit shallow copy would be destroyed)
        hts = [f"pcrec::arg_t<{t}>" for t in pts]
        c = f.get("c")
        fn = f["fn"]
        if kind in ("method", "static") and not c:
            skipped += 1
            continue
        if fn.startswith("operator"):
            skipped += 1            # operators: the qualified call syntax below differs; few of them
            continue
        addr = int(a, 16)
        names_ = [f"a{i}" for i in range(len(pts))]
        plist = ", ".join(f"{t} {n}" for t, n in zip(hts, names_)) if pts else ""
        sig_types = ", ".join(pts)
        recs = []
        if kind == "method":
            recs.append(f"R_.pt(self, {tid[f['cls']]});" if f.get("cls") in tid else "R_.pk(self, 'v', 0, 0);")
        for p, n in zip(f["params"], names_):
            recs.append(rec_arg(p, n))
        call_args = ", ".join(names_)
        htypes = ", ".join(hts)
        if kind == "method":
            hp = f"struct {c} *self" + (", " + plist if plist else "")
            ftype = f"{rt} (*)(struct {c} *" + (", " + htypes if htypes else "") + ")"
            call = f"((std::type_identity_t<{ftype}>)U_.code)(self" + (", " + call_args if call_args else "") + ")"
            if f.get("virtual"):
                target = f"pcrec::vaddr(static_cast<{rt} ({c}::*)({sig_types})>(&{c}::{fn}), _ZTV{len(c)}{c}, &typeid({c}))"
                vt_decl.add(f"{len(c)}{c}")
            else:
                target = f"pcrec::pmf_addr(static_cast<{rt} ({c}::*)({sig_types})>(&{c}::{fn}))"
        elif kind == "static":
            hp = plist
            call = f"((std::type_identity_t<{rt} (*)({htypes})>)U_.code)({call_args})"
            target = f"(const void *)static_cast<{rt} (*)({sig_types})>(&{c}::{fn})"
        else:
            hp = plist
            call = f"((std::type_identity_t<{rt} (*)({htypes})>)U_.code)({call_args})"
            target = f"(const void *)static_cast<{rt} (*)({sig_types})>(&{fn})"
        w(f"static {rt} rh_{addr:x}({hp}) {{ {{ Rec R_(0x{addr:x}u); if (R_.on) {{ {' '.join(recs)} R_.end(); }} }} "
          f"pcrec::Unpatch U_(0x{addr:x}u); return {call}; }}")
        w(f"static const void *rt_{addr:x}() {{ return {target}; }}")
        entries.append(addr)
    # vtable symbols (weak: a class whose key function is not in the build has none)
    hdr = [f"extern \"C\" __attribute__((weak)) const void *_ZTV{m}[];" for m in sorted(vt_decl)]
    out[5:5] = hdr
    w("namespace pcrec {")
    w("extern const HookEntry kHooks[] = {")
    for addr in entries:
        w(f"\t{{0x{addr:x}u, (void *)&rh_{addr:x}, &rt_{addr:x}}},")
    w("\t{0, nullptr, nullptr}};")
    w(f"extern const int kNumHooks = {len(entries)};")
    w("extern const char *const kTypeNames[] = {")
    for i in range(0, ntypes, 8):
        w("\t" + " ".join(f"\"{n}\"," for n in names[i:i + 8]))
    w("};")
    w("extern const unsigned char kTypePoly[] = {" + ",".join(map(str, poly)) + "};")
    w(f"extern const int kNumTypeNames = {ntypes};")
    cname_tid = {v.get("c"): v["id"] for v in types.values() if v.get("c")}
    p32 = ptr32_fields(cname_tid)
    w("extern const Ptr32Field kPtr32[] = {")
    for (t, o, k, sz, pt) in p32:
        w(f"\t{{{t}, 0x{o:x}u, '{k}', {sz}, {pt}}},")
    w("\t{-1, 0, 0, 0, -1}};")
    print(f"record_hooks.cpp: {len(p32)} in-place 32-bit pointer fields")
    w("}  // namespace pcrec")
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    new = "\n".join(out) + "\n"
    if not os.path.exists(OUT) or open(OUT).read() != new:
        open(OUT, "w").write(new)
    print(f"record_hooks.cpp: {len(entries)} hooks, {skipped} skipped")


if __name__ == "__main__":
    main()
