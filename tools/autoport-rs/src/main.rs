//! autoport (Rust): deterministic Ghidra C -> port C++ translator. Same rules and output as
//! tools/autoport.py, plus a compile cache: clang only runs for files whose text changed.
//!
//!   autoport translate [FILE...|--all] [--dry-run] [--out DIR] [-j N] [--no-cache]
//!   autoport stats
//!
//! Target: the 64-bit host (no -m32). Bodies that only compile by assuming 32-bit pointers are stubbed with
//! their reason, never made to compile.
mod elf;
mod model;
mod extra;
mod rules;
mod tidy;
mod util;

use model::Model;
use rayon::prelude::*;
use regex::Regex;
use rules::*;
use std::collections::{BTreeMap, HashMap};
use std::hash::{Hash, Hasher};
use std::process::Command;
use std::sync::LazyLock;
use util::*;

const STATUS: &str = "// STATUS: AUTO autoport r8";

struct Func {
    addr: u32,
    name: String,
    raw: Option<String>,
    sig: String,
    body: String,
    rest: String,
}

static RE_MARK: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"(?m)^// 0x([0-9a-f]+) (.*)$").unwrap());
static RE_CHUNK: LazyLock<Regex> =
    LazyLock::new(|| Regex::new(r"(?s)^\n(.*?\{)\n(?:(.*?)\n)?\}\n(.*)$").unwrap());
static RE_SIGCM: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"\b(\w+)::(~?\w+|operator\s*(?:\(\)|[^\s(\w]+))\s*\(").unwrap());
static RE_RET: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"(?s)\s*\b(?:\w+::)?~?\w+\s*\(.*$").unwrap());
static RE_ZERO_DIV: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"(^|[^\w.])0\.0f / ").unwrap());
static RE_NOMATCH: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"^no matching (?:member )?function for call to").unwrap());
static RE_NOTE_CONV: LazyLock<Regex> = LazyLock::new(|| {
    Regex::new(r"note: candidate (?:function|constructor)[^\n]*?not viable: no known conversion from '(.+?)'(?: \(aka '.*?'\))? to '(.+?)'(?: \(aka '.*?'\))? for (\d+)(?:st|nd|rd|th) argument").unwrap()
});
static RE_NOTE_REQ: LazyLock<Regex> = LazyLock::new(|| {
    Regex::new(r"note: candidate[^\n]*not viable: requires (?:at least |single |)\d*\s*(?:arguments?|argument)").unwrap()
});
static RE_NOTE_ANY: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"note: candidate").unwrap());
static RE_ERR: LazyLock<Regex> =
    LazyLock::new(|| Regex::new(r"(?m)^[^:\n]*:(\d+):(\d+): (?:fatal )?error: (.*)$").unwrap());

fn parse_skeleton(text: &str) -> (String, Vec<Func>) {
    let mut funcs = vec![];
    let mut marks: Vec<(usize, usize, u32, String)> = vec![];
    for c in RE_MARK.captures_iter(text) {
        let w = c.get(0).unwrap();
        marks.push((w.start(), w.end(), u32::from_str_radix(&c[1], 16).unwrap(), c[2].to_string()));
    }
    let pre = text[..marks.first().map_or(text.len(), |m| m.0)].to_string();
    for (i, (_, end, addr, name)) in marks.iter().enumerate() {
        let next = marks.get(i + 1).map_or(text.len(), |m| m.0);
        let chunk = &text[*end..next];
        if i + 1 == marks.len() && false {
            unreachable!()
        }
        match RE_CHUNK.captures(chunk) {
            Some(m) => funcs.push(Func {
                addr: *addr,
                name: name.clone(),
                raw: None,
                sig: m[1].to_string(),
                body: m.get(2).map_or(String::new(), |x| x.as_str().to_string()),
                rest: m[3].to_string(),
            }),
            None => funcs.push(Func {
                addr: *addr,
                name: name.clone(),
                raw: Some(chunk.to_string()),
                sig: String::new(),
                body: String::new(),
                rest: String::new(),
            }),
        }
    }
    (pre, funcs)
}

