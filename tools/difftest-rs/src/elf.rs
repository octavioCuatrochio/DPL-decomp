//! Minimal little-endian ELF32 reader: PT_LOAD segments, section headers, .symtab.

pub struct Section {
    pub name: String,
    pub sh_type: u32,
    pub addr: u32,
    pub offset: u32,
    pub size: u32,
}

pub struct Symbol {
    pub name: String,
    pub value: u32,
    pub stype: u8,
}

pub struct Elf {
    pub data: Vec<u8>,
    pub loads: Vec<(u32, u32, u32)>, // (vaddr, file offset, filesz)
    pub sections: Vec<Section>,
    pub symbols: Vec<Symbol>,
}

fn u16_(b: &[u8], o: usize) -> u16 {
    u16::from_le_bytes([b[o], b[o + 1]])
}
fn u32_(b: &[u8], o: usize) -> u32 {
    u32::from_le_bytes([b[o], b[o + 1], b[o + 2], b[o + 3]])
}
fn cstr(b: &[u8], o: usize) -> String {
    let end = b[o..].iter().position(|&c| c == 0).map_or(b.len(), |p| o + p);
    String::from_utf8_lossy(&b[o..end]).into_owned()
}

impl Elf {
    pub fn load(path: &str) -> Elf {
        let data = std::fs::read(path).unwrap_or_else(|e| panic!("{path}: {e}"));
        let phoff = u32_(&data, 0x1c) as usize;
        let shoff = u32_(&data, 0x20) as usize;
        let phentsize = u16_(&data, 0x2a) as usize;
        let phnum = u16_(&data, 0x2c) as usize;
        let shentsize = u16_(&data, 0x2e) as usize;
        let shnum = u16_(&data, 0x30) as usize;
        let shstrndx = u16_(&data, 0x32) as usize;
        let mut loads = Vec::new();
        for i in 0..phnum {
            let p = phoff + i * phentsize;
            if u32_(&data, p) == 1 {
                loads.push((u32_(&data, p + 8), u32_(&data, p + 4), u32_(&data, p + 16)));
            }
        }
        let mut raw = Vec::new();
        for i in 0..shnum {
            let p = shoff + i * shentsize;
            raw.push((u32_(&data, p), u32_(&data, p + 4), u32_(&data, p + 12), u32_(&data, p + 16),
                      u32_(&data, p + 20), u32_(&data, p + 24), u32_(&data, p + 36)));
        }
        let stroff = raw[shstrndx].3 as usize;
        let sections: Vec<Section> = raw
            .iter()
            .map(|r| Section { name: cstr(&data, stroff + r.0 as usize), sh_type: r.1, addr: r.2, offset: r.3, size: r.4 })
            .collect();
        let mut symbols = Vec::new();
        if let Some(si) = sections.iter().position(|s| s.name == ".symtab") {
            let (off, size, link, ent) = (raw[si].3 as usize, raw[si].4 as usize, raw[si].5 as usize, raw[si].6 as usize);
            let ent = if ent == 0 { 16 } else { ent };
            let str_off = raw[link].3 as usize;
            for k in 0..size / ent {
                let p = off + k * ent;
                symbols.push(Symbol {
                    name: cstr(&data, str_off + u32_(&data, p) as usize),
                    value: u32_(&data, p + 4),
                    stype: data[p + 12] & 0xF,
                });
            }
        }
        Elf { data, loads, sections, symbols }
    }

    pub fn section(&self, name: &str) -> Option<&Section> {
        self.sections.iter().find(|s| s.name == name)
    }
}
