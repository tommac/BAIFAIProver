use serde_json::Value;
use std::{
    fs,
    path::{Path, PathBuf},
    process::Command,
    sync::atomic::{AtomicUsize, Ordering},
};
static N: AtomicUsize = AtomicUsize::new(0);
struct Temp(PathBuf);
impl Temp {
    fn new() -> Self {
        let path = std::env::temp_dir().join(format!(
            "baifaiprover-test-{}-{}",
            std::process::id(),
            N.fetch_add(1, Ordering::SeqCst)
        ));
        fs::create_dir(&path).unwrap();
        Self(path)
    }
    fn path(&self) -> &str {
        self.0.to_str().unwrap()
    }
    fn run(&self, args: &[&str], status: i32) -> String {
        let out = Command::new(env!("CARGO_BIN_EXE_baifaiprover"))
            .args(args)
            .output()
            .unwrap();
        assert_eq!(
            out.status.code(),
            Some(status),
            "{args:?}: {}",
            String::from_utf8_lossy(&out.stderr)
        );
        String::from_utf8(out.stdout).unwrap()
    }
    fn call(&self, module: &str, name: &str, args: &[&str], status: i32) -> Value {
        let mut cmd = vec!["record", module, "--entry", name, "--out", self.path()];
        cmd.extend_from_slice(args);
        fs::remove_dir(&self.0).unwrap(); // record requires a new directory
        let r = self.run(&cmd, status);
        assert_eq!(r, self.run(&["check", self.path()], 0));
        serde_json::from_str(&r).unwrap()
    }
}
impl Drop for Temp {
    fn drop(&mut self) {
        if self.0.exists() {
            fs::remove_dir_all(&self.0).unwrap()
        }
    }
}
const SEED: &str = "fixtures/seed.bf";
const CORE: &str = "fixtures/core.bf";

