//! The PS2 side (difftest.py ABI / EE / World): the game ELF in the R5900 emulator, stubs and mocks for
//! the functions that do not run, random PS2-layout worlds in emulator memory.
use crate::cpu::{Cpu, Exit};
use crate::elf::Elf;
use crate::layout::{Func, Layout, TRef};
use crate::mem::{Fault, Snapshot};
use crate::pyrand::PyRandom;
use std::collections::HashMap;

pub const HEAP: u32 = 0x0100_0000;
pub const HEAP_SIZE: u32 = 0x0600_0000;   // 0x0100_0000..0x0700_0000 (emulated RAM is 128 MB)
pub const STACK_TOP: u32 = 0x07FF_0000;
pub const ENTRY_SP: u32 = STACK_TOP - 0x400;
pub const SENTINEL: u32 = 0x00F0_0000;
pub const MAX_INSNS: u64 = 5_000_000;

/// A trial that cannot complete: the PS2 code crashed (garbage input), or the tester cannot build it.
#[derive(Debug, Clone)]
pub enum TErr {
    Crash(String),
    Unsupported(String),
}

impl From<Fault> for TErr {
    fn from(f: Fault) -> TErr {
        // VIF/DMA problems during the boot are reported by the CPU as "unsupported: ..."
        if let Some(r) = f.0.strip_prefix("unsupported: ") {
            return TErr::Unsupported(r.to_string());
        }
        TErr::Crash(f.0)
    }
}

pub type TR<T> = Result<T, TErr>;

#[inline]
fn mask(n: u32) -> u128 {
    if n >= 16 {
        u128::MAX
    } else {
        (1u128 << (8 * n)) - 1
    }
}

// ==============================================================================================
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum RetClass {
    Void,
    F0,
    V0,
    V0q,
    V0s,
    F0s, // a struct of one float (CAngle): in $f0, like a float
    Sret,
}

#[derive(Clone, Copy, PartialEq, Debug)]
pub enum SK {
    G,
    F,
    Valist,
    G128,
    Gval,
    /// a struct holding one float (detail::read_unsigned_input): an FP argument register, like a float
    Fval,
    Gref,
    Unk,
}

#[derive(Clone, Debug)]
pub enum SName {
    This,
    InChrg,
    VttParm,
    Param(usize), // index into Func::params
}

#[derive(Clone, Debug)]
pub struct Slot {
    pub name: SName,
    pub kind: SK,
    pub loc: u32,
}

pub const STK: u32 = 1000;

/// EE calling convention (GCC EABI, 64-bit GPRs), as difftest.py ABI.
#[derive(Clone, Debug)]
pub struct Abi {
    pub ok: bool,
    pub why: String,
    pub ret: RetClass,
    gi: u32,
    fi: u32,
    so: u32,
    pub slots: Vec<Slot>,
}

impl Abi {
    pub fn new(L: &Layout, f: &Func) -> Abi {
        let mut a = Abi { ok: true, why: String::new(), ret: RetClass::Void, gi: 0, fi: 0, so: 0, slots: Vec::new() };
        a.ret = a.ret_class(L, &f.ret, &f.kind);
        a.gi = if a.ret == RetClass::Sret { 1 } else { 0 };
        let mut pi = 0usize;
        for name in &f.abi {
            match name.as_deref() {
                Some("this") | Some("__in_chrg") | Some("__vtt_parm") => {
                    let nm = match name.as_deref() {
                        Some("this") => SName::This,
                        Some("__in_chrg") => SName::InChrg,
                        _ => SName::VttParm,
                    };
                    let loc = a.greg(8);
                    a.slots.push(Slot { name: nm, kind: SK::G, loc });
                    continue;
                }
                _ => {}
            }
            if pi >= f.params.len() {
                break;
            }
            let tr = &f.params[pi];
            let pt = f.pt.get(pi).map(|s| s.as_str()).unwrap_or("");
            let idx = pi;
            pi += 1;
            let sz = L.size(tr);
            let (kind, loc) = match tr {
                TRef::F { s: 4 } => {
                    if a.fi < 8 {
                        a.fi += 1;
                        (SK::F, 12 + a.fi - 1)
                    } else {
                        (SK::F, a.stack(8))
                    }
                }
                // EE GCC: a struct with a single float member is passed like a float ($f12..; asm 0x3ca46c
                // process_unsigned_action stores $f12 as its read_unsigned_input argument)
                TRef::S { t: Some(i), .. } if sz == 4 && {
                    let fs: Vec<_> = L.types[*i].fields.iter().filter(|f| !f.skip).collect();
                    fs.len() == 1 && matches!(fs[0].t, TRef::F { s: 4 })
                } => {
                    if a.fi < 8 {
                        a.fi += 1;
                        (SK::Fval, 12 + a.fi - 1)
                    } else {
                        (SK::Fval, a.stack(8))
                    }
                }
                _ if pt.trim() == "va_list" => (SK::Valist, a.greg(8)),
                TRef::I { .. } | TRef::B | TRef::E { .. } | TRef::P(_) | TRef::R(_) | TRef::F { s: 8 } => (SK::G, a.greg(8)),
                TRef::Q => (SK::G128, a.greg(16)),
                TRef::S { .. } if sz == 16 && L.has128(tr) => (SK::G128, a.greg(16)),
                // EE GCC (EABI): an aggregate wider than 4 bytes goes by invisible reference (a pointer to a
                // caller copy: SetSpoolCentre(MAv2) does `ld $2, 0($5)`), unless it has a scalar mode (DImode:
                // 8 bytes, 8-aligned). 4 bytes or less (CAutoPtr) travel in the register.
                // 8 bytes without an array (a GCC2 pointer-to-member {short, short, union}: boost::bind 0x3c2890
                // reads its f argument from $5/$6 as a value) also has DImode and travels in the register
                // An 8-byte, 4-aligned record of scalars goes either way (static_inst::RuntimeInstRef: by value,
                // `sd $5`, FindExplodees::AddResult 0x3b6af8; lighting_env::Handle {LightSource *, uint32}: by
                // reference, `ldl 7($5)`, LightingEnvironment::UpdateLight 0x284cd0, prop::Handle likewise; the
                // deciding C++ property is lost in the STABS): read the function's own code (byref_probe).
                TRef::S { .. } if sz == 8 && !L.align8(tr) && scalar_record(L, tr, 0) && a.gi < 8
                    && byref_probe(f.canon, 4 + a.gi) == Some(true) => (SK::Gref, a.greg(8)),
                TRef::S { .. } | TRef::O { .. } | TRef::A { .. }
                    if sz <= 4 || (sz == 8 && (L.align8(tr) || scalar_record(L, tr, 0))) => (SK::Gval, a.greg(8)),
                TRef::S { .. } | TRef::O { .. } | TRef::A { .. } => (SK::Gref, a.greg(8)),
                _ => {
                    a.fail(format!("argument of kind {}", tr.k()));
                    (SK::Unk, a.greg(8))
                }
            };
            a.slots.push(Slot { name: SName::Param(idx), kind, loc });
        }
        a
    }

    fn greg(&mut self, size: u32) -> u32 {
        if self.gi < 8 {
            self.gi += 1;
            return 3 + self.gi;
        }
        self.stack(size)
    }

    fn stack(&mut self, size: u32) -> u32 {
        if size > 8 {
            self.so = (self.so + 15) & !15;
        }
        let off = self.so;
        self.so += size.max(8);
        STK + off
    }

    fn fail(&mut self, why: String) {
        self.ok = false;
        self.why = why;
    }

