import BAIFAIProver.Guest

/-! A closed replay for the pinned bin.uleb128(300) execution. Word
    intermediates on this path are nonnegative. Absolute PCs are decimal. -/
namespace BAIFAIProver.Pilot

abbrev Bytes := List Nat
open BAIFAIProver.ULEB (table slice)

-- Seed bytes [60216,60248)
def u8ID : Bytes := [
  0x49, 0x01, 0x21, 0xcf, 0x9c, 0x89, 0x52, 0x18, 0x41, 0xa9, 0x4f, 0xc8,
  0xf5, 0x0c, 0x11, 0xfe, 0xd5, 0x17, 0x29, 0x64, 0x59, 0x67, 0x39, 0x09,
  0x61, 0x1d, 0x7d, 0xad, 0xd5, 0xae, 0x4d, 0xe3]

-- Seed bytes [118354,118386)
def ulebID : Bytes := [
  0x82, 0xee, 0x97, 0xe6, 0xae, 0xa8, 0x63, 0x58, 0x50, 0x9d, 0x90, 0xc1,
  0xb2, 0xcf, 0x92, 0x5f, 0x82, 0xd8, 0xc7, 0x8e, 0xee, 0xd0, 0x09, 0xa0,
  0x18, 0x21, 0xcd, 0x52, 0x08, 0x63, 0x6c, 0x4a]

-- Seed bytes [60216,60316)
def rawU8 : Bytes := [
  0x49, 0x01, 0x21, 0xcf, 0x9c, 0x89, 0x52, 0x18, 0x41, 0xa9, 0x4f, 0xc8,
  0xf5, 0x0c, 0x11, 0xfe, 0xd5, 0x17, 0x29, 0x64, 0x59, 0x67, 0x39, 0x09,
  0x61, 0x1d, 0x7d, 0xad, 0xd5, 0xae, 0x4d, 0xe3, 0x40, 0x00, 0x00, 0x00,
  0x00, 0x01, 0x01, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x03, 0x00,
  0x00, 0x04, 0x00, 0x02, 0x04, 0x01, 0x19, 0x04, 0x00, 0x03, 0xff, 0x01,
  0x02, 0x16, 0x07, 0x01, 0x03, 0x01, 0x03, 0x45, 0x07, 0x00, 0x07, 0x01,
  0x07, 0x02, 0x03, 0x07, 0x03, 0x02, 0x01, 0x00, 0x02, 0x00, 0x01, 0x00,
  0x00, 0x01, 0x04, 0x02, 0x00, 0x00, 0x07, 0x04, 0x01, 0x07, 0x00, 0x00,
  0x00, 0x06, 0x00, 0x00]

-- Seed bytes [118354,118592)
def rawUleb : Bytes := [
  0x82, 0xee, 0x97, 0xe6, 0xae, 0xa8, 0x63, 0x58, 0x50, 0x9d, 0x90, 0xc1,
  0xb2, 0xcf, 0x92, 0x5f, 0x82, 0xd8, 0xc7, 0x8e, 0xee, 0xd0, 0x09, 0xa0,
  0x18, 0x21, 0xcd, 0x52, 0x08, 0x63, 0x6c, 0x4a, 0xca, 0x00, 0x00, 0x00,
  0x00, 0x01, 0x01, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x04, 0x00,
  0x00, 0x02, 0x00, 0x19, 0x04, 0x00, 0x03, 0xff, 0xff, 0xff, 0xff, 0x0f,
  0x01, 0x02, 0x00, 0x01, 0x01, 0x03, 0x07, 0x00, 0x07, 0x01, 0x03, 0x06,
  0x03, 0x01, 0x07, 0x01, 0x05, 0x07, 0x04, 0x06, 0x02, 0x03, 0x06, 0x00,
  0x03, 0x03, 0x06, 0x01, 0x04, 0x03, 0x06, 0x02, 0x05, 0x19, 0x07, 0x02,
  0x03, 0xff, 0x00, 0x06, 0x1e, 0x07, 0x02, 0x03, 0x07, 0x07, 0x21, 0x07,
  0x06, 0x03, 0x00, 0x02, 0x07, 0x07, 0x02, 0x00, 0x03, 0x00, 0x00, 0x00,
  0x04, 0x08, 0x1a, 0x07, 0x05, 0x03, 0x80, 0x01, 0x09, 0x60, 0x00, 0x49,
  0x01, 0x21, 0xcf, 0x9c, 0x89, 0x52, 0x18, 0x41, 0xa9, 0x4f, 0xc8, 0xf5,
  0x0c, 0x11, 0xfe, 0xd5, 0x17, 0x29, 0x64, 0x59, 0x67, 0x39, 0x09, 0x61,
  0x1d, 0x7d, 0xad, 0xd5, 0xae, 0x4d, 0xe3, 0x01, 0x07, 0x08, 0x0a, 0x43,
  0x07, 0x03, 0x07, 0x09, 0x0b, 0x17, 0x07, 0x04, 0x03, 0x01, 0x01, 0x01,
  0x03, 0x07, 0x06, 0x07, 0x0a, 0x07, 0x0b, 0x00, 0x00, 0x02, 0x0c, 0x60,
  0x00, 0x49, 0x01, 0x21, 0xcf, 0x9c, 0x89, 0x52, 0x18, 0x41, 0xa9, 0x4f,
  0xc8, 0xf5, 0x0c, 0x11, 0xfe, 0xd5, 0x17, 0x29, 0x64, 0x59, 0x67, 0x39,
  0x09, 0x61, 0x1d, 0x7d, 0xad, 0xd5, 0xae, 0x4d, 0xe3, 0x01, 0x07, 0x05,
  0x0d, 0x43, 0x07, 0x03, 0x07, 0x0c, 0x00, 0x07, 0x0d, 0x00]

