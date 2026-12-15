#!/usr/bin/env python3
"""Coverage report for the instrumented PC build (pc/rt/pc_coverage.cpp, cmake -DDPL_PC_COVERAGE=ON).

  coverage_report.py report --bin pc/build-cov/dpl_pc --cov RAW.txt --out scenario.tsv --unmapped unmapped.txt
  coverage_report.py merge  --out merged.tsv --unmapped unmapped.txt a=scenario_a.tsv[:unmapped_a.txt] b=...

report: RAW (written by the run, env DPL_PC_COVERAGE_OUT) has `C <retaddr> <calls> <first_frame>` lines (retaddr = a
code address inside the instrumented function) and `F <native> <ps2>` lines (dpl_all_fns). Each retaddr is mapped
to its containing function (symbol table), then to a PS2 function: through dpl_all_fns when the function is in it,
otherwise through DWARF (definition file:line) and the nearest preceding `// 0xADDR Name` marker of that src/ file,
accepted only when the marker's name matches the function's name. TSV columns:
  ps2_addr name src_file calls first_frame
Several native functions of one PS2 function (e.g. C1/C2 constructors) are summed.
merge: sums calls, min first_frame, adds a `scenarios` column.
"""
import argparse, bisect, json, os, re, subprocess, sys
from collections import defaultdict

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
SRC = os.path.join(ROOT, 'src') + os.sep
MARK = re.compile(r'^// 0x([0-9a-fA-F]+) ([A-Za-z_~].*)$')


def ticked_files():
    out = []
    with open(os.path.join(ROOT, 'port', 'todo.md')) as f:
        for line in f:
            m = re.match(r'^- \[x\] (\S+)', line)
            if m:
                out.append(m.group(1))
    return out


def load_markers(files):
    per_file = {}          # rel -> sorted [(line, ps2, name)]
    by_ps2 = {}            # ps2 -> (name, rel)
    for rel in files:
        p = os.path.join(ROOT, 'src', rel)
        if not os.path.exists(p):
            continue
        lst = []
        with open(p, errors='replace') as f:
            for i, line in enumerate(f, 1):
                m = MARK.match(line.rstrip('\n'))
                if m:
                    ps2 = int(m.group(1), 16)
                    name = m.group(2).strip()
                    lst.append((i, ps2, name))
                    by_ps2.setdefault(ps2, (name, rel))
        per_file[rel] = lst
    return per_file, by_ps2


def strip_tail_group(s, open_c, close_c):
    s = s.rstrip()
    if not s.endswith(close_c):
        return s
    depth = 0
    for i in range(len(s) - 1, -1, -1):
        if s[i] == close_c:
            depth += 1
        elif s[i] == open_c:
            depth -= 1
            if depth == 0:
                return s[:i].rstrip()
    return s


def clean_marker(name):
    # drop the notes some markers carry: "Name (same PS2 file: ...)", "Name(args): not in dpl.h ...", "Name -- x"
    depth = 0
    for i, c in enumerate(name):
        if c == '<':
            depth += 1
        elif c == '>' and depth:
            depth -= 1
        elif depth == 0 and (name.startswith(' (', i) or name.startswith(' - ', i) or name.startswith(' -- ', i)
                             or (c == ':' and name.startswith(': ', i))):
            return name[:i].strip()
    return name.strip()


def flat(s):
    return re.sub(r'\W', '_', s)


def last_component(name, marker=False):
    s = clean_marker(name) if marker else name
    s = re.sub(r'\s+const$', '', s.strip())
    if not s.endswith('operator()'):
        s = strip_tail_group(s, '(', ')')
    if 'operator' in s:
        s = s[s.rfind('operator'):].replace(' ', '')
        return strip_tail_group(s, '<', '>') if s.endswith('>') and not s.endswith('->') else s
    s = strip_tail_group(s, '<', '>')
    # the last top-level "::" outside template brackets
    depth, cut = 0, 0
    for i, c in enumerate(s):
        if c == '<':
            depth += 1
        elif c == '>':
            depth -= 1
        elif c == ':' and depth == 0 and s[i:i + 2] == '::':
            cut = i + 2
    s = s[cut:]
    if ' ' in s and not s.startswith('~'):
        s = s.split()[-1]
    s = s.lstrip('*&~')
    if not marker and s.endswith('__c'):     # name__c: the const overload (dpl.h naming)
        s = s[:-3]
    return s


