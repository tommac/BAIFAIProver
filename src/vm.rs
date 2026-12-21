//! Recording interpreter. No guest capability can perform a host operation.
use crate::{
    decode::*,
    journal::Journal,
    value::{eval, Item, Value::*},
    Res,
};
use std::fmt;
struct Args<'a>(&'a [Item]);
impl fmt::Display for Args<'_> {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        for a in self.0 {
            write!(f, " {a}")?
        }
        Ok(())
    }
}
pub struct Machine<'a> {
    pub module: &'a Module,
    pub log: &'a mut Journal,
    pub ticks: u64,
    pub contracts: u64,
    pub max: u64,
    pub depth: usize,
}
struct Frame<'a> {
    params: &'a [Item],
    ret: Option<&'a Item>,
    regs: Vec<Option<Item>>,
    slots: Vec<Item>,
}
impl Frame<'_> {
    fn read(&self, a: Arg) -> Res<Item> {
        let v = match a {
            Arg::Unit => return Ok(Item(Unit, 0)),
            Arg::Int(n) => return Ok(Item(Int(n), 0)),
            Arg::Bit(b) => return Ok(Item(Bit(b), 0)),
            Arg::Param(i) => self.params.get(i),
            Arg::Reg(i) => self.regs.get(i).and_then(Option::as_ref),
            Arg::Slot(i) => self.slots.get(i),
            Arg::Result => self.ret,
        };
        v.cloned().ok_or_else(|| "unbound operand".into())
    }
    fn args(&self, a: &[Arg]) -> Res<Vec<Item>> {
        a.iter().map(|&x| self.read(x)).collect()
    }
}
struct Invocation<'a> {
    id: Id,
    node: &'a Node,
    args: &'a [Item],
    level: usize,
    in_contract: bool,
}
macro_rules! log { ($s:expr, $($x:tt)*) => {$s.log.line(format_args!($($x)*))?} }
impl Machine<'_> {
    fn tick(&mut self, c: bool, pc: usize) -> Res<&'static str> {
        let (count, max, kind) = if c {
            (
                &mut self.contracts,
                self.max.saturating_mul(8).max(500000),
                "C",
            )
        } else {
            (&mut self.ticks, self.max, "F")
        };
        *count += 1;
        if *count > max {
            log!(self, "{kind} {pc} LIMIT {} > {max}", *count);
            return Err("E_RESOURCE".into());
        }
        Ok(kind)
    }
    pub fn invoke(
        &mut self,
        id: Id,
        args: &[Item],
        prev: Option<i64>,
        level: usize,
        in_contract: bool,
    ) -> Res<Item> {
        let module = self.module;
        let node = module.nodes.get(&id).ok_or("missing function")?;
        log!(self, "ENTER {} D{level}{}", node.pc, Args(args));
        if level >= self.depth {
            return Err("E_RESOURCE".into());
        }
        if node.test || node.effects != 0 {
            return Err("E_UNSUPPORTED_ENTRY".into());
        }
        if node.params.len() != args.len() {
            return Err("E_ARGUMENT_COUNT".into());
        }
        let frame = Invocation {
            id,
            node,
            args,
            level,
            in_contract,
        };
        if let Some(r) = &node.regions[1] {
            let v = self.run(&frame, r, 1, None, None)?;
            log!(self, "PRE {v}");
            if !v.yes()? {
                return Err("E_PRECONDITION".into());
            }
        }
        let measure = if let Some(r) = &node.regions[0] {
            let n = self.run(&frame, r, 0, None, None)?.num()?;
            log!(self, "DEC {n} previous={prev:?}");
            if let Some(p) = prev {
                decrease(n, p)?
            }
            Some(n)
        } else {
            None
        };
        let v = self.run(
            &frame,
            node.regions[3].as_ref().ok_or("missing body")?,
            3,
            measure,
            None,
        )?;
        if let Some(r) = &node.regions[2] {
            let ok = self.run(&frame, r, 2, None, Some(&v))?;
            log!(self, "POST {ok}");
            if !ok.yes()? {
                return Err("E_POSTCONDITION".into());
            }
        }
        log!(self, "LEAVE {} D{level} {v}", node.pc);
        Ok(v)
    }
    fn run(
        &mut self,
        call: &Invocation,
        r: &Region,
        kind: usize,
        measure: Option<i64>,
        ret: Option<&Item>,
    ) -> Res<Item> {
        let c = call.in_contract || kind != 3;
        let mut frame = Frame {
            params: call.args,
            ret,
            regs: vec![None; r.regs],
            slots: vec![],
        };
        let mut last = vec![None; r.blocks.len()];
        let mut previous = None;
        let mut block = 0;
        log!(self, "REGION {}", REGIONS[kind]);
        loop {
            let b = &r.blocks[block];
            if frame.slots.len() != b.arity {
                return Err("block arity".into());
            }
            for i in &b.ops {
                let tick = self.tick(c, i.pc)?;
                let a = frame.args(&i.args)?;
                let name = op(i.code);
                if i.code == 96 {
                    let target = match i.x {
                        0 => i.key.unwrap(),
                        1 => call.id,
                        _ => *call.node.group.get(i.y).ok_or("bad SCC call")?,
                    };
                    let same = target == call.id || call.node.group.contains(&target);
                    log!(self, "{tick} {} call{}", i.pc, Args(&a));
                    let v = self.invoke(
                        target,
                        &a,
                        if same { measure } else { None },
                        call.level + 1,
                        c,
                    )?;
                    log!(self, "BIND {} %{}={v}", i.pc, i.dst);
                    frame.regs[i.dst] = Some(v);
                } else {
                    let row = self.log.rows + 1;
                    let result = match i.code {
                        1 => Ok(Str(self.module.strings[i.x].clone())),
                        2 => Ok(Bytes(self.module.blobs[i.x].clone())),
                        _ => eval(i.code, i.x, &a, row),
                    };
                    let v = match result {
                        Ok(x) => Item(x, row),
                        Err(e) => {
                            log!(self, "{tick} {} {name}{} ! {e}", i.pc, Args(&a));
                            return Err(e);
                        }
                    };
                    log!(self, "{tick} {} {name}{} -> %{}={v}", i.pc, Args(&a), i.dst);
                    frame.regs[i.dst] = Some(v);
                }
            }
            if let Some(a) = b.inv {
                let ok = frame.read(a)?;
                log!(self, "INV {} {ok}", b.pc);
                if !ok.yes()? {
                    return Err("E_LOOP_INVARIANT".into());
                }
            }
            if let (true, Some(a)) = (b.header, b.dec) {
                let n = frame.read(a)?.num()?;
                let back = previous.is_some_and(|p| b.back.contains(&p));
                log!(
                    self,
                    "RANK {} {n} back={back} previous={:?}",
                    b.pc,
                    last[block]
                );
                if back {
                    if let Some(p) = last[block] {
                        decrease(n, p)?
                    }
                }
                last[block] = Some(n);
            }
            let t = self.tick(c, b.end)?;
            let v = frame.read(b.arg)?;
            let mut args = vec![];
            let index = match b.term {
                0 => {
                    log!(self, "{t} {} ret {v}", b.end);
                    return Ok(v);
                }
                1 => 0,
                2 => usize::from(!v.yes()?),
                3 => {
                    if let Sum(tag, payload) = &v.0 {
                        args.push((**payload).clone());
                        *tag
                    } else {
                        return Err("expected sum".into());
                    }
                }
                _ => {
                    log!(self, "{t} {} trap S{v}", b.end);
                    return Err("E_TRAP".into());
                }
            };
            let e = b.edges.get(index).ok_or("bad branch")?;
            for &a in &e.args {
                args.push(frame.read(a)?)
            }
            log!(
                self,
                "{t} {} {} {v} -> B{}{}",
                b.end,
                TERMS[b.term as usize],
                e.to,
                Args(&args)
            );
            previous = Some(block);
            block = e.to;
            frame.slots = args;
        }
    }
}
fn decrease(n: i64, prev: i64) -> Res<()> {
    if n < 0 {
        Err("E_DEC_NEGATIVE".into())
    } else if n >= prev {
        Err("E_DEC_NOT_DECREASING".into())
    } else {
        Ok(())
    }
}
