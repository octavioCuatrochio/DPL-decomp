#!/usr/bin/env python3
"""VU0/VU1 microcode disassembler for the PS2 ELF's .vutext (dev tool for the native renderer).

usage: vudis.py ELF START [END]      addresses are EE addresses inside .vutext (hex); labels from the ELF symtab.
Each line: EE address, VU micro memory address (bytes; the MPG load address + offset), upper | lower.
Branch targets are VU byte addresses; jr/jalr registers hold VU addresses / 8.
"""
import struct
import subprocess
import sys

DEST = lambda c: ''.join(ch for ch, b in zip('xyzw', (24, 23, 22, 21)) if (c >> b) & 1)
BC = 'xyzw'


def vf(n):
    return f'vf{n:02d}'


def vi(n):
    return f'vi{n:02d}'


def sext(v, bits):
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


def upper(c):
    op = c & 0x3f
    d = DEST(c)
    ft, fs, fd = (c >> 16) & 31, (c >> 11) & 31, (c >> 6) & 31
    flags = ''.join(f for f, b in (('[I]', 31), ('[E]', 30), ('[M]', 29), ('[D]', 28), ('[T]', 27)) if (c >> b) & 1)
    bc = BC[c & 3]
    names_bc = {0: 'add', 1: 'sub', 2: 'madd', 3: 'msub', 4: 'max', 5: 'mini', 6: 'mul'}
    if op < 0x1c:
        return f'{names_bc[op >> 2]}{bc}.{d} {vf(fd)}, {vf(fs)}, {vf(ft)}{bc}', flags
    simple = {0x1c: ('mulq', 'q'), 0x1d: ('maxi', 'i'), 0x1e: ('muli', 'i'), 0x1f: ('minii', 'i'), 0x20: ('addq', 'q'),
              0x21: ('maddq', 'q'), 0x22: ('addi', 'i'), 0x23: ('maddi', 'i'), 0x24: ('subq', 'q'), 0x25: ('msubq', 'q'),
              0x26: ('subi', 'i'), 0x27: ('msubi', 'i')}
    if op in simple:
        n, r = simple[op]
        return f'{n}.{d} {vf(fd)}, {vf(fs)}, {r}', flags
    three = {0x28: 'add', 0x29: 'madd', 0x2a: 'mul', 0x2b: 'max', 0x2c: 'sub', 0x2d: 'msub', 0x2e: 'opmsub', 0x2f: 'mini'}
    if op in three:
        return f'{three[op]}.{d} {vf(fd)}, {vf(fs)}, {vf(ft)}', flags
    if op >= 0x3c:
        sp = ((c >> 4) & 0x7c) | (c & 3)
        names_a = {0: 'adda', 1: 'suba', 2: 'madda', 3: 'msuba', 6: 'mula'}
        if sp < 0x10 or 0x18 <= sp < 0x1c:
            return f'{names_a[sp >> 2]}{BC[sp & 3]}.{d} ACC, {vf(fs)}, {vf(ft)}{BC[sp & 3]}', flags
        conv = {0x10: 'itof0', 0x11: 'itof4', 0x12: 'itof12', 0x13: 'itof15', 0x14: 'ftoi0', 0x15: 'ftoi4', 0x16: 'ftoi12',
                0x17: 'ftoi15'}
        if sp in conv:
            return f'{conv[sp]}.{d} {vf(ft)}, {vf(fs)}', flags
        acc_r = {0x1c: ('mulaq', 'q'), 0x1e: ('mulai', 'i'), 0x20: ('addaq', 'q'), 0x21: ('maddaq', 'q'), 0x22: ('addai', 'i'),
                 0x23: ('maddai', 'i'), 0x24: ('subaq', 'q'), 0x25: ('msubaq', 'q'), 0x26: ('subai', 'i'), 0x27: ('msubai', 'i')}
        if sp in acc_r:
            n, r = acc_r[sp]
            return f'{n}.{d} ACC, {vf(fs)}, {r}', flags
        if sp == 0x1d:
            return f'abs.{d} {vf(ft)}, {vf(fs)}', flags
        if sp == 0x1f:
            return f'clipw.xyz {vf(fs)}, {vf(ft)}w', flags
        acc3 = {0x28: 'adda', 0x29: 'madda', 0x2a: 'mula', 0x2c: 'suba', 0x2d: 'msuba', 0x2e: 'opmula'}
        if sp in acc3:
            return f'{acc3[sp]}.{d} ACC, {vf(fs)}, {vf(ft)}', flags
        if sp == 0x2f:
            return 'nop', flags
    return f'upper?{c:08x}', flags


