//! Everything the rewrite rules need, loaded once and shared read-only by the worker threads.
use crate::util::*;
use regex::Regex;
use std::sync::LazyLock;
use std::collections::{BTreeSet, HashMap, HashSet};

/// A struct's PS2 layout, from dpl.h's offset comments (autoport.py parse_layout).
#[derive(Default)]
pub struct Layout {
    pub size: i64,
    pub union: bool,
    pub fields: Vec<(i64, String, String, Vec<i64>)>,
    pub bases: Vec<String>,
    pub odd: bool,
    pub anon: HashMap<i64, String>,
}

pub struct Model {
    pub ghidra: HashMap<u32, (String, u8)>,
    pub ps2_only: HashMap<u32, String>,
    /// port/bodies/<addr>.cpp: hand bodies used in place of the translation
    pub hand: HashMap<u32, String>,
    pub vu0_micro: HashMap<u32, String>,
    pub vu0_redone: HashSet<u32>,
    pub vf0w: HashMap<u32, String>,
    /// free function name -> {(struct return type, parameter count)} (dpl.h prototypes returning a struct by value)
    pub sret: HashMap<String, HashSet<(String, usize)>>,
    /// DAT_xxxxxxxx -> its size in bytes, from the type Ghidra's whole-program export declares it with
    pub dat_size: HashMap<u32, u32>,
    /// letters/digits of a template free function's original name (no return type) -> its dpl.h name (unique only)
    pub tfunc: HashMap<String, Option<String>>,
    /// class -> the name of its first member (PS2 offset 0) in Ghidra's own struct (the whole-program export)
    pub gh_first: HashMap<String, String>,
    /// (type, member) pairs dpl.h types differently from Ghidra (port/retyped_fields.tsv, gen_port_headers)
    pub retyped: HashSet<(String, String)>,
    /// class -> (bytes, member -> byte offset) of Ghidra's vtable struct 'class__vtable' (8-byte entries; filler bytes
    /// 'undefinedN'); only structs made of those two kinds of member
    pub gh_vt: HashMap<String, (u32, HashMap<String, u32>)>,
    pub stabs_names: HashMap<u32, HashMap<String, String>>,
    pub singletons: HashMap<i64, String>,
    pub cvtw: HashMap<u32, usize>,
    pub gnames: HashMap<String, String>,
    pub orig2port: HashMap<String, String>,
    pub types: HashSet<String>,
    pub globals: HashSet<String>,
    pub funcs: HashSet<String>,
    pub typedef: HashMap<String, String>,
    pub methods: HashMap<String, HashMap<String, bool>>,
    pub bases: HashMap<String, Vec<String>>,
    pub virtuals: HashMap<String, HashSet<String>>,
    pub fixed_nodes: HashMap<String, (String, u32)>,
    pub all_methods_cache: HashMap<String, HashMap<String, bool>>,
    pub v128: Vec<(String, bool)>,
    pub v128_map: HashMap<String, bool>,
    pub v128_rx: Option<Regex>,
    pub autoptr: HashSet<String>,
    pub autoptr_to: HashMap<String, String>,
    pub layout: HashMap<String, Layout>,
    pub enums: HashMap<String, i64>,
    pub ptr_typedef: HashSet<String>,
    pub gmap: HashMap<String, String>,
    pub fn_orig: HashMap<String, String>,
    pub suffix: HashMap<String, Option<String>>,
    pub singleton: HashMap<u32, String>,
    pub vslot: HashMap<(String, u32), String>,
    pub elf: crate::elf::Elf,
}

pub fn read_functions(path: &str) -> Vec<(u32, String)> {
    let text = read_lossy(path);
    let mut out = Vec::new();
    let mut cur: Option<u32> = None;
    let mut buf = String::new();
    for line in text.split_inclusive('\n') {
        if let Some(rest) = line.strip_prefix("@function ") {
            if let Some(c) = cur {
                out.push((c, std::mem::take(&mut buf)));
            }
            cur = u32::from_str_radix(rest.split_whitespace().next().unwrap_or(""), 16).ok();
            buf.clear();
        } else if cur.is_some() {
            buf.push_str(line);
        }
    }
    if let Some(c) = cur {
        out.push((c, buf));
    }
    out
}

/// '_7hamster_g_aSingletons' -> 'hamster::g_aSingletons'.
pub fn demangle_data(g: &str) -> Option<String> {
    let mut s = g.strip_prefix('_')?;
    if s.is_empty() {
        return None;
    }
    let mut parts: Vec<String> = Vec::new();
    let take = |s: &mut &str, parts: &mut Vec<String>| -> Option<()> {
        let nd = s.bytes().take_while(|c| c.is_ascii_digit()).count();
        if nd == 0 {
            return None;
        }
        let k: usize = s[..nd].parse().ok()?;
        *s = &s[nd..];
        let k2 = k.min(s.len());
        if !s.is_char_boundary(k2) {
            return None;
        }
        parts.push(s[..k2].to_string());
        *s = &s[k2..];
        Some(())
    };
    if s.starts_with('Q') && s.len() > 2 {
        let c1 = s.as_bytes()[1];
        let n = if c1.is_ascii_digit() { (c1 - b'0') as usize } else { 0 };
        s = &s[2..];
        for _ in 0..n {
            take(&mut s, &mut parts)?;
        }
    } else {
        take(&mut s, &mut parts)?;
    }
    if !s.starts_with('_') || s.len() < 2 {
        return None;
    }
    parts.push(s[1..].to_string());
    Some(parts.join("::"))
}

