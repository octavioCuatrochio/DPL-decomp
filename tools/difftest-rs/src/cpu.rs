//! PS2 Emotion Engine (R5900) interpreter: a transcription of tools/eecpu.py.
//! MIPS III + movz/movn/pref, 128-bit GPRs (lq/sq, MMI), HI1/LO1, the EE FPU (single precision, no
//! Inf/NaN/denormals, truncating; ACC/madd), COP2 = VU0 (vu0.rs). Exact delay slots and branch-likely.
use crate::mem::{Fault, Mem, R, RAM_SIZE};
use crate::vu0::{ff, vf_val, MAXF, VU0};
use std::collections::HashSet;

const M32: u64 = 0xFFFF_FFFF;
/// provenance of a register: (kind, lo, hi, stored, anchor)
type Tg = (u8, u32, u32, bool, u32);

#[inline]
fn sx32(v: i64) -> u64 {
    (v as i32) as i64 as u64
}
#[inline]
fn s32(v: u64) -> i64 {
    (v as u32 as i32) as i64
}
#[inline]
fn s64(v: u64) -> i64 {
    v as i64
}

pub enum Exit {
    Stop,
    Stub(u32),
}

pub struct Cpu {
    pub mem: Mem,
    pub vu: VU0,
    pub g: [u64; 32],
    pub gh: [u64; 32],
    pub hi: u64,
    pub lo: u64,
    pub hi1: u64,
    pub lo1: u64,
    pub sa: u64,
    pub f: [u32; 32],
    pub fcc: u32,
    pub facc: u32,
    pub fcr31: u32,
    pub pc: u32,
    pub npc: u32,
    pub count: u32,
    // decoded words: the first word seen at each pc is kept (eecpu's decode cache is never invalidated)
    code: Vec<Option<Box<[u64; 1024]>>>,
    stubs: Vec<u64>, // bitset over RAM word addresses
    pub data_lo: u32,
    pub data_hi: u32,
    pub heap_lo: u32,
    pub heap_hi: u32,
    pub heap_starts: Vec<u32>,
    pub heap_ends: Vec<u32>,
    pub gl_sorted: Vec<(i64, u32, usize)>, // Layout::global_at for the data hook
    pub touched: HashSet<usize>,
    pub touched_order: Vec<usize>,
    /// (address, slot count) of hamster::g_aSingletons; the slots read are recorded in `slot_reads`
    pub slot_global: Option<(i64, u32)>,
    pub slot_reads: HashSet<u32>,
    pub unknown_writes: HashSet<u32>,
    pub io_hook: bool,
    /// Pointer provenance (out-of-bounds trial detection, user decision 2026-12-11): per GPR the value it
    /// was tagged at, a kind (0 none, 1 object [lo,hi), 2 %hi(...) half of a global address) and the range.
    /// A tag is valid only while the register still holds that value; otherwise the object holding the
    /// register's value is used. A load/store whose base register is tagged with an object but addresses
    /// memory outside it is a garbage index/count running off its array into another test object: the PS2
    /// result there depends on PS2-only layout, so the trial is skipped like a PS2 out-of-bounds crash.
    ptag: [(u64, u8, u32, u32, u32); 32],
    pub prov: bool,
    /// [start, end) of every array field (count >= 2) of the test world's typed objects and globals,
    /// sorted by start: an indexed access must stay inside the array field its anchor + offset selects
    pub arr_fields: Vec<(u32, u32)>,
}

impl Cpu {
    pub fn new() -> Cpu {
        Cpu {
            mem: Mem::new(),
            vu: VU0::new(),
            g: [0; 32],
            gh: [0; 32],
            hi: 0,
            lo: 0,
            hi1: 0,
            lo1: 0,
            sa: 0,
            f: [0; 32],
            fcc: 0,
            facc: 0,
            fcr31: 0,
            pc: 0,
            npc: 0,
            count: 0,
            code: (0..(RAM_SIZE as usize >> 12)).map(|_| None).collect(),
            stubs: vec![0; (RAM_SIZE as usize >> 2) / 64],
            data_lo: 0,
            data_hi: 0,
            heap_lo: 0,
            heap_hi: 0,
            heap_starts: Vec::new(),
            heap_ends: Vec::new(),
            gl_sorted: Vec::new(),
            touched: HashSet::new(),
            touched_order: Vec::new(),
            slot_global: None,
            slot_reads: HashSet::new(),
            unknown_writes: HashSet::new(),
            io_hook: false,
            ptag: [(0, 0, 0, 0, 0); 32],
            arr_fields: Vec::new(),
            prov: std::env::var("DPL_PROV").map(|v| v != "0").unwrap_or(true),
        }
    }

    pub fn add_stub(&mut self, a: u32) {
        if (a as u64) < RAM_SIZE {
            let i = (a >> 2) as usize;
            self.stubs[i >> 6] |= 1 << (i & 63);
        }
    }
    pub fn del_stub(&mut self, a: u32) {
        if (a as u64) < RAM_SIZE {
            let i = (a >> 2) as usize;
            self.stubs[i >> 6] &= !(1 << (i & 63));
        }
    }
    #[inline]
    fn is_stub(&self, a: u32) -> bool {
        if a & 3 != 0 || (a as u64) >= RAM_SIZE {
            return false;
        }
        let i = (a >> 2) as usize;
        self.stubs[i >> 6] & (1 << (i & 63)) != 0
    }

    pub fn reset_regs(&mut self) {
        self.g = [0; 32];
        self.gh = [0; 32];
        self.hi = 0;
        self.lo = 0;
        self.hi1 = 0;
        self.lo1 = 0;
        self.sa = 0;
        self.f = [0; 32];
        self.fcc = 0;
        self.facc = 0;
        self.fcr31 = 0;
        self.count = 0;
        self.ptag = [(0, 0, 0, 0, 0); 32];
    }

