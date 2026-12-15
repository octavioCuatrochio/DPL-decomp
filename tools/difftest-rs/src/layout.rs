//! port/test/gen/layout.json: PS2 layout of every type, function and global (tools/gen_test_tables.py).
//! Type references keep the JSON's meaning; type keys are interned to indices in JSON order (the order
//! matters: concrete_for() feeds rng.choice).
use serde_json::Value;
use std::collections::HashMap;

#[derive(Clone, Debug)]
pub enum TRef {
    I { s: u32, u: bool },
    B,
    F { s: u32 },
    /// enum: key of its type (may be absent from the table)
    E { t: Option<usize> },
    Q,
    P(Box<TRef>),
    R(Box<TRef>),
    /// struct/union by value: index into Layout::types, or None (unknown key, kept by name)
    S { t: Option<usize>, name: String },
    A { n: u32, of: Box<TRef> },
    O { s: u32 },
    V,
    Fn,
    Other(String),
}

impl TRef {
    pub fn k(&self) -> &str {
        match self {
            TRef::I { .. } => "i",
            TRef::B => "b",
            TRef::F { .. } => "f",
            TRef::E { .. } => "e",
            TRef::Q => "q",
            TRef::P(_) => "p",
            TRef::R(_) => "r",
            TRef::S { .. } => "s",
            TRef::A { .. } => "a",
            TRef::O { .. } => "o",
            TRef::V => "v",
            TRef::Fn => "fn",
            TRef::Other(k) => k,
        }
    }
    pub fn is_ptr(&self) -> bool {
        matches!(self, TRef::P(_) | TRef::R(_))
    }
    pub fn pointee(&self) -> &TRef {
        match self {
            TRef::P(t) | TRef::R(t) => t,
            _ => panic!("pointee of non-pointer"),
        }
    }
    pub fn unsigned(&self) -> bool {
        matches!(self, TRef::I { u: true, .. })
    }
}

#[derive(Debug)]
pub struct Field {
    pub n: String,
    pub o: u32,
    pub t: TRef,
    pub base: bool,
    pub skip: bool,
    pub bf: Option<(u32, u32)>,
}

#[derive(Debug)]
pub struct Type {
    pub key: String,
    pub size: u32,
    pub id: i64,
    pub union: bool,
    pub is_enum: bool,
    pub vals: Vec<i64>,
    /// value of an explicit count member (E_X_NUM_OF): enum arguments are drawn below it
    pub lim: Option<i64>,
    pub fields: Vec<Field>,
    /// vtable addresses: "" = the class's own, else keyed by base class (JSON order)
    pub vt: Vec<(String, u32)>,
    /// the flattened C++ class name in dpl.h (layout "c"): rt.cpp matches it against a native vtable's RTTI name
    pub c: String,
}

impl Type {
    /// raw aligned storage `struct type__N { alignas(16) char a; }` (rt.cpp raw_cell): compared as whole bytes
    pub fn raw_cell(&self) -> bool {
        !self.union && self.size > 1 && self.fields.len() == 1 && {
            let f = &self.fields[0];
            f.o == 0 && f.bf.is_none() && !f.skip && matches!(f.t, TRef::I { s: 1, .. })
        }
    }
    pub fn vt_get(&self, k: &str) -> Option<u32> {
        self.vt.iter().find(|(n, _)| n == k).map(|x| x.1)
    }
    pub fn vt_has(&self, k: &str) -> bool {
        self.vt.iter().any(|(n, _)| n == k)
    }
    /// Python truthiness of T.get("vt", {}).get("")
    pub fn polymorphic(&self) -> bool {
        self.vt_get("").map_or(false, |v| v != 0)
    }
}

#[derive(Debug)]
pub struct Func {
    pub name: String,
    pub file: String,
    pub kind: String,
    pub cls: Option<String>,
    pub params: Vec<TRef>,
    pub ret: TRef,
    pub canon: u32,
    pub c: Option<String>,
    pub fname: Option<String>,
    pub abi: Vec<Option<String>>,
    pub pt: Vec<String>,
    pub rt: String,
    pub pfile: Option<String>,
}

