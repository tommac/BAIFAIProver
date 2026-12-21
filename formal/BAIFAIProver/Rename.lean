import BAIFAIProver.Trace

/-! Dense SSA register numbering in the successful branch of
    ir.canonicalize_region. Block labels and block parameter slots do not move. -/
namespace BAIFAIProver.SSA

structure Naming (R S : Type) where
  tag : R → S
  orig : S → R
  left : ∀ r, orig (tag r) = r
  right : ∀ d, tag (orig d) = d

abbrev Defined (defs : List Nat) := { r : Nat // r ∈ defs }

/-- defs lists instruction destinations in block and instruction order.
    Membership of every register reference is enforced by its type. -/
def dense (defs : List Nat) (unique : defs.Nodup) :
    Naming (Defined defs) (Fin defs.length) where
  tag r := ⟨defs.idxOf r.val, List.idxOf_lt_length_of_mem r.property⟩
  orig i := ⟨defs[i.val], List.getElem_mem i.isLt⟩
  left r := Subtype.ext (List.getElem_idxOf (List.idxOf_lt_length_of_mem r.property))
  right i := Fin.ext (unique.idxOf_getElem i.val i.isLt)

variable {R S V : Type}

theorem injective (f : Naming R S) : Function.Injective f.tag := by
  intro a b h
  simpa only [f.left] using congrArg f.orig h

theorem onto (f : Naming R S) : Function.Surjective f.tag :=
  fun d => ⟨f.orig d, f.right d⟩

/-- Literals and immutable function inputs are supplied as fixed values. -/
inductive Arg (R V : Type) where
  | reg (r : R)
  | param (i : Nat)
  | fixed (value : V)

abbrev File (R V : Type) := R → Option V

inductive State (R V : Type) where
  | live (pc : Nat) (regs : File R V) (params : List V)
  | stop (result : Except String V)

structure Target (R V : Type) where
  pc : Nat
  args : List (Arg R V)

/-- An instruction advances to pc+1. A terminator jumps to a block entry,
    selects an arm, returns or traps. A selector emits the chosen arm index
    and leading values (e.g. the payload of a sum). -/
inductive Action (R V : Type) where
  | inst (dst : R) (op : List V → Option V) (args : List (Arg R V))
  | jump (target : Target R V)
  | select (test : Arg R V) (choose : V → Option (Nat × List V)) (arms : List (Target R V))
  | ret (value : Arg R V)
  | trap (reason : String)

abbrev Code (R V : Type) := Nat → Option (Action R V)

def read (regs : File R V) (ps : List V) : Arg R V → Option V
  | .reg r => regs r
  | .param i => ps[i]?
  | .fixed v => some v

def write [DecidableEq R] (regs : File R V) (dst : R) (value : V) : File R V :=
  fun r => if r = dst then some value else regs r

/-- Evaluate *all* arguments in the old environment before replacing ps. -/
def transfer (regs : File R V) (ps front : List V) (dest : Target R V) :
    Option (State R V) :=
  (dest.args.mapM (read regs ps)).map fun vs => .live dest.pc regs (front ++ vs)

def perform [DecidableEq R] (pc : Nat) (regs : File R V) (ps : List V) :
    Action R V → Option (State R V)
  | .inst dst op args =>
    ((args.mapM (read regs ps)).bind op).map fun v =>
      .live (pc+1) (write regs dst v) ps
  | .jump dest => transfer regs ps [] dest
  | .select test choose arms =>
    ((read regs ps test).bind choose).bind fun choice =>
      arms[choice.1]?.bind (transfer regs ps choice.2)
  | .ret a => (read regs ps a).map fun v => .stop (.ok v)
  | .trap reason => some (.stop (.error reason))

def step [DecidableEq R] (code : Code R V) : State R V → Option (State R V)
  | .live pc regs ps => (code pc).bind (perform pc regs ps)
  | .stop _ => none

variable (f : Naming R S)

def arg : Arg R V → Arg S V
  | .reg r => .reg (f.tag r)
  | .param i => .param i
  | .fixed v => .fixed v

def target (d : Target R V) : Target S V := ⟨d.pc, d.args.map (arg f)⟩

def action : Action R V → Action S V
  | .inst dst op args => .inst (f.tag dst) op (args.map (arg f))
  | .jump d => .jump (target f d)
  | .select test choose arms => .select (arg f test) choose (arms.map (target f))
  | .ret a => .ret (arg f a)
  | .trap reason => .trap reason

def renamed (code : Code R V) : Code S V := fun pc => (code pc).map (action f)

def state : State R V → State S V
  | .live pc regs ps => .live pc (regs ∘ f.orig) ps
  | .stop result => .stop result

theorem read_arg (regs : File R V) (ps : List V) (a : Arg R V) :
    read (regs ∘ f.orig) ps (arg f a) = read regs ps a := by
  cases a <;> simp [read, arg, f.left]

theorem read_args (regs : File R V) (ps : List V) (args : List (Arg R V)) :
    (args.map (arg f)).mapM (read (regs ∘ f.orig) ps) = args.mapM (read regs ps) := by
  induction args with
  | nil => rfl
  | cons a as ih => simp only [List.map_cons, List.mapM_cons, read_arg, ih]

theorem transfer_same (regs : File R V) (ps front : List V) (d : Target R V) :
    transfer (regs ∘ f.orig) ps front (target f d) =
      (transfer regs ps front d).map (state f) := by
  simp only [transfer, target, read_args, Option.map_map]
  rfl

variable [DecidableEq R] [DecidableEq S]

theorem write_same (regs : File R V) (dst : R) (v : V) :
    write (regs ∘ f.orig) (f.tag dst) v = write regs dst v ∘ f.orig := by
  funext r
  have hr : r = f.tag dst ↔ f.orig r = dst :=
    ⟨fun h => h.symm ▸ f.left dst, fun h => (f.right r).symm.trans (congrArg f.tag h)⟩
  simp only [write, Function.comp_apply, hr]

theorem perform_same (pc : Nat) (regs : File R V) (ps : List V) (a : Action R V) :
    perform pc (regs ∘ f.orig) ps (action f a) =
      (perform pc regs ps a).map (state f) := by
  cases a with
  | inst dst op args =>
    simp only [action, perform, read_args, Option.map_map, write_same]
    rfl
  | jump d => exact transfer_same f regs ps [] d
  | select test choose arms =>
    simp only [action, perform, read_arg, List.getElem?_map]
    cases (read regs ps test).bind choose with
    | none => rfl
    | some c =>
      simp only [Option.bind_some]
      cases arms[c.1]? with
      | none => rfl
      | some dest => exact transfer_same f regs ps c.2 dest
  | ret a =>
    simp only [action, perform, read_arg, Option.map_map]
    rfl
  | trap reason => rfl

theorem step_same (code : Code R V) (s : State R V) :
    step (renamed f code) (state f s) = (step code s).map (state f) := by
  cases s with
  | stop _ => rfl
  | live pc regs ps =>
    simp only [step, renamed, state]
    cases code pc with
    | none => rfl
    | some a => exact perform_same f pc regs ps a

/-- Equality at every finite prefix, including stuck transitions and terminal outcomes. -/
theorem run_same (code : Code R V) (s : State R V) (n : Nat) :
    Trace.run (step (renamed f code)) n (state f s) =
      (Trace.run (step code) n s).map (state f) := by
  induction n generalizing s with
  | zero => rfl
  | succ n ih =>
    rw [Trace.run, Trace.run, step_same]
    cases step code s with
    | none => rfl
    | some t => exact ih t

theorem dense_preserves (defs : List Nat) (unique : defs.Nodup)
    (code : Code (Defined defs) V) (s : State (Defined defs) V)
    (n : Nat) (out : Except String V)
    (h : Trace.run (step code) n s = some (.stop out)) :
    Trace.run (step (renamed (dense defs unique) code)) n
      (state (dense defs unique) s) = some (.stop out) := by
  rw [run_same, h]
  rfl

end BAIFAIProver.SSA