    // ---- pointer provenance ------------------------------------------------------------------------
    /// The test object (heap allocation or sized global) holding address a.
    fn obj_at(&self, a: u32) -> Option<(u32, u32)> {
        if self.heap_hi == 0 {
            return None;
        }
        if self.heap_lo <= a && a < self.heap_hi {
            let i = self.heap_starts.partition_point(|&s| s <= a);
            if i > 0 && a < self.heap_ends[i - 1] {
                return Some((self.heap_starts[i - 1], self.heap_ends[i - 1]));
            }
            return None;
        }
        if self.data_lo <= a && a < self.data_hi {
            let x = a as i64;
            let i = self.gl_sorted.partition_point(|g| g.0 <= x);
            if i > 0 {
                let (ga, sz, _) = self.gl_sorted[i - 1];
                if sz > 0 && ga <= x && x < ga + sz as i64 {
                    return Some((ga as u32, (ga + sz as i64).min(u32::MAX as i64) as u32));
                }
            }
        }
        None
    }
    /// (kind, lo, hi, stored) of register i.
    #[inline]
    fn eff_tag(&self, i: usize) -> Tg {
        if i == 0 {
            return (0, 0, 0, false, 0);
        }
        let t = self.ptag[i];
        if t.1 != 0 && t.0 == self.g[i] {
            return (t.1, t.2, t.3, true, t.4);
        }
        let v = (self.g[i] & M32) as u32;
        if v & 0xFFFF == 0 && v < self.heap_lo {
            // a lui result that lost its tag (saved/restored through the stack): a %hi half
            return (2, v, 0, false, v);
        }
        match self.obj_at(v) {
            Some((lo, hi)) => (1, lo, hi, false, v),
            None => (0, 0, 0, false, v),
        }
    }
    #[inline]
    fn set_tag(&mut self, i: usize, k: u8, lo: u32, hi: u32, anchor: u32) {
        if i != 0 {
            self.ptag[i] = (self.g[i], k, lo, hi, anchor);
        }
    }
    /// The smallest array field holding address f.
    fn arr_at(&self, f: u32) -> Option<(u32, u32)> {
        let i = self.arr_fields.partition_point(|r| r.0 <= f);
        let mut best: Option<(u32, u32)> = None;
        // arrays nest (an array of structs holding arrays): look back over the ranges that start before f
        for k in (0..i).rev().take(64) {
            let r = self.arr_fields[k];
            if r.0 <= f && f < r.1 && best.map_or(true, |b| r.1 - r.0 < b.1 - b.0) {
                best = Some(r);
            }
        }
        best
    }
    /// After rd = rs + rt (sub: rs - rt).
    #[inline]
    fn pre(&self, rs: usize, rt: usize) -> (Tg, Tg) {
        if !self.prov || self.heap_hi == 0 {
            return ((0, 0, 0, false, 0), (0, 0, 0, false, 0));
        }
        (self.eff_tag(rs), self.eff_tag(rt))
    }
    fn tag_add(&mut self, rd: usize, ab: (Tg, Tg), sub: bool) {
        if !self.prov || self.heap_hi == 0 || rd == 0 {
            return;
        }
        let (a, b) = ab;
        let v = (self.g[rd] & M32) as u32;
        let inside = |t: &Tg| t.0 == 1 && t.1 <= v && v < t.2;
        let pick = if sub {
            if b.0 == 1 { (0, 0, 0, true, 0) } else { a }      // pointer difference: an integer
        } else if a.0 == 1 && a.3 && b.0 == 1 && b.3 {
            if inside(&b) && !inside(&a) { b } else { a }
        } else if a.0 == 1 && a.3 {
            a
        } else if b.0 == 1 && b.3 {
            b
        } else if a.0 == 2 && a.3 {
            a
        } else if b.0 == 2 && b.3 {
            b
        } else if a.0 == 1 && b.0 == 1 {
            if inside(&b) && !inside(&a) { b } else { a }
        } else if a.0 == 1 {
            a
        } else {
            b
        };
        if pick.0 == 0 {
            self.ptag[rd] = (self.g[rd], 0, 0, 0, 0);
        } else {
            // the anchor stays the operand's own (the pointer before the index was added)
            self.set_tag(rd, pick.0, pick.1, pick.2, pick.4);
        }
    }
    /// After rt = rs + imm (addiu/daddiu).
    fn tag_addi(&mut self, rt: usize, a: Tg, imm: i64) {
        if !self.prov || self.heap_hi == 0 || rt == 0 {
            return;
        }
        if a.0 == 1 {
            // a constant offset selects a field: the anchor moves with it
            self.set_tag(rt, 1, a.1, a.2, (a.4 as i64 + imm) as u32);
        } else {
            // %lo completes a lui address, or a constant / untagged base: the object holding the result
            self.ptag[rt] = (0, 0, 0, 0, 0);
        }
    }
    /// A pointer result in register i computed from a tagged base but pointing outside that base's object
    /// (one past the end allowed): an index past its array (out-of-bounds pointer, like prov_check).
    pub fn prov_ptr_oob(&self, i: usize) -> Option<String> {
        self.prov_ptr_oob_e(i, true)
    }
    /// end_global: one past the end of a global counts as out of bounds (an accessor's result)
    pub fn prov_ptr_oob_e(&self, i: usize, end_global: bool) -> Option<String> {
        if !self.prov || self.heap_hi == 0 {
            return None;
        }
        let t = self.ptag[i];
        if t.1 == 1 && t.0 == self.g[i] {
            let v = (self.g[i] & M32) as u32;
            // one past the end is a valid pointer, except of a global array: an accessor's garbage index
            // there lands on the next global, whose PC neighbour differs
            let global = end_global && self.data_lo <= t.2 && t.2 < self.data_hi;
            if v < t.2 || v > t.3 || (global && v == t.3) {
                return Some(format!(
                    "out-of-bounds index: pointer 0x{v:x} outside the object 0x{:x}..0x{:x} its base \
                     pointer comes from (garbage index/count in the random input; PS2-only layout)",
                    t.2, t.3
                ));
            }
        }
        None
    }
    /// Base register rs, effective address a (n bytes).
    #[inline]
    fn prov_check(&self, rs: usize, simm: i64, a: u32, n: u32) -> R<()> {
        if !self.prov || self.heap_hi == 0 || rs == 0 || rs == 28 || rs == 29 {
            return Ok(());
        }
        let t = self.eff_tag(rs);
        let (lo, hi) = match t.0 {
            1 => (t.1, t.2),
            2 => match self.obj_at((t.1 as i64 + simm) as u32) {
                Some(r) => r,
                None => return Ok(()),
            },
            _ => return Ok(()),
        };
        if a < lo || a as u64 + n as u64 > hi as u64 {
            return Err(Fault(format!(
                "out-of-bounds index: access 0x{a:x} outside the object 0x{lo:x}..0x{hi:x} its base pointer \
                 comes from (garbage index/count in the random input; PS2-only layout) (pc 0x{:x})",
                self.pc.wrapping_sub(4)
            )));
        }
        // an indexed access (the register moved off its anchor): inside the array field the anchor selects
        let f = (t.4 as i64 + simm) as u32;
        if f != a && !self.arr_fields.is_empty() {
            if let Some((al, ah)) = self.arr_at(f) {
                if a < al || a as u64 + n as u64 > ah as u64 {
                    return Err(Fault(format!(
                        "out-of-bounds index: access 0x{a:x} outside the array field 0x{al:x}..0x{ah:x} it indexes \
                         (garbage index/count in the random input; PS2-only layout) (pc 0x{:x})",
                        self.pc.wrapping_sub(4)
                    )));
                }
            }
        }
        Ok(())
    }

    // ---- registers ---------------------------------------------------------------------------------
    #[inline]
    pub fn w(&mut self, i: usize, v: u64) {
        if i != 0 {
            self.g[i] = v;
        }
    }
    pub fn rq(&self, i: usize) -> u128 {
        if i == 0 {
            0
        } else {
            ((self.gh[i] as u128) << 64) | self.g[i] as u128
        }
    }
    pub fn wq(&mut self, i: usize, v: u128) {
        if i != 0 {
            self.g[i] = v as u64;
            self.gh[i] = (v >> 64) as u64;
        }
    }

    // ---- memory with the tester's checks -----------------------------------------------------------
    fn heap_check(&self, a: u32, n: u32) -> R<()> {
        let i = self.heap_starts.partition_point(|&s| s <= a);
        if i == 0 || a as u64 + n as u64 > self.heap_ends[i - 1] as u64 {
            return Err(Fault(format!(
                "out-of-bounds access at 0x{a:x}: outside every object of the test world (garbage index/pointer \
                 in the random input) (pc 0x{:x})",
                self.pc.wrapping_sub(4)
            )));
        }
        Ok(())
    }

    /// During a trial (a world exists: heap_hi != 0), main RAM outside the ELF image, the test heap and the
    /// stack holds nothing of the test world: the unused space between .bss and the heap, between the heap
    /// and the stack, and above the stack. A load/store there (or a store into .text/.rodata) comes from a
    /// garbage index/pointer that the PC port cannot reproduce (it would touch unrelated native memory), so
    /// the trial is reported as a PS2 crash and skipped, like a heap access between objects.
    fn gap_check(&self, a: u32, write: bool) -> R<()> {
        if self.heap_hi == 0 || a < 0x10_0000 || a >= RAM_SIZE as u32 {
            return Ok(());
        }
        let stack_lo = crate::ps2::STACK_TOP - 0x10_0000;
        let gap = (self.data_hi <= a && a < self.heap_lo)
            || (self.heap_hi <= a && a < stack_lo)
            || a >= crate::ps2::STACK_TOP
            || (write && a < self.data_lo);
        if gap {
            return Err(Fault(format!(
                "out-of-bounds access at 0x{a:x}: outside every object of the test world (garbage index/pointer \
                 in the random input) (pc 0x{:x})",
                self.pc.wrapping_sub(4)
            )));
        }
        Ok(())
    }

    fn on_data(&mut self, a: u32, write: bool) {
        let x = a as i64;
        let i = self.gl_sorted.partition_point(|g| g.0 <= x);
        if i > 0 {
            let (ga, sz, gi) = self.gl_sorted[i - 1];
            if ga <= x && x < ga + sz.max(1) as i64 {
                if let Some((sa, n)) = self.slot_global {
                    if !write && sa == ga && x < sa + 4 * n as i64 {
                        self.slot_reads.insert(((x - sa) / 4) as u32);
                    }
                }
                if self.touched.insert(gi) {
                    self.touched_order.push(gi);
                }
                return;
            }
        }
        if write {
            self.unknown_writes.insert(a);
        }
    }

    #[inline]
    fn ld(&mut self, a: u64, n: u32) -> R<u64> {
        let a = (a & M32) as u32;
        if a & (n - 1) != 0 {
            return Err(Fault(format!("unaligned {n}-byte load at 0x{a:x} (pc 0x{:x})", self.pc.wrapping_sub(4))));
        }
        if a < 0x10_0000 {
            return Err(Fault(format!("read from low memory 0x{a:x} (null pointer?) (pc 0x{:x})", self.pc.wrapping_sub(4))));
        }
        if self.heap_lo <= a && a < self.heap_hi {
            self.heap_check(a, n)?;
        } else if self.data_lo <= a && a < self.data_hi {
            self.on_data(a, false);
        } else {
            self.gap_check(a, false)?;
        }
        if a as u64 + n as u64 <= RAM_SIZE {
            let b = &self.mem.ram[a as usize..a as usize + n as usize];
            let mut v = 0u64;
            for (i, x) in b.iter().enumerate() {
                v |= (*x as u64) << (8 * i);
            }
            return Ok(v);
        }
        Ok(self.mem.read_u(a, n as usize)? as u64)
    }

