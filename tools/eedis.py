"""Decode the PS2 Emotion Engine (R5900) instructions llvm-objdump prints as <unknown>:
128-bit lq/sq, MMI (madd1, pcpyld, paddw...), EE float ops (adda.s, madd.s...), VU0 macro mode (COP2:
vadd, vmul, qmtc2, vcallms...), 3-operand mult, 64-bit shifts, movz/movn. Used by `agent.py asm`.
Each decode is the mnemonic plus a short `# meaning` for the uncommon ones."""

R = {0: "$zero", 29: "$sp", 31: "$ra"}


def r(n):
    return R.get(n, f"${n}")


XYZW = "xyzw"


def dest(d):
    return "".join(XYZW[k] for k in range(4) if d & (8 >> k)) or "-"


SPECIAL = {
    0x00: "sll", 0x02: "srl", 0x03: "sra", 0x04: "sllv", 0x06: "srlv", 0x07: "srav", 0x08: "jr", 0x09: "jalr",
    0x0A: "movz", 0x0B: "movn", 0x0C: "syscall", 0x0D: "break", 0x0F: "sync", 0x10: "mfhi", 0x11: "mthi",
    0x12: "mflo", 0x13: "mtlo", 0x14: "dsllv", 0x16: "dsrlv", 0x17: "dsrav", 0x18: "mult", 0x19: "multu",
    0x1A: "div", 0x1B: "divu", 0x20: "add", 0x21: "addu", 0x22: "sub", 0x23: "subu", 0x24: "and", 0x25: "or",
    0x26: "xor", 0x27: "nor", 0x28: "mfsa", 0x29: "mtsa", 0x2A: "slt", 0x2B: "sltu", 0x2C: "dadd", 0x2D: "daddu",
    0x2E: "dsub", 0x2F: "dsubu", 0x38: "dsll", 0x3A: "dsrl", 0x3B: "dsra", 0x3C: "dsll32", 0x3E: "dsrl32",
    0x3F: "dsra32"}

MMI = {0x00: "madd", 0x01: "maddu", 0x04: "plzcw", 0x10: "mfhi1", 0x11: "mthi1", 0x12: "mflo1", 0x13: "mtlo1",
       0x18: "mult1", 0x19: "multu1", 0x1A: "div1", 0x1B: "divu1", 0x20: "madd1", 0x21: "maddu1",
       0x30: "pmfhl", 0x31: "pmthl", 0x34: "psllh", 0x36: "psrlh", 0x37: "psrah", 0x3C: "psllw", 0x3E: "psrlw",
       0x3F: "psraw"}
MMI0 = ["paddw", "psubw", "pcgtw", "pmaxw", "paddh", "psubh", "pcgth", "pmaxh", "paddb", "psubb", "pcgtb", None,
        None, None, None, None, "paddsw", "psubsw", "pextlw", "ppacw", "paddsh", "psubsh", "pextlh", "ppach",
        "paddsb", "psubsb", "pextlb", "ppacb", None, None, "pext5", "ppac5"]
MMI1 = [None, "pabsw", "pceqw", "pminw", "padsbh", "pabsh", "pceqh", "pminh", None, None, "pceqb", None, None, None,
        None, None, "padduw", "psubuw", "pextuw", None, "padduh", "psubuh", "pextuh", None, "paddub", "psubub",
        "pextub", "qfsrv", None, None, None, None]
MMI2 = ["pmaddw", None, "psllvw", "psrlvw", "pmsubw", None, None, None, "pmfhi", "pmflo", "pinth", None, "pmultw",
        "pdivw", "pcpyld", None, "pmaddh", "phmadh", "pand", "pxor", "pmsubh", "phmsbh", None, None, None, None,
        "pexeh", "prevh", "pmulth", "pdivbw", "pexew", "prot3w"]
MMI3 = ["pmadduw", None, None, "psravw", None, None, None, None, "pmthi", "pmtlo", "pinteh", None, "pmultuw",
        "pdivuw", "pcpyud", None, None, None, "por", "pnor", None, None, None, None, None, None, "pexch", "pcpyh",
        None, None, "pexcw", None]

FPU_S = {0x00: "add.s", 0x01: "sub.s", 0x02: "mul.s", 0x03: "div.s", 0x04: "sqrt.s", 0x05: "abs.s", 0x06: "mov.s",
         0x07: "neg.s", 0x16: "rsqrt.s", 0x18: "adda.s", 0x19: "suba.s", 0x1A: "mula.s", 0x1C: "madd.s",
         0x1D: "msub.s", 0x1E: "madda.s", 0x1F: "msuba.s", 0x24: "cvt.w.s", 0x28: "max.s", 0x29: "min.s",
         0x30: "c.f.s", 0x32: "c.eq.s", 0x34: "c.lt.s", 0x36: "c.le.s"}

