#!/usr/bin/env python3
"""Real-input behaviour tests: replay recorded inputs (pc/build-rec, DPL_PC_RECORD) through the tester.

  realtest.py replay --rec DIR --out OUTDIR [--jobs 3] [--timeout 120] [--only-files F1,F2]
  realtest.py plan --merge PLAN [PLAN ...] --out PLANFILE
  realtest.py parse LOG                 # debug: print what replay would extract from one difftest log

replay: DIR holds <ps2addr>.rec files. Each address is mapped to its src file (port/test/gen/layout.json), and
`difftest FILE --replay DIR --plan OUTDIR/plans/<file>.txt` runs once per file (at most --jobs at once, each with a
wall timeout). Outputs: OUTDIR/logs/<file>.txt (full difftest output), OUTDIR/plan.txt (merged plans),
OUTDIR/report.tsv (addr name file verdict trials detail), OUTDIR/summary.md.
Verdicts: PASS FAIL UNTESTED TIMEOUT ERROR (plus whatever else difftest prints: STUB, PS2-ONLY, SAME...).
Functions of a tested file without a .rec file come back `UNTESTED ...: no recorded samples`: they are reported,
but counted apart in the summary.

plan: merges plan files ("<hexaddr> <global idx>..." lines) per address, union of indices, one line per address
(sorted), for DPL_PC_RECORD=@PLANFILE.
"""
import argparse, json, os, re, signal, subprocess, sys, threading, time
from collections import Counter, OrderedDict, defaultdict
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
DIFFTEST = os.path.join(ROOT, 'tools', 'difftest-rs', 'target', 'release', 'difftest')
LAYOUT = os.path.join(ROOT, 'port', 'test', 'gen', 'layout.json')
NO_SAMPLES = 'no recorded samples'

# "PASS     0x37efb0 Name (20 trials)", "FAIL     0x100e58 Name  (18 failing trial(s); first: trial 1)",
# "UNTESTED 0x37f538 Name: reason (x1)"
HEAD = re.compile(r'^([A-Z][A-Z0-9-]*)\s+0x([0-9a-fA-F]+)\s+(.*)$')


def sanitise(path):
    return re.sub(r'[^A-Za-z0-9._-]', '_', path.replace('/', '__'))


def parse_output(text):
    """difftest output -> OrderedDict addr(int) -> dict(verdict, name, trials, detail, diffs[])."""
    res = OrderedDict()
    cur = None
    result_line = None
    for line in text.splitlines():
        if line.startswith('RESULT'):
            result_line = line.strip()
            cur = None
            continue
        m = HEAD.match(line)
        if m:
            verdict, addr, rest = m.group(1), int(m.group(2), 16), m.group(3).rstrip()
            name, trials, detail = rest, '', ''
            t = re.search(r'\s*\((\d+) (?:failing )?trial(?:\(s\)|s)?\b', rest) if verdict in ('PASS', 'FAIL') else None
            if t:
                name, trials = rest[:t.start()], t.group(1)
                inner = rest[t.end():].strip()
                if inner.endswith(')'):
                    inner = inner[:-1]
                detail = inner.lstrip(',;').strip()
                if verdict == 'FAIL':
                    detail = ''       # filled with the first diff line below
            elif ': ' in rest:
                name, _, detail = rest.partition(': ')
                detail = re.sub(r'\s*\(x\d+\)$', '', detail)
            cur = {'verdict': verdict, 'name': name.strip(), 'trials': trials, 'detail': detail.strip(),
                   'diffs': [], 'in_inputs': False}
            res[addr] = cur
            continue
        if cur is not None and line.startswith((' ', '\t')) and line.strip():
            s = line.strip()
            if s.startswith('inputs of that trial'):
                cur['in_inputs'] = True
            elif not cur['in_inputs']:
                cur['diffs'].append(s)
    for r in res.values():
        if r['verdict'] == 'FAIL' and not r['detail']:
            r['detail'] = r['diffs'][0] if r['diffs'] else ''
        del r['in_inputs']
    return res, result_line


def rec_addrs(rec_dir):
    out = []
    for fn in os.listdir(rec_dir):
        m = re.match(r'^([0-9a-fA-F]+)\.rec(?:\.gz)?$', fn)
        if m:
            out.append(int(m.group(1), 16))
    return sorted(out)