    #[inline]
    fn st(&mut self, a: u64, n: u32, v: u64) -> R<()> {
        let a = (a & M32) as u32;
        if a & (n - 1) != 0 {
            return Err(Fault(format!("unaligned {n}-byte store at 0x{a:x} (pc 0x{:x})", self.pc.wrapping_sub(4))));
        }
        if self.heap_lo <= a && a < self.heap_hi {
            self.heap_check(a, n)?;
        } else if self.data_lo <= a && a < self.data_hi {
            self.on_data(a, true);
        } else {
            self.gap_check(a, true)?;
        }
        let b = v.to_le_bytes();
        if a as u64 + n as u64 <= RAM_SIZE {
            if a < 0x10_0000 {
                return Err(Fault(format!("write to low memory 0x{a:x} (null pointer?) (pc 0x{:x})", self.pc.wrapping_sub(4))));
            }
            self.mem.ram[a as usize..a as usize + n as usize].copy_from_slice(&b[..n as usize]);
            self.mem.mark(a >> 12);
        } else {
            self.mem.write(a, &b[..n as usize])?;
            if self.io_hook && (0x1000_0000..0x1001_0000).contains(&a) {
                self.dma_check(a)?;
            }
        }
        Ok(())
    }

    // ---- execution ---------------------------------------------------------------------------------
    fn fetch(&mut self, pc: u32) -> R<u32> {
        if pc & 3 != 0 {
            return Err(Fault(format!("jump to unaligned address 0x{pc:x}")));
        }
        if pc < 0x10_0000 {
            // a call through a null (or small garbage) function pointer: the zero words of low memory decode as
            // nop, so the CPU slid through them into whatever code came next and "returned normally" while the
            // native side crashed (hamster::CreateObject with no creator registered in a fresh test world)
            return Err(Fault(format!("jump to low memory 0x{pc:x} (null function pointer?)")));
        }
        if (pc as u64) < RAM_SIZE {
            let (p, o) = ((pc >> 12) as usize, ((pc >> 2) & 1023) as usize);
            if let Some(page) = &self.code[p] {
                let e = page[o];
                if e >> 32 != 0 {
                    return Ok(e as u32);
                }
            }
            let w = self.mem.read_u(pc, 4)? as u32;
            let page = self.code[p].get_or_insert_with(|| Box::new([0u64; 1024]));
            page[o] = (1u64 << 32) | w as u64;
            return Ok(w);
        }
        Ok(self.mem.read_u(pc, 4)? as u32)
    }

    /// Run from self.pc until pc == stop (Exit::Stop) or a stub address is reached (Exit::Stub; pc is left
    /// at the stub). skip: the stub at the current pc is not taken this once (it runs for real).
    pub fn run(&mut self, stop: u32, n: &mut u64, limit: u64, mut skip: bool) -> R<Exit> {
        loop {
            let pc = self.pc;
            if pc == stop {
                return Ok(Exit::Stop);
            }
            if !skip && self.is_stub(pc) {
                return Ok(Exit::Stub(pc));
            }
            skip = false;
            let w = self.fetch(pc)?;
            self.pc = self.npc;
            self.npc = self.npc.wrapping_add(4);
            self.exec(w, pc)?;
            *n += 1;
            if *n >= limit {
                return Err(Fault(format!("did not return after {limit} instructions (pc 0x{pc:x})")));
            }
        }
    }

    #[inline]
    fn nullify(&mut self) {
        self.pc = self.npc;
        self.npc = self.npc.wrapping_add(4);
    }

    fn bad(&self, w: u32, pc: u32) -> R<()> {
        Err(Fault(format!("unknown instruction 0x{w:08x} at 0x{pc:x}")))
    }

    fn exec(&mut self, w: u32, pc: u32) -> R<()> {
        let op = w >> 26;
        let (rs, rt, rd, sa, fu) =
            (((w >> 21) & 31) as usize, ((w >> 16) & 31) as usize, ((w >> 11) & 31) as usize, (w >> 6) & 31, w & 63);
        let imm = (w & 0xFFFF) as u64;
        let simm = (w & 0xFFFF) as u16 as i16 as i64;
        match op {
            0x00 => return self.special(w, pc, rs, rt, rd, sa, fu),
            0x01 => return self.regimm(w, pc, rs, rt, simm),
            0x02 | 0x03 => {
                let target = (pc.wrapping_add(4) & 0xF000_0000) | ((w & 0x3FF_FFFF) << 2);
                if op == 0x03 {
                    self.g[31] = pc as u64 + 8;
                    if *TRACE { eprintln!("PS2TRACE jal 0x{target:x} from 0x{pc:x}"); }
                }
                self.npc = target;
            }
            0x04 | 0x05 | 0x06 | 0x07 | 0x14 | 0x15 | 0x16 | 0x17 => {
                let target = ((pc as i64 + 4 + (simm << 2)) as u64 & M32) as u32;
                let likely = op >= 0x14;
                let g = &self.g;
                let c = match op & 3 {
                    0 => g[rs] == g[rt],
                    1 => g[rs] != g[rt],
                    2 => g[rs] == 0 || g[rs] >> 63 != 0,
                    _ => g[rs] != 0 && g[rs] >> 63 == 0,
                };
                if c {
                    self.npc = target;
                } else if likely {
                    self.nullify();
                }
            }
            0x08 | 0x09 => {
                let pt = self.pre(rs, 0).0;
                let v = s32(self.g[rs]) + simm;
                if op == 0x08 && !(-0x8000_0000..=0x7FFF_FFFF).contains(&v) {
                    return Err(Fault(format!("integer overflow trap (addi) at 0x{pc:x}")));
                }
                self.w(rt, sx32(v));
                self.tag_addi(rt, pt, simm);
            }
            0x18 | 0x19 => {
                let pt = self.pre(rs, 0).0;
                let v = s64(self.g[rs]) as i128 + simm as i128;
                if op == 0x18 && !(i64::MIN as i128..=i64::MAX as i128).contains(&v) {
                    return Err(Fault(format!("integer overflow trap (daddi) at 0x{pc:x}")));
                }
                self.w(rt, v as u64);
                self.tag_addi(rt, pt, simm);
            }
            0x0A => {
                let v = (s64(self.g[rs]) < simm) as u64;
                self.w(rt, v);
            }
            0x0B => {
                let v = (self.g[rs] < simm as u64) as u64;
                self.w(rt, v);
            }
            0x0C => self.w(rt, self.g[rs] & imm),
            0x0D => self.w(rt, self.g[rs] | imm),
            0x0E => self.w(rt, self.g[rs] ^ imm),
            0x0F => {
                self.w(rt, sx32((imm << 16) as i64));
                if self.prov && rt != 0 {
                    self.ptag[rt] = (self.g[rt], 2, (imm << 16) as u32, 0, (imm << 16) as u32);
                }
            }
            0x10 => {
                if rs == 0 {
                    let v = if rd == 9 {
                        self.count = self.count.wrapping_add(1000);
                        self.count
                    } else {
                        0
                    };
                    self.w(rt, sx32(v as i64));
                }
            }
            0x11 => return self.cop1(w, pc, rs, rt, rd, sa as usize, fu, simm),
            0x12 | 0x36 | 0x3E => {
                if op == 0x12 && rs == 8 {
                    // bc2f / bc2t: VU0 never busy
                    let target = ((pc as i64 + 4 + (simm << 2)) as u64 & M32) as u32;
                    let (tf, likely) = (rt & 1, rt & 2);
                    if tf == 0 {
                        self.npc = target;
                    } else if likely != 0 {
                        self.nullify();
                    }
                    return Ok(());
                }
                if op != 0x12 {
                    // lqc2 / sqc2: the same null-pointer check as every other load and store
                    let a = (self.g[rs].wrapping_add(simm as u64) & M32) as u32 & !15;
                    self.prov_check(rs, simm, a, 16)?;
                    if a < 0x10_0000 {
                        let what = if op == 0x36 { "read from" } else { "write to" };
                        return Err(Fault(format!("{what} low memory 0x{a:x} (null pointer?) (pc 0x{pc:x})")));
                    }
                    // and the same bookkeeping: a global only reached by lqc2/sqc2 (a VU0 vector table) was never
                    // marked touched, so the native side never got its recorded value (AI::Spline::closestParameter
                    // read NewJersey::positionArray as zeros); heap / gap checks as for lq / sq
                    let write = op == 0x3e;
                    if self.heap_lo <= a && a < self.heap_hi {
                        self.heap_check(a, 16)?;
                    } else if self.data_lo <= a && a < self.data_hi {
                        self.on_data(a, write);
                    } else {
                        self.gap_check(a, write)?;
                    }
                }
                let (mem, g, gh) = (&mut self.mem, &mut self.g, &mut self.gh);
                if let Err(e) = self.vu.macro_(w, mem, g, gh) {
                    return Err(Fault(format!("{} at 0x{pc:x}", e.0)));
                }
            }
            0x1C => return self.mmi(w, pc, rs, rt, rd, sa, fu),
            0x1E => {
                let a = self.g[rs].wrapping_add(simm as u64) & 0xFFFF_FFF0;
                self.prov_check(rs, simm, (a & M32) as u32, 16)?;
                let lo = self.ld(a, 8)?;
                let hi = self.ld(a + 8, 8)?;
                if rt != 0 {
                    self.g[rt] = lo;
                    self.gh[rt] = hi;
                }
            }
            0x1F => {
                let a = self.g[rs].wrapping_add(simm as u64) & 0xFFFF_FFF0;
                self.prov_check(rs, simm, (a & M32) as u32, 16)?;
                let (lo, hi) = (self.g[rt], if rt != 0 { self.gh[rt] } else { 0 });
                self.st(a, 8, lo)?;
                self.st(a + 8, 8, hi)?;
            }
            0x20 | 0x21 | 0x23 | 0x24 | 0x25 | 0x27 | 0x37 => {
                let n = match op {
                    0x20 | 0x24 => 1,
                    0x21 | 0x25 => 2,
                    0x23 | 0x27 => 4,
                    _ => 8,
                };
                let ea = self.g[rs].wrapping_add(simm as u64);
                self.prov_check(rs, simm, (ea & M32) as u32, n)?;
                let mut v = self.ld(ea, n)?;
                if matches!(op, 0x20 | 0x21 | 0x23) {
                    let bits = 8 * n;
                    v = ((v << (64 - bits)) as i64 >> (64 - bits)) as u64;
                }
                self.w(rt, v);
            }
            0x28 | 0x29 | 0x2B | 0x3F => {
                let n = match op {
                    0x28 => 1,
                    0x29 => 2,
                    0x2B => 4,
                    _ => 8,
                };
                let ea = self.g[rs].wrapping_add(simm as u64);
                self.prov_check(rs, simm, (ea & M32) as u32, n)?;
                if n >= 4 && rt != 0 {
                    // a pointer computed off its object (header + garbage offset relocated in place) stored away
                    if let Some(m) = self.prov_ptr_oob_e(rt, false) {
                        return Err(Fault(format!("{m}, stored (pc 0x{:x})", self.pc.wrapping_sub(4))));
                    }
                }
                self.st(ea, n, self.g[rt])?;
            }
            0x22 | 0x26 | 0x1A | 0x1B | 0x2A | 0x2E | 0x2C | 0x2D => return self.unaligned(op, rs, rt, simm),
            0x31 => {
                let ea = self.g[rs].wrapping_add(simm as u64);
                self.prov_check(rs, simm, (ea & M32) as u32, 4)?;
                let v = self.ld(ea, 4)?;
                self.f[rt] = v as u32;
            }
            0x39 => {
                let v = self.f[rt] as u64;
                let ea = self.g[rs].wrapping_add(simm as u64);
                self.prov_check(rs, simm, (ea & M32) as u32, 4)?;
                self.st(ea, 4, v)?;
            }
            0x2F | 0x33 => {}
            _ => return self.bad(w, pc),
        }
        Ok(())
    }