    fn ret_class(&mut self, L: &Layout, tr: &TRef, kind: &str) -> RetClass {
        if kind == "ctor" || kind == "dtor" {
            return RetClass::Void;
        }
        match tr {
            TRef::V => RetClass::Void,
            TRef::O { s: 0 } => RetClass::Void,
            TRef::F { s: 4 } => RetClass::F0,
            TRef::I { .. } | TRef::B | TRef::E { .. } | TRef::P(_) | TRef::R(_) | TRef::F { s: 8 } => RetClass::V0,
            TRef::Q => RetClass::V0q,
            TRef::S { .. } => {
                let (sz, al) = (L.size(tr), L.align(tr));
                let one_float = |L: &Layout| -> bool {
                    let TRef::S { t: Some(i), .. } = tr else { return false };
                    let fs: Vec<_> = L.types[*i].fields.iter().filter(|f| !f.skip).collect();
                    fs.len() == 1 && matches!(fs[0].t, TRef::F { s: 4 })
                };
                if sz == 4 && one_float(L) {
                    RetClass::F0s           // CLookAround::GetAngle (asm 0x29d950): the CAngle stays in $f0
                } else if sz == 16 && L.has128(tr) {
                    RetClass::V0q
                } else if matches!(sz, 1 | 2 | 4 | 8)
                    && (al >= sz || sz <= 4 || (sz == 8 && no_array(L, tr, 0) && !is_stl_pair(L, tr)))
                {
                    // up to a word: in $v0 even when less aligned (SColour32, four bytes: ri::operator* builds it
                    // in $2); 8 bytes with 4-byte alignment (MAv2) go through a hidden pointer (asm 0x101330)
                    // when an array is inside (MAv2's float v[2]: BLKmode); scalar fields only (SPingRadii
                    // {float, float}) get DImode and come back in $2 (asm 0x18c7f0 ldl/ldr)
                    RetClass::V0s
                } else {
                    RetClass::Sret
                }
            }
            _ => {
                self.fail(format!("result of kind {}", tr.k()));
                RetClass::Void
            }
        }
    }
}

/// An 8-byte, 4-aligned struct comes back in $v0 only when its fields are all floats (SPingRadii, asm 0x18c7f0);
/// with pointer / integer fields GCC2 used a hidden result pointer: pair<T*, T*> (asm 0x2a4d20 __equal_range),
/// PARTICLE_EFFECT_HANDLE {ptr, uint} (asm 0x219680 AddContinuousParticleEffect writes 0($4), 4($4)).
fn is_stl_pair(L: &Layout, tr: &TRef) -> bool {
    !all_float(L, tr, 0)
}

fn all_float(L: &Layout, tr: &TRef, depth: u32) -> bool {
    match tr {
        TRef::S { t: Some(i), .. } => {
            let T = &L.types[*i];
            depth < 8 && !T.fields.is_empty() && T.fields.iter().filter(|f| !f.skip).all(|f| all_float(L, &f.t, depth + 1))
        }
        TRef::F { s: 4 } => true,
        _ => false,
    }
}

/// A struct of scalars only (nested structs allowed, no array or union anywhere): GCC gives it an integer mode.
/// no_array, but a union of scalars is allowed (the pmf's __pfn_or_delta2): DImode for an 8-byte argument
/// The game ELF's code, for byref_probe (loaded once).
static PROBE_ELF: std::sync::LazyLock<Option<Elf>> = std::sync::LazyLock::new(|| {
    let p = crate::paths::ELF.as_str();
    if std::path::Path::new(p).exists() { Some(Elf::load(p)) } else { None }
});

fn code_word(e: &Elf, a: u32) -> Option<u32> {
    for &(va, off, sz) in &e.loads {
        if a >= va && a + 4 <= va + sz {
            let o = (off + (a - va)) as usize;
            return Some(u32::from_le_bytes(e.data.get(o..o + 4)?.try_into().ok()?));
        }
    }
    None
}

static FUNC_STARTS: std::sync::LazyLock<Vec<u32>> = std::sync::LazyLock::new(|| {
    let mut v: Vec<u32> = match PROBE_ELF.as_ref() {
        Some(e) => e.symbols.iter().filter(|s| s.stype == 2 && s.value != 0).map(|s| s.value).collect(),
        None => Vec::new(),
    };
    v.sort_unstable();
    v.dedup();
    v
});

fn data_cstr(e: &Elf, addr: u32) -> Option<Vec<u8>> {
    for s in &e.sections {
        if s.sh_type == 1 && s.name.contains("data") && s.addr <= addr && addr < s.addr + s.size {
            let lo = (s.offset + (addr - s.addr)) as usize;
            let hi = (s.offset + s.size) as usize;
            let b = e.data.get(lo..hi)?;
            let end = b.iter().position(|&c| c == 0)?;
            return Some(b[..end].to_vec());
        }
    }
    None
}

fn data_word(e: &Elf, addr: u32) -> Option<u32> {
    for s in &e.sections {
        if s.sh_type == 1 && s.name.contains("data") && s.addr <= addr && addr + 4 <= s.addr + s.size {
            let o = (s.offset + (addr - s.addr)) as usize;
            return Some(u32::from_le_bytes(e.data.get(o..o + 4)?.try_into().ok()?));
        }
    }
    None
}

/// The literal starting at `t`: printable text of 1..64 bytes right after a NUL.
fn literal_at(e: &Elf, t: u32) -> Option<Vec<u8>> {
    if t == 0 || !matches!(data_cstr(e, t - 1), Some(ref p) if p.is_empty()) {
        return None;
    }
    let sv = data_cstr(e, t)?;
    if !sv.is_empty() && sv.len() <= 64 && sv.iter().all(|&c| (32..127).contains(&c)) { Some(sv) } else { None }
}

/// The string literals the function at `addr` refers to, up to the next function symbol: a pointer built with
/// `lui rX, hi` + `addiu/ori rY, rX, lo` or loaded with `lw rY, lo(rX)`, to a literal or to a table of literal
/// pointers (`static const char *names[] = {...}`: up to 64 entries).
pub fn func_literals(addr: u32) -> Vec<Vec<u8>> {
    let mut out: Vec<Vec<u8>> = Vec::new();
    let Some(e) = PROBE_ELF.as_ref() else { return out };
    let starts = &*FUNC_STARTS;
    let end = starts.get(starts.partition_point(|&x| x <= addr)).copied().unwrap_or(addr + 0x1000).min(addr + 0x4000);
    let mut hi: [Option<u32>; 32] = [None; 32];
    let push = |out: &mut Vec<Vec<u8>>, v: Vec<u8>| {
        if !out.contains(&v) && out.len() < 256 {
            out.push(v);
        }
    };
    let mut a = addr;
    while a < end {
        let Some(w) = code_word(e, a) else { break };
        let op = w >> 26;
        let rs = ((w >> 21) & 31) as usize;
        let rt = ((w >> 16) & 31) as usize;
        let imm = w & 0xffff;
        let sx = imm as u16 as i16 as i32 as u32;
        match op {
            0x0f => hi[rt] = Some(imm << 16),
            0x09 | 0x19 | 0x0d | 0x23 => {
                if let Some(h) = hi[rs] {
                    let t = if op == 0x0d { h | imm } else { h.wrapping_add(sx) };
                    let t = if op == 0x23 { data_word(e, t).unwrap_or(0) } else { t };
                    if let Some(sv) = literal_at(e, t) {
                        push(&mut out, sv);
                    } else {
                        for k in 0..64u32 {
                            match data_word(e, t.wrapping_add(4 * k)).and_then(|p| literal_at(e, p)) {
                                Some(sv) => push(&mut out, sv),
                                None => break,
                            }
                        }
                    }
                }
            }
            _ => {}
        }
        a += 4;
    }
    out
}

