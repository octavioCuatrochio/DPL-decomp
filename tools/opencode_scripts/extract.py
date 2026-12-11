import json, csv, collections, os, re

j = json.load(open('/tmp/opencode/dpl/all.json'))
out = '/tmp/opencode/dpl'
fs = j['functions']
types = j['data_types']
glob = j['global_variables']
srcs = j['source_files']
params = j['parameter_variables']
locals_ = j['local_variables']

# source file index
def spath(s):
    return s.get('command_line_path') or s.get('name')

# functions csv
with open(out+'/functions.csv','w',newline='') as f:
    w = csv.writer(f)
    w.writerow(['index','address','size','name','source_file','stack_frame_size','n_params','n_locals','n_line_entries','first_line','last_line'])
    for i,fn in enumerate(fs):
        ln = fn.get('line_numbers') or []
        lines = [l[1] for l in ln]
        w.writerow([i, hex(fn['address']) if 'address' in fn else '', fn.get('size',''), fn['name'],
                    fn.get('relative_path',''), fn.get('stack_frame_size',''),
                    len(fn.get('parameter_variables',[])), len(fn.get('local_variables',[])),
                    len(ln), min(lines) if lines else '', max(lines) if lines else ''])

# lines csv
with open(out+'/lines.csv','w',newline='') as f:
    w = csv.writer(f)
    w.writerow(['address','line','function','source_file'])
    for fn in fs:
        for a,l in fn.get('line_numbers',[]):
            w.writerow([hex(a), l, fn['name'], fn.get('relative_path','')])

# sources
with open(out+'/sources.txt','w') as f:
    f.write("# %d source files (address = first code address for the TU)\n" % len(srcs))
    for s in srcs:
        f.write("%08x  %-6d funcs  %s\n" % (s.get('address',0), len(s.get('functions',[])), spath(s)))

# stats
print("functions:", len(fs))
print("  with address:", sum('address' in x for x in fs))
print("  with size:", sum('size' in x for x in fs))
print("  with line info:", sum(bool(x.get('line_numbers')) for x in fs))
print("  with params:", sum(bool(x.get('parameter_variables')) for x in fs))
print("  with locals:", sum(bool(x.get('local_variables')) for x in fs))
print("  with source path:", sum(bool(x.get('relative_path')) for x in fs))
print("total line entries:", sum(len(x.get('line_numbers',[])) for x in fs))
print("params:", len(params), "locals:", len(locals_))
print("types:", len(types), collections.Counter(t['type'].get('descriptor') for t in types))
print("globals:", len(glob), "with address:", sum(1 for g in glob if g.get('address') is not None))
print("labels:", len(j['labels']))
# coverage of .text
text_lo, text_hi = 0x100000, 0x100000+0x2da688
cov = sum(x.get('size',0) for x in fs if 'address' in x)
print("sum function sizes:", cov, "of .text", 0x2da688, "=%.1f%%" % (100*cov/0x2da688))
# names
print("distinct names:", len(set(x['name'] for x in fs)))
# largest functions
print("\nlargest:")
for x in sorted([y for y in fs if 'address' in y], key=lambda y:-y.get('size',0))[:8]:
    print(" ", hex(x['address']), x.get('size'), x['name'][:80])