def drop_return_type(s):
    # "void hamster::X<a, b>" -> "hamster::X<a, b>": cut at the last space outside template brackets
    depth, cut = 0, 0
    for i, c in enumerate(s):
        if c in '<(':
            depth += 1
        elif c in '>)':
            depth -= 1
        elif c == ' ' and depth == 0:
            cut = i + 1
    return s[cut:].lstrip('*&')


def split_qual(s):
    # "A::B<x>::m" -> ("A::B<x>", "m"), splitting at the last top-level "::"
    depth, cut = 0, -1
    for i, c in enumerate(s):
        if c in '<(':
            depth += 1
        elif c in '>)':
            depth -= 1
        elif c == ':' and depth == 0 and s[i:i + 2] == '::':
            cut = i
    return (s[:cut], s[cut + 2:]) if cut >= 0 else ('', s)


def names_match(dwarf_name, marker_name, ps2=None):
    if ps2 is not None and ('0x%x' % ps2) in dwarf_name:      # si_0xADDR: static initialiser named after its address
        return True
    # constructors/destructors of flattened template classes: compare the flattened class names
    dc, dm = split_qual(strip_tail_group(re.sub(r'\s+const$', '', dwarf_name.strip()), '(', ')'))
    mc, mm = split_qual(strip_tail_group(clean_marker(marker_name), '(', ')'))
    if dc and mc and flat(dc) == flat(drop_return_type(mc)):
        if dm == mm or (dm.lstrip('~') == dc.split('::')[-1] and dm.startswith('~') == mm.startswith('~')):
            return True
    L = last_component(dwarf_name)
    M = last_component(marker_name, marker=True)
    if not L or not M:
        return False
    if M.startswith(L + '__'):     # gcc2-mangled marker name: Initialise__23CLifeInstance_Character...
        return True
    if L == M or L.endswith('__' + M) or M.endswith('__' + L) or M.endswith('::' + L):
        return True
    # flattened free functions / operators in namespaces: ri::operator* -> ri__operator_
    fm, fl = flat(strip_tail_group(clean_marker(marker_name), '(', ')')), flat(L)
    return fm == fl or fm.endswith('_' + fl)


def symbols(binary):
    out = subprocess.run(['llvm-nm', '-n', '-S', '--defined-only', binary], capture_output=True, text=True,
                         check=True).stdout
    addrs, sizes, names = [], [], []
    for line in out.splitlines():
        parts = line.split(None, 3)
        if len(parts) == 4 and parts[2] in 'tTwW':
            addrs.append(int(parts[0], 16)); sizes.append(int(parts[1], 16)); names.append(parts[3])
        elif len(parts) == 3 and parts[1] in 'tTwW':
            addrs.append(int(parts[0], 16)); sizes.append(0); names.append(parts[2])
    return addrs, sizes, names


def symbolize(binary, addrs):
    res = {}
    if not addrs:
        return res
    inp = ''.join('0x%x\n' % a for a in addrs)
    out = subprocess.run(['llvm-symbolizer', '--obj=' + binary, '--output-style=JSON', '--no-inlines', '--demangle'],
                         input=inp, capture_output=True, text=True, check=True).stdout
    for line in out.splitlines():
        line = line.strip()
        if not line:
            continue
        d = json.loads(line)
        a = int(d['Address'], 16)
        sym = (d.get('Symbol') or [{}])[0]
        res[a] = (sym.get('FunctionName', ''), sym.get('FileName', ''), sym.get('StartLine', 0) or sym.get('Line', 0))
    return res


