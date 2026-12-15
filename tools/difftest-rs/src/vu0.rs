//! VU0 (tools/vu0.py): macro mode (COP2 from the EE) and micro mode (vcallms / vcallmsr programs).
//! PS2 float rules: no Inf/NaN/denormals (exponent 255 is an ordinary number, exponent 0 is zero),
//! results clamp to +-max, rounding toward zero. Arithmetic is done in f64 then truncated, exactly as
//! the Python emulator does.
use crate::mem::{Fault, Mem, R, VUMEM};

pub const MAXF: u32 = 0x7FFF_FFFF;
pub const MICRO: u32 = VUMEM;
pub const DATA: u32 = VUMEM + 0x4000;

/// Set when the PS2 float maths of a trial met a value the PC FPU treats differently: an operand with
/// exponent 255 (Inf/NaN on the PC), a denormal operand (PS2: zero), an overflow clamp or a division by
/// zero. AGENTS.md: such PS2 FPU behaviour is not emulated, so a mismatching trial with it is skipped.
pub static FPU_SPECIAL: std::sync::atomic::AtomicBool = std::sync::atomic::AtomicBool::new(false);

#[inline]
pub fn fpu_special() {
    FPU_SPECIAL.store(true, std::sync::atomic::Ordering::Relaxed);
}

/// VU float bits -> f64 (exp 0 = zero, exp 255 = big normal number).
#[inline]
pub fn vf_val(b: u32) -> f64 {
    let e = (b >> 23) & 0xFF;
    let neg = b >> 31 != 0;
    if e == 0 {
        if b & 0x7F_FFFF != 0 {
            fpu_special();
        }
        return if neg { -0.0 } else { 0.0 };
    }
    if e == 255 {
        fpu_special();
    }
    let bits = ((e as u64 + 1023 - 127) << 52) | (((b & 0x7F_FFFF) as u64) << 29) | ((neg as u64) << 63);
    f64::from_bits(bits)
}

/// f64 -> VU bits, truncating toward zero, clamping to +-max, flushing tiny to zero: (bits, overflow, underflow).
#[inline]
pub fn vf_bits(x: f64) -> (u32, bool, bool) {
    let s: u32 = if x < 0.0 || (x == 0.0 && x.is_sign_negative()) { 0x8000_0000 } else { 0 };
    let a = x.abs();
    if a == 0.0 {
        return (s, false, false);
    }
    if a.is_infinite() || a.is_nan() {
        fpu_special();
        return (s | MAXF, true, false);
    }
    // frexp: a = m * 2^e, m in [0.5, 1)
    let mut bits = a.to_bits();
    let mut eraw = ((bits >> 52) & 0x7FF) as i64;
    let mut adj = 0i64;
    if eraw == 0 {
        // subnormal f64: normalise
        bits = (a * f64::from_bits(0x4350_0000_0000_0000)).to_bits(); // * 2^54
        eraw = ((bits >> 52) & 0x7FF) as i64;
        adj = -54;
    }
    let e = eraw - 1022 + adj; // frexp exponent
    let exp = e - 1 + 127;
    if exp <= 0 {
        return (s, false, true);
    }
    if exp > 255 {
        fpu_special();
        return (s | MAXF, true, false);
    }
    let mant = ((bits >> 29) & 0x7F_FFFF) as u32; // int((m*2-1) * 2^23): the top 23 mantissa bits
    (s | ((exp as u32) << 23) | mant, false, false)
}

#[inline]
pub fn ff(x: f64) -> u32 {
    vf_bits(x).0
}

/// EE div.s / sqrt.s: round to nearest (PCSX2 FPUDivFPCR / SQRT_S; the PC build's ps2fpu plugin does the same):
/// the f64 result rounded half-up to 24 bits on its bit pattern, then the usual clamp / flush.
pub fn ff_rn(x: f64) -> u32 {
    if !x.is_finite() {
        return ff(x);
    }
    ff(f64::from_bits(x.to_bits().wrapping_add(1u64 << 28) & !((1u64 << 29) - 1)))
}

#[derive(Debug)]
pub struct VUError(pub String);

