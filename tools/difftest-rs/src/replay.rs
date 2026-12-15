//! Recorded real inputs (pc/rt/pc_record.cpp, DPL_PC_RECORD): one `<addr>.rec` file per function, samples of
//! "SAMPLE addr frame seq" / "O ..." objects / "G ..." globals / "A ..." arguments / "END unknown truncated n".
//! `difftest FILE --replay DIR` runs these as the trials of the functions of FILE (tester.rs ps2_trial).
use std::collections::BTreeMap;

/// a pointer: o = object id + PS2 offset, g = global index + PS2 offset, a = absolute PS2 address (a function),
/// u = a pointer the recorder could not follow (written as 0), n = null
#[derive(Clone, Copy, Debug)]
pub struct Ptr {
    pub k: char,
    pub id: i64,
    pub off: u32,
}

#[derive(Clone, Debug)]
pub struct RObj {
    pub id: usize,
    /// s struct of type tid, b raw bytes, v one scalar (vk/vs)
    pub kind: char,
    pub tid: i64,
    pub psize: u32,
    pub bytes: Vec<u8>,
    /// (PS2 offset of a pointer field, where it points)
    pub rel: Vec<(u32, Ptr)>,
    /// raw bytes stored right behind the object (a header followed by its data: CAnimJoint keys)
    pub tail: Vec<u8>,
}

#[derive(Clone, Debug)]
pub struct RGlob {
    pub gi: usize,
    pub bytes: Vec<u8>,
    pub rel: Vec<(u32, Ptr)>,
}

#[derive(Clone, Debug)]
pub enum RArg {
    P(Ptr),
    /// a struct by value: the bytes of object id
    V(i64),
    F(u32),
    I(u64),
    Q(Vec<u8>),
    X,
}

#[derive(Clone, Debug, Default)]
pub struct Sample {
    pub frame: u64,
    pub seq: u32,
    pub objs: Vec<RObj>,
    pub globals: Vec<RGlob>,
    pub args: BTreeMap<usize, RArg>,
    pub unknown: u32,
    pub truncated: u32,
}

fn unhex(s: &str) -> Vec<u8> {
    let b = s.as_bytes();
    (0..b.len() / 2)
        .map(|i| {
            let h = |c: u8| (c as char).to_digit(16).unwrap_or(0) as u8;
            h(b[2 * i]) << 4 | h(b[2 * i + 1])
        })
        .collect()
}

fn rels(toks: &[&str]) -> Vec<(u32, Ptr)> {
    let mut v = Vec::new();
    let mut i = 0;
    while i + 4 <= toks.len() {
        let off = u32::from_str_radix(toks[i], 16).unwrap_or(0);
        let k = toks[i + 1].chars().next().unwrap_or('u');
        let id: i64 = toks[i + 2].parse().unwrap_or(0);
        let po = u32::from_str_radix(toks[i + 3], 16).unwrap_or(0);
        v.push((off, Ptr { k, id, off: po }));
        i += 4;
    }
    v
}