fn fix_preamble(pre: &str) -> String {
    let mut lines: Vec<&str> = pre.split('\n').collect();
    lines[0] = STATUS;
    let pre = lines.join("\n");
    let pre = if !pre.contains("#include \"autoport.h\"") {
        pre.replacen("#include \"dpl.h\"", "#include \"dpl.h\"\n#include \"autoport.h\"\n#include \"ps2_stub.h\"", 1)
    } else {
        pre
    };
    if !pre.contains("#include \"autoport_extra.h\"") {
        pre.replacen("#include \"autoport.h\"", "#include \"autoport.h\"\n#include \"autoport_extra.h\"", 1)
    } else {
        pre
    }
}

type Res = BTreeMap<u32, Result<String, String>>;

fn emit(m: &Model, pre: &str, funcs: &[Func], results: &Res, drafts: &HashMap<u32, String>, debug: bool)
        -> (String, Vec<(u32, usize, usize)>) {
    let mut buf = String::new();
    buf.push_str(pre.trim_end_matches('\n'));
    buf.push_str("\n\n");
    let mut nl = buf.matches('\n').count();
    let mut lines_of = vec![];
    for f in funcs {
        let mut chunk = format!("// 0x{:x} {}\n", f.addr, f.name);
        if let Some(raw) = &f.raw {
            chunk.push_str(raw.trim_start_matches('\n'));
            nl += chunk.matches('\n').count();
            buf.push_str(&chunk);
            continue;
        }
        let body = match &results[&f.addr] {
            Ok(b) => b.clone(),
            Err(why) => {
                let why_c = why.replace('\\', "/").replace('"', "'");
                let loc: String =
                    f.body.split('\n').filter(|l| l.starts_with("\t//")).map(|l| format!("{}\n", l)).collect();
                let mut b = format!("{}\tAUTOPORT_FAIL(\"{}\");", loc, why_c);
                if debug {
                    if let Some(d) = drafts.get(&f.addr) {
                        b.push_str(&format!("\n#if 0\n{}\n#endif", d));
                    }
                }
                if let Some(p) = m.ps2_only.get(&f.addr) {
                    b = format!("\tPS2_STUB(\"{}\");\n{}", p, b);
                }
                b
            }
        };
        let start = nl + 2;
        chunk.push_str(&format!("{}\n{}\n}}\n", f.sig, body));
        lines_of.push((f.addr, start, nl + chunk.matches('\n').count()));
        chunk.push_str(&f.rest);
        nl += chunk.matches('\n').count();
        buf.push_str(&chunk);
    }
    (buf, lines_of)
}

struct Env {
    root: String,
    pch: String,
    inc: String,
    work: String,
    use_cache: bool,
}

fn hash_str(s: &str) -> u64 {
    let mut h = std::collections::hash_map::DefaultHasher::new();
    s.hash(&mut h);
    h.finish()
}