/// Does the function at `addr` use its argument register `reg` as the address of the argument (a by-reference
/// aggregate: `ldl $2, 7($5)`, `lw $3, 0($18)` after `move $18, $5`) or as its value (`sd $5, 0($sp)`)? Straight
/// line scan of the first instructions up to the first branch/jump; None when the code doesn't tell.
pub fn byref_probe(addr: u32, reg: u32) -> Option<bool> {
    let e = PROBE_ELF.as_ref()?;
    let mut held: u64 = 1 << reg;   // registers holding the argument's register value
    let mut stop_after: Option<u32> = None;
    for i in 0..32u32 {
        if stop_after == Some(i) {
            break;
        }
        let w = code_word(e, addr + 4 * i)?;
        let op = w >> 26;
        let rs = (w >> 21) & 31;
        let rt = (w >> 16) & 31;
        let rd = (w >> 11) & 31;
        let has = |r: u32| r != 0 && held >> r & 1 != 0;
        match op {
            // loads: base rs; dest rt
            0x20 | 0x21 | 0x22 | 0x23 | 0x24 | 0x25 | 0x26 | 0x27 | 0x37 | 0x1a | 0x1b | 0x1e | 0x31 | 0x35 | 0x36 => {
                if has(rs) {
                    return Some(true);
                }
                if op != 0x31 && op != 0x35 && op != 0x36 {
                    held &= !(1u64 << rt);
                }
            }
            // stores: base rs, value rt
            0x28 | 0x29 | 0x2a | 0x2b | 0x2c | 0x2d | 0x2e | 0x3f | 0x1f | 0x39 | 0x3d | 0x3e => {
                if has(rs) {
                    return Some(true);
                }
                if has(rt) && op != 0x39 && op != 0x3d && op != 0x3e {
                    return Some(false);
                }
            }
            0 => {
                let funct = w & 63;
                match funct {
                    0x08 | 0x09 => {
                        if has(rs) {
                            return None;
                        }
                        stop_after = Some(i + 2);
                    }
                    // move rd, rs (addu/daddu/or with $0)
                    0x21 | 0x2d | 0x25 if rt == 0 && rs != 0 => {
                        if has(rs) {
                            held |= 1u64 << rd;
                        } else {
                            held &= !(1u64 << rd);
                        }
                    }
                    0x21 | 0x2d | 0x25 if rs == 0 && rt != 0 => {
                        if has(rt) {
                            held |= 1u64 << rd;
                        } else {
                            held &= !(1u64 << rd);
                        }
                    }
                    _ => {
                        if has(rs) || has(rt) {
                            return None;   // arithmetic on it: pointer maths or value maths, can't tell
                        }
                        if funct != 0x18 && funct != 0x19 && funct != 0x1a && funct != 0x1b {
                            held &= !(1u64 << rd);
                        }
                    }
                }
            }
            // jumps and branches: scan their delay slot, then stop
            0x01 | 0x02 | 0x03 | 0x04 | 0x05 | 0x06 | 0x07 | 0x10 | 0x11 | 0x12 | 0x14 | 0x15 | 0x16 | 0x17 => {
                if op != 0x02 && op != 0x03 && op != 0x10 && op != 0x11 && op != 0x12 && (has(rs) || has(rt)) {
                    return None;
                }
                stop_after = Some(i + 2);
            }
            // immediate ALU: reads rs, writes rt
            0x08 | 0x09 | 0x0a | 0x0b | 0x0c | 0x0d | 0x0e | 0x18 | 0x19 => {
                if has(rs) {
                    return None;
                }
                held &= !(1u64 << rt);
            }
            0x0f => held &= !(1u64 << rt),   // lui
            _ => {
                if has(rs) || has(rt) {
                    return None;
                }
            }
        }
    }
    None
}

fn scalar_record(L: &Layout, tr: &TRef, depth: u32) -> bool {
    match tr {
        TRef::S { t: Some(i), .. } => {
            let T = &L.types[*i];
            depth < 8 && !T.fields.is_empty() && T.fields.iter().all(|f| scalar_record(L, &f.t, depth + 1))
        }
        TRef::A { .. } | TRef::S { t: None, .. } => false,
        _ => true,
    }
}

fn no_array(L: &Layout, tr: &TRef, depth: u32) -> bool {
    match tr {
        TRef::S { t: Some(i), .. } => {
            let T = &L.types[*i];
            depth < 8 && !T.union && !T.fields.is_empty() && T.fields.iter().all(|f| no_array(L, &f.t, depth + 1))
        }
        TRef::A { .. } | TRef::S { t: None, .. } => false,
        _ => true,
    }
}

// ==============================================================================================
#[derive(Clone, Copy, PartialEq)]
pub enum StubKind {
    Alloc,
    /// memalign(alignment, size): the size is the second argument
    AllocAligned,
    Free,
    Ignore,
    Mock,
}

#[derive(Clone, Debug)]
pub enum Arg {
    P(u32),
    F(u32),
    I(u64, u32),
    X,
}

#[derive(Clone, Debug)]
pub struct Res {
    pub addr: u32,
    pub kind: char, // v f p i x b
    pub v: u64,
    pub bytes: Option<Vec<u8>>,
}

pub struct World {
    pub rng: PyRandom,
    pub tame: bool,
    pub next: u64,
    pub objs: Vec<(usize, u32, Option<usize>, u32)>, // (id, addr, type index or None = bytes, size)
    pub inits: HashMap<usize, Vec<u8>>,
    pub allocs: Vec<(u32, u32)>,
    pub budget: i64,
    pub maxdepth: u32,
    pub sret_oid: Option<usize>,
    /// objects that are one pointer (the cell behind a T** / T*& argument): the native side converts it
    pub ptr_cells: std::collections::HashSet<usize>,
    /// replay (recorded inputs): fill() writes only the vtable pointers, the recorded bytes stay
    pub vptr_only: bool,
    /// replay: raw bytes behind an object (object id -> bytes), written right after it on both sides
    pub tails: HashMap<usize, Vec<u8>>,
    /// replay: uint32 fields holding a PS2 in-place pointer: (owner 'O' object id / 'G' global index, owner id,
    /// PS2 offset, PS2 target). The native side stores its own address of the target there (rt.cpp P32).
    pub p32: Vec<(char, usize, u32, u32)>,
}

pub struct Ee {
    pub L: &'static Layout,
    pub cpu: Cpu,
    image: Option<Snapshot>,
    pub stubs: HashMap<u32, (StubKind, Option<(u32, Abi)>)>, // mock: (func addr, its ABI)
    pub setup_mode: bool,
    pub data_range: (u32, u32),
    pub calls: Vec<(u32, Option<Vec<Arg>>)>,
    pub results: Vec<Res>,
    pub w: World,
    /// concrete types the function under test downcasts to (`(CLifeActor_Vehicle *)actor`): when an interface
    /// pointer gets a concrete object, one of these is chosen if it is a candidate (the code assumes that type;
    /// another one is a world the game never builds)
    pub cast_prefer: std::collections::HashSet<usize>,
    /// array fields of the typed globals (computed once; see Cpu::arr_fields)
    glob_arrs: Option<Vec<(u32, u32)>>,
    /// string literals the function under test references (func_literals): random char * inputs sometimes
    /// get one of them, so strcmp-style "does the argument name this command" paths are exercised
    pub lits: Vec<Vec<u8>>,
}

/// [start, end) of the array fields (count >= 2) inside a value of type tr at address a.
fn arr_walk(L: &Layout, tr: &TRef, a: u32, depth: u32, out: &mut Vec<(u32, u32)>) {
    if depth > 6 || out.len() > 200_000 {
        return;
    }
    match tr {
        TRef::S { t: Some(i), .. } => {
            let T = &L.types[*i];
            if T.union || T.is_enum {
                return;
            }
            for f in &T.fields {
                if f.bf.is_none() {
                    arr_walk(L, &f.t, a.wrapping_add(f.o), depth + 1, out);
                }
            }
        }
        TRef::A { n, of } => {
            let es = L.size(of);
            if es == 0 {
                return;
            }
            if *n >= 2 {
                out.push((a, a.wrapping_add(n * es)));
            }
            if matches!(**of, TRef::S { .. } | TRef::A { .. }) {
                for k in 0..(*n).min(16) {
                    arr_walk(L, of, a.wrapping_add(k * es), depth + 1, out);
                }
            }
        }
        _ => {}
    }
}

impl Ee {
    /// Cpu::arr_fields for the current world: its typed objects plus the typed globals.
    pub fn set_arr_fields(&mut self) {
        let L = self.L;
        if self.glob_arrs.is_none() {
            let mut g = Vec::new();
            for G in &L.globals {
                if G.a > 0 && G.a < u32::MAX as i64 {
                    arr_walk(L, &G.t, G.a as u32, 0, &mut g);
                }
            }
            self.glob_arrs = Some(g);
        }
        let mut v = self.glob_arrs.clone().unwrap();
        for &(_, a, t, n) in &self.w.objs {
            if let Some(k) = t {
                let ts = L.types[k].size;
                if ts == 0 {
                    continue;
                }
                let tr = TRef::S { t: Some(k), name: String::new() };
                for e in 0..(n / ts).min(16) {
                    arr_walk(L, &tr, a + e * ts, 0, &mut v);
                }
            }
        }
        v.sort_unstable();
        v.dedup();
        self.cpu.arr_fields = v;
    }

