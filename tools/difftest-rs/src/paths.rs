use std::sync::LazyLock;

/// Repository root (DPL_ROOT overrides; default: two levels above this crate).
pub static ROOT_S: LazyLock<String> = LazyLock::new(|| {
    std::env::var("DPL_ROOT").unwrap_or_else(|_| {
        let p = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("../..");
        std::fs::canonicalize(&p).unwrap_or(p).to_string_lossy().into_owned()
    })
});
pub static BUILD_S: LazyLock<String> =
    LazyLock::new(|| std::env::var("DPL_BUILD").unwrap_or_else(|_| format!("{}/port/build/test", ROOT_S.as_str())));
/// Tester runtime sources (rt.cpp, dpl_test.h, gen/): DPL_TESTDIR overrides (a development copy).
pub static TEST_S: LazyLock<String> =
    LazyLock::new(|| std::env::var("DPL_TESTDIR").unwrap_or_else(|_| format!("{}/port/test", ROOT_S.as_str())));
/// Per-process scratch dir (thunks, binary, world file) so several agents can run tests at once.
pub static RUN: LazyLock<String> = LazyLock::new(|| format!("{}/run/{}", BUILD_S.as_str(), std::process::id()));
pub static ELF: LazyLock<String> = LazyLock::new(|| {
    std::env::var("DPL_PS2_ELF").unwrap_or_else(|_| {
        format!(
            "{}/Desktop/DPL/Driver - Parallel Lines (Feb 6, 2006 20/Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)/SLES_535.56",
            std::env::var("HOME").unwrap_or_default()
        )
    })
});

pub struct Root;
pub struct Build;
pub const ROOT: Root = Root;
pub const BUILD: Build = Build;

impl std::fmt::Display for Root {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.write_str(ROOT_S.as_str())
    }
}
impl std::fmt::Display for Build {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.write_str(BUILD_S.as_str())
    }
}
