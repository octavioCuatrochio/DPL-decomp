//! Readability passes: a byte-for-byte port of tools/tidy.py (lookbehinds / backreferences done by hand).
use crate::util::*;
use regex::Regex;
use std::collections::{BTreeMap, HashMap, HashSet};
use std::sync::LazyLock;

macro_rules! rx {
    ($n:ident, $p:expr) => {
        static $n: LazyLock<Regex> = LazyLock::new(|| Regex::new($p).unwrap());
    };
}

const KEYWORDS: &[&str] = &[
    "alignas", "alignof", "and", "asm", "auto", "bool", "break", "case", "catch", "char", "class", "const",
    "continue", "default", "delete", "do", "double", "else", "enum", "explicit", "extern", "false", "float", "for",
    "friend", "goto", "if", "inline", "int", "long", "mutable", "namespace", "new", "not", "nullptr", "operator",
    "or", "private", "protected", "public", "register", "return", "short", "signed", "sizeof", "static", "struct",
    "switch", "template", "this", "throw", "true", "try", "typedef", "typename", "union", "unsigned", "using",
    "virtual", "void", "volatile", "while", "xor", "index", "result", "value", "next", "prev",
];

rx!(RE_TEMP, r"\b[A-Za-z]{1,4}Var\d+\b");
rx!(RE_TEMP_FULL, r"^[A-Za-z]{1,4}Var\d+$");
rx!(RE_DBLCAST, r"\(([A-Za-z_]\w*(?: \*+)?)\)\(\(([A-Za-z_]\w*(?: \*+)?)\)");
rx!(RE_QCALL, r"->(\w+)::(\w+)\(");
rx!(RE_LANE_LINE, r"^(\s*)AP_F4\((.+?)\)\[([0-3])\] = (.+);$");
rx!(RE_LANE_DIGIT, r"\[[0-3]\]");
rx!(RE_IDENT, r"[A-Za-z_]\w*");
rx!(RE_WORD, r"\b[A-Za-z_]\w*\b");
rx!(RE_NAME_OK, r"^[A-Za-z_]\w{0,40}$");
rx!(RE_N1, r"^AP_F4\((.+)\)\[([0-3])\]$");
rx!(RE_N2, r"^\(?(.+?)\)?\.v\[([0-3])\]$");
rx!(RE_N3, r"^[\w.>()\-\[\]&* ]*?(?:->|\.)(\w+)$");
rx!(RE_N4, r"^.*?(?:->|\.|^)(?:\w+::)?(\w+)\((?:[^()]|\([^()]*\))*\)$");
rx!(RE_NODE_ELEM, r"\((\w+) \*\)\((\w+) \+ (\d+)\)");
rx!(RE_IF, r"^(\s*)if \((.+)\) \{$");
rx!(RE_CONTINUE, r"\bcontinue\b");
rx!(RE_NODE_CALL, r"(\(+)&(\(\(\w+ \*\)\(\w+\)\)->value)(\)+)->");
rx!(RE_REF_ALIAS, r"(?m)^\tauto \*(\w+)__p = &(\w+);\n");

const A: &str = r"AP_F4\(((?:[^()]|\((?:[^()]|\([^()]*\))*\))+)\)\[@\]";
static VEC_PATS: LazyLock<Vec<(Regex, &'static str, bool)>> = LazyLock::new(|| {
    // (pattern, macro, swapped groups)
    vec![
        (Regex::new(&format!("^{A}$")).unwrap(), "COPY", false),
        (Regex::new(&format!("^-{A}$")).unwrap(), "NEG", false),
        (Regex::new(&format!(r"^{A} \+ {A}$")).unwrap(), "ADD", false),
        (Regex::new(&format!(r"^{A} - {A}$")).unwrap(), "SUB", false),
        (Regex::new(&format!(r"^{A} \* {A}$")).unwrap(), "MUL", false),
        (Regex::new(&format!(r"^{A} \* ([\w.]+)$")).unwrap(), "SCALE", false),
        (Regex::new(&format!(r"^([\w.]+) \* {A}$")).unwrap(), "SCALE", true),
    ]
});