pub struct VU0 {
    pub vf: [[u32; 4]; 32],
    pub vi: [u32; 16],
    pub acc: [u32; 4],
    pub q: u32,
    pub i: u32,
    pub r: u32,
    pub mac: u32,
    pub status: u32,
    pub clip: u32,
    pub cmsar0: u32,
    stage: Option<Vec<(usize, usize, u32)>>,
}

#[derive(Clone, Copy, PartialEq)]
enum Kind {
    Add,
    Sub,
    Madd,
    Msub,
    Max,
    Mini,
    Mul,
    Opmsub,
}

type VR<T> = Result<T, VUError>;

fn vmem(e: Fault) -> VUError {
    VUError(e.0)
}

impl VU0 {
    pub fn new() -> VU0 {
        let mut v = VU0 {
            vf: [[0; 4]; 32],
            vi: [0; 16],
            acc: [0; 4],
            q: 0,
            i: 0,
            r: 0x3F80_0000,
            mac: 0,
            status: 0,
            clip: 0,
            cmsar0: 0,
            stage: None,
        };
        v.reset();
        v
    }

    pub fn reset(&mut self) {
        self.vf = [[0; 4]; 32];
        self.vf[0] = [0, 0, 0, 0x3F80_0000];
        self.vi = [0; 16];
        self.acc = [0; 4];
        self.q = 0;
        self.i = 0;
        self.r = 0x3F80_0000;
        self.mac = 0;
        self.status = 0;
        self.clip = 0;
        self.cmsar0 = 0;
        self.stage = None;
    }

    fn q128(&self, n: usize) -> u128 {
        let v = &self.vf[n];
        (v[0] as u128) | ((v[1] as u128) << 32) | ((v[2] as u128) << 64) | ((v[3] as u128) << 96)
    }

    fn set128(&mut self, n: usize, v: u128, dest: u32) {
        if n == 0 {
            return;
        }
        for k in 0..4 {
            if dest & (8 >> k) != 0 {
                self.vf[n][k] = (v >> (32 * k)) as u32;
            }
        }
    }

    fn mem_addr(q: u32) -> u32 {
        DATA + ((q & 0xFF) << 4)
    }

    fn rd_q(&self, mem: &Mem, q: u32) -> VR<[u32; 4]> {
        let b = mem.read(Self::mem_addr(q), 16).map_err(vmem)?;
        let mut o = [0u32; 4];
        for k in 0..4 {
            o[k] = u32::from_le_bytes([b[4 * k], b[4 * k + 1], b[4 * k + 2], b[4 * k + 3]]);
        }
        Ok(o)
    }

    fn wr_q(&self, mem: &mut Mem, q: u32, vals: [u32; 4], dest: u32) -> VR<()> {
        let a = Self::mem_addr(q);
        for k in 0..4 {
            if dest & (8 >> k) != 0 {
                mem.write(a + 4 * k as u32, &vals[k].to_le_bytes()).map_err(vmem)?;
            }
        }
        Ok(())
    }

    fn setvi(&mut self, n: usize, v: i64) {
        if n != 0 {
            self.vi[n] = (v & 0xFFFF) as u32;
        }
    }

