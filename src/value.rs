//! Pure values for the well-typed fragment. Origins are evidence, never part of equality.
use crate::Res;
use std::{cmp::Ordering, collections::BTreeMap, fmt, rc::Rc};

#[derive(Clone)]
pub struct Item(pub Value, pub u64);
impl PartialEq for Item {
    fn eq(&self, b: &Self) -> bool {
        self.0 == b.0
    }
}
impl Eq for Item {}
impl Ord for Item {
    fn cmp(&self, b: &Self) -> Ordering {
        self.0.cmp(&b.0)
    }
}
impl PartialOrd for Item {
    fn partial_cmp(&self, b: &Self) -> Option<Ordering> {
        Some(self.cmp(b))
    }
}
impl fmt::Display for Item {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match &self.0 {
            Unit => f.write_str("()"),
            Bit(x) => write!(f, "{x}"),
            Int(x) => write!(f, "{x}"),
            Bytes(v) => write!(f, "X{}@{}", v.len(), self.1),
            Str(v) => write!(f, "S{}@{}", v.len(), self.1),
            Tuple(v) => write!(f, "T{}@{}", v.len(), self.1),
            Sum(k, _) => write!(f, "tag{k}@{}", self.1),
            List(v) => write!(f, "L{}@{}", v.len(), self.1),
            Map(v) => write!(f, "M{}@{}", v.len(), self.1),
        }
    }
}
#[derive(Clone, Ord, PartialOrd, Eq, PartialEq)]
pub enum Value {
    Unit,
    Bit(bool),
    Int(i64),
    Bytes(Rc<Vec<u8>>),
    Str(Rc<String>),
    Tuple(Rc<Vec<Item>>),
    Sum(usize, Rc<Item>),
    List(Seq),
    Map(Rc<BTreeMap<Item, Item>>),
}
use Value::*;
#[derive(Clone, Default, Ord, PartialOrd, Eq, PartialEq)]
pub struct Seq(Rc<Vec<Rc<Vec<Item>>>>);
impl Seq {
    fn len(&self) -> usize {
        self.0
            .last()
            .map_or(0, |last| (self.0.len() - 1) * 256 + last.len())
    }
    fn get(&self, i: usize) -> Option<&Item> {
        self.0.get(i / 256)?.get(i % 256)
    }
    fn push(&mut self, v: Item) {
        let p = Rc::make_mut(&mut self.0);
        if p.last().map_or(true, |v| v.len() == 256) {
            p.push(Rc::new(vec![v]))
        } else {
            Rc::make_mut(p.last_mut().unwrap()).push(v)
        }
    }
    fn put(&mut self, i: usize, v: Item) {
        Rc::make_mut(&mut Rc::make_mut(&mut self.0)[i / 256])[i % 256] = v
    }
}
impl Item {
    pub fn num(&self) -> Res<i64> {
        if let Int(n) = self.0 {
            Ok(n)
        } else {
            Err("expected i64".into())
        }
    }
    pub fn yes(&self) -> Res<bool> {
        if let Bit(b) = self.0 {
            Ok(b)
        } else {
            Err("expected bool".into())
        }
    }
    fn list(&self) -> Res<&Seq> {
        if let List(x) = &self.0 {
            Ok(x)
        } else {
            Err("expected list".into())
        }
    }
    fn map(&self) -> Res<&Rc<BTreeMap<Item, Item>>> {
        if let Map(m) = &self.0 {
            Ok(m)
        } else {
            Err("expected map".into())
        }
    }
    fn bytes(&self) -> Res<&[u8]> {
        match &self.0 {
            Bytes(v) => Ok(v),
            Str(s) => Ok(s.as_bytes()),
            _ => Err("expected bytes or text".into()),
        }
    }
}
fn opt(v: Option<Item>) -> Value {
    match v {
        Some(x) => Sum(1, Rc::new(x)),
        None => Sum(0, Rc::new(Item(Unit, 0))),
    }
}
fn list(it: impl Iterator<Item = Item>) -> Value {
    let mut v = Seq::default();
    for x in it {
        v.push(x)
    }
    List(v)
}
pub fn eval(c: u8, x: usize, a: &[Item], row: u64) -> Res<Value> {
    let n = || a[0].num();
    let m = || a[1].num();
    let checked = |r: Option<i64>| r.map(Int).ok_or("E_OVERFLOW");
    Ok(match c {
        3 => a[0].0.clone(),
        16 => checked(n()?.checked_add(m()?))?,
        17 => checked(n()?.checked_sub(m()?))?,
        18 => checked(n()?.checked_mul(m()?))?,
        19 | 20 => {
            if m()? == 0 {
                return Err("E_DIV_ZERO".into());
            }
            checked(if c == 19 {
                n()?.checked_div(m()?)
            } else {
                n()?.checked_rem(m()?)
            })?
        }
        21 => checked(n()?.checked_neg())?,
        22 => Int(n()?.wrapping_add(m()?)),
        23 => Int(n()?.wrapping_sub(m()?)),
        24 => Int(n()?.wrapping_mul(m()?)),
        25 => Int(n()? & m()?),
        26 => Int(n()? | m()?),
        27 => Int(n()? ^ m()?),
        28 => Int(n()?.wrapping_shl(m()? as u32)),
        29 => Int(n()?.wrapping_shr(m()? as u32)),
        30 => Int((n()? as u64).wrapping_shr(m()? as u32) as i64),
        32 => Bit(a[0] == a[1]),
        33 => Bit(a[0] != a[1]),
        34 => Bit(n()? < m()?),
        35 => Bit(n()? <= m()?),
        36 => Bit(n()? > m()?),
        37 => Bit(n()? >= m()?),
        38 => Bit(!a[0].yes()?),
        39 => Bit(a[0].yes()? & a[1].yes()?),
        40 => Bit(a[0].yes()? | a[1].yes()?),
        41 => a[if a[0].yes()? { 1 } else { 2 }].0.clone(),
        48 => {
            if a.is_empty() {
                Unit
            } else {
                Tuple(Rc::new(a.to_vec()))
            }
        }
        49 => {
            if let Tuple(v) = &a[0].0 {
                v.get(x).ok_or("bad projection")?.0.clone()
            } else {
                return Err("expected tuple".into());
            }
        }
        50 => Sum(x, Rc::new(a[0].clone())),
        64 | 65 => Int(a[0].bytes()?.len() as i64),
        66 | 67 => {
            let l = a[0].bytes()?;
            let r = a[1].bytes()?;
            if l.len() + r.len() > 268435456 {
                return Err("E_HEAP_LIMIT".into());
            }
            let mut v = Vec::with_capacity(l.len() + r.len());
            v.extend(l);
            v.extend(r);
            if c == 67 {
                Bytes(Rc::new(v))
            } else {
                Str(Rc::new(String::from_utf8(v).map_err(|_| "bad text")?))
            }
        }
        68 | 69 => {
            let bytes = a[0].bytes()?;
            let range = m()? as usize..a[2].num()? as usize;
            let s = if c == 68 {
                if let Str(t) = &a[0].0 {
                    t.get(range).map(|s| Str(Rc::new(s.to_string())))
                } else {
                    return Err("expected str".into());
                }
            } else {
                bytes.get(range).map(|v| Bytes(Rc::new(v.to_vec())))
            };
            opt(s.map(|v| Item(v, row)))
        }
        70 => opt(a[0]
            .bytes()?
            .get(m()? as usize)
            .map(|v| Item(Int(*v as i64), row))),
        71 => Bytes(Rc::new(a[0].bytes()?.to_vec())),
        72 => opt(std::str::from_utf8(a[0].bytes()?)
            .ok()
            .map(|v| Item(Str(Rc::new(v.to_owned())), row))),
        80 => List(Seq::default()),
        81 => list(a.iter().cloned()),
        82 => Int(a[0].list()?.len() as i64),
        83 => {
            let mut v = a[0].list()?.clone();
            v.push(a[1].clone());
            List(v)
        }
        84 => opt(a[0].list()?.get(m()? as usize).cloned()),
        85 => {
            let mut v = a[0].list()?.clone();
            let i = m()? as usize;
            if i < v.len() {
                v.put(i, a[2].clone());
                opt(Some(Item(List(v), row)))
            } else {
                opt(None)
            }
        }
        86 => Map(Rc::new(BTreeMap::new())),
        87 => Int(a[0].map()?.len() as i64),
        88 => opt(a[0].map()?.get(&a[1]).cloned()),
        89 | 90 => {
            let mut v = a[0].map()?.clone();
            if c == 89 {
                Rc::make_mut(&mut v).insert(a[1].clone(), a[2].clone());
            } else {
                Rc::make_mut(&mut v).remove(&a[1]);
            }
            Map(v)
        }
        91 => list(a[0].map()?.keys().cloned()),
        112..=116 => return Err("E_CAPABILITY".into()),
        120 => {
            if a[0].yes()? {
                Unit
            } else {
                return Err("E_TEST_ASSERT".into());
            }
        }
        127 => return Err("E_HOLE_REACHED".into()),
        _ => return Err("unsupported operation".into()),
    })
}
