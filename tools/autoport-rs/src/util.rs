//! Text helpers with Python semantics (byte offsets; every delimiter the rules look at is ASCII).
use std::collections::HashMap;

/// Python slice s[a:b] with negative indices (only -1 ever occurs: a failed match_paren).
pub fn sl(s: &str, a: isize, b: isize) -> &str {
    let n = s.len() as isize;
    let fix = |i: isize| -> usize {
        let i = if i < 0 { (n + i).max(0) } else { i.min(n) };
        let mut i = i as usize;
        while i < s.len() && !s.is_char_boundary(i) {
            i += 1;
        }
        i
    };
    let (a, b) = (fix(a), fix(b));
    if a >= b {
        ""
    } else {
        &s[a..b]
    }
}

pub fn skip_str(s: &[u8], mut j: usize) -> usize {
    let q = s[j];
    j += 1;
    while j < s.len() && s[j] != q {
        j += if s[j] == b'\\' { 2 } else { 1 };
    }
    j + 1
}

/// s[i] is '(' / '[' / '<' / '{': index of its partner, or -1.
pub fn match_paren(s: &str, i: usize) -> isize {
    let b = s.as_bytes();
    if i >= b.len() {
        return -1;
    }
    let o = b[i];
    let c = match o {
        b'(' => b')',
        b'[' => b']',
        b'<' => b'>',
        b'{' => b'}',
        _ => return -1,
    };
    let (mut d, mut j) = (0i32, i);
    while j < b.len() {
        let ch = b[j];
        if ch == b'"' || ch == b'\'' {
            j = skip_str(b, j);
            continue;
        }
        if ch == o {
            d += 1;
        } else if ch == c {
            d -= 1;
            if d == 0 {
                return j as isize;
            }
        }
        j += 1;
    }
    -1
}

/// 'a,(b,c),d' -> ["a", "(b,c)", "d"] (top level; angle: '<...>' nests too).
pub fn split_args(s: &str, angle: bool) -> Vec<String> {
    let b = s.as_bytes();
    let (op, cl): (&[u8], &[u8]) = if angle { (b"([{<", b")]}>") } else { (b"([{", b")]}") };
    let mut out = Vec::new();
    let mut cur: Vec<u8> = Vec::new();
    let (mut d, mut j) = (0i32, 0usize);
    while j < b.len() {
        let ch = b[j];
        if ch == b'"' || ch == b'\'' {
            let k = skip_str(b, j).min(b.len());
            cur.extend_from_slice(&b[j..k]);
            j = k;
            continue;
        }
        if op.contains(&ch) {
            d += 1;
        } else if cl.contains(&ch) {
            d -= 1;
        }
        if ch == b',' && d == 0 {
            out.push(String::from_utf8_lossy(&cur).trim().to_string());
            cur.clear();
        } else {
            cur.push(ch);
        }
        j += 1;
    }
    let last = String::from_utf8_lossy(&cur).trim().to_string();
    if !last.is_empty() {
        out.push(last);
    }
    out
}

pub fn is_word_char(c: char) -> bool {
    c.is_alphanumeric() || c == '_'
}

pub fn prev_char(s: &str, i: usize) -> Option<char> {
    s[..i].chars().next_back()
}

const KEYWORDS: &[&str] = &[
    "FALSE", "NULL", "TRUE", "abs", "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor", "bool",
    "break", "case", "catch", "char", "char16_t", "char32_t", "class", "compl", "const", "const_cast", "constexpr",
    "continue", "decltype", "default", "delete", "do", "double", "dynamic_cast", "else", "enum", "explicit",
    "export", "extern", "false", "float", "for", "friend", "goto", "if", "inline", "int", "long", "max", "min",
    "mutable", "namespace", "new", "noexcept", "not", "not_eq", "nullptr", "operator", "or", "or_eq", "private",
    "protected", "public", "register", "reinterpret_cast", "return", "short", "signed", "sizeof", "static",
    "static_assert", "static_cast", "struct", "switch", "template", "this", "thread_local", "throw", "true", "try",
    "typedef", "typeid", "typename", "union", "unsigned", "using", "virtual", "void", "volatile", "wchar_t", "while",
    "xor", "xor_eq",
];

/// gen_port_headers.flat: 'A::B<C,int>' -> 'A__B_C_int_'.
pub fn flat(s: &str) -> String {
    let s = s.trim().replace("::", "__");
    let mut o: String = s.chars().map(|c| if c.is_ascii_alphanumeric() || c == '_' { c } else { '_' }).collect();
    if o.is_empty() || o.as_bytes()[0].is_ascii_digit() {
        o.insert(0, '_');
    }
    if KEYWORDS.contains(&o.as_str()) {
        o.push('_');
    }
    o
}