inductive Arg where
  | lit (n : Nat)
  | input
  | slot (i : Nat)
  | reg (i : Nat)
  deriving DecidableEq, Repr

inductive Op where
  | constBytes (dst pool : Nat)
  | put (dst code : Nat) (args : List Arg)
  | callU8 (dst : Nat) (a : Arg)
  | jmp1 (args : List Arg)
  | br23 (test : Arg)
  | match12 (test : Arg)
  | ret (a : Arg)
  deriving DecidableEq, Repr

/-- The two routines, including the unused failure arm. -/
def fetch : Nat → Option Op
  | 60266 => some (.constBytes 0 4)
  | 60269 => some (.put 1 0x19 [.input, .lit 255])
  | 60276 => some (.put 2 0x16 [.reg 1, .lit 1])
  | 60282 => some (.put 3 0x45 [.reg 0, .reg 1, .reg 2])
  | 60290 => some (.match12 (.reg 3))
  | 60302 => some (.constBytes 4 0)
  | 60305 => some (.ret (.reg 4))
  | 60312 => some (.ret (.slot 0))
  | 118404 => some (.put 0 0x19 [.input, .lit 4294967295])
  | 118414 => some (.constBytes 1 0)
  | 118417 => some (.jmp1 [.reg 0, .reg 1, .lit 6])
  | 118434 => some (.put 2 0x03 [.slot 0])
  | 118438 => some (.put 3 0x03 [.slot 1])
  | 118442 => some (.put 4 0x03 [.slot 2])
  | 118446 => some (.put 5 0x19 [.reg 2, .lit 127])
  | 118453 => some (.put 6 0x1e [.reg 2, .lit 7])
  | 118459 => some (.put 7 0x21 [.reg 6, .lit 0])
  | 118465 => some (.br23 (.reg 7))
  | 118475 => some (.put 8 0x1a [.reg 5, .lit 128])
  | 118482 => some (.callU8 9 (.reg 8))
  | 118520 => some (.put 10 0x43 [.reg 3, .reg 9])
  | 118526 => some (.put 11 0x17 [.reg 4, .lit 1])
  | 118532 => some (.jmp1 [.reg 6, .reg 10, .reg 11])
  | 118544 => some (.callU8 12 (.reg 5))
  | 118582 => some (.put 13 0x43 [.reg 3, .reg 12])
  | 118588 => some (.ret (.reg 13))
  | _ => none

/-- Positive signed LEB bytes needed for this listing, including the
    extra zero byte when the final payload would set the sign bit. -/
def sleb : Nat → Nat → Bytes
  | 0, _ => []
  | n+1, x => if x < 64 then [x] else (x % 128 + 128) :: sleb n (x / 128)

def argBytes : Arg → Bytes
  | .lit x => 3 :: sleb 5 x
  | .input => [4,0]
  | .slot i => [6,i]
  | .reg i => [7,i]

