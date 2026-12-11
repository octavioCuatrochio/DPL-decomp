//! The rewrite rules: Ghidra C -> port C++. One function per Python function of tools/autoport.py.
use crate::model::Model;
use crate::util::*;
use regex::{Captures, Regex};
use std::collections::{HashMap, HashSet};
use std::sync::LazyLock;

macro_rules! rx {
    ($name:ident, $re:expr) => {
        static $name: LazyLock<Regex> = LazyLock::new(|| Regex::new($re).unwrap());
    };
}

// Ghidra shows AnimLib::Id::operator uint32() as const(&id)
rx!(RE_CONST_ID, r"\bconst\(&\s*([\w:]+)\s*\)");

pub struct Ctx<'a> {
    pub cls: Option<String>,
    pub method: Option<String>,
    pub cmethods: Option<&'a HashMap<String, bool>>,
    pub skel_body: String,
    pub ret: String,
    pub qname: String,
}

/// C++ name lookup from inside the function (see autoport.py scoped).
pub fn scoped(m: &Model, q: &str, ctx: &Ctx) -> Option<String> {
    if ctx.qname.is_empty() {
        return None;
    }
    let parts: Vec<&str> = ctx.qname.split("::").collect();
    let scope = &parts[..parts.len() - 1];
    for k in (1..=scope.len()).rev() {
        let cand = format!("{}::{}", scope[..k].join("::"), q);
        if let Some(g) = m.gmap.get(&cand) {
            return Some(g.clone());
        }
        if let Some(f) = m.fn_orig.get(&cand) {
            return Some(f.clone());
        }
        if let Some(t) = m.orig2port.get(&cand) {
            if m.types.contains(t) {
                return Some(t.clone());
            }
        }
    }
    None
}

// ------------------------------------------------------------------------------ Ghidra parsing
rx!(RE_COMMENT, r"(?s)/\*.*?\*/");

pub fn parse_ghidra(text: &str) -> Option<(String, String)> {
    let lines: Vec<&str> = text.split('\n').collect();
    let ob = lines.iter().position(|l| *l == "{")?;
    let cb = lines.iter().rposition(|l| *l == "}")?;
    let head = lines[..ob].join("\n");
    let head = RE_COMMENT.replace_all(&head, "");
    let sig = head.split_whitespace().collect::<Vec<_>>().join(" ");
    let body = if ob + 1 <= cb { lines[ob + 1..cb].join("\n") } else { String::new() };
    Some((sig, body))
}

fn outer_parens(sig: &str) -> (isize, isize) {
    let b = sig.as_bytes();
    let j = sig.rfind(')').map_or(-1, |x| x as isize);
    let mut i = j;
    let mut d = 0;
    while i >= 0 {
        let c = b[i as usize];
        if c == b')' {
            d += 1;
        } else if c == b'(' {
            d -= 1;
            if d == 0 {
                break;
            }
        }
        i -= 1;
    }
    (i, j)
}

rx!(RE_PARAM, r"^(.*?)(\w+)\s*$");
rx!(RE_SPARAM, r"^(.*?)(\w+)\s*(\[[^\]]*\])?\s*$");

pub fn sig_params(sig: &str) -> Vec<(String, String)> {
    let (i, j) = outer_parens(sig);
    let inner = sl(sig, i + 1, j).trim();
    if inner.is_empty() || inner == "void" {
        return vec![];
    }
    split_args(inner, true)
        .into_iter()
        .map(|p| match RE_PARAM.captures(&p) {
            Some(m) => (m[1].trim().to_string(), m[2].to_string()),
            None => (p, String::new()),
        })
        .collect()
}

pub fn skel_params(sig: &str) -> Vec<(String, String)> {
    let (i, j) = outer_parens(sig);
    let inner = sl(sig, i + 1, j).trim();
    if inner.is_empty() || inner == "void" {
        return vec![];
    }
    split_args(inner, false)
        .into_iter()
        .map(|p| match RE_SPARAM.captures(&p) {
            Some(m) => (m[1].trim().to_string(), m[2].to_string()),
            None => (p, String::new()),
        })
        .collect()
}

// ------------------------------------------------------------------------------- rewrite rules
// agent.py check's lints (same patterns): a body matching one is stubbed, never emitted as ok
pub static CHECK_LINTS: LazyLock<Vec<(Regex, &'static str)>> = LazyLock::new(|| {
    [
        (r"\b(?:in|unaff|extraout)_(?:register|stack|var|retaddr|hi|lo|[vatsf]\d|vf\d|vc\d)\w*",
         "decompiler artefact (in_/unaff_/extraout_)"),
        (r"\bundefined\d*\b", "Ghidra undefinedN type"),
        (r"\*\(\w+\s*\*\)\s*\(\s*\w+\s*\+\s*0x", "raw PS2 offset access"),
    ]
    .iter()
    .map(|(r, w)| (Regex::new(r).unwrap(), *w))
    .collect()
});
rx!(RE_INTPTR_T, r"^(?:int|uint|undefined4|dword|unsigned int)$");
rx!(RE_CLSPTR_T, r"^(?:struct |class )?([\w:]+) \*$");

/// '(NAME + 0xOFF)' -> '((int)NAME + 0xOFF)': NAME is an object pointer Ghidra typed as an integer, so its
/// '+' is byte arithmetic (on the C++ pointer it would index). rw_ps2_offsets then maps it to the member.
fn int_ptr_offsets(body: &str, n: &str) -> String {
    Regex::new(&format!(r"\(\s*{}\s*\+\s*(0x[0-9a-f]+|\d+)\s*\)", regex::escape(n)))
        .unwrap()
        .replace_all(body, format!("((int){} + ${{1}})", n).as_str())
        .into_owned()
}
static UNTRANSLATABLE: LazyLock<Vec<(Regex, &'static str)>> = LazyLock::new(|| {
    [
        (r"\b(?:in|unaff|extraout)_(?:register|stack|var|retaddr|hi|lo|[vatsf]\d|vf\d|vc\d)\w*", "decompiler artefact (in_/unaff_/extraout_)"),
        (r"\bhalt_baddata\b|\bhalt_unimplemented\b", "bad data / unimplemented instruction"),
        (r"\bPTR_LAB_[0-9a-f]+|Could not recover jumptable", "jump table"),
        (r"\bundefined[3567]\b", "odd-size Ghidra type (3/5/6/7 bytes)"),
        (r"\bcode\s*\*", "raw function pointer (unresolved vtable/indirect call)"),
        (r"\b_?(vcallms|vu0_\w+|__vu0\w*|vclip|vsqi|vlqi|vsqd|vlqd|vilwr|viswr)\b", "VU0 instruction"),
        (r"\b(ppac5|plzcw)\b", "opaque MMI instruction"),
        (r"\*\(\w+\s*\*\)\s*\(\s*\(int\)", "raw PS2 offset access"),
        (r"\(int\)\s*&?\s*\w+(->|\.)", "pointer truncated to int"),
    ]
    .into_iter()
    .map(|(r, w)| (Regex::new(r).unwrap(), w))
    .collect()
});

fn undef(w: &str) -> Option<&'static str> {
    Some(match w {
        "undefined" | "undefined1" => "uint8_t",
        "undefined2" => "uint16_t",
        "undefined4" => "uint32_t",
        "undefined8" => "uint64_t",
        "unsigned_int" => "unsigned int",
        "unsigned_char" => "unsigned char",
        "unsigned_short" | "short_unsigned_int" | "unsigned_short_int" => "unsigned short",
        "unsigned_long" | "long_unsigned_int" | "unsigned_long_int" => "unsigned long",
        "float10" => "long double",
        "short_int" => "short",
        "signed_char" => "signed char",
        "long_int" => "long",
        "long_long_int" => "long long",
        "long_long_unsigned_int" => "unsigned long long",
        _ => return None,
    })
}

rx!(RE_TEMPLATE_START, r"\b([A-Za-z_]\w*(?:::\w+)*)<");
rx!(RE_TPL_BAD, r"[;(){}]|\s[<>=]");
rx!(RE_TRAIL_US, r"_+$");
rx!(RE_QUAL, r"\b((?:[A-Za-z_]\w*::)+~?[A-Za-z_]\w*)");
rx!(RE_FLOAT, r"\d+\.\d*(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+");
rx!(RE_VCALL, r"\(\*(?:\(code \*\))?\(");
rx!(RE_VC_INNER, r"(?s)^(.*)->__vtable->(\w+)$");
rx!(RE_VC_TAIL, r"^\.__pfn\)\s*\(");

rx!(RE_SRET_DECL, r"(?m)^  (?:struct |class )?(\w+) (\w+);$");
rx!(RE_SRET_CALL, r"(?m)^([ \t]*)(\w+)\(\s*(?:&(\w+)|(__return_storage_ptr__))\s*,");

/// 'F(&X, a, b);' (a statement) -> 'X = F(a, b);' when F returns a struct by value (GCC passes the result's
/// address first) and the local X is declared with that struct type.
pub fn rw_sret_calls(m: &Model, s: &str, ret: &str) -> String {
    let mut decl: HashMap<String, String> = HashMap::new();
    for c in RE_SRET_DECL.captures_iter(s) {
        decl.insert(c[2].to_string(), c[1].to_string());
    }
    let mut out = String::with_capacity(s.len());
    let mut pos = 0usize;
    for c in RE_SRET_CALL.captures_iter(s) {
        let whole = c.get(0).unwrap();
        if whole.start() < pos {
            continue;
        }
        let (ind, f) = (&c[1], &c[2]);
        // 'F(__return_storage_ptr__, ...)': the function's own result (the prologue declares '__ret' for it)
        let own_ret = c.get(4).is_some();
        let x = if own_ret { "__ret" } else { &c[3] };
        let po = whole.start() + ind.len() + f.len();
        let e = match_paren(s, po);
        if e < 0 || !s[e as usize + 1..].starts_with(';') {
            continue;
        }
        let e = e as usize;
        let args = split_args(&s[po + 1..e], false);
        let ret_t = ret.trim().trim_start_matches("struct ").trim_start_matches("class ").to_string();
        let t = if own_ret {
            &ret_t
        } else {
            match decl.get(x) {
                Some(t) => t,
                None => continue,
            }
        };
        let ok = args.len() >= 1 && m.sret.get(f).map_or(false, |set| set.contains(&(t.clone(), args.len() - 1)));
        if !ok {
            continue;
        }
        let rest: Vec<&str> = args[1..].iter().map(|a| a.trim()).collect();
        out.push_str(&s[pos..whole.start()]);
        out.push_str(&format!("{}{} = {}({})", ind, x, f, rest.join(", ")));
        pos = e + 1;
    }
    out.push_str(&s[pos..]);
    out
}

rx!(RE_VPTRPTR_DECL, r"(?m)^(  )(\w+)__vtable \*\*(\w+;)$");
rx!(RE_VPTRPTR_CAST, r"\((\w+)__vtable \*\*\)");

/// 'X__vtable **p' (Ghidra's type for a pointer to an object whose vtable pointer is at offset 0) -> 'X *p', and the
/// casts '(X__vtable **)' likewise, when X is a known class. Using it as a vtable afterwards does not compile.
pub fn rw_vptr_ptrs(m: &Model, s: &str) -> String {
    let s = RE_VPTRPTR_DECL.replace_all(s, |c: &Captures| {
        if m.types.contains(&c[2]) { format!("{}{} *{}", &c[1], &c[2], &c[3]) } else { c[0].to_string() }
    });
    RE_VPTRPTR_CAST
        .replace_all(&s, |c: &Captures| if m.types.contains(&c[1]) { format!("({} *)", &c[1]) } else { c[0].to_string() })
        .into_owned()
}

fn all_bases(m: &Model, cls: &str, depth: u32) -> Vec<String> {
    let mut out = vec![];
    if depth > 10 {
        return out;
    }
    if let Some(l) = m.layout.get(cls) {
        for b in &l.bases {
            out.push(b.clone());
            out.extend(all_bases(m, b, depth + 1));
        }
    }
    out
}

rx!(RE_SBASE, r"\((\w+) \*\)\s*\(\s*\(int\)\s*((?:_7hamster_g_aSingletons|hamster::g_aSingletons)\[(0x[0-9a-f]+|\d+)\])\s*\+\s*(0x[0-9a-f]+|\d+)\s*\)");

/// '(T *)((int)g_aSingletons[N] + K)': T a base class (once) of the singleton's class -> '((T *)((Cls *)(S)))'; C++
/// does the base adjustment that K is on the PS2.
pub fn rw_singleton_bases(m: &Model, s: &str) -> String {
    RE_SBASE
        .replace_all(s, |c: &Captures| {
            let cls = match parse_int0(&c[3]).and_then(|i| m.singleton.get(&i)) {
                Some(cls) => cls.clone(),
                None => return c[0].to_string(),
            };
            if all_bases(m, &cls, 0).iter().filter(|b| **b == c[1]).count() != 1 {
                return c[0].to_string();
            }
            format!("(({} *)(({} *)({})))", &c[1], cls, &c[2])
        })
        .into_owned()
}

rx!(RE_BCLANE, r"\bBITCAST\((\w+),\s*AP_LN<(\d+),(\d+)>\(");