#[derive(Debug)]
pub struct Global {
    pub n: String,
    pub a: i64,
    pub t: TRef,
}

pub struct Layout {
    pub types: Vec<Type>,
    pub by_key: HashMap<String, usize>,
    pub funcs: HashMap<u32, Func>,
    pub globals: Vec<Global>,
    gl_sorted: Vec<(i64, u32, usize)>,
    derived: HashMap<usize, Vec<(usize, u32)>>,
}

fn s(v: &Value) -> String {
    v.as_str().unwrap_or("").to_string()
}
fn os(v: Option<&Value>) -> Option<String> {
    v.and_then(|x| x.as_str()).map(|x| x.to_string())
}
fn truthy(v: Option<&Value>) -> bool {
    match v {
        None | Some(Value::Null) => false,
        Some(Value::Bool(b)) => *b,
        Some(Value::Number(n)) => n.as_f64().map_or(false, |x| x != 0.0),
        Some(Value::String(s)) => !s.is_empty(),
        Some(Value::Array(a)) => !a.is_empty(),
        Some(Value::Object(o)) => !o.is_empty(),
    }
}
fn num(v: Option<&Value>) -> i64 {
    v.and_then(|x| x.as_i64().or_else(|| x.as_f64().map(|f| f as i64))).unwrap_or(0)
}

impl Layout {
    pub fn load(path: &str) -> Layout {
        let text = std::fs::read_to_string(path).unwrap_or_else(|e| panic!("{path}: {e}"));
        let d: Value = serde_json::from_str(&text).expect("layout.json");
        let tobj = d["types"].as_object().unwrap();
        let mut by_key = HashMap::new();
        for (i, k) in tobj.keys().enumerate() {
            by_key.insert(k.clone(), i);
        }
        let mut L = Layout {
            types: Vec::with_capacity(tobj.len()),
            by_key,
            funcs: HashMap::new(),
            globals: Vec::new(),
            gl_sorted: Vec::new(),
            derived: HashMap::new(),
        };
        let mut types = Vec::with_capacity(tobj.len());
        for (k, t) in tobj {
            let fields = t
                .get("fields")
                .and_then(|f| f.as_array())
                .map(|fs| {
                    fs.iter()
                        .map(|f| Field {
                            n: s(&f["n"]),
                            o: num(f.get("o")) as u32,
                            t: L.tref(&f["t"]),
                            base: truthy(f.get("base")),
                            skip: truthy(f.get("skip")),
                            bf: f.get("bf").and_then(|b| b.as_array()).map(|b| {
                                (num(b.first()) as u32, num(b.get(1)) as u32)
                            }),
                        })
                        .collect()
                })
                .unwrap_or_default();
            let vt = t
                .get("vt")
                .and_then(|v| v.as_object())
                .map(|o| o.iter().map(|(k, v)| (k.clone(), num(Some(v)) as u32)).collect())
                .unwrap_or_default();
            types.push(Type {
                key: k.clone(),
                size: num(t.get("size")) as u32,
                id: num(t.get("id")),
                union: truthy(t.get("union")),
                is_enum: truthy(t.get("enum")),
                vals: t
                    .get("vals")
                    .and_then(|v| v.as_array())
                    .map(|a| a.iter().map(|x| num(Some(x))).collect())
                    .unwrap_or_default(),
                lim: t.get("lim").map(|x| num(Some(x))),
                fields,
                vt,
                c: t.get("c").and_then(|x| x.as_str()).unwrap_or("").to_string(),
            });
        }
        L.types = types;
        for (a, f) in d["funcs"].as_object().unwrap() {
            let addr = u32::from_str_radix(a, 16).unwrap();
            let func = Func {
                name: s(&f["name"]),
                file: s(&f["file"]),
                kind: s(&f["kind"]),
                cls: os(f.get("cls")),
                params: f["params"].as_array().map(|p| p.iter().map(|x| L.tref(x)).collect()).unwrap_or_default(),
                ret: L.tref(&f["ret"]),
                canon: u32::from_str_radix(f["canon"].as_str().unwrap_or(a), 16).unwrap_or(addr),
                c: os(f.get("c")),
                fname: os(f.get("fn")),
                abi: f["abi"].as_array().map(|p| p.iter().map(|x| os(Some(x))).collect()).unwrap_or_default(),
                pt: f
                    .get("pt")
                    .and_then(|p| p.as_array())
                    .map(|p| p.iter().map(|x| s(x)).collect())
                    .unwrap_or_default(),
                rt: s(&f["rt"]),
                pfile: os(f.get("pfile")),
            };
            L.funcs.insert(addr, func);
        }
        for g in d["globals"].as_array().unwrap() {
            let gl = Global { n: s(&g["n"]), a: num(g.get("a")), t: L.tref(&g["t"]) };
            L.globals.push(gl);
        }
        let mut gs: Vec<(i64, u32, usize)> = Vec::new();
        for (i, g) in L.globals.iter().enumerate() {
            if g.a != 0 {
                gs.push((g.a, L.size(&g.t), i));
            }
        }
        gs.sort();
        L.gl_sorted = gs;
        L.build_derived();
        L
    }