fn is_w(c: char) -> bool {
    c.is_alphanumeric() || c == '_'
}

fn paren_end(s: &str, i: usize) -> isize {
    let b = s.as_bytes();
    let mut d = 0i32;
    for j in i..b.len() {
        if b[j] == b'(' {
            d += 1;
        } else if b[j] == b')' {
            d -= 1;
            if d == 0 {
                return j as isize;
            }
        }
    }
    -1
}

/// before ends with word w, and the char before w is not a word char nor in `extra`.
fn ends_with_word(before: &str, w: &str, extra: &str) -> bool {
    before.ends_with(w)
        && prev_char(before, before.len() - w.len()).map_or(true, |c| !is_w(c) && !extra.contains(c))
}

// -------------------------------------------------------------------------------------------- casts
pub fn tidy_casts(s: &str, cls: Option<&str>, ptr: &BTreeMap<String, String>, nonvirtual: &dyn Fn(&str, &str) -> bool)
        -> String {
    let mut s = s.to_string();
    loop {
        let found = RE_DBLCAST
            .captures_iter(&s)
            .find(|c| c[1] == c[2])
            .map(|c| (c.get(0).unwrap().range(), c[2].to_string()));
        match found {
            Some((r, t)) => s = format!("{}(({}){}", &s[..r.start], t, &s[r.end..]),
            None => break,
        }
    }
    if let Some(c) = cls {
        s = s.replace(&format!("(({} *)(this))", c), "this");
    }
    for (v, t) in ptr {
        s = s.replace(&format!("(({})({}))", t, v), v);
    }
    let mut out = String::with_capacity(s.len());
    let mut pos = 0;
    for m in RE_QCALL.captures_iter(&s) {
        let w = m.get(0).unwrap();
        let (c, meth, before) = (&m[1], &m[2], &s[..w.start()]);
        let cast = Regex::new(&format!(r"\(\({} \*\)\((?:[^()]|\([^()]*\))*\)\)$", regex::escape(c))).unwrap();
        let static_ok = (cls == Some(c) && ends_with_word(before, "this", ".>"))
            || cast.is_match(before)
            || ptr.iter().any(|(v, t)| *t == format!("{} *", c) && ends_with_word(before, v, ".>"));
        if static_ok && nonvirtual(c, meth) {
            out.push_str(&s[pos..w.start()]);
            out.push_str("->");
            out.push_str(meth);
            out.push('(');
            pos = w.end();
        }
    }
    out.push_str(&s[pos..]);
    out
}

// -------------------------------------------------------------------------------------------- vectors
fn lane_template(e: &str, k: usize) -> Option<String> {
    let mut out = String::new();
    let mut pos = 0usize;
    let mut from = 0usize;
    while let Some(off) = e[from..].find("AP_F4(") {
        let st = from + off;
        from = st + 6;
        if st < pos {
            continue;
        }
        let end = paren_end(e, st + 5);
        if end < 0 || sl(e, end + 1, end + 4) != format!("[{}]", k) {
            return None;
        }
        let end = end as usize;
        out.push_str(&e[pos..=end]);
        out.push_str("[@]");
        pos = end + 4;
    }
    out.push_str(sl(e, pos as isize, e.len() as isize));
    if RE_LANE_DIGIT.is_match(&out.replace("[@]", "")) && out.contains("AP_F4") {
        return None;
    }
    Some(out)
}

fn top_comma(e: &str) -> bool {
    let mut d = 0i32;
    for ch in e.chars() {
        if "([{".contains(ch) {
            d += 1;
        }
        if ")]}".contains(ch) {
            d -= 1;
        }
        if ch == ',' && d == 0 {
            return true;
        }
    }
    false
}