def run_file(path, rec_dir, outdir, timeout, lock, progress):
    san = sanitise(path)
    log = os.path.join(outdir, 'logs', san + '.txt')
    plan = os.path.join(outdir, 'plans', san + '.txt')
    if os.path.exists(plan):
        os.remove(plan)
    cmd = [DIFFTEST, path, '--replay', rec_dir, '--plan', plan]
    t0 = time.time()
    status = 'ok'
    # own process group: on timeout the whole tree (difftest and anything it started) is killed
    p = subprocess.Popen(cmd, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, start_new_session=True)
    try:
        out, _ = p.communicate(timeout=timeout)
        rc = p.returncode
    except subprocess.TimeoutExpired:
        try:
            os.killpg(p.pid, signal.SIGKILL)
        except ProcessLookupError:
            pass
        out, _ = p.communicate()
        out = (out or b'') + b'\n[realtest] TIMEOUT after %ds\n' % timeout
        rc = None
        status = 'timeout'
    text = out.decode('utf-8', 'replace')
    dt = time.time() - t0
    with open(log, 'w') as f:
        f.write('$ %s\n' % ' '.join(cmd))
        f.write(text)
        f.write('\n[realtest] rc=%s wall=%.1fs\n' % (rc, dt))
    parsed, result_line = parse_output(text)
    if status == 'ok' and result_line is None:
        status = 'error'
    with lock:
        progress[0] += 1
        print('[%d/%d] %-8s %5.1fs %s' % (progress[0], progress[1], status if status != 'ok' else 'done', dt, path),
              file=sys.stderr, flush=True)
    return {'file': path, 'status': status, 'rc': rc, 'parsed': parsed, 'result': result_line, 'wall': dt,
            'log': os.path.relpath(log, outdir), 'tail': text.strip().splitlines()[-3:] if text.strip() else []}


def replay(a):
    rec_dir = os.path.abspath(a.rec)
    outdir = os.path.abspath(a.out)
    os.makedirs(os.path.join(outdir, 'logs'), exist_ok=True)
    os.makedirs(os.path.join(outdir, 'plans'), exist_ok=True)
    with open(LAYOUT) as f:
        funcs = json.load(f)['funcs']
    addrs = rec_addrs(rec_dir)
    by_file = defaultdict(list)
    rows = []          # (addr, name, file, verdict, trials, detail)
    for ad in addrs:
        fi = funcs.get('%x' % ad)
        if not fi or not fi.get('file'):
            rows.append((ad, fi.get('name', '?') if fi else '?', '', 'ERROR', '', 'address not in layout.json'))
            continue
        f = fi['file']
        # "(no file)" (the physics engine) and sce/unknown/ (template headers) functions are ported in their
        # port file (layout "pfile"): difftest tests them there, as in random mode
        pf = fi.get('pfile')
        if pf and (f == '(no file)' or f.startswith('sce/')) and os.path.exists(os.path.join(ROOT, 'src', pf)):
            f = pf
        by_file[f].append(ad)
    if a.only_files:
        keep = set(x.strip() for x in a.only_files.split(',') if x.strip())
        by_file = {k: v for k, v in by_file.items() if k in keep}
    files = sorted(by_file)
    print('realtest: %d recorded addresses, %d files, jobs=%d timeout=%ds'
          % (len(addrs), len(files), a.jobs, a.timeout), file=sys.stderr)
    lock = threading.Lock()
    progress = [0, len(files)]
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as ex:
        results = list(ex.map(lambda p: run_file(p, rec_dir, outdir, a.timeout, lock, progress), files))

    bad_files = []
    fails = []
    for r in results:
        recorded = set(by_file[r['file']])
        parsed = r['parsed']
        if r['status'] != 'ok':
            bad_files.append(r)
        for ad, p in parsed.items():
            rows.append((ad, p['name'], r['file'], p['verdict'], p['trials'], p['detail']))
            if p['verdict'] == 'FAIL':
                fails.append((ad, p['name'], r['file'], p['diffs'][:3], p['trials']))
        for ad in sorted(recorded - set(parsed)):
            fi = funcs.get('%x' % ad, {})
            if r['status'] == 'timeout':
                v, d = 'TIMEOUT', 'file timed out after %ds' % a.timeout
            elif r['status'] == 'error':
                v, d = 'ERROR', 'difftest: ' + (' | '.join(r['tail']) or 'no output (rc=%s)' % r['rc'])
            else:
                v, d = 'ERROR', 'recorded but not in difftest output'
            rows.append((ad, fi.get('name', '?'), r['file'], v, '', d))

    # merged plan
    plan_files = [os.path.join(outdir, 'plans', f) for f in sorted(os.listdir(os.path.join(outdir, 'plans')))]
    merge_plans(plan_files, os.path.join(outdir, 'plan.txt'))

    rows.sort(key=lambda r: (r[2], r[0]))
    with open(os.path.join(outdir, 'report.tsv'), 'w') as f:
        f.write('addr\tname\tfile\tverdict\ttrials\tdetail\n')
        for ad, name, fi, v, t, d in rows:
            f.write('0x%x\t%s\t%s\t%s\t%s\t%s\n' % (ad, name, fi, v, t, d.replace('\t', ' ')))

    def is_nosample(r):
        return r[3] == 'UNTESTED' and NO_SAMPLES in r[5]
    cnt = Counter('UNTESTED (no recorded samples)' if is_nosample(r) else r[3] for r in rows)
    untested = Counter(re.sub(r'0x[0-9a-fA-F]+', '0x…', r[5]) for r in rows if r[3] == 'UNTESTED' and not is_nosample(r))
    L = ['# Real-input replay', '',
         'recordings: `%s`  files: %d  recorded functions: %d  jobs: %d  timeout: %ds' %
         (rec_dir, len(files), len(addrs), a.jobs, a.timeout), '',
         '## Totals', '', '| verdict | functions |', '|---|---|']
    order = ['PASS', 'FAIL', 'UNTESTED', 'TIMEOUT', 'ERROR', 'UNTESTED (no recorded samples)']
    for k in order + sorted(set(cnt) - set(order)):
        if k in cnt:
            L.append('| %s | %d |' % (k, cnt[k]))
    L += ['', '## FAIL (%d)' % len(fails), '']
    for ad, name, fi, diffs, t in fails:
        L.append('- `0x%x` %s (`%s`, %s failing trials)' % (ad, name, fi, t or '?'))
        for d in diffs:
            L.append('    - `%s`' % d)
    L += ['', '## UNTESTED reasons (top 20; no-sample ones excluded)', '']
    for reason, n in untested.most_common(20):
        L.append('- %d × %s' % (n, reason))
    L += ['', '## Files that timed out or errored (%d)' % len(bad_files), '']
    for r in bad_files:
        L.append('- `%s`: %s (rc=%s, %.0fs) log `%s`' % (r['file'], r['status'].upper(), r['rc'], r['wall'], r['log']))
    with open(os.path.join(outdir, 'summary.md'), 'w') as f:
        f.write('\n'.join(L) + '\n')
    print('\n'.join(L[L.index('## Totals'):L.index('## FAIL (%d)' % len(fails))]), file=sys.stderr)
    print('realtest: wrote %s/report.tsv, summary.md, plan.txt, logs/' % outdir, file=sys.stderr)