impl Model {
    pub fn load(root: &str) -> Model {
        let r8p = crate::util::round_dir(root);
        let r8 = read_functions(&format!("{}/FUNCTIONS.txt", r8p));
        let failed: HashSet<u32> = rows(&format!("{}/FUNCTIONS.txt.errors.tsv", r8p), b'\t')
            .iter()
            .filter_map(|r| hex(r.get("address")?))
            .collect();
        let mut redo: HashSet<u32> = failed.clone();
        for (a, b) in &r8 {
            if !b.contains('{') {
                redo.insert(*a);
            }
        }
        let mut ghidra: HashMap<u32, (String, u8)> = r8.into_iter().map(|(a, b)| (a, (b, 8))).collect();
        if !redo.is_empty() {
            let r7: HashMap<u32, String> =
                read_functions(&format!("{}/work/round7/FUNCTIONS.txt", root)).into_iter().collect();
            for a in &redo {
                match r7.get(a) {
                    Some(b) if b.contains('{') => {
                        ghidra.insert(*a, (b.clone(), 7));
                    }
                    _ => {
                        if failed.contains(a) {
                            ghidra.remove(a);
                        }
                    }
                }
            }
        }
        // Functions re-decompiled with the fixed r5900 language (work/autoport/redo_ghidra.sh): vcallms data flow,
        // vf0 = (0, 0, 0, 1), jump tables given to Ghidra (tools/ghidra_scripts/RecoverJumpTables.java)
        let mut vu0_redone: HashSet<u32> = HashSet::new();
        let mut redone: HashSet<u32> = HashSet::new();
        for f in ["vu0_FUNCTIONS.txt", "vf0_FUNCTIONS.txt", "jt_FUNCTIONS.txt"] {
            let p = format!("{}/work/autoport/{}", root, f);
            if !std::path::Path::new(&p).exists() {
                continue;
            }
            for (a, b) in read_functions(&p) {
                if f.starts_with("vu0") {
                    vu0_redone.insert(a);
                }
                if b.contains('{') {
                    ghidra.insert(a, (b, 8));
                    redone.insert(a);
                }
            }
        }
        let mut hand = HashMap::new();
        if let Ok(rd) = std::fs::read_dir(format!("{}/port/bodies", root)) {
            for e in rd.flatten() {
                let n = e.file_name().to_string_lossy().to_string();
                if let Some(h) = n.strip_suffix(".cpp") {
                    if !h.is_empty() && h.bytes().all(|c| c.is_ascii_digit() || (b'a'..=b'f').contains(&c)) {
                        let t = read_lossy(&e.path().to_string_lossy());
                        hand.insert(u32::from_str_radix(h, 16).unwrap(), t.trim_end_matches('\n').to_string());
                    }
                }
            }
        }
        let mut ps2_only = HashMap::new();
        for l in read_lossy(&format!("{}/port/ps2_only.txt", root)).lines() {
            if l.trim().is_empty() {
                continue;
            }
            let mut it = l.trim_start().splitn(2, char::is_whitespace);
            let a = u32::from_str_radix(it.next().unwrap(), 16).unwrap();
            ps2_only.insert(a, it.next().unwrap_or("").trim().to_string());
        }
        let mut vu0_micro = HashMap::new();
        for l in read_lossy(&format!("{}/port/vu0_micro.txt", root)).lines() {
            let w: Vec<&str> = l.split_whitespace().collect();
            if w.len() >= 2 {
                vu0_micro.insert(u32::from_str_radix(w[0], 16).unwrap(), w[1].to_string());
            }
        }
        let mut vf0w = HashMap::new();
        for l in read_lossy(&format!("{}/work/autoport/vf0w.tsv", root)).lines() {
            let w: Vec<&str> = l.split_whitespace().collect();
            if w.len() >= 3 {
                vf0w.insert(hex(w[0]).unwrap(), w[2].to_string());
            }
        }
        for a in &redone {
            vf0w.remove(a); // decompiled with vf0 = (0, 0, 0, 1)
        }
        // hamster::g_aSingletons index -> its ESingletonType name
        let mut singletons: HashMap<i64, String> = HashMap::new();
        {
            let h = read_lossy(&format!("{}/port/include/dpl.h", root));
            let re_e = Regex::new(r"(?ms)^enum ESingletonType : int \{[^\n]*\n(.*?)^\};").unwrap();
            let re_v = Regex::new(r"(?m)^\t(\w+) = (-?\d+),?$").unwrap();
            if let Some(c) = re_e.captures(&h) {
                for v in re_v.captures_iter(&c[1]) {
                    if let Ok(n) = v[2].parse::<i64>() {
                        singletons.entry(n).or_insert_with(|| v[1].to_string());
                    }
                }
            }
        }
        // tools/stabs_names.py: original names of Ghidra temporaries (STABS locals matched by register and pc)
        let mut stabs_names: HashMap<u32, HashMap<String, String>> = HashMap::new();
        for l in read_lossy(&format!("{}/work/autoport/stabs_names.tsv", root)).lines().skip(1) {
            let w: Vec<&str> = l.split('\t').collect();
            if w.len() >= 3 {
                if let Some(a) = hex(w[0]) {
                    stabs_names.entry(a).or_default().insert(w[1].to_string(), w[2].to_string());
                }
            }
        }
        let mut cvtw = HashMap::new();
        for l in read_lossy(&format!("{}/work/autoport/cvtw.tsv", root)).lines() {
            let w: Vec<&str> = l.split_whitespace().collect();
            if w.len() >= 2 {
                cvtw.insert(hex(w[0]).unwrap(), w[1].parse().unwrap());
            }
        }
        let gn = rows(&format!("{}/port/ghidra_names.tsv", root), b'\t');
        let mut gnames = HashMap::new();
        let mut orig2port = HashMap::new();
        let mut orig_order: Vec<(String, String)> = Vec::new();
        for r in &gn {
            gnames.insert(r["ghidra"].clone(), r["port"].clone());
        }
        for r in &gn {
            if !orig2port.contains_key(&r["original"]) {
                orig2port.insert(r["original"].clone(), r["port"].clone());
                orig_order.push((r["original"].clone(), r["port"].clone()));
            }
        }
        let voids: Vec<(String, String)> = orig2port
            .iter()
            .filter(|(k, _)| k.starts_with("void "))
            .map(|(k, v)| (k[5..].to_string(), v.clone()))
            .collect();
        for (k, v) in voids {
            // 'void hamster::SHamsterDelete' is written 'hamster::SHamsterDelete' (one 'void X' per X: order-free)
            orig2port.entry(k).or_insert(v);
        }
        let mut m = Model {
            ghidra,
            ps2_only,
            hand,
            vu0_micro,
            vu0_redone,
            vf0w,
            stabs_names,
            singletons,
            cvtw,
            gnames,
            orig2port,
            types: HashSet::new(),
            globals: HashSet::new(),
            funcs: HashSet::new(),
            typedef: HashMap::new(),
            methods: HashMap::new(),
            bases: HashMap::new(),
            virtuals: HashMap::new(),
            fixed_nodes: HashMap::new(),
            all_methods_cache: HashMap::new(),
            v128: vec![],
            v128_map: HashMap::new(),
            v128_rx: None,
            autoptr: HashSet::new(),
            autoptr_to: HashMap::new(),
            layout: HashMap::new(),
            enums: HashMap::new(),
            ptr_typedef: HashSet::new(),
            gmap: HashMap::new(),
            fn_orig: HashMap::new(),
            suffix: HashMap::new(),
            singleton: HashMap::new(),
            vslot: HashMap::new(),
            sret: HashMap::new(),
            dat_size: HashMap::new(),
            tfunc: HashMap::new(),
            gh_first: HashMap::new(),
            retyped: read_lossy(&format!("{}/port/retyped_fields.tsv", root))
                .lines()
                .skip(1)
                .filter_map(|l| l.split_once('\t').map(|(a, b)| (a.to_string(), b.to_string())))
                .collect(),
            gh_vt: HashMap::new(),
            elf: crate::elf::Elf::load(&format!(
                "{}/../Driver - Parallel Lines (Feb 6, 2006 20/Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)/SLES_535.56",
                root
            )),
        };
        m.parse_dpl_h(root, &orig_order);
        m.singletons_and_slots(root);
        m.load_fixed_nodes(&read_lossy(&format!("{}/port/include/dpl.h", root)));
        m.load_sret(&read_lossy(&format!("{}/port/include/dpl.h", root)));
        m.load_tfuncs(&read_lossy(&format!("{}/port/include/dpl.h", root)));
        m.load_dat_sizes(&format!("{}/ghidra_export/dpl.c", crate::util::round_dir(root)));
        m.load_gh_first(&format!("{}/ghidra_export/dpl.h", crate::util::round_dir(root)));
        let keys: Vec<String> = m.methods.keys().cloned().collect();
        for k in keys {
            let am = m.all_methods_uncached(&k, &mut HashSet::new());
            m.all_methods_cache.insert(k, am);
        }
        m
    }