fn vec_stmt(ind: &str, dst: &str, n: usize, exprs: &[String]) -> Option<String> {
    let ts: Vec<Option<String>> = exprs.iter().enumerate().map(|(k, e)| lane_template(e, k)).collect();
    if ts.iter().any(|t| t.is_none()) {
        return None;
    }
    let t = ts[0].clone().unwrap();
    if ts.iter().any(|x| x.as_deref() != Some(t.as_str())) {
        return None;
    }
    for (re, mac, swap) in VEC_PATS.iter() {
        if let Some(c) = re.captures(&t) {
            let g: Vec<&str> = (1..c.len()).map(|i| c.get(i).map_or("", |x| x.as_str())).collect();
            let joined: String = g.concat();
            if joined.contains(',') || joined.contains('@') {
                continue;
            }
            let args = if *swap { format!("{}, {}", g[1], g[0]) } else { g.join(", ") };
            return Some(format!("{}AP_{}{}({}, {});", ind, mac, n, dst, args));
        }
    }
    None
}

fn set_stmt(ind: &str, dst: &str, n: usize, exprs: &[String], ordered: bool) -> Option<String> {
    if exprs.iter().any(|e| top_comma(e)) || (!ordered && exprs.iter().any(|e| e.contains(dst))) {
        return None;
    }
    Some(format!("{}AP_SET{}({}, {});", ind, n, dst, exprs.join(", ")))
}

pub fn tidy_vectors(s: &str) -> String {
    let lines: Vec<&str> = s.split('\n').collect();
    let mut out: Vec<String> = vec![];
    let mut i = 0;
    while i < lines.len() {
        let m = match RE_LANE_LINE.captures(lines[i]) {
            Some(m) => m,
            None => {
                out.push(lines[i].to_string());
                i += 1;
                continue;
            }
        };
        let (ind, dst) = (m[1].to_string(), m[2].to_string());
        let mut lanes: BTreeMap<usize, String> = BTreeMap::new();
        let mut order: Vec<usize> = vec![];
        let mut j = i;
        while j < lines.len() && lanes.len() < 4 {
            let mm = match RE_LANE_LINE.captures(lines[j]) {
                Some(x) => x,
                None => break,
            };
            let k: usize = mm[3].parse().unwrap();
            if mm[1] != ind || mm[2] != dst || lanes.contains_key(&k) {
                break;
            }
            lanes.insert(k, mm[4].to_string());
            order.push(k);
            j += 1;
        }
        let mut stmt = None;
        for n in [4usize, 3] {
            if lanes.len() == n && lanes.keys().all(|k| *k < n) && !top_comma(&dst) {
                let ex: Vec<String> = (0..n).map(|k| lanes[&k].clone()).collect();
                let mut sorted = order.clone();
                sorted.sort();
                let ordered = order == sorted;
                stmt = vec_stmt(&ind, &dst, n, &ex).or_else(|| set_stmt(&ind, &dst, n, &ex, ordered));
                break;
            }
        }
        match stmt {
            Some(st) => {
                out.push(st);
                i = j;
            }
            None => {
                out.push(lines[i].to_string());
                i += 1;
            }
        }
    }
    out.join("\n")
}

// -------------------------------------------------------------------------------------------- names
const LANE: [&str; 4] = ["x", "y", "z", "w"];
const SKIP_PARTS: &[&str] = &["m_Vector", "m_Quaternion", "m_Matrix", "col", "v", "m_pPointer", "this"];

fn base(p: &str) -> Option<String> {
    let ws: Vec<&str> = RE_IDENT.find_iter(p).map(|m| m.as_str()).collect();
    for w in ws.iter().rev() {
        if SKIP_PARTS.contains(w) || *w == "AP_F4" {
            continue;
        }
        let w = w.strip_suffix("__p").unwrap_or(w);
        let w = w.strip_prefix("m_").unwrap_or(w);
        return Some(w.to_string());
    }
    None
}

