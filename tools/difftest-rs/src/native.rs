//! The native side: thunks calling each target, the build (clang++), running it on the world file,
//! parsing its output. Same files and formats as tools/difftest.py (port/test/rt.cpp reads/writes them).
use crate::layout::{Func, Layout, TRef};
use crate::paths::{BUILD, ROOT, RUN, TEST_S};
use std::collections::{HashMap, HashSet};
use std::io::Read;
use std::path::Path;
use std::process::{Command, Stdio};
use std::time::{Duration, Instant, SystemTime};

fn is_word(c: char) -> bool {
    c.is_alphanumeric() || c == '_'
}

/// 'R C::f(int a, struct T &b) {' -> ['a', 'b'] (last identifier of each top-level parameter).
pub fn param_names(sig: &str) -> Option<Vec<String>> {
    let chars: Vec<char> = sig.chars().collect();
    let stripped = sig.trim_end().trim_end_matches('{').trim_end();
    let sc: Vec<char> = stripped.chars().collect();
    let j = sc.iter().rposition(|&c| c == ')')? as isize;
    let mut d = 0i32;
    let mut i: isize = -1;
    let mut k = j;
    while k >= 0 {
        match chars[k as usize] {
            ')' => d += 1,
            '(' => d -= 1,
            _ => {}
        }
        if d == 0 {
            i = k;
            break;
        }
        k -= 1;
    }
    if i < 0 {
        return None;
    }
    let mut out = Vec::new();
    let mut d = 0i32;
    let mut cur = String::new();
    let mut inner: Vec<char> = chars[(i + 1) as usize..j as usize].to_vec();
    inner.push(',');
    for ch in inner {
        if "(<[".contains(ch) {
            d += 1;
        } else if ")>]".contains(ch) {
            d -= 1;
        }
        if ch == ',' && d == 0 {
            let c = cur.split('=').next().unwrap_or("").trim().to_string();
            if !c.is_empty() && c != "void" && c != "..." {     // a variadic tail is not a named parameter
                out.push(last_ident(&c)?);
            }
            cur.clear();
        } else {
            cur.push(ch);
        }
    }
    Some(out)
}

/// re.search(r"(\w+)\s*(?:\[[^\]]*\])*$", s).group(1)
fn last_ident(s: &str) -> Option<String> {
    let mut t = s;
    while t.ends_with(']') {
        let body = &t[..t.len() - 1];
        let o = body.rfind('[')?;
        if body[o + 1..].contains(']') {
            return None;
        }
        t = &t[..o];
    }
    let t = t.trim_end();
    let w: String = t.chars().rev().take_while(|c| is_word(*c)).collect::<Vec<_>>().into_iter().rev().collect();
    if w.is_empty() {
        None
    } else {
        Some(w)
    }
}

/// addr -> (param names, body) of each function's mock in port/test/gen/mocks.cpp.
pub fn mock_bodies() -> HashMap<u32, (Option<Vec<String>>, String)> {
    let mut out = HashMap::new();
    let text = std::fs::read(format!("{}/gen/mocks.cpp", TEST_S.as_str())).unwrap_or_default();
    let text = String::from_utf8_lossy(&text);
    for line in text.lines() {
        let Some(k) = line.find("{ Mock M_(0x") else { continue };
        let rest = &line[k + "{ Mock M_(0x".len()..];
        let hex: String = rest.chars().take_while(|c| c.is_ascii_hexdigit() && !c.is_ascii_uppercase()).collect();
        if hex.is_empty() {
            continue;
        }
        let after = rest[hex.len()..].chars().next();
        if !matches!(after, Some(',') | Some(')')) {
            continue;
        }
        let addr = u32::from_str_radix(&hex, 16).unwrap();
        let sig = format!("{}{{", &line[..k]);
        out.insert(addr, (param_names(&sig), line[k..].to_string()));
    }
    out
}