def lower(c, pc):
    """pc: VU address (bytes) of this instruction pair."""
    d = DEST(c)
    ft, fs, fd = (c >> 16) & 31, (c >> 11) & 31, (c >> 6) & 31
    imm11 = sext(c & 0x7ff, 11)
    if (c >> 25) == 0x40:
        op = c & 0x3f
        if op == 0x30:
            return f'iadd {vi(fd)}, {vi(fs)}, {vi(ft)}'
        if op == 0x31:
            return f'isub {vi(fd)}, {vi(fs)}, {vi(ft)}'
        if op == 0x32:
            return f'iaddi {vi(ft)}, {vi(fs)}, {sext(fd, 5)}'
        if op == 0x34:
            return f'iand {vi(fd)}, {vi(fs)}, {vi(ft)}'
        if op == 0x35:
            return f'ior {vi(fd)}, {vi(fs)}, {vi(ft)}'
        if op >= 0x3c:
            sp = ((c >> 4) & 0x7c) | (c & 3)
            fsf, ftf = BC[(c >> 21) & 3], BC[(c >> 23) & 3]
            t = {
                0x30: f'move.{d} {vf(ft)}, {vf(fs)}', 0x31: f'mr32.{d} {vf(ft)}, {vf(fs)}',
                0x34: f'lqi.{d} {vf(ft)}, ({vi(fs)}++)', 0x35: f'sqi.{d} {vf(fs)}, ({vi(ft)}++)',
                0x36: f'lqd.{d} {vf(ft)}, (--{vi(fs)})', 0x37: f'sqd.{d} {vf(fs)}, (--{vi(ft)})',
                0x38: f'div q, {vf(fs)}{fsf}, {vf(ft)}{ftf}', 0x39: f'sqrt q, {vf(ft)}{ftf}',
                0x3a: f'rsqrt q, {vf(fs)}{fsf}, {vf(ft)}{ftf}', 0x3b: 'waitq',
                0x3c: f'mtir {vi(ft)}, {vf(fs)}{fsf}', 0x3d: f'mfir.{d} {vf(ft)}, {vi(fs)}',
                0x3e: f'ilwr.{d} {vi(ft)}, ({vi(fs)})', 0x3f: f'iswr.{d} {vi(ft)}, ({vi(fs)})',
                0x40: f'rnext.{d} {vf(ft)}, r', 0x41: f'rget.{d} {vf(ft)}, r', 0x42: f'rinit r, {vf(fs)}{fsf}',
                0x43: f'rxor r, {vf(fs)}{fsf}', 0x64: f'mfp.{d} {vf(ft)}, p', 0x68: f'xtop {vi(ft)}',
                0x69: f'xitop {vi(ft)}', 0x6c: f'xgkick {vi(fs)}', 0x70: f'esadd p, {vf(fs)}', 0x71: f'ersadd p, {vf(fs)}',
                0x72: f'eleng p, {vf(fs)}', 0x73: f'erleng p, {vf(fs)}', 0x74: f'eatanxy p, {vf(fs)}',
                0x75: f'eatanxz p, {vf(fs)}', 0x76: f'esum p, {vf(fs)}', 0x78: f'esqrt p, {vf(fs)}{fsf}',
                0x79: f'ersqrt p, {vf(fs)}{fsf}', 0x7a: f'ercpr p, {vf(fs)}{fsf}', 0x7b: 'waitp',
                0x7c: f'esin p, {vf(fs)}{fsf}', 0x7d: f'eatan p, {vf(fs)}{fsf}', 0x7e: f'eexp p, {vf(fs)}{fsf}',
            }
            if sp in t:
                return t[sp]
        return f'lower?{c:08x}'
    op = c >> 25
    tgt = pc + 8 + imm11 * 8
    imm15 = (((c >> 21) & 0xf) << 11) | (c & 0x7ff)
    t = {
        0x00: f'lq.{d} {vf(ft)}, {imm11}({vi(fs)})', 0x01: f'sq.{d} {vf(fs)}, {imm11}({vi(ft)})',
        0x04: f'ilw.{d} {vi(ft)}, {imm11}({vi(fs)})', 0x05: f'isw.{d} {vi(ft)}, {imm11}({vi(fs)})',
        0x08: f'iaddiu {vi(ft)}, {vi(fs)}, {imm15:#x}', 0x09: f'isubiu {vi(ft)}, {vi(fs)}, {imm15:#x}',
        0x10: f'fceq vi01, {c & 0xffffff:#x}', 0x11: f'fcset {c & 0xffffff:#x}', 0x12: f'fcand vi01, {c & 0xffffff:#x}',
        0x13: f'fcor vi01, {c & 0xffffff:#x}', 0x14: f'fseq {vi(ft)}, {c & 0xfff:#x}', 0x15: f'fsset {c & 0xfff:#x}',
        0x16: f'fsand {vi(ft)}, {(c & 0x7ff) | ((c >> 10) & 0x800):#x}', 0x17: f'fsor {vi(ft)}, {c & 0xfff:#x}',
        0x18: f'fmeq {vi(ft)}, {vi(fs)}', 0x1a: f'fmand {vi(ft)}, {vi(fs)}', 0x1b: f'fmor {vi(ft)}, {vi(fs)}',
        0x1c: f'fcget {vi(ft)}', 0x20: f'b {tgt:#x}', 0x21: f'bal {vi(ft)}, {tgt:#x}', 0x24: f'jr {vi(fs)}',
        0x25: f'jalr {vi(ft)}, {vi(fs)}', 0x28: f'ibeq {vi(ft)}, {vi(fs)}, {tgt:#x}',
        0x29: f'ibne {vi(ft)}, {vi(fs)}, {tgt:#x}', 0x2c: f'ibltz {vi(fs)}, {tgt:#x}', 0x2d: f'ibgtz {vi(fs)}, {tgt:#x}',
        0x2e: f'iblez {vi(fs)}, {tgt:#x}', 0x2f: f'ibgez {vi(fs)}, {tgt:#x}',
    }
    if op in t:
        return t[op]
    if c == 0x8000033c:
        return 'nop'
    return f'lower?{c:08x}'


