"""Facts from the machine code that Ghidra's output loses. Deterministic; reads the ELF directly.
  work/autoport/vf0w.tsv   addr  first_pc  div|other   VU0 code reading vf0.w (1.0 on hardware, 0 in Ghidra)
  work/autoport/cvtw.tsv   addr  count                 cvt.w.s instructions (Ghidra shows them as BITCAST(int, x))"""
import csv, os, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
ELF = os.path.expanduser("~/Desktop/DPL/Driver - Parallel Lines (Feb 6, 2006 20/"
                         "Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)/SLES_535.56")
from elftools.elf.elffile import ELFFile                     # noqa: E402

BC_OPS = range(0x00, 0x1C)       # vaddbc..vmulbc: ft broadcast lane = fu & 3
FULL_OPS = {0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F}  # vadd vmadd vmul vmax vsub vmsub vopmsub vmini
QI_OPS = range(0x1C, 0x28)   # vmulq vmaxi vmuli vminii vaddq vmaddq vaddi vmaddi vsubq vmsubq vsubi vmsubi: fs only


def reads_vf0_w(w):
    """None, 'div' (vdiv/vrsqrt numerator vf0w: Ghidra prints 0.0 / x for 1.0 / x) or 'other'."""
    if w >> 26 != 0x12 or not (w >> 25) & 1:
        return None
    dest, ft, fs, fu = (w >> 21) & 15, (w >> 16) & 31, (w >> 11) & 31, w & 63
    if fu >= 0x3C:                                   # special2
        sub = ((w >> 6) & 31) << 2 | (fu & 3)
        fsf, ftf = (w >> 21) & 3, (w >> 23) & 3
        if sub in (0x38, 0x3A):                      # vdiv / vrsqrt  Q = fs.fsf / ft.ftf
            if fs == 0 and fsf == 3:
                return "other" if ft == 0 and ftf == 3 else "div"
            return "other" if ft == 0 and ftf == 3 else None
        if sub == 0x39:                              # vsqrt Q = sqrt(ft.ftf)
            return "other" if ft == 0 and ftf == 3 else None
        if sub == 0x30:                              # vmove
            return "other" if fs == 0 and dest & 1 else None
        if sub == 0x31:                              # vmr32: w <- fs.x, z <- fs.w
            return "other" if fs == 0 and dest & 2 else None
        if sub in (0x3C, 0x3D, 0x3E, 0x3F, 0x3B, 0x2F, 0x2E):
            return None
        return "other" if (fs == 0 or ft == 0) and dest & 1 else None
    if fu < 0x1C:                                    # bc ops: ft broadcast lane fu & 3
        if ft == 0 and (fu & 3) == 3:
            return "other"
        return "other" if fs == 0 and dest & 1 else None
    if fu in QI_OPS:
        return "other" if fs == 0 and dest & 1 else None
    if fu in FULL_OPS:
        if fu == 0x2C and fs == 0 and ft == 0:       # vsub vf0, vf0 = 0 either way
            return None
        return "other" if (fs == 0 or ft == 0) and dest & 1 else None
    return None


def main():
    elf = ELFFile(open(ELF, "rb"))
    seg = next(s for s in elf.iter_segments() if s["p_type"] == "PT_LOAD")
    base, data = seg["p_vaddr"], seg.data()
    out, cvt = [], []
    for r in csv.DictReader(open(os.path.join(ROOT, "work/round8/triage_functions.csv"))):
        a, n = int(r["address"], 16), int(r["size"])
        kinds, first, ncvt = set(), None, 0
        for i in range(0, n - 3, 4):
            w = struct.unpack_from("<I", data, a - base + i)[0]
            if w >> 26 == 0x11 and (w >> 21) & 31 == 0x10 and w & 63 == 0x24:     # cvt.w.s
                ncvt += 1
            k = reads_vf0_w(w)
            if k:
                kinds.add(k)
                first = first or a + i
        if kinds:
            out.append((a, first, "other" if "other" in kinds else "div"))
        if ncvt:
            cvt.append((a, ncvt))
    with open(os.path.join(ROOT, "work/autoport/cvtw.tsv"), "w") as f:
        for a, k in cvt:
            f.write(f"{a:x}\t{k}\n")
    with open(os.path.join(ROOT, "work/autoport/vf0w.tsv"), "w") as f:
        for a, pc, k in out:
            f.write(f"{a:x}\t{pc:x}\t{k}\n")
    print(len(out), "functions read vf0.w")


main()