fn name_for(r: &str) -> Option<String> {
    if let Some(m) = RE_N1.captures(r).or_else(|| RE_N2.captures(r)) {
        let b = base(&m[1])?;
        if b.is_empty() {
            return None;
        }
        return Some(format!("{}_{}", b, LANE[m[2].parse::<usize>().unwrap()]));
    }
    if let Some(m) = RE_N3.captures(r) {
        if !r.contains('(') {
            return Some(m[1].strip_prefix("m_").unwrap_or(&m[1]).to_string());
        }
    }
    if let Some(m) = RE_N4.captures(r) {
        let mut n = m[1].to_string();
        for p in ["Get", "get"] {
            if n.starts_with(p) && n[3..].chars().next().map_or(false, |c| c.is_ascii_uppercase()) {
                n = n[3..].to_string();
                break;
            }
        }
        let mut cs = n.chars();
        return Some(match cs.next() {
            Some(c) => c.to_lowercase().collect::<String>() + cs.as_str(),
            None => n,
        });
    }
    None
}

const NULLT: &str = r"\((?:struct )?[A-Za-z_][\w:]* \*+\)0x0\b";
static RE_NULL_CMP: LazyLock<Regex> = LazyLock::new(|| Regex::new(&format!(r"(==|!=) {}", NULLT)).unwrap());
static RE_NULL_SET: LazyLock<Regex> = LazyLock::new(|| Regex::new(&format!(r" = {};", NULLT)).unwrap());
static RE_NULL_RET: LazyLock<Regex> = LazyLock::new(|| Regex::new(&format!(r"\breturn {};", NULLT)).unwrap());

static RE_SINGLETON: LazyLock<Regex> =
    LazyLock::new(|| Regex::new(r"\b_7hamster_g_aSingletons\[(0x[0-9a-f]+|\d+)\]").unwrap());

/// hamster::g_aSingletons[0xa8] -> g_aSingletons[ESingletonType_LifeSystem] (tidy.py tidy_singletons).
pub fn tidy_singletons(s: &str, names: &HashMap<i64, String>) -> String {
    if names.is_empty() {
        return s.to_string();
    }
    RE_SINGLETON
        .replace_all(s, |c: &regex::Captures| {
            let v = &c[1];
            let n = match v.strip_prefix("0x") {
                Some(h) => i64::from_str_radix(h, 16).ok(),
                None => v.parse::<i64>().ok(),
            };
            match n.and_then(|n| names.get(&n)) {
                Some(name) => format!("_7hamster_g_aSingletons[{}]", name),
                None => c[0].to_string(),
            }
        })
        .into_owned()
}

/// (T *)0x0 compared, assigned or returned is nullptr (tidy.py tidy_nulls).
pub fn tidy_nulls(s: &str) -> String {
    let s = RE_NULL_CMP.replace_all(s, "${1} nullptr");
    let s = RE_NULL_SET.replace_all(&s, " = nullptr;");
    RE_NULL_RET.replace_all(&s, "return nullptr;").into_owned()
}

static RE_IDENT_TOK: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"[A-Za-z_][A-Za-z0-9_]*").unwrap());

/// Original names for Ghidra temporaries ({ghidra: stabs}, tools/stabs_names.py): the identifier token and the
/// translator's aliases of it (uVar3__s4 -> name__s4), never a member (.x, ->x, ::x). tidy.py tidy_stabs.
pub fn tidy_stabs(s: &str, names: Option<&HashMap<String, String>>, taken: &dyn Fn(&str) -> bool) -> String {
    let names = match names {
        Some(n) if !n.is_empty() => n,
        _ => return s.to_string(),
    };
    let used: HashSet<&str> = RE_IDENT_TOK.find_iter(s).map(|m| m.as_str()).collect();
    let mut keys: Vec<&String> = names.keys().collect();
    keys.sort_by(|a, b| (a.len(), a).cmp(&(b.len(), b)));
    let mut ren: HashMap<&str, &str> = HashMap::new();
    for t in keys {
        let n = names[t].as_str();
        if !used.contains(t.as_str()) || used.contains(n) || KEYWORDS.contains(&n) || taken(n)
            || ren.values().any(|v| *v == n) {
            continue;
        }
        ren.insert(t.as_str(), n);
    }
    if ren.is_empty() {
        return s.to_string();
    }
    let b = s.as_bytes();
    let mut out = String::with_capacity(s.len());
    let mut last = 0;
    for m in RE_IDENT_TOK.find_iter(s) {
        let (i, w) = (m.start(), m.as_str());
        let rep: Option<String> = if i > 0 && matches!(b[i - 1], b'.' | b'>' | b':') {
            None
        } else if let Some(n) = ren.get(w) {
            Some(n.to_string())
        } else {
            match w.find("__") {
                Some(k) if k > 0 => ren.get(&w[..k]).map(|n| format!("{}{}", n, &w[k..])),
                _ => None,
            }
        };
        if let Some(r) = rep {
            out.push_str(&s[last..i]);
            out.push_str(&r);
            last = m.end();
        }
    }
    out.push_str(&s[last..]);
    out
}