/// 'BITCAST(T, AP_LN<o,n>(x))' (the comma in the template arguments splits the macro) -> '((T)AP_LN<o,n>(x))', when
/// T is n bytes: the lane proxy converts by a same-size bit copy (float) or the n bytes as an integer.
pub fn rw_bitcast_lanes(s: &str) -> String {
    fn lane_size(t: &str) -> Option<u32> {
        match t {
            "float" | "MAreal" | "int" | "uint" | "int32_t" | "uint32_t" | "int32" | "uint32" => Some(4),
            "double" | "long" | "ulong" | "int64_t" | "uint64_t" => Some(8),
            _ => None,
        }
    }
    let mut out = String::with_capacity(s.len());
    let mut pos = 0usize;
    for c in RE_BCLANE.captures_iter(s) {
        let whole = c.get(0).unwrap();
        if whole.start() < pos {
            continue;
        }
        if lane_size(&c[1]) != c[3].parse::<u32>().ok() {
            continue;
        }
        let p = whole.start() + "BITCAST".len();
        let e = match_paren(s, p);
        if e < 0 {
            continue;
        }
        // the operand starts at 'AP_LN' (Python's lookahead): skip 'BITCAST(T,' and the spaces
        let ap = whole.start() + whole.as_str().find("AP_LN").unwrap();
        out.push_str(&s[pos..whole.start()]);
        out.push_str(&format!("(({}){})", &c[1], s[ap..e as usize].trim()));
        pos = e as usize + 1;
    }
    out.push_str(&s[pos..]);
    out
}

rx!(RE_THIS_ASG, r"\bthis\s*=");
rx!(RE_THIS_WORD, r"\bthis\b");
rx!(RE_THIS_L, r"\bthis_l\b");

/// Ghidra reuses the 'this' register as a working variable ('this = (Cls *)this->m_next;'), which C++ cannot assign:
/// work on a local copy 'this_l' instead (only when no string literal holds the word).
pub fn rw_this_assigned(s: &str, ctx: &Ctx) -> String {
    let cls = match &ctx.cls {
        Some(c) => c,
        None => return s.to_string(),
    };
    let plain = strip_strings(s);
    let assigned = RE_THIS_ASG.find_iter(&plain).any(|x| {
        let before = plain[..x.start()].chars().last();
        let after = plain[x.end()..].chars().next();
        !matches!(before, Some('.') | Some('>')) && after != Some('=')
    });
    if !assigned {
        return s.to_string();
    }
    if RE_THIS_WORD.find_iter(s).count() != RE_THIS_WORD.find_iter(&plain).count() || RE_THIS_L.is_match(s) {
        return s.to_string();
    }
    format!("  {} *this_l = this;\n{}", cls, RE_THIS_WORD.replace_all(s, "this_l"))
}

rx!(RE_TSTATIC, r"^::(\w+)\(");
rx!(RE_TMPGUARD, r"\b__tmp_\d+_\d+\b");
rx!(RE_RCALL, r"\(\(\w+ \*\)\(((?:_7hamster_g_aSingletons|hamster::g_aSingletons)\[\w+\]|\w+)\)\)->(?:\w+::)?~?\w+\(");

/// '((C *)(S))->M((int)S + (int)*(short *)(*(int *)S + 0xN), a)': GCC 2's this-adjust for the same object S, left as an
/// argument of a call Ghidra resolved -> '((C *)(S))->M(a)' (C++ passes this itself).
pub fn rw_drop_thisadj(s: &str) -> String {
    let mut out = String::with_capacity(s.len());
    let mut pos = 0usize;
    for c in RE_RCALL.captures_iter(s) {
        let whole = c.get(0).unwrap();
        if whole.start() < pos {
            continue;
        }
        let obj = regex::escape(&c[1]);
        let p = whole.end() - 1;
        let e = match_paren(s, p);
        if e < 0 {
            continue;
        }
        let e = e as usize;
        let args: Vec<String> = split_args(&s[p + 1..e], false).iter().map(|a| a.trim().to_string()).collect();
        let adj = Regex::new(&format!(
            r"^\(int\)\s*{o}\s*\+\s*\(int\)\*\(short \*\)\(\*\(int \*\)\s*{o}\s*\+\s*(?:0x[0-9a-f]+|\d+)\)$",
            o = obj
        ))
        .unwrap();
        let keep: Vec<String> = args.iter().filter(|a| !adj.is_match(a)).cloned().collect();
        if keep.len() == args.len() {
            continue;
        }
        out.push_str(&s[pos..p + 1]);
        out.push_str(&keep.join(", "));
        pos = e;
    }
    out.push_str(&s[pos..]);
    drop_delta_adj(&out)
}

rx!(RE_TRAP, r"\btrap\((\d+)\)");
rx!(RE_DCALL, r"\((\w+)\)->(~?\w+)\(");

/// '(P)->M((int)P + (int)(V->M).__delta, a)': the this-adjust of the same object P for the same method M, left as an
/// argument of a split virtual call -> '(P)->M(a)' (C++ passes this itself).
fn drop_delta_adj(s: &str) -> String {
    let mut out = String::with_capacity(s.len());
    let mut pos = 0usize;
    for c in RE_DCALL.captures_iter(s) {
        let whole = c.get(0).unwrap();
        if whole.start() < pos {
            continue;
        }
        let p = whole.end() - 1;
        let e = match_paren(s, p);
        if e < 0 {
            continue;
        }
        let e = e as usize;
        let args: Vec<String> = split_args(&s[p + 1..e], false).iter().map(|a| a.trim().to_string()).collect();
        let adj = Regex::new(&format!(
            r"^\(int\)\s*{o}\s*\+\s*\(int\)\(\w+->{m}\)\.__delta$",
            o = regex::escape(&c[1]),
            m = regex::escape(&c[2])
        ))
        .unwrap();
        let keep: Vec<String> = args.iter().filter(|a| !adj.is_match(a)).cloned().collect();
        if keep.len() == args.len() {
            continue;
        }
        out.push_str(&s[pos..p + 1]);
        out.push_str(&keep.join(", "));
        pos = e;
    }
    out.push_str(&s[pos..]);
    out
}

rx!(RE_CHARLIT, r"'(\\.|[^'\\])'");

/// '(' minus ')' outside string and char literals.
fn paren_depth(line: &str) -> i64 {
    let x = RE_CHARLIT.replace_all(&strip_strings(line), "''").into_owned();
    x.matches('(').count() as i64 - x.matches(')').count() as i64
}

/// A statement Ghidra wrapped over lines (a call's arguments) on one line, so the compile loop's line fixes see
/// all of it. Whitespace only; a group with a comment in it, or that never closes, is left as it is.
pub fn join_wrapped(s: &str) -> String {
    let lines: Vec<&str> = s.split('\n').collect();
    let mut out: Vec<String> = vec![];
    let mut i = 0;
    while i < lines.len() {
        let line = lines[i];
        let mut d = paren_depth(line);
        if strip_strings(line).contains("//") || strip_strings(line).contains("/*") || d <= 0 {
            out.push(line.to_string());
            i += 1;
            continue;
        }
        let mut j = i + 1;
        let mut joined = line.trim_end().to_string();
        let mut ok = false;
        while j < lines.len() {
            let t = lines[j].trim();
            let st = strip_strings(t);
            if st.contains("//") || st.contains("/*") {
                break;
            }
            if !joined.ends_with('(') {
                joined.push(' ');
            }
            joined.push_str(t);
            d += paren_depth(t);
            j += 1;
            if d <= 0 {
                ok = true;
                break;
            }
        }
        if ok {
            out.push(joined);
            i = j;
        } else {
            out.push(line.to_string());
            i += 1;
        }
    }
    out.join("\n")
}

static TKEY: std::sync::OnceLock<HashMap<String, Option<String>>> = std::sync::OnceLock::new();
rx!(RE_TKEY_NS, r"^[A-Za-z0-9]+__(.*)$");

/// The dpl.h type whose name has the same letters and digits as `spelling` (any mix of 'A<B, C>', 'A_B_C_',
/// 'ns::A<...>'), also matching a name without its leading namespace: only when exactly one type has that key.
fn type_by_key(m: &Model, spelling: &str) -> Option<String> {
    let idx = TKEY.get_or_init(|| {
        let mut keys: HashMap<String, std::collections::BTreeSet<String>> = HashMap::new();
        for t in &m.types {
            keys.entry(crate::util::name_key(t)).or_default().insert(t.clone());
            if let Some(c) = RE_TKEY_NS.captures(t) {
                keys.entry(crate::util::name_key(&c[1])).or_default().insert(t.clone());
            }
        }
        let mut out: HashMap<String, Option<String>> =
            keys.into_iter().map(|(k, v)| (k, if v.len() == 1 { v.into_iter().next() } else { None })).collect();
        out.entry(String::new()).or_insert(None);
        out
    });
    idx.get(&crate::util::name_key(spelling)).cloned().flatten()
}

/// Method in vtable slot k of `cls`: its own implementation, else the primary base chain's (same slot index under
/// single inheritance; an interface's pure virtual slot has no implementing function of its own).
fn slot_name(m: &Model, cls: &str, k: u32) -> Option<String> {
    let mut c = Some(cls.to_string());
    let mut seen = 0;
    while let Some(cc) = c {
        if seen >= 12 {
            break;
        }
        if let Some(n) = m.vslot.get(&(cc.clone(), k)) {
            return Some(n.clone());
        }
        c = m.layout.get(&cc).and_then(|l| l.bases.first().cloned());
        seen += 1;
    }
    None
}

pub fn rw_templates(m: &Model, s: &str) -> String {
    let mut out = String::with_capacity(s.len());
    let mut pos = 0usize;
    for mt in RE_TEMPLATE_START.find_iter(s) {
        if mt.start() < pos {
            continue;
        }
        let lt = mt.end() - 1;
        let gt = match_paren(s, lt);
        if gt < 0 {
            continue;
        }
        let gt = gt as usize;
        let full = &s[mt.start()..gt + 1];
        if RE_TPL_BAD.is_match(full) {
            continue;
        }
        let name = flat(&full.replace(' ', ""));
        let name2 = RE_TRAIL_US.replace(&name, "_").into_owned();
        let o2p = m.orig2port.get(full).cloned();
        // STABS spells template arguments 'A<B, C<D> >': dpl.h's flattened names keep those spaces' marks
        let mut sp = full.replace(' ', "").replace(',', ", ");
        while sp.contains(">>") {
            sp = sp.replace(">>", "> >");
        }
        let name3 = flat(&sp);
        let cand = [Some(name), Some(name2), o2p, Some(name3)]
            .into_iter()
            .flatten()
            .find(|c| !c.is_empty() && m.types.contains(c))
            .or_else(|| type_by_key(m, full))
            .or_else(|| {
                // a template free function: 'ns::F<A>(...)'
                if s[gt + 1..].starts_with('(') {
                    m.tfunc.get(&crate::util::name_key(full)).cloned().flatten()
                } else {
                    None
                }
            });
        if let Some(c) = cand {
            out.push_str(&s[pos..mt.start()]);
            out.push_str(&c);
            pos = gt + 1;
        } else if let Some(sm) = RE_TSTATIC.captures(&s[gt + 1..]) {
            // a template class's static method: 'ns::C<A>::f(...)'
            let key = crate::util::name_key(&format!("{}::{}", full, &sm[1]));
            if let Some(f) = m.tfunc.get(&key).cloned().flatten() {
                out.push_str(&s[pos..mt.start()]);
                out.push_str(&f);
                pos = gt + 3 + sm[1].len();
            }
        }
    }
    out.push_str(&s[pos..]);
    out
}

pub fn vcall_text(m: &Model, obj: &str, cls: Option<&str>, meth: &str, args: &[String]) -> String {
    let o = match cls {
        Some(c) => format!("(({} *)({}))", c, obj),
        None => format!("({})", obj),
    };
    let mut meth = meth.to_string();
    let base = strip_num_suffix(&meth);
    let cls_has = |name: &str| cls.and_then(|c| m.all_methods(c)).map_or(false, |ms| ms.contains_key(name));
    if base != meth && (cls.is_none() || !cls_has(&meth)) {
        meth = base;
    }
    if meth.starts_with('~') || (m.types.contains(&meth) && !(cls.is_some() && cls_has(&meth))) {
        let flag = args.last().map(|a| a.trim().to_string()).unwrap_or_else(|| "0".into());
        if flag == "1" || flag == "3" {
            return format!("delete {}", o);
        }
        return format!("{}->~{}()", o, meth.trim_start_matches('~'));
    }
    format!("{}->{}({})", o, meth, args.join(", "))
}

fn strip_num_suffix(s: &str) -> String {
    // re.sub(r"_\d+$", "", s)
    let b = s.as_bytes();
    let mut i = b.len();
    while i > 0 && b[i - 1].is_ascii_digit() {
        i -= 1;
    }
    if i < b.len() && i > 0 && b[i - 1] == b'_' {
        s[..i - 1].to_string()
    } else {
        s.to_string()
    }
}

rx!(RE_VC_PASTOBJ, r"^(\w+)(\.m_pPointer)?$");
rx!(RE_VC_PASTTAIL, r"^->__vtable\[(\d+)\]\.(\w+)\.__pfn\)\s*\(");

/// Static class of a local: 'T *v;' or a smart pointer 'CAutoPtr<T,int> v;' / 'CAutoPtr_T_int_ v;' read through m_pPointer.
fn local_class(m: &Model, s: &str, v: &str, via_autoptr: bool) -> Option<String> {
    let ev = regex::escape(v);
    if via_autoptr {
        let rx = Regex::new(&format!(r"(?m)^\s+(?:struct )?(?:hamster::)?CAutoPtr(?:<(\w+),int>|_(\w+)_int_) {ev};$")).unwrap();
        let c = rx.captures(s)?;
        let t = c.get(1).or(c.get(2))?.as_str().to_string();
        return if m.layout.contains_key(&t) { Some(t) } else { None };
    }
    let rx = Regex::new(&format!(r"(?m)^\s+(?:struct |class )?(\w+) \*{ev};$")).unwrap();
    let t = rx.captures(s)?[1].to_string();
    if m.layout.contains_key(&t) { Some(t) } else { None }
}