    fn unaligned(&mut self, op: u32, rs: usize, rt: usize, simm: i64) -> R<()> {
        let a = (self.g[rs].wrapping_add(simm as u64) & M32) as u32;
        let (base, n) = if matches!(op, 0x22 | 0x26 | 0x2A | 0x2E) { (a & !3, 4u32) } else { (a & !7, 8u32) };
        let k = a - base;
        if base < 0x10_0000 {   // the same null-pointer check as the aligned loads and stores
            return Err(Fault(format!("{} low memory 0x{a:x} (null pointer?) (pc 0x{:x})",
                if matches!(op, 0x2A | 0x2C | 0x2D | 0x2E) { "write to" } else { "read from" }, self.pc.wrapping_sub(4))));
        }
        self.prov_check(rs, simm, a, 1)?;   // the byte the instruction addresses (ldl/ldr pairs cover the rest)
        let cur = self.mem.read_u(base, n as usize)? as u64;
        let reg = self.g[rt];
        let full: u64 = if n == 4 { M32 } else { u64::MAX };
        let v;
        match op {
            0x22 | 0x1A => {
                let sh = 8 * (n - 1 - k);
                let mask = (full << sh) & full;
                v = (reg & !mask & full) | ((cur << sh) & mask);
            }
            0x26 | 0x1B => {
                let sh = 8 * k;
                let mask = full >> sh;
                v = (reg & !mask & full) | ((cur >> sh) & mask);
            }
            0x2A | 0x2C => {
                let sh = 8 * (n - 1 - k);
                let mask = full >> sh;
                let nv = (cur & !mask) | ((reg >> sh) & mask);
                return if n == 4 { self.st(base as u64, 4, nv) } else { self.mem.write(base, &nv.to_le_bytes()) };
            }
            _ => {
                let sh = 8 * k;
                let mask = (full << sh) & full;
                let nv = (cur & !mask) | ((reg << sh) & mask);
                return if n == 4 { self.st(base as u64, 4, nv) } else { self.mem.write(base, &nv.to_le_bytes()) };
            }
        }
        if n == 4 {
            self.w(rt, sx32(v as i64));
        } else {
            self.w(rt, v);
        }
        Ok(())
    }

    #[allow(clippy::too_many_arguments)]
    fn special(&mut self, w: u32, pc: u32, rs: usize, rt: usize, rd: usize, sa: u32, fu: u32) -> R<()> {
        let g = self.g;
        match fu {
            0x00 | 0x02 | 0x03 => {
                if w == 0 {
                    return Ok(());
                }
                let v = match fu {
                    0 => sx32(((g[rt] as u32) << sa) as i64),
                    2 => sx32(((g[rt] & M32) >> sa) as i64),
                    _ => sx32(s32(g[rt]) >> sa),
                };
                self.w(rd, v);
            }
            0x04 | 0x06 | 0x07 => {
                let s = (g[rs] & 31) as u32;
                let v = match fu {
                    4 => ((g[rt] as u32) << s) as i64,
                    6 => ((g[rt] & M32) >> s) as i64,
                    _ => s32(g[rt]) >> s,
                };
                self.w(rd, sx32(v));
            }
            0x14 | 0x16 | 0x17 => {
                let s = (g[rs] & 63) as u32;
                let v = match fu {
                    0x14 => g[rt] << s,
                    0x16 => g[rt] >> s,
                    _ => (s64(g[rt]) >> s) as u64,
                };
                self.w(rd, v);
            }
            0x38 | 0x3A | 0x3B | 0x3C | 0x3E | 0x3F => {
                let s = sa + if fu >= 0x3C { 32 } else { 0 };
                let v = match fu & 3 {
                    0 => g[rt] << s,
                    2 => g[rt] >> s,
                    _ => (s64(g[rt]) >> s) as u64,
                };
                self.w(rd, v);
            }
            0x08 => self.npc = (g[rs] & M32) as u32,
            0x09 => {
                let t = (g[rs] & M32) as u32;
                if *TRACE { eprintln!("PS2TRACE jalr 0x{t:x} from 0x{pc:x}"); }
                self.w(rd, pc as u64 + 8);
                self.npc = t;
            }
            0x0A | 0x0B => {
                if (g[rt] == 0) == (fu == 0x0A) {
                    self.w(rd, g[rs]);
                }
            }
            0x0C => self.g[2] = 0,
            0x0D => return Err(Fault(format!("break at 0x{pc:x}"))),
            0x0F => {}
            0x10 => self.w(rd, self.hi),
            0x12 => self.w(rd, self.lo),
            0x11 => self.hi = g[rs],
            0x13 => self.lo = g[rs],
            0x18 | 0x19 => {
                let p: i128 = if fu == 0x18 {
                    (s32(g[rs]) * s32(g[rt])) as i128
                } else {
                    ((g[rs] & M32) * (g[rt] & M32)) as i128
                };
                self.lo = sx32(p as i64);
                self.hi = sx32((p >> 32) as i64);
                self.w(rd, self.lo);
            }
            0x1A | 0x1B => {
                let (lo, hi) = divide(g[rs], g[rt], fu == 0x1A);
                self.lo = lo;
                self.hi = hi;
            }
            0x20 | 0x21 | 0x22 | 0x23 => {
                let pt = self.pre(rs, rt);
                let (a, b) = (s32(g[rs]), s32(g[rt]));
                let v = if fu >= 0x22 { a - b } else { a + b };
                if (fu == 0x20 || fu == 0x22) && !(-0x8000_0000..=0x7FFF_FFFF).contains(&v) {
                    return Err(Fault(format!("integer overflow trap at 0x{pc:x}")));
                }
                self.w(rd, sx32(v));
                self.tag_add(rd, pt, fu >= 0x22);
            }
            0x2C | 0x2D | 0x2E | 0x2F => {
                let pt = self.pre(rs, rt);
                let (a, b) = (s64(g[rs]) as i128, s64(g[rt]) as i128);
                let v = if fu >= 0x2E { a - b } else { a + b };
                if (fu == 0x2C || fu == 0x2E) && !(i64::MIN as i128..=i64::MAX as i128).contains(&v) {
                    return Err(Fault(format!("integer overflow trap at 0x{pc:x}")));
                }
                self.w(rd, v as u64);
                self.tag_add(rd, pt, fu >= 0x2E);
            }
            0x24 => {
                // an alignment mask keeps the pointer's provenance ((p + n) & ~3: CPropertyList::NextProperty)
                let pt = self.pre(rs, rt);
                self.w(rd, g[rs] & g[rt]);
                self.tag_add(rd, pt, false);
            }
            0x25 => {
                let pt = self.pre(rs, rt);
                self.w(rd, g[rs] | g[rt]);
                if rs == 0 || rt == 0 {
                    self.tag_add(rd, pt, false);   // move
                }
            }
            0x26 => self.w(rd, g[rs] ^ g[rt]),
            0x27 => self.w(rd, !(g[rs] | g[rt])),
            0x28 => self.w(rd, self.sa),
            0x29 => self.sa = g[rs] & 0xF,
            0x2A => self.w(rd, (s64(g[rs]) < s64(g[rt])) as u64),
            0x2B => self.w(rd, (g[rs] < g[rt]) as u64),
            0x30..=0x36 => {
                let (a, b) = (g[rs], g[rt]);
                let c = match fu {
                    0x30 => s64(a) >= s64(b),
                    0x31 => a >= b,
                    0x32 => s64(a) < s64(b),
                    0x33 => a < b,
                    0x34 => a == b,
                    0x36 => a != b,
                    _ => false,
                };
                if c {
                    return Err(Fault(format!("trap at 0x{pc:x}")));
                }
            }
            _ => return self.bad(w, pc),
        }
        Ok(())
    }