/// clang -fsyntax-only on text; cached by (text, headers) hash: (rc, [(line, col, msg)], stderr tail).
fn compile_errors(env: &Env, text: &str, dir: &str, hdr_key: u64) -> (i32, Vec<(usize, usize, String)>, String) {
    let key = format!("{:016x}{:016x}", hash_str(text), hdr_key);
    let cpath = format!("{}/cache/{}/{}", env.work, &key[..2], key);
    if env.use_cache {
        if let Ok(c) = std::fs::read_to_string(&cpath) {
            return parse_errs(&c);
        }
    }
    static N: std::sync::atomic::AtomicUsize = std::sync::atomic::AtomicUsize::new(0);
    let tmp = format!("{}/.autoport_{}_{}.cpp", dir, std::process::id(),
                      N.fetch_add(1, std::sync::atomic::Ordering::Relaxed));
    std::fs::write(&tmp, text).unwrap();
    let out = Command::new("clang++")
        .args(["-std=gnu++17", "-fsyntax-only", "-ferror-limit=0", "-x", "c++", "-Werror=return-type",
               "-Werror=uninitialized", "-Werror=sometimes-uninitialized",
               "-Werror=tautological-constant-out-of-range-compare", "-include-pch", &env.pch, "-I", &env.inc, &tmp])
        .output()
        .expect("clang++");
    let _ = std::fs::remove_file(&tmp);
    let rc = out.status.code().unwrap_or(1);
    let stderr = String::from_utf8_lossy(&out.stderr).into_owned();
    let blob = format!("{}\n{}", rc, stderr);
    if env.use_cache {
        let _ = std::fs::create_dir_all(format!("{}/cache/{}", env.work, &key[..2]));
        let _ = std::fs::write(&cpath, &blob);
    }
    parse_errs(&blob)
}

fn parse_errs(blob: &str) -> (i32, Vec<(usize, usize, String)>, String) {
    let (rc, stderr) = blob.split_once('\n').unwrap_or((blob, ""));
    let ms: Vec<regex::Captures> = RE_ERR.captures_iter(stderr).collect();
    let mut errs = vec![];
    for (i, c) in ms.iter().enumerate() {
        let mut msg = c[3].to_string();
        if RE_NOMATCH.is_match(&msg) {
            // the one candidate's 'no known conversion from A to B for Nth argument' note, for fix_line
            let a = c.get(0).unwrap().end();
            let b = ms.get(i + 1).map_or(stderr.len(), |n| n.get(0).unwrap().start());
            let seg = &stderr[a..b];
            let mut notes: Vec<(String, String, String)> = vec![];
            for n in RE_NOTE_CONV.captures_iter(seg) {
                let t = (n[1].to_string(), n[2].to_string(), n[3].to_string());
                if !notes.contains(&t) {
                    notes.push(t);
                }
            }
            let others = RE_NOTE_REQ.find_iter(seg).count();
            if notes.len() == 1 && RE_NOTE_ANY.find_iter(seg).count() == 1 + others {
                let (x, y, n) = &notes[0];
                msg += &format!(" @@{}@@{}@@{}", n, x, y);
            }
        }
        errs.push((c[1].parse().unwrap(), c[2].parse().unwrap(), msg));
    }
    (rc.parse().unwrap_or(1), errs, stderr.to_string())
}

struct FileResult {
    rel: String,
    rep: Vec<(String, &'static str, String)>,
    state: String,
}

/// tidy.rs passes, fed from the model (autoport.py tidy_body).
fn tidy_body(m: &Model, body: &str, ctx: &Ctx, params: &[(String, String)], addr: u32) -> String {
    let mut ptr: BTreeMap<String, String> = BTreeMap::new();
    for (t, n) in params {
        let t = t.trim();
        let t = t.strip_prefix("const struct ").or_else(|| t.strip_prefix("struct ")).unwrap_or(t);
        if RE_PTR_T.is_match(t) {
            ptr.insert(n.clone(), t.to_string());
        }
    }
    for c in RE_PTR_DECL.captures_iter(body) {
        ptr.entry(c[2].to_string()).or_insert_with(|| format!("{} *", &c[1]));
    }
    let nodes: std::collections::HashSet<String> =
        ptr.iter().filter(|(_, t)| *t == "fixed_list_node_pointers *").map(|(n, _)| n.clone()).collect();
    let taken = |n: &str| {
        m.globals.contains(n) || m.funcs.contains(n) || m.types.contains(n) || m.typedef.contains_key(n)
            || ctx.cmethods.map_or(false, |cm| cm.contains_key(n))
    };
    let nonvirtual = |c: &str, meth: &str| {
        m.types.contains(c) && m.all_methods(c).map_or(false, |x| x.contains_key(meth)) && !m.is_virtual(c, meth)
    };
    tidy::tidy(body, ctx.cls.as_deref(), &ptr, &nonvirtual, &taken, &m.fixed_nodes, &nodes, m.stabs_names.get(&addr), &m.singletons)
}

static RE_PTR_T: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"^\w+ \*$").unwrap());
static RE_PTR_DECL: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"(?m)^  (\w+) \*(\w+);$").unwrap());