VU_UP = {0x1C: "mulq", 0x1D: "maxi", 0x1E: "muli", 0x1F: "minii", 0x20: "addq", 0x21: "maddq", 0x22: "addi",
         0x23: "maddi", 0x24: "subq", 0x25: "msubq", 0x26: "subi", 0x27: "msubi", 0x28: "add", 0x29: "madd",
         0x2A: "mul", 0x2B: "max", 0x2C: "sub", 0x2D: "msub", 0x2E: "opmsub", 0x2F: "mini"}
VU_SP2 = {0x10: "itof0", 0x11: "itof4", 0x12: "itof12", 0x13: "itof15", 0x14: "ftoi0", 0x15: "ftoi4",
          0x16: "ftoi12", 0x17: "ftoi15", 0x1C: "mulaq", 0x1D: "abs", 0x1E: "mulai", 0x1F: "clip", 0x20: "addaq",
          0x21: "maddaq", 0x22: "addai", 0x23: "maddai", 0x24: "subaq", 0x25: "msubaq", 0x26: "subai",
          0x27: "msubai", 0x28: "adda", 0x29: "madda", 0x2A: "mula", 0x2C: "suba", 0x2D: "msuba", 0x2E: "opmula",
          0x2F: "nop", 0x30: "move", 0x31: "mr32", 0x34: "lqi", 0x35: "sqi", 0x36: "lqd", 0x37: "sqd",
          0x38: "div", 0x39: "sqrt", 0x3A: "rsqrt", 0x3B: "waitq", 0x3C: "mtir", 0x3D: "mfir", 0x3E: "ilwr",
          0x3F: "iswr", 0x40: "rnext", 0x41: "rget", 0x42: "rinit", 0x43: "rxor"}
VU_ACC_BC = ["adda", "suba", "madda", "msuba", "itof?", "ftoi?", "mula", "mula"]


def cop2(w):
    rs, rt, rd = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    if rs == 1:
        return f"qmfc2{'.i' if w & 1 else ''} {r(rt)}, $vf{rd}   # 128-bit VU0 vf{rd} -> GPR"
    if rs == 2:
        return f"cfc2{'.i' if w & 1 else ''} {r(rt)}, $vi{rd}   # VU0 integer/control reg -> GPR"
    if rs == 5:
        return f"qmtc2{'.i' if w & 1 else ''} {r(rt)}, $vf{rd}   # 128-bit GPR -> VU0 vf{rd}"
    if rs == 6:
        return f"ctc2{'.i' if w & 1 else ''} {r(rt)}, $vi{rd}   # GPR -> VU0 integer/control reg"
    if rs == 8:
        return f"bc2{'tf'[not (rt & 1)]}{'l' if rt & 2 else ''} {(w & 0xFFFF) << 2}   # VU0 busy test (never busy here)"
    if rs < 0x10:
        return None
    d, ft, fs, fd, fu = (w >> 21) & 15, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63
    if fu == 0x38:
        return f"vcallms 0x{((w >> 6) & 0x7FFF) * 8:x}   # run VU0 microprogram (0x478 sin, 0x530 cos: vu0_math.h)"
    if fu == 0x39:
        return "vcallmsr $vi27   # run VU0 microprogram at CMSAR0"
    if fu < 0x1C:
        nm = ["add", "sub", "madd", "msub", "max", "mini", "mul"][fu >> 2] if fu < 0x1C else "?"
        bc = XYZW[fu & 3]
        return f"v{nm}{bc}.{dest(d)} $vf{fd}, $vf{fs}, $vf{ft}{bc}"
    if fu < 0x3C:
        return f"v{VU_UP.get(fu, '?')}.{dest(d)} $vf{fd}, $vf{fs}, $vf{ft}" + \
            ("" if fu >= 0x28 else ("   # ...Q" if fu in (0x1C, 0x20, 0x21, 0x24, 0x25) else "   # ...I"))
    op = (w & 3) | ((w >> 4) & 0x7C)
    if op < 0x10 or (0x18 <= op < 0x1C):
        bc = XYZW[op & 3]
        nm = VU_ACC_BC[op >> 2] if op < 0x10 else "mula"
        return f"v{nm}{bc}.{dest(d)} ACC, $vf{fs}, $vf{ft}{bc}"
    nm = VU_SP2.get(op)
    if nm is None:
        return None
    fsf, ftf = XYZW[(w >> 21) & 3], XYZW[(w >> 23) & 3]
    if nm in ("div", "rsqrt"):
        return f"v{nm} Q, $vf{fs}{fsf}, $vf{ft}{ftf}"
    if nm == "sqrt":
        return f"vsqrt Q, $vf{ft}{ftf}"
    if nm == "waitq" or nm == "nop":
        return f"v{nm}"
    if nm == "mtir":
        return f"vmtir $vi{ft}, $vf{fs}{fsf}"
    if nm == "mfir":
        return f"vmfir.{dest(d)} $vf{ft}, $vi{fs}"
    if nm in ("ilwr", "iswr"):
        return f"v{nm}.{dest(d)} $vi{ft}, ($vi{fs})"
    if nm in ("lqi", "lqd"):
        return f"v{nm}.{dest(d)} $vf{ft}, ($vi{fs}{'++' if nm == 'lqi' else '--'})"
    if nm in ("sqi", "sqd"):
        return f"v{nm}.{dest(d)} $vf{fs}, ($vi{ft}{'++' if nm == 'sqi' else '--'})"
    if nm in ("rnext", "rget"):
        return f"v{nm}.{dest(d)} $vf{ft}, R"
    if nm in ("rinit", "rxor"):
        return f"v{nm} R, $vf{fs}{fsf}"
    if nm.startswith(("itof", "ftoi", "abs", "move", "mr32")):
        return f"v{nm}.{dest(d)} $vf{ft}, $vf{fs}"
    if nm == "clip":
        return f"vclipw.xyz $vf{fs}, $vf{ft}w"
    return f"v{nm}.{dest(d)} ACC, $vf{fs}, $vf{ft}" + ("   # ...Q" if nm.endswith("q") else "   # ...I" if nm.endswith("i") else "")