pub fn tidy_names(s: &str, taken: &dyn Fn(&str) -> bool) -> String {
    let mut s = s.to_string();
    let mut used: HashSet<String> = RE_WORD.find_iter(&s).map(|m| m.as_str().to_string()).collect();
    let mut temps: Vec<String> = RE_TEMP.find_iter(&s).map(|m| m.as_str().to_string()).collect::<HashSet<_>>()
        .into_iter().collect();
    temps.sort_by(|a, b| (a.len(), a).cmp(&(b.len(), b)));
    for t in temps {
        let et = regex::escape(&t);
        let assigns: Vec<String> = Regex::new(&format!(r"(?m)^\s*{} = (.+);$", et))
            .unwrap()
            .captures_iter(&s)
            .map(|c| c[1].to_string())
            .collect();
        if assigns.len() != 1 || Regex::new(&format!(r"\b{} = ", et)).unwrap().find_iter(&s).count() != 1 {
            continue;
        }
        if Regex::new(&format!(r"(?:^|[^&])&{}\b", et)).unwrap().is_match(&s) {
            continue;
        }
        if Regex::new(&format!(r"\b{} (?:[-+*/|&^]|<<|>>)= ", et)).unwrap().is_match(&s)
            || Regex::new(&format!(r"\b{}(\+\+|--)|(\+\+|--){}\b", et, et)).unwrap().is_match(&s)
        {
            continue;
        }
        let n = match name_for(assigns[0].trim()) {
            Some(n) => n,
            None => continue,
        };
        if !RE_NAME_OK.is_match(&n) || RE_TEMP_FULL.is_match(&n) {
            continue;
        }
        let (mut cand, mut k) = (Some(n.clone()), 2);
        while let Some(c) = &cand {
            if !(used.contains(c) || KEYWORDS.contains(&c.as_str()) || taken(c)) {
                break;
            }
            cand = Some(format!("{}{}", n, k));
            k += 1;
            if k > 9 {
                cand = None;
            }
        }
        let cand = match cand {
            Some(c) => c,
            None => continue,
        };
        // (?<![.>:\w])t\b -> cand
        let re = Regex::new(&format!(r"\b{}\b", et)).unwrap();
        let mut out = String::with_capacity(s.len());
        let mut pos = 0;
        for m in re.find_iter(&s) {
            if prev_char(&s, m.start()).map_or(false, |c| ".>:".contains(c)) {
                continue;
            }
            out.push_str(&s[pos..m.start()]);
            out.push_str(&cand);
            pos = m.end();
        }
        out.push_str(&s[pos..]);
        s = out;
        used.insert(cand);
    }
    s
}