static RE_ANY_COMMENT: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"(?s)/\*.*?\*/|//[^\n]*").unwrap());

/// What agent.py check rejects never ships as 'ok': stub it with the reason. A constructor/destructor left with
/// no code gets the 'empty in original' note check asks for.
fn lint_result(m: &Model, a: u32, ctx: &Ctx, r: Result<String, String>, drafts: &mut HashMap<u32, String>)
    -> Result<String, String> {
    let b = match r {
        Ok(b) => b,
        e => return e,
    };
    let stripped = strip_strings(&b);
    let plain = RE_ANY_COMMENT.replace_all(&stripped, "");
    for (rx, why) in CHECK_LINTS.iter() {
        if rx.is_match(&plain) {
            drafts.insert(a, b);
            return Err(format!("{}{}", if m.hand.contains_key(&a) { "hand body: " } else { "" }, why));
        }
    }
    let ctor_dtor = ctx.cls.is_some()
        && (ctx.method == ctx.cls || ctx.method.as_deref().map_or(false, |x| x.starts_with('~')));
    if plain.trim().is_empty() && ctor_dtor {
        // all the PS2 code did was set vtables and call base/member ctors/dtors, which C++ does itself
        return Ok(format!("{}\n\t// empty in original once C++ sets the vtables and runs base/member constructors \
                           and destructors itself", b.trim_end()));
    }
    Ok(b)
}