    // ---- upper (FMAC) instructions --------------------------------------------------------------
    fn upper(&mut self, w: u32) -> VR<()> {
        let dest = (w >> 21) & 0xF;
        let (ft, fs, fd, fu) = (((w >> 16) & 31) as usize, ((w >> 11) & 31) as usize, ((w >> 6) & 31) as usize, w & 63);
        let F = self.vf[ft];
        let S = self.vf[fs];
        let op;
        let to_acc;
        if fu < 0x3C {
            op = fu;
            to_acc = false;
        } else {
            op = (w & 3) | ((w >> 4) & 0x7C);
            to_acc = true;
            if (0x10..=0x13).contains(&op) {
                // ITOF0/4/12/15
                let sh = [0, 4, 12, 15][(op & 3) as usize];
                let mut out = [0u32; 4];
                for k in 0..4 {
                    out[k] = ff((S[k] as i32) as f64 / (1u64 << sh) as f64);
                }
                self.write(ft, out, dest);
                return Ok(());
            }
            if (0x14..=0x17).contains(&op) {
                // FTOI0/4/12/15
                let sh = [0, 4, 12, 15][(op & 3) as usize];
                let mut out = [0u32; 4];
                for k in 0..4 {
                    let v = (vf_val(S[k]) * (1u64 << sh) as f64).trunc();
                    let v = v.clamp(-2147483648.0, 2147483647.0) as i64;
                    out[k] = v as u32;
                }
                self.write(ft, out, dest);
                return Ok(());
            }
            if op == 0x1D {
                let out = [S[0] & MAXF, S[1] & MAXF, S[2] & MAXF, S[3] & MAXF];
                self.write(ft, out, dest);
                return Ok(());
            }
            if op == 0x1F {
                // CLIP fs.xyz, ft.w
                let wv = vf_val(F[3]).abs();
                let mut bits = 0u32;
                for k in 0..3 {
                    let x = vf_val(S[k]);
                    if x > wv {
                        bits |= 1 << (2 * k);
                    }
                    if x < -wv {
                        bits |= 1 << (2 * k + 1);
                    }
                }
                self.clip = ((self.clip << 6) | bits) & 0xFF_FFFF;
                return Ok(());
            }
            if op == 0x2F {
                return Ok(());
            }
            if op == 0x2E {
                // OPMULA
                let a: Vec<f64> = S.iter().map(|x| vf_val(*x)).collect();
                let b: Vec<f64> = F.iter().map(|x| vf_val(*x)).collect();
                let out = [a[1] * b[2], a[2] * b[0], a[0] * b[1], 0.0];
                self.write_f(None, out, 0xE, true);
                return Ok(());
            }
        }
        let kind;
        let src: [u32; 4];
        if op < 0x1C {
            kind = [Kind::Add, Kind::Sub, Kind::Madd, Kind::Msub, Kind::Max, Kind::Mini, Kind::Mul][(op >> 2) as usize];
            let x = F[(op & 3) as usize];
            src = [x; 4];
        } else {
            let (k, s2) = match op {
                0x1C => (Kind::Mul, 'q'),
                0x1D => (Kind::Max, 'i'),
                0x1E => (Kind::Mul, 'i'),
                0x1F => (Kind::Mini, 'i'),
                0x20 => (Kind::Add, 'q'),
                0x21 => (Kind::Madd, 'q'),
                0x22 => (Kind::Add, 'i'),
                0x23 => (Kind::Madd, 'i'),
                0x24 => (Kind::Sub, 'q'),
                0x25 => (Kind::Msub, 'q'),
                0x26 => (Kind::Sub, 'i'),
                0x27 => (Kind::Msub, 'i'),
                0x28 => (Kind::Add, 'v'),
                0x29 => (Kind::Madd, 'v'),
                0x2A => (Kind::Mul, 'v'),
                0x2B => (Kind::Max, 'v'),
                0x2C => (Kind::Sub, 'v'),
                0x2D => (Kind::Msub, 'v'),
                0x2E => (Kind::Opmsub, 'v'),
                0x2F => (Kind::Mini, 'v'),
                _ => return Err(VUError(format!("VU upper op 0x{w:08x}"))),
            };
            if to_acc && (k == Kind::Max || k == Kind::Mini) {
                return Err(VUError(format!("VU upper op 0x{w:08x}")));
            }
            kind = k;
            src = match s2 {
                'q' => [self.q; 4],
                'i' => [self.i; 4],
                _ => F,
            };
        }
        let a: [f64; 4] = [vf_val(S[0]), vf_val(S[1]), vf_val(S[2]), vf_val(S[3])];
        let b: [f64; 4] = [vf_val(src[0]), vf_val(src[1]), vf_val(src[2]), vf_val(src[3])];
        let acc: [f64; 4] = [vf_val(self.acc[0]), vf_val(self.acc[1]), vf_val(self.acc[2]), vf_val(self.acc[3])];
        if kind == Kind::Max || kind == Kind::Mini {
            let mut out = [0u32; 4];
            for k in 0..4 {
                let c = if kind == Kind::Max { a[k] > b[k] } else { a[k] < b[k] };
                out[k] = if c { S[k] } else { src[k] };
            }
            self.write(fd, out, dest);
            return Ok(());
        }
        let mut res = [0f64; 4];
        for k in 0..4 {
            res[k] = match kind {
                Kind::Add => a[k] + b[k],
                Kind::Sub => a[k] - b[k],
                Kind::Mul => a[k] * b[k],
                Kind::Madd => acc[k] + vf_val(ff(a[k] * b[k])),
                Kind::Msub => acc[k] - vf_val(ff(a[k] * b[k])),
                _ => 0.0,
            };
        }
        if kind == Kind::Opmsub {
            res = [
                acc[0] - vf_val(ff(a[1] * b[2])),
                acc[1] - vf_val(ff(a[2] * b[0])),
                acc[2] - vf_val(ff(a[0] * b[1])),
                0.0,
            ];
        }
        self.write_f(if to_acc { None } else { Some(fd) }, res, dest, to_acc);
        Ok(())
    }