/// Functions autoport left as AUTOPORT_FAIL stubs: addr -> (start, end, replacement) or None (no mock).
pub fn autoport_stubs(text: &str) -> Vec<(u32, Option<(usize, usize, String)>)> {
    let mut out = Vec::new();
    // line table: (start offset, content without '\n', has newline)
    let mut lines: Vec<(usize, &str, bool)> = Vec::new();
    let mut p = 0;
    for l in text.split_inclusive('\n') {
        let (c, nl) = match l.strip_suffix('\n') {
            Some(c) => (c, true),
            None => (l, false),
        };
        lines.push((p, c, nl));
        p += l.len();
    }
    let mut mocks: Option<HashMap<u32, (Option<Vec<String>>, String)>> = None;
    let mut i = 0;
    while i + 1 < lines.len() {
        let (_, l0, nl0) = lines[i];
        let Some(rest) = l0.strip_prefix("// 0x") else {
            i += 1;
            continue;
        };
        let hex: String = rest.chars().take_while(|c| matches!(c, '0'..='9' | 'a'..='f')).collect();
        if hex.is_empty() || !rest[hex.len()..].starts_with(' ') || !nl0 {
            i += 1;
            continue;
        }
        let (_, l1, nl1) = lines[i + 1];
        if !l1.ends_with('{') || !nl1 {
            i += 1;
            continue;
        }
        // body: the lines up to the first line that is exactly "}"
        let mut j = i + 2;
        let mut close = None;
        while j < lines.len() {
            if lines[j].1 == "}" {
                close = Some(j);
                break;
            }
            if !lines[j].2 {
                break;
            }
            j += 1;
        }
        let Some(cj) = close else {
            i += 1;
            continue;
        };
        let bstart = lines[i + 2].0; // cj >= i + 2: an empty body starts (and ends) at the "}" line
        let bend = lines[cj].0;
        let body = &text[bstart..bend];
        i = cj + 1;
        if !body.contains("AUTOPORT_FAIL(") {
            continue;
        }
        let a = u32::from_str_radix(&hex, 16).unwrap();
        let mocks = mocks.get_or_insert_with(mock_bodies);
        let mk = mocks.get(&a);
        let mine = param_names(l1);
        let (Some((Some(theirs), mbody)), Some(mine)) = (mk, mine) else {
            out.push((a, None));
            continue;
        };
        if theirs.len() != mine.len() {
            out.push((a, None));
            continue;
        }
        let ren: HashMap<&str, &str> =
            theirs.iter().zip(mine.iter()).filter(|(o, n)| o != n).map(|(o, n)| (o.as_str(), n.as_str())).collect();
        let mut b = String::new();
        if ren.is_empty() {
            b = mbody.clone();
        } else {
            let mut word = String::new();
            for c in mbody.chars().chain(std::iter::once('\0')) {
                if is_word(c) {
                    word.push(c);
                    continue;
                }
                if !word.is_empty() {
                    b.push_str(ren.get(word.as_str()).copied().unwrap_or(&word));
                    word.clear();
                }
                if c != '\0' {
                    b.push(c);
                }
            }
        }
        let b = b.replacen("Mock M_(", "dpl::Mock M_(", 1);
        let inner = b.get(1..).unwrap_or("").trim_end().trim_end_matches('}');
        out.push((a, Some((bstart, bend + 1, format!("{inner}\n}}")))));
    }
    out
}

fn mtime(p: &str) -> Option<SystemTime> {
    std::fs::metadata(p).and_then(|m| m.modified()).ok()
}

