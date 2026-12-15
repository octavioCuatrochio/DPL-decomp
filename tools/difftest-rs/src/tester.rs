//! difftest.py Tester: targets, stubs, PS2 trials, the native run, comparison and the report.
use crate::elf::Elf;
use crate::layout::{Func, Layout, TRef};
use crate::native::{self, hex, NatTrial, Native};
use crate::paths::{BUILD, ELF, ROOT, RUN, TEST_S};
use crate::ps2::{Abi, Arg, Ee, Res, RetClass, SName, StubKind, TErr, ENTRY_SP, SK, STACK_TOP};
use crate::pyfmt;
use crate::pyrand::PyRandom;
use std::collections::{BTreeMap, BTreeSet, HashMap, HashSet};

const FLOAT_TOL: f64 = 1e-5;
const NATIVE_STACK: u32 = 0xFFFF_FFFE;

// ---- small utilities ---------------------------------------------------------------------------
pub fn read_csv(path: &str) -> Vec<HashMap<String, String>> {
    let text = String::from_utf8_lossy(&std::fs::read(path).unwrap_or_else(|e| panic!("{path}: {e}"))).into_owned();
    let mut rows: Vec<Vec<String>> = Vec::new();
    let (mut row, mut field, mut q) = (Vec::new(), String::new(), false);
    let mut it = text.chars().peekable();
    while let Some(c) = it.next() {
        if q {
            if c == '"' {
                if it.peek() == Some(&'"') {
                    field.push('"');
                    it.next();
                } else {
                    q = false;
                }
            } else {
                field.push(c);
            }
            continue;
        }
        match c {
            '"' => q = true,
            ',' => row.push(std::mem::take(&mut field)),
            '\r' => {}
            '\n' => {
                row.push(std::mem::take(&mut field));
                rows.push(std::mem::take(&mut row));
            }
            _ => field.push(c),
        }
    }
    if !field.is_empty() || !row.is_empty() {
        row.push(field);
        rows.push(row);
    }
    let Some(head) = rows.first().cloned() else { return vec![] };
    rows[1..]
        .iter()
        .map(|r| head.iter().cloned().zip(r.iter().cloned().chain(std::iter::repeat(String::new()))).collect())
        .collect()
}

pub fn normpath(p: &str) -> String {
    let abs = p.starts_with('/');
    let mut out: Vec<&str> = Vec::new();
    for c in p.split('/') {
        match c {
            "" | "." => {}
            ".." => {
                if out.last().map_or(false, |l| *l != "..") {
                    out.pop();
                } else if !abs {
                    out.push("..");
                }
            }
            x => out.push(x),
        }
    }
    let s = out.join("/");
    if abs {
        format!("/{s}")
    } else if s.is_empty() {
        ".".into()
    } else {
        s
    }
}

fn b2f(b: u32) -> f64 {
    f32::from_bits(b) as f64
}

fn feq(x: f64, y: f64) -> bool {
    if x == y || (x.is_nan() && y.is_nan()) {
        return true;
    }
    // PS2 FPU: no Inf/NaN; exponent 255 is an ordinary value (x/0 gives +-0x7fffffff, overflow clamps
    // there). The port's IEEE +-inf (or NaN) of the same sign is that value; AGENTS.md: don't emulate.
    if !x.is_finite() && !y.is_finite() && x.is_sign_negative() == y.is_sign_negative() {
        return true;
    }
    (x - y).abs() <= FLOAT_TOL * 1.0f64.max(x.abs()).max(y.abs())
}

fn le(b: &[u8]) -> u128 {
    let mut v = 0u128;
    for (i, x) in b.iter().take(16).enumerate() {
        v |= (*x as u128) << (8 * i);
    }
    v
}

fn sl(b: &[u8], lo: usize, hi: usize) -> &[u8] {
    let lo = lo.min(b.len());
    &b[lo..hi.min(b.len()).max(lo)]
}

fn fmt_int(tr: &TRef, bs: &[u8]) -> String {
    let v = le(bs);
    if tr.is_ptr() {
        return format!("0x{v:x}");
    }
    if let TRef::I { u: false, .. } = tr {
        let n = bs.len();
        if n > 0 && (v >> (8 * n - 1)) & 1 != 0 {
            let x = v as i128 - (1i128 << (8 * n));
            return x.to_string();
        }
    }
    v.to_string()
}

const SONY_PREFIX: &[&str] = &["sce", "isce", "_sce", "sif", "Sif", "SIF", "_sif", "isif", "Deci2", "_kprintf", "kprintf"];
const SONY_NAMES: &[&str] = &[
    "CreateThread", "DeleteThread", "StartThread", "ExitThread", "ExitDeleteThread", "TerminateThread", "SleepThread",
    "WakeupThread", "CancelWakeupThread", "SuspendThread", "ResumeThread", "RotateThreadReadyQueue", "ReleaseWaitThread",
    "ChangeThreadPriority", "ReferThreadStatus", "GetThreadId", "CreateSema", "DeleteSema", "SignalSema", "WaitSema",
    "PollSema", "ReferSemaStatus", "SetAlarm", "ReleaseAlarm", "AddIntcHandler", "AddIntcHandler2", "RemoveIntcHandler",
    "AddDmacHandler", "AddDmacHandler2", "RemoveDmacHandler", "EnableIntc", "DisableIntc", "EnableDmac", "DisableDmac",
    "FlushCache", "SyncDCache", "InvalidDCache", "DI", "EI", "Exit", "_Exit", "LoadExecPS2", "ExecPS2", "SetGsCrt",
    "GsGetIMR", "GsPutIMR", "SetVSyncFlag", "SetSyscall", "SetupThread", "SetupHeap", "EndOfHeap", "ResetEE",
    "SetMemoryMode", "InitTLB", "GetMemorySize", "SifSetDma", "SifDmaStat", "Copy", "_InitSys", "InitAlarm", "InitThread",
    "InitExecPS2", "scePrintf",
];

pub fn sony(name: &str) -> bool {
    let n1 = name.strip_prefix('_').unwrap_or(name);
    if SONY_PREFIX.iter().any(|p| name.starts_with(p) || n1.starts_with(p)) {
        return true;
    }
    let n2 = name.strip_prefix('i').unwrap_or(name);
    SONY_NAMES.contains(&name) || SONY_NAMES.contains(&n2)
}

// MemoryRedirection.cpp's malloc_dbg / memalign_dbg / free_dbg are the game's heap entry points: stubs on both
// sides like malloc (rt.cpp gives the native side the same allocations), except in that file's own test
const ALLOC: &[&str] = &["__builtin_new", "__builtin_vec_new", "malloc", "_malloc_r", "calloc", "malloc_dbg"];
const ALLOC_ALIGNED: &[&str] = &["memalign", "memalign_dbg"];
const FREE: &[&str] = &["__builtin_delete", "__builtin_vec_delete", "free", "_free_r", "free_dbg"];
const IGNORED_RUNTIME: &[&str] =
    &["printf", "puts", "putchar", "fprintf", "vprintf", "_printf_r", "fflush", "abort", "exit", "_exit", "assert", "__assert", "__eprintf"];

/// Addresses of the `// 0xADDR` markers whose body (up to the next marker) still calls PS2_STUB(.
fn ps2_stub_markers(text: &str) -> HashSet<u32> {
    let mut out = HashSet::new();
    let mut cur: Option<u32> = None;
    for line in text.lines() {
        let t = line.trim_start();
        if let Some(rest) = t.strip_prefix("// 0x") {
            let hex: String = rest.chars().take_while(|c| c.is_ascii_hexdigit()).collect();
            if !hex.is_empty() && rest[hex.len()..].starts_with(' ') {
                cur = u32::from_str_radix(&hex, 16).ok();
                continue;
            }
        }
        if let Some(a) = cur {
            if t.starts_with("PS2_STUB(") {
                out.insert(a);
            }
        }
    }
    out
}

pub fn ps2_only_list() -> BTreeMap<u32, String> {
    let mut out = BTreeMap::new();
    if let Ok(t) = std::fs::read_to_string(format!("{ROOT}/port/ps2_only.txt")) {
        for l in t.lines() {
            let l = l.trim();
            if l.is_empty() {
                continue;
            }
            if let Some((a, why)) = l.split_once(char::is_whitespace) {
                if let Ok(a) = u32::from_str_radix(a, 16) {
                    out.insert(a, why.trim().to_string());
                }
            }
        }
    }
    out
}

/// Strings in the ELF's initialised data sections (string literal comparison).
pub struct Statics {
    secs: Vec<(u32, Vec<u8>)>,
}

impl Statics {
    pub fn new(elf: &Elf) -> Statics {
        let mut secs = Vec::new();
        for s in &elf.sections {
            if s.sh_type == 1 && s.name.starts_with('.') && s.name.contains("data") && !s.name.contains(char::is_whitespace) {
                let lo = s.offset as usize;
                let hi = (s.offset + s.size) as usize;
                if hi <= elf.data.len() {
                    secs.push((s.addr, elf.data[lo..hi].to_vec()));
                }
            }
        }
        Statics { secs }
    }
    fn string(&self, addr: u32) -> Option<&[u8]> {
        for (a, b) in &self.secs {
            if *a <= addr && (addr as u64) < *a as u64 + b.len() as u64 {
                let o = (addr - a) as usize;
                let end = b[o..].iter().position(|&c| c == 0)?;
                return Some(&b[o..o + end]);
            }
        }
        None
    }
    /// A pointer for the report: `0x43b330 "TERR:FMV\\LEGAL.XMV"` when it points to a string literal; the
    /// tester's markers for a local of the code under test / a native pointer it cannot map back are named.
    pub fn describe(&self, p: u32) -> String {
        if p == NATIVE_STACK {
            return "0xfffffffe (a local of the code under test)".into();
        }
        if p == 0xFFFF_FFFF {
            return "0xffffffff (not a PS2 object, global, function or string literal: a literal's text must match exactly)".into();
        }
        match self.string(p) {
            Some(b) if !b.is_empty() && b.len() < 200 && b.iter().all(|&c| (32..127).contains(&c)) => {
                format!("0x{p:x} \"{}\"", String::from_utf8_lossy(b).replace('\\', "\\\\").replace('"', "\\\""))
            }
            _ => format!("0x{p:x}"),
        }
    }
    /// Two pointers to identical string literals, or both to a local of the code under test.
    pub fn same_literal(&self, x: u64, y: u64) -> bool {
        if x == y {
            return true;
        }
        let (x32, y32) = (x as u32, y as u32);
        if y32 == NATIVE_STACK && (STACK_TOP - 0x10_0000..STACK_TOP).contains(&x32) {
            return true;
        }
        match self.string(x32) {
            Some(sx) => self.string(y32) == Some(sx),
            None => false,
        }
    }
}

// ---- trials ------------------------------------------------------------------------------------
#[derive(Clone, Debug)]
pub enum Ret {
    V,
    F(u32),
    P(u32),
    I(u64, u32),
    B(Vec<u8>),
}

#[derive(Clone, Debug)]
pub enum AVal {
    P(u32),
    F(u32),
    I(u64),
    S(Vec<u8>),
}

pub struct Trial {
    pub n: usize,
    pub objs: Vec<(usize, u32, Option<usize>, u32)>,
    pub inits: HashMap<usize, Vec<u8>>,
    pub sret_oid: Option<usize>,
    pub fin: HashMap<usize, Vec<u8>>,
    pub globals: Vec<(usize, Vec<u8>, Vec<u8>)>,
    pub ret: Ret,
    pub args: BTreeMap<usize, AVal>,
    pub calls: Vec<(u32, Option<Vec<Arg>>)>,
    pub results: Vec<Res>,
    pub allocs: Vec<(u32, u32)>,
    pub unknown: HashSet<u32>,
    /// the PS2 run met a float value the PC FPU treats differently (vu0::FPU_SPECIAL)
    pub fpu_special: bool,
    pub ptr_cells: HashSet<usize>,
    pub tails: HashMap<usize, Vec<u8>>,
    pub p32: Vec<(char, usize, u32, u32)>,
}

pub struct Args {
    pub file: String,
    pub trials: usize,
    pub seed: u64,
    pub func: Option<u32>,
    /// -v: list every skip reason of an UNTESTED function, not only the two most common
    pub verbose: bool,
    /// --replay DIR: trials are the recorded real inputs DIR/<addr>.rec (pc build, DPL_PC_RECORD)
    pub replay: Option<String>,
    /// --plan FILE: after the random trials, append "<addr> <global index>..." (globals each function touched)
    pub plan: Option<String>,
}

/// collections.Counter with most_common's order (count desc, then first insertion)
#[derive(Default)]
pub struct Counter(pub Vec<(String, usize)>);
impl Counter {
    pub fn add(&mut self, k: String) {
        if let Some(e) = self.0.iter_mut().find(|e| e.0 == k) {
            e.1 += 1;
        } else {
            self.0.push((k, 1));
        }
    }
    pub fn most_common(&self) -> Vec<(String, usize)> {
        let mut v = self.0.clone();
        v.sort_by(|a, b| b.1.cmp(&a.1)); // stable
        v
    }
    pub fn total(&self) -> usize {
        self.0.iter().map(|e| e.1).sum()
    }
    pub fn is_empty(&self) -> bool {
        self.0.is_empty()
    }
}