fn translate_file(m: &Model, env: &Env, rel: &str, write: bool, outdir: Option<&str>, debug: bool, hdr_key: u64)
        -> FileResult {
    let path = format!("{}/src/{}", env.root, rel);
    let mut text = read_lossy(&path);
    let skip = |s: &str| FileResult { rel: rel.into(), rep: vec![], state: s.into() };
    if !text.starts_with("// STATUS: NOT STARTED") && !text.starts_with(STATUS) {
        return skip("skipped (hand-ported)");
    }
    let skel = format!("{}/skel/{}", env.work, rel);
    if text.starts_with("// STATUS: NOT STARTED") {
        if read_lossy(&skel) != text || !std::path::Path::new(&skel).exists() {
            let _ = std::fs::create_dir_all(std::path::Path::new(&skel).parent().unwrap());
            std::fs::write(&skel, &text).unwrap();
        }
    } else if std::path::Path::new(&skel).exists() {
        text = read_lossy(&skel);
    } else {
        return skip("skipped (autoported, no saved skeleton)");
    }
    let (pre, funcs) = parse_skeleton(&text);
    let pre = fix_preamble(&pre);
    let mut results: Res = BTreeMap::new();
    let mut drafts: HashMap<u32, String> = HashMap::new();
    let mut gdump: Vec<String> = vec![];
    let mut untidy: HashMap<u32, String> = HashMap::new();
    for f in funcs.iter().filter(|f| f.raw.is_none()) {
        let a = f.addr;
        let (cls, meth) = match RE_SIGCM.captures(&f.sig) {
            Some(c) => (Some(c[1].to_string()), Some(c[2].to_string())),
            None => (None, None),
        };
        let ret = RE_RET.replace_all(&f.sig, "").trim().to_string();
        let ctx = Ctx {
            cmethods: cls.as_deref().and_then(|c| m.all_methods(c)),
            cls,
            method: meth,
            skel_body: f.body.clone(),
            ret: if ret.is_empty() { "void".into() } else { ret },
            qname: f.name.clone(),
        };
        if let Some(h) = m.hand.get(&a) {
            results.insert(a, lint_result(m, a, &ctx, Ok(h.clone()), &mut drafts));
            continue;
        }
        if m.ps2_only.contains_key(&a) {
            results.insert(a, Err("PS2-only".into()));
            continue;
        }
        if let Some(v) = m.vu0_micro.get(&a).filter(|_| !m.vu0_redone.contains(&a)) {
            results.insert(a, Err(format!("VU0 microprogram {}", v)));
            continue;
        }
        let g = match m.ghidra.get(&a) {
            Some(g) => g,
            None => {
                results.insert(a, Err("Ghidra failed in round 8 and round 7".into()));
                continue;
            }
        };
        gdump.push(format!("@function {:x} (round {})\n{}", a, g.1, g.0));
        let vf0 = m.vf0w.get(&a).map(|x| x.as_str());
        if vf0 == Some("other") {
            results.insert(a, Err("VU0 reads vf0.w (1.0 on hardware, 0 in Ghidra)".into()));
            continue;
        }
        let params = skel_params(&f.sig);
        let mut draft = None;
        let r = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
            translate_body(m, &g.0, &params, &ctx, &mut draft)
        }))
        .unwrap_or_else(|_| Err("autoport error panic".into()));
        if let Some(d) = draft {
            drafts.insert(a, d);
        }
        let r = match (r, m.cvtw.get(&a)) {
            (Ok(b), Some(&n)) => Ok(fix_cvt(&b, n)),
            (r, _) => r,
        };
        let r = match r {
            // vdiv/vrsqrt Q, vf0w, x: Ghidra prints 0.0 / x for 1.0 / x
            Ok(b) if vf0 == Some("div") => Ok(RE_ZERO_DIV.replace_all(&b, "${1}1.0f / ").into_owned()),
            r => r,
        };
        let r = match r {
            Ok(b) => {
                let t = tidy_body(m, &b, &ctx, &params, a);
                if t != b {
                    untidy.insert(a, b);
                }
                Ok(t)
            }
            e => e,
        };
        let r = lint_result(m, a, &ctx, r, &mut drafts);
        if r.is_err() {
            untidy.remove(&a);
        }
        results.insert(a, r);
    }
    let dir = std::path::Path::new(&path).parent().unwrap().to_str().unwrap().to_string();
    let (mut out, mut rc, mut stderr) = (String::new(), 1, String::new());
    let mut nfix: HashMap<u32, u32> = HashMap::new();
    let mut errlines: Vec<String> = vec![];
    // rounds 0..59 may fix a line; the last 20 only stub, so a file always ends compiling
    for rnd in 0..80 {
        let (o, lines_of) = emit(m, &pre, &funcs, &results, &drafts, debug);
        out = o;
        let (r, errs, se) = compile_errors(env, &out, &dir, hdr_key);
        rc = r;
        stderr = se;
        if rc == 0 {
            break;
        }
        let mut hit = false;
        let mut fixed: std::collections::HashSet<u32> = Default::default();
        let olines: Vec<&str> = out.split('\n').collect();
        for (ln, col, msg) in &errs {
            for &(a, s, e) in &lines_of {
                if !(s <= *ln && *ln <= e) || fixed.contains(&a) {
                    continue;
                }
                if let Some(b) = untidy.remove(&a) {
                    results.insert(a, Ok(b)); // a readability pass broke it: plain body
                    fixed.insert(a);
                    hit = true;
                    continue;
                }
                if let Some(Ok(body)) = results.get(&a).filter(|_| !m.hand.contains_key(&a)) {
                    let mut bl: Vec<String> = body.split('\n').map(|x| x.to_string()).collect();
                    let k = *ln as isize - s as isize - 1;
                    let nl = if k >= 0 && (k as usize) < bl.len() && *nfix.get(&a).unwrap_or(&0) < 40 && rnd < 60 {
                        let r = fix_line(m, &bl[k as usize], *col, msg);
                        if std::env::var("AUTOPORT_FIXDEBUG").is_ok() {
                            eprintln!("FIX {:x} col {} msg {}\n  in : {}\n  out: {:?}", a, col, msg, bl[k as usize], r);
                        }
                        r
                    } else {
                        None
                    };
                    if let Some(nl) = nl {
                        if nl != bl[k as usize] {
                            bl[k as usize] = nl;
                            results.insert(a, Ok(bl.join("\n")));
                            *nfix.entry(a).or_insert(0) += 1;
                            fixed.insert(a);
                            hit = true;
                            break;
                        }
                    }
                }
                if let Some(Ok(body)) = results.get(&a) {
                    drafts.insert(a, body.clone());
                    if debug {
                        let l = olines.get(ln - 1).map_or("", |x| x.trim());
                        errlines.push(format!("{:x}\t{}\t{}", a, msg, l.chars().take(200).collect::<String>()));
                    }
                    let short: String = msg.split(" @@").next().unwrap().chars().take(150).collect();
                    results.insert(a, Err(format!("{}compile: {}", if m.hand.contains_key(&a) { "hand body: " } else { "" }, short)));
                    hit = true;
                }
            }
        }
        if !hit {
            break;
        }
    }
    if let Some(od) = outdir {
        let op = format!("{}/{}", od, rel);
        let _ = std::fs::create_dir_all(std::path::Path::new(&op).parent().unwrap());
        std::fs::write(&op, &out).unwrap();
    }
    if write {
        // debug drafts ('#if 0' blocks) go to --out only, never into src/
        let clean = if debug { emit(m, &pre, &funcs, &results, &drafts, false).0 } else { out.clone() };
        std::fs::write(&path, &clean).unwrap();
        let gp = format!("{}/ghidra/{}.c", env.work, rel);
        let _ = std::fs::create_dir_all(std::path::Path::new(&gp).parent().unwrap());
        std::fs::write(&gp, gdump.join("\n")).unwrap();
    }
    if debug && !errlines.is_empty() {
        use std::io::Write;
        let mut f = std::fs::OpenOptions::new().create(true).append(true)
            .open(format!("{}/errlines.tsv", env.work)).unwrap();
        for l in errlines {
            writeln!(f, "{}", l).unwrap();
        }
    }
    let rep = results
        .iter()
        .map(|(a, r)| match r {
            Ok(_) => (format!("{:x}", a), "ok", if m.hand.contains_key(a) { "hand".into() } else { String::new() }),
            Err(w) => (format!("{:x}", a), "stub", w.clone()),
        })
        .collect();
    let state = if rc == 0 {
        "compiles".to_string()
    } else {
        let t: String = stderr.chars().rev().take(300).collect::<Vec<_>>().into_iter().rev().collect();
        format!("DOES NOT COMPILE: {}", t.replace('\n', " | "))
    };
    FileResult { rel: rel.into(), rep, state }
}