/// '(*(X->__vtable[k].M).__pfn)(thisadj, args)': Ghidra indexed past the end of the vtable struct of X's static class C
/// (the object is of a class derived from C, with more virtuals). The entry is (k * sizeof(C__vtable) + offset of M)
/// / 8; the method is the one every class deriving from C along primary bases (no pointer adjustment) names at that
/// entry, called through the most basic of those classes.
pub fn rw_vcalls_past(m: &Model, s: &str) -> String {
    let mut s = s.to_string();
    let mut pos = 0usize;
    for _ in 0..400 {
        let (mstart, mend) = match RE_VCALL.find_at(&s, pos) {
            Some(x) => (x.start(), x.end()),
            None => return s,
        };
        pos = mend;
        let a = mend - 1;
        let b = match_paren(&s, a);
        if b < 0 {
            continue;
        }
        let b = b as usize;
        // '(*(code *)(OBJ)->__vtable[k].M.__pfn)(...)': the parenthesis holds the object; the slot follows it
        let inner = s[a + 1..b].trim().to_string();
        let (om, tm) = match (RE_VC_PASTOBJ.captures(&inner), RE_VC_PASTTAIL.captures(&s[b + 1..])) {
            (Some(x), Some(y)) => (x, y),
            _ => continue,
        };
        let callp = b + 1 + tm.get(0).unwrap().end() - 1;
        let e = match_paren(&s, callp);
        if e < 0 {
            continue;
        }
        let e = e as usize;
        let args = split_args(&s[callp + 1..e], false);
        if args.is_empty() || !args[0].contains("__delta") {
            continue;
        }
        let (v, via, k, meth0) = (&om[1], om.get(2).is_some(), tm[1].parse::<u32>().unwrap_or(0), &tm[2]);
        let cls = match local_class(m, &s, v, via) {
            Some(c) => c,
            None => continue,
        };
        let (size, mem) = match m.gh_vt.get(&cls) {
            Some(x) => x,
            None => continue,
        };
        let off = match mem.get(meth0) {
            Some(&o) => o,
            None => continue,
        };
        let entry = (k * size + off) / 8;
        // classes deriving from cls along primary bases that implement the entry
        let mut cands: Vec<(String, String)> = vec![];
        let mut names: Vec<&String> = m.layout.keys().collect();
        names.sort();
        for d in names {
            let mut c = m.layout.get(d).and_then(|l| l.bases.first().cloned());
            let mut on_chain = false;
            let mut depth = 0;
            while let Some(cc) = c {
                if cc == cls {
                    on_chain = true;
                    break;
                }
                depth += 1;
                if depth > 12 {
                    break;
                }
                c = m.layout.get(&cc).and_then(|l| l.bases.first().cloned());
            }
            if !on_chain {
                continue;
            }
            if let Some(n) = slot_name(m, d, entry) {
                cands.push((d.clone(), n));
            }
        }
        if cands.is_empty() || cands.iter().any(|x| x.1 != cands[0].1) {
            continue;
        }
        // the most basic candidate: one whose primary chain holds no other candidate
        let basic: Vec<&(String, String)> = cands
            .iter()
            .filter(|(d, _)| {
                let mut c = m.layout.get(d).and_then(|l| l.bases.first().cloned());
                let mut depth = 0;
                while let Some(cc) = c {
                    if cands.iter().any(|x| x.0 == cc) {
                        return false;
                    }
                    depth += 1;
                    if depth > 12 {
                        break;
                    }
                    c = m.layout.get(&cc).and_then(|l| l.bases.first().cloned());
                }
                true
            })
            .collect();
        if basic.len() != 1 {
            continue;
        }
        let (d, meth) = basic[0].clone();
        let obj = if via { format!("{}.m_pPointer", v) } else { v.to_string() };
        let args: Vec<String> = args.iter().map(|x| rw_vcalls(m, x)).collect();
        let new = vcall_text(m, &obj, Some(&d), &meth, &args[1..]);
        s = format!("{}{}{}", &s[..mstart], new, &s[e + 1..]);
        pos = mstart + new.len();
    }
    s
}

pub fn rw_vcalls(m: &Model, s: &str) -> String {
    // A call of another shape is left and the scan goes on after it. A struct returned by value puts its hidden
    // pointer before thisadj: left too (the function stays a stub).
    let mut s = s.to_string();
    let mut pos = 0usize;
    for _ in 0..400 {
        let (mstart, mend) = match RE_VCALL.find_at(&s, pos) {
            Some(x) => (x.start(), x.end()),
            None => return s,
        };
        pos = mend;
        let a = mend - 1;
        let b = match_paren(&s, a);
        if b < 0 {
            continue;
        }
        let b = b as usize;
        let inner = s[a + 1..b].trim().to_string();
        let mm = RE_VC_INNER.captures(&inner);
        let tm = RE_VC_TAIL.find(&s[b + 1..]);
        let (mm, tm) = match (mm, tm) {
            (Some(x), Some(y)) => (x, y),
            _ => continue,
        };
        let callp = b + 1 + tm.end() - 1;
        let e = match_paren(&s, callp);
        if e < 0 {
            continue;
        }
        let e = e as usize;
        let args: Vec<String> = split_args(&s[callp + 1..e], false).iter().map(|x| rw_vcalls(m, x)).collect();
        let obj = mm[1].trim().to_string();
        if args.len() > 1 && !args[0].contains("__delta") && args[1].contains("__delta") {
            // a struct returned by value: its address first, then thisadj. As a statement: 'X = obj->M(...)'
            let rv = RE_VC_RETADDR.captures(args[0].trim()).map(|c| c[1].to_string());
            let line_start = s[..mstart].rfind('\n').map_or(0, |i| i + 1);
            let rv = match rv {
                Some(rv) if s[line_start..mstart].trim().is_empty() && s[e + 1..].starts_with(';') => rv,
                _ => continue,
            };
            let new = format!("{} = {}", rv, vcall_text(m, &obj, None, &mm[2], &args[2..]));
            s = format!("{}{}{}", &s[..mstart], new, &s[e + 1..]);
            pos = mstart + new.len();
            continue;
        }
        let new = vcall_text(m, &obj, None, &mm[2], if args.is_empty() { &[] } else { &args[1..] });
        s = format!("{}{}{}", &s[..mstart], new, &s[e + 1..]);
        pos = mstart + new.len();
    }
    s
}

rx!(RE_VC_RETADDR, r"^&\s*(\w+)$");
rx!(RE_SLABEL, r"\bs_\w*?_([0-9a-f]{8})\b");
rx!(RE_VTVAR, r"(?m)^  (\w+__vtable) \*(\w+);\n");

pub fn rw_split_vcalls(m: &Model, s: &str) -> String {
    let mut s = s.to_string();
    let vars: Vec<String> = RE_VTVAR.captures_iter(&s).map(|c| c[2].to_string()).collect();
    for v in vars {
        let rx = Regex::new(&format!(r"\(\*(?:\(code \*\))?\({}->(\w+)\)\.__pfn\)\s*\(", v)).unwrap();
        let asg_rx = Regex::new(&format!(r"\b{} = (.+?)->__vtable;", v)).unwrap();
        for _ in 0..200 {
            let c = match rx.captures(&s) {
                Some(c) => c,
                None => break,
            };
            let whole = c.get(0).unwrap();
            let (ms, me) = (whole.start(), whole.end());
            let meth = c[1].to_string();
            let p = me - 1;
            let e = match_paren(&s, p);
            let args = split_args(sl(&s, p as isize + 1, e), false);
            let obj = asg_rx.captures_iter(&s[..ms]).last().map(|a| a[1].to_string());
            let obj = match obj {
                Some(o) if !args.is_empty() => o,
                _ => break,
            };
            let new = if args.len() > 1 && !args[0].contains("__delta") && args[1].contains("__delta") {
                // a struct returned by value: its address first, then thisadj. Only as a whole statement
                // '(*...)(&X, adj, ...);' -> 'X = obj->M(...)'; anything else stays (the function stays a stub)
                let rv = RE_VC_RETADDR.captures(args[0].trim()).map(|c| c[1].to_string());
                let line_start = s[..ms].rfind('\n').map_or(0, |i| i + 1);
                match rv {
                    Some(rv) if s[line_start..ms].trim().is_empty() && e >= 0 && s[e as usize + 1..].starts_with(';') => {
                        format!("{} = {}", rv, vcall_text(m, &obj, None, &meth, &args[2..]))
                    }
                    _ => break,
                }
            } else {
                vcall_text(m, &obj, None, &meth, &args[1..])
            };
            s = format!("{}{}{}", &s[..ms], new, sl(&s, e + 1, s.len() as isize));
        }
        let still = Regex::new(&format!(r"\(\*(?:\(code \*\))?\({}->", v)).unwrap();
        if !still.is_match(&s) {
            let r1 = Regex::new(&format!(r"(?m)^\s*{} = [^;]*;\n", v)).unwrap();
            s = r1.replace_all(&s, "").into_owned();
            let r2 = Regex::new(&format!(r"(?m)^  \w+__vtable \*{};\n", v)).unwrap();
            s = r2.replace_all(&s, "").into_owned();
        }
    }
    s
}

rx!(
    RE_UVCALL,
    r"\(\*\*\(code \*\*\)\((?:\*\(int \*\)|\*)(hamster::g_aSingletons\[(?:0x[0-9a-f]+|\d+)\]|this->\w+|\w+) \+ (0x[0-9a-f]+)\)\)\s*\("
);
rx!(RE_DFLAG, r"^[0-3]$");
rx!(RE_OPCMP, r"^(==|!=|=)\(");
rx!(RE_NULLTYPE_ARG, r"^\(\s*_func_int_\w*NullType\w*\s*\*\)\s*0x0$");
rx!(RE_SINGLETON, r"^hamster::g_aSingletons\[(0x[0-9a-f]+|\d+)\]");
rx!(RE_PTR_DECL, r"(?m)^  ([A-Za-z_][\w:<>, ]*?) \*(\w+);$");

pub fn decl_types(m: &Model, body: &str, gparams: &[(String, String)], ctx: &Ctx) -> HashMap<String, String> {
    let mut out: Vec<(String, String)> = vec![];
    let mut set = |k: String, v: String, out: &mut Vec<(String, String)>| {
        if let Some(x) = out.iter_mut().find(|x| x.0 == k) {
            x.1 = v;
        } else {
            out.push((k, v));
        }
    };
    if let Some(c) = &ctx.cls {
        set("this".into(), c.clone(), &mut out);
    }
    for (t, n) in gparams {
        set(n.clone(), t.clone(), &mut out);
    }
    for c in RE_PTR_DECL.captures_iter(body) {
        set(c[2].to_string(), c[1].to_string(), &mut out);
    }
    let mut res = HashMap::new();
    for (n, t) in out {
        let t = t.trim_end_matches(['*', ' ']).trim().to_string();
        let t = m.orig2port.get(&t).or_else(|| m.gnames.get(&t)).cloned().unwrap_or_else(|| flat(&t));
        if m.types.contains(&t) {
            res.insert(n, t);
        }
    }
    // an untyped local ('void *pvVar3') assigned once, from a singleton of known class: that class
    for c in RE_SINGLETON_ASSIGN.captures_iter(body) {
        let n = c[1].to_string();
        let cls = match parse_int0(&c[2]).and_then(|i| m.singleton.get(&i)) {
            Some(cls) => cls.clone(),
            None => continue,
        };
        if res.contains_key(&n) || !m.types.contains(&cls) {
            continue;
        }
        let rx = Regex::new(&format!(r"\b{}\s*=", regex::escape(&n))).unwrap();
        let assigns = rx
            .find_iter(body)
            .filter(|x| {
                let before = body[..x.start()].chars().last();
                let after = body[x.end()..].chars().next();
                !matches!(before, Some('.') | Some('>')) && after != Some('=')
            })
            .count();
        if assigns == 1 {
            res.insert(n, cls);
        }
    }
    res
}
rx!(RE_SINGLETON_ASSIGN, r"(?m)^\s*(\w+) = (?:hamster::g_aSingletons|_7hamster_g_aSingletons)\[(0x[0-9a-f]+|\d+)\];$");


rx!(RE_PAIR_ASG, r"(?m)^[ \t]*(\w+) = (?:\*\(int \*\)(\w+)|(\w+)->(\w+));[ \t]*\n");