    pub fn new(L: &'static Layout, elf: &Elf, stubs: HashMap<u32, (StubKind, Option<(u32, Abi)>)>) -> Ee {
        let mut cpu = Cpu::new();
        for &(vaddr, off, filesz) in &elf.loads {
            cpu.mem.write(vaddr, &elf.data[off as usize..(off + filesz) as usize]).expect("ELF segment");
        }
        let mut d0 = 1u64 << 40;
        let mut d1 = 0u64;
        for n in [".data", ".sdata", ".sbss", ".bss"] {
            match elf.sections.iter().find(|s| s.name == n && s.addr != 0) {
                Some(s) => {
                    d0 = d0.min(s.addr as u64);
                    d1 = d1.max(s.addr as u64 + s.size as u64);
                }
                None => {}
            }
        }
        for &a in stubs.keys() {
            cpu.add_stub(a);
        }
        cpu.data_lo = d0 as u32;
        cpu.data_hi = d1 as u32;
        cpu.gl_sorted = L.gl_sorted_copy();
        let mut ee = Ee {
            L,
            cpu,
            image: None,
            stubs,
            setup_mode: false,
            data_range: (d0 as u32, d1 as u32),
            calls: Vec::new(),
            results: Vec::new(),
            w: World::new(PyRandom::new(0), false),
            cast_prefer: std::collections::HashSet::new(),
            glob_arrs: None,
            lits: Vec::new(),
        };
        ee.snapshot();
        ee
    }

    pub fn snapshot(&mut self) {
        self.image = Some(self.cpu.mem.snapshot());
    }

    pub fn reset(&mut self) {
        let img = self.image.take().unwrap();
        self.cpu.mem.restore(&img);
        self.image = Some(img);
        self.cpu.reset_regs();
        self.cpu.vu.reset();
        self.cpu.touched.clear();
        self.cpu.touched_order.clear();
        self.cpu.slot_reads.clear();
        self.cpu.unknown_writes.clear();
        self.calls.clear();
        self.results.clear();
    }

    /// A new world for a trial (sets the heap bounds the CPU checks).
    pub fn new_world(&mut self, rng: PyRandom, tame: bool) {
        self.w = World::new(rng, tame);
        self.cpu.heap_lo = HEAP;
        self.cpu.heap_hi = HEAP + HEAP_SIZE;
        self.cpu.heap_starts.clear();
        self.cpu.heap_ends.clear();
        self.cpu.arr_fields.clear();
    }

    // ---- registers / argument slots ---------------------------------------------------------------
    pub fn r(&self, i: usize) -> u64 {
        self.cpu.g[i]
    }
    pub fn wr_reg(&mut self, i: usize, v: u64) {
        self.cpu.w(i, v);
    }

    pub fn slot_w(&mut self, kind: SK, loc: u32, v: u128) -> TR<()> {
        if loc >= STK {
            let a = (self.r(29) as u32).wrapping_add(loc - STK);
            let n = if kind == SK::G128 { 16 } else { 8 };
            self.cpu.mem.write_u(a, v & mask(n), n as usize)?;
        } else if kind == SK::F || kind == SK::Fval {
            self.cpu.f[loc as usize] = v as u32;
        } else if kind == SK::G128 {
            self.cpu.wq(loc as usize, v);
        } else {
            self.cpu.w(loc as usize, v as u64);
        }
        Ok(())
    }

    pub fn slot_r(&self, kind: SK, loc: u32) -> TR<u128> {
        if loc >= STK {
            let a = (self.r(29) as u32).wrapping_add(loc - STK);
            let n = if kind == SK::G128 { 16 } else { 8 };
            let v = self.cpu.mem.read_u(a, n)?;
            return Ok(if kind == SK::F || kind == SK::Fval { v & 0xFFFF_FFFF } else { v });
        }
        Ok(match kind {
            SK::F | SK::Fval => self.cpu.f[loc as usize] as u128,
            SK::G128 => self.cpu.rq(loc as usize),
            _ => self.cpu.g[loc as usize] as u128,
        })
    }

    pub fn wild(&self, p: u64) -> bool {
        let p = (p & 0xFFFF_FFFF) as u32;
        let c = &self.cpu;
        if !(c.heap_lo <= p && p < c.heap_hi) {
            return false;
        }
        let i = c.heap_starts.partition_point(|&s| s <= p);
        i == 0 || p > c.heap_ends[i - 1]
    }

    fn check_ptr(&self, p: u64, what: &str) -> TR<()> {
        // a pointer argument of a mocked call: inside the heap but between objects, or past main RAM (32 MB;
        // the scratchpad aside), e.g. a "pointer" read from non-pointer bytes through an index past an array
        let p32 = (p & 0xFFFF_FFFF) as u32;
        let past_ram = p32 >= crate::mem::RAM_SIZE as u32 && !(crate::mem::SPR..crate::mem::SPR + 0x4000).contains(&p32);
        // just below the test heap: an object pointer minus a garbage offset (the ELF image ends far lower)
        let below_heap = (0x00F0_0000..self.cpu.heap_lo).contains(&p32);
        if self.wild(p) || past_ram || below_heap {
            return Err(TErr::Crash(format!(
                "out-of-bounds pointer 0x{:x} {what}: outside every object of the test world (garbage \
                 index/pointer in the random input)",
                p & 0xFFFF_FFFF
            )));
        }
        Ok(())
    }

    // ---- running ------------------------------------------------------------------------------------
    pub fn run(&mut self, entry: u32, sp: Option<u32>) -> TR<()> {
        self.cpu.w(29, sp.unwrap_or(ENTRY_SP) as u64);
        self.cpu.w(31, SENTINEL as u64);
        self.cpu.pc = entry;
        self.cpu.npc = entry.wrapping_add(4);
        let mut n = 0u64;
        let mut skip = false;
        loop {
            match self.cpu.run(SENTINEL, &mut n, MAX_INSNS, skip)? {
                Exit::Stop => return Ok(()),
                Exit::Stub(pc) => {
                    skip = !self.stub_hook(pc)?;
                }
            }
        }
    }

    /// At the entry of a stubbed function. true: handled (returned to $ra).
    fn stub_hook(&mut self, addr: u32) -> TR<bool> {
        let ret = self.r(31);
        let (kind, info) = self.stubs[&addr].clone();
        if self.setup_mode && kind == StubKind::Mock {
            return Ok(false);
        }
        match kind {
            StubKind::Alloc | StubKind::AllocAligned => {
                let (n, al) = if kind == StubKind::AllocAligned {
                    ((self.r(5) & 0xFFFF_FFFF) as u32, ((self.r(4) & 0xFFFF_FFFF) as u32).clamp(16, 4096).next_power_of_two())
                } else {
                    ((self.r(4) & 0xFFFF_FFFF) as u32, 16)
                };
                let p = self.alloc(if n == 0 { 1 } else { n }, al)?;
                self.cpu.mem.write(p, &vec![0u8; n as usize])?;
                self.w.allocs.push((p, n));
                self.cpu.w(2, p as u64);
            }
            StubKind::Free | StubKind::Ignore => self.cpu.w(2, 0),
            StubKind::Mock => self.mock_call(addr, info)?,
        }
        self.cpu.pc = ret as u32;
        self.cpu.npc = (ret as u32).wrapping_add(4);
        Ok(true)
    }