    fn tref(&self, v: &Value) -> TRef {
        let k = v["k"].as_str().unwrap_or("");
        let key = |v: &Value| -> (Option<usize>, String) {
            let n = s(&v["t"]);
            (self.by_key.get(&n).copied(), n)
        };
        match k {
            "i" => TRef::I { s: num(v.get("s")) as u32, u: truthy(v.get("u")) },
            "b" => TRef::B,
            "f" => TRef::F { s: num(v.get("s")) as u32 },
            "e" => TRef::E { t: v.get("t").and_then(|x| x.as_str()).and_then(|n| self.by_key.get(n).copied()) },
            "q" => TRef::Q,
            "p" => TRef::P(Box::new(self.tref(&v["to"]))),
            "r" => TRef::R(Box::new(self.tref(&v["to"]))),
            "s" => {
                let (t, name) = key(v);
                TRef::S { t, name }
            }
            "a" => TRef::A { n: num(v.get("n")) as u32, of: Box::new(self.tref(&v["of"])) },
            "o" => TRef::O { s: num(v.get("s")) as u32 },
            "v" => TRef::V,
            "fn" => TRef::Fn,
            other => TRef::Other(other.to_string()),
        }
    }

    pub fn key_of(&self, i: usize) -> &str {
        &self.types[i].key
    }
    pub fn ty(&self, key: &str) -> Option<&Type> {
        self.by_key.get(key).map(|&i| &self.types[i])
    }

    pub fn size(&self, tr: &TRef) -> u32 {
        match tr {
            TRef::I { s, .. } | TRef::F { s } | TRef::O { s } => *s,
            TRef::S { t, .. } => t.map_or(0, |i| self.types[i].size),
            TRef::A { n, of } => n * self.size(of),
            TRef::B => 1,
            TRef::E { .. } | TRef::P(_) | TRef::R(_) => 4,
            TRef::Q => 16,
            _ => 0,
        }
    }

    pub fn align(&self, tr: &TRef) -> u32 {
        match tr {
            TRef::I { s, .. } | TRef::F { s } => *s,
            TRef::Q => 16,
            TRef::S { t, .. } => match t {
                Some(i) => self.types[*i].fields.iter().map(|f| self.align(&f.t)).max().unwrap_or(1),
                None => 1,
            },
            TRef::A { of, .. } => self.align(of),
            TRef::E { .. } | TRef::P(_) | TRef::R(_) => 4,
            _ => 1,
        }
    }