/// 'V = *(int *)P;' (or 'V = P->m_nChunkID;': Ghidra's name for the vptr word at offset 0 of a class whose base it
/// lost) and, in the statement right after it, '(**(code **)(V + N))((int)P + (int)*(short *)(V + N-4), args...)':
/// GCC 2's virtual call 'P->M(args)' (V is the vtable word, the short its this-adjust). Nothing but the start of that
/// statement lies between the two, so P and the object are the same at both. V is only an intermediate: when every
/// use of V is such a pair, the loads go. P must be a local/param of known class C; slot (N-4)/8 of C names M
/// (slot_name, as rw_untyped_vcalls does for singletons).
pub fn rw_pair_vcalls(m: &Model, s: &str, types: &HashMap<String, String>) -> String {
    let mut vars: Vec<String> = vec![];
    for c in RE_PAIR_ASG.captures_iter(s) {
        if !vars.contains(&c[1].to_string()) {
            vars.push(c[1].to_string());
        }
    }
    let mut s = s.to_string();
    for v in vars {
      for dead_only in [true, false] {
        let ev = regex::escape(&v);
        let word = Regex::new(&format!(r"\b{}\b", ev)).unwrap();
        let asg = Regex::new(&format!(
            r"(?m)^[ \t]*{ev} = (?:\*\(int \*\)(\w+)|(\w+)->(\w+));[ \t]*\n"
        ))
        .unwrap();
        let callrx = Regex::new(&format!(r"\(\*\*\(code \*\*\)\({ev} \+ (0x[0-9a-f]+|\d+)\)\)\(")).unwrap();
        let adjrx = Regex::new(&format!(r"^\(int\)(&?)(\w+)(?:->(\w+))? \+ \(int\)\*\(short \*\)\({ev} \+ (0x[0-9a-f]+|\d+)\)$")).unwrap();
        let mut t = s.clone();
        let mut done = 0;
        let pre_dead = Regex::new(&format!(r"^\s*{ev} = (?:\([\w ]+\s*\*?\))?\s*$")).unwrap();
        'again: for _ in 0..64 {
            for c in asg.captures_iter(&t) {
                let whole = c.get(0).unwrap();
                let (p, via_field) = match (c.get(1), c.get(2)) {
                    (Some(x), _) => (x.as_str().to_string(), false),
                    (_, Some(x)) => (x.as_str().to_string(), true),
                    _ => continue,
                };
                let cls = match types.get(&p).cloned().or_else(|| straight_singleton_class(m, &t[..whole.start()], &p)) {
                    Some(x) => x,
                    None => continue,
                };
                // 'V = P->f;': f must be the word at offset 0 of P's class (its primary-base chain): the vptr
                let field = c.get(3).map(|x| x.as_str().to_string());
                if let Some(f) = &field {
                    if !field_at_offset0(m, &cls, f) {
                        continue;
                    }
                }
                let rest = &t[whole.end()..];
                let cm = match callrx.captures(rest) {
                    Some(x) => x,
                    None => continue,
                };
                let cmw = cm.get(0).unwrap();
                let pre = &rest[..cmw.start()];
                if pre.contains(';') || pre.contains('{') || pre.contains('}') || pre.matches('\n').count() > 1 {
                    continue;
                }
                // the statement overwrites V with the call's result: then V's vtable value is dead after the call
                let is_dead = pre_dead.is_match(pre);
                if !is_dead && word.is_match(pre) {
                    continue;
                }
                let off = match parse_int0(&cm[1]) {
                    Some(o) => o as i64,
                    None => continue,
                };
                if (off - 4).rem_euclid(8) != 0 {
                    continue;
                }
                let pa = whole.end() + cmw.end() - 1;
                let e = match_paren(&t, pa);
                if e < 0 {
                    continue;
                }
                let e = e as usize;
                let args = split_args(&t[pa + 1..e], false);
                if args.is_empty() || args[1..].iter().any(|a| word.is_match(a)) {
                    continue;
                }
                // V's vtable value is dead after the call when the statement overwrites V, or when V is mentioned
                // nowhere before this pair (but its declaration) and the next mention after the call is, along
                // straight-line code (no braces, jumps or labels), a plain assignment not reading V
                let dead_here = is_dead || {
                    let before_ok = t[..whole.start()].lines().all(|l| {
                        !word.is_match(l) || Regex::new(&format!(r"^\s*[\w: <>,]+?\s\**{ev};$")).unwrap().is_match(l)
                    });
                    let tail = &t[e + 1..];
                    before_ok
                        && match word.find(tail) {
                            None => true,
                            Some(mm) => {
                                let seg = &tail[..mm.start()];
                                let ls = seg.rfind('\n').map_or(0, |i| i + 1);
                                let rest_stmt = &tail[mm.start()..];
                                let stmt_end = rest_stmt.find(';').unwrap_or(rest_stmt.len());
                                !RE_CTRL_FLOW.is_match(seg)
                                    && seg[ls..].trim().is_empty()
                                    && seg.trim_end().ends_with(|c| c == ';')
                                    && Regex::new(&format!(r"^{ev} = ")).unwrap().is_match(rest_stmt)
                                    && !word.is_match(&rest_stmt[ev.len().min(rest_stmt.len())..stmt_end])
                            }
                        }
                };
                if dead_only && !dead_here {
                    continue;
                }
                let a0 = args[0].split_whitespace().collect::<Vec<_>>().join(" ");
                let ok = adjrx.captures(&a0).map_or(false, |a| {
                    a[2] == p
                        && parse_int0(&a[4]).map(|x| x as i64) == Some(off - 4)
                        && (if via_field {
                            !a[1].is_empty() && a.get(3).map(|x| x.as_str()) == field.as_deref()
                        } else {
                            a[1].is_empty() && a.get(3).is_none()
                        })
                });
                if !ok {
                    continue;
                }
                let asg_p = Regex::new(&format!(r"\b{}\s*=[^=]", regex::escape(&p))).unwrap();
                if args[1..].iter().any(|a| asg_p.is_match(a)) {
                    continue;
                }
                let meth = match slot_name(m, &cls, (off - 4).div_euclid(8) as u32) {
                    Some(x) => x,
                    None => {
                        let dtor = format!("~{}", cls);
                        if off == 0xc
                            && args.len() == 2
                            && RE_DFLAG.is_match(args[1].trim())
                            && m.all_methods(&cls).map_or(false, |x| x.contains_key(&dtor))
                        {
                            dtor
                        } else {
                            continue;
                        }
                    }
                };
                let new = vcall_text(m, &p, Some(&cls), &meth, &args[1..]);
                t = format!("{}{}{}{}", &t[..whole.start()], pre, new, &t[e + 1..]);
                done += 1;
                continue 'again;
            }
            break;
        }
        // dead_only: V's vtable value is dead after each rewritten call; else V must have no use left but its declaration
        if done > 0 && (dead_only || word.find_iter(&t).count() <= 1) {
            s = t;
        }
      }
    }
    s
}

/// Member 'f' sits at PS2 offset 0 of 'cls': among its own fields at offset 0, or along the primary-base chain
/// (the primary base starts at offset 0 too).
fn field_at_offset0(m: &Model, cls: &str, f: &str) -> bool {
    if f == "field_0x0" || m.gh_first.get(cls).map_or(false, |x| x == f) {
        return true;                       // Ghidra's name for its offset-0 word (by offset, or its struct's first member)
    }
    let mut c = Some(cls.to_string());
    let mut depth = 0;
    while let (Some(cc), true) = (c.clone(), depth < 12) {
        let l = match m.layout.get(&cc) {
            Some(l) => l,
            None => return false,
        };
        if let Some(fd) = l.fields.iter().find(|x| x.2 == f) {
            return fd.0 == 0;
        }
        if l.fields.iter().any(|x| x.0 == 0) {
            return false;                              // offset 0 is another member of this class
        }
        c = l.bases.first().cloned();
        depth += 1;
    }
    false
}

rx!(RE_CTRL_FLOW, r"[{}]|\b(?:if|else|while|for|do|switch|case|goto|return|break|continue)\b|\bLAB_|\bhalt_");

/// Class of local P at a point of the function when its last assignment before that point is a singleton read
/// ('P = hamster::g_aSingletons[N];') and only straight-line statements lie between (no braces, jumps or labels: the
/// assignment dominates the point and nothing else rewrote P; its address is never taken).
fn straight_singleton_class(m: &Model, before: &str, p: &str) -> Option<String> {
    let ep = regex::escape(p);
    let asg = Regex::new(&format!(r"(?m)^[ \t]*{ep} = ([^;\n]*);[ \t]*$")).unwrap();
    let any = Regex::new(&format!(r"(?:^|[^\w.>]){ep}\s*=[^=]")).unwrap();
    let last_any = any.find_iter(before).last()?;
    let line_start = before[..last_any.end()].rfind('\n').map_or(0, |i| i + 1);
    let c = asg.captures(&before[line_start..])?;
    if c.get(0).unwrap().start() != 0 {
        return None;
    }
    let rhs = c[1].trim();
    let sm = RE_SINGLETON.captures(rhs)?;
    if sm.get(0)?.as_str() != rhs {
        return None;
    }
    let after = &before[line_start + c.get(0).unwrap().end()..];
    if RE_CTRL_FLOW.is_match(after)
        || Regex::new(&format!(r"&\s*{ep}\b")).unwrap().is_match(before)
        || Regex::new(&format!(r"\b{ep}\s*(?:\+\+|--|[-+*/|&^]=)|(?:\+\+|--){ep}\b")).unwrap().is_match(after)
    {
        return None;
    }
    let cls = m.singleton.get(&parse_int0(&sm[1])?)?.clone();
    if m.types.contains(&cls) {
        Some(cls)
    } else {
        None
    }
}

pub fn rw_untyped_vcalls(m: &Model, s: &str, types: &HashMap<String, String>) -> String {
    let mut s = crate::extra::rw_hoisted_vtables(s);
    s = rw_pair_vcalls(m, &s, types);
    'outer: for _ in 0..200 {
        for c in RE_UVCALL.captures_iter(&s) {
            let g = c[1].to_string();
            let off = u32::from_str_radix(&c[2][2..], 16).unwrap() as i64;
            let cls = match RE_SINGLETON.captures(&g) {
                Some(sm) => parse_int0(&sm[1]).and_then(|i| m.singleton.get(&i).cloned()),
                None => types.get(&g).cloned(),
            };
            let cls = match cls {
                Some(c) if (off - 4).rem_euclid(8) == 0 => c,
                _ => continue,
            };
            let meth = slot_name(m, &cls, (off - 4).div_euclid(8) as u32);
            let whole = c.get(0).unwrap();
            let p = whole.end() - 1;
            let e = match_paren(&s, p);
            if e < 0 {
                continue;
            }
            let e = e as usize;
            let args = split_args(&s[p + 1..e], false);
            // the first argument must be the this-adjust of g: a struct returned by value puts its hidden address
            // first, and dropping that would lose the result
            if args.is_empty() || !Regex::new(&format!(r"(?:^|[^\w.>]){}(?:$|[^\w])", regex::escape(&g))).unwrap().is_match(&args[0]) {
                continue;
            }
            let dtor = format!("~{}", cls);
            let meth = match meth {
                Some(x) => x,
                // vtable slot 1 is the virtual destructor (every typed use in Ghidra's output)
                None if off == 0xc
                    && args.len() == 2
                    && RE_DFLAG.is_match(args[1].trim())
                    && m.all_methods(&cls).map_or(false, |x| x.contains_key(&dtor)) =>
                {
                    dtor
                }
                None => continue,
            };
            let new = vcall_text(m, &g, Some(&cls), &meth, if args.is_empty() { &[] } else { &args[1..] });
            s = format!("{}{}{}", &s[..whole.start()], new, &s[e + 1..]);
            continue 'outer;
        }
        return s;
    }
    s
}

fn lstrip_tilde(s: &str) -> &str {
    s.trim_start_matches('~')
}

pub fn rw_qualified(m: &Model, s: &str, ctx: &Ctx) -> String {
    let mut out = String::with_capacity(s.len());
    let mut pos: isize = 0;
    for mt in RE_QUAL.find_iter(s) {
        if (mt.start() as isize) < pos {
            continue;
        }
        let q = mt.as_str();
        let after = sl(s, mt.end() as isize, mt.end() as isize + 1);
        let mut rep: Option<String> = None;
        let fq = flat(q);
        if let Some(g) = m.gmap.get(q) {
            rep = Some(g.clone());
        } else if m.types.contains(&fq) || m.orig2port.contains_key(q) {
            rep = Some(m.orig2port.get(q).cloned().unwrap_or(fq));
        } else if let Some(f) = m.fn_orig.get(q) {
            rep = Some(f.clone());
        } else if m.funcs.contains(&fq) || m.globals.contains(&fq) {
            rep = Some(fq);
        } else if let Some(sx) = m.suffix_of(q).filter(|x| m.funcs.contains(*x) || m.globals.contains(*x) || m.types.contains(*x)) {
            rep = Some(sx.clone());
        } else if let Some(sc) = scoped(m, q, ctx) {
            rep = Some(sc);
        } else {
            let (cls_q, meth) = q.rsplit_once("::").unwrap();
            let mut cls = m.orig2port.get(cls_q).cloned().unwrap_or_else(|| flat(cls_q));
            if !m.types.contains(&cls) {
                if let Some(sx) = m.suffix_of(cls_q) {
                    if m.types.contains(sx) {
                        cls = sx.clone();
                    }
                }
            }
            let empty = HashMap::new();
            let ms = m.all_methods(&cls).unwrap_or(&empty);
            if meth == "operator" {
                let rest = &s[mt.end()..];
                if let Some(om) = RE_OPCMP.captures(rest) {
                    // 'C::operator!=(p, (NullType *)0)': the STABS-named comparison with the null literal
                    let op = om[1].to_string();
                    let kind = match op.as_str() { "==" => "eq", "!=" => "ne", _ => "as" };
                    let p = mt.end() + op.len();
                    let e = match_paren(s, p);
                    let args: Vec<String> = if e > 0 {
                        split_args(sl(s, p as isize + 1, e), false).iter().map(|x| rw_qualified(m, x, ctx)).collect()
                    } else {
                        vec![]
                    };
                    let cre = Regex::new(&format!(r"^__{}__\d+\w+POQ2\d+\w+8NullType_i$", kind)).unwrap();
                    let cand: Vec<&String> = ms.keys().filter(|n| cre.is_match(n)).collect();
                    if args.len() == 2 && cand.len() == 1 && RE_NULLTYPE_ARG.is_match(args[1].trim()) {
                        out.push_str(sl(s, pos, mt.start() as isize));
                        out.push_str(&format!("({})->{}()", args[0], cand[0]));
                        pos = e + 1;
                        continue;
                    }
                }
                if rest.starts_with("()(") && ms.contains_key("operator") {
                    // a functor call 'Cls::operator()(&obj, args)' -> '(&obj)->operator()(args)'
                    let p = mt.end() + 2;
                    let e = match_paren(s, p);
                    if e > 0 {
                        let args: Vec<String> =
                            split_args(sl(s, p as isize + 1, e), false).iter().map(|x| rw_qualified(m, x, ctx)).collect();
                        if !args.is_empty() {
                            out.push_str(sl(s, pos, mt.start() as isize));
                            out.push_str(&format!("({})->operator()({})", args[0], args[1..].join(", ")));
                            pos = e + 1;
                            continue;
                        }
                    }
                }
                if rest.starts_with("[](") && m.types.contains(&cls) {
                    // 'Cls::operator[](&obj, key)' -> '(&obj)->Cls::operator[](key)' (clang checks the operator exists)
                    let p = mt.end() + 2;
                    let e = match_paren(s, p);
                    if e > 0 {
                        let args: Vec<String> =
                            split_args(sl(s, p as isize + 1, e), false).iter().map(|x| rw_qualified(m, x, ctx)).collect();
                        if args.len() == 2 {
                            out.push_str(sl(s, pos, mt.start() as isize));
                            out.push_str(&format!("({})->{}::operator[]({})", args[0], cls, args[1]));
                            pos = e + 1;
                            continue;
                        }
                    }
                }
            }
            let bare = lstrip_tilde(meth);
            if after == "("
                && m.types.contains(&cls)
                && bare == cls.rsplit("__").next().unwrap()
                && (bare == cls || bare == cls_q.rsplit("::").next().unwrap())
            {
                let p = mt.end();
                let e = match_paren(s, p);
                let args: Vec<String> =
                    split_args(sl(s, p as isize + 1, e), false).iter().map(|x| rw_qualified(m, x, ctx)).collect();
                if !args.is_empty() {
                    out.push_str(sl(s, pos, mt.start() as isize));
                    if meth.starts_with('~') {
                        let flag = if args.len() > 1 { args[1].trim().to_string() } else { "2".into() };
                        if flag == "1" || flag == "3" {
                            out.push_str(&format!("delete (({} *)({}))", cls, args[0]));
                        } else {
                            out.push_str(&format!("(({} *)({}))->~{}()", cls, args[0], cls));
                        }
                    } else {
                        out.push_str(&format!("new ((void *)({})) {}({})", args[0], cls, args[1..].join(", ")));
                    }
                    pos = e + 1;
                    continue;
                }
            }
            if after == "(" {
                if let Some(&st) = ms.get(meth) {
                    if st {
                        rep = Some(format!("{}::{}", cls, meth));
                    } else {
                        let p = mt.end();
                        let e = match_paren(s, p);
                        let args = split_args(sl(s, p as isize + 1, e), false);
                        if !args.is_empty() {
                            let args: Vec<String> = args.iter().map(|x| rw_qualified(m, x, ctx)).collect();
                            out.push_str(sl(s, pos, mt.start() as isize));
                            out.push_str(&format!("(({} *)({}))->{}::{}({})", cls, args[0], cls, meth, args[1..].join(", ")));
                            pos = e + 1;
                            continue;
                        }
                    }
                }
            }
        }
        if let Some(r) = rep {
            out.push_str(sl(s, pos, mt.start() as isize));
            out.push_str(&r);
            pos = mt.end() as isize;
        }
    }
    out.push_str(sl(s, pos, s.len() as isize));
    out
}