    fn write_f(&mut self, n: Option<usize>, vals: [f64; 4], dest: u32, acc: bool) {
        let mut out = [0u32; 4];
        let mut mac = 0u32;
        for k in 0..4 {
            let (b, ov, un) = vf_bits(vals[k]);
            out[k] = b;
            if dest & (8 >> k) != 0 {
                let bit = 3 - k as u32;
                if b & MAXF == 0 {
                    mac |= 1 << bit;
                }
                if b >> 31 != 0 {
                    mac |= 1 << (bit + 4);
                }
                if un {
                    mac |= 1 << (bit + 8);
                }
                if ov {
                    mac |= 1 << (bit + 12);
                }
            }
        }
        self.mac = mac;
        let st = (if mac & 0xF != 0 { 1 } else { 0 })
            | (if mac & 0xF0 != 0 { 2 } else { 0 })
            | (if mac & 0xF00 != 0 { 4 } else { 0 })
            | (if mac & 0xF000 != 0 { 8 } else { 0 });
        self.status = (self.status & 0xFF0) | st | (st << 6);
        if acc {
            for k in 0..4 {
                if dest & (8 >> k) != 0 {
                    self.acc[k] = out[k];
                }
            }
        } else if let Some(n) = n {
            self.write(n, out, dest);
        }
    }

    fn write(&mut self, n: usize, vals: [u32; 4], dest: u32) {
        if n == 0 {
            return;
        }
        for k in 0..4 {
            if dest & (8 >> k) != 0 {
                if let Some(st) = self.stage.as_mut() {
                    st.push((n, k, vals[k]));
                } else {
                    self.vf[n][k] = vals[k];
                }
            }
        }
    }