def opBytes : Op → Bytes
  | .constBytes dst pool => [dst,2,pool]
  | .put dst code args => [dst,code] ++ args.flatMap argBytes
  | .callU8 dst a => [dst,96,0] ++ u8ID ++ [1] ++ argBytes a
  | .jmp1 args => [1,1,args.length] ++ args.flatMap argBytes
  | .br23 a => [2] ++ argBytes a ++ [2,0,3,0]
  | .match12 a => [3] ++ argBytes a ++ [2,1,0,2,0]
  | .ret a => [0] ++ argBytes a

/-- Fetch contiguous instruction bytes using the same address advance
    as execution. A missing instruction leaves an impossible byte. -/
def spanBytes : Nat → Nat → Bytes
  | 0, _ => []
  | k+1, pc =>
    match fetch pc with
    | none => [256]
    | some op => opBytes op ++ spanBytes k (pc + (opBytes op).length)

def record (id : Bytes) (numBlocks : Nat) (body : Bytes) : Bytes :=
  id ++ [body.length + 12,0,0,0] ++ [0,1,1,7,0,0,0,0,0,1,numBlocks] ++ body ++ [0]

def packedU8 := record u8ID 3 (
  [0,0,4] ++ spanBytes 5 60266 ++
  [1,0,0,1] ++ spanBytes 2 60302 ++
  [1,7,0,0] ++ spanBytes 1 60312)

def packedUleb := record ulebID 4 (
  [0,0,2] ++ spanBytes 3 118404 ++
  [3,1,7,1,5,7,4,6] ++ spanBytes 7 118434 ++
  [0,0,4] ++ spanBytes 5 118475 ++
  [0,0,2] ++ spanBytes 3 118544)

set_option maxRecDepth 4096 in
theorem exact_u8 : packedU8 = rawU8 := by decide +kernel

set_option maxRecDepth 4096 in
theorem exact_uleb : packedUleb = rawUleb := by decide +kernel


/-- The byte values carry the full value and the row which produced it.
    A successful slice also carries the tag's payload. -/
inductive Val where
  | num (n : Nat)
  | bit (b : Bool)
  | bytes (row : Nat) (data : Bytes)
  | tag (row : Nat) (payload : Option Bytes)
  | unit
  deriving DecidableEq, Repr

inductive Row where
  | enter (base depth arg : Nat)
  | region
  | store (pc code : Nat) (args : List Val) (dst : Nat) (v : Val)
  | jump (pc : Nat) (tested : Val) (block : Nat) (params : List Val)
  | rank (pc n : Nat) (back : Bool) (previous : Option Nat)
  | call (pc n : Nat)
  | ret (pc : Nat) (v : Val)
  | leave (base depth : Nat) (v : Val)
  | bind (pc dst : Nat) (v : Val)
  | halt (v : Val) (functional contracts : Nat)
  deriving DecidableEq, Repr

def functional : Row → Bool
  | .store .. | .jump .. | .call .. | .ret .. => true
  | _ => false

structure Frame where
  pc : Nat
  input : Nat
  regs : List (Nat × Val) := []
  slots : List Val := []
  lastRank : Option Nat := none

structure Caller where
  frame : Frame
  callPC : Nat
  dst : Nat

def Frame.read (s : Frame) : Arg → Option Val
  | .input => some (.num s.input)
  | .lit n => some (.num n)
  | .reg i => s.regs.lookup i
  | .slot i => s.slots[i]?

def Frame.put (s : Frame) (i : Nat) (v : Val) : Frame :=
  {s with regs := (i,v) :: s.regs}

def copy (row : Nat) : Val → Val
  | .bytes _ bs => .bytes row bs
  | .tag _ payload => .tag row payload
  | v => v

/-- Only the instruction forms needed for these two records. -/
def eval (row : Nat) : Nat → List Val → Option Val
  | 0x03, [v] => some (copy row v)
  | 0x16, [.num a, .num b] => some (.num ((a+b) % 2^64))
  | 0x17, [.num a, .num b] => some (.num ((a + 2^64 - b) % 2^64))
  | 0x19, [.num a, .num b] => some (.num (a &&& b))
  | 0x1a, [.num a, .num b] => some (.num (a ||| b))
  | 0x1e, [.num a, .num b] => some (.num (a >>> (b % 64)))
  | 0x21, [.num a, .num b] => some (.bit (a != b))
  | 0x43, [.bytes _ xs, .bytes _ ys] => some (.bytes row (xs ++ ys))
  | 0x45, [.bytes _ xs, .num lo, .num hi] => some (.tag row (slice xs lo hi))
  | _, _ => none