rx!(RE_CALLNAME, r"(\w+)\(");

pub fn rw_own_calls(s: &str, ctx: &Ctx) -> String {
    let cm = match ctx.cmethods {
        Some(c) if !c.is_empty() => c,
        _ => return s.to_string(),
    };
    let cls = ctx.cls.as_deref().unwrap_or("");
    let mut out = String::with_capacity(s.len());
    let mut pos: isize = 0;
    for c in RE_CALLNAME.captures_iter(s) {
        let whole = c.get(0).unwrap();
        // Python: (?<![\w.>:])(\w+)\(  -- the match may not start right after these characters
        if let Some(pc) = prev_char(s, whole.start()) {
            if is_word_char(pc) || pc == '.' || pc == '>' || pc == ':' {
                continue;
            }
        }
        if (whole.start() as isize) < pos {
            continue;
        }
        let f = &c[1];
        match cm.get(f) {
            Some(false) => {}
            _ => continue,
        }
        let p = whole.end() - 1;
        let e = match_paren(s, p);
        let args: Vec<String> = split_args(sl(s, p as isize + 1, e), false).iter().map(|x| rw_own_calls(x, ctx)).collect();
        if args.is_empty() {
            continue;
        }
        out.push_str(sl(s, pos, whole.start() as isize));
        if args[0] != "this" {
            out.push_str(&format!("({})->{}::{}({})", args[0], cls, f, args[1..].join(", ")));
        } else {
            out.push_str(&format!("this->{}({})", f, args[1..].join(", ")));
        }
        pos = e + 1;
    }
    out.push_str(sl(s, pos, s.len() as isize));
    out
}

rx!(RE_TEMP, r"^(?:[a-z]{1,4}[A-Z]?Var\d+|[a-zA-Z]+Stack_\w+|local_\w+|this_0\d)$");
rx!(RE_KW_STRIP, r"\b(struct|union|enum|const)\b");
rx!(RE_WS, r"\s+");

fn int_class(b: &str) -> Option<&'static str> {
    Some(match b {
        "int" | "unsignedint" | "uint" | "uint32" | "int32" | "uint32_t" | "int32_t" | "size_t" | "dword" | "unsigned" => "i32",
        "short" | "unsignedshort" | "ushort" | "uint16" | "int16" | "uint16_t" | "int16_t" | "word" => "i16",
        "char" | "unsignedchar" | "signedchar" | "uchar" | "byte" | "sbyte" | "uint8" | "int8" | "uint8_t" | "int8_t" => "i8",
        _ => return None,
    })
}

pub fn norm_type(m: &Model, t: &str) -> String {
    let t = RE_KW_STRIP.replace_all(t, "");
    let t = RE_WS.replace_all(&t, "").into_owned();
    let base0 = t.trim_end_matches(['*', '&']);
    let stars = t.len() - base0.len();
    let mut base = base0.to_string();
    for _ in 0..8 {
        if int_class(&base).is_some() || !m.typedef.contains_key(&base) {
            break;
        }
        base = m.typedef[&base].clone();
    }
    format!("{}{}", int_class(&base).map(|x| x.to_string()).unwrap_or(base), "*".repeat(stars))
}

rx!(RE_STABS_LOCAL, r"(?m)^\t// (.+?)\s*\b(\w+)((?:\[\w*\])*);$");
rx!(RE_IDENT, r"\b[A-Za-z_]\w*\b");
rx!(RE_TEMP_DECL, r"(?m)^  ([^\n;=()\[\]]+?)\s*(\**)(\w+);$");

pub fn rename_temps(m: &Model, s: &str, ctx: &Ctx, taken: &[String], params: &[String]) -> String {
    let mut s = s.to_string();
    let mut stabs: Vec<(String, Vec<String>)> = vec![];
    for c in RE_STABS_LOCAL.captures_iter(&ctx.skel_body) {
        let (t, n) = (norm_type(m, &c[1]), c[2].to_string());
        if !c[3].is_empty() || n == "this" {
            continue;
        }
        match stabs.iter_mut().find(|x| x.0 == n) {
            Some(x) => {
                if !x.1.contains(&t) {
                    x.1.push(t)
                }
            }
            None => stabs.push((n, vec![t])),
        }
    }
    let mut used: HashSet<String> = RE_IDENT.find_iter(&s).map(|x| x.as_str().to_string()).collect();
    used.extend(taken.iter().cloned());
    used.extend(params.iter().cloned());
    let mut by_type: HashMap<String, Vec<String>> = HashMap::new();
    for (n, ts) in &stabs {
        if ts.len() == 1 && !used.contains(n) && !m.types.contains(n) && !m.globals.contains(n) && !m.funcs.contains(n) {
            by_type.entry(ts[0].clone()).or_default().push(n.clone());
        }
    }
    let mut temps: Vec<(String, Vec<String>)> = vec![];
    for c in RE_TEMP_DECL.captures_iter(&s) {
        if RE_TEMP.is_match(&c[3]) {
            let t = norm_type(m, &format!("{}{}", &c[1], &c[2]));
            match temps.iter_mut().find(|x| x.0 == t) {
                Some(x) => x.1.push(c[3].to_string()),
                None => temps.push((t, vec![c[3].to_string()])),
            }
        }
    }
    for (t, ts) in &temps {
        let cands = by_type.get(t).map(|v| v.as_slice()).unwrap_or(&[]);
        if ts.len() == 1 && cands.len() == 1 {
            let r = Regex::new(&format!(r"\b{}\b", ts[0])).unwrap();
            s = r.replace_all(&s, regex::NoExpand(&cands[0])).into_owned();
        }
    }
    s
}

rx!(RE_DECL_LINE, r"(?m)^  ([A-Za-z_][\w:<>, *&]*?)\b([A-Za-z_]\w*)(?:\[\w*\])?;\n");
const STMT_KW: &[&str] = &["return", "goto", "break", "continue", "delete", "throw", "case", "else", "do"];

pub fn drop_unused_locals(s: &str) -> String {
    let mut s = s.to_string();
    let decls: Vec<(String, String)> =
        RE_DECL_LINE.captures_iter(&s)
            .filter(|c| !STMT_KW.contains(&c[1].split_whitespace().next().unwrap_or("")))
            .map(|c| (c[0].to_string(), c[2].to_string()))
            .collect();
    for (whole, name) in decls {
        let r = Regex::new(&format!(r"\b{}\b", regex::escape(&name))).unwrap();
        if r.find_iter(&s).count() == 1 {
            s = s.replacen(&whole, "", 1);
        }
    }
    s
}

pub fn postfix_start(s: &str, i: usize) -> usize {
    let b = s.as_bytes();
    let mut j = i;
    while j > 0 {
        let c = b[j - 1];
        if c.is_ascii_alphanumeric() || c == b'_' || c == b'.' {
            j -= 1;
        } else if c == b'>' && j > 1 && b[j - 2] == b'-' {
            j -= 2;
        } else if c == b')' || c == b']' {
            let o = if c == b')' { b'(' } else { b'[' };
            let (mut d, mut k) = (0i32, j as isize - 1);
            while k >= 0 {
                let ch = b[k as usize];
                if ch == c {
                    d += 1;
                } else if ch == o {
                    d -= 1;
                    if d == 0 {
                        break;
                    }
                }
                k -= 1;
            }
            if k < 0 {
                break;
            }
            j = k as usize;
        } else {
            break;
        }
    }
    j
}

pub fn rw_vec_index(m: &Model, s: &str) -> String {
    let rx = match &m.v128_rx {
        Some(r) => r,
        None => return s.to_string(),
    };
    let mut s = s.to_string();
    let mut pos = 0usize;
    for _ in 0..5000 {
        let c = match rx.captures_at(&s, pos.min(s.len())) {
            Some(c) => c,
            None => return s,
        };
        let whole = c.get(0).unwrap();
        let b = postfix_start(&s, whole.start());
        let mut e = whole.end() - 1;
        if m.v128_map[&c[1]] {
            let pe = match_paren(&s, e);
            e = (pe + 1) as usize;
            if sl(&s, e as isize, e as isize + 1) != "[" {
                pos = e;
                continue;
            }
        }
        s = format!("{}AP_F4({}){}", &s[..b], &s[b..e], &s[e..]);
        pos = e + 7;
    }
    s
}

rx!(RE_CAST_INNER, r"^\s*[A-Za-z_][\w:<>, ]*\s*\**\s*\z");
rx!(RE_WDOT, r"^[\w.]+");
rx!(RE_ARROW, r"^->\s*\w+");
rx!(RE_DOTW, r"^\.\w+");

pub fn operand_end(s: &str, mut i: usize) -> usize {
    let b = s.as_bytes();
    while i < b.len() && b[i] == b' ' {
        i += 1;
    }
    if i < b.len() && b"&*-!~".contains(&b[i]) {
        return operand_end(s, i + 1);
    }
    if i < b.len() && b[i] == b'(' {
        let e = match_paren(s, i);
        let inner = sl(s, i as isize + 1, e);
        if RE_CAST_INNER.is_match(inner) {
            return operand_end(s, (e + 1) as usize);
        }
        i = (e + 1) as usize;
    } else {
        match RE_WDOT.find(sl(s, i as isize, s.len() as isize)) {
            Some(x) => i += x.end(),
            None => return i,
        }
    }
    while i < b.len() {
        if s[i..].starts_with("->") {
            i += RE_ARROW.find(&s[i..]).map_or(2, |x| x.end());
        } else if b[i] == b'.' {
            i += RE_DOTW.find(&s[i..]).map_or(1, |x| x.end());
        } else if b[i] == b'(' || b[i] == b'[' {
            let e = match_paren(s, i);
            if e < 0 {
                break;
            }
            i = e as usize + 1;
        } else {
            break;
        }
    }
    i
}

pub fn arg_end(s: &str, mut i: usize) -> usize {
    let b = s.as_bytes();
    let mut d = 0;
    while i < b.len() {
        let c = b[i];
        if b"([{".contains(&c) {
            d += 1;
        } else if b")]}".contains(&c) {
            if d == 0 {
                return i;
            }
            d -= 1;
        } else if c == b',' && d == 0 {
            return i;
        }
        i += 1;
    }
    i
}