    fn parse_dpl_h(&mut self, root: &str, orig_order: &[(String, String)]) {
        let path = format!("{}/port/include/dpl.h", root);
        let text = read_lossy(&path);
        let rx_meth = Regex::new(r"^\t(static |virtual )?(?:[^(/]*?[\s*&])?(~?\w+)\(").unwrap();
        let rx_struct = Regex::new(r"^(?:struct|union|class) (\w+)(?: : ([^{]+))? \{").unwrap();
        let rx_oneline = Regex::new(r"\};\s*//").unwrap();
        let rx_any = Regex::new(r"^(?:struct|union|class|enum) (\w+)").unwrap();
        let rx_td1 = Regex::new(r"^typedef (?:struct |enum |union )?([\w ]+?) (\w+); //").unwrap();
        let rx_tdp = Regex::new(r"^typedef (?:const )?(?:struct |union )?[\w ]+? ?\*(\w+); //").unwrap();
        let rx_td2 = Regex::new(r"^typedef .*?\(?\**(\w+)\)?(\[[^\]]*\])*(\([^)]*\))?; //").unwrap();
        let rx_ext = Regex::new(r"^extern .*?\b(\w+)(\[[^\]]*\])*;").unwrap();
        let rx_fn = Regex::new(r"^[A-Za-z_].*?\b(\w+)\(.*\);").unwrap();
        let ws = Regex::new(r"\s+").unwrap();
        let mut cur: Option<String> = None;
        for line in text.split_inclusive('\n') {
            let l = line.strip_suffix('\n').unwrap_or(line);
            if let Some(c) = &cur {
                if line.starts_with("};") {
                    cur = None;
                    continue;
                }
                if let Some(m) = rx_meth.captures(l) {
                    if !line.trim_start().starts_with("/*") {
                        let st = m.get(1).map_or(false, |x| x.as_str() == "static ");
                        self.methods.get_mut(c).unwrap().entry(m[2].to_string()).or_insert(st);
                        if m.get(1).map_or(false, |x| x.as_str() == "virtual ") {
                            self.virtuals.entry(c.clone()).or_default().insert(m[2].to_string());
                        }
                    }
                }
                continue;
            }
            if let Some(m) = rx_struct.captures(l) {
                let c = m[1].to_string();
                self.types.insert(c.clone());
                let one_line = line.trim_end().ends_with("};") || rx_oneline.is_match(l);
                self.methods.entry(c.clone()).or_default();
                let bases = m
                    .get(2)
                    .map(|b| {
                        b.as_str()
                            .split(',')
                            .filter(|x| !x.trim().is_empty())
                            .map(|x| x.split_whitespace().last().unwrap().to_string())
                            .collect()
                    })
                    .unwrap_or_default();
                self.bases.insert(c.clone(), bases);
                cur = if one_line { None } else { Some(c) };
                continue;
            }
            if let Some(m) = rx_any.captures(l) {
                self.types.insert(m[1].to_string());
                continue;
            }
            if let Some(m) = rx_tdp.captures(l) {
                self.ptr_typedef.insert(m[1].to_string()); // 'typedef void *creator_function_return_type;'
            }
            if let Some(m) = rx_td1.captures(l) {
                self.typedef.insert(m[2].to_string(), ws.replace_all(&m[1], "").into_owned());
            }
            if let Some(m) = rx_td2.captures(l) {
                self.types.insert(m[1].to_string());
                continue;
            }
            if let Some(m) = rx_ext.captures(l) {
                self.globals.insert(m[1].to_string());
                continue;
            }
            if let Some(m) = rx_fn.captures(l) {
                self.funcs.insert(m[1].to_string());
            }
        }
        // long128 fields
        let rx_f = Regex::new(r"(?m)^\t/\* 0x[0-9a-f]+ \*/ (.+?) (\w+)((?:\[\d+\])*);").unwrap();
        let mut order: Vec<String> = vec![];
        let mut kinds: HashMap<String, Vec<(bool, bool)>> = HashMap::new();
        for c in rx_f.captures_iter(&text) {
            let n = c[2].to_string();
            if !kinds.contains_key(&n) {
                order.push(n.clone());
            }
            kinds.entry(n).or_default().push((&c[1] == "long128" || &c[1] == "__int128", !c[3].is_empty()));
        }
        for n in order {
            let k = &kinds[&n];
            let v: Vec<&(bool, bool)> = k.iter().filter(|x| x.0).collect();
            if !v.is_empty() && 2 * v.len() > k.len() {
                self.v128.push((n.clone(), v[0].1));
                self.v128_map.insert(n, v[0].1);
            }
        }
        if !self.v128.is_empty() {
            let mut names: Vec<&String> = self.v128.iter().map(|x| &x.0).collect();
            names.sort_by(|a, b| b.len().cmp(&a.len()));
            let alt: Vec<String> = names.iter().map(|n| regex::escape(n)).collect();
            self.v128_rx = Some(Regex::new(&format!(r"(?:\.|->)({})\[", alt.join("|"))).unwrap());
        }
        let rx_ap = Regex::new(r"(?m)^struct (\w+) \{ //[^\n]*\n\t/\* 0x0 \*/ ([^\n]*?)\s*\*m_pPointer;\n\};").unwrap();
        let rx_ap_t = Regex::new(r"\b(struct|class|const)\b|\s+").unwrap();
        for c in rx_ap.captures_iter(&text) {
            self.autoptr.insert(c[1].to_string());
            self.autoptr_to.insert(c[1].to_string(), rx_ap_t.replace_all(&c[2], "").into_owned());
        }
        self.parse_layout(&text);
        let rx_en = Regex::new(r"(?m)^enum (\w+) : (unsigned int|int|short|unsigned short|char|unsigned char)\b").unwrap();
        for c in rx_en.captures_iter(&text) {
            let sz = match &c[2] { "int" | "unsigned int" => 4, "short" | "unsigned short" => 2, _ => 1 };
            self.enums.insert(c[1].to_string(), sz);
        }
        let sorted_globals: BTreeSet<String> = self.globals.iter().cloned().collect();
        let mut gorder: Vec<(String, String)> = vec![];
        for g in sorted_globals {
            if let Some(q) = demangle_data(&g) {
                if !self.gmap.contains_key(&q) {
                    self.gmap.insert(q.clone(), g.clone());
                    gorder.push((q, g));
                }
            }
        }
        let rx_fo = Regex::new(r"(?m)^[A-Za-z_][^\n]*?\b(\w+)\([^\n]*\); // (\S+) 0x[0-9a-f]+$").unwrap();
        let mut forder: Vec<(String, String)> = vec![];
        for c in rx_fo.captures_iter(&text) {
            if c[2].contains("::") {
                if self.fn_orig.insert(c[2].to_string(), c[1].to_string()).is_none() {
                    forder.push((c[2].to_string(), String::new()));
                }
            }
        }
        let forder: Vec<(String, String)> =
            forder.into_iter().map(|(q, _)| (q.clone(), self.fn_orig[&q].clone())).collect();
        for table in [&forder, &orig_order.to_vec(), &gorder] {
            for (q, port) in table.iter() {
                let parts: Vec<&str> = q.split("::").collect();
                for k in 1..parts.len() {
                    let suf = parts[k..].join("::");
                    match self.suffix.get(&suf) {
                        Some(Some(x)) if x == port => {}
                        Some(_) => {
                            self.suffix.insert(suf, None);
                        }
                        None => {
                            self.suffix.insert(suf, Some(port.clone()));
                        }
                    }
                }
            }
        }
    }

