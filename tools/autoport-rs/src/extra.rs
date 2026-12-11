//! The stub-cause rules (autoport.py: rw_hoisted_vtables, retype_locals, rw_inline_new, rw_pieces, rw_str_args,
//! rw_ps2_offsets, rw_in_regs, onefield). Python lookarounds become explicit checks with Python's scan order.
use crate::model::Model;
use crate::rules::{arg_end, postfix_start, Ctx};
use crate::util::*;
use regex::{Captures, Regex};
use std::collections::HashMap;
use std::sync::LazyLock;

macro_rules! rx {
    ($name:ident, $re:expr) => {
        static $name: LazyLock<Regex> = LazyLock::new(|| Regex::new($re).unwrap());
    };
}

fn is_w(c: char) -> bool {
    c.is_alphanumeric() || c == '_'
}

fn next_char_at(s: &str, i: usize) -> Option<char> {
    s.get(i..).and_then(|x| x.chars().next())
}

fn step(s: &str, i: usize) -> usize {
    i + next_char_at(s, i).map_or(1, |c| c.len_utf8())
}

/// Python finditer of a pattern with lookarounds: `ok(s, captures)` stands for them. A rejected start is retried one
/// character later (what the backtracking engine does when every match at a start fails its assertion).
pub fn find_all<'t>(re: &Regex, s: &'t str, ok: &dyn Fn(&str, &Captures) -> bool) -> Vec<Captures<'t>> {
    let mut out = vec![];
    let mut pos = 0;
    while pos <= s.len() {
        let c = match re.captures_at(s, pos) {
            Some(c) => c,
            None => break,
        };
        let w = c.get(0).unwrap();
        if ok(s, &c) {
            pos = if w.end() > w.start() { w.end() } else { step(s, w.end()) };
            out.push(c);
        } else {
            pos = step(s, w.start());
        }
    }
    out
}

/// re.sub with lookarounds (see find_all).
fn sub_all(re: &Regex, s: &str, ok: &dyn Fn(&str, &Captures) -> bool, rep: &dyn Fn(&Captures) -> String) -> String {
    let mut out = String::with_capacity(s.len());
    let mut last = 0;
    for c in find_all(re, s, ok) {
        let w = c.get(0).unwrap();
        out.push_str(&s[last..w.start()]);
        out.push_str(&rep(&c));
        last = w.end();
    }
    out.push_str(&s[last..]);
    out
}

/// char before match start not in [\w.>] (Python `(?<![\w.>])`).
fn lb_not_wdotgt(s: &str, c: &Captures) -> bool {
    prev_char(s, c.get(0).unwrap().start()).map_or(true, |ch| !is_w(ch) && ch != '.' && ch != '>')
}

/// `(?<![\w.>]){v}\s*=(?!=)` occurrences.
fn count_assign(s: &str, v: &str) -> usize {
    let re = Regex::new(&format!(r"{}\s*=", regex::escape(v))).unwrap();
    find_all(&re, s, &|s, c| lb_not_wdotgt(s, c) && next_char_at(s, c.get(0).unwrap().end()) != Some('=')).len()
}

/// `(?<![\w.>]){v}\s*(?:[-+]|\[|\+\+|--)` present.
fn has_arith(s: &str, v: &str) -> bool {
    let re = Regex::new(&format!(r"{}\s*(?:[-+]|\[|\+\+|--)", regex::escape(v))).unwrap();
    !find_all(&re, s, &lb_not_wdotgt).is_empty()
}

fn pyint0(s: &str) -> i64 {
    match s.strip_prefix("0x") {
        Some(h) => i64::from_str_radix(h, 16).unwrap_or(0),
        None => s.parse().unwrap_or(0),
    }
}

// ---------------------------------------------------------------------------------------- hoisted vtable loads
rx!(
    RE_HOIST,
    r"(?m)^(\s*)(\w+) = \*\(int \*\)(\w+|this->\w+|(?:_7hamster_g_aSingletons|hamster::g_aSingletons)\[\w+\]);$"
);
rx!(RE_W_FULL, r"^\w+$");

pub fn rw_hoisted_vtables(s: &str) -> String {
    // the match positions are taken on the original text and used on the rewritten one, as autoport.py does
    let ms: Vec<(usize, String, String)> =
        RE_HOIST.captures_iter(s).map(|c| (c.get(0).unwrap().end(), c[2].to_string(), c[3].to_string())).collect();
    let mut s = s.to_string();
    for (end, v, g) in ms {
        if count_assign(&s, &v) != 1 {
            continue;
        }
        let tail = sl(&s, end as isize, s.len() as isize).to_string();
        if RE_W_FULL.is_match(&g) && count_assign(&tail, &g) > 0 {
            continue;
        }
        if !RE_W_FULL.is_match(&g) && !g.contains("g_aSingletons") {
            continue;
        }
        let use_ = Regex::new(&format!(r"\((\s*{} \+ (0x[0-9a-f]+|\d+))\)", regex::escape(&v))).unwrap();
        if use_.is_match(&tail) {
            let t2 = use_.replace_all(&tail, |c: &Captures| format!("(*(int *){} + {})", g, &c[2])).into_owned();
            let head = sl(&s, 0, end as isize).to_string();
            s = head + &t2;
        }
    }
    s
}

// ---------------------------------------------------------------------------------------- retype locals
rx!(RE_SKEL_PTR, r"^\t// (?:struct |class )?([\w:]+) \*(\w+);$");
rx!(RE_RETYPE, r"(?m)^  (?:int|uint|undefined4|void) \*(\w+);$");

pub fn retype_locals(m: &Model, body: &str, ctx: &Ctx) -> String {
    let mut real: HashMap<String, Vec<String>> = HashMap::new();
    for l in ctx.skel_body.split('\n') {
        if let Some(c) = RE_SKEL_PTR.captures(l) {
            let t = m.orig2port.get(&c[1]).cloned().unwrap_or_else(|| flat(&c[1]));
            let e = real.entry(c[2].to_string()).or_default();
            if !e.contains(&t) {
                e.push(t);
            }
        }
    }
    let arith = |n: &str| -> bool {
        let b = body.replace(&format!("*{} + ", n), "VTLOAD ").replace(&format!("(int){} + (int)*(short *)", n), "THISADJ ");
        let b = Regex::new(&format!(r"(?m)^  [\w ]+ \*{};$", regex::escape(n))).unwrap().replace_all(&b, "").into_owned();
        let en = regex::escape(n);
        has_arith(&b, n)
            || Regex::new(&format!(r"(?:\+\+|--|\*)\s*{en}\b|\*\s*\(\s*\w+\s*\*\)\s*{en}\b")).unwrap().is_match(&b)
    };
    RE_RETYPE
        .replace_all(body, |c: &Captures| {
            let n = &c[1];
            match real.get(n) {
                Some(t) if t.len() == 1 && m.types.contains(&t[0]) && !arith(n) => format!("  {} *{};", t[0], n),
                _ => c[0].to_string(),
            }
        })
        .into_owned()
}

