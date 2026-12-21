#![forbid(unsafe_code)]
mod decode;
mod journal;
mod value;
mod vm;
use journal::{Journal, Mode};
use serde::{Deserialize, Serialize};
use serde_json::json;
use sha2::{Digest, Sha256};
use std::{
    fs,
    io::Write,
    path::{Path, PathBuf},
    process::Command,
    rc::Rc,
};
use value::{Item, Value::*};
type Res<T> = Result<T, Box<dyn std::error::Error>>;
fn hex(v: &[u8]) -> String {
    use std::fmt::Write;
    let mut s = String::with_capacity(v.len() * 2);
    for b in v {
        write!(&mut s, "{b:02x}").unwrap()
    }
    s
}
fn digest(v: &[u8]) -> String {
    hex(&Sha256::digest(v))
}
#[derive(Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
struct Config {
    version: u32,
    entry: String,
    input: String,
    compiler: String,
    max_steps: u64,
    max_depth: usize,
    compress: bool,
}
const COMPILE: &str = "selfhost.compile_wire_to_bf";
fn atomic(dir: &Path, name: &str, data: &[u8]) -> Res<()> {
    let path = dir.join(name);
    if path.exists() {
        if fs::read(path)? != data {
            return Err(format!("mismatched {name}").into());
        }
        return Ok(());
    }
    let tmp = dir.join(format!(".{name}.writing"));
    let mut f = fs::OpenOptions::new()
        .write(true)
        .create_new(true)
        .open(&tmp)?;
    f.write_all(data)?;
    f.sync_all()?;
    fs::rename(tmp, path)?;
    Ok(())
}
fn file(dir: &Path, name: &str, data: &[u8], check: bool) -> Res<()> {
    if check && !dir.join(name).is_file() {
        return Err(format!("missing {name}").into());
    }
    atomic(dir, name, data)
}
fn arg_bytes(dir: &Path) -> Res<Vec<u8>> {
    Ok(fs::read(dir.join("input"))?)
}
fn execute(dir: &Path, mode: Mode) -> Res<bool> {
    let check = matches!(mode, Mode::Check);
    let resume = matches!(mode, Mode::Resume);
    let raw = fs::read(dir.join("run.json"))?;
    let cfg: Config = serde_json::from_slice(&raw)?;
    if cfg.version != 1
        || cfg.max_depth == 0
        || cfg.max_depth > 4096
        || raw != serde_json::to_vec_pretty(&cfg)?
    {
        return Err("bad run specification".into());
    }
    let bin = fs::read(dir.join("compiler.bf"))?;
    let input = arg_bytes(dir)?;
    if cfg.compiler != digest(&bin) || cfg.input != digest(&input) {
        return Err("changed input bytes".into());
    }
    if resume {
        if dir.join("result.json").exists() {
            return Err("already sealed, use check".into());
        }
        Journal::require_prefix(dir, cfg.compress)?;
        for name in [
            "trace/partial",
            ".output.bf.writing",
            ".result.json.writing",
            ".listing.txt.writing",
            ".output.bin.writing",
        ] {
            let tail = dir.join(name);
            if tail.is_file() {
                fs::rename(
                    tail,
                    dir.join(format!(
                        "unsealed-{}-{}",
                        name.replace('/', "-"),
                        std::process::id()
                    )),
                )?
            }
        }
    }
    let mut log = Journal::open(dir, mode, cfg.compress)?;
    let mut ticks = 0;
    let mut contracts = 0;
    let result = (|| -> Res<(String, Option<Vec<u8>>)> {
        let module = decode::read(&bin)?;
        file(dir, "listing.txt", module.listing.as_bytes(), check)?;
        let key = *module.aliases.get(&cfg.entry).ok_or("missing entry")?;
        let entry = &module.nodes[&key];
        if module.flags & 6 != 0 {
            return Err("E_UNSUPPORTED_CERTIFICATES".into());
        }
        if (cfg.entry == COMPILE && !entry.compile_signature)
            || (cfg.entry != COMPILE && entry.params.iter().any(|&t| t != 2))
        {
            return Err("E_ENTRY_SIGNATURE".into());
        }
        if cfg.entry == COMPILE
            && (module.flags & 1 != 0 || module.nodes.values().any(|n| n.effects != 0))
        {
            return Err("E_PARTIAL_OR_EFFECTFUL_COMPILER".into());
        }
        let args = if cfg.entry == COMPILE {
            vec![Item(Bytes(Rc::new(input)), 0)]
        } else {
            let v: Vec<i64> = serde_json::from_slice(&input)?;
            v.into_iter().map(|i| Item(Int(i), 0)).collect()
        };
        let mut machine = vm::Machine {
            module: &module,
            log: &mut log,
            ticks: 0,
            contracts: 0,
            max: cfg.max_steps,
            depth: cfg.max_depth,
        };
        let value = machine.invoke(key, &args, None, 0, false);
        ticks = machine.ticks;
        contracts = machine.contracts;
        let v = value?;
        let summary = v.to_string();
        match &v.0 {
            Sum(1, p) if cfg.entry == COMPILE => {
                if let Bytes(bytes) = &p.0 {
                    Ok((summary, Some(bytes.to_vec())))
                } else {
                    Err("compiler returned non-bytes".into())
                }
            }
            Sum(0, p) if cfg.entry == COMPILE => Err(match &p.0 {
                Str(s) => format!("REJECT {s:?}"),
                _ => "malformed diagnostic".into(),
            }
            .into()),
            _ if cfg.entry == COMPILE => Err("invalid compiler ABI".into()),
            Bytes(bytes) => Ok((summary, Some(bytes.to_vec()))),
            Int(_) | Unit | Bit(_) => Ok((summary, None)),
            _ => Err("unsupported result type".into()),
        }
    })();
    let (status, value, data) = match result {
        Ok((v, d)) => ("returned", v, d),
        Err(e) => {
            let e_str = e.to_string();
            if !(e_str.starts_with("E_") || e_str.starts_with("REJECT ")) {
                return Err(e);
            }
            (
                if e_str.starts_with("REJECT ") {
                    "rejected"
                } else {
                    "failed"
                },
                e_str,
                None,
            )
        }
    };
    log.line(format_args!(
        "HALT {status} {value} F={ticks} C={contracts}"
    ))?;
    log.finish()?;
    let output = if cfg.entry == COMPILE {
        "output.bf"
    } else {
        "output.bin"
    };
    for f in ["output.bf", "output.bin"] {
        if (data.is_none() || output != f) && dir.join(f).exists() {
            return Err("unexpected output file".into());
        }
    }
    if let Some(buf) = &data {
        file(dir, output, buf, check)?
    }
    let receipt = json!({"status":status,"value":value,"steps":ticks,"contract_steps":contracts,"rows":log.rows,"volumes":log.parts,
 "config_sha256":digest(&raw),"output_bytes":data.as_ref().map(Vec::len),"output_sha256":data.as_ref().map(|b|digest(b)),
 "claim":"execution only; no general compiler or safety proof"});
    file(
        dir,
        "result.json",
        &serde_json::to_vec_pretty(&receipt)?,
        check,
    )?;
    println!("{receipt}");
    Ok(check || status == "returned")
}
fn record(args: &[String]) -> Res<bool> {
    let mut dir = PathBuf::from("build-record");
    let mut cfg = Config {
        version: 1,
        entry: COMPILE.into(),
        input: String::new(),
        compiler: String::new(),
        max_steps: 500_000_000,
        max_depth: 4096,
        compress: false,
    };
    let mut a = args.iter();
    let compiler = a.next().ok_or("missing compiler")?;
    let mut values: Vec<i64> = vec![];
    let mut source = None;
    while let Some(k) = a.next() {
        match k.as_str() {
            "--out" => dir = a.next().ok_or("missing directory")?.into(),
            "--entry" => cfg.entry = a.next().ok_or("missing entry")?.clone(),
            "--arg" => values.push(a.next().ok_or("missing integer")?.parse()?),
            "--max-steps" => cfg.max_steps = a.next().ok_or("missing limit")?.parse()?,
            "--max-depth" => cfg.max_depth = a.next().ok_or("missing depth")?.parse()?,
            "--compress" => cfg.compress = true,
            s if !s.starts_with('-') && source.is_none() => source = Some(s),
            _ => return Err(format!("unknown argument {k}").into()),
        }
    }
    if cfg.max_depth == 0 || cfg.max_depth > 4096 {
        return Err("depth must be 1..4096".into());
    }
    let input = if cfg.entry == COMPILE {
        if !values.is_empty() {
            return Err("compiler takes a wire file".into());
        }
        fs::read(source.ok_or("missing input file")?)?
    } else {
        if source.is_some() {
            return Err("use --arg for integer functions".into());
        }
        serde_json::to_vec(&values)?
    };
    let bin = fs::read(compiler)?;
    cfg.compiler = digest(&bin);
    cfg.input = digest(&input);
    fs::create_dir(&dir)?;
    atomic(&dir, "compiler.bf", &bin)?;
    atomic(&dir, "input", &input)?;
    atomic(&dir, "run.json", &serde_json::to_vec_pretty(&cfg)?)?;
    execute(&dir, Mode::New)
}
fn run() -> Res<bool> {
    let a: Vec<_> = std::env::args().skip(1).collect();
    match a.first().map(String::as_str) {
        Some("record") => record(&a[1..]),
        Some("check" | "resume") if a.len() == 2 => execute(
            Path::new(&a[1]),
            if a[0] == "check" {
                Mode::Check
            } else {
                Mode::Resume
            },
        ),
        Some("inspect") if a.len() == 2 => {
            let b = fs::read(&a[1])?;
            let m = decode::read(&b)?;
            println!(
                "{} bytes, {} nodes, {} aliases, SHA256 {}\n{}",
                b.len(),
                m.nodes.len(),
                m.aliases.len(),
                digest(&b),
                m.listing
            );
            Ok(true)
        }
        _ => Ok(Command::new("python3")
            .arg(concat!(env!("CARGO_MANIFEST_DIR"), "/tools/driver.py"))
            .args(a)
            .env("BAIFAIPROVER", std::env::current_exe()?)
            .status()?
            .success()),
    }
}
fn main() {
    let result = std::thread::Builder::new()
        .stack_size(128 * 1024 * 1024)
        .spawn(|| run().map_err(|e| e.to_string()))
        .unwrap()
        .join()
        .unwrap();
    match result {
        Ok(true) => (),
        Ok(false) => std::process::exit(1),
        Err(e) => {
            eprintln!("baifaiprover: {e}");
            std::process::exit(2)
        }
    }
}