// -------------------------------------------------------------------------------------------- loops
pub fn tidy_loops(s: &str, fixed_nodes: &HashMap<String, (String, u32)>, node_vars: &HashSet<String>) -> String {
    let s = RE_NODE_ELEM
        .replace_all(s, |c: &regex::Captures| {
            let k: u64 = c[3].parse().unwrap_or(u64::MAX);
            match fixed_nodes.get(&c[1]) {
                Some(fnode) if node_vars.contains(&c[2]) && fnode.1 as u64 == 8 * k => {
                    format!("(&(({} *)({}))->value)", fnode.0, &c[2])
                }
                _ => c[0].to_string(),
            }
        })
        .into_owned();
    let mut lines: Vec<String> = s.split('\n').map(|x| x.to_string()).collect();
    let mut changed = true;
    while changed {
        changed = false;
        for i in 0..lines.len().saturating_sub(4) {
            let m = match RE_IF.captures(&lines[i]) {
                Some(m) => m,
                None => continue,
            };
            let (ind, cond) = (m[1].to_string(), m[2].to_string());
            if lines[i + 1] != format!("{}  do {{", ind) {
                continue;
            }
            let mut j = i + 2;
            while j < lines.len() && !lines[j].starts_with(&format!("{}  }}", ind)) {
                j += 1;
            }
            if j + 1 >= lines.len()
                || lines[j] != format!("{}  }} while ({});", ind, cond)
                || lines[j + 1] != format!("{}}}", ind)
            {
                continue;
            }
            let body: Vec<String> = lines[i + 2..j].to_vec();
            if body.is_empty() || body.iter().any(|l| RE_CONTINUE.is_match(l)) {
                continue;
            }
            let ei = regex::escape(&ind);
            let step = match Regex::new(&format!(r"^{}    (\w+) = (.+);$", ei)).unwrap().captures(body.last().unwrap()) {
                Some(c) => (c[1].to_string(), c[2].to_string()),
                None => continue,
            };
            if !Regex::new(&format!(r"\b{}\b", regex::escape(&step.0))).unwrap().is_match(&cond) {
                continue;
            }
            let mut init = String::new();
            if i > 0 {
                let pre = Regex::new(&format!(r"^{}{} = (.+);$", ei, regex::escape(&step.0))).unwrap();
                if let Some(pm) = pre.captures(&lines[i - 1]) {
                    init = format!("{} = {}", step.0, &pm[1]);
                }
            }
            let mut new = vec![format!("{}for ({}; {}; {} = {}) {{", ind, init, cond, step.0, step.1)];
            let pfx = format!("{}  ", ind);
            for l in &body[..body.len() - 1] {
                new.push(if l.starts_with(&pfx) { l[2..].to_string() } else { l.clone() });
            }
            new.push(format!("{}}}", ind));
            let start = if init.is_empty() { i } else { i - 1 };
            lines.splice(start..j + 2, new);
            changed = true;
            break;
        }
    }
    lines.join("\n")
}

// -------------------------------------------------------------------------------------------- refs
/// occurrences of literal `a` at i whose previous char is not a word char nor in `extra`.
fn alias_hits(s: &str, a: &str, extra: &str) -> Vec<usize> {
    let mut v = vec![];
    let mut from = 0;
    while let Some(off) = s[from..].find(a) {
        let i = from + off;
        if prev_char(s, i).map_or(true, |c| !is_w(c) && !extra.contains(c)) {
            v.push(i);
        }
        from = i + 1;
    }
    v
}

fn reassigned(s: &str, a: &str) -> bool {
    let b = s.as_bytes();
    for i in alias_hits(s, a, ".>*") {
        let mut j = i + a.len();
        while j < b.len() && matches!(b[j], b' ' | b'\t' | b'\n' | b'\r' | 0x0b | 0x0c) {
            j += 1;
        }
        let c = |k: usize| b.get(j + k).copied();
        let hit = match c(0) {
            Some(x) if b"-+*/|&^".contains(&x) && c(1) == Some(b'=') && c(2) != Some(b'=') => true,
            Some(b'=') if c(1) != Some(b'=') => true,
            _ => false,
        } || (c(0) == Some(b'+') && c(1) == Some(b'+'))
            || (c(0) == Some(b'-') && c(1) == Some(b'-'));
        if hit {
            return true;
        }
    }
    Regex::new(&format!(r"(\+\+|--)\s*{}\b", regex::escape(a))).unwrap().is_match(s)
}