    fn mock_call(&mut self, addr: u32, info: Option<(u32, Abi)>) -> TR<()> {
        let L = self.L;
        let (fa, abi) = match info {
            Some((fa, abi)) if abi.ok => (fa, abi),
            _ => {
                self.calls.push((addr, None));
                self.results.push(Res { addr, kind: 'i', v: 0, bytes: None });
                self.cpu.w(2, 0);
                return Ok(());
            }
        };
        let f = &L.funcs[&fa];
        let mut args = Vec::new();
        let mut ref_args: Vec<(usize, u32)> = Vec::new();   // (param index, PS2 address) of reference arguments
        for s in &abi.slots {
            if matches!(s.name, SName::InChrg | SName::VttParm) {
                continue;
            }
            let v = self.slot_r(s.kind, s.loc)?;
            if let SName::This = s.name {
                self.check_ptr(v as u64, &format!("passed as this to 0x{addr:x}"))?;
                // `this` = null + member offset (a garbage null pointer's member object): the address scales
                // with the PS2 layout, the port's differs; the game never does this with valid input
                let p32 = v as u32;
                if p32 != 0 && p32 < 0x10_0000 {
                    return Err(TErr::Crash(format!(
                        "out-of-bounds index: null-based pointer 0x{p32:x} passed as this to 0x{addr:x} (garbage input; PS2-only layout)"
                    )));
                }
                args.push(Arg::P(v as u32));
                // a method of a plain-data local (MAm4::initFromQandV3 on the caller's result): filled like an
                // out-parameter (gen_test_tables.py: M_.out(this, ...) first)
                if f.kind == "method" && plain_this(L, f).is_some() {
                    ref_args.push((usize::MAX, v as u32));
                }
                continue;
            }
            let SName::Param(pi) = s.name else { unreachable!() };
            let tr = &f.params[pi];
            match s.kind {
                SK::F => args.push(Arg::F(v as u32)),
                SK::G128 | SK::Gval | SK::Fval | SK::Gref | SK::Valist | SK::Unk => args.push(Arg::X),
                _ => {
                    if tr.is_ptr() {
                        self.check_ptr(v as u64, &format!("passed to 0x{addr:x}"))?;
                        let p32 = v as u32;
                        if p32 != 0 && p32 < 0x10_0000 && !matches!(tr.pointee(), TRef::V) {
                            // null + a member offset / garbage index (a typed pointer into the PS2's kernel
                            // memory): its value depends on PS2 struct sizes; void * may carry small tags
                            return Err(TErr::Crash(format!(
                                "out-of-bounds index: null-based pointer 0x{p32:x} passed to 0x{addr:x} \
                                 (garbage input; PS2-only layout)"
                            )));
                        }
                        if s.loc < 32 {
                            if let Some(m) = self.cpu.prov_ptr_oob_e(s.loc as usize, false) {
                                return Err(TErr::Crash(format!("{m} (passed to 0x{addr:x})")));
                            }
                        }
                        args.push(Arg::P(v as u32));
                        if matches!(tr, TRef::R(_)) || plain_out(L, tr) {
                            ref_args.push((pi, v as u32));
                        }
                    } else if let TRef::F { .. } = tr {
                        args.push(Arg::X);
                    } else {
                        let sz = match L.size(tr) {
                            0 => 4,
                            x => x,
                        };
                        let mut x = (v & mask(sz)) as u64;
                        if let TRef::B = tr {
                            x = (x != 0) as u64;
                        }
                        args.push(Arg::I(x, sz));
                    }
                }
            }
        }
        let ctor_this = match args.first() {
            Some(Arg::P(t)) if f.kind == "ctor" && *t != 0 => Some(*t),
            _ => None,
        };
        self.calls.push((addr, Some(args)));
        // A mocked callee's result may point to an object even late in a long loop (budget used up).
        if self.w.budget < RET_BUDGET {
            self.w.budget = RET_BUDGET;
        }
        let tr = &f.ret;
        // A mocked constructor leaves its object as it was (stack garbage for a temporary), and the code under
        // test then walks it (a copy constructor following garbage list links crashes every trial). Build the
        // object the way the world builder does (valid containers, vtables) in place, and replay the same
        // state on the native side ('b' result: v = the PS2 object, bytes = its image).
        let ctor_key = f.cls.as_deref().and_then(|c| L.by_key.get(c).copied()).filter(|&k| L.types[k].size > 0 && !L.types[k].is_enum);
        let res: (char, u64, Option<Vec<u8>>) = match abi.ret {
            RetClass::Void if ctor_this.is_some() && ctor_key.is_some() => {
                let (a, k) = (ctor_this.unwrap(), ctor_key.unwrap());
                let size = L.types[k].size;
                let tr = TRef::S { t: Some(k), name: String::new() };
                self.fill(&tr, a, 1, Some(k), 0, "")?;
                let buf = self.cpu.mem.read_vec(a, size as usize)?;
                self.cpu.w(2, a as i32 as i64 as u64);   // GCC2 constructors return `this`
                ('b', a as u64, Some(buf))
            }
            RetClass::Void => {
                if f.kind == "ctor" {
                    // GCC2 constructors return `this` in $v0 (callers use it: CAnimClip ctor in CAnimClipsModule)
                    let t = ctor_this.unwrap_or((self.r(4) & 0xFFFF_FFFF) as u32);
                    self.cpu.w(2, t as i32 as i64 as u64);
                }
                ('v', 0, None)
            }
            RetClass::F0 => {
                let x = self.rand_float();
                let b = (x as f32).to_bits();
                self.fw0(x);
                ('f', b as u64, None)
            }
            RetClass::V0 => {
                if tr.is_ptr() {
                    let p = self.pointee(tr.pointee(), 1, matches!(tr, TRef::R(_)))?;
                    self.cpu.w(2, p as u64);
                    ('p', p as u64, None)
                } else if let TRef::F { .. } = tr {
                    let v = self.w.rng.getrandbits(64) as u64;
                    self.cpu.w(2, v);
                    ('x', 0, None)
                } else {
                    let sz = match L.size(tr) {
                        0 => 4,
                        x => x,
                    };
                    let mut v: u128 =
                        if let TRef::B = tr { self.w.rng.randint(0, 1) as u128 } else { self.rand_int(sz, tr.unsigned()) };
                    if let TRef::E { .. } = tr {
                        v = self.rand_enum(tr) as u128;
                    }
                    let signed = !tr.unsigned() && !matches!(tr, TRef::B) && (v >> (8 * sz - 1)) & 1 != 0;
                    let sv: i128 = if signed { v as i128 - (1i128 << (8 * sz)) } else { v as i128 };
                    // the EE keeps 32-bit values sign-extended in its 64-bit registers (an unsigned int too)
                    let reg = if sz == 4 { sv as i32 as i64 as u64 } else { sv as u64 };
                    self.cpu.w(2, reg);
                    ('i', sv as u64, None)
                }
            }
            RetClass::F0s => {
                let x = self.rand_float();
                let b = (x as f32).to_bits();
                self.fw0(x);
                ('b', 0, Some(b.to_le_bytes().to_vec()))
            }
            RetClass::V0q | RetClass::V0s => {
                let buf = self.random_bytes_of(tr)?;
                let mut v: u128 = 0;
                for (i, b) in buf.iter().enumerate().take(16) {
                    v |= (*b as u128) << (8 * i);
                }
                if abi.ret == RetClass::V0q {
                    self.cpu.wq(2, v);
                } else {
                    self.cpu.w(2, v as u64);
                }
                ('b', 0, Some(buf))
            }
            RetClass::Sret => {
                let dst = (self.r(4) & 0xFFFF_FFFF) as u32;
                let buf = self.random_bytes_of(tr)?;
                self.cpu.mem.write(dst, &buf)?;
                ('b', 0, Some(buf))
            }
        };
        self.results.push(Res { addr, kind: res.0, v: res.1, bytes: res.2 });
        // Out-parameters: a reference argument into the frame of the function under test (a local the
        // caller passes for the callee to fill: GetActor(name, CAutoPtr &), GetFlags(name, int &)) gets
        // random contents of its type, like the real callee would write; the native mock replays the same
        // bytes ('o' results, one per reference parameter, in order; empty = not written).
        if std::env::var("DPL_OUTPARAMS").map_or(true, |v| v != "0") && f.kind != "ctor" && f.kind != "dtor" {
            let sp = (self.r(29) & 0xFFFF_FFFF) as u32;
            for (pi, v) in ref_args {
                let this_t;
                let to: &TRef = if pi == usize::MAX {
                    this_t = TRef::S { t: plain_this(L, f), name: String::new() };
                    &this_t
                } else {
                    let (TRef::R(to) | TRef::P(to)) = &f.params[pi] else { continue };
                    to
                };
                let n = L.size(to);
                let bytes = if v >= sp && n > 0 && n <= 4096 && v.saturating_add(n) <= ENTRY_SP {
                    self.fill(to, v, 2, None, 0, "")?;
                    Some(self.cpu.mem.read_vec(v, n as usize)?)
                } else {
                    None
                };
                // v: the local's PS2 address (rt.cpp out_map_push maps pointers into it to the native local)
                let v = if bytes.is_some() { v as u64 } else { 0 };
                self.results.push(Res { addr, kind: 'o', v, bytes });
            }
        }
        Ok(())
    }