    fn regimm(&mut self, w: u32, pc: u32, rs: usize, rt: usize, simm: i64) -> R<()> {
        let target = ((pc as i64 + 4 + (simm << 2)) as u64 & M32) as u32;
        match rt {
            0x00 | 0x01 | 0x02 | 0x03 | 0x10 | 0x11 | 0x12 | 0x13 => {
                let (ge, likely) = (rt & 1 != 0, rt & 2 != 0);
                let neg = self.g[rs] >> 63 != 0;
                if rt & 0x10 != 0 {
                    self.g[31] = pc as u64 + 8;
                }
                if if ge { !neg } else { neg } {
                    self.npc = target;
                } else if likely {
                    self.nullify();
                }
            }
            0x18 | 0x19 => {
                let imm = (simm as u64) & 0xFFFF;
                let v = (self.g[rs] ^ imm) & 0xFFFF;
                self.sa = if rt == 0x18 { v & 0xF } else { (v & 7) * 2 };
            }
            0x08..=0x0E => {
                let a = self.g[rs];
                let c = match rt {
                    0x08 => s64(a) >= simm,
                    0x09 => a >= simm as u64,
                    0x0A => s64(a) < simm,
                    0x0B => a < simm as u64,
                    0x0C => s64(a) == simm,
                    0x0E => s64(a) != simm,
                    _ => false,
                };
                if c {
                    return Err(Fault(format!("trap at 0x{pc:x}")));
                }
            }
            _ => return self.bad(w, pc),
        }
        Ok(())
    }

    // ---- FPU ---------------------------------------------------------------------------------------
    #[allow(clippy::too_many_arguments)]
    fn cop1(&mut self, w: u32, pc: u32, rs: usize, rt: usize, rd: usize, sa: usize, fu: u32, simm: i64) -> R<()> {
        let (ft, fs, fd) = (rt, rd, sa);
        let F = self.f;
        match rs {
            0 => {
                self.w(rt, sx32(F[fs] as i64));
                return Ok(());
            }
            4 => {
                self.f[fs] = self.g[rt] as u32;
                return Ok(());
            }
            2 => {
                let v = if fs == 31 {
                    (self.fcr31 & !(1 << 23)) | (self.fcc << 23)
                } else if fs == 0 {
                    0x2E00
                } else {
                    0
                };
                self.w(rt, sx32(v as i64));
                return Ok(());
            }
            6 => {
                if fs == 31 {
                    self.fcr31 = self.g[rt] as u32;
                    self.fcc = (self.fcr31 >> 23) & 1;
                }
                return Ok(());
            }
            8 => {
                let target = ((pc as i64 + 4 + (simm << 2)) as u64 & M32) as u32;
                let (tf, likely) = ((rt & 1) as u32, rt & 2 != 0);
                if self.fcc == tf {
                    self.npc = target;
                } else if likely {
                    self.nullify();
                }
                return Ok(());
            }
            _ => {}
        }
        if rs == 0x14 && fu == 0x20 {
            self.f[fd] = ff(F[fs] as i32 as f64);
            return Ok(());
        }
        if rs != 0x10 {
            return self.bad(w, pc);
        }
        let (a, b) = (vf_val(F[fs]), vf_val(F[ft]));
        match fu {
            0x00 => self.f[fd] = ff(a + b),
            0x01 => self.f[fd] = ff(a - b),
            0x02 => self.f[fd] = ff(a * b),
            0x03 => {
                if b == 0.0 {
                    crate::vu0::fpu_special();
                    self.f[fd] = ((F[fs] ^ F[ft]) & 0x8000_0000) | MAXF;
                } else {
                    self.f[fd] = crate::vu0::ff_rn(a / b);
                }
            }
            0x04 => self.f[fd] = crate::vu0::ff_rn(b.abs().sqrt()),
            0x05 => self.f[fd] = F[fs] & 0x7FFF_FFFF,
            0x06 => self.f[fd] = F[fs],
            0x07 => self.f[fd] = F[fs] ^ 0x8000_0000,
            0x16 => {
                // PCSX2 (RSQRT_S): sqrtss then divss, the FPU's chop mode: the root is rounded to a float first
                let d = crate::vu0::vf_val(ff(b.abs().sqrt()));
                if d == 0.0 {
                    crate::vu0::fpu_special();
                    self.f[fd] = (F[fs] & 0x8000_0000) | MAXF;
                } else {
                    self.f[fd] = ff(a / d);
                }
            }
            0x18 | 0x19 | 0x1A | 0x1E | 0x1F => {
                let acc = vf_val(self.facc);
                let v = match fu {
                    0x18 => a + b,
                    0x19 => a - b,
                    0x1A => a * b,
                    0x1E => acc + vf_val(ff(a * b)),
                    _ => acc - vf_val(ff(a * b)),
                };
                self.facc = ff(v);
            }
            0x1C | 0x1D => {
                let p = vf_val(ff(a * b));
                let acc = vf_val(self.facc);
                self.f[fd] = ff(if fu == 0x1C { acc + p } else { acc - p });
            }
            0x24 => {
                let v = a.trunc().clamp(-2147483648.0, 2147483647.0) as i64;
                self.f[fd] = v as u32;
            }
            0x28 | 0x29 => {
                self.f[fd] = if if fu == 0x28 { a > b } else { a < b } { F[fs] } else { F[ft] };
            }
            0x30 | 0x32 | 0x34 | 0x36 => {
                self.fcc = match fu {
                    0x30 => false,
                    0x32 => a == b,
                    0x34 => a < b,
                    _ => a <= b,
                } as u32;
            }
            _ => return self.bad(w, pc),
        }
        Ok(())
    }