pub struct Native<'a> {
    pub L: &'a Layout,
    pub file: String,
    pub targets: Vec<(u32, &'a Func)>,
    pub ported: HashSet<String>,
    pub mocked: HashSet<u32>,
    /// the file's functions, for the function-pointer table (default: targets)
    pub file_funcs: Vec<(u32, &'a Func)>,
    hdr_time: Option<SystemTime>,
}

impl<'a> Native<'a> {
    pub fn new(L: &'a Layout, file: &str, targets: Vec<(u32, &'a Func)>, ported: HashSet<String>, mocked: HashSet<u32>) -> Self {
        Native { L, file: file.to_string(), file_funcs: targets.clone(), targets, ported, mocked, hdr_time: None }
    }

    fn cxx(&self, src: &str, obj: &str, extra: &[String]) -> bool {
        let fresh = || match (mtime(obj), mtime(src)) {
            (Some(o), Some(s)) => o >= s.max(self.hdr_time.unwrap_or(SystemTime::UNIX_EPOCH)),
            _ => false,
        };
        if fresh() {
            return true;
        }
        // Concurrent tests share the object cache: one compiles each stale object, the others wait for it
        // (after a header regeneration every test used to rebuild all ported objects at once).
        let _lock = std::fs::OpenOptions::new().create(true).write(true).open(format!("{obj}.lock")).ok().and_then(|f| f.lock().ok().map(|_| f));
        if fresh() {
            return true;
        }
        let tmp = format!("{obj}.{}.tmp", std::process::id());
        let mut cmd = Command::new("clang++");
        cmd.args(["-std=gnu++20", "-c", "-O1", "-g", "-w", "-x", "c++", "-include"])
            .arg(format!("{ROOT}/port/include/ghidra_helpers.h"))
            .arg("-I")
            .arg(format!("{ROOT}/port/include"))
            .arg("-I")
            .arg(TEST_S.as_str())
            .args(extra);
        if !src.ends_with("/rt.cpp") {
            // the game's PS2 `main` (main_PS2.cpp) is a function like any other: the test runtime keeps `main`
            cmd.arg("-Dmain=dpl_ps2_main");
        }
        cmd.arg(src)
            .arg("-o")
            .arg(&tmp);
        let out = cmd.output().expect("clang++");
        if out.status.success() {
            // concurrent tests share the object cache: never let another process link a half-written .o
            std::fs::rename(&tmp, obj).expect("rename object");
        } else {
            let _ = std::fs::remove_file(&tmp);
            let e = String::from_utf8_lossy(&out.stderr);
            let tail: String = e.chars().rev().take(3000).collect::<Vec<_>>().into_iter().rev().collect();
            eprint!("{tail}");
            return false;
        }
        true
    }

    pub fn build(&mut self) -> Result<String, String> {
        std::fs::create_dir_all(format!("{BUILD}/ported")).ok();
        std::fs::create_dir_all(RUN.as_str()).ok();
        // every header a ported file can include (port/include/*.h: dpl.h, ghidra_helpers.h, autoport_extra.h...)
        let mut hdrs: Vec<String> = vec![format!("{}/dpl_test.h", TEST_S.as_str())];
        if let Ok(rd) = std::fs::read_dir(format!("{ROOT}/port/include")) {
            for e in rd.flatten() {
                let p = e.path();
                if p.extension().map_or(false, |x| x == "h" || x == "hpp") {
                    hdrs.push(p.to_string_lossy().into_owned());
                }
            }
        }
        hdrs.push(format!("{ROOT}/pc/build/ps2fpu.so"));   // the float-rounding plugin ported files are built with
        self.hdr_time = hdrs.iter().filter_map(|f| mtime(f)).max();
        let mut objs: Vec<String> = ["rt.o", "tables.o", "mocks.o"].iter().map(|x| format!("{BUILD}/{x}")).collect();
        for o in &objs {
            if !Path::new(o).exists() {
                return Err(format!("missing {o}: run  tools/difftest-rs --build-support"));
            }
        }
        let th = format!("{}/thunks.cpp", RUN.as_str());
        std::fs::write(&th, self.thunks()).expect("thunks.cpp");
        let tho = format!("{}/thunks.o", RUN.as_str());
        if !self.cxx(&th, &tho, &[]) {
            return Err("thunk compile failed".into());
        }
        objs.push(tho);
        let mut files = vec![self.file.clone()];
        let mut rest: Vec<String> = self.ported.iter().filter(|f| **f != self.file).cloned().collect();
        rest.sort();
        files.extend(rest);
        let mut jobs: Vec<(String, String, String, Vec<String>)> = Vec::new();
        for f in files {
            let mut src = format!("{ROOT}/src/{f}");
            let san: String = f.chars().map(|c| if c.is_ascii_alphanumeric() { c } else { '_' }).collect();
            let mut obj = format!("{BUILD}/ported/{san}.fp.o");   // .fp: built with the ps2fpu plugin
            let mut extra: Vec<String> = Vec::new();
            let raw = if self.mocked.is_empty() { Vec::new() } else { std::fs::read(&src).unwrap_or_default() };
            let mut text = String::from_utf8_lossy(&raw).into_owned();
            let mut reps: Vec<(usize, usize, String)> = if text.contains("AUTOPORT_FAIL(") {
                autoport_stubs(&text)
                    .into_iter()
                    .filter_map(|(a, v)| if self.mocked.contains(&a) { v } else { None })
                    .collect()
            } else {
                Vec::new()
            };
            if !reps.is_empty() {
                reps.sort_by(|x, y| y.0.cmp(&x.0));
                for (i, j, body) in reps {
                    text = format!("{}{}{}", &text[..i], body, &text[j..]);
                }
                if f == self.file {
                    src = format!("{}/under_test.cpp", RUN.as_str());
                    obj = format!("{}/under_test.o", RUN.as_str());
                    std::fs::write(&src, &text).expect("under_test.cpp");
                } else {
                    // a ticked file with mocked (AUTOPORT_FAIL) bodies: cached rewrite, rewritten only on change
                    src = format!("{BUILD}/ported/{san}.mock.cpp");
                    obj = format!("{BUILD}/ported/{san}.mock.fp.o");
                    if std::fs::read_to_string(&src).ok().as_deref() != Some(text.as_str()) {
                        let tmp = format!("{src}.{}.tmp", std::process::id());
                        std::fs::write(&tmp, &text).expect("mock source");
                        std::fs::rename(&tmp, &src).expect("rename mock source");
                    }
                }
                let dir = Path::new(&format!("{ROOT}/src/{f}")).parent().unwrap().to_string_lossy().into_owned();
                extra = vec!["-I".into(), dir, "-include".into(), "dpl.h".into(), "-include".into(), "dpl_test.h".into()];
            }
            // the game sources' EE float rounding, as in pc/CMakeLists.txt: div.s / sqrt.s to nearest (ps2fpu plugin);
            // the rest truncates (rt.cpp runs trials in FE_TOWARDZERO), like the emulator (cpu.rs ff / ff_rn)
            let plugin = format!("{ROOT}/pc/build/ps2fpu.so");
            if Path::new(&plugin).exists() {
                extra.push(format!("-fpass-plugin={plugin}"));
            }
            jobs.push((f, src, obj, extra));
        }
        // compile the stale objects in parallel (cxx locks each object: concurrent tests share the work)
        let n = std::thread::available_parallelism().map_or(4, |n| n.get()).min(8);
        let next = std::sync::atomic::AtomicUsize::new(0);
        let failed: std::sync::Mutex<Option<String>> = std::sync::Mutex::new(None);
        std::thread::scope(|sc| {
            for _ in 0..n {
                sc.spawn(|| loop {
                    let i = next.fetch_add(1, std::sync::atomic::Ordering::Relaxed);
                    let Some((f, src, obj, extra)) = jobs.get(i) else { break };
                    if failed.lock().unwrap().is_some() {
                        break;
                    }
                    if !self.cxx(src, obj, extra) {
                        failed.lock().unwrap().get_or_insert_with(|| f.clone());
                    }
                });
            }
        });
        if let Some(f) = failed.into_inner().unwrap() {
            return Err(format!("compile failed: {f}"));
        }
        objs.extend(jobs.into_iter().map(|j| j.2));
        let exe = format!("{}/difftest_bin", RUN.as_str());
        // -no-pie: the image (globals included) sits below 4 GB at a fixed address, like the PC port must be
        // (ps2_data.h: PS2 data keeps relocated pointers in 32-bit words, and globals are pointed at too)
        let out = Command::new("clang++").arg("-no-pie").arg("-o").arg(&exe).args(&objs).output().expect("clang++");
        if !out.status.success() {
            let e = String::from_utf8_lossy(&out.stderr);
            let tail: String = e.chars().rev().take(4000).collect::<Vec<_>>().into_iter().rev().collect();
            eprint!("{tail}");
            return Err("link failed".into());
        }
        Ok(exe)
    }

    pub fn thunks(&self) -> String {
        let mut pre = Vec::new();
        let mut L = Vec::new();
        for (addr, f) in &self.targets {
            if let Some((p, call)) = self.call_expr(*addr, f) {
                pre.extend(p);
                L.push(format!("\tcase 0x{addr:x}: {{ {call} return 1; }}"));
            }
        }
        let mut out: Vec<String> = ["#include \"dpl.h\"", "#include \"dpl_test.h\"", "#include <new>", "#include <stdarg.h>", "using namespace dpl;"]
            .iter()
            .map(|s| s.to_string())
            .collect();
        out.extend(pre);
        out.push("extern \"C\" int dpl_call(uint32_t addr, Args &a, Ret &r) {".into());
        out.push("\tswitch (addr) {".into());
        out.extend(L);
        out.push("\t}".into());
        out.push("\treturn 0;".into());
        out.push("}".into());
        // Function pointers the port passes (callbacks: remove_if(&pred)...): native address -> PS2 address,
        // for the file's free and static functions (rt.cpp native_to_ps2)
        let mut fns = Vec::new();
        for (addr, f) in &self.file_funcs {
            let name = match f.kind.as_str() {
                "free" => f.fname.clone().unwrap_or_default(),
                "static" => format!("{}::{}", f.c.clone().unwrap_or_default(), f.fname.clone().unwrap_or_default()),
                _ => continue,
            };
            if name.is_empty() || name.ends_with("::") || name.contains("operator") || f.pt.iter().any(|p| p.trim() == "va_list" || p.contains("...")) {
                continue;
            }
            // trailing return type: a function returning a function pointer (for_each: `void (*)()`) is not
            // spelt `RT (*)(params)`
            fns.push(format!("\t{{(const void *)static_cast<auto (*)({}) -> {}>(&{name}), 0x{addr:x}u}},", f.pt.join(", "), f.rt));
        }
        out.push("extern \"C\" const dpl::FnRef dpl_fns[] = {".into());
        out.extend(fns);
        out.push("\t{nullptr, 0}};".into());
        out.join("\n") + "\n"
    }

    pub fn call_expr(&self, addr: u32, f: &Func) -> Option<(Vec<String>, String)> {
        let L = self.L;
        let mut args = Vec::new();
        let k0 = if matches!(f.kind.as_str(), "method" | "ctor" | "dtor" | "conv") { 1 } else { 0 };
        let mut valist = false;
        for (i, (tr, pt)) in f.params.iter().zip(f.pt.iter()).enumerate() {
            let k = i + k0;
            if pt.trim() == "va_list" {
                args.push("ap".to_string());
                valist = true;
                continue;
            }
            args.push(match tr {
                TRef::I { .. } | TRef::B | TRef::E { .. } => format!("({pt})a.i({k})"),
                TRef::F { s } => {
                    if *s == 4 {
                        format!("a.f({k})")
                    } else {
                        format!("a.d({k})")
                    }
                }
                TRef::P(_) => format!("({pt})a.p({k})"),
                TRef::R(_) => format!("*(std::remove_reference_t<{pt}> *)a.p({k})"),
                TRef::Q => format!("*({pt} *)(const void *)a.bytes[{k}]"),
                TRef::S { t: Some(ti), .. } => format!("*({pt} *)a.v({k}, {})", L.types[*ti].id),
                TRef::S { .. } | TRef::O { .. } | TRef::A { .. } => format!("a.template raw<{pt}>({k})"),
                _ => return None,
            });
        }
        let A = args.join(", ");
        let is_union = f.cls.as_deref().and_then(|c| L.ty(c)).map_or(false, |t| t.union);
        let cname = f.c.clone().unwrap_or_default();
        let c = format!("{}{}", if is_union { "union " } else { "struct " }, cname);
        let kind = f.kind.as_str();
        let void = f.rt.trim() == "void" || kind == "ctor" || kind == "dtor";
        let stmt;
        if kind == "ctor" {
            stmt = format!("::new (a.p(0)) {c}({A});");
        } else if kind == "dtor" {
            // qualified: the body at this address, not a virtual dispatch through the native vptr
            stmt = format!("(({c} *)a.p(0))->{cname}::~{cname}();");
        } else {
            let mut fname = f.fname.clone().unwrap_or_default();
            // the function-call operator's name loses its "()" when the name is split at the first '(': restore it
            if fname == "operator" {
                fname = "operator()".to_string();
            }
            let e = match kind {
                "method" => format!("(({c} *)a.p(0))->{cname}::{fname}({A})"),
                "static" => format!("{cname}::{fname}({A})"),
                "free" => format!("{fname}({A})"),
                "conv" => format!("static_cast<{}>(*({c} *)a.p(0))", f.rt),
                _ => return None,
            };
            let mut rt_ = &f.ret;
            if let TRef::P(to) | TRef::R(to) = rt_ {
                if let TRef::S { .. } = **to {
                    rt_ = to;
                }
            }
            let rid = match rt_ {
                TRef::S { t: Some(ti), .. } => L.types[*ti].id,
                _ => -1,
            };
            stmt = if void {
                format!("{e};")
            } else if let TRef::S { .. } = f.ret {
                format!("{{ auto &&rv_ = {e}; stop_recording(); r.set(std::move(rv_), {rid}); }}")
            } else if matches!(f.ret, TRef::R(_)) {
                // a reference to a scalar (`unsigned short &operator[]`): the PS2 returns its address in $v0;
                // Ret::set alone would read the value through the reference
                format!("r.set(&({e}), {rid});")
            } else {
                format!("r.set({e}, {rid});")
            };
        }
        if !valist {
            return Some((vec![], stmt));
        }
        let h = format!("w_{addr:x}");
        Some((
            vec![format!("static void {h}(Args &a, Ret &r, int z, ...) {{ va_list ap; va_start(ap, z); {stmt} va_end(ap); }}")],
            format!("{h}(a, r, 0);"),
        ))
    }
}