// ---------------------------------------------------------------------------------------- inline new
rx!(
    RE_VPTR_STORE,
    r"(?m)^(\s*)(?:\*(\w+)|(\w+)\[(\d+|0x[0-9a-f]+)\]|\*\(__vtbl_ptr_type \*\*\)\(\(int\)(\w+) \+ (\d+|0x[0-9a-f]+)\)) = ([\w:<>, ]+?)_virtual_table;$"
);
rx!(RE_CREATOR, r"Creator<\s*([\w:]+)\s*[,>]");
rx!(RE_RETURN_VAR, r"(?m)^\s*return (\w+);$");
rx!(RE_BNEW, r"__builtin_new\((0x[0-9a-f]+|\d+)\)");

struct Store {
    m: Option<(usize, String, String, bool)>, // (start, whole, indent, P[k] form)
    off: i64,
    cls: String,
}

pub fn rw_inline_new(m: &Model, body: &str, ctx: &Ctx) -> String {
    let mut stores: Vec<(String, Vec<Store>)> = vec![];
    for c in RE_VPTR_STORE.captures_iter(body) {
        let pv = c.get(2).or_else(|| c.get(3)).or_else(|| c.get(5)).unwrap().as_str().to_string();
        let off = if c.get(2).is_some() {
            0
        } else if c.get(3).is_some() {
            pyint0(&c[4]) * 4
        } else {
            pyint0(&c[6])
        };
        let t = c[7].trim();
        let cls = m.orig2port.get(t).cloned().unwrap_or_else(|| flat(t));
        let st = Store {
            m: Some((c.get(0).unwrap().start(), c[0].to_string(), c[1].to_string(), c.get(3).is_some())),
            off,
            cls,
        };
        match stores.iter_mut().find(|x| x.0 == pv) {
            Some(x) => x.1.push(st),
            None => stores.push((pv, vec![st])),
        }
    }
    if stores.is_empty() {
        if let Some(cm) = RE_CREATOR.captures(&ctx.qname) {
            let rv: Vec<String> = RE_RETURN_VAR.captures_iter(body).map(|c| c[1].to_string()).collect();
            let cls = m.orig2port.get(&cm[1]).cloned().unwrap_or_else(|| flat(&cm[1]));
            if !rv.is_empty() && rv.iter().all(|x| *x == rv[0]) && m.layout.contains_key(&cls) {
                stores.push((rv[0].clone(), vec![Store { m: None, off: 0, cls }]));
            }
        }
    }
    let mut body = body.to_string();
    for (pv, lst) in &stores {
        if lst.len() != 1 {
            continue;
        }
        let st = &lst[0];
        let cls = &st.cls;
        let l = match m.layout.get(cls) {
            Some(l) => l,
            None => continue,
        };
        let epv = regex::escape(pv);
        let dm = Regex::new(&format!(r"(?m)^  (uint32_t|uint|undefined4|uint32|void|int|u?int32_t) \*{};$", epv))
            .unwrap()
            .captures(&body)
            .map(|c| (c[0].to_string(), c[1].to_string()));
        let am = Regex::new(&format!(r"(?m)^(\s*){} = (.*\b(\w+)\(.*\));$", epv))
            .unwrap()
            .captures(&body)
            .map(|c| (c.get(0).unwrap().start(), c[0].to_string(), c[1].to_string(), c[2].to_string(), c[3].to_string()));
        let (dm, am) = match (dm, am) {
            (Some(d), Some(a)) => (d, a),
            _ => continue,
        };
        if st.m.as_ref().map_or(false, |x| am.0 > x.0) || l.odd {
            continue;
        }
        let n = RE_BNEW.captures(&am.3).map(|c| pyint0(&c[1]));
        if let Some(n) = n {
            if n != l.size {
                continue;
            }
        } else if st.off != 0 || am.4 == "__builtin_new" {
            continue;
        }
        if st.m.as_ref().map_or(false, |x| x.3) && (dm.1 == "void" || dm.1 == "int") {
            continue;
        }
        if count_assign(&body, pv) != 1 {
            continue;
        }
        let mut b = body.replacen(&am.1, &format!("{}{} = ({} *)({});", am.2, pv, cls, am.3), 1);
        b = b.replacen(&dm.0, &format!("  {} *{};", cls, pv), 1);
        if let Some(x) = &st.m {
            b = b.replacen(&x.1, &format!("{}new ((void *)({})) {};", x.2, pv, cls), 1);
        }
        if dm.1 != "void" && dm.1 != "int" {
            let r1 = Regex::new(&format!(r"{}\[(\d+|0x[0-9a-f]+)\]", epv)).unwrap();
            b = sub_all(&r1, &b, &lb_not_wdotgt, &|u| format!("*(uint32_t *)((int){} + {})", pv, pyint0(&u[1]) * 4));
            let r2 = Regex::new(&format!(r"\(\s*{} \+ (\d+|0x[0-9a-f]+)\)", epv)).unwrap();
            b = r2.replace_all(&b, |u: &Captures| format!("((int){} + {})", pv, pyint0(&u[1]) * 4)).into_owned();
        }
        let chk = Regex::new(&format!(r"(?m)^  {} \*{};$", regex::escape(cls), epv)).unwrap().replace_all(&b, "").into_owned();
        let chk = chk.replace(&format!("(int){} + ", pv), "");
        if has_arith(&chk, pv) || Regex::new(&format!(r"\*\s*{}\b", epv)).unwrap().is_match(&chk) {
            continue;
        }
        body = b;
    }
    body
}

// ---------------------------------------------------------------------------------------- 128-bit pieces
rx!(RE_PC_DECL, r"(?m)^(  )(?:undefined\d?|uint8_t) (auVar\d+) ?\[16\];$");
rx!(RE_PC_CAST, r"\((?:undefined\d?|uint8_t)\s+\[16\]\)");
rx!(RE_PC_F4, r"\(float\s+\[4\]\)");
rx!(RE_PC_F4_NEXT, r"^\(?\s*auVar");
rx!(RE_PC_W, r"(\s*)([A-Za-z_][\w.\[\]]*(?:->\w+)*)\._(\d+)_(\d+)_\s*=");
rx!(RE_PC_R, r"\._(\d+)_(\d+)_");