pub struct Row {
    pub name: String,
    pub size: u32,
    pub file: String,
}

pub struct Tester {
    pub L: &'static Layout,
    pub file: String,
    pub targets: Vec<(u32, &'static Func)>,
    /// per function: type indices its port body downcasts to (cast_targets)
    pub cast_hints: HashMap<u32, HashSet<usize>>,
    /// every function of the file (targets is only the --func one)
    pub file_funcs: Vec<(u32, &'static Func)>,
    pub allfuncs: BTreeMap<u32, Row>,
    pub allorder: Vec<u32>,
    pub ported: HashSet<String>,
    pub stubbed: HashSet<u32>,
    pub mocked: HashSet<u32>,
    pub ps2_only: BTreeMap<u32, String>,
    pub ee: Ee,
    pub default_ctor: HashMap<String, u32>,
    pub statics: Statics,
    construct_this: bool,
    pub args: Args,
    /// g_aSingletons slot -> the class registered there (CHamsterObject<T,hamster::ESingletonType,X,I,..>)
    singleton_types: HashMap<u32, usize>,
    /// slots the function under test has read so far: later trials put an object of that class there
    singleton_slots: BTreeSet<u32>,
    /// the ELF's _gp: $gp at entry (the game reaches .sdata/.sbss globals through it)
    gp: u32,
    /// type id (layout "id", the native kTypes index) -> index in L.types (replay)
    tid_key: HashMap<i64, usize>,
}

/// The CHamsterObject singletons: slot (ESingletonType value, from dpl.h) -> class. Only classes whose
/// registered interface is the class itself or its base at offset 0 (the slot holds that pointer).
fn singleton_types(L: &Layout) -> HashMap<u32, usize> {
    let mut vals: HashMap<String, u32> = HashMap::new();
    if let Ok(h) = std::fs::read_to_string(format!("{ROOT}/port/include/dpl.h")) {
        // every enumerator of `enum ESingletonType`, whatever its prefix (ESingletonType_*, EObjectType_*, ...)
        let mut inside = false;
        for l in h.lines() {
            let l = l.trim();
            if l.starts_with("enum ESingletonType : int {") {
                inside = true;
                continue;
            }
            if !inside {
                continue;
            }
            if l.starts_with("};") {
                break;
            }
            if let Some((n, v)) = l.trim_end_matches(',').split_once(" = ") {
                if let Ok(v) = v.trim().parse::<u32>() {
                    vals.insert(n.trim().to_string(), v);
                }
            }
        }
    }
    let mut out = HashMap::new();
    for (k, _) in &L.by_key {
        let Some(inner) = k.strip_prefix("CHamsterObject<").and_then(|r| r.strip_suffix('>')) else { continue };
        let mut args = Vec::new();
        let (mut depth, mut start) = (0i32, 0usize);
        for (i, c) in inner.char_indices() {
            match c {
                '<' => depth += 1,
                '>' => depth -= 1,
                ',' if depth == 0 => {
                    args.push(&inner[start..i]);
                    start = i + 1;
                }
                _ => {}
            }
        }
        args.push(&inner[start..]);
        if args.len() < 4 || args[1] != "hamster::ESingletonType" {
            continue;
        }
        let (Some(&slot), Some(&t)) = (vals.get(args[2]), L.by_key.get(args[0])) else { continue };
        let iface = args[3];
        // the interface is the class itself or any base at offset 0, however deep (CGameMenuLink :
        // IGameMenuLink_Actions : IGameMenuLink): the slot pointer is then the object pointer
        let mut ok = iface == args[0];
        let mut cur = Some(t);
        let mut depth = 0;
        while let (false, Some(c)) = (ok, cur) {
            cur = L.types[c].fields.iter().find_map(|f| match &f.t {
                TRef::S { t: Some(b), .. } if f.base && f.o == 0 => Some(*b),
                _ => None,
            });
            ok = matches!(cur, Some(b) if L.types[b].key == iface);
            depth += 1;
            if depth > 16 {
                break;
            }
        }
        if ok {
            out.insert(slot, t);
        }
    }
    out
}

pub fn ported_files() -> HashSet<String> {
    // Only files ticked in port/todo.md run for real (another agent's file may say PORTED while still being
    // written); game headers outside the TODO list (port/extra_files.tsv) have no tick: PORTED is their tick.
    let mut ticked = HashSet::new();
    if let Ok(t) = std::fs::read_to_string(format!("{ROOT}/port/todo.md")) {
        for l in t.lines() {
            if let Some(r) = l.strip_prefix("- [x] ") {
                if let Some(f) = r.split_whitespace().next() {
                    ticked.insert(normpath(f));
                }
            }
        }
    }
    if let Ok(t) = std::fs::read_to_string(format!("{ROOT}/port/extra_files.tsv")) {
        for l in t.lines().skip(1) {
            if let Some(f) = l.split('\t').next() {
                if !f.is_empty() {
                    ticked.insert(normpath(f));
                }
            }
        }
    }
    let mut out = HashSet::new();
    let src = format!("{ROOT}/src");
    let mut stack = vec![std::path::PathBuf::from(&src)];
    while let Some(d) = stack.pop() {
        let Ok(rd) = std::fs::read_dir(&d) else { continue };
        for e in rd.flatten() {
            let p = e.path();
            if p.is_dir() {
                stack.push(p);
                continue;
            }
            let rel = p.strip_prefix(&src).unwrap().to_string_lossy().into_owned();
            if !ticked.contains(&normpath(&rel)) {
                continue;
            }
            if let Ok(b) = std::fs::read(&p) {
                let first = b.split(|c| *c == b'\n').next().unwrap_or(b"");
                // MemoryRedirection.cpp is the heap (malloc/free wrappers): its callers keep it stubbed / mocked
                // (ALLOC, FREE, recorded operator new calls), never linked as ported code
                if first.starts_with(b"// STATUS: PORTED") && normpath(&rel) != "Projects/Driver4/MemoryRedirection.cpp" {
                    out.insert(rel);
                }
            }
        }
    }
    out
}

/// Offsets of every vtable pointer (`__vtable` fields) in type k, bases and member objects included.
fn vt_offsets(L: &Layout, k: usize, base: u32, out: &mut Vec<u32>, depth: u32) {
    if depth > 8 {
        return;
    }
    for f in &L.types[k].fields {
        if f.skip && f.n == "__vtable" {
            out.push(base + f.o);
        } else if let TRef::S { t: Some(b), .. } = &f.t {
            vt_offsets(L, *b, base + f.o, out, depth + 1);
        }
    }
}

impl Tester {
    pub fn new(args: Args, L: &'static Layout, elf: &Elf) -> Tester {
        let file = normpath(&args.file);
        let mut allfuncs = BTreeMap::new();
        let mut allorder = Vec::new();
        for r in read_csv(&format!("{ROOT}/work/round8/triage_functions.csv")) {
            let a = u32::from_str_radix(r["address"].trim_start_matches("0x"), 16).unwrap();
            allorder.push(a);
            allfuncs.insert(a, Row { name: r["name"].clone(), size: r["size"].parse().unwrap_or(0), file: r["file"].clone() });
        }
        let mut targets: Vec<(u32, &'static Func)> = Vec::new();
        for (a, r) in &allfuncs {
            if let Some(f) = L.funcs.get(a) {
                if normpath(&r.file) == file || f.pfile.as_deref() == Some(file.as_str()) {
                    targets.push((*a, f));
                }
            }
        }
        // The file's own functions run for real even under --func (the native side calls them directly).
        let file_addrs: HashSet<u32> = targets.iter().map(|t| t.0).collect();
        let file_funcs = targets.clone();
        if let Some(fa) = args.func {
            targets.retain(|t| t.0 == fa);
        }
        let ported = ported_files();
        let src_path = format!("{ROOT}/src/{file}");
        let stubs_src: Vec<(u32, Option<(usize, usize, String)>)> = match std::fs::read(&src_path) {
            Ok(b) => native::autoport_stubs(&String::from_utf8_lossy(&b)),
            Err(_) => vec![],
        };
        let cast_hints = match std::fs::read(&src_path) {
            Ok(b) => cast_targets(L, &String::from_utf8_lossy(&b)),
            Err(_) => HashMap::new(),
        };
        let mut sm: HashMap<u32, bool> = HashMap::new();
        for (a, v) in &stubs_src {
            sm.insert(*a, v.is_some());
        }
        let stubbed: HashSet<u32> = sm.keys().copied().collect();
        let mut mocked: HashSet<u32> = sm.iter().filter(|(_, v)| **v).map(|(a, _)| *a).collect();
        // A ticked file may keep AUTOPORT_FAIL bodies on purpose (PS2-only functions: PS2_STUB + AUTOPORT_FAIL,
        // so the tester mocks them). Its code runs for real in other files' tests: mock those functions there
        // too, on both sides (Native::build rewrites their bodies like the file under test's), or the port
        // traps where the PS2 runs the original.
        for pf in &ported {
            if *pf == normpath(&file) {
                continue;
            }
            if let Ok(b) = std::fs::read(format!("{ROOT}/src/{pf}")) {
                let t = String::from_utf8_lossy(&b);
                if t.contains("AUTOPORT_FAIL(") {
                    for (a, v) in native::autoport_stubs(&t) {
                        if v.is_some() {
                            mocked.insert(a);
                        }
                    }
                }
            }
        }
        // A PS2-only function (port/ps2_only.txt) is reported as such only while its port body still is a
        // PS2_STUB: once translated, it is tested like any other function.
        let mut ps2_only = ps2_only_list();
        if let Ok(b) = std::fs::read(&src_path) {
            let text = String::from_utf8_lossy(&b);
            let stubbed_bodies = ps2_stub_markers(&text);
            ps2_only.retain(|a, _| !file_addrs.contains(a) || stubbed_bodies.contains(a));
        }
        let mut bucket: HashMap<String, String> = HashMap::new();
        for r in read_csv(&format!("{ROOT}/work/round8/triage_files.csv")) {
            bucket.insert(r["file"].clone(), r["bucket"].clone());
        }
        let target_addrs = file_addrs;
        // "(no file)" game code (the physics engine) has a native mock (gen_test_tables.py): mock it here too.
        let native_mocks: HashSet<u32> = native::mock_bodies().keys().copied().collect();
        let called_tmpl = called_template_instances(&file);
        let mut stubs: HashMap<u32, (StubKind, Option<(u32, Abi)>)> = HashMap::new();
        for a in &allorder {
            let r = &allfuncs[a];
            let f = L.funcs.get(a);
            let name = r.name.as_str();
            let mut nf = normpath(&r.file);
            let mut b = bucket.get(&r.file).cloned().unwrap_or_else(|| "runtime".into());
            if let Some(f) = f {
                if let Some(pf) = &f.pfile {
                    if r.file.starts_with("sce/unknown/") {
                        nf = pf.clone();
                        b = "header".into();
                    } else if r.file == "(no file)" && ported.contains(&normpath(pf)) {
                        // physics engine code whose port file is ticked (utilities/memory.cpp): runs for real
                        // on both sides, like any ported file
                        nf = normpath(pf);
                    }
                }
            }
            let mock = |f: Option<&Func>| (StubKind::Mock, f.map(|f| (*a, Abi::new(L, f))));
            let own = target_addrs.contains(a) && name.ends_with("_dbg");
            if ALLOC.contains(&name) && !own {
                stubs.insert(*a, (StubKind::Alloc, None));
            } else if ALLOC_ALIGNED.contains(&name) && !own {
                stubs.insert(*a, (StubKind::AllocAligned, None));
            } else if FREE.contains(&name) && !own {
                stubs.insert(*a, (StubKind::Free, None));
            } else if IGNORED_RUNTIME.contains(&name) || sony(name) {
                stubs.insert(*a, (StubKind::Ignore, None));
            } else if mocked.contains(a) && f.is_some() {
                stubs.insert(*a, mock(f));
            } else if b == "runtime" && name.contains('<') && f.is_some() && !target_addrs.contains(a)
                && called_tmpl.contains(a) {
                // an STL template instance (find<...>) the port CALLS (by its dpl.h name): the native side links
                // its mock, so the PS2 side mocks it too. A port that inlines it (most do) leaves it running for
                // real on the PS2 side, like the rest of the runtime.
                stubs.insert(*a, mock(f));
            } else if target_addrs.contains(a) || ported.contains(&nf) || (b == "runtime" && !(r.file == "(no file)" && native_mocks.contains(a))) {
                // runs for real
            } else {
                stubs.insert(*a, mock(f));
            }
        }
        let mut ee = Ee::new(L, elf, stubs);
        ee.new_world(PyRandom::new(0), false);
        ee.boot_vu0(elf);
        let mut default_ctor = HashMap::new();
        for a in allfuncs.keys() {
            if let Some(g) = L.funcs.get(a) {
                if g.kind == "ctor" && g.params.is_empty() {
                    if let Some(c) = &g.cls {
                        default_ctor.entry(c.clone()).or_insert(*a);
                    }
                }
            }
        }
        let mut ee = ee;
        if let Some(g) = L.globals.iter().find(|g| g.n == "_7hamster_g_aSingletons" && g.a >= 0) {
            if let TRef::A { n, .. } = &g.t {
                ee.cpu.slot_global = Some((g.a, *n as u32));
            }
        }
        Tester {
            singleton_types: singleton_types(L),
            tid_key: L.types.iter().enumerate().map(|(k, t)| (t.id, k)).collect(),
            singleton_slots: BTreeSet::new(),
            gp: elf.symbols.iter().find(|s| s.name == "_gp").map_or(0, |s| s.value),
            L,
            file,
            targets,
            cast_hints,
            file_funcs,
            allfuncs,
            allorder,
            ported,
            stubbed,
            mocked,
            ps2_only,
            ee,
            default_ctor,
            statics: Statics::new(elf),
            construct_this: false,
            args,
        }
    }

    // ---- one PS2 trial -----------------------------------------------------------------------------
    /// Recorded world (replay): every object of the sample in the heap, its vtable pointers, its pointer fields
    /// resolved; the sample's globals. Returns the PS2 address of each object id.
    fn replay_world(&mut self, rec: &crate::replay::Sample) -> Result<HashMap<usize, u32>, TErr> {
        let L = self.L;
        let mut at: HashMap<usize, u32> = HashMap::new();
        let mut oid_of: HashMap<usize, usize> = HashMap::new();
        for o in &rec.objs {
            let key = if o.kind == 's' { self.tid_key.get(&o.tid).copied() } else { None };
            if o.kind == 's' && key.is_none() {
                return Err(TErr::Unsupported(format!("recorded type id {} not in the layout", o.tid)));
            }
            let a = self.ee.alloc((o.psize + o.tail.len() as u32).max(1), 16)?;
            self.ee.cpu.mem.write(a, &o.bytes)?;
            if !o.tail.is_empty() {
                self.ee.cpu.mem.write(a + o.psize, &o.tail)?;
                self.ee.w.tails.insert(self.ee.w.objs.len(), o.tail.clone());
            }
            if let Some(k) = key {
                self.ee.w.vptr_only = true;
                let tr = TRef::S { t: Some(k), name: String::new() };
                let r = self.ee.fill(&tr, a, 0, Some(k), 0, "");
                self.ee.w.vptr_only = false;
                r?;
            }
            let oid = self.ee.w.objs.len();
            self.ee.w.objs.push((oid, a, key, o.psize));
            if o.kind == 'v' && (o.tid == 'p' as i64 || o.tid == 'r' as i64) {
                self.ee.w.ptr_cells.insert(oid);   // one pointer (a T** argument): the native side converts it
            }
            at.insert(o.id, a);
            oid_of.insert(o.id, oid);
        }
        let ptr = |p: &crate::replay::Ptr, at: &HashMap<usize, u32>| -> u32 {
            match p.k.to_ascii_lowercase() {
                'o' => at.get(&(p.id as usize)).map_or(0, |a| a.wrapping_add(p.off)),
                'g' => L.globals.get(p.id as usize).map_or(0, |g| if g.a >= 0 { (g.a as u32).wrapping_add(p.off) } else { 0 }),
                'a' => p.off,
                _ => 0,
            }
        };
        for o in &rec.objs {
            let base = at[&o.id];
            for (off, p) in &o.rel {
                let v = ptr(p, &at);
                self.ee.wr(base + off, v as u128, 4)?;
                if p.k.is_ascii_uppercase() && v != 0 {
                    self.ee.w.p32.push(('O', oid_of[&o.id], *off, v));
                }
            }
        }
        for g in &rec.globals {
            let Some(G) = L.globals.get(g.gi) else { continue };
            if G.a < 0 {
                continue;   // no PS2 storage (a global the PS2 build has no symbol for)
            }
            let n = (L.size(&G.t) as usize).min(g.bytes.len());
            self.ee.cpu.mem.write(G.a as u32, &g.bytes[..n])?;
            for (off, p) in &g.rel {
                let v = ptr(p, &at);
                self.ee.wr(G.a as u32 + off, v as u128, 4)?;
                if p.k.is_ascii_uppercase() && v != 0 {
                    self.ee.w.p32.push(('G', g.gi, *off, v));
                }
            }
        }
        for o in &rec.objs {
            let oid = oid_of[&o.id];
            let init = self.ee.cpu.mem.read_vec(at[&o.id], o.psize as usize)?;
            self.ee.w.inits.insert(oid, init);
        }
        Ok(at)
    }

    fn rec_ptr(&self, p: &crate::replay::Ptr, at: &HashMap<usize, u32>) -> u32 {
        match p.k.to_ascii_lowercase() {
            'o' => at.get(&(p.id as usize)).map_or(0, |a| a.wrapping_add(p.off)),
            'g' => self.L.globals.get(p.id as usize).map_or(0, |g| if g.a >= 0 { (g.a as u32).wrapping_add(p.off) } else { 0 }),
            'a' => p.off,
            _ => 0,
        }
    }

    /// one argument slot from a recorded sample (the random path's ABI handling, recorded values)
    fn replay_arg(&mut self, s: &crate::ps2::Slot, tr: &TRef, k: usize, ra: &crate::replay::RArg, at: &HashMap<usize, u32>,
                  argvals: &mut BTreeMap<usize, AVal>, byref_top: &mut u32) -> Result<(), TErr> {
        use crate::replay::RArg;
        let L = self.L;
        match s.kind {
            SK::F => {
                let b = match ra {
                    RArg::F(b) => *b,
                    _ => return Err(TErr::Unsupported(format!("recorded arg {k}: not a float"))),
                };
                self.ee.slot_w(SK::F, s.loc, b as u128)?;
                argvals.insert(k, AVal::F(b));
            }
            SK::G128 | SK::Gval | SK::Fval | SK::Gref => {
                let n = L.size(tr) as usize;
                let buf: Vec<u8> = match ra {
                    RArg::V(id) => {
                        let a = *at.get(&(*id as usize)).ok_or_else(|| TErr::Unsupported(format!("recorded arg {k}: by-value object missing")))?;
                        self.ee.cpu.mem.read_vec(a, n)?
                    }
                    RArg::Q(b) => { let mut b = b.clone(); b.resize(n, 0); b }
                    RArg::F(b) => { let mut v = b.to_le_bytes().to_vec(); v.resize(n, 0); v }
                    RArg::I(v) => { let mut x = v.to_le_bytes().to_vec(); x.resize(n, 0); x }
                    _ => return Err(TErr::Unsupported(format!("recorded arg {k}: by-value aggregate without bytes"))),
                };
                if s.kind == SK::Gref {
                    let m = ((buf.len() as u32).max(1) + 15) & !15;
                    let p = if *byref_top + m <= STACK_TOP - 0x40 {
                        let p = *byref_top;
                        *byref_top += m;
                        p
                    } else {
                        self.ee.alloc((buf.len() as u32).max(1), 16)?
                    };
                    self.ee.cpu.mem.write(p, &buf)?;
                    self.ee.slot_w(SK::G, s.loc, p as u128)?;
                } else {
                    self.ee.slot_w(s.kind, s.loc, le(&buf))?;
                }
                argvals.insert(k, AVal::S(buf));
            }
            SK::Valist => return Err(TErr::Unsupported("va_list argument".into())),
            _ => {
                if tr.is_ptr() {
                    let p = match ra {
                        RArg::P(p) => self.rec_ptr(p, at),
                        RArg::I(v) => *v as u32,
                        _ => return Err(TErr::Unsupported(format!("recorded arg {k}: not a pointer"))),
                    };
                    self.ee.slot_w(SK::G, s.loc, p as u128)?;
                    argvals.insert(k, AVal::P(p));
                } else if let TRef::F { .. } = tr {
                    let v = match ra {
                        RArg::F(b) => *b as u64,
                        RArg::I(v) => *v,
                        _ => return Err(TErr::Unsupported(format!("recorded arg {k}: not a float"))),
                    };
                    self.ee.slot_w(SK::G, s.loc, v as u128)?;
                    argvals.insert(k, AVal::I(v));
                } else {
                    let raw = match ra {
                        RArg::I(v) => *v,
                        RArg::F(b) => *b as u64,
                        _ => return Err(TErr::Unsupported(format!("recorded arg {k}: not an integer"))),
                    };
                    let sz = match L.size(tr) {
                        0 => 4,
                        x => x,
                    };
                    let v: u128 = if sz >= 16 { raw as u128 } else { (raw as u128) & ((1u128 << (8 * sz)) - 1) };
                    let neg = !tr.unsigned() && !matches!(tr, TRef::B) && (v >> (8 * sz - 1)) & 1 != 0;
                    let sv: i128 = if neg { v as i128 - (1i128 << (8 * sz)) } else { v as i128 };
                    let reg: i128 = if sz == 4 && tr.unsigned() { (v as u32 as i32) as i128 } else { sv };
                    self.ee.slot_w(SK::G, s.loc, reg as u128)?;
                    argvals.insert(k, AVal::I(sv as u64));
                }
            }
        }
        Ok(())
    }

    pub fn ps2_trial(&mut self, addr: u32, f: &Func, abi: &Abi, seed: u64, known: &HashSet<usize>) -> Result<Trial, TErr> {
        self.ps2_trial_rec(addr, f, abi, seed, known, None)
    }

    pub fn ps2_trial_rec(&mut self, addr: u32, f: &Func, abi: &Abi, seed: u64, known: &HashSet<usize>, rec: Option<&crate::replay::Sample>) -> Result<Trial, TErr> {
        let L = self.L;
        self.ee.reset();
        let mut rng = PyRandom::new(seed);
        // World(ee, L, rng, tame=...) after random.Random(seed): the generator is handed over as is
        std::mem::swap(&mut rng, &mut PyRandom::new(seed));
        self.ee.new_world(rng, seed % 2 == 1);
        // random mode: char * inputs sometimes name one of the function's own string literals
        self.ee.lits = if rec.is_none() { crate::ps2::func_literals(addr) } else { Vec::new() };
        let rec_at = match rec {
            Some(r) => Some(self.replay_world(r)?),
            None => None,
        };
        let known_empty = HashSet::new();
        let known = if rec.is_some() { &known_empty } else { known };
        let mut ks: Vec<usize> = known.iter().copied().collect();
        ks.sort();
        for gi in ks {
            let g = &L.globals[gi];
            if seed % 4 != 0 {
                let is_array = match &g.t {
                    TRef::P(to) => matches!(**to, TRef::S { t: Some(_), .. }),
                    _ => false,
                } && g.n.to_lowercase().contains("array");
                if is_array && self.ee.w.rng.random() < 0.9 {
                    let TRef::P(to) = &g.t else { unreachable!() };
                    let TRef::S { t: Some(ti), .. } = **to else { unreachable!() };
                    let p = self.ee.new_array(ti, 1)?;
                    self.ee.wr(g.a as u32, p as u128, 4)?;
                } else {
                    self.ee.fill(&g.t, g.a as u32, 1, None, 0, "")?;
                }
            }
        }
        // g_aSingletons slots the code has read: an object of the class registered there (most trials)
        if let (Some((sa, _)), None) = (self.ee.cpu.slot_global, rec) {
            let slots: Vec<u32> = self.singleton_slots.iter().copied().collect();
            for slot in slots {
                let Some(&t) = self.singleton_types.get(&slot) else { continue };
                if self.ee.w.rng.random() < 0.9 {
                    let p = self.ee.new_struct(t, 1, false)?;
                    self.ee.wr(sa as u32 + 4 * slot, p as u128, 4)?;
                }
            }
        }
        let mut argvals: BTreeMap<usize, AVal> = BTreeMap::new();
        let mut sret_buf = None;
        if abi.ret == RetClass::Sret {
            let n = L.size(&f.ret);
            let b = self.ee.alloc(n.max(1), 16)?;
            sret_buf = Some(b);
            let oid = self.ee.w.objs.len();
            self.ee.w.sret_oid = Some(oid);
            self.ee.w.inits.insert(oid, vec![0; n as usize]);
            let key = match &f.ret {
                TRef::S { t, .. } => *t,
                _ => None,
            };
            self.ee.w.objs.push((oid, b, key, n));
            self.ee.wr_reg(4, b as u64);
        }
        let has_ctor = f.cls.as_ref().map_or(false, |c| self.default_ctor.contains_key(c));
        self.construct_this = rec.is_none() && matches!(f.kind.as_str(), "method" | "dtor" | "conv") && has_ctor && seed % 2 == 1;
        let k0 = if matches!(f.kind.as_str(), "method" | "ctor" | "dtor" | "conv") { 1 } else { 0 };
        let mut pi = 0usize;
        let mut byref_top: u32 = ENTRY_SP + 0x200;
        self.ee.wr_reg(29, ENTRY_SP as u64);
        self.ee.wr_reg(28, self.gp as i32 as i64 as u64);
        for s in &abi.slots {
            match s.name {
                SName::This => {
                    let cls_t = f.cls.as_deref().and_then(|c| L.by_key.get(c).copied());
                    let p = if let (Some(r), Some(at)) = (rec, rec_at.as_ref()) {
                        match r.args.get(&0) {
                            Some(crate::replay::RArg::P(p)) => self.rec_ptr(p, at),
                            _ => return Err(TErr::Unsupported("recorded sample without `this`".into())),
                        }
                    } else {
                        match cls_t {
                            Some(ti) => self.ee.new_struct(ti, 0, true)?,
                            None => self.ee.new_bytes(64, false)?,
                        }
                    };
                    if self.construct_this {
                        // the object may be a concrete subclass (new_struct): the base's ctor leaves its own
                        // vptrs; restore the subclass's (the native side builds the same subclass)
                        let obj = self.ee.w.objs.iter().find(|o| o.1 <= p && p < o.1 + o.3.max(1)).copied();
                        let mut vts: Vec<(u32, u128)> = Vec::new();
                        if let Some((_, oa, Some(k), _)) = obj {
                            let mut offs = Vec::new();
                            vt_offsets(L, k, 0, &mut offs, 0);
                            for o in offs {
                                if let Ok(v) = self.ee.cpu.mem.read_u(oa + o, 4) {
                                    vts.push((oa + o, v));
                                }
                            }
                        }
                        self.run_ctor(f.cls.as_deref().unwrap(), p);
                        for (a, v) in vts {
                            let _ = self.ee.wr(a, v, 4);
                        }
                    }
                    self.ee.slot_w(SK::G, s.loc, p as u128)?;
                    argvals.insert(0, AVal::P(p));
                    continue;
                }
                SName::InChrg => {
                    self.ee.slot_w(SK::G, s.loc, if f.kind == "dtor" { 0 } else { 1 })?;
                    continue;
                }
                SName::VttParm => {
                    self.ee.slot_w(SK::G, s.loc, 0)?;
                    continue;
                }
                SName::Param(ix) => {
                    let tr = &f.params[ix];
                    let k = pi + k0;
                    pi += 1;
                    // Each argument gets a few objects of its own: a large `this` (generated first) would
                    // otherwise use up the budget and null every pointer in the arguments.
                    if self.ee.w.budget < ARG_BUDGET {
                        self.ee.w.budget = ARG_BUDGET;
                    }
                    if let (Some(r), Some(at)) = (rec, rec_at.as_ref()) {
                        let ra = r.args.get(&k).cloned().unwrap_or(crate::replay::RArg::X);
                        self.replay_arg(s, tr, k, &ra, at, &mut argvals, &mut byref_top)?;
                        continue;
                    }
                    match s.kind {
                        SK::F => {
                            let x = self.ee.rand_float();
                            let b = (x as f32).to_bits();
                            self.ee.slot_w(SK::F, s.loc, b as u128)?;
                            argvals.insert(k, AVal::F(b));
                        }
                        SK::G128 | SK::Gval | SK::Fval | SK::Gref => {
                            let buf = if L.size(tr) != 0 { self.ee.random_bytes_of(tr)? } else { vec![] };
                            if s.kind == SK::Gref {
                                // the caller's copy lives in the caller's frame (above the entry sp, past the
                                // outgoing-argument area): the port passes its by-value parameter, a native stack
                                // address, so both sides then compare as "a local"
                                let n = ((buf.len() as u32).max(1) + 15) & !15;
                                let p = if byref_top + n <= STACK_TOP - 0x40 {
                                    let p = byref_top;
                                    byref_top += n;
                                    p
                                } else {
                                    self.ee.alloc((buf.len() as u32).max(1), 16)?
                                };
                                self.ee.cpu.mem.write(p, &buf)?;
                                self.ee.slot_w(SK::G, s.loc, p as u128)?;
                            } else {
                                self.ee.slot_w(s.kind, s.loc, le(&buf))?;
                            }
                            argvals.insert(k, AVal::S(buf));
                        }
                        SK::Valist => {
                            let p = self.ee.alloc(32, 16)?;
                            self.ee.cpu.mem.write(p, &[0u8; 32])?;
                            self.ee.slot_w(SK::G, s.loc, p as u128)?;
                            argvals.insert(k, AVal::I(0));
                        }
                        _ => {
                            if tr.is_ptr() {
                                let p = self.ee.pointee(tr.pointee(), 0, matches!(tr, TRef::R(_)))?;
                                self.ee.slot_w(SK::G, s.loc, p as u128)?;
                                argvals.insert(k, AVal::P(p));
                            } else if let TRef::F { .. } = tr {
                                let x = self.ee.rand_float();
                                let v = x.to_bits();
                                self.ee.slot_w(SK::G, s.loc, v as u128)?;
                                argvals.insert(k, AVal::I(v));
                            } else {
                                let sz = match L.size(tr) {
                                    0 => 4,
                                    x => x,
                                };
                                let v: u128 = match tr {
                                    TRef::E { .. } => self.ee.rand_enum_arg(tr) as u128,
                                    TRef::B => self.ee.w.rng.randint(0, 1) as u128,
                                    _ => self.ee.rand_int(sz, tr.unsigned()),
                                };
                                let neg = !tr.unsigned() && !matches!(tr, TRef::B) && (v >> (8 * sz - 1)) & 1 != 0;
                                let sv: i128 = if neg { v as i128 - (1i128 << (8 * sz)) } else { v as i128 };
                                // EE ABI: a 32-bit value (unsigned int too) lives sign-extended in its 64-bit
                                // register; 64-bit compares (sltu on a lw-loaded count) see the difference.
                                let reg: i128 = if sz == 4 && tr.unsigned() { (v as u32 as i32) as i128 } else { sv };
                                self.ee.slot_w(SK::G, s.loc, reg as u128)?;
                                argvals.insert(k, AVal::I(sv as u64));
                            }
                        }
                    }
                }
            }
        }
        let (d0, d1) = self.ee.data_range;
        let data_before = self.ee.cpu.mem.read_vec(d0, (d1 - d0) as usize).unwrap_or_default();
        crate::vu0::FPU_SPECIAL.store(false, std::sync::atomic::Ordering::Relaxed);
        // COP0 Count: +1000 per read from 0 at the call under test; the native side counts the same
        // (rt.cpp dpl_cop0_count, used by AP_COP0_COUNT in the test build)
        self.ee.cpu.count = 0;
        // replay (real inputs): no array-field bounds check. It catches garbage random indices, but real code
        // reaches a field through a pointer GCC derived from a neighbouring field (CLifeEnvironment::Step:
        // &m_moods[i] from this + 0xc0, m_HeadlightColour); the whole-object check stays.
        if self.args.replay.is_some() { self.ee.cpu.arr_fields.clear(); } else { self.ee.set_arr_fields(); }
        // newlib rand state (_impure_ptr->_rand_next, +0x58): 1 at every trial start, like the native ps2_rand
        if let Ok(r) = self.ee.cpu.mem.read_u(0x40df24, 4) {
            let _ = self.ee.cpu.mem.write_u(r as u32 + 0x58, 1, 8);
        }
        // ri::singleton<T>::get: GCC's first-use guard of the class static `node` is an unnamed word (no dpl.h
        // global, so neither the random world nor a recording sets it) that get() sets together with node, and
        // nothing else touches. The game's invariant, guard == (node != 0), holds in every world: without it the
        // PS2 side always saw guard 0 and rebuilt a singleton the world (or recording) had alive.
        // (guard, node) from the asm of the 7 get() functions (lw guard; bnez; jal create_node; sw node; sw 1, guard)
        for (g, nd) in [
            (0x461ae4u32, 0x453a30u32), (0x461b60, 0x453a34), (0x47a630, 0x453a38), (0x47a778, 0x453a40),
            (0x47a774, 0x453a3c), (0x47a77c, 0x453a44), (0x47a788, 0x453a48),
        ] {
            if let Ok(v) = self.ee.cpu.mem.read_u(nd, 4) {
                let _ = self.ee.cpu.mem.write_u(g, (v != 0) as u128, 4);
            }
        }
        // hamster cage table (cage_handler_data, 48 x cage_data of 0x18): FindCageSlot owns a pointer to the cage
        // whose [m_cage_ptr, + m_object_size * m_capacity) holds it. A random table puts random spans over objects
        // laid out with PS2 sizes on one side and PC sizes on the other, so the two sides pick different cages
        // (and free lists) for the same object: no real table does that. Random worlds get an empty table (no
        // object is caged; deletes take the heap path on both sides); recordings keep their real one.
        if self.args.replay.is_none() {
            let cage: Vec<(usize, u32, u32)> = self.ee.w.objs.iter()
                .filter(|(_, _, k, _)| matches!(k, Some(k) if L.types[*k].key == "cage_handler_data"))
                .map(|(oid, a, _, n)| (*oid, *a, *n))
                .collect();
            for (oid, a, n) in cage {
                for i in 0..48u32 {
                    let o = i * 0x18;
                    if o + 4 > n { break; }
                    let _ = self.ee.cpu.mem.write_u(a + o, 0, 4);
                    if let Some(init) = self.ee.w.inits.get_mut(&oid) {
                        if (o as usize) + 4 <= init.len() { init[o as usize..o as usize + 4].fill(0); }
                    }
                }
            }
        }
        self.ee.run(addr, None)?;
        let fpu_special = crate::vu0::FPU_SPECIAL.load(std::sync::atomic::Ordering::Relaxed);
        let mut fin = HashMap::new();
        for (oid, a, _, n) in &self.ee.w.objs {
            fin.insert(*oid, self.ee.cpu.mem.read_vec(*a, *n as usize)?);
        }
        let mut globals = Vec::new();
        for gi in self.ee.cpu.touched_order.clone() {
            let g = &L.globals[gi];
            let n = L.size(&g.t) as usize;
            let o = (g.a - d0 as i64) as usize;
            let before = sl(&data_before, o, o + n).to_vec();
            let after = self.ee.cpu.mem.read_vec(g.a as u32, n)?;
            globals.push((gi, before, after));
        }
        let ret = self.read_ret(abi, f, sret_buf)?;
        Ok(Trial {
            n: 0,
            objs: self.ee.w.objs.clone(),
            inits: self.ee.w.inits.clone(),
            sret_oid: self.ee.w.sret_oid,
            fin,
            globals,
            ret,
            args: argvals,
            calls: self.ee.calls.clone(),
            results: self.ee.results.clone(),
            allocs: self.ee.w.allocs.clone(),
            unknown: self.ee.cpu.unknown_writes.clone(),
            fpu_special,
            ptr_cells: self.ee.w.ptr_cells.clone(),
            tails: self.ee.w.tails.clone(),
            p32: self.ee.w.p32.clone(),
        })
    }

    /// Make *p a real object: its PS2 default constructor, everything real (no mocks).
    fn run_ctor(&mut self, cls: &str, p: u32) {
        let a = self.default_ctor[cls];
        let regs: Vec<u64> = (4..12).map(|i| self.ee.r(i)).collect();
        self.ee.wr_reg(4, p as u64);
        self.ee.wr_reg(5, 1);
        self.ee.setup_mode = true;
        let _ = self.ee.run(a, None);
        self.ee.setup_mode = false;
        for (j, v) in regs.into_iter().enumerate() {
            self.ee.wr_reg(4 + j, v);
        }
        self.ee.calls.clear();
        self.ee.results.clear();
        let allocs = std::mem::take(&mut self.ee.w.allocs);
        for (pa, n) in allocs {
            let oid = self.ee.w.objs.len();
            self.ee.w.objs.push((oid, pa, None, n.max(1)));
        }
        let objs = self.ee.w.objs.clone();
        for (oid, oa, _, n) in objs {
            if let Ok(b) = self.ee.cpu.mem.read_vec(oa, n as usize) {
                self.ee.w.inits.insert(oid, b);
            }
        }
    }

    fn read_ret(&self, abi: &Abi, f: &Func, sret_buf: Option<u32>) -> Result<Ret, TErr> {
        let ee = &self.ee;
        let tr = &f.ret;
        if matches!(abi.ret, RetClass::V0 | RetClass::V0s) {
            if let Some(m) = ee.cpu.prov_ptr_oob(2) {
                return Err(TErr::Crash(m));
            }
        }
        Ok(match abi.ret {
            RetClass::Void => Ret::V,
            RetClass::F0 => Ret::F(ee.cpu.f[0]),
            RetClass::V0 => {
                if tr.is_ptr() {
                    let p32 = ee.r(2) as u32;
                    if p32 != 0 && p32 < 0x10_0000 && !matches!(tr.pointee(), TRef::V) {
                        return Err(TErr::Crash(format!(
                            "out-of-bounds index: null-based pointer 0x{p32:x} returned (garbage input; PS2-only layout)"
                        )));
                    }
                    // past main RAM (32 MB) and not the scratchpad: a "pointer" read from non-pointer bytes
                    let past_ram = p32 >= crate::mem::RAM_SIZE as u32 && !(crate::mem::SPR..crate::mem::SPR + 0x4000).contains(&p32);
                    if ee.wild(ee.r(2)) || (past_ram && !matches!(tr.pointee(), TRef::V)) {
                        return Err(TErr::Crash(format!(
                            "out-of-bounds pointer 0x{:x} returned: outside every object of the test world (garbage \
                             index/pointer in the random input)",
                            ee.r(2) & 0xFFFF_FFFF
                        )));
                    }
                    Ret::P(ee.r(2) as u32)
                } else {
                    let sz = match self.L.size(tr) {
                        0 => 4,
                        x => x,
                    };
                    let m = if sz >= 8 { u64::MAX } else { (1u64 << (8 * sz)) - 1 };
                    Ret::I(ee.r(2) & m, sz)
                }
            }
            RetClass::V0q => Ret::B(ee.cpu.rq(2).to_le_bytes().to_vec()),
            RetClass::V0s => {
                let sz = self.L.size(tr) as usize;
                Ret::B(ee.r(2).to_le_bytes()[..sz.min(8)].to_vec())
            }
            RetClass::F0s => Ret::B(ee.cpu.f[0].to_le_bytes().to_vec()),
            RetClass::Sret => Ret::B(ee.cpu.mem.read_vec(sret_buf.unwrap(), self.L.size(tr) as usize)?),
        })
    }

    // ---- world file for the native side -------------------------------------------------------------
    /// (class, this) of a constructor (`ctor`) or destructor call recorded natively.
    fn structor(&self, c: &(u32, Vec<(char, u64)>), kind: &str) -> Option<(usize, u64)> {
        let f = self.L.funcs.get(&c.0)?;
        if f.kind != kind {
            return None;
        }
        let t = *self.L.by_key.get(f.cls.as_deref()?)?;
        let this = c.1.first().filter(|a| a.0 == 'p')?.1 & 0xFFFF_FFFF;
        Some((t, this))
    }
    /// Is there a sub-object of type `sub` at byte `off` of type `outer` (bases, fields, arrays; any depth)?
    fn contains_at(&self, outer: usize, off: u64, sub: usize, depth: u32) -> bool {
        if depth > 8 {
            return false;
        }
        for f in &self.L.types[outer].fields {
            let (mut tr, mut fo) = (&f.t, f.o as u64);
            if off < fo {
                continue;
            }
            let mut rel = off - fo;
            if let TRef::A { of, .. } = tr {
                let es = self.L.size(of) as u64;
                if es == 0 {
                    continue;
                }
                fo += rel / es * es;
                rel = off - fo;
                tr = of;
            }
            if let TRef::S { t: Some(ft), .. } = tr {
                if rel >= self.L.types[*ft].size as u64 {
                    continue;
                }
                if (*ft == sub && rel == 0) || self.contains_at(*ft, rel, sub, depth + 1) {
                    return true;
                }
            }
        }
        false
    }
    /// Native call i is the constructor of a sub-object of the object the next constructor call (past other
    /// such calls) builds, or the destructor of a sub-object of the one the previous destructor call ended.
    /// Also a constructor (destructor) of a sub-object of `own`, the object the constructor (destructor) under
    /// test builds (ends).
    fn nested_structor(&self, calls: &[(u32, Vec<(char, u64)>)], i: usize, own: Option<&(String, (usize, u64))>) -> bool {
        let inside = |outer: (usize, u64), inner: (usize, u64)| {
            inner.1 >= outer.1 && self.contains_at(outer.0, inner.1 - outer.1, inner.0, 0)
        };
        if let Some((kind, o)) = own {
            if let Some(me) = self.structor(&calls[i], kind) {
                if inside(*o, me) {
                    return true;
                }
            }
        }
        if let Some(me) = self.structor(&calls[i], "ctor") {
            for c in &calls[i + 1..] {
                let Some(o) = self.structor(c, "ctor") else { return false };
                if inside(o, me) {
                    return true;
                }
            }
        }
        if let Some(me) = self.structor(&calls[i], "dtor") {
            for c in calls[..i].iter().rev() {
                let Some(o) = self.structor(c, "dtor") else { return false };
                if inside(o, me) {
                    return true;
                }
            }
        }
        false
    }

    /// The address standing for every function with the same code as `a` (layout canon).
    fn canon_of(&self, a: u32) -> u32 {
        self.L.funcs.get(&a).map_or(a, |f| f.canon)
    }
    /// Every function whose code is the same as canon address `c`'s.
    fn same_code(&self, c: u32) -> Vec<u32> {
        let mut v: Vec<u32> = self.L.funcs.iter().filter(|(_, f)| f.canon == c).map(|(a, _)| *a).collect();
        v.sort();
        v
    }

    fn world_lines(&self, addr: u32, t: &Trial, out: &mut String) {
        use std::fmt::Write;
        let L = self.L;
        let _ = writeln!(out, "TRIAL {}", t.n);
        for (oid, a, key, size) in &t.objs {
            let tid = if t.ptr_cells.contains(oid) { -4 } else { key.map_or(-1, |k| L.types[k].id) };
            let _ = writeln!(out, "OBJ {oid} {a:x} {tid} {size} {}", hex(t.inits.get(oid).map_or(&[][..], |v| v)));
            if let Some(tl) = t.tails.get(oid) {
                let _ = writeln!(out, "TAIL {oid} {}", hex(tl));
            }
        }
        let mut gs: Vec<&(usize, Vec<u8>, Vec<u8>)> = t.globals.iter().collect();
        gs.sort_by_key(|g| g.0);
        for (gi, before, _) in gs {
            let _ = writeln!(out, "GLB {gi} {}", hex(before));
        }
        for (kind, owner, off, target) in &t.p32 {
            let _ = writeln!(out, "P32 {kind} {owner} {off:x} {target:x}");
        }
        {
            // PS2 vtable -> class (+ its dpl.h name). Replay (VT): polymorphic objects held in raw storage
            // (fixed_node_allocator arrays) that no native constructor ran for get the native vtable of that
            // class (rt.cpp marshal_in). Both modes (VT / VTN = reverse only): a native vtable pointer the port
            // writes into raw bytes (placement new into a byte buffer) is output as the class's PS2 vtable.
            let tag = if self.args.replay.is_some() { "VT" } else { "VTN" };
            let mut seen = HashSet::new();
            for T in &L.types {
                if let Some(v) = T.vt_get("") {
                    if v != 0 && T.id >= 0 && seen.insert(v) {
                        let _ = writeln!(out, "{tag} {v:x} {} {}", T.id, if T.c.is_empty() { "-" } else { T.c.as_str() });
                    }
                }
            }
        }
        for (k, v) in &t.args {
            match v {
                AVal::S(b) => {
                    let _ = writeln!(out, "ARG {k} s 0 {}", hex(b));
                }
                AVal::P(p) => {
                    let _ = writeln!(out, "ARG {k} p {p:x}");
                }
                AVal::F(b) => {
                    let _ = writeln!(out, "ARG {k} f {b:x}");
                }
                AVal::I(v) => {
                    let _ = writeln!(out, "ARG {k} i {v:x}");
                }
            }
        }
        for (a, sz) in &t.allocs {
            let _ = writeln!(out, "ALLOC {a:x} {sz}");
        }
        // A callee with the same code as others (const / non-const overloads): its result goes to the group.
        let mut aliased = HashSet::new();
        for r in &t.results {
            let c = self.canon_of(r.addr);
            if aliased.insert(c) {
                for m in self.same_code(c) {
                    if m != c {
                        let _ = writeln!(out, "ALIAS {m:x} {c:x}");
                    }
                }
            }
        }
        for r in &t.results {
            let kind = if r.kind == 'x' { 'i' } else { r.kind };
            let _ = write!(out, "RES {:x} {kind} {:x}", self.canon_of(r.addr), r.v);
            if let Some(b) = &r.bytes {
                if !b.is_empty() {
                    let _ = write!(out, " {}", hex(b));
                }
            }
            out.push('\n');
        }
        let _ = writeln!(out, "CALL {addr:x}");
    }

    // ---- compare one trial ------------------------------------------------------------------------
    fn walk(&self, tr: &TRef, a: &[u8], b: &[u8], path: &str, out: &mut Vec<(String, String, String)>) {
        let L = self.L;
        if out.len() > 20 {
            return;
        }
        match tr {
            TRef::I { .. } | TRef::E { .. } | TRef::P(_) | TRef::R(_) => {
                let n = if let TRef::I { s, .. } = tr { *s as usize } else { 4 };
                let (x, y) = (sl(a, 0, n), sl(b, 0, n));
                if x != y && !(matches!(tr, TRef::P(_)) && self.statics.same_literal(le(sl(a, 0, 4)) as u64, le(sl(b, 0, 4)) as u64)) {
                    out.push((path.to_string(), fmt_int(tr, x), fmt_int(tr, y)));
                }
            }
            TRef::B => {
                let (x, y) = (a.first().copied().unwrap_or(0), b.first().copied().unwrap_or(0));
                if (x != 0) != (y != 0) {
                    out.push((path.to_string(), x.to_string(), y.to_string()));
                }
            }
            TRef::F { s } => {
                let (x, y) = if *s == 4 {
                    (b2f(le(sl(a, 0, 4)) as u32), b2f(le(sl(b, 0, 4)) as u32))
                } else {
                    (f64::from_bits(le(sl(a, 0, 8)) as u64), f64::from_bits(le(sl(b, 0, 8)) as u64))
                };
                if !feq(x, y) {
                    out.push((path.to_string(), pyfmt::repr(x), pyfmt::repr(y)));
                }
            }
            TRef::Q => {
                for i in 0..4 {
                    let (xa, xb) = (sl(a, 4 * i, 4 * i + 4), sl(b, 4 * i, 4 * i + 4));
                    let (x, y) = (b2f(le(xa) as u32), b2f(le(xb) as u32));
                    if !feq(x, y) && xa != xb {
                        out.push((format!("{path}[lane {i}]"), pyfmt::repr(x), pyfmt::repr(y)));
                    }
                }
            }
            TRef::A { n, of } => {
                let es = L.size(of) as usize;
                for i in 0..*n as usize {
                    self.walk(of, sl(a, i * es, (i + 1) * es), sl(b, i * es, (i + 1) * es), &format!("{path}[{i}]"), out);
                }
            }
            TRef::O { s } => {
                let (x, y) = (sl(a, 0, *s as usize), sl(b, 0, *s as usize));
                if x != y {
                    out.push((path.to_string(), hex(x), hex(y)));
                }
            }
            TRef::S { t: Some(ti), .. } if L.types[*ti].raw_cell() => {
                // raw aligned storage (rt.cpp raw_cell): the whole cell, not just its one declared byte
                let s = L.types[*ti].size as usize;
                let (x, y) = (sl(a, 0, s), sl(b, 0, s));
                if x != y {
                    out.push((format!("{path}<bytes>"), hex(x), hex(y)));
                }
            }
            TRef::S { t: Some(ti), .. } => {
                let T = &L.types[*ti];
                for f in &T.fields {
                    if f.skip {
                        continue;
                    }
                    let o = f.o as usize;
                    if let Some((off, width)) = f.bf {
                        let nb = ((off + width + 7) / 8) as usize;
                        let m: u128 = if width >= 128 { u128::MAX } else { (1u128 << width) - 1 };
                        let va = (le(sl(a, o, o + nb)) >> off) & m;
                        let vb = (le(sl(b, o, o + nb)) >> off) & m;
                        if va != vb {
                            out.push((format!("{path}.{}", f.n), va.to_string(), vb.to_string()));
                        }
                        continue;
                    }
                    let n = L.size(&f.t) as usize;
                    let sub = if f.base { path.to_string() } else { format!("{path}.{}", f.n) };
                    self.walk(&f.t, sl(a, o, o + n), sl(b, o, o + n), &sub, out);
                    if T.union {
                        break;
                    }
                }
            }
            _ => {}
        }
    }

    fn call_name(&self, c: Option<u32>) -> String {
        match c {
            None => "(no call)".into(),
            Some(a) => format!("{} (0x{a:x})", self.allfuncs.get(&a).map_or("?", |r| r.name.as_str())),
        }
    }

    fn compare(&self, f: &Func, t: &Trial, nat: &NatTrial) -> Vec<(String, String, String)> {
        let L = self.L;
        let mut diffs = Vec::new();
        if nat.status != "ok" {
            return vec![("(port)".into(), "returns normally".into(), nat.status.clone())];
        }
        let nret = |i: usize| -> u64 { nat.ret.get(i).and_then(|s| u64::from_str_radix(s, 16).ok()).unwrap_or(0) };
        match &t.ret {
            Ret::F(b) => {
                let (x, y) = (b2f(*b), b2f(nret(1) as u32));
                if !feq(x, y) {
                    diffs.push(("return".into(), pyfmt::repr(x), pyfmt::repr(y)));
                }
            }
            Ret::I(v, n) => {
                let m: u64 = if *n >= 8 { u64::MAX } else { (1u64 << (8 * n)) - 1 };
                let got = nret(1) & m;
                // a bool result: the PS2 can return any byte (`lbu` of a flag stored in an int tweak value:
                // CVehicleSpecification getters), a C++ bool only 0/1; callers test it for non-zero
                let same = if matches!(f.ret, TRef::B) { (v & m != 0) == (got != 0) } else { v & m == got };
                if !same {
                    let nb = *n as usize;
                    diffs.push((
                        "return".into(),
                        fmt_int(&f.ret, &(v & m).to_le_bytes()[..nb.min(8)]),
                        fmt_int(&f.ret, &got.to_le_bytes()[..nb.min(8)]),
                    ));
                }
            }
            Ret::P(v) => {
                let got = nret(1) & 0xFFFF_FFFF;
                // a returned string literal compares by text, like pointer fields and call arguments (the same
                // literal text, e.g. "", sits at several PS2 addresses and the port's maps to the first one)
                if *v as u64 != got && !self.statics.same_literal(*v as u64, got) {
                    diffs.push(("return".into(), format!("0x{v:x}"), format!("0x{got:x}")));
                }
            }
            Ret::B(r) => {
                let mut nb = nat.ret.get(2).and_then(|h| unhex(h)).unwrap_or_default();
                if nb.len() < r.len() {
                    nb.resize(r.len(), 0);
                }
                self.walk(&f.ret, r, &nb, "return", &mut diffs);
            }
            Ret::V => {}
        }
        for (oid, a, key, size) in &t.objs {
            let Some(got) = nat.obj.get(oid) else { continue };
            if Some(*oid) == t.sret_oid {
                continue;
            }
            let mut tr = match key {
                Some(k) => TRef::S { t: Some(*k), name: String::new() },
                None => TRef::O { s: *size },
            };
            let es = key.map_or(0, |k| L.types[k].size);
            if es != 0 && *size > es && size % es == 0 {
                tr = TRef::A { n: size / es, of: Box::new(tr) };
            }
            let kn = key.map_or("bytes", |k| L.types[k].key.as_str());
            self.walk(&tr, &t.fin[oid], got, &format!("obj{oid}@0x{a:x}<{kn}>"), &mut diffs);
        }
        for (gi, _, after) in &t.globals {
            if let Some(got) = nat.glb.get(gi) {
                self.walk(&L.globals[*gi].t, after, got, &L.globals[*gi].n, &mut diffs);
            }
        }
        let (ps2, natc_all) = (&t.calls, &nat.calls);
        // A mocked constructor (destructor) runs its own sub-objects' constructors before (destructors after)
        // its body records the call: on the PS2 they are inside the callee. Drop those, when they get in the way.
        // The function under test, when it is a constructor / destructor: its own sub-objects are built
        // (ended) by C++ around the port's body, while the PS2 code may have inlined those calls.
        let own: Option<(String, (usize, u64))> = match (f.kind.as_str(), f.cls.as_deref().and_then(|c| self.L.by_key.get(c)), t.args.get(&0)) {
            ("ctor" | "dtor", Some(&ti), Some(AVal::P(p))) => Some((f.kind.clone(), (ti, *p as u64))),
            _ => None,
        };
        // The constructor (destructor) under test: the calls building (ending) its own bases and members are
        // fixed by the language on the port side, and the PS2 code inlines some of them and orders the rest its
        // own way (members ended before the body's last statements). Leave them out of the comparison on both
        // sides; the object's fields still compare.
        let own_sub = |a: u32, this: Option<u64>| -> bool {
            let Some((kind, o)) = own.as_ref() else { return false };
            let Some(f) = self.L.funcs.get(&a) else { return false };
            if f.kind != *kind {
                return false;
            }
            let (Some(t), Some(this)) = (f.cls.as_deref().and_then(|c| self.L.by_key.get(c).copied()), this) else { return false };
            this >= o.1 && (this, t) != (o.1, o.0) && self.contains_at(o.0, this - o.1, t, 0)
        };
        let ps2_kept: Vec<(u32, Option<Vec<Arg>>)> = ps2
            .iter()
            .filter(|c| {
                let this = c.1.as_ref().and_then(|a| match a.first() { Some(Arg::P(p)) => Some(*p as u64), _ => None });
                !own_sub(c.0, this)
            })
            .cloned()
            .collect();
        let ps2 = &ps2_kept;
        let natc_own: Vec<(u32, Vec<(char, u64)>)> = natc_all
            .iter()
            .filter(|c| {
                let this = c.1.first().filter(|a| a.0 == 'p').map(|a| a.1 & 0xFFFF_FFFF);
                !own_sub(c.0, this)
            })
            .cloned()
            .collect();
        let natc_all = &natc_own;
        let mut natc: Vec<&(u32, Vec<(char, u64)>)> = Vec::new();
        {
            let mut k = 0usize;
            for (i, c) in natc_all.iter().enumerate() {
                let want = ps2.get(k);
                if want.map_or(false, |w| self.canon_of(w.0) == self.canon_of(c.0)) {
                    natc.push(c);
                    k += 1;
                } else if self.nested_structor(natc_all, i, own.as_ref()) {
                    continue;
                } else {
                    natc.push(c);
                    k += 1;
                }
            }
        }
        for i in 0..ps2.len().max(natc.len()) {
            let a = ps2.get(i);
            let b = natc.get(i).copied();
            if a.is_none() || b.is_none() || self.canon_of(a.unwrap().0) != self.canon_of(b.unwrap().0) {
                diffs.push((format!("call #{}", i + 1), self.call_name(a.map(|x| x.0)), self.call_name(b.map(|x| x.0))));
                break;
            }
            let (a, b) = (a.unwrap(), b.unwrap());
            let Some(aargs) = &a.1 else { continue };
            for (j, (x, y)) in aargs.iter().zip(b.1.iter()).enumerate() {
                if matches!(x, Arg::X) || y.0 == 'x' {
                    continue;
                }
                let label = || format!("call #{} {} arg {j}", i + 1, self.call_name(Some(a.0)));
                match x {
                    Arg::F(xb) if y.0 == 'f' => {
                        let (fx, fy) = (b2f(*xb), b2f(y.1 as u32));
                        if !feq(fx, fy) {
                            diffs.push((label(), pyfmt::repr(fx), pyfmt::repr(fy)));
                        }
                    }
                    Arg::I(v, sz) => {
                        let m: u64 = if *sz >= 8 { u64::MAX } else { (1u64 << (8 * sz)) - 1 };
                        // a pointer squeezed into an int ((int)&local, rt.cpp int_arg): "a local" on both sides
                        let stack = *sz == 4 && (y.1 & m) as u32 == NATIVE_STACK && self.statics.same_literal(*v & m, NATIVE_STACK as u64);
                        if v & m != y.1 & m && !stack {
                            diffs.push((label(), (v & m).to_string(), (y.1 & m).to_string()));
                        }
                    }
                    _ => {
                        let xv = match x {
                            Arg::P(p) => *p as u64,
                            Arg::F(b) => *b as u64,
                            _ => 0,
                        };
                        if (xv & 0xFFFF_FFFF) != (y.1 & 0xFFFF_FFFF) && !self.statics.same_literal(xv, y.1) {
                            diffs.push((label(), self.statics.describe(xv as u32), self.statics.describe(y.1 as u32)));
                        }
                    }
                }
            }
        }
        diffs
    }

    // ---- main ------------------------------------------------------------------------------------------
    pub fn run(&mut self) -> i32 {
        enum St {
            Fail(Vec<(usize, Vec<(String, String, String)>)>),
            Untested(String),
            Ps2Only(String),
            Stub(String),
            Same(String),
            Pass(String),
        }
        let mut results: BTreeMap<u32, St> = BTreeMap::new();
        let mut per_func: Vec<(u32, &'static Func, Vec<Trial>, Counter)> = Vec::new();
        let mut world = String::new();
        let mut n = 0usize;
        let targets = self.targets.clone();
        for (addr, f) in &targets {
            let addr = *addr;
            if let Some(why) = self.ps2_only.get(&addr) {
                results.insert(addr, St::Ps2Only(why.clone()));
                continue;
            }
            if self.stubbed.contains(&addr) {
                let m = if self.mocked.contains(&addr) { "" } else { " (no mock)" };
                results.insert(addr, St::Stub(format!("AUTOPORT_FAIL stub{m}")));
                continue;
            }
            if f.canon != addr {
                results.insert(addr, St::Same(format!("same code path as 0x{:x}", f.canon)));
                continue;
            }
            let abi = Abi::new(self.L, f);
            if !abi.ok {
                results.insert(addr, St::Untested(abi.why.clone()));
                continue;
            }
            self.ee.cast_prefer = self.cast_hints.get(&addr).cloned().unwrap_or_default();
            if std::env::var("DPL_HINTS_DEBUG").is_ok() {
                let names: Vec<String> = self.ee.cast_prefer.iter().map(|&t| format!("{}#{}", self.L.types[t].key, t)).collect();
                eprintln!("cast hints 0x{addr:x}: {names:?}");
            }
            let mut known: HashSet<usize> = HashSet::new();
            self.singleton_slots.clear();
            let mut ts = Vec::new();
            let mut skipped = Counter::default();
            let samples = match &self.args.replay {
                Some(dir) => crate::replay::load(dir, addr),
                None => Vec::new(),
            };
            let ntrials = if self.args.replay.is_some() { samples.len() } else { self.args.trials };
            // replay: the globals the samples carried (the rest of `known` were missing from the recording)
            let mut rec_globals: BTreeSet<usize> = BTreeSet::new();
            if self.args.replay.is_some() && samples.is_empty() {
                skipped.add("no recorded samples".into());
            }
            for i in 0..ntrials {
                let seed = (self.args.seed.wrapping_mul(1000003).wrapping_add(addr as u64 * 31).wrapping_add(i as u64)) & 0xFFFF_FFFF;
                let rec = samples.get(i);
                match self.ps2_trial_rec(addr, f, &abi, seed, &known, rec) {
                    Err(TErr::Unsupported(e)) => {
                        skipped.add(format!("unsupported: {e}"));
                        if i == 0 && rec.is_none() {
                            break;
                        }
                    }
                    Err(TErr::Crash(e)) => {
                        skipped.add(format!("PS2 crashed: {e}"));
                        known.extend(self.ee.cpu.touched.iter().copied());
                        self.singleton_slots.extend(self.ee.cpu.slot_reads.iter().copied());
                        if let Some(r) = rec {
                            rec_globals.extend(r.globals.iter().map(|g| g.gi));
                        }
                    }
                    Ok(mut t) => {
                        known.extend(t.globals.iter().map(|g| g.0));
                        if let Some(r) = rec {
                            rec_globals.extend(r.globals.iter().map(|g| g.gi));
                        }
                        self.singleton_slots.extend(self.ee.cpu.slot_reads.iter().copied());
                        t.n = n;
                        self.world_lines(addr, &t, &mut world);
                        ts.push(t);
                        n += 1;
                    }
                }
            }
            if self.args.replay.is_some() {
                let missing: Vec<usize> = known.iter().copied().filter(|g| !rec_globals.contains(g)).collect();
                if !missing.is_empty() && !samples.is_empty() {
                    skipped.add(format!("recording lacks {} global(s) the PS2 code touched (re-record with --plan)", missing.len()));
                }
            }
            if let Some(plan) = &self.args.plan {
                // random trials: the globals they touched; replay: the samples' globals plus the missing ones
                let mut g: Vec<usize> = known.iter().copied().chain(rec_globals.iter().copied()).collect::<BTreeSet<_>>().into_iter().collect();
                g.sort();
                let line = format!("{addr:x} {}\n", g.iter().map(|x| x.to_string()).collect::<Vec<_>>().join(" "));
                use std::io::Write;
                if let Ok(mut fh) = std::fs::OpenOptions::new().create(true).append(true).open(plan) {
                    let _ = fh.write_all(line.as_bytes());
                }
            }
            if ts.is_empty() {
                let mc = skipped.most_common();
                let s: Vec<String> = mc.iter().take(if self.args.verbose { usize::MAX } else { 2 }).map(|(k, v)| format!("{k} (x{v})")).collect();
                results.insert(addr, St::Untested(if s.is_empty() { "no trials".into() } else { s.join("; ") }));
            }
            per_func.push((addr, f, ts, skipped));
        }
        let mut nat: HashMap<usize, NatTrial> = HashMap::new();
        if n > 0 {
            let mut nb = Native::new(self.L, &self.file, self.targets.clone(), self.ported.clone(), self.mocked.clone());
            nb.file_funcs = self.file_funcs.clone();
            let exe = match nb.build() {
                Ok(e) => e,
                Err(e) => {
                    eprintln!("{e}");
                    cleanup();
                    std::process::exit(1);
                }
            };
            // Trials are independent blocks ("TRIAL n" ...): split them over several native processes run
            // at once (DPL_NATIVE_JOBS, default: CPU count up to 8). Each process forks per trial, so a crash
            // or a hang costs only its own trial; a shard that dies or times out loses only its share.
            let jobs: usize = std::env::var("DPL_NATIVE_JOBS").ok().and_then(|v| v.parse().ok()).unwrap_or_else(|| {
                std::thread::available_parallelism().map(|n| n.get()).unwrap_or(1).min(8)
            }).max(1);
            let mut shards: Vec<String> = vec![String::new(); jobs.min(n).max(1)];
            let mut k = 0usize;
            for (i, block) in world.split_inclusive('\n').fold(Vec::<String>::new(), |mut v, line| {
                if line.starts_with("TRIAL ") || v.is_empty() {
                    v.push(String::new());
                }
                v.last_mut().unwrap().push_str(line);
                v
            }).into_iter().enumerate() {
                let _ = i;
                let m = shards.len();
                shards[k % m].push_str(&block);
                k += 1;
            }
            let outs: Vec<String> = std::thread::scope(|sc| {
                let hs: Vec<_> = shards.iter().enumerate().map(|(i, w)| {
                    let exe = exe.clone();
                    sc.spawn(move || {
                        let wf = format!("{}/world{i}.txt", RUN.as_str());
                        std::fs::write(&wf, w).expect("world.txt");
                        native::run_native(&exe, &wf, ELF.as_str())
                    })
                }).collect();
                hs.into_iter().map(|h| h.join().unwrap_or_default()).collect()
            });
            for out in &outs {
                nat.extend(native::parse(out));
            }
        }
        let missing = NatTrial { status: "missing output".into(), ..Default::default() };
        for (addr, f, ts, skipped) in &per_func {
            if ts.is_empty() {
                continue;
            }
            let mut fails = Vec::new();
            let mut unsup: Vec<String> = Vec::new();
            let mut fpu_skips = 0usize;
            let mut wild: Vec<usize> = Vec::new();
            for t in ts {
                let r = nat.get(&t.n).unwrap_or(&missing);
                if r.status.starts_with("unsupported") {
                    unsup.push(r.status.clone());
                    continue;
                }
                if r.status == "crash wild" {
                    wild.push(t.n);         // decided below: skipped while a minority
                    continue;
                }
                let d = self.compare(f, t, r);
                if !d.is_empty() {
                    if t.fpu_special {
                        fpu_skips += 1;     // PS2 FPU semantics (no Inf/NaN/denormals): not emulated, AGENTS.md
                        if self.args.verbose {
                            for (path, a, b) in d.iter().take(6) {
                                eprintln!("  fpu-special skip 0x{addr:x} trial {}: {path}: PS2 {a}  port {b}", t.n);
                            }
                        }
                        continue;
                    }
                    fails.push((t.n, d));
                }
            }
            // the port faulted on an unmapped address (garbage input followed into memory nothing native owns,
            // rt.cpp wild_fault) where the PS2 read some other test object: skipped like a PS2 out-of-bounds
            // crash while under a quarter of the tested trials; above that it is reported (a port bug)
            let tested = ts.len() - unsup.len();
            if !wild.is_empty() && wild.len() * 4 > tested.max(1) {
                for &n in &wild {
                    fails.push((n, vec![("(port)".into(), "returns normally".into(), "crash wild (unmapped address)".into())]));
                }
                fails.sort_by_key(|x| x.0);
            }
            let wild_skips = if fails.is_empty() { wild.len() } else { 0 };
            if !fails.is_empty() {
                results.insert(*addr, St::Fail(fails));
            } else if !unsup.is_empty() && unsup.len() == ts.len() {
                results.insert(*addr, St::Untested(unsup[0].clone()));
            } else if unsup.len() + fpu_skips == ts.len() {
                results.insert(*addr, St::Untested("every trial met a PS2 FPU special value (x/0, overflow, Inf/NaN, denormal)".into()));
            } else {
                let mut note = format!("{} trials", ts.len() - unsup.len() - fpu_skips - wild_skips);
                if wild_skips > 0 {
                    note += &format!(", {wild_skips} skipped (port faulted on an unmapped address: garbage input)");
                }
                if !skipped.is_empty() {
                    note += &format!(", {} skipped ({})", skipped.total(), skipped.most_common()[0].0);
                }
                if fpu_skips > 0 {
                    note += &format!(", {fpu_skips} skipped (PS2 FPU: x/0, overflow, Inf/NaN or denormal value)");
                }
                let unknown: HashSet<u32> = ts.iter().flat_map(|t| t.unknown.iter().copied()).collect();
                if !unknown.is_empty() {
                    note += &format!(
                        "; PS2 wrote {} unmapped data address(es) (static members?), not compared",
                        unknown.len()
                    );
                }
                results.insert(*addr, St::Pass(note));
            }
        }
        // report
        let names: HashMap<u32, &str> = self.targets.iter().map(|(a, f)| (*a, f.name.as_str())).collect();
        let trials: HashMap<usize, &Trial> = per_func.iter().flat_map(|p| p.2.iter().map(|t| (t.n, t))).collect();
        let (mut bad, mut stubs) = (0, 0);
        for (addr, st) in &results {
            let nm = names[addr];
            match st {
                St::Fail(info) => {
                    bad += 1;
                    let (tn, d) = &info[0];
                    println!("FAIL     0x{addr:x} {nm}  ({} failing trial(s); first: trial {tn})", info.len());
                    // DPL_DIFF_ALL=1: every difference (coordinator debugging); default: the first 8
                    let lim = if std::env::var("DPL_DIFF_ALL").is_ok() { usize::MAX } else { 8 };
                    for (path, p, q) in d.iter().take(lim) {
                        println!("         {path}: PS2 {p}  port {q}");
                    }
                    if d.len() > lim {
                        println!("         ... {} more differences", d.len() - 8);
                    }
                    self.explain(trials[tn]);
                }
                St::Untested(i) => println!("UNTESTED 0x{addr:x} {nm}: {i}"),
                St::Ps2Only(i) => println!("PS2-ONLY 0x{addr:x} {nm}: {i} (stubbed, not tested)"),
                St::Stub(i) => {
                    stubs += 1;
                    println!("STUB     0x{addr:x} {nm}: {i}")
                }
                St::Same(i) => println!("SAME     0x{addr:x} {nm}: {i}"),
                St::Pass(i) => println!("PASS     0x{addr:x} {nm} ({i})"),
            }
        }
        // an AUTOPORT_FAIL stub is not ported: the file is not done while one is left
        println!(
            "RESULT: {}",
            if bad > 0 {
                "BEHAVIOUR MISMATCH".to_string()
            } else if stubs > 0 {
                format!("STUBS LEFT ({stubs} AUTOPORT_FAIL function(s) to port)")
            } else {
                "OK (all tested functions match)".to_string()
            }
        );
        if bad > 0 || stubs > 0 {
            1
        } else {
            0
        }
    }

    fn explain(&self, t: &Trial) {
        println!("         inputs of that trial (PS2 layout):");
        for (k, v) in &t.args {
            let shown = match v {
                AVal::F(b) => pyfmt::repr(b2f(*b)),
                AVal::P(p) => format!("0x{p:x}"),
                AVal::I(x) => (*x as i64).to_string(),
                // a struct by value: its bytes, and as floats when it is a whole number of words (MAv4, MAq...)
                AVal::S(b) => {
                    let hex: String = b.iter().take(64).map(|x| format!("{x:02x}")).collect();
                    if b.len() % 4 == 0 && b.len() <= 64 {
                        let fl: Vec<String> = b.chunks(4).map(|c| pyfmt::repr(b2f(u32::from_le_bytes([c[0], c[1], c[2], c[3]])))).collect();
                        format!("(struct) {hex} = [{}]", fl.join(", "))
                    } else {
                        format!("(struct) {hex}")
                    }
                }
            };
            println!("           arg{k}: {shown}");
        }
        // DPL_ALL_INPUTS=1: every object, every field (and 256 raw bytes) instead of the first 12
        let all = std::env::var_os("DPL_ALL_INPUTS").is_some();
        for (oid, a, key, n) in t.objs.iter().take(if all { usize::MAX } else { 12 }) {
            let init = t.inits.get(oid).cloned().unwrap_or_default();
            let fields = key.map(|k| self.fields_of(k, &init)).unwrap_or_default();
            let desc = if !fields.is_empty() {
                fields.iter().take(if all { usize::MAX } else { 12 }).cloned().collect::<Vec<_>>().join(", ")
            } else {
                let w = if all { 256 } else { 32 };
                format!("{}{}", hex(sl(&init, 0, w.min(*n as usize))), if (*n as usize) > w { "..." } else { "" })
            };
            let kn = key.map_or("bytes", |k| self.L.types[k].key.as_str());
            println!("           obj{oid}@0x{a:x} <{kn}> {desc}");
        }
    }

    fn fields_of(&self, key: usize, data: &[u8]) -> Vec<String> {
        let mut out = Vec::new();
        for f in &self.L.types[key].fields {
            if f.skip || f.base || f.bf.is_some() {
                continue;
            }
            let o = f.o as usize;
            match &f.t {
                TRef::I { .. } | TRef::E { .. } | TRef::B | TRef::P(_) if o + 4 <= data.len() => {
                    let n = match &f.t {
                        TRef::I { s, .. } => *s as usize,
                        TRef::B => 1,
                        _ => 4,
                    };
                    let mut v = le(sl(data, o, o + n)) as i128;
                    if let TRef::I { u: false, .. } = f.t {
                        if n > 0 && (v >> (8 * n - 1)) & 1 != 0 {
                            v -= 1i128 << (8 * n);
                        }
                    }
                    if let TRef::P(_) = f.t {
                        out.push(format!("{}={}", f.n, if v < 0 { format!("-0x{:x}", -v) } else { format!("0x{v:x}") }));
                    } else {
                        out.push(format!("{}={v}", f.n));
                    }
                }
                TRef::F { s: 4 } if o + 4 <= data.len() => {
                    out.push(format!("{}={}", f.n, pyfmt::g(b2f(le(sl(data, o, o + 4)) as u32))));
                }
                _ => {}
            }
        }
        out
    }
}

fn unhex(s: &str) -> Option<Vec<u8>> {
    if s.len() % 2 != 0 {
        return None;
    }
    (0..s.len()).step_by(2).map(|i| u8::from_str_radix(s.get(i..i + 2)?, 16).ok()).collect()
}

pub fn cleanup() {
    if std::env::var("DPL_KEEP_RUN").map_or(true, |v| v.is_empty()) {
        let _ = std::fs::remove_dir_all(RUN.as_str());
    }
}

/// Scratch left by tests that did not exit normally (killed by a timeout): run/<pid> dirs of dead processes
/// (~90 MB each) and compile temporaries (<obj>.<pid>.tmp) of dead processes.
pub fn sweep_stale() {
    let alive = |pid: &str| pid.parse::<u32>().map_or(true, |p| std::path::Path::new(&format!("/proc/{p}")).exists());
    if let Ok(rd) = std::fs::read_dir(format!("{BUILD}/run")) {
        for e in rd.flatten() {
            let n = e.file_name().to_string_lossy().into_owned();
            if !alive(&n) {
                let _ = std::fs::remove_dir_all(e.path());
            }
        }
    }
    for d in [format!("{BUILD}"), format!("{BUILD}/ported")] {
        if let Ok(rd) = std::fs::read_dir(&d) {
            for e in rd.flatten() {
                let n = e.file_name().to_string_lossy().into_owned();
                if let Some(stem) = n.strip_suffix(".tmp") {
                    if let Some(pid) = stem.rsplit('.').next() {
                        if !alive(pid) {
                            let _ = std::fs::remove_file(e.path());
                        }
                    }
                }
            }
        }
    }
}

pub fn build_dir() -> String {
    BUILD.to_string()
}

/// Rebuild port/ps2_only.txt: functions touching hardware registers or calling the Sony SDK (difftest.py
/// ps2_only_list with rows). vcallms alone is not PS2-only (the VU0 microprograms are game maths).
pub fn rebuild_ps2_only(elf: &Elf) -> usize {
    let rows = read_csv(&format!("{ROOT}/work/round8/triage_functions.csv"));
    let &(base, off, filesz) = elf.loads.first().expect("PT_LOAD");
    let data = &elf.data[off as usize..(off + filesz) as usize];
    let mut syms: HashMap<u32, &str> = HashMap::new();
    for s in &elf.symbols {
        if s.stype == 2 && s.value != 0 {
            syms.entry(s.value).or_insert(s.name.as_str());
        }
    }
    let mut out: BTreeMap<u32, String> = BTreeMap::new();
    for r in rows {
        let a = u32::from_str_radix(r["address"].trim_start_matches("0x"), 16).unwrap();
        let n: usize = r["size"].parse().unwrap_or(0);
        let lo = (a.wrapping_sub(base)) as usize;
        let code = sl(data, lo, lo + n);
        let (mut sn, mut hw) = (false, false);
        let mut i = 0;
        while i + 3 < code.len() {
            let w = u32::from_le_bytes(code[i..i + 4].try_into().unwrap());
            if w >> 26 == 0x0F {
                let hi16 = w & 0xFFFF;
                if (0x1000..=0x10FF).contains(&hi16) || (0x1200..=0x12FF).contains(&hi16) || (0x1F00..=0x1FFF).contains(&hi16) {
                    hw = true;
                }
            }
            if w >> 26 == 3 {
                let t = (a.wrapping_add(i as u32 + 4) & 0xF000_0000) | ((w & 0x3FF_FFFF) << 2);
                if let Some(nm) = syms.get(&t) {
                    if !nm.is_empty() && sony(nm) {
                        sn = true;
                    }
                }
            }
            i += 4;
        }
        let mut why = Vec::new();
        if hw {
            why.push("hardware registers");
        }
        if sn {
            why.push("Sony SDK calls");
        }
        if !why.is_empty() {
            out.insert(a, why.join(", "));
        }
    }
    let mut s = String::new();
    for (a, w) in &out {
        s.push_str(&format!("{a:08x} {w}\n"));
    }
    std::fs::write(format!("{ROOT}/port/ps2_only.txt"), s).expect("ps2_only.txt");
    out.len()
}

/// "0x[0-9a-f]+" -> "X", then the first n chars (sweep's grouping of reasons)
fn scrub(s: &str, n: usize) -> String {
    let mut out = String::new();
    let b: Vec<char> = s.chars().collect();
    let mut i = 0;
    while i < b.len() {
        if b[i] == '0' && i + 2 < b.len() + 0 && b.get(i + 1) == Some(&'x') && b.get(i + 2).map_or(false, |c| matches!(c, '0'..='9' | 'a'..='f')) {
            i += 2;
            while i < b.len() && matches!(b[i], '0'..='9' | 'a'..='f') {
                i += 1;
            }
            out.push('X');
            continue;
        }
        out.push(b[i]);
        i += 1;
    }
    out.chars().take(n).collect()
}

impl Tester {
    /// sweep worker: PS2 side only, a few trials of each function.
    pub fn sweep_chunk(&mut self, addrs: &[u32], trials: usize) -> Vec<(u32, String, String, String)> {
        let L = self.L;
        let mut out = Vec::new();
        for &addr in addrs {
            let name = self.allfuncs[&addr].name.clone();
            if self.ps2_only.contains_key(&addr) {
                out.push((addr, name, "ps2-only".into(), String::new()));
                continue;
            }
            let Some(f) = L.funcs.get(&addr) else {
                out.push((addr, name, "no-layout".into(), "function missing from the layout tables".into()));
                continue;
            };
            if f.canon != addr {
                out.push((addr, name, "same".into(), String::new()));
                continue;
            }
            let abi = Abi::new(L, f);
            if !abi.ok {
                out.push((addr, name, "abi".into(), abi.why.clone()));
                continue;
            }
            if Native::new(L, "", vec![], HashSet::new(), HashSet::new()).call_expr(addr, f).is_none() {
                out.push((addr, name, "thunk".into(), "no native call expression".into()));
                continue;
            }
            let saved = self.ee.stubs.remove(&addr);
            if saved.is_some() {
                self.ee.cpu.del_stub(addr);
            }
            let (mut ok, mut why, mut known) = (0, Counter::default(), HashSet::new());
            for i in 0..trials {
                let seed = (addr as u64 * 31 + i as u64) & 0xFFFF_FFFF;
                match self.ps2_trial(addr, f, &abi, seed, &known) {
                    Ok(t) => {
                        known.extend(t.globals.iter().map(|g| g.0));
                        ok += 1;
                    }
                    Err(TErr::Unsupported(e)) => why.add(format!("unsupported: {}", scrub(&e, 90))),
                    Err(TErr::Crash(e)) => {
                        known.extend(self.ee.cpu.touched.iter().copied());
                        why.add(format!("crash: {}", scrub(&e, 90)));
                    }
                }
            }
            if let Some(s) = saved {
                self.ee.stubs.insert(addr, s);
                self.ee.cpu.add_stub(addr);
            }
            if ok > 0 {
                out.push((addr, name, "ok".into(), String::new()));
            } else {
                out.push((addr, name, "no-trial".into(), why.most_common()[0].0.clone()));
            }
        }
        out
    }
}

pub fn sweep(L: &'static Layout, elf: &Elf, trials: usize, jobs: usize, limit: usize) -> i32 {
    let rows = read_csv(&format!("{ROOT}/work/round8/triage_functions.csv"));
    let mut bucket: HashMap<String, String> = HashMap::new();
    for r in read_csv(&format!("{ROOT}/work/round8/triage_files.csv")) {
        bucket.insert(r["file"].clone(), r["bucket"].clone());
    }
    let mut addrs: Vec<u32> = rows
        .iter()
        .filter(|r| matches!(bucket.get(&r["file"]).map(|s| s.as_str()), Some("auto" | "vecmath" | "manual" | "broken")))
        .map(|r| u32::from_str_radix(r["address"].trim_start_matches("0x"), 16).unwrap())
        .collect();
    if limit > 0 {
        PyRandom::new(1).shuffle(&mut addrs);
        addrs.truncate(limit);
    }
    let jobs = jobs.max(1);
    let next = std::sync::atomic::AtomicUsize::new(0);
    let nchunks = jobs * 8;
    let chunks: Vec<Vec<u32>> = (0..nchunks).map(|i| addrs.iter().skip(i).step_by(nchunks).copied().collect()).collect();
    let results: std::sync::Mutex<Vec<(usize, Vec<(u32, String, String, String)>)>> = std::sync::Mutex::new(Vec::new());
    std::thread::scope(|s| {
        for _ in 0..jobs {
            s.spawn(|| {
                let a = Args { file: "(sweep)".into(), trials, seed: 1, func: None, verbose: false, replay: None, plan: None };
                let mut T = Tester::new(a, L, elf);
                loop {
                    let i = next.fetch_add(1, std::sync::atomic::Ordering::SeqCst);
                    if i >= nchunks {
                        break;
                    }
                    let r = T.sweep_chunk(&chunks[i], trials);
                    results.lock().unwrap().push((i, r));
                }
            });
        }
    });
    let mut res = results.into_inner().unwrap();
    res.sort_by_key(|r| r.0);
    let mut out = Counter::default();
    let mut detail: Vec<((String, String), Vec<String>)> = Vec::new();
    for (_, per) in res {
        for (addr, name, status, why) in per {
            out.add(status.clone());
            if !matches!(status.as_str(), "ok" | "ps2-only" | "same") {
                let k = (status, why);
                let e = format!("0x{addr:x} {name}");
                match detail.iter_mut().find(|d| d.0 == k) {
                    Some(d) => d.1.push(e),
                    None => detail.push((k, vec![e])),
                }
            }
        }
    }
    let d: Vec<String> = out.0.iter().map(|(k, v)| format!("'{k}': {v}")).collect();
    println!("{{{}}}", d.join(", "));
    detail.sort_by(|a, b| b.1.len().cmp(&a.1.len()));
    for ((st, why), lst) in detail.iter().take(60) {
        println!("{:5} {st}: {why}   e.g. {}", lst.len(), lst[0]);
    }
    let mut s = String::new();
    for ((st, why), lst) in &detail {
        for x in lst {
            s.push_str(&format!("{st}\t{why}\t{x}\n"));
        }
    }
    std::fs::write(format!("{BUILD}/sweep.txt"), s).expect("sweep.txt");
    0
}

/// Minimum world budget (objects) left for each top-level pointer argument.
const ARG_BUDGET: i64 = 4;


/// dpl.h spelling of a layout key: `A::B` -> `A__B`, template punctuation -> `_`
fn flat_name(key: &str) -> String {
    let k = key.replace("::", "__");
    k.chars().map(|c| if c.is_ascii_alphanumeric() || c == '_' { c } else { '_' }).collect()
}

/// For each `// 0xADDR` section of a port source: the struct types it casts a pointer to, `(T *)` /
/// `(struct T *)` / `static_cast<T *>`. Feeds Ee::cast_prefer.
pub fn cast_targets(L: &Layout, text: &str) -> HashMap<u32, HashSet<usize>> {
    let mut by_flat: HashMap<String, usize> = HashMap::new();
    for (i, t) in L.types.iter().enumerate() {
        if !t.is_enum && t.size > 0 {
            by_flat.entry(flat_name(&t.key)).or_insert(i);
        }
    }
    let ident = |c: char| c.is_ascii_alphanumeric() || c == '_';
    let mut out: HashMap<u32, HashSet<usize>> = HashMap::new();
    let mut cur: Option<u32> = None;
    for line in text.lines() {
        if let Some(rest) = line.strip_prefix("// 0x") {
            let hex: String = rest.chars().take_while(|c| c.is_ascii_hexdigit()).collect();
            if let Ok(a) = u32::from_str_radix(&hex, 16) {
                cur = Some(a);
            }
            continue;
        }
        let Some(a) = cur else { continue };
        let code = match line.find("//") {
            Some(i) => &line[..i],
            None => line,
        };
        let b: Vec<char> = code.chars().collect();
        let mut i = 0;
        while i < b.len() {
            // `(` [struct] IDENT `*` `)`   or   `static_cast<` [struct] IDENT `*` `>`
            let open = if b[i] == '(' {
                Some((i + 1, ')'))
            } else if code[code.char_indices().nth(i).map_or(0, |x| x.0)..].starts_with("static_cast<") {
                Some((i + 12, '>'))
            } else {
                None
            };
            if let Some((mut j, close)) = open {
                let skip_ws = |j: &mut usize| while *j < b.len() && b[*j] == ' ' { *j += 1 };
                skip_ws(&mut j);
                let word = |j: &mut usize| {
                    let s = *j;
                    while *j < b.len() && ident(b[*j]) {
                        *j += 1;
                    }
                    b[s..*j].iter().collect::<String>()
                };
                let mut w = word(&mut j);
                if w == "struct" {
                    skip_ws(&mut j);
                    w = word(&mut j);
                }
                skip_ws(&mut j);
                if !w.is_empty() && j < b.len() && b[j] == '*' {
                    j += 1;
                    skip_ws(&mut j);
                    if j < b.len() && b[j] == close {
                        if let Some(&ti) = by_flat.get(&w) {
                            out.entry(a).or_default().insert(ti);
                        }
                    }
                }
            }
            i += 1;
        }
    }
    out
}

/// Template instances (functions whose name has `<`) that port code calls by their dpl.h name: the file under
/// test or a ticked file mentions the identifier of the instance's generated mock (port/test/gen/mocks.cpp).
fn called_template_instances(file: &str) -> HashSet<u32> {
    let mut ids: Vec<(String, u32)> = Vec::new();
    let text = std::fs::read(format!("{}/gen/mocks.cpp", TEST_S.as_str())).unwrap_or_default();
    let text = String::from_utf8_lossy(&text);
    for line in text.lines() {
        let Some(k) = line.find("{ Mock M_(0x") else { continue };
        let rest = &line[k + "{ Mock M_(0x".len()..];
        let hex: String = rest.chars().take_while(|c| c.is_ascii_hexdigit()).collect();
        let Ok(addr) = u32::from_str_radix(&hex, 16) else { continue };
        let sig = line[..k].trim_start_matches("__attribute__((weak)) ");
        // the name is the identifier before one of the '(' (a function returning a function pointer is declared
        // `void (*NAME(args))()`: the first '(' follows the return type)
        for (p, _) in sig.match_indices('(') {
            let ident: String = sig[..p].trim_end().chars().rev().take_while(|c| c.is_ascii_alphanumeric() || *c == '_')
                .collect::<Vec<_>>().into_iter().rev().collect();
            // only flattened template names carry a double underscore run with the arguments; cheap filter
            if ident.len() > 8 && ident.contains("__") {
                ids.push((ident, addr));
                break;
            }
        }
    }
    let mut files = vec![file.to_string()];
    if let Ok(t) = std::fs::read_to_string(format!("{ROOT}/port/todo.md")) {
        for l in t.lines() {
            if let Some(r) = l.strip_prefix("- [x] ") {
                if let Some(f) = r.split_whitespace().next() {
                    files.push(f.to_string());
                }
            }
        }
    }
    let mut out = HashSet::new();
    for f in files {
        let Ok(b) = std::fs::read(format!("{ROOT}/src/{f}")) else { continue };
        let t = String::from_utf8_lossy(&b);
        for (id, a) in &ids {
            if !out.contains(a) && t.contains(id.as_str()) {
                out.insert(*a);
            }
        }
    }
    out
}
