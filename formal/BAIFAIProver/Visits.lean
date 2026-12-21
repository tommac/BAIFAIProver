import BAIFAIProver.Guest
import BAIFAIProver.Trace

/-! At this granularity each row describes a whole encoder loop visit.
    This example does not count VM instructions. -/
namespace BAIFAIProver.ULEB

inductive Visit where
  | header (rank : Nat) (remaining : Word) (acc : Bytes)
  | done (output : Bytes)
  deriving DecidableEq, Repr

def start (x : Word) := Visit.header 6 (x &&& 4294967295) []

def visitStep : Visit → Option Visit
  | .header (rank+1) x acc =>
    let low := x &&& 127
    let next := x >>> 7
    if next ≠ 0 then some (.header rank next (acc ++ u8 (low ||| 128)))
    else some (.done (acc ++ u8 low))
  | _ => none

def result : Visit → Option Bytes
  | .header rank x acc => loop rank x acc
  | .done bs => some bs

theorem visit_preserves (s t : Visit) (h : visitStep s = some t) :
    result s = result t := by
  cases s with
  | done => contradiction
  | header rank x acc =>
    cases rank with
    | zero => contradiction
    | succ k =>
      simp only [visitStep] at h
      rw [result, loop]
      split at h
      · rename_i hn
        rw [ite_eq_left hn, ← Option.some.inj h]
        rfl
      · rename_i hz
        rw [ite_eq_right hz, ← Option.some.inj h]
        rfl

theorem run_preserves (n : Nat) (s t : Visit) (h : Trace.run visitStep n s = some t) :
    result s = result t := by
  induction n generalizing s with
  | zero => rw [Option.some.inj h]
  | succ k ih =>
    cases hs : visitStep s with
    | none => simp [Trace.run, hs] at h
    | some u =>
      simp only [Trace.run, hs, Option.bind_some] at h
      exact (visit_preserves _ _ hs).trans (ih _ h)

/-- A checked visit transcript ending in a return must give the canonical encoding. -/
theorem checked_output {Delta : Type} (applyDelta : Visit → Delta → Option Visit)
    (x : Word) (rows : List Delta) (out : Bytes)
    (checked : Trace.check visitStep applyDelta (start x) rows = some (.done out)) :
    out = encode (x.toNat % 2^32) := by
  have h := run_preserves _ _ _ (Trace.sound visitStep applyDelta _ _ _ checked)
  change guest x = some out at h
  exact Option.some.inj (h.symm.trans (guest_correct x).1)

def replaceState (_ : Visit) (t : Visit) := some t

def rows300 : List Visit := [.header 5 2 [0xac], .done [0xac, 0x02]]

set_option maxRecDepth 4096 in
theorem rows300_ok :
    Trace.check visitStep replaceState (start 300) rows300 = some (.done [0xac, 0x02]) := by
  decide +kernel

set_option maxRecDepth 4096 in
theorem rows300_bad :
    Trace.check visitStep replaceState (start 300)
      [.header 5 2 [0xad], .done [0xac, 0x02]] = none := by
  decide +kernel

end BAIFAIProver.ULEB