    // ---- MMI ---------------------------------------------------------------------------------------
    #[allow(clippy::too_many_arguments)]
    fn mmi(&mut self, w: u32, pc: u32, rs: usize, rt: usize, rd: usize, sa: u32, fu: u32) -> R<()> {
        let g = self.g;
        let (A, B) = (self.rq(rs), self.rq(rt));
        match fu {
            0x00 | 0x01 | 0x20 | 0x21 => {
                let one = fu >= 0x20;
                let (hi, lo) = if one { (self.hi1, self.lo1) } else { (self.hi, self.lo) };
                let acc = ((hi & M32) << 32) | (lo & M32);
                let p: u64 = if fu == 0 || fu == 0x20 {
                    (s32(g[rs]) * s32(g[rt])) as u64
                } else {
                    (g[rs] & M32) * (g[rt] & M32)
                };
                let acc = acc.wrapping_add(p);
                let (lo, hi) = (sx32(acc as i64), sx32((acc >> 32) as i64));
                if one {
                    self.lo1 = lo;
                    self.hi1 = hi;
                } else {
                    self.lo = lo;
                    self.hi = hi;
                }
                self.w(rd, lo);
            }
            0x04 => {
                let mut out = [0u64; 2];
                for (j, x) in [g[rs] & M32, (g[rs] >> 32) & M32].iter().enumerate() {
                    let neg = x >> 31;
                    let mut n = 0;
                    for i in (0..=30).rev() {
                        if (x >> i) & 1 == neg {
                            n += 1;
                        } else {
                            break;
                        }
                    }
                    out[j] = n;
                }
                self.w(rd, out[0] | (out[1] << 32));
            }
            0x10 => self.w(rd, self.hi1),
            0x12 => self.w(rd, self.lo1),
            0x11 => self.hi1 = g[rs],
            0x13 => self.lo1 = g[rs],
            0x18 | 0x19 => {
                let p: i128 = if fu == 0x18 {
                    (s32(g[rs]) * s32(g[rt])) as i128
                } else {
                    ((g[rs] & M32) * (g[rt] & M32)) as i128
                };
                self.lo1 = sx32(p as i64);
                self.hi1 = sx32((p >> 32) as i64);
                self.w(rd, self.lo1);
            }
            0x1A | 0x1B => {
                let (lo, hi) = divide(g[rs], g[rt], fu == 0x1A);
                self.lo1 = lo;
                self.hi1 = hi;
            }
            0x34 | 0x36 | 0x37 | 0x3C | 0x3E | 0x3F => {
                let n = if fu >= 0x3C { 4 } else { 8 };
                let b = 128 / n;
                let s = sa & (b - 1);
                let ls = lanes(B, n);
                let r: Vec<i128> = ls
                    .iter()
                    .map(|&x| match fu {
                        0x34 | 0x3C => (x << s) as i128,
                        0x36 | 0x3E => (x >> s) as i128,
                        _ => sgn(x, b) >> s,
                    })
                    .collect();
                self.wq(rd, join(&r, n));
            }
            0x08 => return self.mmi0(sa, A, B, rd),
            0x28 => return self.mmi1(sa, A, B, rd),
            0x09 => return self.mmi2(sa, A, B, rd),
            0x29 => return self.mmi3(sa, A, B, rd, rs),
            0x30 => {
                let L4 = lanes(((self.lo1 as u128) << 64) | self.lo as u128, 4);
                let H4 = lanes(((self.hi1 as u128) << 64) | self.hi as u128, 4);
                match sa {
                    0 => self.wq(rd, join(&ii(&[L4[0], H4[0], L4[2], H4[2]]), 4)),
                    1 => self.wq(rd, join(&ii(&[L4[1], H4[1], L4[3], H4[3]]), 4)),
                    3 => {
                        let L8 = lanes(((self.lo1 as u128) << 64) | self.lo as u128, 8);
                        let H8 = lanes(((self.hi1 as u128) << 64) | self.hi as u128, 8);
                        self.wq(rd, join(&ii(&[L8[0], L8[2], H8[0], H8[2], L8[4], L8[6], H8[4], H8[6]]), 8));
                    }
                    _ => return Err(Fault(format!("pmfhl.{sa} at 0x{pc:x}"))),
                }
            }
            0x31 => {
                let a4 = lanes(A, 4);
                let mut L4 = lanes(((self.lo1 as u128) << 64) | self.lo as u128, 4);
                let mut H4 = lanes(((self.hi1 as u128) << 64) | self.hi as u128, 4);
                L4[0] = a4[0];
                H4[0] = a4[1];
                L4[2] = a4[2];
                H4[2] = a4[3];
                let (lo, hi) = (join(&ii(&L4), 4), join(&ii(&H4), 4));
                self.lo = lo as u64;
                self.lo1 = (lo >> 64) as u64;
                self.hi = hi as u64;
                self.hi1 = (hi >> 64) as u64;
            }
            _ => return Err(Fault(format!("MMI instruction 0x{w:08x} at 0x{pc:x}"))),
        }
        Ok(())
    }

    fn mmi0(&mut self, sa: u32, A: u128, B: u128, rd: usize) -> R<()> {
        let (a4, b4) = (lanes(A, 4), lanes(B, 4));
        let sat = |v: i128, lo: i128, hi: i128| v.clamp(lo, hi);
        let zip = |a: &[u128], b: &[u128], f: &dyn Fn(u128, u128) -> i128| -> Vec<i128> {
            a.iter().zip(b).map(|(x, y)| f(*x, *y)).collect()
        };
        match sa {
            0x00 => self.wq(rd, join(&zip(&a4, &b4, &|x, y| (x + y) as i128), 4)),
            0x01 => self.wq(rd, join(&zip(&a4, &b4, &|x, y| x as i128 - y as i128), 4)),
            0x02 => self.wq(rd, join(&zip(&a4, &b4, &|x, y| if sgn(x, 32) > sgn(y, 32) { M32 as i128 } else { 0 }), 4)),
            0x03 => self.wq(rd, join(&zip(&a4, &b4, &|x, y| if sgn(x, 32) > sgn(y, 32) { x as i128 } else { y as i128 }), 4)),
            0x04..=0x07 => {
                let (a8, b8) = (lanes(A, 8), lanes(B, 8));
                let r = match sa {
                    4 => zip(&a8, &b8, &|x, y| (x + y) as i128),
                    5 => zip(&a8, &b8, &|x, y| x as i128 - y as i128),
                    6 => zip(&a8, &b8, &|x, y| if sgn(x, 16) > sgn(y, 16) { 0xFFFF } else { 0 }),
                    _ => zip(&a8, &b8, &|x, y| if sgn(x, 16) > sgn(y, 16) { x as i128 } else { y as i128 }),
                };
                self.wq(rd, join(&r, 8));
            }
            0x08..=0x0A => {
                let (a16, b16) = (lanes(A, 16), lanes(B, 16));
                let r = match sa {
                    8 => zip(&a16, &b16, &|x, y| (x + y) as i128),
                    9 => zip(&a16, &b16, &|x, y| x as i128 - y as i128),
                    _ => zip(&a16, &b16, &|x, y| if sgn(x, 8) > sgn(y, 8) { 0xFF } else { 0 }),
                };
                self.wq(rd, join(&r, 16));
            }
            0x10 | 0x11 => {
                let r = zip(&a4, &b4, &|x, y| {
                    sat(sgn(x, 32) + if sa == 0x10 { sgn(y, 32) } else { -sgn(y, 32) }, -(1i128 << 31), (1i128 << 31) - 1)
                });
                self.wq(rd, join(&r, 4));
            }
            0x12 => self.wq(rd, join(&ii(&[b4[0], a4[0], b4[1], a4[1]]), 4)),
            0x13 => self.wq(rd, join(&ii(&[b4[0], b4[2], a4[0], a4[2]]), 4)),
            0x14 | 0x15 => {
                let (a8, b8) = (lanes(A, 8), lanes(B, 8));
                let r = zip(&a8, &b8, &|x, y| sat(sgn(x, 16) + if sa == 0x14 { sgn(y, 16) } else { -sgn(y, 16) }, -32768, 32767));
                self.wq(rd, join(&r, 8));
            }
            0x16 => {
                let (a8, b8) = (lanes(A, 8), lanes(B, 8));
                let v: Vec<u128> = (0..4).flat_map(|i| [b8[i], a8[i]]).collect();
                self.wq(rd, join(&ii(&v), 8));
            }
            0x17 => {
                let (a8, b8) = (lanes(A, 8), lanes(B, 8));
                self.wq(rd, join(&ii(&[b8[0], b8[2], b8[4], b8[6], a8[0], a8[2], a8[4], a8[6]]), 8));
            }
            0x18 | 0x19 => {
                let (a16, b16) = (lanes(A, 16), lanes(B, 16));
                let r = zip(&a16, &b16, &|x, y| sat(sgn(x, 8) + if sa == 0x18 { sgn(y, 8) } else { -sgn(y, 8) }, -128, 127));
                self.wq(rd, join(&r, 16));
            }
            0x1A => {
                let (a16, b16) = (lanes(A, 16), lanes(B, 16));
                let v: Vec<u128> = (0..8).flat_map(|i| [b16[i], a16[i]]).collect();
                self.wq(rd, join(&ii(&v), 16));
            }
            0x1B => {
                let (a16, b16) = (lanes(A, 16), lanes(B, 16));
                let mut v: Vec<u128> = (0..16).step_by(2).map(|i| b16[i]).collect();
                v.extend((0..16).step_by(2).map(|i| a16[i]));
                self.wq(rd, join(&ii(&v), 16));
            }
            0x1E => {
                let out: Vec<u128> = b4
                    .iter()
                    .map(|&x| ((x & 0x1F) << 3) | (((x >> 5) & 0x1F) << 11) | (((x >> 10) & 0x1F) << 19) | (((x >> 15) & 1) << 31))
                    .collect();
                self.wq(rd, join(&ii(&out), 4));
            }
            0x1F => {
                let out: Vec<u128> = b4
                    .iter()
                    .map(|&x| ((x >> 3) & 0x1F) | (((x >> 11) & 0x1F) << 5) | (((x >> 19) & 0x1F) << 10) | (((x >> 31) & 1) << 15))
                    .collect();
                self.wq(rd, join(&ii(&out), 4));
            }
            _ => return Err(Fault(format!("MMI0 sa={sa:#x}"))),
        }
        Ok(())
    }

