//! Independent BAIFAI v2 reader. Every executable item retains its absolute byte address.
//! This is a structural decoder, not an implementation of the BAIFAI static checker.
use crate::{hex, Res};
use sha2::{Digest, Sha256};
use std::{
    collections::{BTreeMap, BTreeSet},
    fmt::Write,
    rc::Rc,
};

pub type Id = [u8; 32];
#[derive(Debug, Copy, Clone)]
pub enum Arg {
    Unit,
    Bit(bool),
    Int(i64),
    Param(usize),
    Result,
    Slot(usize),
    Reg(usize),
}
#[derive(Debug)]
pub struct Edge {
    pub to: usize,
    pub args: Vec<Arg>,
}
#[derive(Debug)]
pub struct Ins {
    pub pc: usize,
    pub dst: usize,
    pub code: u8,
    pub x: usize,
    pub y: usize,
    pub key: Option<Id>,
    pub args: Vec<Arg>,
}
pub struct Block {
    pub pc: usize,
    pub arity: usize,
    pub header: bool,
    pub inv: Option<Arg>,
    pub dec: Option<Arg>,
    pub ops: Vec<Ins>,
    pub end: usize,
    pub term: u8,
    pub arg: Arg,
    pub edges: Vec<Edge>,
    pub back: BTreeSet<usize>,
}
pub struct Region {
    pub blocks: Vec<Block>,
    pub regs: usize,
}
pub struct Node {
    pub params: Vec<u8>,
    pub compile_signature: bool,
    pub effects: u8,
    pub regions: [Option<Region>; 4],
    pub group: Vec<Id>,
    pub pc: usize,
    pub test: bool,
}
pub struct Module {
    pub nodes: BTreeMap<Id, Node>,
    pub aliases: BTreeMap<String, Id>,
    pub strings: Vec<Rc<String>>,
    pub blobs: Vec<Rc<Vec<u8>>>,
    pub listing: String,
    pub flags: u16,
}
pub const REGIONS: [&str; 4] = ["dec", "pre", "post", "body"];
pub const TERMS: [&str; 5] = ["ret", "jmp", "br", "match", "trap"];
pub fn op(c: u8) -> &'static str {
    match c {
        1..=3 => ["const_str", "const_bytes", "copy"][c as usize - 1],
        16..=30 => [
            "add", "sub", "mul", "div", "mod", "neg", "wadd", "wsub", "wmul", "and_bits",
            "or_bits", "xor", "shl", "shr", "ushr",
        ][c as usize - 16],
        32..=41 => [
            "eq", "ne", "lt", "le", "gt", "ge", "not", "and", "or", "sel",
        ][c as usize - 32],
        48..=50 => ["tup", "proj", "inj"][c as usize - 48],
        64..=72 => [
            "str_len",
            "bytes_len",
            "str_concat",
            "bytes_concat",
            "str_slice",
            "bytes_slice",
            "byte_at",
            "str_to_bytes",
            "bytes_to_str",
        ][c as usize - 64],
        80..=91 => [
            "list_new",
            "list_of",
            "list_len",
            "list_push",
            "list_get",
            "list_set",
            "map_new",
            "map_len",
            "map_get",
            "map_put",
            "map_del",
            "map_keys",
        ][c as usize - 80],
        96 => "call",
        112 => "emit",
        113 => "clock",
        114 => "rand",
        115 => "fs_read",
        116 => "net",
        120 => "assert",
        127 => "hole",
        _ => "invalid",
    }
}
struct Reader<'a> {
    b: &'a [u8],
    p: usize,
    listing: String,
    types: usize,
    strings: usize,
    blobs: usize,
}
macro_rules! ensure {
    ($v:expr,$msg:expr) => {
        if !$v {
            return Err($msg.into());
        }
    };
}
impl<'a> Reader<'a> {
    fn take(&mut self, n: usize) -> Res<&'a [u8]> {
        let end = self.p.checked_add(n).ok_or("size overflow")?;
        let a = self
            .b
            .get(self.p..end)
            .ok_or_else(|| format!("truncated at {}", self.p))?;
        self.p = end;
        Ok(a)
    }
    fn u(&mut self) -> Res<u8> {
        Ok(self.take(1)?[0])
    }
    fn word(&mut self) -> Res<usize> {
        Ok(u32::from_le_bytes(self.take(4)?.try_into().unwrap()) as usize)
    }
    fn id(&mut self) -> Res<Id> {
        Ok(self.take(32)?.try_into().unwrap())
    }
    fn bit(&mut self) -> Res<bool> {
        match self.u()? {
            0 => Ok(false),
            1 => Ok(true),
            _ => Err("invalid presence bit".into()),
        }
    }
    fn n(&mut self) -> Res<usize> {
        let mut a = 0usize;
        for j in 0..5 {
            let c = self.u()?;
            ensure!(j < 4 || c < 16, "ULEB overflow");
            a |= ((c & 127) as usize) << (7 * j);
            if c < 128 {
                ensure!(j == 0 || c > 0, "nonminimal ULEB");
                return Ok(a);
            }
        }
        Err("bad ULEB".into())
    }
    fn signed(&mut self) -> Res<i64> {
        let mut a = 0i128;
        for j in 0..10 {
            let c = self.u()?;
            a |= ((c & 127) as i128) << (7 * j);
            if c < 128 {
                if c & 64 != 0 {
                    a -= 1i128 << (7 * j + 7);
                }
                return i64::try_from(a).map_err(|_| "SLEB overflow".into());
            }
        }
        Err("bad SLEB".into())
    }
    fn count(&mut self) -> Res<usize> {
        let n = self.n()?;
        ensure!(
            n <= 1_000_000 && n <= self.b.len() - self.p,
            "invalid count"
        );
        Ok(n)
    }
    fn raw(&mut self) -> Res<&'a [u8]> {
        let n = self.n()?;
        self.take(n)
    }
    fn index(&mut self, lim: usize) -> Res<usize> {
        let k = self.n()?;
        ensure!(k < lim, "invalid pool index");
        Ok(k)
    }
    fn ty(&mut self) -> Res<usize> {
        self.index(self.types)
    }
    fn arg(&mut self) -> Res<Arg> {
        Ok(match self.u()? {
            0 => Arg::Unit,
            1 => Arg::Bit(false),
            2 => Arg::Bit(true),
            3 => Arg::Int(self.signed()?),
            4 => Arg::Param(self.n()?),
            5 => Arg::Result,
            6 => Arg::Slot(self.n()?),
            7 => Arg::Reg(self.n()?),
            _ => return Err("invalid operand".into()),
        })
    }
    fn args(&mut self) -> Res<Vec<Arg>> {
        (0..self.count()?).map(|_| self.arg()).collect()
    }
    fn edge(&mut self) -> Res<Edge> {
        Ok(Edge {
            to: self.n()?,
            args: self.args()?,
        })
    }
    fn ins(&mut self) -> Res<Ins> {
        let pc = self.p;
        let dst = self.n()?;
        let code = self.u()?;
        let (mut x, mut y, mut key) = (0, 0, None);
        let mut args = Vec::new();
        let arity = match code {
            1 => {
                x = self.index(self.strings)?;
                0
            }
            2 => {
                x = self.index(self.blobs)?;
                0
            }
            3 | 21 | 38 | 64 | 65 | 71 | 72 | 82 | 87 | 91 | 112 | 115 | 120 => 1,
            16..=20 | 22..=30 | 32..=37 | 39 | 40 | 66 | 67 | 70 | 83 | 84 | 88 | 90 | 116 => 2,
            41 | 68 | 69 | 85 | 89 => 3,
            48 => {
                args = self.args()?;
                0
            }
            49 => {
                x = self.n()?;
                1
            }
            50 => {
                x = self.n()?;
                y = self.ty()?;
                1
            }
            80 => {
                x = self.ty()?;
                0
            }
            81 => {
                x = self.ty()?;
                args = self.args()?;
                0
            }
            86 => {
                x = self.ty()?;
                y = self.ty()?;
                0
            }
            96 => {
                x = self.u()? as usize;
                match x {
                    0 => key = Some(self.id()?),
                    1 => (),
                    2 => y = self.n()?,
                    _ => return Err("invalid call".into()),
                };
                args = self.args()?;
                0
            }
            113 | 114 => 0,
            127 => {
                x = self.n()?;
                y = self.ty()?;
                args = self.args()?;
                0
            }
            _ => return Err(format!("unknown opcode {code} at {pc}").into()),
        };
        for _ in 0..arity {
            args.push(self.arg()?);
        }
        writeln!(
            self.listing,
            "  {pc} %{dst} {} x={x} y={y} {} {args:?}",
            op(code),
            key.map(|k| hex(&k)).unwrap_or_default()
        )
        .unwrap();
        Ok(Ins {
            pc,
            dst,
            code,
            x,
            y,
            key,
            args,
        })
    }
    fn region(&mut self, name: &str) -> Res<Option<Region>> {
        if !self.bit()? {
            return Ok(None);
        }
        let n = self.count()?;
        ensure!(n > 0, "empty region");
        let mut blocks = Vec::new();
        let mut defs = BTreeSet::new();
        for j in 0..n {
            let pc = self.p;
            let arity = self.count()?;
            for _ in 0..arity {
                self.ty()?;
            }
            let flags = self.u()?;
            ensure!(flags < 8, "bad block flags");
            let inv = if flags & 2 != 0 {
                Some(self.arg()?)
            } else {
                None
            };
            let dec = if flags & 4 != 0 {
                Some(self.arg()?)
            } else {
                None
            };
            writeln!(
                self.listing,
                " {pc} {name} B{j} slots={arity} flags={flags} inv={inv:?} dec={dec:?}"
            )
            .unwrap();
            let mut ops = vec![];
            for _ in 0..self.count()? {
                let i = self.ins()?;
                ensure!(defs.insert(i.dst), "repeated register");
                ops.push(i);
            }
            let end = self.p;
            let term = self.u()?;
            let mut arg = Arg::Unit;
            let k = match term {
                0 => {
                    arg = self.arg()?;
                    0
                }
                1 => 1,
                2 => {
                    arg = self.arg()?;
                    2
                }
                3 => {
                    arg = self.arg()?;
                    self.count()?
                }
                4 => {
                    arg = Arg::Int(self.index(self.strings)? as i64);
                    0
                }
                _ => return Err("invalid terminator".into()),
            };
            let edges = (0..k).map(|_| self.edge()).collect::<Res<Vec<_>>>()?;
            writeln!(
                self.listing,
                "  {end} {} {arg:?} {edges:?}",
                TERMS[term as usize]
            )
            .unwrap();
            blocks.push(Block {
                pc,
                arity,
                header: flags & 1 != 0,
                inv,
                dec,
                ops,
                end,
                term,
                arg,
                edges,
                back: BTreeSet::new(),
            });
        }
        ensure!(
            defs.iter().copied().eq(0..defs.len()),
            "non-dense register IDs"
        );
        for b in &blocks {
            for e in &b.edges {
                ensure!(e.to < n, "unknown block");
                ensure!(
                    blocks[e.to].arity == e.args.len() + usize::from(b.term == 3),
                    "edge arguments"
                )
            }
        }
        // A predecessor is dominated by H iff unreachable from entry with H removed.
        for h in 0..n {
            if !blocks[h].header {
                continue;
            }
            let mut seen = vec![false; n];
            let mut work = vec![0];
            while let Some(k) = work.pop() {
                if k != h && !seen[k] {
                    seen[k] = true;
                    work.extend(blocks[k].edges.iter().map(|e| e.to))
                }
            }
            for (k, s) in seen.into_iter().enumerate() {
                if !s && blocks[k].edges.iter().any(|e| e.to == h) {
                    blocks[h].back.insert(k);
                }
            }
        }
        Ok(Some(Region {
            blocks,
            regs: defs.len(),
        }))
    }
    fn module(mut self) -> Res<Module> {
        ensure!(self.take(8)? == b"BAIFAI\0\x02", "bad v2 magic");
        let flags = self.word()?;
        ensure!(flags < 8, "invalid flags/reserved");
        let size = self.word()?;
        ensure!(size + 48 == self.b.len(), "payload size");
        let hash = self.id()?;
        ensure!(
            Sha256::digest(&self.b[48..])[..] == hash,
            "payload checksum"
        );
        ensure!(self.word()? == 2, "wrong IR");
        let name = std::str::from_utf8(self.raw()?).map_err(|_| "module name")?;
        writeln!(
            self.listing,
            "v2 {name:?} flags={flags} length={size} (absolute decimal offsets)"
        )
        .unwrap();
        let mut types = vec![];
        for i in 0..self.count()? {
            let at = self.p;
            let t = self.u()?;
            let k = match t {
                0..=4 => 0,
                16 | 17 => {
                    let k = self.count()?;
                    ensure!(k >= (t - 15) as usize && k <= 255, "type arity");
                    k
                }
                18 => 1,
                19 => 2,
                _ => return Err("bad type".into()),
            };
            let children = (0..k).map(|_| self.ty()).collect::<Res<Vec<_>>>()?;
            writeln!(self.listing, "{at} T{i} tag={t} {children:?}").unwrap();
            types.push((t, children));
            self.types += 1
        }
        let mut strings = vec![];
        let mut blobs = vec![];
        self.strings = self.count()?;
        for i in 0..self.strings {
            let s = self.raw()?;
            writeln!(self.listing, "{} S{i} bytes={}", self.p - s.len(), s.len()).unwrap();
            strings.push(Rc::new(
                std::str::from_utf8(s)
                    .map_err(|_| "invalid UTF8")?
                    .to_owned(),
            ));
        }
        self.blobs = self.count()?;
        for i in 0..self.blobs {
            let s = self.raw()?;
            writeln!(self.listing, "{} X{i} bytes={}", self.p - s.len(), s.len()).unwrap();
            blobs.push(Rc::new(s.to_vec()));
        }
        let mut nodes = BTreeMap::new();
        let mut aliases = BTreeMap::new();
        for _ in 0..self.count()? {
            let pc = self.p;
            let key = self.id()?;
            let size = self.word()?;
            let end = self.p + size;
            let test = self.bit()?;
            let argc = self.count()?;
            let ty = (0..argc).map(|_| self.ty()).collect::<Res<Vec<_>>>()?;
            let out = self.ty()?;
            let effects = self.u()?;
            ensure!(effects & !63 == 0, "unknown effect");
            let params: Vec<_> = ty.iter().map(|&i| types[i].0).collect();
            let compile_signature = params == [3]
                && types[out].0 == 17
                && types[out].1.iter().map(|&i| types[i].0).eq([4, 3]);
            let group = (0..self.count()?)
                .map(|_| self.id())
                .collect::<Res<Vec<_>>>()?;
            writeln!(
                self.listing,
                "{pc} N{} test={test} {ty:?} -> {out} effects={effects} SCC={:?}",
                hex(&key),
                group.iter().map(|v| hex(v)).collect::<Vec<_>>()
            )
            .unwrap();
            let regions = [
                self.region("dec")?,
                self.region("pre")?,
                self.region("post")?,
                self.region("body")?,
            ];
            if self.bit()? {
                for _ in 0..2 {
                    if self.bit()? {
                        let n = self.count()?;
                        self.take(n * 8)?;
                    }
                }
                for _ in 0..2 {
                    for _ in 0..self.count()? {
                        self.index(self.strings)?;
                        self.index(self.blobs)?;
                    }
                }
            }
            ensure!(self.p == end, "node body length");
            ensure!(
                nodes.last_key_value().map_or(true, |(k, _)| k < &key),
                "unsorted node IDs"
            );
            nodes.insert(
                key,
                Node {
                    params,
                    compile_signature,
                    effects,
                    regions,
                    group,
                    pc,
                    test,
                },
            );
        }
        for _ in 0..self.count()? {
            let pc = self.p;
            let a = &strings[self.index(self.strings)?];
            let id = self.id()?;
            ensure!(nodes.contains_key(&id), "unknown alias target");
            ensure!(
                aliases
                    .last_key_value()
                    .map_or(true, |(k, _)| k < a.as_ref()),
                "unsorted aliases"
            );
            writeln!(self.listing, "{pc} alias {a:?} = {}", nodes[&id].pc).unwrap();
            aliases.insert(a.to_string(), id);
        }
        if flags & 2 != 0 {
            for _ in 0..self.count()? {
                let key = self.id()?;
                ensure!(nodes.contains_key(&key), "unknown certificate target");
                self.raw()?;
            }
        }
        ensure!(self.p == self.b.len(), "trailing payload");
        let holes = nodes
            .values()
            .flat_map(|n| n.regions.iter().flatten())
            .flat_map(|r| &r.blocks)
            .flat_map(|b| &b.ops)
            .any(|i| i.code == 127);
        ensure!(holes == (flags & 1 != 0), "inconsistent partial flag");
        Ok(Module {
            nodes,
            strings,
            blobs,
            aliases,
            listing: self.listing,
            flags: flags as u16,
        })
    }
}
pub fn read(b: &[u8]) -> Res<Module> {
    ensure!(b.len() <= 67108864, "file exceeds v2 limit");
    Reader {
        b,
        p: 0,
        listing: String::new(),
        types: 0,
        strings: 0,
        blobs: 0,
    }
    .module()
}