def report(a):
    calls, frames, fnmap = {}, {}, {}
    header = ''
    with open(a.cov) as f:
        for line in f:
            if line.startswith('#'):
                header = line.strip()
                continue
            p = line.split()
            if p[0] == 'C':
                k = int(p[1], 16)
                calls[k] = calls.get(k, 0) + int(p[2])
                frames[k] = min(frames.get(k, 1 << 62), int(p[3]))
            elif p[0] == 'F':
                fnmap.setdefault(int(p[1], 16), int(p[2], 16))
    sa, ss, sn = symbols(a.bin)
    # retaddr -> containing function start
    fcalls, fframe = defaultdict(int), {}
    nosym = []
    for k, c in calls.items():
        i = bisect.bisect_right(sa, k) - 1
        if i < 0 or (ss[i] and k >= sa[i] + ss[i]):
            nosym.append((k, c))
            continue
        st = sa[i]
        fcalls[st] += c
        fframe[st] = min(fframe.get(st, 1 << 62), frames[k])
    symname = {}
    for i, s in enumerate(sa):
        symname.setdefault(s, sn[i])
    per_file, by_ps2 = load_markers(ticked_files())
    sym = symbolize(a.bin, sorted(fcalls))
    rows = defaultdict(lambda: [0, 1 << 62, '', ''])   # ps2 -> [calls, first_frame, name, file]
    unmapped = []
    for st, c in fcalls.items():
        fn, file, line = sym.get(st, ('', '', 0))
        file = os.path.normpath(file) if file else ''
        fr = fframe[st]
        rel = file[len(SRC):] if file.startswith(SRC) else None
        ps2 = fnmap.get(st)
        if ps2 is not None:
            name, mrel = by_ps2.get(ps2, (fn or symname.get(st, '?'), rel or ''))
            how = 'dpl_all_fns'
        else:
            if rel is None:
                unmapped.append((c, fr, '%x' % st, fn or symname.get(st, '?'),
                                 'not in src/ (%s:%s)' % (os.path.relpath(file, ROOT) if file else '?', line)))
                continue
            marks = per_file.get(rel)
            if marks is None:
                unmapped.append((c, fr, '%x' % st, fn, 'src file not ticked (%s)' % rel))
                continue
            lines = [m[0] for m in marks]
            j = bisect.bisect_right(lines, line) - 1
            if j < 0:
                unmapped.append((c, fr, '%x' % st, fn, 'no marker before %s:%d (file-level helper)' % (rel, line)))
                continue
            ml, ps2, name = marks[j]
            if not names_match(fn, name, ps2):
                unmapped.append((c, fr, '%x' % st, fn,
                                 'helper in %s:%d (nearest marker 0x%x %s does not match)' % (rel, line, ps2, name)))
                continue
            mrel = rel
        r = rows[ps2]
        r[0] += c
        r[1] = min(r[1], fr)
        r[2] = name
        r[3] = mrel
    with open(a.out, 'w') as f:
        f.write('ps2_addr\tname\tsrc_file\tcalls\tfirst_frame\n')
        for ps2, r in sorted(rows.items(), key=lambda kv: (-kv[1][0], kv[0])):
            f.write('0x%x\t%s\t%s\t%d\t%d\n' % (ps2, r[2], r[3], r[0], r[1]))
    with open(a.unmapped, 'w') as f:
        f.write('# %s\n# calls\tfirst_frame\tnative\tfunction\treason\n' % header)
        for u in sorted(unmapped, key=lambda u: -u[0]):
            f.write('%d\t%d\t%s\t%s\t%s\n' % u)
        for k, c in nosym:
            f.write('%d\t-\t%x\t?\tno symbol contains the address\n' % (c, k))
    total = sum(len(v) for v in per_file.values())
    print('%s: %d PS2 functions executed (of %d markers in ticked files), %d unmapped native functions'
          % (a.out, len(rows), total, len(unmapped) + len(nosym)), file=sys.stderr)


def merge(a):
    rows = {}
    unm = []
    for spec in a.inputs:
        tag, rest = spec.split('=', 1)
        tsv, _, un = rest.partition(':')
        with open(tsv) as f:
            next(f)
            for line in f:
                ps2, name, rel, c, fr = line.rstrip('\n').split('\t')
                r = rows.setdefault(ps2, [name, rel, 0, 1 << 62, []])
                r[2] += int(c)
                r[3] = min(r[3], int(fr))
                r[4].append(tag)
        if un:
            with open(un) as f:
                for line in f:
                    if not line.startswith('#'):
                        unm.append(tag + '\t' + line)
    with open(a.out, 'w') as f:
        f.write('ps2_addr\tname\tsrc_file\tcalls\tfirst_frame\tscenarios\n')
        for ps2, r in sorted(rows.items(), key=lambda kv: (-kv[1][2], kv[0])):
            f.write('%s\t%s\t%s\t%d\t%d\t%s\n' % (ps2, r[0], r[1], r[2], r[3], ','.join(r[4])))
    if a.unmapped:
        with open(a.unmapped, 'w') as f:
            f.write('# scenario\tcalls\tfirst_frame\tnative\tfunction\treason\n')
            f.writelines(unm)
    print('%s: %d PS2 functions' % (a.out, len(rows)), file=sys.stderr)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sp = ap.add_subparsers(dest='cmd', required=True)
    r = sp.add_parser('report')
    r.add_argument('--bin', required=True)
    r.add_argument('--cov', required=True)
    r.add_argument('--out', required=True)
    r.add_argument('--unmapped', required=True)
    m = sp.add_parser('merge')
    m.add_argument('--out', required=True)
    m.add_argument('--unmapped')
    m.add_argument('inputs', nargs='+')
    a = ap.parse_args()
    report(a) if a.cmd == 'report' else merge(a)


if __name__ == '__main__':
    main()
