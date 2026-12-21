import Std

/-! A transcript verifies individual transitions of a deterministic abstract machine.
    The terminal state must encode the result or failure. -/
namespace BAIFAIProver.Trace

variable {State Delta : Type}
variable (step : State → Option State) (applyDelta : State → Delta → Option State)

/-- Run exactly the given number of transitions. None means halted too early. -/
def run : Nat → State → Option State
  | 0, s => some s
  | n+1, s => (step s).bind (run n)

variable [DecidableEq State]

/-- Reconstruct each proposed successor and compare its full state with the rules. -/
def check : State → List Delta → Option State
  | s, [] => some s
  | s, d :: ds =>
    match applyDelta s d with
    | none => none
    | some t => if step s = some t then check t ds else none

theorem sound (s t : State) (rows : List Delta)
    (h : check step applyDelta s rows = some t) :
    run step rows.length s = some t := by
  induction rows generalizing s with
  | nil => exact h
  | cons d ds ih =>
    rw [check] at h
    cases hd : applyDelta s d with
    | none => simp [hd] at h
    | some x =>
      simp only [hd] at h
      split at h
      · rename_i hs
        rw [List.length_cons, run, hs, Option.bind_some]
        exact ih x h
      · contradiction

/-- Pages may be joined only at a common full state. -/
theorem join (s mid t : State) (page rest : List Delta)
    (hp : check step applyDelta s page = some mid)
    (hr : check step applyDelta mid rest = some t) :
    check step applyDelta s (page ++ rest) = some t := by
  induction page generalizing s with
  | nil =>
    have eq : s = mid := Option.some.inj hp
    exact eq.symm ▸ hr
  | cons d ds ih =>
    rw [check] at hp
    cases hd : applyDelta s d with
    | none => simp [hd] at hp
    | some x =>
      simp only [hd] at hp
      split at hp
      · rename_i hs
        rw [List.cons_append, check, hd]
        simpa only [hs, ite_true] using ih x hp
      · contradiction

omit [DecidableEq State] in
theorem terminal_unique (s t u : State) (m n : Nat)
    (ht : run step m s = some t) (hu : run step n s = some u)
    (stopT : step t = none) (stopU : step u = none) :
    m = n ∧ t = u := by
  induction m generalizing s n with
  | zero =>
    have eq : s = t := Option.some.inj ht
    subst s
    cases n with
    | zero => exact ⟨rfl, Option.some.inj hu⟩
    | succ n => simp [run, stopT] at hu
  | succ m ih =>
    cases n with
    | zero =>
      have eq : s = u := Option.some.inj hu
      subst s
      simp [run, stopU] at ht
    | succ n =>
      cases hs : step s with
      | none => simp [run, hs] at ht
      | some x =>
        simp only [run, hs, Option.bind_some] at ht hu
        obtain ⟨rfl, rfl⟩ := ih x n ht hu
        exact ⟨rfl, rfl⟩

/-- Two complete, accepted records from the same state agree on length and result.
    Delta representations may be different. -/
theorem complete_agree (s t u : State) (left right : List Delta)
    (hl : check step applyDelta s left = some t)
    (hr : check step applyDelta s right = some u)
    (stopT : step t = none) (stopU : step u = none) :
    left.length = right.length ∧ t = u :=
  terminal_unique step s t u _ _
    (sound step applyDelta s t left hl) (sound step applyDelta s u right hr) stopT stopU

end BAIFAIProver.Trace