    fn mmi1(&mut self, sa: u32, A: u128, B: u128, rd: usize) -> R<()> {
        let (a4, b4) = (lanes(A, 4), lanes(B, 4));
        let zip = |a: &[u128], b: &[u128], f: &dyn Fn(u128, u128) -> i128| -> Vec<i128> {
            a.iter().zip(b).map(|(x, y)| f(*x, *y)).collect()
        };
        match sa {
            0x01 => {
                let r: Vec<i128> = b4.iter().map(|&x| sgn(x, 32).abs().min(0x7FFF_FFFF)).collect();
                self.wq(rd, join(&r, 4));
            }
            0x02 => self.wq(rd, join(&zip(&a4, &b4, &|x, y| if x == y { M32 as i128 } else { 0 }), 4)),
            0x03 => self.wq(rd, join(&zip(&a4, &b4, &|x, y| if sgn(x, 32) < sgn(y, 32) { x as i128 } else { y as i128 }), 4)),
            0x05..=0x07 => {
                let (a8, b8) = (lanes(A, 8), lanes(B, 8));
                let r: Vec<i128> = match sa {
                    5 => b8.iter().map(|&x| sgn(x, 16).abs().min(0x7FFF)).collect(),
                    6 => zip(&a8, &b8, &|x, y| if x == y { 0xFFFF } else { 0 }),
                    _ => zip(&a8, &b8, &|x, y| if sgn(x, 16) < sgn(y, 16) { x as i128 } else { y as i128 }),
                };
                self.wq(rd, join(&r, 8));
            }
            0x0A => self.wq(rd, join(&zip(&lanes(A, 16), &lanes(B, 16), &|x, y| if x == y { 0xFF } else { 0 }), 16)),
            0x10 | 0x11 => {
                let r = zip(&a4, &b4, &|x, y| {
                    let v = if sa == 0x10 { x as i128 + y as i128 } else { x as i128 - y as i128 };
                    v.clamp(0, M32 as i128)
                });
                self.wq(rd, join(&r, 4));
            }
            0x12 => self.wq(rd, join(&ii(&[b4[2], a4[2], b4[3], a4[3]]), 4)),
            0x14 | 0x15 => {
                let r = zip(&lanes(A, 8), &lanes(B, 8), &|x, y| {
                    let v = if sa == 0x14 { x as i128 + y as i128 } else { x as i128 - y as i128 };
                    v.clamp(0, 0xFFFF)
                });
                self.wq(rd, join(&r, 8));
            }
            0x16 => {
                let (a8, b8) = (lanes(A, 8), lanes(B, 8));
                let v: Vec<u128> = (4..8).flat_map(|i| [b8[i], a8[i]]).collect();
                self.wq(rd, join(&ii(&v), 8));
            }
            0x18 | 0x19 => {
                let r = zip(&lanes(A, 16), &lanes(B, 16), &|x, y| {
                    let v = if sa == 0x18 { x as i128 + y as i128 } else { x as i128 - y as i128 };
                    v.clamp(0, 0xFF)
                });
                self.wq(rd, join(&r, 16));
            }
            0x1A => {
                let (a16, b16) = (lanes(A, 16), lanes(B, 16));
                let v: Vec<u128> = (8..16).flat_map(|i| [b16[i], a16[i]]).collect();
                self.wq(rd, join(&ii(&v), 16));
            }
            0x1B => {
                // qfsrv: ((A << 128) | B) >> (sa * 8), low 128 bits
                let sh = (self.sa * 8) as u32;
                let v = if sh == 0 {
                    B
                } else if sh >= 128 {
                    A >> (sh - 128)
                } else {
                    (B >> sh) | (A << (128 - sh))
                };
                self.wq(rd, v);
            }
            _ => return Err(Fault(format!("MMI1 sa={sa:#x}"))),
        }
        Ok(())
    }

    fn acc64(&self, i: usize) -> u64 {
        let (hi, lo) = if i == 0 { (self.hi, self.lo) } else { (self.hi1, self.lo1) };
        ((hi & M32) << 32) | (lo & M32)
    }

    fn mmi2(&mut self, sa: u32, A: u128, B: u128, rd: usize) -> R<()> {
        let (a4, b4) = (lanes(A, 4), lanes(B, 4));
        match sa {
            0x00 | 0x04 | 0x10 | 0x14 => {
                let mut res = [0u64; 2];
                let mut hl = [(0u64, 0u64); 2];
                for (j, i) in [0usize, 2].iter().enumerate() {
                    let mut p = sgn(a4[*i], 32) * sgn(b4[*i], 32);
                    if sa == 0x00 {
                        p += self.acc64(j) as i64 as i128;
                    } else if sa == 0x04 {
                        p = self.acc64(j) as i64 as i128 - p;
                    }
                    let p = p as u64;
                    hl[j] = (sx32(p as i64), sx32((p >> 32) as i64));
                    res[j] = p;
                }
                if sa == 0x14 {
                    return Err(Fault(format!("MMI2 sa={sa:#x}")));
                }
                self.lo = hl[0].0;
                self.hi = hl[0].1;
                self.lo1 = hl[1].0;
                self.hi1 = hl[1].1;
                self.wq(rd, res[0] as u128 | ((res[1] as u128) << 64));
            }
            0x08 => self.wq(rd, ((self.hi1 as u128) << 64) | self.hi as u128),
            0x09 => self.wq(rd, ((self.lo1 as u128) << 64) | self.lo as u128),
            0x0A => {
                let (a8, b8) = (lanes(A, 8), lanes(B, 8));
                self.wq(rd, join(&ii(&[b8[0], a8[4], b8[1], a8[5], b8[2], a8[6], b8[3], a8[7]]), 8));
            }
            0x0E => self.wq(rd, ((A & u64::MAX as u128) << 64) | (B & u64::MAX as u128)),
            0x12 => self.wq(rd, A & B),
            0x13 => self.wq(rd, A ^ B),
            0x1A => {
                let b8 = lanes(B, 8);
                self.wq(rd, join(&ii(&[b8[2], b8[1], b8[0], b8[3], b8[6], b8[5], b8[4], b8[7]]), 8));
            }
            0x1B => {
                let b8 = lanes(B, 8);
                self.wq(rd, join(&ii(&[b8[3], b8[2], b8[1], b8[0], b8[7], b8[6], b8[5], b8[4]]), 8));
            }
            0x1C => {
                let (a8, b8) = (lanes(A, 8), lanes(B, 8));
                let p: Vec<u128> = (0..8).map(|i| ((sgn(a8[i], 16) * sgn(b8[i], 16)) as u128) & M32 as u128).collect();
                let lo = join(&ii(&[p[0], p[1], p[4], p[5]]), 4);
                let hi = join(&ii(&[p[2], p[3], p[6], p[7]]), 4);
                self.lo = lo as u64;
                self.lo1 = (lo >> 64) as u64;
                self.hi = hi as u64;
                self.hi1 = (hi >> 64) as u64;
                self.wq(rd, join(&ii(&[p[0], p[2], p[4], p[6]]), 4));
            }
            0x1E => self.wq(rd, join(&ii(&[b4[2], b4[1], b4[0], b4[3]]), 4)),
            0x1F => self.wq(rd, join(&ii(&[b4[1], b4[2], b4[0], b4[3]]), 4)),
            _ => return Err(Fault(format!("MMI2 sa={sa:#x}"))),
        }
        Ok(())
    }