/// Run the native binary on the world file; what it printed (also on a timeout: a port that never returns).
pub fn run_native(exe: &str, world_file: &str, elf: &str) -> String {
    let timeout: u64 = std::env::var("DPL_NATIVE_TIMEOUT").ok().and_then(|v| v.parse().ok()).unwrap_or(600);
    let mut child = Command::new(exe)
        .arg(world_file)
        .env("DPL_PS2_ELF", elf)
        .stdout(Stdio::piped())
        .stderr(Stdio::piped())
        .spawn()
        .expect("native binary");
    let mut so = child.stdout.take().unwrap();
    let mut se = child.stderr.take().unwrap();
    let reader = std::thread::spawn(move || {
        let mut b = Vec::new();
        let _ = so.read_to_end(&mut b);
        b
    });
    let ereader = std::thread::spawn(move || {
        let mut b = Vec::new();
        let _ = se.read_to_end(&mut b);
    });
    let deadline = Instant::now() + Duration::from_secs(timeout);
    loop {
        match child.try_wait() {
            Ok(Some(_)) => break,
            Ok(None) => {
                if Instant::now() >= deadline {
                    let _ = child.kill();
                    let _ = child.wait();
                    break;
                }
                std::thread::sleep(Duration::from_millis(5));
            }
            Err(_) => break,
        }
    }
    let out = reader.join().unwrap_or_default();
    let _ = ereader.join();
    String::from_utf8_lossy(&out).into_owned()
}