/-- One invocation emits one functional row and any associated bookkeeping.
    Only a single nonrecursive call to u8 can be active at once. -/
def advance (row : Nat) (s : Frame) (caller : Option Caller) :
    Option (List Row × Sum (Frame × Option Caller) Val) := do
  let op ← fetch s.pc
  let next := {s with pc := s.pc + (opBytes op).length}
  match op with
  | .constBytes dst pool =>
    let data ← match pool with
      | 0 => some []
      | 4 => some table
      | _ => none
    let v := Val.bytes row data
    return ([.store s.pc 2 [] dst v], .inl (next.put dst v, caller))
  | .put dst code args =>
    let vs ← args.mapM s.read
    let v ← eval row code vs
    return ([.store s.pc code vs dst v], .inl (next.put dst v, caller))
  | .jmp1 args =>
    let ps ← args.mapM s.read
    return ([.jump s.pc .unit 1 ps], .inl ({s with pc := 118434, slots := ps}, caller))
  | .br23 a =>
    let .num n ← s.read (.reg 4) | none
    let .bit cond ← s.read a | none
    let back := s.lastRank.isSome
    if let some prev := s.lastRank then guard (n < prev)
    let dst := if cond then 2 else 3
    let pc := if cond then 118475 else 118544
    return ([.rank 118426 n back s.lastRank, .jump s.pc (.bit cond) dst []],
            .inl ({s with pc, slots := [], lastRank := some n}, caller))
  | .callU8 dst a =>
    guard caller.isNone
    let .num n ← s.read a | none
    return ([.call s.pc n, .enter 60216 1 n, .region],
            .inl (⟨60266,n,[],[],none⟩, some ⟨next,s.pc,dst⟩))
  | .match12 a =>
    let .tag origin payload ← s.read a | none
    let (dst,pc,ps) := match payload with
      | some bs => (2,60312,[Val.bytes origin bs])
      | none => (1,60302,[Val.unit])
    return ([.jump s.pc (.tag origin payload) dst ps], .inl ({s with pc, slots := ps}, caller))
  | .ret a =>
    let v ← s.read a
    match caller with
    | some c =>
      return ([.ret s.pc v, .leave 60216 1 v, .bind c.callPC c.dst v],
              .inl (c.frame.put c.dst v, none))
    | none => return ([.ret s.pc v, .leave 118354 0 v], .inr v)

/-- Fuel counts only functional rows. Zero cannot manufacture a return. -/
def run : Nat → Nat → Frame → Option Caller → Option (List Row × Val)
  | 0, _, _, _ => none
  | k+1, row, s, c => do
    let (rows, result) ← advance row s c
    match result with
    | .inr v => return (rows, v)
    | .inl (t, next) =>
      let (rest, v) ← run k (row + rows.length) t next
      return (rows ++ rest, v)

def replay (fuel : Nat) : Option (List Row) := do
  let (rows, v) ← run fuel 3 {pc := 118404, input := 300} none
  return [.enter 118354 0 300, .region] ++ rows ++ [.halt v (rows.countP functional) 0]


/-- Typed transcription of rows 1 through 51, with byte and sum values
    expanded in place of printed length and origin abbreviations. -/
