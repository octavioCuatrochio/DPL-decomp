//! difftest: behaviour test of a ported file against the PS2 code (Rust version of tools/difftest.py).
#![allow(non_snake_case, dead_code, unused_imports)]
mod cpu;
mod elf;
mod layout;
mod mem;
mod native;
mod paths;
mod ps2;
mod pyfmt;
mod pyrand;
mod tester;
mod vu0;

use paths::{BUILD, ELF, ROOT, TEST_S};
use std::process::Command;

fn usage() -> ! {
    eprintln!("usage: difftest FILE [--trials N] [--seed N] [--func 0xADDR] [-v] | --build-support | --ps2-only | --sweep [--trials N] [--jobs N] [--limit N]");
    std::process::exit(2);
}

fn weaken_class_data(obj: &str) -> i32 {
    let out = Command::new("nm").args(["--defined-only", "-j", obj]).output().expect("nm");
    if !out.status.success() {
        return 1;
    }
    let text = String::from_utf8_lossy(&out.stdout);
    let mut syms: Vec<&str> =
        text.split_whitespace().filter(|s| s.starts_with("_ZTV") || s.starts_with("_ZTI") || s.starts_with("_ZTS")).collect();
    syms.sort();
    syms.dedup();
    if syms.is_empty() {
        return 0;
    }
    let lst = format!("{obj}.weaken");
    std::fs::write(&lst, syms.join("\n") + "\n").expect("weaken list");
    let r = Command::new("objcopy").arg(format!("--weaken-symbols={lst}")).arg(obj).status().expect("objcopy");
    let _ = std::fs::remove_file(&lst);
    r.code().unwrap_or(1)
}

fn build_support() -> i32 {
    std::fs::create_dir_all(BUILD.to_string()).ok();
    let mut jobs = Vec::new();
    for (src, obj) in [("gen/tables.cpp", "tables.o"), ("gen/mocks.cpp", "mocks.o"), ("rt.cpp", "rt.o")] {
        let out = format!("{BUILD}/{obj}");
        let child = Command::new("clang++")
            .args(["-std=gnu++20", "-c", "-O1", "-g", "-w", "-include"])
            .arg(format!("{ROOT}/port/include/ghidra_helpers.h"))
            .arg("-I")
            .arg(format!("{ROOT}/port/include"))
            .arg("-I")
            .arg(TEST_S.as_str())
            .arg(format!("{}/{src}", TEST_S.as_str()))
            .arg("-o")
            .arg(format!("{out}.tmp"))
            .spawn()
            .expect("clang++");
        jobs.push((out, child));
    }
    let mut rc = 0;
    for (_, c) in jobs.iter_mut() {
        rc = rc.max(c.wait().map(|s| s.code().unwrap_or(1)).unwrap_or(1));
    }
    if rc != 0 {
        return rc;
    }
    let rc = weaken_class_data(&format!("{BUILD}/mocks.o.tmp"));
    if rc != 0 {
        return rc;
    }
    for (out, _) in &jobs {
        std::fs::rename(format!("{out}.tmp"), out).expect("rename");
    }
    0
}

fn main() {
    let mut a = tester::Args { file: String::new(), trials: 40, seed: 1, func: None, verbose: false };
    let mut it = std::env::args().skip(1);
    let mut file = None;
    let (mut ps2only, mut sweep, mut jobs, mut limit) = (false, false, 6usize, 0usize);
    while let Some(x) = it.next() {
        let mut val = |name: &str| -> String {
            match x.split_once('=') {
                Some((_, v)) => v.to_string(),
                None => it.next().unwrap_or_else(|| {
                    eprintln!("{name} needs a value");
                    usage()
                }),
            }
        };
        let key = x.split('=').next().unwrap().to_string();
        match key.as_str() {
            "--trials" => {
                a.trials = val("--trials").parse().unwrap_or_else(|_| usage());

            }
            "--jobs" => jobs = val("--jobs").parse().unwrap_or_else(|_| usage()),
            "--limit" => limit = val("--limit").parse().unwrap_or_else(|_| usage()),
            "--ps2-only" => ps2only = true,
            "--sweep" => sweep = true,
            "--seed" => a.seed = val("--seed").parse().unwrap_or_else(|_| usage()),
            "--func" => {
                let v = val("--func");
                a.func = Some(u32::from_str_radix(v.trim_start_matches("0x"), 16).unwrap_or_else(|_| usage()));
            }
            "-v" | "--verbose" => a.verbose = true,
            "--build-support" => std::process::exit(build_support()),
            "-h" | "--help" => usage(),
            _ if x.starts_with('-') => {
                eprintln!("unknown option {x}");
                usage()
            }
            _ => file = Some(x.clone()),
        }
    }
    let L: &'static layout::Layout = Box::leak(Box::new(layout::Layout::load(&format!("{}/gen/layout.json", TEST_S.as_str()))));
    let elf = elf::Elf::load(ELF.as_str());
    if sweep {
        let t = if a.trials == 40 { 3 } else { a.trials };
        std::process::exit(tester::sweep(L, &elf, t, jobs, limit));
    }
    if ps2only {
        println!("{}", tester::rebuild_ps2_only(&elf));
        std::process::exit(0);
    }
    let Some(f) = file else { usage() };
    tester::sweep_stale();
    a.file = f;
    let mut t = tester::Tester::new(a, L, &elf);
    let rc = t.run();
    tester::cleanup();
    std::process::exit(rc);
}
