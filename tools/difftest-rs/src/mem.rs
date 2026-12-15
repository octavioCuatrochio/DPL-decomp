//! EE address map: main RAM 0..32 MB, scratchpad 0x70000000 (16 KB), VU0/VU1 memory 0x11000000 (64 KB),
//! DMA/VIF registers 0x10000000 (64 KB). Anything else faults (tools/eecpu.py Region/CPU.region).

pub const RAM_SIZE: u64 = 0x0800_0000;   // 128 MB: the PS2 has 32, but real recorded worlds need more room
pub const SPR: u32 = 0x7000_0000;
pub const VUMEM: u32 = 0x1100_0000;
pub const IO: u32 = 0x1000_0000;

#[derive(Debug, Clone)]
pub struct Fault(pub String);

pub type R<T> = Result<T, Fault>;

pub struct Mem {
    pub ram: Vec<u8>,
    pub spr: Vec<u8>,
    pub vu: Vec<u8>,
    pub io: Vec<u8>,
    pub dirty: Vec<u64>, // bitset of 4 KB RAM pages written since the last snapshot
    pub dirty_list: Vec<u32>,
}

impl Mem {
    pub fn new() -> Mem {
        Mem {
            ram: vec![0; RAM_SIZE as usize],
            spr: vec![0; 0x4000],
            vu: vec![0; 0x10000],
            io: vec![0; 0x10000],
            dirty: vec![0; (RAM_SIZE as usize >> 12) / 64],
            dirty_list: Vec::new(),
        }
    }

    #[inline]
    pub fn mark(&mut self, page: u32) {
        let (w, b) = ((page >> 6) as usize, page & 63);
        if self.dirty[w] & (1 << b) == 0 {
            self.dirty[w] |= 1 << b;
            self.dirty_list.push(page);
        }
    }

    /// (region index, offset): 0 RAM, 1 scratchpad, 2 VU, 3 IO.
    #[inline]
    pub fn region(&self, a: u32, n: usize) -> R<(u8, usize)> {
        let a64 = a as u64;
        if a64 + n as u64 <= RAM_SIZE {
            return Ok((0, a as usize));
        }
        for (i, lo, size) in [(1u8, SPR, 0x4000u64), (2, VUMEM, 0x10000), (3, IO, 0x10000)] {
            if lo as u64 <= a64 && a64 + n as u64 <= lo as u64 + size {
                return Ok((i, (a - lo) as usize));
            }
        }
        Err(Fault(format!("bad memory access at 0x{a:x}")))
    }

    fn buf(&self, r: u8) -> &Vec<u8> {
        match r {
            0 => &self.ram,
            1 => &self.spr,
            2 => &self.vu,
            _ => &self.io,
        }
    }

    pub fn read(&self, a: u32, n: usize) -> R<&[u8]> {
        let (r, o) = self.region(a, n)?;
        Ok(&self.buf(r)[o..o + n])
    }

    pub fn read_vec(&self, a: u32, n: usize) -> R<Vec<u8>> {
        Ok(self.read(a, n)?.to_vec())
    }

    pub fn read_u(&self, a: u32, n: usize) -> R<u128> {
        let b = self.read(a, n)?;
        let mut v: u128 = 0;
        for (i, x) in b.iter().enumerate() {
            v |= (*x as u128) << (8 * i);
        }
        Ok(v)
    }

    pub fn write(&mut self, a: u32, data: &[u8]) -> R<()> {
        let (r, o) = self.region(a, data.len())?;
        let buf = match r {
            0 => &mut self.ram,
            1 => &mut self.spr,
            2 => &mut self.vu,
            _ => &mut self.io,
        };
        buf[o..o + data.len()].copy_from_slice(data);
        if r == 0 && !data.is_empty() {
            let (p0, p1) = (a >> 12, (a + data.len() as u32 - 1) >> 12);
            for p in p0..=p1 {
                self.mark(p);
            }
        }
        Ok(())
    }

    /// write the low n bytes of v (little endian)
    pub fn write_u(&mut self, a: u32, v: u128, n: usize) -> R<()> {
        let b = v.to_le_bytes();
        self.write(a, &b[..n])
    }
}

pub struct Snapshot {
    pub ram: Vec<u8>,
    pub spr: Vec<u8>,
    pub vu: Vec<u8>,
    pub io: Vec<u8>,
}

impl Mem {
    pub fn snapshot(&mut self) -> Snapshot {
        for p in self.dirty_list.drain(..) {
            self.dirty[(p >> 6) as usize] &= !(1 << (p & 63));
        }
        Snapshot { ram: self.ram.clone(), spr: self.spr.clone(), vu: self.vu.clone(), io: self.io.clone() }
    }

    /// RAM: only the pages written since the snapshot; the small regions in full.
    pub fn restore(&mut self, s: &Snapshot) {
        for p in self.dirty_list.drain(..) {
            self.dirty[(p >> 6) as usize] &= !(1 << (p & 63));
            let lo = (p as usize) << 12;
            self.ram[lo..lo + 4096].copy_from_slice(&s.ram[lo..lo + 4096]);
        }
        self.spr.copy_from_slice(&s.spr);
        self.vu.copy_from_slice(&s.vu);
        self.io.copy_from_slice(&s.io);
    }
}