def merge_plans(paths, out):
    plan = defaultdict(set)
    for p in paths:
        if not os.path.exists(p):
            continue
        with open(p) as f:
            for line in f:
                t = line.split()
                if not t:
                    continue
                ad = int(t[0], 16)
                plan[ad].update(int(x) for x in t[1:])
    with open(out, 'w') as f:
        for ad in sorted(plan):
            f.write('%x%s\n' % (ad, ''.join(' %d' % g for g in sorted(plan[ad]))))
    return len(plan)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sp = ap.add_subparsers(dest='cmd', required=True)
    r = sp.add_parser('replay')
    r.add_argument('--rec', required=True)
    r.add_argument('--out', required=True)
    r.add_argument('--jobs', type=int, default=3)
    r.add_argument('--timeout', type=int, default=120)
    r.add_argument('--only-files')
    p = sp.add_parser('plan')
    p.add_argument('--merge', nargs='+', required=True)
    p.add_argument('--out', required=True)
    q = sp.add_parser('parse')
    q.add_argument('log')
    a = ap.parse_args()
    if a.cmd == 'replay':
        replay(a)
    elif a.cmd == 'plan':
        n = merge_plans(a.merge, a.out)
        print('realtest: %d addresses -> %s' % (n, a.out), file=sys.stderr)
    else:
        with open(a.log, errors='replace') as f:
            parsed, res = parse_output(f.read())
        for ad, x in parsed.items():
            print('0x%x\t%s\t%s\t%s\t%s' % (ad, x['verdict'], x['name'], x['trials'], x['detail']))
            for d in x['diffs'][:3]:
                print('\t\t' + d)
        print(res)


if __name__ == '__main__':
    main()