    // ---- lower-special instructions shared by macro and micro mode ---------------------------------
    fn lower_special(&mut self, w: u32, mem: &mut Mem) -> VR<()> {
        let dest = (w >> 21) & 0xF;
        let (it, is_, id_, fu) = ((w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63);
        let vi = self.vi;
        let (it15, is15, id15) = ((it & 15) as usize, (is_ & 15) as usize, (id_ & 15) as usize);
        if fu < 0x3C {
            match fu {
                0x30 => self.setvi(id15, vi[is15] as i64 + vi[it15] as i64),
                0x31 => self.setvi(id15, vi[is15] as i64 - vi[it15] as i64),
                0x32 => self.setvi(it15, vi[is15] as i64 + ((id_ as i64 ^ 16) - 16)),
                0x34 => self.setvi(id15, (vi[is15] & vi[it15]) as i64),
                0x35 => self.setvi(id15, (vi[is15] | vi[it15]) as i64),
                _ => return Err(VUError(format!("VU lower op 0x{w:08x}"))),
            }
            return Ok(());
        }
        let op = (w & 3) | ((w >> 4) & 0x7C);
        let (ft, fs) = (it as usize, is_ as usize);
        match op {
            0x30 => {
                let v = self.vf[fs];
                self.write(ft, v, dest);
            }
            0x31 => {
                let S = self.vf[fs];
                self.write(ft, [S[1], S[2], S[3], S[0]], dest);
            }
            0x34 | 0x36 => {
                if op == 0x36 {
                    self.setvi(is15, self.vi[is15] as i64 - 1);
                }
                let v = self.rd_q(mem, self.vi[is15])?;
                self.write(ft, v, dest);
                if op == 0x34 {
                    self.setvi(is15, self.vi[is15] as i64 + 1);
                }
            }
            0x35 | 0x37 => {
                if op == 0x37 {
                    self.setvi(it15, self.vi[it15] as i64 - 1);
                }
                let v = self.vf[fs];
                self.wr_q(mem, self.vi[it15], v, dest)?;
                if op == 0x35 {
                    self.setvi(it15, self.vi[it15] as i64 + 1);
                }
            }
            0x38 | 0x39 | 0x3A => {
                let (fsf, ftf) = (((w >> 21) & 3) as usize, ((w >> 23) & 3) as usize);
                let num = vf_val(self.vf[fs][fsf]);
                let mut den = vf_val(self.vf[ft][ftf]);
                self.status &= !0x30;
                if op == 0x39 {
                    if den < 0.0 {
                        self.status |= 0x10 | 0x400;
                    }
                    self.q = ff(den.abs().sqrt());
                    return Ok(());
                }
                if op == 0x3A {
                    if den < 0.0 {
                        self.status |= 0x10 | 0x400;
                    }
                    // PCSX2 (microVU RSQRT): sqrtss then divss under the VU's chop mode: the root is a float
                    den = vf_val(ff(den.abs().sqrt()));
                }
                if den == 0.0 {
                    fpu_special();
                    if num == 0.0 {
                        self.status |= 0x10 | 0x400;
                    } else {
                        self.status |= 0x20 | 0x800;
                    }
                    let sign = (self.vf[fs][fsf] ^ if op == 0x38 { self.vf[ft][ftf] } else { 0 }) & 0x8000_0000;
                    self.q = sign | MAXF;
                } else {
                    self.q = ff(num / den);
                }
            }
            0x3B => {}
            0x3C => {
                let v = self.vf[fs][((w >> 21) & 3) as usize];
                self.setvi(it15, v as i64);
            }
            0x3D => {
                let v = self.vi[is15];
                let v = (if v & 0x8000 != 0 { v as i64 - 0x10000 } else { v as i64 }) as u32;
                self.write(ft, [v; 4], dest);
            }
            0x3E | 0x3F => {
                let a = Self::mem_addr(self.vi[is15]);
                for k in 0..4u32 {
                    if dest & (8 >> k) != 0 {
                        if op == 0x3E {
                            let v = mem.read_u(a + 4 * k, 4).map_err(vmem)? as i64;
                            self.setvi(it15, v);
                        } else {
                            mem.write(a + 4 * k, &self.vi[it15].to_le_bytes()).map_err(vmem)?;
                        }
                    }
                }
            }
            0x40 | 0x41 => {
                if op == 0x40 {
                    let x = self.r & 0x7F_FFFF;
                    let bit = ((x >> 4) ^ (x >> 22)) & 1;
                    self.r = 0x3F80_0000 | (((x << 1) | bit) & 0x7F_FFFF);
                }
                let r = self.r;
                self.write(ft, [r; 4], dest);
            }
            0x42 | 0x43 => {
                let v = self.vf[fs][((w >> 21) & 3) as usize];
                self.r = 0x3F80_0000 | (((if op == 0x43 { self.r } else { 0 }) ^ v) & 0x7F_FFFF);
            }
            _ => return Err(VUError(format!("VU lower op 0x{w:08x}"))),
        }
        Ok(())
    }

    // ---- macro mode (EE COP2) -----------------------------------------------------------------------
    pub fn macro_(&mut self, w: u32, mem: &mut Mem, g: &mut [u64; 32], gh: &mut [u64; 32]) -> VR<()> {
        let (op, rs, rt, rd) = (w >> 26, ((w >> 21) & 31) as usize, ((w >> 16) & 31) as usize, ((w >> 11) & 31) as usize);
        if op == 0x36 || op == 0x3E {
            let off = (((w & 0xFFFF) ^ 0x8000) as i64) - 0x8000;
            let addr = ((g[rs] as i64).wrapping_add(off) as u64 & 0xFFFF_FFF0) as u32;
            if op == 0x36 {
                let v = mem.read_u(addr, 16).map_err(vmem)?;
                self.set128(rt, v, 0xF);
            } else {
                let v = self.q128(rt);
                mem.write(addr, &v.to_le_bytes()).map_err(vmem)?;
            }
            return Ok(());
        }
        if (w >> 25) & 1 == 0 {
            match rs {
                1 => {
                    let v = self.q128(rd);
                    if rt != 0 {
                        g[rt] = v as u64;
                        gh[rt] = (v >> 64) as u64;
                    }
                }
                5 => {
                    let v = if rt != 0 { ((gh[rt] as u128) << 64) | g[rt] as u128 } else { 0 };
                    self.set128(rd, v, 0xF);
                }
                2 => {
                    let v = self.ctrl_read(rd);
                    if rt != 0 {
                        g[rt] = (v as i32) as i64 as u64;
                    }
                }
                6 => {
                    let v = g[rt] as u32;
                    self.ctrl_write(rd, v);
                }
                8 => return Err(VUError("BC2 branch".into())),
                _ => return Err(VUError(format!("COP2 move 0x{w:08x}"))),
            }
            return Ok(());
        }
        let fu = w & 63;
        if fu == 0x38 || fu == 0x39 {
            let start = if fu == 0x38 { ((w >> 6) & 0x7FFF) * 8 } else { self.cmsar0 * 8 };
            return self.run_micro(start, mem);
        }
        if fu < 0x30 || (fu >= 0x3C && ((w & 3) | ((w >> 4) & 0x7C)) < 0x30) {
            return self.upper(w);
        }
        self.lower_special(w, mem)
    }

    fn ctrl_read(&self, n: usize) -> u32 {
        if n < 16 {
            return self.vi[n];
        }
        match n {
            16 => self.status,
            17 => self.mac,
            18 => self.clip,
            20 => self.r,
            21 => self.i,
            22 => self.q,
            27 => self.cmsar0,
            _ => 0,
        }
    }

    fn ctrl_write(&mut self, n: usize, v: u32) {
        if n < 16 {
            self.setvi(n, v as i64);
            return;
        }
        match n {
            16 => self.status = (self.status & 0x3F) | (v & 0xFC0),
            18 => self.clip = v & 0xFF_FFFF,
            20 => self.r = v,
            21 => self.i = v,
            22 => self.q = v,
            27 => self.cmsar0 = v & 0xFFFF,
            _ => {}
        }
    }

    // ---- micro mode ---------------------------------------------------------------------------------
    fn run_micro(&mut self, start: u32, mem: &mut Mem) -> VR<()> {
        let limit = 200000;
        let mut pc = start & 0xFFF;
        let mut pending: Option<u32> = None;
        let mut last = false;
        let mut n = 0;
        loop {
            n += 1;
            if n > limit {
                return Err(VUError(format!("VU0 microprogram at 0x{start:x} did not end")));
            }
            let lo = mem.read_u(MICRO + pc, 4).map_err(vmem)? as u32;
            let up = mem.read_u(MICRO + pc + 4, 4).map_err(vmem)? as u32;
            // both halves read the registers as they were before this pair: stage the upper writes
            self.stage = Some(Vec::new());
            let r = self.upper(up);
            let staged = self.stage.take().unwrap();
            r?;
            let mut tgt = None;
            if up >> 31 != 0 {
                self.i = lo;
            } else {
                tgt = self.lower(lo, pc, mem)?;
            }
            for (reg, k, v) in staged {
                self.vf[reg][k] = v;
            }
            if last {
                return Ok(());
            }
            if (up >> 30) & 1 != 0 {
                last = true;
            }
            let nxt = pending.unwrap_or((pc + 8) & 0xFFF);
            pending = tgt;
            pc = nxt;
        }
    }

    fn lower(&mut self, w: u32, pc: u32, mem: &mut Mem) -> VR<Option<u32>> {
        let op = w >> 25;
        let (it, is_) = ((w >> 16) & 31, (w >> 11) & 31);
        let (it15, is15) = ((it & 15) as usize, (is_ & 15) as usize);
        let imm11 = (((w & 0x7FF) ^ 0x400) as i64) - 0x400;
        let dest = (w >> 21) & 0xF;
        let vi = self.vi;
        let br = |imm: i64| -> u32 { ((pc as i64 + 8 + imm * 8) as u64 & 0xFFF) as u32 };
        match op {
            0x40 => {
                if w == 0x8000_033C {
                    return Ok(None);
                }
                self.lower_special(w, mem)?;
                return Ok(None);
            }
            0x00 => {
                let v = self.rd_q(mem, (vi[is15] as i64 + imm11) as u32)?;
                self.write(it as usize, v, dest);
            }
            0x01 => {
                let v = self.vf[is_ as usize];
                self.wr_q(mem, (vi[it15] as i64 + imm11) as u32, v, dest)?;
            }
            0x04 | 0x05 => {
                let a = Self::mem_addr((vi[is15] as i64 + imm11) as u32);
                for k in 0..4u32 {
                    if dest & (8 >> k) != 0 {
                        if op == 0x04 {
                            let v = mem.read_u(a + 4 * k, 4).map_err(vmem)? as i64;
                            self.setvi(it15, v);
                            break;
                        }
                        mem.write(a + 4 * k, &vi[it15].to_le_bytes()).map_err(vmem)?;
                    }
                }
            }
            0x08 | 0x09 => {
                let imm15 = (((w >> 10) & 0x7800) | (w & 0x7FF)) as i64;
                self.setvi(it15, vi[is15] as i64 + if op == 0x08 { imm15 } else { -imm15 });
            }
            0x10 | 0x11 | 0x12 | 0x13 | 0x1C => {
                let imm24 = w & 0xFF_FFFF;
                match op {
                    0x10 => self.vi[1] = if (self.clip & 0xFF_FFFF) == imm24 { 1 } else { 0 },
                    0x11 => self.clip = imm24,
                    0x12 => self.vi[1] = if self.clip & imm24 != 0 { 1 } else { 0 },
                    0x13 => self.vi[1] = if ((self.clip | imm24) & 0xFF_FFFF) == 0xFF_FFFF { 1 } else { 0 },
                    _ => self.setvi(it15, (self.clip & 0xFFF) as i64),
                }
            }
            0x14 | 0x15 | 0x16 | 0x17 => {
                let imm12 = ((w >> 10) & 0x800) | (w & 0x7FF);
                let st = self.status & 0xFFF;
                match op {
                    0x14 => self.setvi(it15, if st == imm12 { 1 } else { 0 }),
                    0x15 => self.status = (self.status & 0x3F) | (imm12 & 0xFC0),
                    0x16 => self.setvi(it15, (st & imm12) as i64),
                    _ => self.setvi(it15, (st | imm12) as i64),
                }
            }
            0x18 | 0x1A | 0x1B => {
                let m = self.mac & 0xFFFF;
                let v = vi[is15];
                let r = if op == 0x18 { (m == v) as u32 } else if op == 0x1A { m & v } else { m | v };
                self.setvi(it15, r as i64);
            }
            0x20 | 0x21 => {
                if op == 0x21 {
                    self.setvi(it15, ((pc + 16) >> 3) as i64);
                }
                return Ok(Some(br(imm11)));
            }
            0x24 | 0x25 => {
                if op == 0x25 {
                    self.setvi(it15, ((pc + 16) >> 3) as i64);
                }
                return Ok(Some((self.vi[is15] * 8) & 0xFFF)); // read after the link write (it == is)
            }
            0x28 | 0x29 | 0x2C | 0x2D | 0x2E | 0x2F => {
                let (a, b) = (vi[is15], vi[it15]);
                let sa = if a & 0x8000 != 0 { a as i64 - 0x10000 } else { a as i64 };
                let taken = match op {
                    0x28 => a == b,
                    0x29 => a != b,
                    0x2C => sa < 0,
                    0x2D => sa > 0,
                    0x2E => sa <= 0,
                    _ => sa >= 0,
                };
                if taken {
                    return Ok(Some(br(imm11)));
                }
            }
            _ => return Err(VUError(format!("VU0 micro lower op 0x{w:08x} at 0x{pc:x}"))),
        }
        Ok(None)
    }
}
