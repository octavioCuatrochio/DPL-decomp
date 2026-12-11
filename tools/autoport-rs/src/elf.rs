//! Data sections of the PS2 ELF, as tools/agent.py `_sections()` / `_read()` see them.
use regex::Regex;

pub struct Elf {
    data: Vec<u8>,
    sections: Vec<(u32, u32, u32)>, // (addr, size, file offset)
}

impl Elf {
    pub fn load(path: &str) -> Elf {
        let data = std::fs::read(path).unwrap_or_default();
        let out = std::process::Command::new("readelf").args(["-SW", path]).output();
        let txt = out.map(|o| String::from_utf8_lossy(&o.stdout).into_owned()).unwrap_or_default();
        let rx = Regex::new(
            r"\]\s+(\.\S*(?:data|rodata|lit\S*)\S*)\s+PROGBITS\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)",
        )
        .unwrap();
        let sections = rx
            .captures_iter(&txt)
            .map(|c| {
                (
                    u32::from_str_radix(&c[2], 16).unwrap(),
                    u32::from_str_radix(&c[4], 16).unwrap(),
                    u32::from_str_radix(&c[3], 16).unwrap(),
                )
            })
            .collect();
        Elf { data, sections }
    }

    pub fn read(&self, addr: u32, n: u32) -> Option<&[u8]> {
        for &(a, size, off) in &self.sections {
            if a <= addr && (addr as u64) < a as u64 + size as u64 {
                let start = (off + addr - a) as usize;
                let len = n.min(a + size - addr) as usize;
                let end = (start + len).min(self.data.len());
                return Some(&self.data[start.min(end)..end]);
            }
        }
        None
    }

    /// C string at addr as C++ source: (char *)"..." (non-printables, '"', '\\', '?' as octal).
    pub fn string_at(&self, addr: u32) -> Option<String> {
        let b = self.read(addr, 4096)?;
        let nul = b.iter().position(|&c| c == 0)?;
        let mut lit = String::from("(char *)\"");
        for &c in &b[..nul] {
            if (32..127).contains(&c) && c != 34 && c != 92 && c != 63 {
                lit.push(c as char);
            } else {
                lit.push_str(&format!("\\{:03o}", c));
            }
        }
        lit.push('"');
        Some(lit)
    }
}