    /// $f0 = clamp(x) (EE.fw)
    fn fw0(&mut self, x: f64) {
        let x = if x.is_nan() || x.is_infinite() {
            if x.is_nan() {
                3.4028234663852886e38
            } else {
                3.4028234663852886e38f64.copysign(x)
            }
        } else {
            x.clamp(-3.4028234663852886e38, 3.4028234663852886e38)
        };
        self.cpu.f[0] = (x as f32).to_bits();
    }

    // ---- the VU0 boot: the game's own maLoadVu0MicroCode, VIF0 DMA replayed ------------------------
    pub fn boot_vu0(&mut self, elf: &Elf) {
        let Some(sym) = elf.symbols.iter().find(|s| s.name == "maLoadVu0MicroCode__Fv") else { return };
        self.cpu.io_hook = true;
        self.reset();
        self.setup_mode = true;
        let r = self.run(sym.value, None);
        self.setup_mode = false;
        self.cpu.io_hook = false;
        if let Err(e) = r {
            panic!("VU0 boot failed: {e:?}");
        }
        self.snapshot();
    }

    // ==============================================================================================
    // World: random PS2-layout objects in emulator memory
    pub fn alloc(&mut self, n: u32, align: u32) -> TR<u32> {
        let al = align as u64;
        let a = (self.w.next + al - 1) & !(al - 1);
        self.w.next = a + n as u64 + (n as u64).max(1024);
        self.cpu.heap_starts.push(a as u32);
        self.cpu.heap_ends.push((a + (n as u64).max(1)).min(u32::MAX as u64) as u32);
        if self.w.next > (HEAP + HEAP_SIZE) as u64 {
            return Err(TErr::Unsupported("world too large".into()));
        }
        Ok(a as u32)
    }

    pub fn rand_int(&mut self, sz: u32, _unsigned: bool) -> u128 {
        let rng = &mut self.w.rng;
        let r = rng.random();
        let m = mask(sz);
        if self.w.tame {
            let v: i128 = if r < 0.6 {
                [0, 1, 2, 3][rng.choice_idx(4)]
            } else if r < 0.95 {
                rng.randint(0, 16) as i128
            } else {
                -1
            };
            return (v as u128) & m;
        }
        let v: i128 = if r < 0.25 {
            [0, 1, 2, 3][rng.choice_idx(4)]
        } else if r < 0.35 {
            -1
        } else if r < 0.7 {
            rng.randint(-100, 100) as i128
        } else {
            rng.getrandbits(8 * sz) as i128
        };
        (v as u128) & m
    }

    pub fn rand_float(&mut self) -> f64 {
        let rng = &mut self.w.rng;
        let r = rng.random();
        if r < 0.15 {
            return [0.0, 1.0, -1.0, 0.5][rng.choice_idx(4)];
        }
        if r < 0.6 {
            return crate::pyfmt::round(rng.uniform(-2.0, 2.0), 4);
        }
        crate::pyfmt::round(rng.uniform(-1000.0, 1000.0), 3)
    }

    pub fn rand_enum(&mut self, tr: &TRef) -> u32 {
        let vals: Vec<i64> = match tr {
            TRef::E { t: Some(i) } => self.L.types[*i].vals.clone(),
            _ => vec![],
        };
        let vals = if vals.is_empty() { vec![0] } else { vals };
        let i = self.w.rng.choice_idx(vals.len());
        vals[i] as u32
    }

    /// An enum argument: a value below the enum's count member when it has one (past it, the value indexes past
    /// the arrays it sizes: no valid caller passes it), else any value (rand_enum).
    pub fn rand_enum_arg(&mut self, tr: &TRef) -> u32 {
        if let TRef::E { t: Some(i) } = tr {
            let T = &self.L.types[*i];
            if let Some(lim) = T.lim {
                let vals: Vec<i64> = T.vals.iter().copied().filter(|v| *v < lim).collect();
                if !vals.is_empty() {
                    let j = self.w.rng.choice_idx(vals.len());
                    return vals[j] as u32;
                }
            }
        }
        self.rand_enum(tr)
    }

    pub fn random_bytes_of(&mut self, tr: &TRef) -> TR<Vec<u8>> {
        let n = self.L.size(tr);
        let a = self.alloc(n.max(1), 16)?;
        self.fill(tr, a, 2, None, 0, "")?;
        Ok(self.cpu.mem.read_vec(a, n as usize)?)
    }

    pub fn wr(&mut self, a: u32, v: u128, n: u32) -> TR<()> {
        Ok(self.cpu.mem.write_u(a, v & mask(n), n as usize)?)
    }

    pub fn new_struct(&mut self, key: usize, depth: u32, concrete: bool) -> TR<u32> {
        let (mut key, mut off) = (key, 0u32);
        if concrete {
            let mut choices = self.L.concrete_for(key);
            // a class the code casts to, or one that has such a class as a base (QueryInterface returns an
            // IAtom the code downcasts to QueryGameInterface<IMovingObject>: an object that is one)
            // Most-derived targets first: a function that casts to both QueryGameInterface<IMovingObject> and
            // its base IMovingObject means the former (any IMovingObject would also pass the base test).
            // (class c, offset of `key` in c): with several `key` bases (an IQueryActorInterface in each
            // QueryGameInterface<X>), the pointer must be the one inside the target: off = (T in c) + (key in T)
            let k0 = key;
            let fits = |L: &Layout, c: (usize, u32), pre: &std::collections::HashSet<usize>| pre.iter().any(|&t| {
                let in_t = L.base_offsets(t, k0);
                if in_t.is_empty() {
                    return L.is_a(c.0, t);
                }
                L.base_offsets(c.0, t).iter().any(|&ot| in_t.iter().any(|&ok| ot + ok == c.1))
            });
            let most: std::collections::HashSet<usize> = self.cast_prefer.iter().copied()
                .filter(|&t| !self.cast_prefer.iter().any(|&u| u != t && self.L.is_a(u, t)))
                .collect();
            if choices.iter().any(|&c| fits(self.L, c, &most)) {
                choices.retain(|&c| fits(self.L, c, &most));
            } else if choices.iter().any(|&c| fits(self.L, c, &self.cast_prefer)) {
                choices.retain(|&c| fits(self.L, c, &self.cast_prefer));
            }
            if std::env::var("DPL_HINTS_DEBUG").is_ok() && !self.cast_prefer.is_empty() {
                let v: Vec<String> = choices.iter().map(|c| format!("{}+{}", self.L.types[c.0].key, c.1)).collect();
                eprintln!("new_struct {} -> {:?}", self.L.types[key].key, v);
            }
            if !choices.is_empty() {
                let i = self.w.rng.choice_idx(choices.len());
                key = choices[i].0;
                off = choices[i].1;
            }
        }
        let size = self.L.types[key].size;
        // a struct ending in a one-element array (`Lod lod_m[1]`, `models_m[1]`) is a variable-length header:
        // the code reads past it. Room for 3 more of it, filled like the first (an array of the type).
        let n = if self.flexible_tail(key) { 4 } else { 1 };
        let a = self.alloc((size * n).max(1), 16)?;
        let oid = self.w.objs.len();
        self.w.objs.push((oid, a, Some(key), size * n));
        let tr = TRef::S { t: Some(key), name: String::new() };
        for i in 0..n {
            self.fill(&tr, a + i * size, depth, Some(key), 0, "")?;
        }
        let init = self.cpu.mem.read_vec(a, (size * n) as usize)?;
        self.w.inits.insert(oid, init);
        Ok(a + off)
    }

    /// The type's last field is a one-element array that ends the struct (C's variable-length tail idiom).
    fn flexible_tail(&self, key: usize) -> bool {
        let t = &self.L.types[key];
        if t.is_enum || t.size == 0 {
            return false;
        }
        let Some(last) = t.fields.iter().filter(|f| !f.skip).max_by_key(|f| f.o) else { return false };
        matches!(last.t, TRef::A { n: 1, .. }) && last.o + self.L.size(&last.t) >= t.size
    }

