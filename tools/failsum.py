"""Group autoport difftest FAILs (work/autoport/difftest.tsv) into causes. Usage: failsum.py [-v CAUSE]"""
import collections, csv, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SIG = {"4": "SIGILL", "6": "abort", "8": "SIGFPE", "11": "segfault", "14": "hang (alarm)"}


def cause(d):
    m = re.search(r"port crash (\d+)", d)
    if m:
        return "crash: " + SIG.get(m.group(1), "signal " + m.group(1))
    m = re.search(r"(\S+): PS2 (\S+)\s+port (\S+)", d)
    if not m:
        return "other"
    path, a, b = m.groups()
    if b == "0xffffffff" and a.startswith("0x"):
        return "noise: pointer the harness can't map"
    if re.fullmatch(r"0x[0-9a-f]{1,3}", a) and re.fullmatch(r"0x[0-9a-f]{1,3}", b):
        return "noise: field offset of a null pointer"
    try:
        x, y = float(a), float(b)
        if x == x and y == y and abs(x - y) <= 1e-4 * max(abs(x), abs(y), 1e-30):
            return "float: last-bits difference (PS2 FPU rounding)"
        if "." in a or "." in b or "e" in a or "nan" in a + b or "inf" in a + b:
            return "float: value differs"
        return ("return" if path.startswith("return") else "state") + ": integer differs"
    except ValueError:
        pass
    if path.startswith("call"):
        return "call sequence/argument differs"
    if "<bytes>" in path:
        return "state: raw bytes differ"
    return "state: pointer/other differs"


def main():
    rows = [r for r in csv.DictReader(open(os.path.join(ROOT, "work/autoport/difftest.tsv")), delimiter="\t")
            if r["verdict"] == "FAIL"]
    by = collections.defaultdict(list)
    for r in rows:
        by[cause(r["detail"])].append(r)
    if len(sys.argv) > 2 and sys.argv[1] == "-v":
        for r in by[sys.argv[2]]:
            print(f'{r["file"]} {r["addr"]}  {r["detail"][:160]}')
        return
    for k, v in sorted(by.items(), key=lambda x: -len(x[1])):
        print(f"{len(v):5}  {k}")
    print(f"{len(rows):5}  total FAIL")


main()