def expected : List Row := [
  .enter 118354 0 300,
  .region,
  .store 118404 0x19 [.num 300, .num 4294967295] 0 (.num 300),
  .store 118414 0x02 [] 1 (.bytes 4 []),
  .jump 118417 .unit 1 [.num 300, .bytes 4 [], .num 6],
  .store 118434 0x03 [.num 300] 2 (.num 300),
  .store 118438 0x03 [.bytes 4 []] 3 (.bytes 7 []),
  .store 118442 0x03 [.num 6] 4 (.num 6),
  .store 118446 0x19 [.num 300, .num 127] 5 (.num 44),
  .store 118453 0x1e [.num 300, .num 7] 6 (.num 2),
  .store 118459 0x21 [.num 2, .num 0] 7 (.bit true),
  .rank 118426 6 false none,
  .jump 118465 (.bit true) 2 [],
  .store 118475 0x1a [.num 44, .num 128] 8 (.num 172),
  .call 118482 172,
  .enter 60216 1 172,
  .region,
  .store 60266 0x02 [] 0 (.bytes 18 table),
  .store 60269 0x19 [.num 172, .num 255] 1 (.num 172),
  .store 60276 0x16 [.num 172, .num 1] 2 (.num 173),
  .store 60282 0x45 [.bytes 18 table, .num 172, .num 173] 3 (.tag 21 (some [172])),
  .jump 60290 (.tag 21 (some [172])) 2 [.bytes 21 [172]],
  .ret 60312 (.bytes 21 [172]),
  .leave 60216 1 (.bytes 21 [172]),
  .bind 118482 9 (.bytes 21 [172]),
  .store 118520 0x43 [.bytes 7 [], .bytes 21 [172]] 10 (.bytes 26 [172]),
  .store 118526 0x17 [.num 6, .num 1] 11 (.num 5),
  .jump 118532 .unit 1 [.num 2, .bytes 26 [172], .num 5],
  .store 118434 0x03 [.num 2] 2 (.num 2),
  .store 118438 0x03 [.bytes 26 [172]] 3 (.bytes 30 [172]),
  .store 118442 0x03 [.num 5] 4 (.num 5),
  .store 118446 0x19 [.num 2, .num 127] 5 (.num 2),
  .store 118453 0x1e [.num 2, .num 7] 6 (.num 0),
  .store 118459 0x21 [.num 0, .num 0] 7 (.bit false),
  .rank 118426 5 true (some 6),
  .jump 118465 (.bit false) 3 [],
  .call 118544 2,
  .enter 60216 1 2,
  .region,
  .store 60266 0x02 [] 0 (.bytes 40 table),
  .store 60269 0x19 [.num 2, .num 255] 1 (.num 2),
  .store 60276 0x16 [.num 2, .num 1] 2 (.num 3),
  .store 60282 0x45 [.bytes 40 table, .num 2, .num 3] 3 (.tag 43 (some [2])),
  .jump 60290 (.tag 43 (some [2])) 2 [.bytes 43 [2]],
  .ret 60312 (.bytes 43 [2]),
  .leave 60216 1 (.bytes 43 [2]),
  .bind 118544 12 (.bytes 43 [2]),
  .store 118582 0x43 [.bytes 30 [172], .bytes 43 [2]] 13 (.bytes 48 [172,2]),
  .ret 118588 (.bytes 48 [172,2]),
  .leave 118354 0 (.bytes 48 [172,2]),
  .halt (.bytes 48 [172,2]) 37 0
]

set_option maxRecDepth 8192
set_option maxHeartbeats 1200000

theorem counts : expected.length = 51 ∧ expected.countP functional = 37 := by decide +kernel

theorem exact_rows : replay 37 = some expected := by decide +kernel

theorem short_fuel : replay 36 = none := by decide +kernel

/-- Read the actual final event without assuming a particular output. -/
def reported (rows : List Row) : Option Bytes :=
  match rows.getLast? with
  | some (.halt (.bytes _ bs) _ _) => some bs
  | _ => none

theorem output300 : (replay 37).bind reported = some [0xac, 0x02] := by
  rw [exact_rows]
  decide +kernel

theorem model_agrees : (replay 37).bind reported = ULEB.guest 300 :=
  output300.trans ULEB.example300.symm

theorem decoded300 (suffix : Bytes) :
    ((replay 37).bind reported).bind (fun bs => ULEB.read32 (bs ++ suffix)) =
      some (300, suffix) := by
  rw [model_agrees]
  exact ULEB.guest_roundtrip 300 suffix

/-- The serialized program fragments must also start at the stated PCs. -/
theorem addresses :
    60216 + 47 + 3 = 60266 ∧
    60266 + (spanBytes 5 60266).length + 4 = 60302 ∧
    60302 + (spanBytes 2 60302).length + 4 = 60312 ∧
    60312 + (spanBytes 1 60312).length + 1 = 60316 ∧
    118354 + 47 + 3 = 118404 ∧
    118404 + (spanBytes 3 118404).length = 118426 ∧
    118426 + 8 = 118434 ∧
    118434 + (spanBytes 7 118434).length + 3 = 118475 ∧
    118475 + (spanBytes 5 118475).length + 3 = 118544 ∧
    118544 + (spanBytes 3 118544).length + 1 = 118592 := by decide +kernel

#print axioms exact_u8
#print axioms exact_uleb
#print axioms counts
#print axioms exact_rows
#print axioms short_fuel
#print axioms output300
#print axioms model_agrees
#print axioms decoded300
#print axioms addresses

end BAIFAIProver.Pilot