pub fn rw_pieces(s: &str) -> String {
    let s = RE_PC_DECL.replace_all(s, "${1}unsigned __int128 ${2};").into_owned();
    let s = RE_PC_CAST.replace_all(&s, "(unsigned __int128)").into_owned();
    let s = sub_all(&RE_PC_F4, &s, &|s, c| RE_PC_F4_NEXT.is_match(&s[c.get(0).unwrap().end()..]), &|_| "(long128)".into());
    // writes: a statement 'X._o_n_ = rhs;' (at a line start or after ; { })
    let semi = s.replace(';', ",");
    let mut out = String::with_capacity(s.len());
    let (mut pos, mut cur) = (0usize, 0usize);
    loop {
        let found = find_all_from(&RE_PC_W, &s, cur, &|s, c| {
            let w = c.get(0).unwrap();
            let start_ok = w.start() == 0 || matches!(prev_char(s, w.start()), Some('\n' | ';' | '{' | '}'));
            start_ok && next_char_at(s, w.end()) != Some('=')
        });
        let c = match found {
            Some(c) => c,
            None => break,
        };
        let w = c.get(0).unwrap();
        let mut mend = w.end();
        while next_char_at(&s, mend).map_or(false, |ch| ch.is_whitespace()) {
            mend = step(&s, mend);
        }
        let e = arg_end(&semi, mend);
        if e >= s.len() || s.as_bytes()[e] != b';' {
            cur = mend;
            continue;
        }
        out.push_str(&s[pos..w.start()]);
        out.push_str(&format!("{}AP_LNSET<{},{}>({}, {})", &c[1], &c[3], &c[4], &c[2], s[mend..e].trim()));
        pos = e;
        cur = e;
    }
    out.push_str(&s[pos..]);
    let s = out;
    // reads
    let mut out = String::with_capacity(s.len());
    let mut pos = 0usize;
    for c in find_all(&RE_PC_R, &s, &|s, c| !next_char_at(s, c.get(0).unwrap().end()).map_or(false, is_w)) {
        let w = c.get(0).unwrap();
        if w.start() < pos {
            continue;
        }
        let b = postfix_start(&s, w.start());
        if b < pos || b == w.start() {
            continue;
        }
        out.push_str(&s[pos..b]);
        out.push_str(&format!("AP_LN<{},{}>({})", &c[1], &c[2], &s[b..w.start()]));
        pos = w.end();
    }
    out.push_str(&s[pos..]);
    out
}

/// The first match at or after `from` passing `ok` (Python pattern.search(s, pos) with lookarounds).
fn find_all_from<'t>(re: &Regex, s: &'t str, from: usize, ok: &dyn Fn(&str, &Captures) -> bool) -> Option<Captures<'t>> {
    let mut pos = from;
    while pos <= s.len() {
        let c = re.captures_at(s, pos)?;
        if ok(s, &c) {
            return Some(c);
        }
        pos = step(s, c.get(0).unwrap().start());
    }
    None
}