rx!(RE_FX_A1, r"^assigning to '(.+?)'(?: \(aka '.*?'\))? from incompatible type");
rx!(RE_FX_A2, r"^incompatible (?:pointer|integer to pointer|pointer to integer) types? assigning to '(.+?)'");
rx!(RE_FX_A3, r"^cannot initialize a variable of type '(.+?)'");
rx!(RE_FX_ASG, r"^(\s*.*?[^=!<>+\-*/&|^%]=)\s*(.+?);\s*$");
rx!(RE_FX_RET, r"^cannot initialize return object of type '(.+?)'");
rx!(RE_FX_RETL, r"^(\s*return)\s+(.+?);\s*$");
rx!(
    RE_FX_REF,
    r"^non-const lvalue reference to type '(.+?)'(?: \(aka '.*?'\))? cannot bind to a (?:temporary of type|value of unrelated type) '(.+?)'"
);
rx!(RE_FX_NOTPTR, r"^member reference (?:base )?type '.*' (?:\(aka '.*'\) )?is not a pointer; did you mean to use '\.'\?");
rx!(RE_FX_ISPTR, r"^member reference type '.*' (?:\(aka '.*'\) )?is a pointer; did you mean to use '->'\?");
rx!(RE_FX_MANY, r"^too many arguments to function call, expected (?:single argument '\w+'|\d+)");
rx!(RE_FX_SIMPLE_ARG, r"^\s*(?:[\w.\[\]]|->)+\s*$");
rx!(
    RE_FX_ENUM,
    r"^cannot initialize a parameter of type '(\w+)' with an (?:rvalue|lvalue) of type '(int|unsigned int|uint|short|unsigned short|char|unsigned char|uint8_t|uint16_t|uint32_t|int32_t|bool)'"
);
rx!(RE_FX_RESTRICT, r"\s*__restrict\b");
rx!(RE_FX_CHARPTR, r"^(?:const )?char \*$");
rx!(RE_FX_BYTES, r"^(?:(?:const )?(?:(?:unsigned|signed) )?char(?: \*|\[\d+\])|(?:const )?(?:uint8_t|uchar|byte) \*)$");
rx!(RE_FX_REFARG, r"^no matching (?:member )?function for call to '(\w+)' @@(\d+)@@(.+?)@@(.+)$");
rx!(RE_FX_REFBASE, r"\b(?:struct|class|const)\b|[*&\s]");
rx!(RE_FX_APARG, r"^no matching (?:member )?function for call to '(\w+)' @@(\d+)@@(.+?)@@(?:struct )?(\w+)$");
rx!(RE_FX_APCONV, r"^no viable conversion from '(.+?)'(?: \(aka '.*?'\))? to '(?:struct )?(\w+)'$");
rx!(RE_FX_RV, r"^cannot cast from type '(?:struct )?([\w:]+)' to pointer type '(?:struct )?([\w:]+) \*'$");
rx!(RE_FX_RV_LHS, r"^(\s*)(\w+) = $");
rx!(RE_FX_APCAST, r"^cannot cast from type '(?:struct )?(\w+)' to pointer type '(?:struct )?([\w:]+) \*'");
rx!(RE_CONST_WS, r"\bconst\b|\s+");
rx!(
    RE_FX_VEC,
    r"^no matching conversion for C-style cast from '(?:long128|(?:unsigned )?__int128)'(?: \(aka '(?:unsigned )?__int128'\))? to '(?:struct )?(\w+)'"
);
const FX_INTS: &str =
    "(?:int|unsigned int|uint|int32_t|uint32_t|uint32|int32|short|unsigned short|char|unsigned char|uint8_t|uint16_t|bool)";
static RE_FX_HCAST: LazyLock<Regex> = LazyLock::new(|| {
    Regex::new(&format!(r"^no matching conversion for C-style cast from '{FX_INTS}'(?: \(aka '.*?'\))? to '(?:struct )?(\w+)'"))
        .unwrap()
});
static RE_FX_HCONV: LazyLock<Regex> = LazyLock::new(|| {
    Regex::new(&format!(
        r"^(?:no viable conversion from '{FX_INTS}'(?: \(aka '.*?'\))? to '(?:struct )?(\w+)'|cannot initialize a parameter of type '(?:struct )?(\w+)' with an rvalue of type '{FX_INTS}')$"
    ))
    .unwrap()
});

/// line[c:e] and line[e:], with a statement-ending ';' moved from the operand to the tail.
fn semi_split(line: &str, c: usize, e: usize) -> (String, String) {
    let (arg, tail) = (sl(line, c as isize, e as isize), sl(line, e as isize, line.len() as isize));
    let t = arg.trim_end();
    if let Some(x) = t.strip_suffix(';') {
        (x.to_string(), format!(";{}", tail))
    } else {
        (arg.to_string(), tail.to_string())
    }
}
rx!(RE_FX_CAST, r"^no matching conversion for C-style cast from '(.+?)'(?: \(aka '.*?'\))? to '(?:struct )?(\w+)'");

rx!(RE_FX_F4CAST, r"C-style cast from 'unsigned __int128' to 'float\[4\]'");
rx!(RE_FX_F4LINE, r"^(\s*)(.+?) = \(float\s*\[4\]\)\s*(.+?);\s*$");
rx!(RE_FX_STRADDR, r"^cannot initialize a parameter of type '(?:const )?char \*' with an rvalue of type '(?:int|uint|unsigned int)'");
rx!(RE_FX_HEXLIT, r"^0x[0-9a-f]+$");
rx!(RE_FX_ARRAY, r"^(.+?)\[\d+\]$");
rx!(RE_FX_ARRBASE, r"\b(?:struct|class|const)\b|\s");
rx!(RE_FX_FNHEAD, r"^(~?\w+)\(");
rx!(RE_FX_TAUT, r"^result of comparison of constant (65535|255) with expression of type '([^']+)'(?: \(aka '([^']+)'\))? is always");
rx!(RE_FX_TAUT_R, r"^(==|!=|<=|>=|<|>)\s*(0xffff|0xff|65535|255)\b");
rx!(RE_FX_TAUT_L, r"(0xffff|0xff|65535|255)\s*$");
rx!(RE_FX_NOMATCH, r"^no matching (?:member )?function for call to '");
rx!(RE_FX_PTRLOCAL, r"^\w+__p$");

rx!(RE_PURE_CAST, r"\((?:(?:unsigned|signed|struct|const|class)\s+)*\w+(?:\s*\*)*\s*\)");
rx!(RE_PURE_CALL, r"[\w\])]\s*\(|\+\+|--");
rx!(RE_PURE_CHARS, r"^[\w\s.\[\]()*+\-/%&|^<>!~?:]*$");

/// An expression with no side effect: no call, assignment, ++ or -- once the casts '(T *)' are taken out.
fn pure_expr(a: &str) -> bool {
    let x = RE_PURE_CAST.replace_all(a, " ").into_owned();
    if RE_PURE_CALL.is_match(&x) {
        return false;
    }
    let b: Vec<char> = x.chars().collect();
    for i in 0..b.len() {
        if b[i] == '=' {
            let prev = if i > 0 { Some(b[i - 1]) } else { None };
            let next = b.get(i + 1).copied();
            if !matches!(prev, Some('=') | Some('!') | Some('<') | Some('>')) && next != Some('=') {
                return false;
            }
        }
    }
    RE_PURE_CHARS.is_match(&x)
}

