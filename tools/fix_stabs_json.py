#!/usr/bin/env python3
"""Fix base-class offsets in stdump JSON for SLES_535.56.

The game code's compiler stores STABS base-class offsets in BITS; stdump (the
standalone ccc build and the copy bundled with ghidra-emotionengine-reloaded)
reports them as bytes. Example AIHelicopterClass: bases at 0, 32, 64 "bytes",
first own field at 0x0c; real offsets are 0, 4, 8. The SDK's GCC-compiled
runtime (libio iostream, ...) is correct, in bytes.

Rule, per base class with a non-zero offset:
  bytes overlap fields / exceed size, bits fit  -> divide by 8
  bytes fit, bits overlap                        -> keep
  both fit                                       -> divide by 8 unless the type is
                                                    used only by SDK (/usr/local/sce) files

Usage: fix_stabs_json.py in.json out.json
"""
import json, sys, collections

stats = collections.Counter()
OFFSET_KEYS = ("absolute_offset_bytes", "relative_offset_bytes", "offset_bytes")


def own_fields(struct):
    out = []
    for f in struct.get("fields") or []:
        if f.get("storage_class") == "static":
            continue
        off = f.get("relative_offset_bytes", f.get("absolute_offset_bytes"))
        size = (f.get("size_bits") or 0) // 8
        if isinstance(off, int) and size:
            out.append((off, size))
    return out


def base_size(b, by_name):
    if b.get("size_bits"):
        return b["size_bits"] // 8
    t = by_name.get(b.get("type_name"))
    return (t.get("size_bits") or 0) // 8 if t else 4


def fits(off, size, fields, total):
    if total and off + size > total:
        return False
    return not any(fo < off + size and off < fo + fs for fo, fs in fields)


def fix_struct(struct, sdk_only, by_name):
    fields = own_fields(struct)
    total = (struct.get("size_bits") or 0) // 8
    for b in struct.get("base_classes") or []:
        key = next((k for k in OFFSET_KEYS if isinstance(b.get(k), int)), None)
        if key is None or b[key] <= 0:
            continue
        off, size = b[key], base_size(b, by_name)
        as_bytes = fits(off, size, fields, total)
        as_bits = off % 8 == 0 and fits(off // 8, size, fields, total)
        if as_bits and (not as_bytes or not sdk_only):
            for k in OFFSET_KEYS:
                if isinstance(b.get(k), int) and b[k] > 0:
                    b[k] //= 8
            stats["bits->bytes"] += 1
        elif as_bytes:
            stats["kept (bytes fit)"] += 1
        else:
            stats["UNRESOLVED (neither fits)"] += 1
            print("unresolved:", struct.get("name"), b.get("type_name"), off, file=sys.stderr)


def walk(o, sdk_only, by_name):
    if isinstance(o, dict):
        if o.get("base_classes"):
            fix_struct(o, sdk_only, by_name)
        for v in o.values():
            walk(v, sdk_only, by_name)
    elif isinstance(o, list):
        for v in o:
            walk(v, sdk_only, by_name)


data = json.load(open(sys.argv[1]))
files = data.get("files", [])
sdk = {i for i, f in enumerate(files)
       if "/usr/local/sce/" in ((f.get("path") or "") + " " + (f.get("relative_path") or "")).replace("\\", "/")}
by_name = {}
for t in data.get("deduplicated_types", []):
    by_name.setdefault(t.get("name"), t)
for t in data.get("deduplicated_types", []):
    used_in = t.get("files") or []
    walk(t, bool(used_in) and all(i in sdk for i in used_in), by_name)
for i, f in enumerate(files):
    walk(f, i in sdk, by_name)

json.dump(data, open(sys.argv[2], "w"), separators=(",", ":"))
print(dict(stats), "->", sys.argv[2])