fn split_rel<'a>(toks: &'a [&'a str]) -> (&'a [&'a str], Vec<(u32, Ptr)>) {
    match toks.iter().position(|t| *t == "R") {
        Some(p) => (&toks[..p], rels(&toks[p + 1..])),
        None => (toks, Vec::new()),
    }
}

pub fn load(dir: &str, addr: u32) -> Vec<Sample> {
    // <addr>.rec.gz (one gzip member per sample) or plain <addr>.rec
    let text = match std::fs::File::open(format!("{dir}/{addr:x}.rec.gz")) {
        Ok(f) => {
            use std::io::Read;
            let mut t = String::new();
            if flate2::read::MultiGzDecoder::new(std::io::BufReader::new(f)).read_to_string(&mut t).is_err() && t.is_empty() {
                return Vec::new();
            }
            t
        }
        Err(_) => match std::fs::read_to_string(format!("{dir}/{addr:x}.rec")) {
            Ok(t) => t,
            Err(_) => return Vec::new(),
        },
    };
    let mut out = Vec::new();
    let mut cur: Option<Sample> = None;
    for line in text.lines() {
        let toks: Vec<&str> = line.split_ascii_whitespace().collect();
        if toks.is_empty() {
            continue;
        }
        match toks[0] {
            "SAMPLE" => {
                cur = Some(Sample {
                    frame: toks.get(2).and_then(|x| x.parse().ok()).unwrap_or(0),
                    seq: toks.get(3).and_then(|x| x.parse().ok()).unwrap_or(0),
                    ..Default::default()
                });
            }
            "O" if toks.len() >= 6 => {
                let Some(s) = cur.as_mut() else { continue };
                let (head, rel) = split_rel(&toks);
                let id: usize = head[1].parse().unwrap_or(0);
                let kind = head[2].chars().next().unwrap_or('b');
                let tid: i64 = head[3].parse().unwrap_or(-1);
                let mut psize: u32 = head[4].parse().unwrap_or(0);
                // kind v with size 0: the recorder's hook generator (pc/tools/gen_record_hooks.py R_.pk) passes
                // `to.get('s', 0)`, 0 for an enum / bool / pointer / quad pointee (EInputAction &, T **, bool *):
                // the cell is that scalar's PS2 size (its bytes were not captured: zero)
                if kind == 'v' && psize == 0 {
                    psize = match u8::try_from(tid).unwrap_or(0) {
                        b'e' | b'p' | b'r' => 4,
                        b'b' => 1,
                        b'q' => 16,
                        _ => 0,
                    };
                }
                // kind v: "<scalar size> <unsigned>" before the bytes
                let hex = if kind == 'v' { head.get(7).copied().unwrap_or("") } else { head.get(5).copied().unwrap_or("") };
                let mut bytes = unhex(hex);
                bytes.resize(psize as usize, 0);
                s.objs.push(RObj { id, kind, tid, psize, bytes, rel, tail: Vec::new() });
            }
            "T" if toks.len() >= 3 => {
                let Some(s) = cur.as_mut() else { continue };
                let id: usize = toks[1].parse().unwrap_or(0);
                if let Some(o) = s.objs.iter_mut().rev().find(|o| o.id == id) {
                    o.tail = unhex(toks[2]);
                }
            }
            "G" if toks.len() >= 2 => {
                let Some(s) = cur.as_mut() else { continue };
                let (head, rel) = split_rel(&toks);
                let gi: usize = head[1].parse().unwrap_or(0);
                let bytes = unhex(head.get(2).copied().unwrap_or(""));
                s.globals.push(RGlob { gi, bytes, rel });
            }
            "A" if toks.len() >= 3 => {
                let Some(s) = cur.as_mut() else { continue };
                let k: usize = toks[1].parse().unwrap_or(0);
                let a = match toks[2] {
                    "p" if toks.len() >= 6 => RArg::P(Ptr {
                        k: toks[3].chars().next().unwrap_or('n'),
                        id: toks[4].parse().unwrap_or(0),
                        off: u32::from_str_radix(toks[5], 16).unwrap_or(0),
                    }),
                    "v" if toks.len() >= 4 => RArg::V(toks[3].parse().unwrap_or(-1)),
                    "f" if toks.len() >= 4 => RArg::F(u32::from_str_radix(toks[3], 16).unwrap_or(0)),
                    "i" if toks.len() >= 4 => RArg::I(u64::from_str_radix(toks[3], 16).unwrap_or(0)),
                    "q" if toks.len() >= 4 => RArg::Q(unhex(toks[3])),
                    _ => RArg::X,
                };
                s.args.insert(k, a);
            }
            "END" => {
                if let Some(mut s) = cur.take() {
                    s.unknown = toks.get(1).and_then(|x| x.parse().ok()).unwrap_or(0);
                    s.truncated = toks.get(2).and_then(|x| x.parse().ok()).unwrap_or(0);
                    out.push(s);
                }
            }
            _ => {}
        }
    }
    out
}