#[test]
fn actual_byte_helper_boundaries() {
    for (x, want) in [
        ("0", "00"),
        ("127", "7f"),
        ("128", "8001"),
        ("300", "ac02"),
        ("16384", "808001"),
        ("-1", "ffffffff0f"),
        ("4294967296", "00"),
        ("-9223372036854775808", "00"),
    ] {
        let t = Temp::new();
        let r = t.call(SEED, "bin.uleb128", &["--arg", x], 0);
        let bytes = fs::read(t.0.join("output.bin")).unwrap();
        use std::fmt::Write;
        let mut got = String::new();
        for v in &bytes {
            write!(&mut got, "{v:02x}").unwrap();
        }
        assert_eq!(got, want);
        assert_eq!(r["steps"], 18 * bytes.len() + 1);
        assert_eq!(r["rows"], 23 * bytes.len() + 5);
        if x == "300" {
            assert_eq!(
                fs::read(t.0.join("trace/000001.txt")).unwrap(),
                include_bytes!("../formal/BAIFAIProver/pilot-300.txt")
            );
        }
    }
}
#[test]
fn failures_are_records_not_returns() {
    for (extra, expected) in [
        (["--max-steps", "36"], "E_RESOURCE"),
        (["--max-depth", "1"], "E_RESOURCE"),
    ] {
        let t = Temp::new();
        let r = t.call(
            SEED,
            "bin.uleb128",
            &["--arg", "300", extra[0], extra[1]],
            1,
        );
        assert_eq!(r["status"], "failed");
        assert_eq!(r["value"], expected);
        assert!(!t.0.join("output.bin").exists());
    }
    let t = Temp::new();
    assert_eq!(
        t.call(CORE, "math.abs", &["--arg", "-9223372036854775808"], 1)["value"],
        "E_PRECONDITION"
    );
}
#[test]
fn checks_loops_recursive_frames_and_contracts() {
    for (name, n, v) in [
        ("math.abs", "-9", "9"),
        ("math.sum_to", "100", "5050"),
        ("math.factorial", "5", "120"),
    ] {
        let t = Temp::new();
        let r = t.call(CORE, name, &["--arg", n], 0);
        assert_eq!(r["value"], v);
        assert!(r["contract_steps"].as_u64().unwrap() > 0);
    }
}
#[test]
fn refuses_changed_inputs_volume_and_receipt() {
    let t = Temp::new();
    t.call(SEED, "bin.uleb128", &["--arg", "300"], 0);
    for file in [
        "trace/000001.txt",
        "input",
        "compiler.bf",
        "listing.txt",
        "output.bin",
        "run.json",
        "result.json",
    ] {
        let p = t.0.join(file);
        let old = fs::read(&p).unwrap();
        let mut b = old.clone();
        let k = b.len() / 2;
        b[k] ^= 1;
        fs::write(&p, &b).unwrap();
        t.run(&["check", t.path()], 2);
        assert_eq!(fs::read(&p).unwrap(), b);
        fs::write(p, old).unwrap();
    }
    fs::write(t.0.join("trace/000002.txt"), b"extra").unwrap();
    t.run(&["check", t.path()], 2);
}
#[test]
fn can_resume_only_consistent_prefix() {
    let t = Temp::new();
    t.call(SEED, "bin.u8", &["--arg", "-1"], 0);
    t.run(&["resume", t.path()], 2);
    let p = t.0.join("trace/000001.txt");
    let saved = fs::read(&p).unwrap();
    fs::remove_file(t.0.join("result.json")).unwrap();
    let later = t.0.join("trace/000002.txt");
    fs::rename(&p, &later).unwrap();
    t.run(&["resume", t.path()], 2);
    assert!(!p.exists());
    fs::rename(&later, &p).unwrap();
    fs::write(&p, b"truncated").unwrap();
    t.run(&["resume", t.path()], 2);
    fs::rename(&p, t.0.join("trace/partial")).unwrap();
    t.run(&["resume", t.path()], 0);
    t.run(&["check", t.path()], 0);
    assert_eq!(fs::read(p).unwrap(), saved);
}
#[test]
fn guest_compiles_real_wire_and_rejects_malformed_input() {
    let t = Temp::new();
    let output = t.0.join("out");
    let dest = output.to_str().unwrap();
    t.run(
        &["record", SEED, "fixtures/core.wire.json", "--out", dest],
        0,
    );
    t.run(&["check", dest], 0);
    assert_eq!(
        fs::read(output.join("output.bf")).unwrap(),
        fs::read(Path::new(CORE)).unwrap()
    );
    assert_eq!(fs::read_dir(output.join("trace")).unwrap().count(), 2);
    fs::remove_file(output.join("trace/000002.txt")).unwrap();
    t.run(&["check", dest], 2);
    let bad = t.0.join("bad");
    fs::write(&bad, b"{").unwrap();
    let bad_dir = t.0.join("reject");
    let path = bad_dir.to_str().unwrap();
    let r: Value =
        serde_json::from_str(&t.run(&["record", SEED, bad.to_str().unwrap(), "--out", path], 1))
            .unwrap();
    assert_eq!(r["status"], "rejected");
    t.run(&["check", path], 0);
    assert!(!bad_dir.join("output.bf").exists());
}
#[test]
fn bogus_certificate_flags_give_no_proof_credit() {
    let t = Temp::new();
    let mut bytes = fs::read(SEED).unwrap();
    bytes[8] = 4;
    let file = t.0.join("marked.bf");
    fs::write(&file, bytes).unwrap();
    let dir = t.0.join("record");
    let r: Value = serde_json::from_str(&t.run(
        &[
            "record",
            file.to_str().unwrap(),
            "--entry",
            "bin.u8",
            "--arg",
            "0",
            "--out",
            dir.to_str().unwrap(),
        ],
        1,
    ))
    .unwrap();
    assert_eq!(r["value"], "E_UNSUPPORTED_CERTIFICATES");
}