/// Repair one line for one clang diagnostic (col is 1-based). None: no rule.
pub fn fix_line(m: &Model, line: &str, col: usize, msg: &str) -> Option<String> {
    let c = col.checked_sub(1)?;
    if RE_FX_F4CAST.is_match(msg) {
        // 'X = (float [4])(v);': the 16 bytes of v as four floats (an array cannot be assigned): copy the bits
        let a = RE_FX_F4LINE.captures(line)?;
        return Some(format!("{}{{ unsigned __int128 ap_v = ({}); memcpy((void *)&({}), &ap_v, 16); }}", &a[1], &a[3], &a[2]));
    }
    if RE_FX_STRADDR.is_match(msg) && c <= line.len() && line.is_char_boundary(c) {
        // the address of a string in the ELF, passed as a number: that string literal
        let e = arg_end(line, c);
        let (arg, tail) = semi_split(line, c, e);
        if RE_FX_HEXLIT.is_match(arg.trim()) {
            let addr = u32::from_str_radix(&arg.trim()[2..], 16).unwrap_or(0);
            if let Some(b) = m.elf.read(addr, 4096) {
                if let Some(nul) = b.iter().position(|&x| x == 0) {
                    let raw = &b[..nul];
                    if !raw.is_empty() && raw.iter().all(|&x| (32..127).contains(&x) || x == 9 || x == 10) {
                        if let Some(lit) = m.elf.string_at(addr) {
                            return Some(format!("{}{}{}", &line[..c], lit, tail));
                        }
                    }
                }
            }
        }
    }
    if msg.starts_with("call to non-static member function without an object argument") && c <= line.len()
        && line.is_char_boundary(c)
    {
        // 'f(&obj, a)': a method Ghidra printed without its (template) class, the object first -> '(&obj)->f(a)'
        let prev_ok = c == 0 || !line[..c].chars().last().map_or(false, |ch| ch.is_alphanumeric() || "_:.>".contains(ch));
        if let (Some(fm), true) = (RE_FX_FNHEAD.captures(&line[c..]), prev_ok) {
            let p = c + fm[1].len();
            let e = match_paren(line, p);
            let args: Vec<String> = if e >= 0 {
                split_args(&line[p + 1..e as usize], false).iter().map(|a| a.trim().to_string()).collect()
            } else {
                vec![]
            };
            if !args.is_empty() && args[0].starts_with('&') {
                return Some(format!("{}({})->{}({}){}", &line[..c], args[0], &fm[1], args[1..].join(", "),
                                    &line[e as usize + 1..]));
            }
        }
    }
    if msg == "use of undeclared identifier 'Count'" && line.get(c..).map_or(false, |x| x.starts_with("Count")) {
        // Ghidra's name for the COP0 Count register ('mfc0 $x, $9'): the cycle counter at 294.912 MHz
        return Some(format!("{}AP_COP0_COUNT(){}", &line[..c], &line[c + 5..]));
    }
    if let Some(r) = RE_FX_TAUT.captures(msg) {
        // a signed 16/8-bit value compared with 0xffff/0xff: never equal in C++, but the PS2 compares the sign-extended
        // value with -1 (Ghidra prints the bit pattern). '== -1' is exactly 'the bits are all ones'.
        let ty = r.get(3).or(r.get(2)).map_or("", |x| x.as_str());
        let signed = matches!(ty, "short" | "signed char" | "char" | "int16_t" | "int8_t");
        let wide = matches!(&r[1], "65535") && matches!(ty, "short" | "int16_t")
            || matches!(&r[1], "255") && matches!(ty, "signed char" | "char" | "int8_t");
        if signed && wide && c <= line.len() && line.is_char_boundary(c) {
            if let Some(k) = RE_FX_TAUT_R.captures(&line[c..]) {
                let st = c + k.get(2).unwrap().start();
                let en = c + k.get(2).unwrap().end();
                return Some(format!("{}-1{}", &line[..st], &line[en..]));
            }
            let before = &line[..c];
            if let Some(k) = RE_FX_TAUT_L.captures(before) {
                let st = k.get(1).unwrap().start();
                let en = k.get(1).unwrap().end();
                return Some(format!("{}-1{}", &line[..st], &line[en..]));
            }
        }
    }
    if RE_FX_NOMATCH.is_match(msg) {
        // a reference parameter's pointer local ('x__p', autoport's own name) passed where an overloaded callee
        // takes the reference: pass '*x__p'
        let found = if c <= line.len() && line.is_char_boundary(c) { line[c..].find('(').map(|i| i + c) } else { None };
        if let Some(p) = found {
            let e = match_paren(line, p);
            if e >= 0 {
                let e = e as usize;
                let args = split_args(&line[p + 1..e], false);
                let old: Vec<String> = args.iter().map(|a| a.trim().to_string()).collect();
                let new: Vec<String> =
                    old.iter().map(|a| if RE_FX_PTRLOCAL.is_match(a) { format!("*{}", a) } else { a.clone() }).collect();
                if new != old {
                    return Some(format!("{}{}{}", &line[..p + 1], new.join(", "), &line[e..]));
                }
            }
        }
    }
    let a = RE_FX_A1.captures(msg).or_else(|| RE_FX_A2.captures(msg)).or_else(|| RE_FX_A3.captures(msg));
    if let Some(a) = a {
        let t = &a[1];
        if let Some(x) = RE_FX_ASG.captures(line) {
            if !x[2].contains(&format!("({})", t)) {
                return Some(format!("{} ({})({});", &x[1], t, &x[2]));
            }
        }
        return None;
    }
    if let Some(r) = RE_FX_RET.captures(msg) {
        return RE_FX_RETL.captures(line).map(|x| format!("{} ({})({});", &x[1], &r[1], &x[2]));
    }
    if let Some(r) = RE_FX_REF.captures(msg) {
        if r[2].trim_end().ends_with('*') {
            if c > line.len() || !line.is_char_boundary(c) {
                return None;
            }
            let e = arg_end(line, c);
            let (arg, tail) = semi_split(line, c, e);
            let arg = arg.trim();
            let new = if let Some(x) = arg.strip_prefix('&') { x.to_string() } else { format!("*({})", arg) };
            return Some(format!("{}{}{}", &line[..c], new, tail));
        }
        if let Some(am) = RE_FX_ARRAY.captures(r[2].trim()) {
            let base = |t: &str| RE_FX_ARRBASE.replace_all(t, "").into_owned();
            if base(&am[1]) == base(&r[1]) {
                // an array where a reference to one element is wanted: the PS2 passed the array's address, element 0
                if c > line.len() || !line.is_char_boundary(c) {
                    return None;
                }
                let e = arg_end(line, c);
                let (arg, tail) = semi_split(line, c, e);
                return Some(format!("{}({})[0]{}", &line[..c], arg.trim(), tail));
            }
        }
    }
    let at = |p: &str| line.get(c..).map_or(false, |x| x.starts_with(p));
    let head = sl(line, 0, c as isize);
    if RE_FX_NOTPTR.is_match(msg) && at("->") {
        return Some(format!("{}.{}", head, sl(line, c as isize + 2, line.len() as isize)));
    }
    if RE_FX_ISPTR.is_match(msg) && at(".") {
        return Some(format!("{}->{}", head, sl(line, c as isize + 1, line.len() as isize)));
    }
    if RE_FX_MANY.is_match(msg) {
        // a register the callee's STABS signature does not take: drop side-effect-free surplus arguments
        let b = line.as_bytes();
        if c > b.len() {
            return None;
        }
        let mut k = c;
        while k > 0 && (b[k - 1] == b' ' || b[k - 1] == b'\t') {
            k -= 1;
        }
        if k == 0 || !(b[k - 1] == b',' || b[k - 1] == b'(') {
            return None;
        }
        let mut end = c;
        let mut extra = vec![];
        let mut e;
        loop {
            e = arg_end(line, end);
            extra.push(&line[end..e]);
            if e < b.len() && b[e] == b',' {
                end = e + 1;
                continue;
            }
            break;
        }
        if !extra.iter().all(|a| RE_FX_SIMPLE_ARG.is_match(a) || pure_expr(a)) {
            return None;
        }
        let keep = if b[k - 1] == b',' { &line[..k - 1] } else { &line[..k] };
        return Some(format!("{}{}", keep, &line[e..]));
    }
    if let Some(r) = RE_FX_ENUM.captures(msg) {
        if m.enums.contains_key(&r[1]) {
            let e = arg_end(line, c);
            let (arg, tail) = semi_split(line, c, e);
            if arg.trim().starts_with(&format!("({})", &r[1])) {
                return None;
            }
            return Some(format!("{}({})({}){}", head, &r[1], arg.trim(), tail));
        }
    }
    if let Some(r) = RE_FX_REFARG.captures(msg) {
        // the one candidate's parameter: a char pointer given bytes (unsigned char *, char[N]), or an enumeration
        // given an integer: the same bytes / the same value, cast
        let (frm, to) = (r[3].trim().to_string(), r[4].trim().to_string());
        let to_c = RE_FX_RESTRICT.replace_all(&to, "").trim().to_string();
        let cast = if RE_FX_CHARPTR.is_match(&to_c) && RE_FX_BYTES.is_match(&frm) {
            Some(to_c.clone())
        } else if m.enums.contains_key(&to_c) && crate::extra::INT_SCALARS.contains(&frm.as_str()) {
            Some(to_c.clone())
        } else {
            None
        };
        if let Some(cast) = cast {
            let ks: Vec<usize> = Regex::new(&format!(r"\b{}\(", regex::escape(&r[1])))
                .unwrap()
                .find_iter(line)
                .map(|x| x.start())
                .collect();
            if ks.len() == 1 {
                let p0 = ks[0] + r[1].len();
                let e0 = match_paren(line, p0);
                let mut args: Vec<String> = if e0 >= 0 {
                    split_args(sl(line, p0 as isize + 1, e0), false).iter().map(|a| a.trim().to_string()).collect()
                } else {
                    vec![]
                };
                let n = r[2].parse::<usize>().unwrap_or(0);
                if n >= 1 && n <= args.len() {
                    args[n - 1] = format!("({})({})", cast, args[n - 1]);
                    return Some(format!("{}{}{}", &line[..p0 + 1], args.join(", "), &line[e0 as usize..]));
                }
            }
        }
    }
    if let Some(r) = RE_FX_REFARG.captures(msg) {
        let base = |t: &str| RE_FX_REFBASE.replace_all(t, "").into_owned();
        if r[3].trim_end().ends_with('*') && r[4].trim_end().ends_with('&') && base(&r[3]) == base(&r[4]) {
            // a pointer where the (only) candidate takes a reference to the same type: the object it points at
            let ks: Vec<usize> = Regex::new(&format!(r"\b{}\(", regex::escape(&r[1])))
                .unwrap()
                .find_iter(line)
                .map(|x| x.start())
                .collect();
            if ks.len() == 1 {
                let p0 = ks[0] + r[1].len();
                let e0 = match_paren(line, p0);
                let mut args: Vec<String> = if e0 >= 0 {
                    split_args(sl(line, p0 as isize + 1, e0), false).iter().map(|a| a.trim().to_string()).collect()
                } else {
                    vec![]
                };
                let n = r[2].parse::<usize>().unwrap_or(0);
                if n >= 1 && n <= args.len() {
                    let a = args[n - 1].clone();
                    args[n - 1] = if let Some(rest) = a.strip_prefix('&') { rest.trim().to_string() } else { format!("*({})", a) };
                    return Some(format!("{}{}{}", &line[..p0 + 1], args.join(", "), &line[e0 as usize..]));
                }
            }
        }
    }
    if let Some(r) = RE_FX_APARG.captures(msg) {
        if m.autoptr.contains(&r[4]) && r[3].trim_end().ends_with('*') {
            let ks: Vec<usize> = Regex::new(&format!(r"\b{}\(", regex::escape(&r[1])))
                .unwrap()
                .find_iter(line)
                .map(|x| x.start())
                .collect();
            if ks.len() != 1 {
                return None;
            }
            let p0 = ks[0] + r[1].len();
            let e0 = match_paren(line, p0);
            if e0 < 0 {
                return None;
            }
            let mut args = split_args(sl(line, p0 as isize + 1, e0), false);
            let n = r[2].parse::<i64>().unwrap() - 1;
            if n >= args.len() as i64 {
                return None;
            }
            let i = if n < 0 { args.len() as i64 + n } else { n };
            if i < 0 {
                return None;
            }
            let t = &r[4];
            args[i as usize] = format!("{t}{{(decltype({t}::m_pPointer))({})}}", args[i as usize].trim());
            return Some(format!("{}{}{}", &line[..p0 + 1], args.join(", "), sl(line, e0, line.len() as isize)));
        }
    }
    if let Some(r) = RE_FX_APCONV.captures(msg) {
        if m.autoptr.contains(&r[2]) && r[1].trim_end().ends_with('*') {
            let e = arg_end(line, c);
            let (arg, tail) = semi_split(line, c, e);
            let t = &r[2];
            return Some(format!("{}{t}{{(decltype({t}::m_pPointer))({})}}{}", head, arg.trim(), tail));
        }
    }
    if let Some(r) = RE_FX_RV.captures(msg) {
        if r[1] == r[2] && m.layout.contains_key(&r[1]) {
            // a struct returned by value that Ghidra shows as a pointer to the hidden result: kept in a local
            let pre = format!("({} *)", &r[2]);
            let a = match RE_FX_RV_LHS.captures(head) {
                Some(a) if at(&pre) => a,
                _ => return None,
            };
            let e = crate::rules::operand_end(line, c + pre.len());
            if sl(line, e as isize, line.len() as isize).trim() != ";" {
                return None;
            }
            let tmp = format!("__rv{:06x}", crate::extra::crc32(line.as_bytes()) & 0xffffff);
            return Some(format!("{}{} {} = {};\n{}{} = &{};", &a[1], &r[1], tmp,
                                sl(line, (c + pre.len()) as isize, e as isize).trim(), &a[1], &a[2], tmp));
        }
    }
    if let Some(r) = RE_FX_APCAST.captures(msg) {
        // the smart pointer's pointee is the cast's class, or a class on its primary-base chain (offset 0: the C++ cast
        // moves nothing, as the PS2's raw cast)
        let target = RE_CONST_WS.replace_all(&r[2], "").into_owned();
        let on_primary = |pointee: &str| {
            let mut c = Some(target.clone());
            let mut depth = 0;
            while let (Some(cc), true) = (c.clone(), depth < 12) {
                if cc == pointee {
                    return true;
                }
                c = m.layout.get(&cc).and_then(|l| l.bases.first().cloned());
                depth += 1;
            }
            false
        };
        if m.autoptr_to.get(&r[1]).map_or(false, |x| *x == target || on_primary(x)) {
            let pre = format!("({} *)", &r[2]);
            if at(&pre) {
                let ce = c + pre.len();
                let e = crate::rules::operand_end(line, ce);
                return Some(format!("{}(({}).m_pPointer){}", &line[..ce], line[ce..e].trim(), &line[e..]));
            }
            return None;
        }
    }
    let wrap = |t: &str, f: &str| -> String {
        // '(T)expr' -> T{(decltype(T::f))(expr)}  (f: the one word of a handle; m_pPointer: AP_VEC handled apart)
        let ce = match_paren(line, c);
        let e = crate::rules::operand_end(line, (ce + 1) as usize);
        format!("{}{}{{(decltype({}::{}))({})}}{}", head, t, t, f, sl(line, ce + 1, e as isize).trim(),
                sl(line, e as isize, line.len() as isize))
    };
    if RE_FX_VEC.is_match(msg) && at("(") {
        let ce = match_paren(line, c);
        let e = crate::rules::operand_end(line, (ce + 1) as usize);
        return Some(format!("{}AP_VEC<{}>({}){}", head, sl(line, c as isize + 1, ce).trim(),
                            sl(line, ce + 1, e as isize).trim(), sl(line, e as isize, line.len() as isize)));
    }
    if let Some(r) = RE_FX_HCAST.captures(msg) {
        if at("(") {
            if let Some(f) = crate::extra::onefield(m, &r[1]) {
                return Some(wrap(&r[1], &f));
            }
        }
    }
    if let Some(r) = RE_FX_HCONV.captures(msg) {
        let t = r.get(1).or_else(|| r.get(2)).unwrap().as_str();
        if let Some(f) = crate::extra::onefield(m, t) {
            let e = arg_end(line, c);
            let (arg, tail) = semi_split(line, c, e);
            return Some(format!("{}{t}{{(decltype({t}::{f}))({})}}{}", head, arg.trim(), tail));
        }
    }
    if let Some(r) = RE_FX_CAST.captures(msg) {
        if m.autoptr.contains(&r[2]) {
            let t = &r[2];
            // the column may point at the cast's '(' or into '(T)': find the '(T)' that holds it
            let pat = format!("({})", t);
            let c = match line.match_indices(&pat).map(|(i, _)| i).find(|&i| i <= c && c < i + pat.len()) {
                Some(i) => i,
                None => return None,
            };
            let ce = match_paren(line, c);
            if ce < 0 {
                return None;
            }
            let e = operand_end(line, ce as usize + 1);
            let operand = sl(line, ce + 1, e as isize).trim();
            return Some(format!("{}{}{{(decltype({}::m_pPointer))({})}}{}", &line[..c], t, t, operand, &line[e..]));
        }
    }
    None
}

pub fn rw_tokens(m: &Model, s: &str, renames: &[(String, String)], locals: &HashSet<String>, ctx: &Ctx) -> String {
    RE_IDENT
        .replace_all(s, |c: &Captures| {
            let mt = c.get(0).unwrap();
            let k = mt.start();
            let w = mt.as_str();
            if k > 0 {
                let b = s.as_bytes();
                if b[k - 1] == b'.' {
                    return w.to_string();
                }
                if k >= 2 && (&b[k - 2..k] == b"->" || &b[k - 2..k] == b"::") {
                    return w.to_string();
                }
            }
            if let Some((_, r)) = renames.iter().find(|(g, _)| g == w) {
                return r.clone();
            }
            if let Some(u) = undef(w) {
                return u.to_string();
            }
            if let Some(g) = m.gnames.get(w) {
                return g.clone();
            }
            if !m.funcs.contains(w) && !m.globals.contains(w) && !m.types.contains(w) && !locals.contains(w) {
                if let Some(r) = m.suffix_of(w) {
                    if m.funcs.contains(r) || m.globals.contains(r) || m.types.contains(r) {
                        return r.clone();
                    }
                }
                if let Some(r) = scoped(m, w, ctx) {
                    return r;
                }
            }
            w.to_string()
        })
        .into_owned()
}

pub fn rw_floats(s: &str) -> String {
    // Python: (?<![\w.])(FLOAT)(?![\w.]) + 'f'
    let mut out = String::with_capacity(s.len() + 16);
    let mut pos = 0;
    for mt in RE_FLOAT.find_iter(s) {
        let ok_before = prev_char(s, mt.start()).map_or(true, |c| !(is_word_char(c) || c == '.'));
        let ok_after = s[mt.end()..].chars().next().map_or(true, |c| !(is_word_char(c) || c == '.'));
        if ok_before && ok_after {
            out.push_str(&s[pos..mt.end()]);
            out.push('f');
            pos = mt.end();
        }
    }
    out.push_str(&s[pos..]);
    out
}

