#!/usr/bin/env python3
"""Pair each Ghidra struct-fit failure with the field name/size from all.json.
In:  work/ghidra_struct_fit_failures.tsv (outer, offset, inner, needed)
Out: work/struct_repairs.tsv (outer, offset, inner, field_name, size_bytes)"""
import csv, json, os, collections
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
j = json.load(open(os.path.join(R, "symbols/all.json")))
fields = collections.defaultdict(dict)  # struct name -> offset -> (name, size)
for t in j["data_types"]:
    ty = t.get("type", {})
    if ty.get("descriptor") not in ("struct", "union") or "name" not in t:
        continue
    for f in ty.get("fields") or []:
        if f.get("storage_class") == "static" or "offset_bytes" not in f:
            continue
        size = f.get("size_bytes") or (f.get("size_bits", 0) // 8)
        fields[t["name"]].setdefault(f["offset_bytes"], (f.get("name") or "field_0x%x" % f["offset_bytes"], size))
sizes = {}
for t in j["data_types"]:
    ty = t.get("type", {})
    if "name" in t and ty.get("size_bytes"):
        sizes.setdefault(t["name"], ty["size_bytes"])
out, miss = [], 0
for outer, off, inner, need in csv.reader(open(os.path.join(R, "work/ghidra_struct_fit_failures.tsv")), delimiter="\t"):
    o = int(off, 16)
    hit = fields.get(outer, {}).get(o)
    if not hit and inner in sizes:
        hit = ("base_" + "".join(c if c.isalnum() else "_" for c in inner), sizes[inner])
    if not hit:
        miss += 1; print("no field for", outer, off, inner); continue
    out.append((outer, o, inner, hit[0], hit[1]))
with open(os.path.join(R, "work/struct_repairs.tsv"), "w", newline="") as f:
    w = csv.writer(f, delimiter="\t"); w.writerow(["outer", "offset", "inner", "field", "size"]); w.writerows(out)
print(len(out), "repairs,", miss, "unmatched")