#[derive(Default, Debug)]
pub struct NatTrial {
    pub status: String,
    pub ret: Vec<String>,
    pub obj: HashMap<usize, Vec<u8>>,
    pub glb: HashMap<usize, Vec<u8>>,
    pub calls: Vec<(u32, Vec<(char, u64)>)>,
}

fn unhex(s: &str) -> Option<Vec<u8>> {
    if s.len() % 2 != 0 {
        return None;
    }
    (0..s.len()).step_by(2).map(|i| u8::from_str_radix(s.get(i..i + 2)?, 16).ok()).collect()
}

pub fn hex(b: &[u8]) -> String {
    let mut s = String::with_capacity(b.len() * 2);
    for x in b {
        s.push_str(&format!("{x:02x}"));
    }
    s
}

pub fn parse(out: &str) -> HashMap<usize, NatTrial> {
    let mut res: HashMap<usize, NatTrial> = HashMap::new();
    let mut cur: Option<usize> = None;
    for line in out.lines() {
        let p: Vec<&str> = line.split_whitespace().collect();
        if p.is_empty() {
            continue;
        }
        if p[0] == "TRIAL" {
            let Ok(n) = p.get(1).unwrap_or(&"").parse::<usize>() else { continue };
            res.insert(n, NatTrial { status: "?".into(), ret: vec!["v".into(), "0".into()], ..Default::default() });
            cur = Some(n);
            continue;
        }
        let Some(c) = cur.and_then(|n| res.get_mut(&n)) else { continue };
        match p[0] {
            "STATUS" => {
                if !c.status.starts_with("crash") {
                    c.status = p[1..].join(" ");
                }
            }
            "RET" => c.ret = p[1..].iter().map(|s| s.to_string()).collect(),
            "OBJ" | "GLB" => {
                let data = if p.len() > 2 { unhex(p[2]) } else { Some(vec![]) };
                match data {
                    None => c.status = "crash (output cut off)".into(),
                    Some(d) => {
                        let Ok(id) = p[1].parse::<usize>() else { continue };
                        if p[0] == "OBJ" {
                            c.obj.insert(id, d);
                        } else {
                            c.glb.insert(id, d);
                        }
                    }
                }
            }
            "CALL" => {
                let Ok(addr) = u32::from_str_radix(p.get(1).unwrap_or(&""), 16) else { continue };
                let mut args = Vec::new();
                for x in &p[2..] {
                    if let Some((k, v)) = x.split_once(':') {
                        let k = k.chars().next().unwrap_or('x');
                        args.push((if k == 'q' { 'x' } else { k }, u64::from_str_radix(v, 16).unwrap_or(0)));
                    }
                }
                c.calls.push((addr, args));
            }
            _ => {}
        }
    }
    res
}