    /// A small struct of plain numbers (MAv4, MAm4, MAv3...): a pointer to one is usually an array of them
    /// (`MAv4 *boundingBox` = 8 corners).
    fn plain_small(&self, key: usize) -> bool {
        let t = &self.L.types[key];
        fn plain(L: &Layout, tr: &TRef, depth: u32) -> bool {
            match tr {
                TRef::I { .. } | TRef::F { .. } | TRef::B => true,
                TRef::A { of, .. } => plain(L, of, depth),
                TRef::S { t: Some(i), .. } if depth < 4 && !L.types[*i].is_enum =>
                    L.types[*i].vt.is_empty() && L.types[*i].fields.iter().all(|f| f.skip || plain(L, &f.t, depth + 1)),
                _ => false,
            }
        }
        !t.is_enum && t.size > 0 && t.size <= 64 && t.vt.is_empty() && !t.fields.is_empty()
            && t.fields.iter().all(|f| f.skip || plain(self.L, &f.t, 0))
    }

    pub fn new_array(&mut self, key: usize, depth: u32) -> TR<u32> {
        let es = self.L.types[key].size.max(1);
        let n = 1.max(32.min(32768 / es));
        let a = self.alloc(es * n, 16)?;
        let oid = self.w.objs.len();
        self.w.objs.push((oid, a, Some(key), es * n));
        let tr = TRef::S { t: Some(key), name: String::new() };
        for i in 0..n {
            self.fill(&tr, a + i * es, depth, Some(key), 0, "")?;
        }
        let init = self.cpu.mem.read_vec(a, (es * n) as usize)?;
        self.w.inits.insert(oid, init);
        Ok(a)
    }

    pub fn new_bytes(&mut self, n: u32, text: bool) -> TR<u32> {
        let a = self.alloc(n, 16)?;
        let oid = self.w.objs.len();
        self.w.objs.push((oid, a, None, n));
        if text && !self.lits.is_empty() && self.w.rng.random() < 1.0 / 3.0 {
            // one of the function's string literals (exact, or with its letters' case flipped for strcasecmp)
            let i = self.w.rng.choice_idx(self.lits.len());
            let mut s = self.lits[i].clone();
            if self.w.rng.random() < 0.25 {
                for c in s.iter_mut() {
                    if c.is_ascii_alphabetic() {
                        *c ^= 0x20;
                    }
                }
            }
            s.truncate(n as usize - 1);
            s.resize(n as usize, 0);
            self.cpu.mem.write(a, &s)?;
        } else if text {
            const CH: &[u8] = b"abcdefghij_0123";
            let len = self.w.rng.randint(0, n as i64 - 1) as usize;
            let mut s: Vec<u8> = (0..len).map(|_| CH[self.w.rng.choice_idx(CH.len())]).collect();
            s.resize(n as usize, 0);
            self.cpu.mem.write(a, &s)?;
        } else {
            let s: Vec<u8> = (0..n).map(|_| self.w.rng.getrandbits(8) as u8).collect();
            self.cpu.mem.write(a, &s)?;
        }
        let init = self.cpu.mem.read_vec(a, n as usize)?;
        self.w.inits.insert(oid, init);
        Ok(a)
    }

    pub fn pointee(&mut self, tr: &TRef, depth: u32, force: bool) -> TR<u32> {
        if !force {
            // the budget bounds nested objects only: a direct pointer field of an argument / `this` (depth 0)
            // always gets its object, or a big `this` (CPlayerDriverBehaviour: 63 input handles before
            // m_pCharacter) leaves its later fields null in every trial
            if depth > self.w.maxdepth || (self.w.budget <= 0 && depth > 0) {
                return Ok(0);
            }
            if !self.w.tame && self.w.rng.random() < 0.15 {
                return Ok(0);
            }
        }
        self.w.budget -= 1;
        match tr {
            TRef::S { t: Some(i), .. } if !self.L.types[*i].is_enum && self.plain_small(*i) => {
                let es = self.L.types[*i].size;
                let a = self.alloc(es * 8, 16)?;
                let oid = self.w.objs.len();
                self.w.objs.push((oid, a, Some(*i), es * 8));
                for k in 0..8 {
                    self.fill(tr, a + k * es, depth + 1, Some(*i), 0, "")?;
                }
                let init = self.cpu.mem.read_vec(a, (es * 8) as usize)?;
                self.w.inits.insert(oid, init);
                return Ok(a);
            }
            TRef::S { t: Some(i), .. } if !self.L.types[*i].is_enum => return self.new_struct(*i, depth + 1, true),
            TRef::P(to) | TRef::R(to) if self.w.tame || force => {
                let cell = self.new_bytes(16, false)?;
                let oid = self.w.objs.len() - 1;
                self.w.ptr_cells.insert(oid);
                let p = self.pointee(to, depth + 1, false)?;
                self.wr(cell, p as u128, 4)?;
                let init = self.cpu.mem.read_vec(cell, 16)?;
                self.w.inits.insert(oid, init);
                return Ok(cell);
            }
            TRef::P(_) | TRef::R(_) | TRef::A { .. } | TRef::Fn => return Ok(0),
            TRef::I { s: 1, .. } => return self.new_bytes(32, true),
            // a float * is usually a vector or a matrix (phObjectTransform...): 16 floats, float values
            TRef::F { s: 4 } => {
                let a = self.alloc(64, 16)?;
                let oid = self.w.objs.len();
                self.w.objs.push((oid, a, None, 64));
                for i in 0..16 {
                    let x = self.rand_float();
                    self.wr(a + 4 * i, (x as f32).to_bits() as u128, 4)?;
                }
                let init = self.cpu.mem.read_vec(a, 64)?;
                self.w.inits.insert(oid, init);
                return Ok(a);
            }
            // a void * is a buffer (replay snapshots, creation data...): room for a small struct
            TRef::V | TRef::O { s: 0 } => return self.new_bytes(128, false),
            _ => {}
        }
        let n = self.L.size(tr).max(4);
        self.new_bytes(n.max(16).min(4096), false)
    }