// ---------------------------------------------------------------------------------------- C string arguments
const STR_ARGS: &[(&str, &[usize])] = &[
    ("sprintf", &[1]),
    ("printf", &[0]),
    ("fprintf", &[1]),
    ("sscanf", &[0, 1]),
    ("strcmp", &[0, 1]),
    ("strcasecmp", &[0, 1]),
    ("strncmp", &[0, 1]),
    ("strncasecmp", &[0, 1]),
    ("strcpy", &[1]),
    ("strncpy", &[1]),
    ("strcat", &[1]),
    ("strstr", &[1]),
    ("strchr", &[0]),
    ("strlen", &[0]),
];
rx!(
    RE_STRFN,
    r"(sprintf|printf|fprintf|sscanf|strcmp|strcasecmp|strncmp|strncasecmp|strcpy|strncpy|strcat|strstr|strchr|strlen)\("
);
rx!(RE_ADDR58, r"^0x[0-9a-f]{5,8}$");
rx!(RE_PRINTABLE_LIT, r#"^\(char \*\)"(?:[ -~]|\\\d{3})*"$"#);

fn odd_escape(lit: &str) -> bool {
    // \\(?!011|012|015)\d{3}
    let b = lit.as_bytes();
    (0..b.len()).any(|i| {
        b[i] == b'\\'
            && b.len() >= i + 4
            && b[i + 1..i + 4].iter().all(|c| c.is_ascii_digit())
            && !matches!(&b[i + 1..i + 4], b"011" | b"012" | b"015")
    })
}

pub fn rw_str_args(m: &Model, s: &str) -> String {
    let mut out = String::with_capacity(s.len());
    let mut pos = 0usize;
    let hits = find_all(&RE_STRFN, s, &|s, c| {
        prev_char(s, c.get(0).unwrap().start()).map_or(true, |ch| !is_w(ch) && !".>:".contains(ch))
    });
    for c in hits {
        let w = c.get(0).unwrap();
        if w.start() < pos {
            continue;
        }
        let p = w.end() - 1;
        let e = match_paren(s, p);
        if e < 0 {
            continue;
        }
        let e = e as usize;
        let idx = STR_ARGS.iter().find(|x| x.0 == &c[1]).unwrap().1;
        let args = split_args(&s[p + 1..e], false);
        let mut changed = false;
        let mut new = vec![];
        for (i, a) in args.iter().enumerate() {
            let a2 = a.trim();
            let mut a = a.clone();
            if idx.contains(&i) && RE_ADDR58.is_match(a2) {
                if let Some(lit) = hex(a2).and_then(|x| m.elf.string_at(x)) {
                    if RE_PRINTABLE_LIT.is_match(&lit) && lit != "(char *)\"\"" && !odd_escape(&lit) {
                        a = a.replace(a2, &lit);
                        changed = true;
                    }
                }
            }
            new.push(a);
        }
        if changed {
            out.push_str(&s[pos..p + 1]);
            out.push_str(&new.join(","));
            pos = e;
        }
    }
    out.push_str(&s[pos..]);
    out
}

// ---------------------------------------------------------------------------------------- null literals
rx!(RE_NULLP, r"\((?:int|uint|undefined4|void) \*\)\s*0x0\b");
rx!(RE_EMPTY0, r"\((\w+)\)\s*0x0\b");

pub fn rw_null_literals(m: &Model, s: &str) -> String {
    let s = sub_all(&RE_NULLP, s, &|s, c| next_char_at(s, c.get(0).unwrap().end()) != Some('.'), &|_| "0".into());
    RE_EMPTY0
        .replace_all(&s, |c: &Captures| if m.is_empty(&c[1]) { format!("{}()", &c[1]) } else { c[0].to_string() })
        .into_owned()
}

// ---------------------------------------------------------------------------------------- raw PS2 offsets
rx!(RE_PSDEREF, r"\*\(\s*([A-Za-z_][\w ]*?)\s*(\**)\s*\)\s*\(\s*\(int\)");
rx!(RE_PSADDR, r"\(\s*([A-Za-z_][\w ]*?)\s*(\*+)\s*\)\s*\(\s*\(int\)");
rx!(RE_FIELD_ADDR, r"&\s*(\w+)->field\d*_0x([0-9a-f]+)\b");
rx!(RE_FIELD_NEXT, r"^\s*[\[.]");
rx!(RE_FIELD_ANON, r"(\w+)->field\d+_0x([0-9a-f]+)\b");
rx!(RE_ZERO_STORE, r"^\s*=\s*(?:0|0x0)\s*;");
const WORD4: &[&str] = &["undefined4", "int", "uint", "unsigned int", "uint32", "int32", "uint32_t", "int32_t"];
rx!(RE_PS_OPEN, r"\(\s*\(int\)$");
rx!(RE_PS_INNER, r"(?s)^\s*\(int\)\s*(.+?)\s*\+\s*(0x[0-9a-f]+|\d+)\s*$");
rx!(RE_ENV_T, r"^(?:struct |class )?([\w:]+) \*$");
rx!(RE_ENV_DECL, r"(?m)^  (?:struct |class )?([A-Za-z_][\w:]*) \*(\w+);$");
rx!(RE_CH_STRIP, r"[()\s]");
rx!(RE_CH_SINGLE, r"^(_7hamster_g_aSingletons|hamster::g_aSingletons)\[(0x[0-9a-f]+|\d+)\]$");
rx!(RE_CH_CHAIN, r"^(&?)(\w+)((?:(?:->|\.)\w+)*)$");
rx!(RE_CH_MEM, r"(?:->|\.)(\w+)");
rx!(RE_KW_AGG, r"\b(struct|class|union)\b");
rx!(RE_KW_SCC, r"\b(struct|class|const)\b");
rx!(RE_WS, r"\s+");

fn ptr_env(m: &Model, s: &str, skel: &[(String, String)], ctx: &Ctx) -> HashMap<String, String> {
    let mut env = HashMap::new();
    if let Some(c) = &ctx.cls {
        env.insert("this".to_string(), c.clone());
    }
    for (t, n) in skel {
        if let Some(c) = RE_ENV_T.captures(t.trim()) {
            if !n.is_empty() && m.layout.contains_key(&c[1]) {
                env.insert(n.clone(), c[1].to_string());
            }
        }
    }
    for c in RE_ENV_DECL.captures_iter(s) {
        if m.layout.contains_key(&c[1]) {
            env.insert(c[2].to_string(), c[1].to_string());
        }
    }
    env
}

fn chain_offset(m: &Model, base: &str, env: &HashMap<String, String>) -> Option<(String, String, i64)> {
    let b = RE_CH_STRIP.replace_all(base, "");
    if let Some(g) = RE_CH_SINGLE.captures(&b) {
        if let Some(cls) = m.singleton.get(&(pyint0(&g[2]) as u32)) {
            if m.layout.contains_key(cls) {
                return Some((format!("(({} *)({}[{}]))", cls, &g[1], &g[2]), cls.clone(), 0));
            }
        }
    }
    let c = RE_CH_CHAIN.captures(&b)?;
    let root = c[2].to_string();
    let mut cls = env.get(&root)?.clone();
    let amp = !c[1].is_empty();
    let members: Vec<String> = RE_CH_MEM.captures_iter(&c[3]).map(|x| x[1].to_string()).collect();
    if !members.is_empty() && !amp {
        // 'P->m + N' (a value, not an address) whose last member is a pointer to a laid-out struct: the offset is
        // into the pointee ('P->m->field_at_N'). Anything else stays unresolved (and is stubbed as raw).
        for (k, mem) in members.iter().enumerate() {
            let mut found: Option<String> = None;
            let mut cc = Some(cls.clone());
            while let Some(c) = cc.clone() {
                if found.is_some() {
                    break;
                }
                let l = m.layout.get(&c);
                match l.and_then(|l| l.fields.iter().find(|f| f.2 == *mem && f.3.is_empty())) {
                    Some(f) => found = Some(f.1.clone()),
                    None => cc = l.and_then(|l| l.bases.first().cloned()),
                }
            }
            let t0 = RE_KW_AGG.replace_all(&found?, "").trim().to_string();
            if k + 1 < members.len() {
                if !m.layout.contains_key(&t0) {
                    return None;
                }
                cls = t0;
                continue;
            }
            let pointee = t0.strip_suffix('*')?.trim().to_string();
            if pointee.contains('*') || !m.layout.contains_key(&pointee) {
                return None;
            }
            return Some((b.trim().to_string(), pointee, 0));
        }
        return None;
    }
    if amp && members.is_empty() {
        return None;
    }
    if members.is_empty() {
        return Some((root.clone(), cls, 0));
    }
    let mut off = 0;
    for (k, mem) in members.iter().enumerate() {
        let mut found: Option<(i64, String)> = None;
        let mut cc = Some(cls.clone());
        while let Some(c) = cc.clone() {
            if found.is_some() {
                break;
            }
            let l = m.layout.get(&c);
            match l.and_then(|l| l.fields.iter().find(|f| f.2 == *mem && f.3.is_empty())) {
                Some(f) => found = Some((f.0, f.1.clone())),
                None => cc = l.and_then(|l| l.bases.first().cloned()),
            }
        }
        let (fo, ft) = found?;
        let t0 = RE_KW_AGG.replace_all(&ft, "").trim().to_string();
        off += fo;
        if k + 1 < members.len() && !m.layout.contains_key(&t0) {
            return None;
        }
        cls = t0;
    }
    Some((root.clone(), env[&root].clone(), off))
}

rx!(RE_CHAIN_PLUS, r"\(\s*(\w+(?:->\w+)+)\s*\+\s*(0x[0-9a-f]+|\d+)\s*\)");

pub fn rw_ps2_offsets(m: &Model, s: &str, skel: &[(String, String)], ctx: &Ctx) -> String {
    let env = ptr_env(m, s, skel, ctx);
    // '(P->m + N)' with P->m a pointer to a laid-out struct that Ghidra typed as an integer (physics middleware:
    // physics_layouts.FIELD_FIXES): byte arithmetic, so '((int)P->m + N)' for the resolver below
    let s = RE_CHAIN_PLUS
        .replace_all(s, |c: &Captures| match chain_offset(m, &c[1], &env) {
            Some((root, _, _)) if root.contains("->") => format!("((int){} + {})", &c[1], &c[2]),
            _ => c[0].to_string(),
        })
        .into_owned();
    let s = s.as_str();
    // '&P->field_0xN': the address '(int)P + N', for the resolver below
    let s = sub_all(
        &RE_FIELD_ADDR,
        s,
        &|s, c| !RE_FIELD_NEXT.is_match(&s[c.get(0).unwrap().end()..]),
        &|c| {
            // only a member dpl.h has no such name for (a real member 'field_0x80', from Ghidra's inferred layout of
            // a type STABS only forward-declares, stays as it is)
            let fname = c[0].splitn(2, "->").nth(1).unwrap_or("");
            match env.get(&c[1]) {
                Some(cls) if member_type(m, cls, fname, 0).is_none() => format!("((int){} + 0x{})", &c[1], &c[2]),
                _ => c[0].to_string(),
            }
        },
    );
    // 'P->fieldN_0xOFF': the anonymous union / struct member dpl.h declares at PS2 offset OFF
    let mut s = sub_all(&RE_FIELD_ANON, &s, &lb_not_wdotgt, &|c| {
        let a = env
            .get(&c[1])
            .and_then(|cls| m.layout.get(cls))
            .and_then(|l| l.anon.get(&i64::from_str_radix(&c[2], 16).unwrap()));
        match a {
            Some(a) => format!("{}->{}", &c[1], a),
            None => c[0].to_string(),
        }
    });
    for (re, deref) in [(&*RE_PSDEREF, true), (&*RE_PSADDR, false)] {
        let mut out = String::with_capacity(s.len());
        let mut pos = 0usize;
        let ok_addr = |s: &str, c: &Captures| {
            prev_char(s, c.get(0).unwrap().start()).map_or(true, |ch| !is_w(ch) && !"*)]".contains(ch))
        };
        let hits = if deref { find_all(re, &s, &|_, _| true) } else { find_all(re, &s, &ok_addr) };
        for c in hits {
            let w = c.get(0).unwrap();
            if w.start() < pos {
                continue;
            }
            let q = RE_PS_OPEN.find(w.as_str()).unwrap();
            let ps = w.start() + q.start();
            let pe = match_paren(&s, ps);
            if pe < 0 {
                continue;
            }
            let pe = pe as usize;
            let mm = match RE_PS_INNER.captures(&s[ps + 1..pe]) {
                Some(x) => x,
                None => continue,
            };
            let (root, cls, off0) = match chain_offset(m, &mm[1], &env) {
                Some(x) => x,
                None => continue,
            };
            let off = off0 + pyint0(&mm[2]);
            let tname = RE_KW_SCC.replace_all(&c[1], "").trim().to_string();
            let stars = &c[2];
            // the cast type is tname + stars; the value read is that type minus one star
            let vst = if stars.is_empty() { "" } else { &stars[1..] };
            let mut sc: Option<(i64, &'static str)> = None;
            let r = if deref {
                sc = if !vst.is_empty() || !m.layout.contains_key(&tname) {
                    m.ps2_scalar(&format!("{}{}", tname, vst))
                } else {
                    None
                };
                if sc.is_none() && vst.is_empty() && WORD4.contains(&tname.as_str()) && RE_ZERO_STORE.is_match(&s[pe + 1..]) {
                    sc = Some((4, "num")); // a 4-byte store of the constant 0
                }
                match sc {
                    Some(x) => m.resolve(&cls, off, Some(x.0), 0),
                    None => continue,
                }
            } else {
                m.resolve(&cls, off, None, 0)
            };
            let (path, leaf) = match r {
                Some(x) => x,
                None => continue,
            };
            let lsc = m.ps2_scalar(&leaf);
            let lval = format!("{}->{}", root, path);
            let new = if deref {
                let sc_ptr = sc.map_or(false, |x| x.1 == "ptr");
                match lsc {
                    Some(x) if x.1 == "ptr" && sc_ptr => format!("(*({} {})&{})", tname, stars, lval),
                    Some(x) if x.1 == "ptr" && vst.is_empty() && WORD4.contains(&tname.as_str()) => lval,
                    Some(x) if x.1 != "ptr" && RE_WS.replace_all(&leaf, "") == RE_WS.replace_all(&tname, "") => lval,
                    Some(x) if x.1 != "ptr" => format!("(*({} *)&{})", tname, lval),
                    _ => continue,
                }
            } else {
                format!("(({} {})&{})", tname, stars, lval)
            };
            out.push_str(&s[pos..w.start()]);
            out.push_str(&new);
            pos = pe + 1;
        }
        out.push_str(&s[pos..]);
        s = out;
    }
    guard_retyped(m, &s, &env)
}

rx!(RE_CHAIN_ANY, r"(&\s*)?\b(\w+(?:->\w+)+)\b");

/// The class that declares the last member of 'P->a->b' (env gives P's class), and that member.
fn chain_owner(m: &Model, chain: &str, env: &HashMap<String, String>) -> Option<(String, String)> {
    let parts: Vec<&str> = chain.split("->").collect();
    let mut cls = env.get(parts[0])?.clone();
    for mem in &parts[1..parts.len() - 1] {
        let t = member_type(m, &cls, mem, 0)?;
        cls = RE_KW_AGG.replace_all(&t, "").trim().trim_end_matches('*').trim().to_string();
    }
    Some((cls, parts[parts.len() - 1].to_string()))
}

/// A member physics_layouts retyped (port/retyped_fields.tsv: Ghidra saw an integer or bytes, dpl.h has a pointer or
/// an array) still in '+'/'-' arithmetic after rw_ps2_offsets: Ghidra's byte arithmetic, which C++ would scale.
/// '((int)P->m)' makes the existing rules stub it ('pointer truncated to int') instead of emitting wrong code.
fn guard_retyped(m: &Model, s: &str, env: &HashMap<String, String>) -> String {
    if m.retyped.is_empty() {
        return s.to_string();
    }
    let b = s.as_bytes();
    let arith_after = |e: usize| {
        let t = s[e..].trim_start();
        (t.starts_with('+') || t.starts_with('-')) && !t.starts_with("->") && !t.starts_with("++")
            && !t.starts_with("--") && !t.starts_with("+=") && !t.starts_with("-=")
    };
    let arith_before = |st: usize| {
        let t = s[..st].trim_end();
        (t.ends_with('+') || t.ends_with('-')) && !t.ends_with("++") && !t.ends_with("--")
    };
    let mut out = String::with_capacity(s.len());
    let mut pos = 0;
    for c in RE_CHAIN_ANY.captures_iter(s) {
        let w = c.get(0).unwrap();
        if w.start() < pos || (w.start() > 0 && (b[w.start() - 1] == b'.' || b[w.start() - 1] == b'>')) {
            continue;
        }
        let hit = match chain_owner(m, &c[2], env) {
            Some((cls, mem)) => m.retyped.contains(&(cls, mem)),
            None => false,
        };
        if hit && (arith_after(w.end()) || arith_before(w.start())) && !s[..w.start()].trim_end().ends_with("(int)") {
            out.push_str(&s[pos..w.start()]);
            out.push_str(&format!("((int){})", w.as_str()));
            pos = w.end();
        }
    }
    out.push_str(&s[pos..]);
    out
}

// ---------------------------------------------------------------------------------------- in_aN / in_tN
pub const INT_SCALARS: &[&str] = &[
    "int", "unsigned int", "uint", "short", "unsigned short", "ushort", "char", "unsigned char", "uchar", "bool", "long",
    "unsigned long", "uint8_t", "int8_t", "uint16_t", "int16_t", "uint32_t", "int32_t", "size_t", "uint8", "int8",
    "uint16", "int16", "uint32", "int32", "wchar_t", "byte", "word", "dword",
];
rx!(RE_KW_INTLIKE, r"\b(struct|class|enum|const|union)\b");
rx!(RE_IN_REG, r"\bin_([at])(\d)(?:_lo)?\b");

fn intlike(m: &Model, t: &str) -> bool {
    let t = RE_KW_INTLIKE.replace_all(t, "");
    let t = t.trim();
    if t.ends_with('*') || t.ends_with('&') {
        return true;
    }
    let t = RE_WS.replace_all(t, " ").into_owned();
    INT_SCALARS.contains(&t.as_str())
        || m.typedef.get(&t).map_or(false, |x| INT_SCALARS.contains(&x.as_str()))
        || (m.types.contains(&t) && !m.layout.contains_key(&t))
}

pub fn rw_in_regs(m: &Model, s: &str, full_skel: &[(String, String)], ctx: &Ctx, is_ctor_dtor: bool) -> String {
    if is_ctor_dtor {
        return s.to_string();
    }
    let ms = match (&ctx.cls, &ctx.method) {
        (Some(_), Some(me)) => ctx.cmethods.and_then(|c| c.get(me)).copied(),
        _ => None,
    };
    let mut base: i64 = if ctx.cls.is_some() && ms != Some(true) { 1 } else { 0 };
    let ret = if ctx.ret.is_empty() { "void" } else { ctx.ret.as_str() };
    let rt = RE_KW_SCC.replace_all(ret, "");
    if m.layout.contains_key(rt.trim()) {
        base += 1;
    }
    RE_IN_REG
        .replace_all(s, |c: &Captures| {
            let slot = c[2].parse::<i64>().unwrap() + if &c[1] == "t" { 4 } else { 0 };
            let k = slot - base;
            if k < 0
                || k as usize >= full_skel.len()
                || !full_skel[..=k as usize].iter().all(|(t, n)| intlike(m, t) && !n.is_empty())
            {
                return c[0].to_string();
            }
            let (t, n) = &full_skel[k as usize];
            if t.trim_end().ends_with('&') { format!("(&{})", n) } else { n.clone() }
        })
        .into_owned()
}

// ---------------------------------------------------------------------------------------- one-word handles
/// The member name of a struct that is exactly one integer word.
pub fn onefield(m: &Model, t: &str) -> Option<String> {
    let l = m.layout.get(t)?;
    if l.fields.len() != 1 || !l.bases.is_empty() || l.union || l.odd {
        return None;
    }
    let f = &l.fields[0];
    if f.0 != 0 || !f.3.is_empty() || m.ps2_size(&f.1, &[]) != Some(l.size) {
        return None;
    }
    let sc = m.ps2_scalar(&f.1)?;
    if (sc.1 == "num" || sc.1 == "enum") && sc.0 <= 4 && !f.1.contains("float") {
        Some(f.2.clone())
    } else {
        None
    }
}

/// zlib.crc32
pub fn crc32(b: &[u8]) -> u32 {
    let mut c = 0xffff_ffffu32;
    for &x in b {
        c ^= x as u32;
        for _ in 0..8 {
            c = if c & 1 != 0 { (c >> 1) ^ 0xedb8_8320 } else { c >> 1 };
        }
    }
    !c
}

// ---------------------------------------------------------------------------------------- .rodata strings / floats
const RODATA: (u32, u32) = (0x42ad80, 0x452120);
rx!(RE_DATSTR, r"(\s*)&DAT_([0-9a-f]{8})");
rx!(RE_DATSTR_NEXT, r"^\s*[,)]");

pub fn rw_dat_strings(m: &Model, s: &str) -> String {
    sub_all(
        &RE_DATSTR,
        s,
        &|s, c| {
            matches!(prev_char(s, c.get(0).unwrap().start()), Some('(' | ','))
                && RE_DATSTR_NEXT.is_match(&s[c.get(0).unwrap().end()..])
        },
        &|c| {
            let a = u32::from_str_radix(&c[2], 16).unwrap();
            if !(RODATA.0 <= a && a < RODATA.1) {
                return c[0].to_string();
            }
            let b = m.elf.read(a, 256).unwrap_or(&[]);
            let raw: &[u8] = match b.iter().position(|&x| x == 0) {
                Some(i) => &b[..i],
                None => &[],
            };
            if raw.len() < 3 || !raw.iter().all(|&x| (32..127).contains(&x)) {
                return c[0].to_string();
            }
            match m.elf.string_at(a) {
                Some(lit) => format!("{}{}", &c[1], lit),
                None => c[0].to_string(),
            }
        },
    )
}

/// Python format(v, ".9g").
fn fmt_g9(v: f64) -> String {
    let strip = |s: &str| -> String {
        if s.contains('.') { s.trim_end_matches('0').trim_end_matches('.').to_string() } else { s.to_string() }
    };
    if v == 0.0 {
        return if v.is_sign_negative() { "-0".into() } else { "0".into() };
    }
    let e = format!("{:.8e}", v);
    let (mant, exp) = e.split_once('e').unwrap();
    let exp: i32 = exp.parse().unwrap();
    if exp < -4 || exp >= 9 {
        format!("{}e{}{:02}", strip(mant), if exp < 0 { '-' } else { '+' }, exp.abs())
    } else {
        strip(&format!("{:.*}", (8 - exp) as usize, v))
    }
}

fn rodata_float(m: &Model, h: &str) -> Option<String> {
    let a = u32::from_str_radix(h, 16).ok()?;
    if !(RODATA.0 <= a && a < RODATA.1 - 3) {
        return None;
    }
    let b = m.elf.read(a, 4)?;
    if b.len() < 4 {
        return None;
    }
    let v = f32::from_le_bytes([b[0], b[1], b[2], b[3]]) as f64;
    if !v.is_finite() {
        return None;
    }
    let t = fmt_g9(v);
    Some(format!("{}{}f", t, if t.contains('.') || t.contains('e') { "" } else { ".0" }))
}

rx!(RE_FLOAT_DECL, r"(?m)^  float (\w+);$");
rx!(RE_DATF_ASG, r"(\w+) = DAT_([0-9a-f]{8});");
rx!(RE_DATF_CMP1, r"(\w+) (<=|>=|<|>|==|!=) DAT_([0-9a-f]{8})\b");
rx!(RE_DATF_CMP2, r"\bDAT_([0-9a-f]{8}) (<=|>=|<|>|==|!=) (\w+)\b");

pub fn rw_dat_floats(m: &Model, s: &str) -> String {
    let fl: std::collections::HashSet<String> = RE_FLOAT_DECL.captures_iter(s).map(|c| c[1].to_string()).collect();
    if fl.is_empty() {
        return s.to_string();
    }
    let s = sub_all(&RE_DATF_ASG, s, &lb_not_wdotgt, &|c| {
        if !fl.contains(&c[1]) {
            return c[0].to_string();
        }
        match rodata_float(m, &c[2]) {
            Some(v) => format!("{} = {};", &c[1], v),
            None => c[0].to_string(),
        }
    });
    let s = sub_all(&RE_DATF_CMP1, &s, &lb_not_wdotgt, &|c| {
        match if fl.contains(&c[1]) { rodata_float(m, &c[3]) } else { None } {
            Some(v) => format!("{} {} {}", &c[1], &c[2], v),
            None => c[0].to_string(),
        }
    });
    sub_all(
        &RE_DATF_CMP2,
        &s,
        &|s, c| !next_char_at(s, c.get(0).unwrap().end()).map_or(false, |ch| is_w(ch) || ".>(".contains(ch)),
        &|c| match if fl.contains(&c[3]) { rodata_float(m, &c[1]) } else { None } {
            Some(v) => format!("{} {} {}", v, &c[2], &c[3]),
            None => c[0].to_string(),
        },
    )
}

// ---------------------------------------------------------------------------------------- merged stack slots
rx!(
    RE_SLOT,
    r"\(\s*((?:const\s+)?[A-Za-z_][\w ]*?(?:\s*\*)*)\s*\*\s*\)\s*\(\s*\((?:uint|int|unsigned int)\)\s*&(\w+)\s*\|\s*(\d+)\s*\)"
);
rx!(RE_SCALAR_DECL, r"(?m)^  ([A-Za-z_][\w ]*?) (\w+);$");

pub fn rw_stack_slots(m: &Model, body: &str) -> String {
    // x -> [(k, [types])], in first-use order
    let mut uses: Vec<(String, Vec<(i64, Vec<String>)>)> = vec![];
    for c in RE_SLOT.captures_iter(body) {
        let (x, k) = (c[2].to_string(), c[3].parse::<i64>().unwrap());
        let t = RE_WS.replace_all(&c[1], " ").into_owned();
        let xi = match uses.iter().position(|u| u.0 == x) {
            Some(i) => i,
            None => {
                uses.push((x, vec![]));
                uses.len() - 1
            }
        };
        let slots = &mut uses[xi].1;
        let ki = match slots.iter().position(|s| s.0 == k) {
            Some(i) => i,
            None => {
                slots.push((k, vec![]));
                slots.len() - 1
            }
        };
        if !slots[ki].1.contains(&t) {
            slots[ki].1.push(t);
        }
    }
    let nuses = uses.len();
    let mut out = body.to_string();
    for (x, slots) in &uses {
        let ex = regex::escape(x);
        let d = match Regex::new(&format!(r"(?m)^  ([A-Za-z_][\w:<>, ]*?) {};$", ex)).unwrap().captures(body) {
            Some(d) => (d[0].to_string(), d[1].to_string()),
            None => continue,
        };
        let all = Regex::new(&format!(r"&{}\s*\|", ex)).unwrap().find_iter(body).count();
        let per: usize = slots
            .iter()
            .map(|(k, _)| Regex::new(&format!(r"&{}\s*\|\s*{}\s*\)", ex, k)).unwrap().find_iter(body).count())
            .sum();
        if all != per {
            continue;
        }
        let sz = match m.ps2_size(&d.1, &[]) {
            Some(x) if x != 0 => Some(x),
            _ => m.ps2_size(&flat(&d.1), &[]),
        };
        let mut ks: Vec<i64> = slots.iter().map(|s| s.0).collect();
        ks.sort();
        let ty = |k: i64| -> &String { &slots.iter().find(|s| s.0 == k).unwrap().1[0] };
        let mut ok = sz.map_or(false, |sz| ks[0] >= sz) && slots.iter().all(|s| s.1.len() == 1);
        for (i, &k) in ks.iter().enumerate() {
            let lim = if i + 1 < ks.len() { ks[i + 1] - k } else { 16 };
            if m.ps2_size(ty(k), &[]).map_or(true, |ts| ts > lim) {
                ok = false;
            }
        }
        if !ok {
            continue;
        }
        let mut names: HashMap<i64, String> = HashMap::new();
        if ks.len() == 1 && nuses == 1 {
            // the one read-only neighbour of the pointee's size is the slot (see autoport.py)
            let t = ty(ks[0]);
            let mut cand = vec![];
            for dm in RE_SCALAR_DECL.captures_iter(body) {
                let y = &dm[2];
                if y == x || m.ps2_size(&dm[1], &[]) != m.ps2_size(t, &[]) || m.ps2_scalar(&dm[1]).is_none() {
                    continue;
                }
                let ey = regex::escape(y);
                let uses_y = find_all(&Regex::new(&format!(r"{}\b", ey)).unwrap(), body, &lb_not_wdotgt).len();
                let asg = Regex::new(&format!(r"{}\s*(?:[-+*/|&^]|<<|>>)?=", ey)).unwrap();
                let written = !find_all(&asg, body, &|s, c| {
                    lb_not_wdotgt(s, c) && next_char_at(s, c.get(0).unwrap().end()) != Some('=')
                })
                .is_empty()
                    || Regex::new(&format!(r"&\s*{ey}\b|{ey}\s*(?:\+\+|--)|(?:\+\+|--)\s*{ey}\b|{ey}\s*\["))
                        .unwrap()
                        .is_match(body);
                if uses_y >= 2 && !written {
                    cand.push(y.to_string());
                }
            }
            if cand.len() == 1 {
                names.insert(ks[0], cand.pop().unwrap());
            }
        }
        let extra: String =
            ks.iter().filter(|k| !names.contains_key(k)).map(|k| format!("\n  {} {}__s{};", ty(*k), x, k)).collect();
        out = out.replacen(&d.0, &format!("{}{}", d.0, extra), 1);
        for &k in &ks {
            let re = Regex::new(&format!(
                r"\(\s*(?:const\s+)?[A-Za-z_][\w ]*?(?:\s*\*)*\s*\*\s*\)\s*\(\s*\((?:uint|int|unsigned int)\)\s*&{}\s*\|\s*{}\s*\)",
                ex, k
            ))
            .unwrap();
            let name = names.get(&k).cloned().unwrap_or_else(|| format!("{}__s{}", x, k));
            out = re.replace_all(&out, regex::NoExpand(&format!("&{}", name))).into_owned();
        }
    }
    out
}

// ----------------------------------------------------------------------- pointer compare / difference
/// Declared PS2 type of member `name` of class `cls` (searching the base chain), or None.
fn member_type(m: &Model, cls: &str, name: &str, depth: u32) -> Option<String> {
    let l = m.layout.get(cls)?;
    if depth > 8 {
        return None;
    }
    for (_fo, ft, fname, dims) in &l.fields {
        if fname == name {
            return if dims.is_empty() { Some(ft.clone()) } else { None };
        }
    }
    for b in &l.bases {
        if let Some(t) = member_type(m, b, name, depth + 1) {
            return Some(t);
        }
    }
    None
}

rx!(RE_PCMP, r"\(int\)\s*(&?(?:\(\w+\)|\w+)(?:(?:->|\.)\w+)*)\s*(<=|>=|<|>|==|!=|-)\s*\(int\)\s*(&?(?:\(\w+\)|\w+)(?:(?:->|\.)\w+)*)");
rx!(RE_PCMP_DECL, r"(?m)^  [^\n;=()]*\*\s*(\w+);$");
rx!(RE_PCMP_SPLIT, r"->|\.");
rx!(RE_PCMP_KW, r"\b(struct|class|union|const)\b|\*");

/// '(int)P < (int)Q' (P, Q pointers: '&x', a pointer local/parameter, 'this', or a member declared as a pointer)
/// -> '(uintptr_t)(P) < (uintptr_t)(Q)'; '(int)P - (int)Q' -> '(int)((char *)(P) - (char *)(Q))'. Same result on a
/// 64-bit host: PS2 user addresses are below 0x80000000, so the signed compare equals the unsigned one.
pub fn rw_ptr_compare(m: &Model, s: &str, skel: &[(String, String)], ctx: &Ctx) -> String {
    let env = ptr_env(m, s, skel, ctx);
    let mut ptrs: std::collections::HashSet<String> =
        skel.iter().filter(|(t, n)| !n.is_empty() && t.trim().ends_with('*')).map(|(_, n)| n.clone()).collect();
    ptrs.insert("this".into());
    for c in RE_PCMP_DECL.captures_iter(s) {
        ptrs.insert(c[1].to_string());
    }
    let is_ptr = |op: &str| -> bool {
        let op = op.trim();
        if op.starts_with('&') {
            return true;
        }
        let op = op.trim_matches(|c| c == '(' || c == ')');
        let parts: Vec<&str> = RE_PCMP_SPLIT.split(op).collect();
        if parts.len() == 1 {
            return ptrs.contains(parts[0]);
        }
        let mut cls = match env.get(parts[0]) {
            Some(c) => c.clone(),
            None => return false,
        };
        for (k, mem) in parts[1..].iter().enumerate() {
            let t = match member_type(m, &cls, mem, 0) {
                Some(t) => t,
                None => return false,
            };
            if k == parts.len() - 2 {
                return matches!(m.ps2_scalar(&t), Some((_, "ptr")));
            }
            cls = RE_PCMP_KW.replace_all(&t, "").trim().to_string();
            if cls.is_empty() {
                return false;
            }
        }
        false
    };
    RE_PCMP
        .replace_all(s, |c: &Captures| {
            let whole = c.get(0).unwrap();
            let (a, op, b) = (&c[1], &c[2], &c[3]);
            let before = s[..whole.start()].trim_end();
            let after = s[whole.end()..].trim_start();
            if let Some(ch) = before.chars().last() {
                if ch.is_alphanumeric() || "_)]+*/%-".contains(ch) {
                    return whole.as_str().to_string();
                }
            }
            if let Some(ch) = after.chars().next() {
                if !("),;?".contains(ch) || after.starts_with("&&") || after.starts_with("||")) {
                    return whole.as_str().to_string();
                }
            }
            if !(is_ptr(a) && is_ptr(b)) {
                return whole.as_str().to_string();
            }
            if op == "-" {
                format!("(int)((char *)({}) - (char *)({}))", a, b)
            } else {
                format!("(uintptr_t)({}) {} (uintptr_t)({})", a, op, b)
            }
        })
        .into_owned()
}

// ---------------------------------------------------------------------------------------- .rodata values
rx!(RE_DATVAL, r"\bDAT_([0-9a-f]{8})\b");
rx!(RE_DATVAL_AFTER, r"^\s*(?:\[|\.|->|\(|=[^=]|\+\+|--)");

/// A read of .rodata 'DAT_xxxxxxxx' (constant for the whole run), of the size Ghidra declares it with ->
/// 'ApRo<N, bytes...>()', its bytes from the ELF (converts to the arithmetic type the context needs). Not its address
/// ('&DAT'), a member/element of it, or an assignment to it.
pub fn rw_dat_values(m: &Model, s: &str) -> String {
    let mut out = String::with_capacity(s.len());
    let mut pos = 0usize;
    for c in RE_DATVAL.captures_iter(s) {
        let whole = c.get(0).unwrap();
        let a = u32::from_str_radix(&c[1], 16).unwrap();
        let n = match m.dat_size.get(&a) {
            Some(&n) => n,
            None => continue,
        };
        if !(0x42ad80 <= a && a <= 0x452120 - n) {
            continue;
        }
        let before = s[..whole.start()].trim_end();
        if (before.ends_with('&') || before.ends_with('.') || before.ends_with('>') || before.ends_with("::"))
            && !(before.ends_with("&&") || before.ends_with("->>"))
        {
            continue;
        }
        if RE_DATVAL_AFTER.is_match(&s[whole.end()..]) {
            continue;
        }
        let b = match m.elf.read(a, n) {
            Some(b) if b.len() >= n as usize => b,
            _ => continue,
        };
        out.push_str(&s[pos..whole.start()]);
        let bytes: Vec<String> = b[..n as usize].iter().map(|x| format!("0x{:02x}", x)).collect();
        out.push_str(&format!("ApRo<{}, {}>()", n, bytes.join(", ")));
        pos = whole.end();
    }
    out.push_str(&s[pos..]);
    out
}