    /// an 8-byte-aligned member (64-bit int or double): GCC then gives an 8-byte aggregate DImode
    pub fn align8(&self, tr: &TRef) -> bool {
        match tr {
            TRef::I { s: 8, .. } | TRef::F { s: 8 } => true,
            TRef::S { t: Some(i), .. } => self.types[*i].fields.iter().any(|f| self.align8(&f.t)),
            TRef::A { of, .. } => self.align8(of),
            _ => false,
        }
    }

    pub fn has128(&self, tr: &TRef) -> bool {
        match tr {
            TRef::Q => true,
            TRef::S { t: Some(i), .. } => self.types[*i].fields.iter().any(|f| self.has128(&f.t)),
            TRef::A { of, .. } => self.has128(of),
            _ => false,
        }
    }

    fn build_derived(&mut self) {
        let mut derived: HashMap<usize, Vec<(usize, u32)>> = HashMap::new();
        fn walk(L: &Layout, top: usize, k: usize, off: u32, seen: &mut Vec<usize>,
                derived: &mut HashMap<usize, Vec<(usize, u32)>>) {
            if seen.contains(&k) {
                return;
            }
            seen.push(k);
            for f in &L.types[k].fields {
                if f.base {
                    if let TRef::S { t: Some(b), .. } = &f.t {
                        derived.entry(*b).or_default().push((top, off + f.o));
                        walk(L, top, *b, off + f.o, seen, derived);
                    } else if let TRef::S { t: None, .. } = &f.t {
                        // unknown base type: Python appends under its name, never found by concrete_for
                    }
                }
            }
        }
        for k in 0..self.types.len() {
            if self.types[k].polymorphic() {
                let mut seen = Vec::new();
                walk(self, k, k, 0, &mut seen, &mut derived);
            }
        }
        self.derived = derived;
    }

    /// [(class, offset of `key` inside it)]: `key` itself when it can be instantiated, plus its concrete
    /// subclasses when `key` is polymorphic. Empty: use `key` as is.
    pub fn concrete_for(&self, key: usize) -> Vec<(usize, u32)> {
        let own: Vec<(usize, u32)> = if self.types[key].polymorphic() { vec![(key, 0)] } else { vec![] };
        let der = self.derived.get(&key);
        if !own.is_empty() || der.map_or(false, |d| !d.is_empty()) {
            let mut v = own;
            if let Some(d) = der {
                v.extend_from_slice(d);
            }
            v
        } else {
            vec![]
        }
    }

    /// Offsets of every `want` base subobject inside `c` (0 if c is want), walking base fields
    pub fn base_offsets(&self, c: usize, want: usize) -> Vec<u32> {
        let mut out = Vec::new();
        fn walk(L: &Layout, k: usize, want: usize, off: u32, out: &mut Vec<u32>, depth: u32) {
            if k == want {
                out.push(off);
            }
            if depth > 12 {
                return;
            }
            for f in &L.types[k].fields {
                if f.base {
                    if let TRef::S { t: Some(b), .. } = &f.t {
                        walk(L, *b, want, off + f.o, out, depth + 1);
                    }
                }
            }
        }
        walk(self, c, want, 0, &mut out, 0);
        out
    }

    /// `c` is `t` or has `t` as a (direct or indirect) base class
    pub fn is_a(&self, c: usize, t: usize) -> bool {
        // structural (base fields): `derived` lists polymorphic classes only, and an interface template like
        // QueryGameInterface<X> has no vtable of its own
        c == t || !self.base_offsets(c, t).is_empty()
    }

    pub fn gl_sorted_copy(&self) -> Vec<(i64, u32, usize)> {
        self.gl_sorted.clone()
    }

    pub fn global_at(&self, addr: u32) -> Option<usize> {
        let a = addr as i64;
        // bisect_right(gl_sorted, (addr, inf, inf)) - 1
        let i = self.gl_sorted.partition_point(|x| x.0 <= a);
        if i == 0 {
            return None;
        }
        let (ga, sz, gi) = self.gl_sorted[i - 1];
        if ga <= a && a < ga + sz.max(1) as i64 {
            return Some(gi);
        }
        None
    }
}