fn word_end(s: &str, i: usize) -> bool {
    s[i..].chars().next().map_or(true, |c| !is_w(c))
}

pub fn tidy_refs(s: &str) -> String {
    let mut s = s.to_string();
    let wholes: Vec<(String, String)> = RE_REF_ALIAS
        .captures_iter(&s)
        .filter(|c| c[1] == c[2])
        .map(|c| (c[0].to_string(), c[1].to_string()))
        .collect();
    for (whole, n) in wholes {
        let a = format!("{}__p", n);
        let rest = s.replacen(&whole, "", 1);
        if reassigned(&rest, &a) {
            continue;
        }
        // a-> -> n.
        let pat = format!("{}->", a);
        let mut out = String::new();
        let mut pos = 0;
        for i in alias_hits(&rest, &pat, ".>") {
            if i < pos {
                continue;
            }
            out.push_str(&rest[pos..i]);
            out.push_str(&n);
            out.push('.');
            pos = i + pat.len();
        }
        out.push_str(&rest[pos..]);
        let rest = out;
        // a[0] -> n
        let pat = format!("{}[0]", a);
        let mut out = String::new();
        let mut pos = 0;
        for i in alias_hits(&rest, &pat, ".>") {
            if i < pos {
                continue;
            }
            out.push_str(&rest[pos..i]);
            out.push_str(&n);
            pos = i + pat.len();
        }
        out.push_str(&rest[pos..]);
        let rest = out;
        // (*a) | *a\b (prev not word / ) / ]) -> n
        let paren = format!("(*{})", a);
        let paren2 = format!("*({})", a);
        let mut out = String::new();
        let mut i = 0;
        let b = rest.as_bytes();
        while i < b.len() {
            if rest[i..].starts_with(&paren) {
                out.push_str(&n);
                i += paren.len();
                continue;
            }
            if rest[i..].starts_with(&paren2) {
                out.push_str(&n);
                i += paren2.len();
                continue;
            }
            if b[i] == b'*'
                && rest[i + 1..].starts_with(&a)
                && word_end(&rest, i + 1 + a.len())
                && prev_char(&rest, i).map_or(true, |c| !is_w(c) && c != ')' && c != ']')
            {
                out.push_str(&n);
                i += 1 + a.len();
                continue;
            }
            let ch = rest[i..].chars().next().unwrap();
            out.push(ch);
            i += ch.len_utf8();
        }
        let rest = out;
        // a\b (prev not word . >) -> (&n)
        let mut out = String::new();
        let mut pos = 0;
        for i in alias_hits(&rest, &a, ".>") {
            if i < pos || !word_end(&rest, i + a.len()) {
                continue;
            }
            out.push_str(&rest[pos..i]);
            out.push_str(&format!("(&{})", n));
            pos = i + a.len();
        }
        out.push_str(&rest[pos..]);
        s = out;
    }
    s
}

#[allow(clippy::too_many_arguments)]
pub fn tidy(s: &str, cls: Option<&str>, ptr: &BTreeMap<String, String>, nonvirtual: &dyn Fn(&str, &str) -> bool,
            taken: &dyn Fn(&str) -> bool, fixed_nodes: &HashMap<String, (String, u32)>, node_vars: &HashSet<String>,
            stabs: Option<&HashMap<String, String>>, singletons: &HashMap<i64, String>)
        -> String {
    let s = tidy_casts(s, cls, ptr, nonvirtual);
    let s = tidy_loops(&s, fixed_nodes, node_vars);
    let s = RE_NODE_CALL
        .replace_all(&s, |c: &regex::Captures| {
            if c[1].len() == c[3].len() {
                format!("{}.", &c[2])
            } else {
                c[0].to_string()
            }
        })
        .into_owned();
    let s = tidy_refs(&s);
    let s = tidy_vectors(&s);
    let s = tidy_nulls(&s);
    let s = tidy_singletons(&s, singletons);
    let s = tidy_stabs(&s, stabs, taken);
    tidy_names(&s, taken)
}