fn ensure_pch(root: &str) -> String {
    let inc = format!("{}/port/include", root);
    let pch = format!("{}/port/build/pch.pch", root);
    let mt = |p: &str| std::fs::metadata(p).and_then(|m| m.modified()).ok();
    let newest = ["pch.h", "dpl.h", "ghidra_helpers.h"].iter().filter_map(|f| mt(&format!("{}/{}", inc, f))).max();
    if mt(&pch).is_none() || mt(&pch) < newest {
        let _ = std::fs::create_dir_all(format!("{}/port/build", root));
        let st = Command::new("clang++")
            .args(["-std=gnu++17", "-x", "c++-header", "-w", "-I", &inc, &format!("{}/pch.h", inc), "-o", &pch])
            .status()
            .expect("clang++");
        assert!(st.success(), "pch build failed");
    }
    pch
}

fn game_files(root: &str) -> Vec<(String, String)> {
    let mut seen = std::collections::HashSet::new();
    let mut out = vec![];
    for r in rows(&format!("{}/triage_files.csv", crate::util::round_dir(root)), b',') {
        let f = normpath(&r["file"]);
        if ["auto", "vecmath", "manual", "broken"].contains(&r["bucket"].as_str())
            && !seen.contains(&f)
            && std::path::Path::new(&format!("{}/src/{}", root, f)).exists()
        {
            seen.insert(f.clone());
            out.push((f, r["bucket"].clone()));
        }
    }
    // engine / platform files and game headers (gen_port_headers.py)
    let p = format!("{}/port/extra_files.tsv", root);
    if std::path::Path::new(&p).exists() {
        for r in rows(&p, b'\t') {
            let f = normpath(&r["file"]);
            if !seen.contains(&f) && std::path::Path::new(&format!("{}/src/{}", root, f)).exists() {
                seen.insert(f.clone());
                out.push((f, r["bucket"].clone()));
            }
        }
    }
    out
}

