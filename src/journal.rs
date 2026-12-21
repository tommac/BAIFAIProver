//! Sealed volumes. Replay compares actual uncompressed bytes, including line numbers.
use crate::Res;
use std::{
    fmt, fs,
    io::{Read, Write},
    path::{Path, PathBuf},
    process::{Command, Stdio},
};
pub const LIMIT: u64 = 500_000;
pub enum Mode {
    New,
    Check,
    Resume,
}
pub struct Journal {
    dir: PathBuf,
    mode: Mode,
    compressed: bool,
    buf: Vec<u8>,
    pub rows: u64,
    pub parts: usize,
}
impl Journal {
    /// Resume may extend only a contiguous prefix. A later sealed volume
    /// must never turn a missing or replaced earlier one into a fresh write.
    pub fn require_prefix(root: &Path, compressed: bool) -> Res<()> {
        let dir = root.join("trace");
        if !fs::symlink_metadata(&dir)?.is_dir() {
            return Err("invalid trace directory".into());
        }
        let mut files = Vec::new();
        for entry in fs::read_dir(dir)? {
            let entry = entry?;
            if !entry.file_type()?.is_file() {
                return Err("expected regular trace files".into());
            }
            if entry.file_name() != "partial" {
                files.push(entry.file_name());
            }
        }
        files.sort();
        for (index, name) in files.into_iter().enumerate() {
            let suffix = if compressed { ".zst" } else { "" };
            if name != std::ffi::OsStr::new(&format!("{:06}.txt{suffix}", index + 1)) {
                return Err("missing or unexpected sealed trace volume".into());
            }
        }
        Ok(())
    }
    pub fn open(dir: &Path, mode: Mode, compressed: bool) -> Res<Self> {
        let dir = dir.join("trace");
        if matches!(mode, Mode::New) {
            fs::create_dir(&dir)?
        } else if !dir.is_dir() {
            return Err("missing trace directory".into());
        }
        Ok(Self {
            dir,
            mode,
            compressed,
            buf: Vec::new(),
            rows: 0,
            parts: 0,
        })
    }
    pub fn line(&mut self, args: fmt::Arguments) -> Res<()> {
        self.rows += 1;
        writeln!(&mut self.buf, "{} {}", self.rows, args)?;
        if self.rows % LIMIT == 0 {
            self.seal()?
        }
        Ok(())
    }
    fn seal(&mut self) -> Res<()> {
        if self.buf.is_empty() {
            return Ok(());
        }
        self.parts += 1;
        let path = self.dir.join(format!(
            "{:06}.txt{}",
            self.parts,
            if self.compressed { ".zst" } else { "" }
        ));
        if matches!(self.mode, Mode::Check) || path.exists() {
            let matches = if self.compressed {
                let mut child = Command::new("zstd")
                    .args(["-qdc", "--"])
                    .arg(&path)
                    .stdout(Stdio::piped())
                    .spawn()?;
                let mut out = Vec::with_capacity(self.buf.len());
                child
                    .stdout
                    .take()
                    .unwrap()
                    .take(self.buf.len() as u64 + 1)
                    .read_to_end(&mut out)?;
                child.wait()?.success() && out == self.buf
            } else {
                fs::read(&path)? == self.buf
            };
            if !matches {
                return Err(format!("replay mismatch in volume {}", self.parts).into());
            }
        } else {
            let temp = self.dir.join("partial");
            let mut f = fs::OpenOptions::new()
                .create_new(true)
                .write(true)
                .open(&temp)?;
            if self.compressed {
                let mut cmd = Command::new("zstd")
                    .args(["-q", "-1", "-c"])
                    .stdin(Stdio::piped())
                    .stdout(f.try_clone()?)
                    .spawn()?;
                let sent = cmd.stdin.take().unwrap().write_all(&self.buf);
                if !cmd.wait()?.success() {
                    return Err("zstd failed".into());
                }
                sent?;
            } else {
                f.write_all(&self.buf)?;
            }
            f.sync_all()?;
            fs::rename(temp, path)?;
        }
        self.buf.clear();
        if self.parts % 50 == 0 {
            eprintln!("{} rows, {} volumes", self.rows, self.parts)
        }
        Ok(())
    }
    pub fn finish(&mut self) -> Res<()> {
        self.seal()?;
        if fs::read_dir(&self.dir)?.count() != self.parts {
            return Err("unexpected volume or incomplete tail".into());
        }
        Ok(())
    }
}