    pub fn fill(&mut self, tr: &TRef, a: u32, depth: u32, top: Option<usize>, boff: u32, vkey: &str) -> TR<()> {
        let L = self.L;
        if self.w.vptr_only && !matches!(tr, TRef::A { .. } | TRef::S { .. }) {
            return Ok(());
        }
        match tr {
            TRef::I { s, u } => {
                let v = self.rand_int(*s, *u);
                self.wr(a, v, *s)?;
            }
            TRef::B => {
                let v = self.w.rng.randint(0, 1);
                self.wr(a, v as u128, 1)?;
            }
            TRef::F { s } => {
                let x = self.rand_float();
                if *s == 4 {
                    self.wr(a, (x as f32).to_bits() as u128, 4)?;
                } else {
                    self.cpu.mem.write(a, &x.to_le_bytes())?;
                }
            }
            TRef::E { .. } => {
                let v = self.rand_enum(tr);
                self.wr(a, v as u128, 4)?;
            }
            TRef::Q => {
                for i in 0..4 {
                    let x = self.rand_float();
                    self.wr(a + 4 * i, (x as f32).to_bits() as u128, 4)?;
                }
            }
            TRef::P(to) => {
                let p = self.pointee(to, depth, false)?;
                self.wr(a, p as u128, 4)?;
            }
            TRef::R(to) => {
                let p = self.pointee(to, depth, true)?;
                self.wr(a, p as u128, 4)?;
            }
            TRef::A { n, of } => {
                let es = L.size(of);
                for i in 0..*n {
                    // elements 4..7 one level deeper; from 8 on no pointees at all, so one long pointer
                    // array (63 Input handles in CPlayerDriverBehaviour) can't use up the whole world budget
                    let d = if i > 7 { self.w.maxdepth + 1 } else if i > 3 { depth + 1 } else { depth };
                    self.fill(of, a + i * es, d, None, 0, "")?;
                }
            }
            TRef::O { s } => {
                if *s != 0 {
                    let b: Vec<u8> = (0..*s).map(|_| self.w.rng.getrandbits(8) as u8).collect();
                    self.cpu.mem.write(a, &b)?;
                }
            }
            TRef::S { t, .. } => {
                let Some(ti) = *t else { return Ok(()) };
                let T = &L.types[ti];
                if T.is_enum {
                    return Ok(());
                }
                // sValue (vehicle tweak table) holds float bits in a uint32 that the game reads with a bit cast:
                // random ints there are NaN patterns on the PC (the PS2 FPU has none), so give it float bits.
                if T.key == "sValue" && !self.w.vptr_only {
                    let x = self.rand_float();
                    self.wr(a, (x as f32).to_bits() as u128, 4)?;
                    return Ok(());
                }
                let top = top.unwrap_or(ti);
                for f in &T.fields {
                    let fa = a + f.o;
                    if f.skip {
                        if f.n == "__vtable" {
                            let vt = &L.types[top];
                            let v = if boff == 0 {
                                vt.vt_get("")
                            } else {
                                match vt.vt_get(&T.key) {
                                    Some(x) if x != 0 => Some(x),
                                    _ => vt.vt_get(vkey).or(Some(0)),
                                }
                            };
                            self.wr(fa, v.unwrap_or(0) as u128, 4)?;
                        }
                        continue;
                    }
                    if self.w.vptr_only && f.bf.is_some() {
                        continue;
                    }
                    if let Some((off, width)) = f.bf {
                        let nb = (off + width + 7) / 8;
                        let cur = self.cpu.mem.read_u(fa, nb as usize)?;
                        let m: u128 = (if width >= 128 { u128::MAX } else { (1u128 << width) - 1 }) << off;
                        let r = self.w.rng.getrandbits(width);
                        let cur = (cur & !m) | ((r << off) & m);
                        self.wr(fa, cur, nb)?;
                        continue;
                    }
                    if f.base {
                        let vt = &L.types[top];
                        let nb = boff + f.o;
                        let bname = match &f.t {
                            TRef::S { t: Some(b), .. } => L.types[*b].key.as_str(),
                            TRef::S { name, .. } => name.as_str(),
                            _ => "",
                        };
                        let k: String = if vt.vt_has(bname) {
                            bname.to_string()
                        } else if nb == boff {
                            vkey.to_string()
                        } else {
                            bname.to_string()
                        };
                        self.fill(&f.t, fa, depth, Some(top), nb, &k)?;
                    } else if self.w.vptr_only {
                        self.fill(&f.t, fa, depth, None, 0, "")?;
                    } else if let Some(n) = field_index_limit(&T.key, &f.n) {
                        let v = self.w.rng.randint(0, n as i64 - 1);
                        self.wr(fa, v as u128, L.size(&f.t))?;
                    } else {
                        self.fill(&f.t, fa, depth, None, 0, "")?;
                    }
                    if T.union {
                        break;
                    }
                }
                if !self.w.vptr_only {
                    self.fix_container(ti, a)?;
                }
            }
            _ => {}
        }
        Ok(())
    }

    /// fuz containers in a state the game can build. Random bytes give a fixed_list garbage node links and a
    /// fixed_vector a garbage size, so nearly every function walking one crashes the PS2 on every trial (nothing
    /// is compared). fixed_list: 0..4 nodes from the start of the storage, linked in order through the m_end
    /// sentinel, m_next_free at the first unused node. fixed_vector: m_size within its capacity.
    fn fix_container(&mut self, ti: usize, a: u32) -> TR<()> {
        let L = self.L;
        let T = &L.types[ti];
        let field = |T: &crate::layout::Type, n: &str| T.fields.iter().find(|f| f.n == n && !f.skip && f.bf.is_none()).map(|f| (f.o, f.t.clone()));
        if let (Some((ao, TRef::S { t: Some(at), .. })), Some((eo, _))) = (field(T, "m_allocator"), field(T, "m_end")) {
            let A = &L.types[at];
            let (Some((xo, TRef::A { n, of })), Some((nfo, _)), Some((nuo, _)), Some((szo, _))) =
                (field(A, "m_array"), field(A, "m_next_free"), field(A, "m_num_freed"), field(A, "m_size")) else { return Ok(()) };
            // only typed node storage (fixed_node<T,...> / fixed_list_node<T>): raw a4/a8/a16 cells (an element
            // type the generator could not name) keep PS2 bytes the native side can't translate
            let typed = match &*of {
                TRef::S { t: Some(k), .. } => {
                    let key = L.types[*k].key.as_str();
                    key.starts_with("fixed_node<") || key.starts_with("fuz::fixed_node<") || key.starts_with("fixed_list_node<")
                }
                _ => false,
            };
            if n == 0 {
                return Ok(());
            }
            let ns = L.size(&of);
            let base = a + ao + xo;
            let end = a + eo;
            // untyped storage: an empty list (no node bytes to translate), still a state the game can build
            let k = if typed { self.w.rng.randint(0, n.min(4) as i64) as u32 } else { 0 };
            let node = |i: u32| base + i * ns;
            for i in 0..k {
                let prev = if i == 0 { end } else { node(i - 1) };
                let next = if i + 1 == k { end } else { node(i + 1) };
                self.wr(node(i), prev as u128, 4)?;
                self.wr(node(i) + 4, next as u128, 4)?;
            }
            let (first, last) = if k == 0 { (end, end) } else { (node(0), node(k - 1)) };
            self.wr(end, last as u128, 4)?;
            self.wr(end + 4, first as u128, 4)?;
            self.wr(a + ao + nfo, node(k) as u128, 4)?;
            self.wr(a + ao + nuo, 0, 4)?;
            self.wr(a + ao + szo, k as u128, 4)?;
            return Ok(());
        }
        if let (Some((_, TRef::A { n, .. })), Some((szo, TRef::I { s: 4, .. }))) = (field(T, "m_array"), field(T, "m_size")) {
            if T.key.contains("fixed_vector<") && n > 0 {
                let k = self.w.rng.randint(0, n.min(8) as i64) as u32;
                self.wr(a + szo, k as u128, 4)?;
            }
        }
        Ok(())
    }
}

impl World {
    pub fn new(rng: PyRandom, tame: bool) -> World {
        World {
            rng,
            tame,
            next: HEAP as u64,
            objs: Vec::new(),
            inits: HashMap::new(),
            allocs: Vec::new(),
            budget: if tame { 160 } else { 48 },
            maxdepth: if tame { 4 } else { 2 },
            sret_oid: None,
            ptr_cells: std::collections::HashSet::new(),
            vptr_only: false,
            tails: HashMap::new(),
            p32: Vec::new(),
        }
    }
}

/// Class invariants of index fields: (class, field) -> the field holds 0..n-1 in every object the game builds,
/// since it indexes a fixed array of that class. A value outside reads past the array, into other fields
/// at PS2 offsets the native layout doesn't share, so no port could match it.
fn field_index_limit(class: &str, field: &str) -> Option<u32> {
    match (class, field) {
        ("HamsterRandomClass", "m_index") => Some(17),   // m_state[17]: seed() and asInt32 keep it in 0..16
        _ => None,
    }
}

/// Minimum world budget (objects) left for each mocked callee result.
const RET_BUDGET: i64 = 2;

/// A pointer parameter a mock fills like a reference out-parameter when it points into the caller's frame
/// (phObjectGetVelocity(obj, &v)): a pointer to plain data (no vtable). Same rule as gen_test_tables.py plain_out.
pub fn plain_out(L: &Layout, tr: &TRef) -> bool {
    let TRef::P(to) = tr else { return false };
    match &**to {
        TRef::I { .. } | TRef::E { .. } | TRef::B | TRef::F { .. } | TRef::Q | TRef::P(_) => true,
        TRef::S { t: Some(k), .. } => L.types[*k].vt.is_empty() && L.types[*k].size > 0,
        _ => false,
    }
}

/// The class of a method whose `this` a mock fills like an out-parameter: plain data (no vtable), non-zero size.
pub fn plain_this(L: &Layout, f: &Func) -> Option<usize> {
    let k = *L.by_key.get(f.cls.as_deref()?)?;
    (L.types[k].vt.is_empty() && L.types[k].size > 0 && !L.types[k].is_enum).then_some(k)
}