rx!(RE_STRLIT, r#""(\\.|[^"\\])*""#);

pub fn strip_strings(s: &str) -> String {
    RE_STRLIT.replace_all(s, "\"\"").into_owned()
}

rx!(
    RE_VTSTORE,
    r"(?m)^\s*[^;\n]*(?:__vtable|\b_vb\w*)\s*=[^;]*;\s*$|^\s*[^;\n]*=\s*\(\w+\)\s*:*\w+_virtual_table;\s*$"
);
rx!(RE_DELETE_THIS, r"(?m)^\s*if \(\(__in_chrg & 1U?\) != 0\) \{\n\s*__builtin_delete\(this\);\n\s*\}\n");
rx!(
    RE_SUBOBJ_CALL,
    r"(?m)^\s*([\w:]+)::(~?)(\w+)\(((?:\(\w[\w:]* \*\))?\s*(?:this|&this->[\w.]+|&\(this->[\w.]+\)[\w.]*))\s*(?:,\s*([^;]*))?\);\s*$"
);
rx!(RE_RETURN_THIS, r"(?m)^\s*return this;\s*$");
rx!(RE_IN_CHRG, r"\b__in_chrg\b");

pub fn ctor_dtor_body(body: &str) -> (String, Option<String>) {
    let body = RE_DELETE_THIS.replace_all(body, "").into_owned();
    let body = RE_VTSTORE.replace_all(&body, "").into_owned();
    let mut bad: Vec<String> = vec![];
    let body = RE_SUBOBJ_CALL
        .replace_all(&body, |c: &Captures| {
            let cls = c[1].rsplit("::").next().unwrap().to_string();
            let tilde = &c[2];
            let name = &c[3];
            let extra = c.get(5).map_or("", |x| x.as_str()).trim();
            if cls != name {
                return c[0].to_string();
            }
            if !tilde.is_empty() || ["", "__in_chrg", "0", "1", "2", "3"].contains(&extra) {
                return String::new();
            }
            bad.push(format!("{} constructed with arguments", cls));
            c[0].to_string()
        })
        .into_owned();
    if let Some(b) = bad.first() {
        return (body, Some(format!("base/member {}", b)));
    }
    let body = RE_RETURN_THIS.replace_all(&body, "").into_owned();
    let body = RE_IN_CHRG.replace_all(&body, "1").into_owned();
    (body, None)
}

rx!(RE_UNUSED, r"^unused\d+$");
rx!(RE_VU0_SIN, r"\b_vcallms\(0x478,\s*");
rx!(RE_VU0_COS, r"\b_vcallms\(0x530,\s*");
rx!(RE_JOIN_CALL, r"([\w>)\]]|operator(?:==|!=|=))\n\s+\(");
rx!(RE_VT_INLINE, r"(?m)^(\s*)(.+?)->__vtable = \(\w+ \*\)\s*:*([\w:]+?)_virtual_table;");
rx!(RE_THIS_LOCAL, r"(?m)^  [\w:<>, ]+ \*this;$");
rx!(RE_THIS, r"\bthis\b");
rx!(RE_ADDR_VTABLE, r"&\s*(\w+|\(\w+\))->__vtable\b");
rx!(RE_LOCS, r"(?m)^  [^\n;=()]*?\b(\w+)(?:\[\w*\])?;$");
rx!(RE_BLANKS, r"\n(\s*\n){2,}");
rx!(RE_QUAL_LEFT, r"\w::\w");
rx!(RE_QUAL_FIND, r"[\w:~]+::[\w~]+");
rx!(RE_QUAL_OK, r"^\w+::~?\w+$");
rx!(RE_JOIN_QUAL1, r"(\w)::\n\s+([A-Za-z_~])");
rx!(RE_JOIN_QUAL2, r"([\w>])\n\s+::([A-Za-z_~])");
rx!(RE_RET_SRET, r"\breturn __return_storage_ptr__;");

/// -> Ok(body) or Err(reason). `draft` receives the translation before the final checks.
pub fn translate_body(
    m: &Model,
    gtext: &str,
    skel_params: &[(String, String)],
    ctx: &Ctx,
    draft: &mut Option<String>,
) -> Result<String, String> {
    let (sig, mut body) = parse_ghidra(gtext).ok_or_else(|| "no Ghidra body".to_string())?;
    let mut gparams = sig_params(&sig);
    let mut renames: Vec<(String, String)> = vec![];
    let mut prologue: Vec<String> = vec![];
    if gparams.first().map_or(false, |p| p.1 == "__return_storage_ptr__") {
        gparams.remove(0);
        prologue.push(format!("\t{} __ret;\n\t{} *__return_storage_ptr__ = &__ret;", ctx.ret, ctx.ret));
        body = RE_RET_SRET.replace_all(&body, "return __ret;").into_owned();
    }
    if ctx.cls.is_some() && gparams.iter().any(|(t, n)| n == "this" && RE_INTPTR_T.is_match(t.trim())) {
        body = int_ptr_offsets(&body, "this");
    }
    if ctx.cls.is_some() && gparams.first().map_or(false, |p| p.1 == "this") {
        gparams.remove(0);
    }
    let is_ctor = matches!((&ctx.method, &ctx.cls), (Some(me), Some(c)) if me == c);
    let is_dtor = ctx.method.as_deref().map_or(false, |x| x.starts_with('~'));
    if is_ctor || is_dtor {
        gparams.retain(|p| p.1 != "__in_chrg");
        let (b, why) = ctor_dtor_body(&body);
        body = b;
        if let Some(w) = why {
            return Err(w);
        }
    }
    let mut skel: Vec<(String, String)> = skel_params.to_vec();
    let full_skel = skel.clone();
    if gparams.len() != skel.len() {
        let used: Vec<(String, String)> = skel.iter().filter(|p| !RE_UNUSED.is_match(&p.1)).cloned().collect();
        if gparams.len() == used.len() {
            skel = used;
        } else if gparams.len() < skel.len() && skel[gparams.len()..].iter().all(|p| RE_UNUSED.is_match(&p.1)) {
            skel.truncate(gparams.len());
        } else if gparams.len() > skel.len()
            && gparams[skel.len()..]
                .iter()
                .all(|(_, n)| !Regex::new(&format!(r"\b{}\b", regex::escape(n))).unwrap().is_match(&body))
        {
            gparams.truncate(skel.len()); // trailing parameters Ghidra declares but nothing reads
        } else {
            return Err(format!("parameter count differs (Ghidra {}, skeleton {})", gparams.len(), skel.len()));
        }
    }
    let set = |renames: &mut Vec<(String, String)>, k: &str, v: String| {
        if let Some(x) = renames.iter_mut().find(|x| x.0 == k) {
            x.1 = v;
        } else {
            renames.push((k.to_string(), v));
        }
    };
    for ((gt, gn), (st, sn)) in gparams.iter().zip(skel.iter()) {
        if sn.is_empty() {
            return Err("unnamed skeleton parameter".into());
        }
        if let Some(c) = RE_CLSPTR_T.captures(st.trim()) {
            if m.layout.contains_key(&c[1]) && RE_INTPTR_T.is_match(gt.trim()) {
                body = int_ptr_offsets(&body, gn);
            }
        }
        if st.contains('&') && gt.ends_with('*') {
            let nv = if gn == sn { format!("{}__p", gn) } else { gn.clone() };
            set(&mut renames, gn, nv.clone());
            prologue.push(format!("\tauto *{} = &{};", nv, sn));
        } else if gn != sn {
            set(&mut renames, gn, sn.clone());
        }
    }
    body = RE_JOIN_CALL.replace_all(&body, "${1}(").into_owned();
    // a qualified name Ghidra wrapped over lines: 'fuz::\n    fixed_map<...>\n    ::equal_range('
    body = RE_JOIN_QUAL1.replace_all(&body, "${1}::${2}").into_owned();
    body = RE_JOIN_QUAL2.replace_all(&body, "${1}::${2}").into_owned();
    body = RE_VU0_SIN.replace_all(&body, "AP_VU0_SIN(").into_owned();
    body = RE_VU0_COS.replace_all(&body, "AP_VU0_COS(").into_owned();
    if !(is_ctor || is_dtor) {
        body = RE_VT_INLINE
            .replace_all(&body, |c: &Captures| {
                let cls = m.orig2port.get(&c[3]).cloned().unwrap_or_else(|| flat(&c[3]));
                if m.types.contains(&cls) {
                    format!("{}new ((void *)({})) {};", &c[1], &c[2], cls)
                } else {
                    c[0].to_string()
                }
            })
            .into_owned();
    }
    if RE_THIS_LOCAL.is_match(&body) {
        body = RE_THIS.replace_all(&body, "this_").into_owned();
    }
    body = crate::extra::rw_stack_slots(m, &body);
    body = crate::extra::rw_inline_new(m, &body, ctx);
    body = crate::extra::retype_locals(m, &body, ctx);
    body = rw_vptr_ptrs(m, &body);
    body = rw_split_vcalls(m, &body);
    body = crate::extra::rw_dat_strings(m, &body);
    body = crate::extra::rw_dat_floats(m, &body);
    body = crate::extra::rw_dat_values(m, &body);
    body = RE_SLABEL
        .replace_all(&body, |c: &Captures| {
            u32::from_str_radix(&c[1], 16).ok().and_then(|a| m.elf.string_at(a)).unwrap_or_else(|| c[0].to_string())
        })
        .into_owned();
    let mut s = rw_vcalls_past(m, &rw_vcalls(m, &body));
    s = RE_ADDR_VTABLE.replace_all(&s, "${1}").into_owned();
    s = rw_untyped_vcalls(m, &s, &decl_types(m, &body, &gparams, ctx));
    s = rw_templates(m, &s);
    s = rw_qualified(m, &s, ctx);
    s = rw_sret_calls(m, &s, &ctx.ret);
    s = rw_own_calls(&s, ctx);
    let mut locs: HashSet<String> = RE_LOCS.captures_iter(&body).map(|c| c[1].to_string()).collect();
    locs.extend(gparams.iter().map(|p| p.1.clone()));
    locs.extend(skel.iter().map(|p| p.1.clone()));
    s = rw_tokens(m, &s, &renames, &locs, ctx);
    s = RE_CONST_ID.replace_all(&s, "((uint32)(${1}))").into_owned();
    s = rw_floats(&s);
    s = crate::extra::rw_pieces(&s);
    s = rw_bitcast_lanes(&s);
    s = crate::extra::rw_str_args(m, &s);
    s = crate::extra::rw_null_literals(m, &s);
    s = crate::extra::rw_ps2_offsets(m, &s, &full_skel, ctx);
    s = crate::extra::rw_ptr_compare(m, &s, &full_skel, ctx);
    s = rw_sret_calls(m, &s, &ctx.ret);
    s = rw_singleton_bases(m, &s);
    s = crate::extra::rw_in_regs(m, &s, &full_skel, ctx, is_ctor || is_dtor);
    s = rw_vec_index(m, &s);
    s = drop_unused_locals(&s);
    let taken: Vec<String> = renames.iter().map(|x| x.1.clone()).collect();
    let pnames: Vec<String> = skel.iter().map(|p| p.1.clone()).collect();
    s = rename_temps(m, &s, ctx, &taken, &pnames);
    s = RE_BLANKS.replace_all(&s, "\n\n").into_owned();
    s = rw_this_assigned(&s, ctx);
    *draft = Some(s.clone());
    let plain = strip_strings(&s);
    for (r, why) in UNTRANSLATABLE.iter() {
        if r.is_match(&plain) {
            return Err(why.to_string());
        }
    }
    if RE_QUAL_LEFT.is_match(&plain.replace("::~", "::")) {
        if let Some(left) = RE_QUAL_FIND.find(&plain) {
            let left = left.as_str();
            if !RE_QUAL_OK.is_match(left) || !m.types.contains(left.split("::").next().unwrap()) {
                return Err(format!("unresolved qualified name {}", left));
            }
        }
    }
    let mut s = rw_drop_thisadj(&join_wrapped(&s));
    // the MIPS trap ('break' 7: GCC's division-by-zero check; 1: an assert's endless trap loop): stops the program
    s = RE_TRAP.replace_all(&s, "__builtin_trap() /* break $1 */").into_owned();
    // GCC 2's guard for a function-local static's one-time initialisation ('if (__tmp_0_1598 == 0) {...; __tmp_0_1598
    // = 1;}'): a hidden static int, zero at start
    let guards: std::collections::BTreeSet<String> =
        RE_TMPGUARD.find_iter(&strip_strings(&s)).map(|x| x.as_str().to_string()).collect();
    let guards: Vec<String> = guards
        .into_iter()
        .filter(|g| !Regex::new(&format!(r"\bstatic\b[^;\n]*\b{}\b", g)).unwrap().is_match(&s))
        .collect();
    if !guards.is_empty() {
        let decl: String = guards.iter().map(|g| format!("  static int {};\n", g)).collect();
        s = format!("{}{}", decl, s);
    }
    let mut parts: Vec<String> =
        ctx.skel_body.split('\n').filter(|l| l.starts_with("\t//")).map(|l| l.to_string()).collect();
    parts.extend(prologue);
    parts.push(s.trim_end().to_string());
    Ok(parts.join("\n"))
}

/// Ghidra shows the R5900 float->int conversion (cvt.w.s) as BITCAST(int, x): see autoport.py fix_cvt.
pub fn fix_cvt(s: &str, ncvt: usize) -> String {
    let b = s.as_bytes();
    let mut hits: Vec<(usize, usize)> = vec![];
    let pat = "BITCAST(int,";
    let mut from = 0;
    while let Some(off) = s[from..].find(pat) {
        let st = from + off;
        from = st + pat.len();
        if prev_char(s, st).map_or(false, is_word_char) {
            continue;
        }
        let (mut d, mut k) = (0i32, st as isize - 1);
        while k >= 0 {
            match b[k as usize] {
                b')' => d += 1,
                b'(' => {
                    if d == 0 {
                        break;
                    }
                    d -= 1
                }
                _ => {}
            }
            k -= 1;
        }
        if k >= 7 {
            let k = k as usize;
            if &s[k - 7..=k] == "BITCAST(" && s[k + 1..].starts_with("float,") {
                continue;
            }
        }
        hits.push((st, st + pat.len()));
    }
    let distinct: HashSet<&str> = hits
        .iter()
        .map(|&(st, en)| sl(s, en as isize, match_paren(s, st + 7)).trim())
        .collect();
    if hits.is_empty() || distinct.len() > ncvt {
        return s.to_string();
    }
    let mut out = s.to_string();
    for &(st, en) in hits.iter().rev() {
        let e = match_paren(&out, st + 7);
        if e < 0 {
            return s.to_string();
        }
        let e = e as usize;
        out = format!("{}(int)({}){}", &out[..st], out[en..e].trim(), &out[e + 1..]);
    }
    out
}