fn stats(rep_path: &str) {
    let rs = rows(rep_path, b'\t');
    let mut by: HashMap<(String, String), usize> = HashMap::new();
    for r in &rs {
        *by.entry((r["bucket"].clone(), r["status"].clone())).or_insert(0) += 1;
    }
    let g = |b: &str, s: &str| *by.get(&(b.to_string(), s.to_string())).unwrap_or(&0);
    println!("bucket      ok    stub");
    for b in ["auto", "vecmath", "manual", "broken"] {
        println!("{:8} {:6} {:6}", b, g(b, "ok"), g(b, "stub"));
    }
    let tot = |s: &str| by.iter().filter(|((_, x), _)| x == s).map(|(_, v)| v).sum::<usize>();
    println!("total    {:6} {:6}", tot("ok"), tot("stub"));
    let q = Regex::new(r"'[^']*'").unwrap();
    let mut order: Vec<(String, usize)> = vec![];
    for r in rs.iter().filter(|r| r["status"] == "stub") {
        let w: String = q.replace_all(&r["reason"], "'X'").chars().take(90).collect();
        match order.iter_mut().find(|x| x.0 == w) {
            Some(x) => x.1 += 1,
            None => order.push((w, 1)),
        }
    }
    order.sort_by(|a, b| b.1.cmp(&a.1));
    println!("\ntop stub reasons:");
    for (w, n) in order.iter().take(30) {
        println!("{:6}  {}", n, w);
    }
    let bad: std::collections::HashSet<&String> =
        rs.iter().filter(|r| !r["file_state"].starts_with("compiles")).map(|r| &r["file"]).collect();
    println!("\nfiles not compiling: {}", bad.len());
}