/// os.path.normpath for relative POSIX paths.
pub fn normpath(p: &str) -> String {
    let mut parts: Vec<&str> = Vec::new();
    for c in p.split('/') {
        match c {
            "" | "." => {}
            ".." => {
                if parts.last().map_or(false, |l| *l != "..") {
                    parts.pop();
                } else {
                    parts.push("..");
                }
            }
            x => parts.push(x),
        }
    }
    let j = parts.join("/");
    if p.starts_with('/') {
        format!("/{}", j)
    } else if j.is_empty() {
        ".".into()
    } else {
        j
    }
}

/// csv.DictReader (RFC 4180 quoting) -> rows as maps.
pub fn rows(path: &str, delim: u8) -> Vec<HashMap<String, String>> {
    let data = std::fs::read(path).unwrap_or_else(|e| panic!("{}: {}", path, e));
    let text = String::from_utf8_lossy(&data);
    let recs = parse_csv(&text, delim);
    let mut it = recs.into_iter();
    let head = match it.next() {
        Some(h) => h,
        None => return vec![],
    };
    it.filter(|r| !(r.len() == 1 && r[0].is_empty()) && !r.is_empty())
        .map(|r| {
            let mut m = HashMap::new();
            for (i, h) in head.iter().enumerate() {
                m.insert(h.clone(), r.get(i).cloned().unwrap_or_default());
            }
            m
        })
        .collect()
}

pub fn parse_csv(text: &str, delim: u8) -> Vec<Vec<String>> {
    let b = text.as_bytes();
    let mut out = Vec::new();
    let mut row = Vec::new();
    let mut field: Vec<u8> = Vec::new();
    let (mut i, mut inq, mut any) = (0usize, false, false);
    while i < b.len() {
        let c = b[i];
        if inq {
            if c == b'"' {
                if i + 1 < b.len() && b[i + 1] == b'"' {
                    field.push(b'"');
                    i += 2;
                    continue;
                }
                inq = false;
            } else {
                field.push(c);
            }
            i += 1;
            continue;
        }
        if c == b'"' && field.is_empty() {
            inq = true;
            any = true;
        } else if c == delim {
            row.push(String::from_utf8_lossy(&field).into_owned());
            field.clear();
            any = true;
        } else if c == b'\n' || c == b'\r' {
            if c == b'\r' && i + 1 < b.len() && b[i + 1] == b'\n' {
                i += 1;
            }
            row.push(String::from_utf8_lossy(&field).into_owned());
            field.clear();
            out.push(std::mem::take(&mut row));
            any = false;
        } else {
            field.push(c);
            any = true;
        }
        i += 1;
    }
    if any || !field.is_empty() {
        row.push(String::from_utf8_lossy(&field).into_owned());
        out.push(row);
    }
    out
}

/// csv.writer field quoting (QUOTE_MINIMAL, delimiter tab, lineterminator \r\n).
pub fn csv_field(f: &str) -> String {
    if f.contains(['\t', '"', '\r', '\n']) {
        format!("\"{}\"", f.replace('"', "\"\""))
    } else {
        f.to_string()
    }
}

pub fn read_lossy(path: &str) -> String {
    String::from_utf8_lossy(&std::fs::read(path).unwrap_or_default()).into_owned()
}

pub fn parse_int0(s: &str) -> Option<u32> {
    if let Some(h) = s.strip_prefix("0x") {
        u32::from_str_radix(h, 16).ok()
    } else {
        s.parse().ok()
    }
}

/// Python int(s, 16): optional 0x prefix, surrounding whitespace.
pub fn hex(s: &str) -> Option<u32> {
    let s = s.trim();
    let s = s.strip_prefix("0x").or_else(|| s.strip_prefix("0X")).unwrap_or(s);
    u32::from_str_radix(s, 16).ok()
}

/// The Ghidra round read: AUTOPORT_ROUND (a folder laid out like work/round8), else work/round8.
pub fn round_dir(root: &str) -> String {
    std::env::var("AUTOPORT_ROUND").ok().filter(|v| !v.is_empty()).unwrap_or_else(|| format!("{}/work/round8", root))
}

/// Letters and digits of a type/function spelling, word by word, without 'const' and with GCC's integer spellings
/// ('short unsigned int') made the usual ones ('unsigned short'): Ghidra and STABS order these words differently.
pub fn name_key(spelling: &str) -> String {
    const SYN: &[(&[&str], &[&str])] = &[
        (&["short", "unsigned", "int"], &["unsigned", "short"]),
        (&["short", "int"], &["short"]),
        (&["long", "unsigned", "int"], &["unsigned", "long"]),
        (&["long", "int"], &["long"]),
        (&["char", "unsigned"], &["unsigned", "char"]),
    ];
    let words: Vec<&str> =
        spelling.split(|c: char| !c.is_ascii_alphanumeric()).filter(|w| !w.is_empty() && *w != "const").collect();
    let mut out = String::new();
    let mut i = 0;
    'outer: while i < words.len() {
        for (a, b) in SYN {
            if words.len() >= i + a.len() && &words[i..i + a.len()] == *a {
                for w in b.iter() {
                    out.push_str(w);
                }
                i += a.len();
                continue 'outer;
            }
        }
        out.push_str(words[i]);
        i += 1;
    }
    out
}