def main():
    elf, start = sys.argv[1], int(sys.argv[2], 16)
    end = int(sys.argv[3], 16) if len(sys.argv) > 3 else start + 0x400
    data = open(elf, 'rb').read()
    # section table: find .vutext (file offset, address)
    shoff, = struct.unpack_from('<I', data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', data, 0x2e)
    secs = [struct.unpack_from('<IIIIII', data, shoff + i * shentsize) for i in range(shnum)]
    strtab = secs[shstrndx]
    name = lambda o: data[strtab[4] + o:data.index(b'\0', strtab[4] + o)].decode()
    vt = next(s for s in secs if name(s[0]) == '.vutext')
    addr, off = vt[3], vt[4]
    labels = {}
    for line in subprocess.run(['nm', '-n', elf], capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) == 3 and not p[2].startswith('.'):
            labels.setdefault(int(p[0], 16), []).append(p[2])
    # The routine set (the vuCodeDmaChain* label at or before START) is VIF data; its MPG codes give the VU load
    # address of the code that follows. Map every code word's EE address -> VU address.
    chain = max(a for a, ns in labels.items() if a <= start and any(n.startswith('vuCodeDmaChain') and not n.endswith('End') for n in ns))
    rd = lambda a: struct.unpack_from('<I', data, off + a - addr)[0]
    vu_of = {}
    # the routine set is raw VIF data (sent with a DMA REF tag): NOP / MPG ... up to vuCodeDmaChain*End
    p, stop = chain, end_chain(labels, chain)
    while p < stop:
        code = rd(p)
        if (code >> 24) & 0x7f == 0x4a:   # MPG
            num = (code >> 16) & 0xff or 256
            la = (code & 0xffff) * 8
            for k in range(num):
                vu_of[p + 4 + k * 8] = la + k * 8
            p += 4 + num * 8
        else:
            p += 4
    for a in range(start, end, 8):
        if a in labels:
            print(f'{" ".join(labels[a])}:')
        if a not in vu_of:
            print(f'  {a:06x} [----] (not code: DMA tag / VIF codes)')
            continue
        lo, up = struct.unpack_from('<II', data, off + a - addr)
        u, flags = upper(up)
        pc = vu_of[a]
        l = f'loi {struct.unpack("<f", struct.pack("<I", lo))[0]!r} ({lo:#010x})' if up >> 31 else lower(lo, pc)
        print(f'  {a:06x} [{pc:04x}] {u:<34} {flags:<6} | {l}')


def end_chain(labels, chain):
    return min((a for a, ns in labels.items() if a > chain and any(n.startswith('vuCodeDmaChain') and n.endswith('End') for n in ns)), default=1 << 32)


if __name__ == '__main__':
    main()