    fn mmi3(&mut self, sa: u32, A: u128, B: u128, rd: usize, rs: usize) -> R<()> {
        let b4 = lanes(B, 4);
        match sa {
            0x00 | 0x10 => {
                let a4 = lanes(A, 4);
                let mut res = [0u64; 2];
                let mut hl = [(0u64, 0u64); 2];
                for (j, i) in [0usize, 2].iter().enumerate() {
                    let mut p = (a4[*i] * b4[*i]) as u64;
                    if sa == 0x00 {
                        p = p.wrapping_add(self.acc64(j));
                    }
                    hl[j] = (sx32(p as i64), sx32((p >> 32) as i64));
                    res[j] = p;
                }
                self.lo = hl[0].0;
                self.hi = hl[0].1;
                self.lo1 = hl[1].0;
                self.hi1 = hl[1].1;
                self.wq(rd, res[0] as u128 | ((res[1] as u128) << 64));
            }
            0x03 => {
                let a4 = lanes(A, 4);
                let x = sx32((sgn(b4[0], 32) >> (a4[0] & 31)) as i64) as u128;
                let y = sx32((sgn(b4[2], 32) >> (a4[2] & 31)) as i64) as u128;
                self.wq(rd, x | (y << 64));
            }
            0x08 => {
                let v = self.rq(rs);
                self.hi = v as u64;
                self.hi1 = (v >> 64) as u64;
            }
            0x09 => {
                let v = self.rq(rs);
                self.lo = v as u64;
                self.lo1 = (v >> 64) as u64;
            }
            0x0A => {
                let (a8, b8) = (lanes(A, 8), lanes(B, 8));
                self.wq(rd, join(&ii(&[b8[0], a8[0], b8[2], a8[2], b8[4], a8[4], b8[6], a8[6]]), 8));
            }
            0x0E => self.wq(rd, (A >> 64) | ((B >> 64) << 64)),
            0x12 => self.wq(rd, A | B),
            0x13 => self.wq(rd, !(A | B)),
            0x1A => {
                let b8 = lanes(B, 8);
                self.wq(rd, join(&ii(&[b8[0], b8[2], b8[1], b8[3], b8[4], b8[6], b8[5], b8[7]]), 8));
            }
            0x1B => {
                let b8 = lanes(B, 8);
                self.wq(rd, join(&ii(&[b8[0], b8[0], b8[0], b8[0], b8[4], b8[4], b8[4], b8[4]]), 8));
            }
            0x1E => self.wq(rd, join(&ii(&[b4[0], b4[2], b4[1], b4[3]]), 4)),
            _ => return Err(Fault(format!("MMI3 sa={sa:#x}"))),
        }
        Ok(())
    }

    // ---- VIF0 DMA during the VU0 boot (difftest.py EE.dma_check / vif0_dma / vif0) -----------------
    fn dma_check(&mut self, addr: u32) -> R<()> {
        let chcr = self.mem.read_u(0x1000_8000, 4)? as u32;
        if addr != 0x1000_8000 || chcr & 0x100 == 0 {
            return Ok(());
        }
        self.vif0_dma(chcr)?;
        self.mem.write(0x1000_8000, &(chcr & !0x100).to_le_bytes())
    }

    fn vif0_dma(&mut self, chcr: u32) -> R<()> {
        let rd = |m: &Mem, a: u32, n: usize| -> R<Vec<u8>> {
            m.read_vec(if a < 0x7000_0000 { a & 0x0FFF_FFFF } else { a }, n)
        };
        let reg = |m: &Mem, a: u32| -> R<u32> { Ok(m.read_u(a, 4)? as u32) };
        let (mode, tte) = ((chcr >> 2) & 3, chcr & 0x40);
        let mut stream = Vec::new();
        if mode == 0 {
            let madr = reg(&self.mem, 0x1000_8010)?;
            let qwc = reg(&self.mem, 0x1000_8020)? & 0xFFFF;
            stream.extend(rd(&self.mem, madr, qwc as usize * 16)?);
        } else {
            let mut tadr = reg(&self.mem, 0x1000_8030)?;
            for _ in 0..10000 {
                let tag = rd(&self.mem, tadr, 16)?;
                let lo = u64::from_le_bytes(tag[..8].try_into().unwrap());
                let (qwc, tid, ta) = ((lo & 0xFFFF) as u32, (lo >> 28) & 7, ((lo >> 32) & 0x7FFF_FFFF) as u32);
                if tte != 0 {
                    stream.extend_from_slice(&tag[8..16]);
                }
                let nxt;
                if matches!(tid, 1 | 2 | 7) {
                    stream.extend(rd(&self.mem, tadr + 16, qwc as usize * 16)?);
                    nxt = if tid == 1 { tadr + 16 + qwc * 16 } else { ta };
                } else if matches!(tid, 0 | 3 | 4) {
                    stream.extend(rd(&self.mem, ta, qwc as usize * 16)?);
                    nxt = tadr + 16;
                } else {
                    return Err(Fault(format!("unsupported: VIF0 DMA tag id {tid}")));
                }
                if tid == 0 || tid == 7 {
                    break;
                }
                tadr = nxt;
            }
        }
        self.vif0(&stream)
    }

    fn vif0(&mut self, st: &[u8]) -> R<()> {
        let (mut i, mut cl, mut wl) = (0usize, 1u32, 1u32);
        while i + 4 <= st.len() {
            let w = u32::from_le_bytes(st[i..i + 4].try_into().unwrap());
            let cmd = (w >> 24) & 0x7F;
            i += 4;
            match cmd {
                0x01 => {
                    cl = w & 0xFF;
                    wl = (w >> 8) & 0xFF;
                }
                0x00 | 0x05 | 0x07 | 0x10 | 0x11 | 0x13 | 0x14 | 0x15 | 0x17 => {}
                0x20 => i += 4,
                0x30 | 0x31 => i += 16,
                0x4A => {
                    let num = match (w >> 16) & 0xFF {
                        0 => 256,
                        n => n,
                    } as usize;
                    let addr = (w & 0xFFFF) * 8;
                    i = (i + 7) & !7;
                    let end = (i + num * 8).min(st.len());
                    let chunk = st[i.min(st.len())..end].to_vec();
                    self.mem.write(crate::vu0::MICRO + (addr & 0xFFF), &chunk)?;
                    i += num * 8;
                }
                c if c >= 0x60 => {
                    let (vn, vl) = ((c >> 2) & 3, c & 3);
                    let num = match (w >> 16) & 0xFF {
                        0 => 256,
                        n => n,
                    };
                    let addr = w & 0x3FF;
                    let usn = (w >> 14) & 1;
                    let bits = [32u32, 16, 8, 5][vl as usize];
                    let n = ((num * (vn + 1) * bits + 31) / 32 * 4) as usize;
                    let data = st[i.min(st.len())..(i + n).min(st.len())].to_vec();
                    i += n;
                    if bits == 5 {
                        return Err(Fault("unsupported: VIF UNPACK V4-5".into()));
                    }
                    let es = (bits / 8) as usize;
                    for e in 0..num {
                        let mut comps: Vec<u32> = Vec::new();
                        for c in 0..=vn {
                            let o = ((e * (vn + 1) + c) as usize) * es;
                            let mut v: i64 = 0;
                            for k in 0..es {
                                if o + k < data.len() {
                                    v |= (data[o + k] as i64) << (8 * k);
                                }
                            }
                            if usn == 0 && es < 4 && (v >> (8 * es - 1)) != 0 {
                                v -= 1 << (8 * es);
                            }
                            comps.push(v as u32);
                        }
                        if vn == 0 {
                            comps = vec![comps[0]; 4];
                        }
                        while comps.len() < 4 {
                            comps.push(0);
                        }
                        let q = if cl >= wl { addr + (e / wl) * cl + (e % wl) } else { addr + e };
                        let mut b = Vec::with_capacity(16);
                        for c in &comps[..4] {
                            b.extend_from_slice(&c.to_le_bytes());
                        }
                        self.mem.write(crate::vu0::DATA + ((q & 0xFF) << 4), &b)?;
                    }
                }
                _ => return Err(Fault(format!("unsupported: VIF0 command 0x{w:08x}"))),
            }
        }
        Ok(())
    }
}

pub fn divide(a: u64, b: u64, signed: bool) -> (u64, u64) {
    if signed {
        let (x, y) = (s32(a), s32(b));
        if y == 0 {
            return (sx32(if x < 0 { 1 } else { -1 }), sx32(x));
        }
        if x == -0x8000_0000 && y == -1 {
            return (sx32(x), 0);
        }
        let q = x / y;
        return (sx32(q), sx32(x - q * y));
    }
    let (x, y) = (a & M32, b & M32);
    if y == 0 {
        return (sx32(-1), sx32(x as i64));
    }
    (sx32((x / y) as i64), sx32((x % y) as i64))
}

#[inline]
fn lanes(v: u128, n: u32) -> Vec<u128> {
    let b = 128 / n;
    let m: u128 = if b == 128 { u128::MAX } else { (1u128 << b) - 1 };
    (0..n).map(|i| (v >> (b * i)) & m).collect()
}

#[inline]
fn join(ls: &[i128], n: u32) -> u128 {
    let b = 128 / n;
    let m: u128 = (1u128 << b) - 1;
    let mut out = 0u128;
    for (i, x) in ls.iter().enumerate() {
        out |= ((*x as u128) & m) << (b * i as u32);
    }
    out
}

#[inline]
fn ii(v: &[u128]) -> Vec<i128> {
    v.iter().map(|x| *x as i128).collect()
}

#[inline]
fn sgn(x: u128, b: u32) -> i128 {
    if (x >> (b - 1)) & 1 != 0 {
        x as i128 - (1i128 << b)
    } else {
        x as i128
    }
}

/// DPL_PS2_TRACE=1: every jal/jalr the emulated PS2 code executes, on stderr (which real callees ran)
pub static TRACE: std::sync::LazyLock<bool> = std::sync::LazyLock::new(|| std::env::var("DPL_PS2_TRACE").is_ok());