fn main() {
    let exe = std::env::current_exe().unwrap();
    // tools/autoport-rs/target/release/autoport -> decomp/
    let root = std::env::var("AUTOPORT_ROOT").unwrap_or_else(|_| {
        exe.ancestors().nth(5).unwrap().to_str().unwrap().to_string()
    });
    let args: Vec<String> = std::env::args().skip(1).collect();
    let cmd = args.first().cloned().unwrap_or_default();
    let (mut files, mut all, mut dry, mut out, mut jobs, mut cache) = (vec![], false, false, None, 0usize, true);
    let mut i = 1;
    while i < args.len() {
        match args[i].as_str() {
            "--all" => all = true,
            "--dry-run" => dry = true,
            "--no-cache" => cache = false,
            "--out" => {
                i += 1;
                out = Some(args[i].clone())
            }
            "-j" => {
                i += 1;
                jobs = args[i].parse().unwrap()
            }
            f => files.push(normpath(f)),
        }
        i += 1;
    }
    let work = format!("{}/work/autoport", root);
    let rep_path = format!("{}/report.tsv", work);
    if cmd == "stats" {
        return stats(&rep_path);
    }
    if cmd != "translate" {
        eprintln!("usage: autoport translate [FILE...|--all] [--dry-run] [--out DIR] [-j N] [--no-cache] | stats");
        std::process::exit(2);
    }
    if jobs > 0 {
        rayon::ThreadPoolBuilder::new().num_threads(jobs).build_global().unwrap();
    }
    let t0 = std::time::Instant::now();
    let m = Model::load(&root);
    eprintln!("model loaded in {:.2}s", t0.elapsed().as_secs_f64());
    let pch = ensure_pch(&root);
    let inc = format!("{}/port/include", root);
    let mut hk = std::collections::hash_map::DefaultHasher::new();
    // every header of port/include (one may include another: vu0_math.h from autoport_extra.h)
    let mut hdrs: Vec<String> = std::fs::read_dir(&inc).unwrap().filter_map(|e| e.ok())
        .map(|e| e.file_name().to_string_lossy().into_owned()).filter(|n| n.ends_with(".h")).collect();
    hdrs.sort();
    for f in hdrs {
        f.hash(&mut hk);
        read_lossy(&format!("{}/{}", inc, f)).hash(&mut hk);
    }
    let hdr_key = hk.finish();
    let env = Env { root: root.clone(), pch, inc, work: work.clone(), use_cache: cache };
    let debug = std::env::var("AUTOPORT_DEBUG").map_or(false, |v| !v.is_empty());
    let buckets: HashMap<String, String> = game_files(&root).into_iter().collect();
    let files: Vec<String> = if all { game_files(&root).into_iter().map(|x| x.0).collect() } else { files };
    let _ = std::fs::create_dir_all(&work);
    // largest files first: better load balance
    let mut order: Vec<(usize, String)> = files
        .iter()
        .map(|f| (std::fs::metadata(format!("{}/src/{}", root, f)).map_or(0, |m| m.len() as usize), f.clone()))
        .collect();
    order.sort_by(|a, b| b.0.cmp(&a.0));
    let res: Vec<FileResult> = order
        .par_iter()
        .map(|(_, f)| translate_file(&m, &env, f, !dry, out.as_deref(), debug, hdr_key))
        .collect();
    let mut res: BTreeMap<String, FileResult> = res.into_iter().map(|r| (r.rel.clone(), r)).collect();
    eprintln!("translated {} files in {:.2}s", res.len(), t0.elapsed().as_secs_f64());
    let mut old: BTreeMap<(String, String), Vec<String>> = BTreeMap::new();
    if std::path::Path::new(&rep_path).exists() {
        for r in rows(&rep_path, b'\t') {
            old.insert(
                (r["file"].clone(), r["addr"].clone()),
                ["file", "bucket", "addr", "status", "reason", "file_state"].iter().map(|k| r[*k].clone()).collect(),
            );
        }
    }
    for f in &files {
        let r = res.remove(f).unwrap();
        old.retain(|k, _| k.0 != r.rel);
        for (addr, status, why) in &r.rep {
            old.insert(
                (r.rel.clone(), addr.clone()),
                vec![r.rel.clone(), buckets.get(&r.rel).cloned().unwrap_or_default(), addr.clone(),
                     status.to_string(), why.clone(), r.state.clone()],
            );
        }
        if r.rep.is_empty() || !r.state.starts_with("compiles") {
            println!("{}: {}", r.rel, r.state);
        }
        if dry {
            for (addr, status, why) in &r.rep {
                println!("{}\t{}\t{}\t{}", r.rel, addr, status, why);
            }
        }
    }
    if !dry {
        let mut s = String::from("file\tbucket\taddr\tstatus\treason\tfile_state\r\n");
        for v in old.values() {
            s.push_str(&v.iter().map(|x| csv_field(x)).collect::<Vec<_>>().join("\t"));
            s.push_str("\r\n");
        }
        std::fs::write(&rep_path, s).unwrap();
        stats(&rep_path);
    }
}