    fn load_gh_first(&mut self, path: &str) {
        if !std::path::Path::new(path).exists() {
            return;
        }
        let rx = Regex::new(r"(?m)^struct (\w+) \{[^\n]*\n\s+[^;\n]*?\b(\w+)(?:\[\d+\])?;").unwrap();
        let text = read_lossy(path);
        for c in rx.captures_iter(&text) {
            self.gh_first.entry(c[1].to_string()).or_insert_with(|| c[2].to_string());
        }
        let vt = Regex::new(r"(?ms)^struct (\w+)__vtable \{\n(.*?)^\};").unwrap();
        let slot = Regex::new(r"^struct \w+__slot\d+ (\w+);$").unwrap();
        let undef = Regex::new(r"^undefined(\d*) \w+;$").unwrap();
        'cls: for c in vt.captures_iter(&text) {
            let (mut size, mut mem) = (0u32, HashMap::new());
            for l in c[2].lines() {
                let l = l.trim();
                if l.is_empty() {
                    continue;
                }
                if let Some(x) = slot.captures(l) {
                    mem.entry(x[1].to_string()).or_insert(size);
                    size += 8;
                } else if let Some(x) = undef.captures(l) {
                    size += if x[1].is_empty() { 1 } else { x[1].parse::<u32>().unwrap_or(1) };
                } else {
                    continue 'cls;
                }
            }
            if size % 8 == 0 && size > 0 {
                self.gh_vt.entry(c[1].to_string()).or_insert((size, mem));
            }
        }
    }

    fn load_dat_sizes(&mut self, path: &str) {
        if !std::path::Path::new(path).exists() {
            return;
        }
        let sizes: HashMap<&str, u32> = [("undefined", 1), ("undefined1", 1), ("undefined2", 2), ("undefined4", 4),
            ("undefined8", 8), ("float", 4), ("MAreal", 4), ("double", 8), ("int", 4), ("uint", 4), ("short", 2),
            ("ushort", 2), ("char", 1), ("uchar", 1), ("byte", 1), ("bool", 1)].into_iter().collect();
        let rx = Regex::new(r"(?m)^(\w+) DAT_([0-9a-f]{8});$").unwrap();
        let text = read_lossy(path);
        for c in rx.captures_iter(&text) {
            let a = u32::from_str_radix(&c[2], 16).unwrap();
            if let Some(&n) = sizes.get(&c[1]) {
                self.dat_size.entry(a).or_insert(n);
            }
        }
    }

    fn load_tfuncs(&mut self, dpl: &str) {
        let rx = Regex::new(r"(?m)^[^/\n]*?\b(\w+)\([^\n]*\); // (.+?) 0x[0-9a-f]+$").unwrap();
        let mut keys: HashMap<String, std::collections::BTreeSet<String>> = HashMap::new();
        for c in rx.captures_iter(dpl) {
            let (port, orig) = (&c[1], &c[2]);
            if !orig.contains('<') {
                continue;
            }
            let pre = orig.split('<').next().unwrap();
            let o = match pre.rfind(' ') {
                Some(i) => &orig[i + 1..],
                None => orig,
            };
            keys.entry(crate::util::name_key(o)).or_default().insert(port.to_string());
        }
        self.tfunc = keys.into_iter().map(|(k, v)| (k, if v.len() == 1 { v.into_iter().next() } else { None })).collect();
        self.tfunc.entry(String::new()).or_insert(None);
    }

    fn load_sret(&mut self, dpl: &str) {
        const SCALAR_RET: &[&str] = &["void", "int", "float", "bool", "char", "short", "long", "double", "unsigned",
                                      "MAreal", "uint", "uint32", "int32", "PHint", "EBool"];
        let rx = Regex::new(r"(?m)^(?:struct |class )?(\w+) (\w+)\((.*?)\);").unwrap();
        for c in rx.captures_iter(dpl) {
            let (rt, name, args) = (&c[1], &c[2], &c[3]);
            if SCALAR_RET.contains(&rt) || !self.layout.contains_key(rt) {
                continue;
            }
            let n = if args.trim().is_empty() || args.trim() == "void" { 0 } else { crate::util::split_args(args, true).len() };
            self.sret.entry(name.to_string()).or_default().insert((rt.to_string(), n));
        }
        // non-virtual, non-static member functions returning a class by value: GCC passes the result's address first,
        // then 'this', then the declared parameters
        let rxm = Regex::new(r"(?m)^\t(?:struct |class )?(\w+) (\w+)\((.*?)\);").unwrap();
        for c in rxm.captures_iter(dpl) {
            let (rt, name, args) = (&c[1], &c[2], &c[3]);
            if SCALAR_RET.contains(&rt) || !self.layout.contains_key(rt) {
                continue;
            }
            let n = if args.trim().is_empty() || args.trim() == "void" { 0 } else { crate::util::split_args(args, true).len() };
            self.sret.entry(name.to_string()).or_default().insert((rt.to_string(), n + 1));
        }
    }

    fn singletons_and_slots(&mut self, root: &str) {
        let rx = Regex::new(
            r"\(\(?([A-Za-z_][\w:]*) \*\)\s*hamster::g_aSingletons\[(0x[0-9a-f]+|\d+)\]|([A-Za-z_][\w:]*)::\w+\(hamster::g_aSingletons\[(0x[0-9a-f]+|\d+)\]",
        )
        .unwrap();
        let mut votes: HashMap<u32, HashMap<String, u32>> = HashMap::new();
        for (txt, _) in self.ghidra.values() {
            for m in rx.captures_iter(txt) {
                let (c, i) = if let Some(c) = m.get(1) { (c.as_str(), &m[2]) } else { (&m[3], &m[4]) };
                let c = self.orig2port.get(c).cloned().unwrap_or_else(|| flat(c));
                if self.types.contains(&c) {
                    if let Some(i) = parse_int0(i) {
                        *votes.entry(i).or_default().entry(c).or_insert(0) += 1;
                    }
                }
            }
        }
        for (i, v) in votes {
            let best = v.into_iter().max_by(|a, b| (a.1, &a.0).cmp(&(b.1, &b.0))).unwrap().0;
            self.singleton.insert(i, best);
        }
        // dpl.h 'CSingleton_<Class>_<ESingletonType_X>_ECageType...' instances name the class of each index: used
        // where no typed use voted, or the vote is not a struct with a layout (e.g. a float typedef)
        let enum_index: HashMap<String, i64> = self.singletons.iter().map(|(k, v)| (v.clone(), *k)).collect();
        let rx_cs = Regex::new(r"(?m)^struct CSingleton_(\w+?)_((?:ESingletonType|EStateType)_\w+?)_ECageType_\w*?\s*[;{:]").unwrap();
        let dpl = read_lossy(&format!("{}/port/include/dpl.h", root));
        for c in rx_cs.captures_iter(&dpl) {
            if let Some(&i) = enum_index.get(&c[2]) {
                if i < 0 {
                    continue;
                }
                let i = i as u32;
                let voted_ok = self.singleton.get(&i).map_or(false, |v| self.layout.contains_key(v));
                if self.layout.contains_key(&c[1]) && !voted_ok {
                    self.singleton.insert(i, c[1].to_string());
                }
            }
        }
        let tf = rows(&format!("{}/triage_functions.csv", crate::util::round_dir(root)), b',');
        let fs = rows(&format!("{}/symbols/functions.csv", root), b',');
        let mut name_at: HashMap<u32, String> = HashMap::new();
        for r in &tf {
            if let Some(a) = hex(&r["address"]) {
                name_at.insert(a, r["name"].clone());
            }
        }
        let mut nparams: HashMap<u32, i64> = HashMap::new();
        for r in &fs {
            if !r["address"].is_empty() {
                let a = hex(&r["address"]).unwrap();
                name_at.insert(a, r["name"].clone());
                nparams.insert(a, r["n_params"].parse().unwrap_or(0));
            }
        }
        let mut arity: HashMap<(String, u32), Option<i64>> = HashMap::new();
        let mut slots_of: Vec<(String, HashSet<u32>)> = vec![];
        let mut slot_idx: HashMap<String, usize> = HashMap::new();
        for line in read_lossy(&format!("{}/work/vtable_impls.tsv", root)).lines() {
            let p: Vec<&str> = line.split('\t').collect();
            if p.len() != 3 {
                continue;
            }
            let a = hex(p[2]).unwrap();
            let n: u32 = p[1].parse().unwrap();
            if let Some(nm) = name_at.get(&a) {
                let c = self.orig2port.get(p[0]).cloned().unwrap_or_else(|| flat(p[0]));
                self.vslot.insert((c.clone(), n), nm.rsplit("::").next().unwrap().to_string());
                arity.insert((c.clone(), n), nparams.get(&a).copied());
                let ix = *slot_idx.entry(c.clone()).or_insert_with(|| {
                    slots_of.push((c.clone(), HashSet::new()));
                    slots_of.len() - 1
                });
                slots_of[ix].1.insert(n);
            }
        }
        // singletons never cast to a type: infer from the slots used through them
        let rxu = Regex::new(
            r"\(\*\*\(code \*\*\)\(\*\(int \*\)hamster::g_aSingletons\[(0x[0-9a-f]+|\d+)\] \+ (0x[0-9a-f]+)\)\)\s*\(",
        )
        .unwrap();
        let join = Regex::new(r"\)\n\s+\(").unwrap();
        let mut uses: HashMap<u32, BTreeSet<(u32, usize)>> = HashMap::new();
        for (txt, _) in self.ghidra.values() {
            let txt = join.replace_all(txt, ")(");
            for m in rxu.captures_iter(&txt) {
                let i = match parse_int0(&m[1]) {
                    Some(i) => i,
                    None => continue,
                };
                let off = u32::from_str_radix(&m[2][2..], 16).unwrap() as i64;
                if self.singleton.contains_key(&i) || (off - 4).rem_euclid(8) != 0 {
                    continue;
                }
                let end = m.get(0).unwrap().end();
                let e = match_paren(&txt, end - 1);
                let n = split_args(sl(&txt, end as isize, e), false).len();
                uses.entry(i).or_default().insert((((off - 4).div_euclid(8)) as u32, n));
            }
        }
        // ESingletonType names the slots: a tie-breaker (see autoport.py infer_singletons)
        let mut senum: HashMap<u32, String> = HashMap::new();
        let dpl = read_lossy(&format!("{}/port/include/dpl.h", root));
        if let Some(st) = dpl.find("\nenum ESingletonType : int {") {
            let body = &dpl[st + 1..];
            let body = &body[..body.find("\n};").unwrap_or(body.len())];
            let re = Regex::new(r"(?m)^\t(?:ESingletonType|EObjectType)_(\w+) = (\d+),?$").unwrap();
            for c in re.captures_iter(body) {
                senum.entry(c[2].parse().unwrap()).or_insert_with(|| c[1].to_string());
            }
        }
        let mut hobj: HashMap<String, HashSet<String>> = HashMap::new();
        let rh = Regex::new(
            r"// CHamsterObject<([\w:]+),hamster::ESingletonType,(?:ESingletonType|EObjectType)_(\w+),([\w:]+),",
        )
        .unwrap();
        for c in rh.captures_iter(&dpl) {
            let port = |x: &str| self.orig2port.get(x).cloned().unwrap_or_else(|| flat(x));
            hobj.entry(c[2].to_string()).or_insert_with(|| [port(&c[1]), port(&c[3])].into_iter().collect());
        }
        let norm = |c: &str| -> String {
            let c = c.rsplit("__").next().unwrap_or(c);
            let b = c.as_bytes();
            let c = if b.len() > 1 && (b[0] == b'I' || b[0] == b'C') && b[1].is_ascii_uppercase() { &c[1..] } else { c };
            let c = c.strip_suffix("Class").unwrap_or(c);
            c.replace('_', "").to_lowercase()
        };
        for (i, us) in uses {
            let distinct: HashSet<u32> = us.iter().map(|x| x.0).collect();
            let cands: Vec<&String> = slots_of
                .iter()
                .filter(|(c, sl)| {
                    us.iter().all(|(k, n)| {
                        sl.contains(k)
                            && match arity.get(&(c.clone(), *k)) {
                                None | Some(None) => true,
                                Some(Some(a)) => *a == *n as i64,
                            }
                    })
                })
                .map(|(c, _)| c)
                .collect();
            let names_of = |cands: &Vec<&String>| -> HashSet<Vec<Option<String>>> {
                cands
                    .iter()
                    .map(|c| us.iter().map(|(k, _)| self.vslot.get(&((*c).clone(), *k)).cloned()).collect())
                    .collect()
            };
            let mut cands = cands;
            let mut names = names_of(&cands);
            if cands.is_empty() || distinct.len() < 2 || names.len() != 1 {
                let raw = senum.get(&i).cloned().unwrap_or_default();
                if let Some(h) = hobj.get(&raw) {
                    // exact classes: only the slots must exist (Ghidra sometimes misses an argument)
                    cands = slots_of
                        .iter()
                        .filter(|(c, sl)| h.contains(c) && us.iter().all(|(k, _)| sl.contains(k)))
                        .map(|(c, _)| c)
                        .collect();
                } else {
                    let want = raw.replace('_', "").to_lowercase();
                    cands.retain(|c| !want.is_empty() && norm(c) == want);
                }
                names = names_of(&cands);
                if cands.is_empty() {
                    continue;
                }
            }
            if names.len() == 1 {
                let best = cands
                    .iter()
                    .min_by(|a, b| {
                        let la = slots_of[slot_idx[a.as_str()]].1.len();
                        let lb = slots_of[slot_idx[b.as_str()]].1.len();
                        (la, a.as_str()).cmp(&(lb, b.as_str()))
                    })
                    .unwrap();
                self.singleton.insert(i, (*best).clone());
            }
        }
    }

    fn all_methods_uncached(&self, cls: &str, seen: &mut HashSet<String>) -> HashMap<String, bool> {
        if seen.contains(cls) || !self.methods.contains_key(cls) {
            return HashMap::new();
        }
        seen.insert(cls.to_string());
        let mut out = HashMap::new();
        if let Some(bs) = self.bases.get(cls) {
            for b in bs {
                out.extend(self.all_methods_uncached(b, seen));
            }
        }
        out.extend(self.methods[cls].iter().map(|(k, v)| (k.clone(), *v)));
        out
    }

    fn parse_layout(&mut self, text: &str) {
        let rx_f = Regex::new(r"^\t/\* 0x([0-9a-f]+) \*/ (.+?)\s*\b(\w+)((?:\[\d+\])*);(?: //.*)?$").unwrap();
        let rx_dim = Regex::new(r"\[(\d+)\]").unwrap();
        let rx_o1 = Regex::new(r"^\t[^/]*;\s*(//.*)?$").unwrap();
        let rx_o2 = Regex::new(r"^\t(?:static |virtual |friend )?[^(]*\(").unwrap();
        let rx_h = Regex::new(r"^(struct|union|class) (\w+)(?: : ([^{]+))? \{ // [^\n]*?, 0x([0-9a-f]+)\s*$").unwrap();
        let rx_nest = Regex::new(r"^\t/\* 0x([0-9a-f]+) \*/ (?:union|struct) \{$").unwrap();
        let rx_anon = Regex::new(r"^\t?\} (_anon\w*);$").unwrap();
        let mut cur: Option<String> = None;
        let mut nest: Option<i64> = None;
        for line in text.split('\n') {
            if let Some(name) = &cur {
                if line.starts_with("};") {
                    cur = None;
                    continue;
                }
                let l = self.layout.get_mut(name).unwrap();
                if let Some(m) = rx_nest.captures(line) {
                    nest = Some(i64::from_str_radix(&m[1], 16).unwrap());
                }
                if let (Some(m), Some(n)) = (rx_anon.captures(line), nest) {
                    l.anon.insert(n, m[1].to_string()); // an anonymous union/struct member at PS2 offset n
                }
                if let Some(m) = rx_f.captures(line) {
                    let dims = rx_dim.captures_iter(&m[4]).map(|d| d[1].parse().unwrap()).collect();
                    l.fields.push((i64::from_str_radix(&m[1], 16).unwrap(), m[2].trim().to_string(), m[3].to_string(), dims));
                } else if line.starts_with('\t') && !line.starts_with("\t/*") && rx_o1.is_match(line) && !rx_o2.is_match(line) {
                    l.odd = true; // a field without an offset comment (bitfield...): layout unknown
                }
                continue;
            }
            if let Some(m) = rx_h.captures(line) {
                let bases = m.get(3).map_or("", |x| x.as_str()).split(',')
                    .filter(|b| !b.trim().is_empty())
                    .map(|b| b.split_whitespace().last().unwrap().to_string())
                    .collect();
                let l = Layout { size: i64::from_str_radix(&m[4], 16).unwrap(), union: &m[1] == "union", bases,
                                 ..Default::default() };
                self.layout.insert(m[2].to_string(), l);
                cur = Some(m[2].to_string());
            }
        }
    }

    /// (size, kind) of a PS2 scalar field type: kind "ptr", "enum" or "num".
    pub fn ps2_scalar(&self, t: &str) -> Option<(i64, &'static str)> {
        let t = RE_KW_SCALAR.replace_all(t, "");
        let mut t: String = t.chars().filter(|c| !c.is_whitespace()).collect();
        if t.ends_with('*') || self.ptr_typedef.contains(&t) {
            return Some((4, "ptr"));
        }
        for _ in 0..4 {
            if let Some(n) = scalar_size(&t) {
                return Some((n, "num"));
            }
            match self.typedef.get(&t) {
                Some(x) => {
                    t = x.chars().filter(|c| !c.is_whitespace()).collect();
                    if t.ends_with('*') {
                        return Some((4, "ptr"));
                    }
                }
                None => break,
            }
        }
        self.enums.get(&t).map(|n| (*n, "enum"))
    }

    pub fn ps2_size(&self, t: &str, dims: &[i64]) -> Option<i64> {
        let t0 = RE_KW_AGG.replace_all(t, "");
        let t0 = t0.trim();
        let mut sz = match self.layout.get(t0) {
            Some(l) if !l.odd => l.size,
            _ => self.ps2_scalar(t)?.0,
        };
        for d in dims {
            sz *= d;
        }
        Some(sz)
    }

    /// (path, leaf type) of the member of `cls` at PS2 offset `off` (autoport.py resolve).
    pub fn resolve(&self, cls: &str, off: i64, size: Option<i64>, depth: u32) -> Option<(String, String)> {
        let l = self.layout.get(cls)?;
        if l.odd || depth > 8 {
            return None;
        }
        let mut cands = vec![];
        for (fo, ft, fname, dims) in &l.fields {
            let fs = match self.ps2_size(ft, dims) {
                Some(x) => x,
                None => continue,
            };
            if *fo <= off && off < fo + fs {
                cands.push((*fo, ft, fname, dims, fs));
            }
        }
        if cands.len() > 1 {
            return None;
        }
        if cands.is_empty() {
            let first = l.fields.iter().map(|f| f.0).min().unwrap_or(l.size);
            if !l.bases.is_empty() && off < first && !l.union {
                return self.resolve(&l.bases[0], off, size, depth + 1);
            }
            return None;
        }
        let (fo, ft, fname, dims, mut fs) = cands.pop().unwrap();
        let (mut rel, mut path) = (off - fo, fname.clone());
        if !dims.is_empty() {
            let mut el = fs;
            for d in dims {
                el = el.checked_div(*d)?;
            }
            for (k, _) in dims.iter().enumerate() {
                let mut sub = el;
                for d2 in &dims[k + 1..] {
                    sub *= d2;
                }
                path += &format!("[{}]", rel.div_euclid(sub));
                rel = rel.rem_euclid(sub);
            }
            fs = el;
        }
        let _ = fs;
        let t0 = RE_KW_AGG.replace_all(ft, "");
        let t0 = t0.trim();
        if self.layout.contains_key(t0) {
            if rel == 0 && size.is_none() {
                return Some((path, t0.to_string()));
            }
            let (p, leaf) = self.resolve(t0, rel, size, depth + 1)?;
            return Some((format!("{}.{}", path, p), leaf));
        }
        let sc = self.ps2_scalar(ft)?;
        if rel == 0 && size.map_or(true, |s| s == sc.0) {
            return Some((path, ft.clone()));
        }
        None
    }

    /// A stateless functor/tag struct: Ghidra's '(T)0x0' is T().
    pub fn is_empty(&self, t: &str) -> bool {
        self.layout.get(t).map_or(false, |l| l.size == 1 && l.fields.is_empty() && l.bases.is_empty() && !l.odd && !l.union)
    }

    pub fn is_virtual(&self, cls: &str, meth: &str) -> bool {
        fn go(m: &Model, cls: &str, meth: &str, seen: &mut HashSet<String>) -> bool {
            if !seen.insert(cls.to_string()) {
                return false;
            }
            m.virtuals.get(cls).map_or(false, |v| v.contains(meth))
                || m.bases.get(cls).map_or(false, |bs| bs.iter().any(|b| go(m, b, meth, seen)))
        }
        go(self, cls, meth, &mut HashSet::new())
    }

    /// element type -> (fixed_node type, PS2 offset of its 'value') for fixed_node<T, fixed_list_node_pointers>.
    fn load_fixed_nodes(&mut self, dpl: &str) {
        let re = Regex::new(
            r"(?m)^struct (fixed_node_\w+_fuz__fixed_list_node_pointers_) : public fixed_list_node_pointers \{[^\n]*\n\t/\* 0x([0-9a-f]+) \*/ (?:struct )?(\w+) value;$",
        )
        .unwrap();
        let (mut out, mut dup) = (HashMap::new(), HashSet::new());
        for c in re.captures_iter(dpl) {
            let t = c[3].to_string();
            if out.contains_key(&t) {
                dup.insert(t.clone());
            }
            out.insert(t, (c[1].to_string(), u32::from_str_radix(&c[2], 16).unwrap()));
        }
        out.retain(|k, _| !dup.contains(k));
        self.fixed_nodes = out;
    }

    pub fn all_methods(&self, cls: &str) -> Option<&HashMap<String, bool>> {
        self.all_methods_cache.get(cls)
    }

    pub fn suffix_of(&self, q: &str) -> Option<&String> {
        self.suffix.get(q).and_then(|x| x.as_ref())
    }
}

static RE_KW_SCALAR: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"\b(struct|class|enum|union|const)\b").unwrap());
static RE_KW_AGG: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"\b(struct|class|union)\b").unwrap());

fn scalar_size(t: &str) -> Option<i64> {
    Some(match t {
        "char" | "signedchar" | "unsignedchar" | "bool" | "uint8_t" | "int8_t" | "uint8" | "int8" => 1,
        "short" | "unsignedshort" | "uint16_t" | "int16_t" | "uint16" | "int16" => 2,
        "int" | "unsignedint" | "uint" | "uint32_t" | "int32_t" | "uint32" | "int32" | "float" | "size_t" | "MAreal" => 4,
        "double" | "longlong" | "unsignedlonglong" | "uint64_t" | "int64_t" => 8,
        "long128" => 16,
        _ => return None,
    })
}