def decode(w, pc):
    """Text for one EE instruction word (None: not decoded here)."""
    op = w >> 26
    rs, rt, rd, sa, fu = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63
    imm = w & 0xFFFF
    simm = imm - 0x10000 if imm & 0x8000 else imm
    if op == 0:
        nm = SPECIAL.get(fu)
        if nm is None:
            return None
        if w == 0:
            return "nop"
        if fu in (0x00, 0x02, 0x03, 0x38, 0x3A, 0x3B, 0x3C, 0x3E, 0x3F):
            return f"{nm} {r(rd)}, {r(rt)}, {sa}"
        if fu in (0x04, 0x06, 0x07, 0x14, 0x16, 0x17):
            return f"{nm} {r(rd)}, {r(rt)}, {r(rs)}"
        if fu in (0x18, 0x19):
            return f"{nm} {r(rd)}, {r(rs)}, {r(rt)}   # EE: LO = low 32 bits of rs*rt, HI = high; {r(rd)} = LO"
        if fu in (0x1A, 0x1B):
            return f"{nm} $zero, {r(rs)}, {r(rt)}   # LO = quotient, HI = remainder" + (" (unsigned)" if fu == 0x1B else "")
        if fu in (0x10, 0x12, 0x28):
            return f"{nm} {r(rd)}"
        if fu in (0x11, 0x13, 0x29, 0x08):
            return f"{nm} {r(rs)}"
        if fu in (0x0C, 0x0D, 0x0F):
            return nm
        if fu == 0x09:
            return f"jalr {r(rd)}, {r(rs)}"
        if fu == 0x0A:
            return f"movz {r(rd)}, {r(rs)}, {r(rt)}   # if ({r(rt)} == 0) {r(rd)} = {r(rs)}"
        if fu == 0x0B:
            return f"movn {r(rd)}, {r(rs)}, {r(rt)}   # if ({r(rt)} != 0) {r(rd)} = {r(rs)}"
        return f"{nm} {r(rd)}, {r(rs)}, {r(rt)}"
    if op == 1:
        if rt == 0x18:
            return f"mtsab {r(rs)}, {imm}   # SA = (rs ^ imm) & 15 bytes (for qfsrv)"
        if rt == 0x19:
            return f"mtsah {r(rs)}, {imm}   # SA = ((rs ^ imm) & 7) halfwords (for qfsrv)"
        names = {0: "bltz", 1: "bgez", 2: "bltzl", 3: "bgezl", 0x10: "bltzal", 0x11: "bgezal", 0x12: "bltzall",
                 0x13: "bgezall"}
        if rt in names:
            return f"{names[rt]} {r(rs)}, 0x{(pc + 4 + (simm << 2)) & 0xFFFFFFFF:x}"
        return None
    if op == 0x1C:
        if fu == 0x08:
            nm = MMI0[sa]
        elif fu == 0x28:
            nm = MMI1[sa]
        elif fu == 0x09:
            nm = MMI2[sa]
        elif fu == 0x29:
            nm = MMI3[sa]
        else:
            nm = MMI.get(fu)
            if nm in ("mfhi1", "mflo1"):
                return f"{nm} {r(rd)}"
            if nm in ("mthi1", "mtlo1"):
                return f"{nm} {r(rs)}"
            if nm in ("psllh", "psrlh", "psrah", "psllw", "psrlw", "psraw"):
                return f"{nm} {r(rd)}, {r(rt)}, {sa}   # 128-bit, per lane"
            if nm in ("mult1", "multu1", "madd", "maddu", "madd1", "maddu1"):
                return f"{nm} {r(rd)}, {r(rs)}, {r(rt)}   # second multiplier: HI1/LO1" if "1" in nm else \
                    f"{nm} {r(rd)}, {r(rs)}, {r(rt)}   # HI:LO += rs*rt; rd = LO"
            if nm in ("div1", "divu1"):
                return f"{nm} $zero, {r(rs)}, {r(rt)}   # LO1 = quotient, HI1 = remainder"
            if nm == "pmfhl":
                return f"pmfhl.{['lw', 'uw', 'slw', 'lh', 'sh'][sa] if sa < 5 else sa} {r(rd)}"
            if nm == "pmthl":
                return f"pmthl.lw {r(rs)}"
            if nm == "plzcw":
                return f"plzcw {r(rd)}, {r(rs)}"
        if nm is None:
            return None
        if nm in ("pmfhi", "pmflo"):
            return f"{nm} {r(rd)}   # 128-bit HI1:HI / LO1:LO"
        if nm in ("pmthi", "pmtlo"):
            return f"{nm} {r(rs)}"
        if nm in ("pcpyld", "pcpyud"):
            return f"{nm} {r(rd)}, {r(rs)}, {r(rt)}   # " + ("rd = {rs.lo64, rt.lo64} (rs high half)" if nm == "pcpyld"
                                                          else "rd = {rs.hi64 low, rt.hi64 high}")
        if nm in ("pexew", "prot3w", "pexeh", "prevh", "pexch", "pcpyh", "pexcw", "pabsw", "pabsh", "pext5", "ppac5"):
            return f"{nm} {r(rd)}, {r(rt)}   # 128-bit"
        return f"{nm} {r(rd)}, {r(rs)}, {r(rt)}   # 128-bit, per lane"
    if op in (0x1E, 0x1F):
        return f"{'lq' if op == 0x1E else 'sq'} {r(rt)}, {simm}({r(rs)})   # 128-bit, address & ~15"
    if op in (0x36, 0x3E):
        return f"{'lqc2' if op == 0x36 else 'sqc2'} $vf{rt}, {simm}({r(rs)})   # 128-bit VU0 register"
    if op in (0x37, 0x3F, 0x1A, 0x1B, 0x2C, 0x2D):
        nm = {0x37: "ld", 0x3F: "sd", 0x1A: "ldl", 0x1B: "ldr", 0x2C: "sdl", 0x2D: "sdr"}[op]
        return f"{nm} {r(rt)}, {simm}({r(rs)})"
    if op in (0x18, 0x19):
        return f"{'daddi' if op == 0x18 else 'daddiu'} {r(rt)}, {r(rs)}, {simm}"
    if op == 0x33:
        return "pref"
    if op == 0x2F:
        return "cache"
    if op == 0x11:
        if rs == 0x10:
            nm = FPU_S.get(fu)
            ft, fs, fd = rt, rd, sa
            if nm is None:
                return None
            if nm in ("adda.s", "suba.s", "mula.s", "madda.s", "msuba.s"):
                return f"{nm} $f{fs}, $f{ft}   # ACC = ..." if nm in ("adda.s", "suba.s", "mula.s") else \
                    f"{nm} $f{fs}, $f{ft}   # ACC {'+' if nm == 'madda.s' else '-'}= fs*ft"
            if nm in ("madd.s", "msub.s"):
                return f"{nm} $f{fd}, $f{fs}, $f{ft}   # fd = ACC {'+' if nm == 'madd.s' else '-'} fs*ft"
            if nm == "rsqrt.s":
                return f"rsqrt.s $f{fd}, $f{fs}, $f{ft}   # fd = fs / sqrt(ft)"
            if nm.startswith("c."):
                return f"{nm} $f{fs}, $f{ft}"
            if nm in ("sqrt.s",):
                return f"sqrt.s $f{fd}, $f{ft}"
            if nm in ("abs.s", "mov.s", "neg.s", "cvt.w.s"):
                return f"{nm} $f{fd}, $f{fs}"
            return f"{nm} $f{fd}, $f{fs}, $f{ft}"
        if rs == 0x14 and fu == 0x20:
            return f"cvt.s.w $f{sa}, $f{rd}"
        return None
    if op == 0x12:
        return cop2(w)
    if op == 0x10:
        if rs == 0:
            return f"mfc0 {r(rt)}, $cp0_{rd}"
        if rs == 4:
            return f"mtc0 {r(rt)}, $cp0_{rd}"
        if rs == 0x10:
            return {0x38: "ei", 0x39: "di", 0x18: "eret"}.get(fu, "cop0")
        return "cop0"
    return None
