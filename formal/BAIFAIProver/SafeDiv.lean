import Std

/-! sdiv_or on evaluated signed 64-bit operands at BAIFAI 92054d7.
    Steps are whole blocks, numbered locally as in emit_safe_div_mod(false).
    Truncation uses Int.tdiv. The exceptional subtraction is literally 0 - a. -/
namespace BAIFAIProver.SafeDiv

abbrev lo : Int := -9223372036854775808
abbrev hi : Int := 9223372036854775807
abbrev Fits (x : Int) := lo ≤ x ∧ x ≤ hi

/-- Specification independent of the branch layout. -/
def spec (a b fallback : Int) :=
  if b = 0 ∨ (a = lo ∧ b = -1) then fallback else a.tdiv b

inductive State where
  | entry                 -- B0
  | positive              -- B1
  | nonpositive           -- B2
  | negative              -- B3
  | zeroOrMinusOne        -- B4
  | zeroFallback          -- B5
  | minusOne              -- B6
  | subtract              -- B7
  | minFallback           -- B8
  | join (arg : Int)      -- B9
  | done (value : Int)
  | divZero
  | overflow
  deriving DecidableEq, Repr

/-- Trap on a result outside the signed range instead of wrapping it. -/
def checked (z : Int) : State := if Fits z then .join z else .overflow

def checkedDiv (a b : Int) : State :=
  if b = 0 then .divZero else checked (a.tdiv b)

def checkedSub (a b : Int) : State := checked (a - b)

/-- Each step performs one block and binds its outgoing block parameters.
    The copied B9 argument is the value delivered to the continuation. -/
def step (a b fallback : Int) : State → Option State
  | .entry => some (if b > 0 then .positive else .nonpositive)
  | .positive => some (checkedDiv a b)
  | .nonpositive => some (if b < -1 then .negative else .zeroOrMinusOne)
  | .negative => some (checkedDiv a b)
  | .zeroOrMinusOne => some (if b = 0 then .zeroFallback else .minusOne)
  | .zeroFallback => some (.join fallback)
  | .minusOne => some (if a > lo then .subtract else .minFallback)
  | .subtract => some (checkedSub 0 a)
  | .minFallback => some (.join fallback)
  | .join v => some (.done v)
  | .done _ | .divZero | .overflow => none

/-- Execute exactly n blocks. An early terminal state causes failure. -/
def afterBlocks (a b fallback : Int) : Nat → State → Option State
  | 0, s => some s
  | n+1, s => (step a b fallback s).bind (afterBlocks a b fallback n)

def visits (b : Int) : Nat :=
  if b > 0 then 3 else if b < -1 then 4 else if b = 0 then 5 else 6

theorem div_fits (a b : Int) (ha : Fits a) (hb : b > 0 ∨ b < -1) :
    Fits (a.tdiv b) := by
  by_cases one : b = 1
  · simpa [one] using ha
  · have denom : 2 ≤ b.natAbs := by omega
    have small : (a.tdiv b).natAbs < 9223372036854775808 := by
      rw [Int.natAbs_tdiv]
      apply (Nat.div_lt_iff_lt_mul (by omega : 0 < b.natAbs)).mpr
      unfold Fits lo hi at ha
      omega
    unfold Fits lo hi
    omega

theorem div_ok (a b : Int) (ha : Fits a) (hb : b > 0 ∨ b < -1) :
    checkedDiv a b = .join (a.tdiv b) := by
  rw [checkedDiv, ite_eq_right (by omega), checked, ite_eq_left (div_fits a b ha hb)]

theorem minus_one (a : Int) (ha : Fits a) (h : a > lo) :
    checkedSub 0 a = .join (a.tdiv (-1)) ∧ Fits (a.tdiv (-1)) := by
  have hfit : Fits (-a) := by
    unfold Fits lo hi at *
    omega
  simp only [checkedSub, Int.zero_sub, checked, ite_eq_left hfit, Int.tdiv_neg, Int.tdiv_one]
  exact ⟨True.intro, hfit⟩

theorem exceptional (a : Int) :
    checkedDiv a 0 = .divZero ∧ checkedDiv lo (-1) = .overflow ∧
      checkedSub 0 lo = .overflow := by
  exact ⟨rfl, by decide, by decide⟩

theorem visits_bound (b : Int) : 3 ≤ visits b ∧ visits b ≤ 6 := by
  unfold visits
  split
  · decide
  · split
    · decide
    · split <;> decide

theorem exact_result (a b fallback : Int) (ha : Fits a) (hf : Fits fallback) :
    afterBlocks a b fallback (visits b) .entry = some (.done (spec a b fallback)) ∧
    Fits (spec a b fallback) := by
  by_cases pos : b > 0
  · have ok := div_ok a b ha (.inl pos)
    have safe := div_fits a b ha (.inl pos)
    rw [spec, ite_eq_right (by omega)]
    exact ⟨by simp [visits, afterBlocks, step, pos, ok], safe⟩
  by_cases neg : b < -1
  · have ok := div_ok a b ha (.inr neg)
    have safe := div_fits a b ha (.inr neg)
    rw [spec, ite_eq_right (by omega)]
    exact ⟨by simp [visits, afterBlocks, step, pos, neg, ok], safe⟩
  by_cases zero : b = 0
  · subst b
    rw [spec, ite_eq_left (.inl rfl)]
    exact ⟨by simp [visits, afterBlocks, step], hf⟩
  have m1 : b = -1 := by omega
  subst b
  by_cases regular : a > lo
  · obtain ⟨ok, safe⟩ := minus_one a ha regular
    rw [spec, ite_eq_right (by omega)]
    exact ⟨by simp [visits, afterBlocks, step, regular, ok], safe⟩
  · have amin : a = lo := by unfold Fits at ha; omega
    subst a
    rw [spec, ite_eq_left (.inr ⟨rfl, rfl⟩)]
    exact ⟨by simp [visits, afterBlocks, step], hf⟩

/-- All signed 64-bit input triples return a representable result with no trap.
    The proof of exact_result in fact allows arbitrary mathematical divisors. -/
theorem correct (a b fallback : Int) (ha : Fits a) (_hb : Fits b) (hf : Fits fallback) :
    3 ≤ visits b ∧ visits b ≤ 6 ∧
    afterBlocks a b fallback (visits b) .entry = some (.done (spec a b fallback)) ∧
    step a b fallback (.done (spec a b fallback)) = none ∧
    Fits (spec a b fallback) := by
  obtain ⟨time, safe⟩ := exact_result a b fallback ha hf
  exact ⟨(visits_bound b).1, (visits_bound b).2, time, rfl, safe⟩

theorem word_fits (x : Int64) : Fits x.toInt :=
  ⟨x.le_toInt, x.toInt_le⟩

/-- Quantification directly over all 2^192 signed input triples.
    Conversion back to a signed machine word leaves the exact result unchanged. -/
theorem correct_i64 (a b fallback : Int64) :
    let v := spec a.toInt b.toInt fallback.toInt
    let n := visits b.toInt
    3 ≤ n ∧ n ≤ 6 ∧
    afterBlocks a.toInt b.toInt fallback.toInt n .entry = some (.done v) ∧
    step a.toInt b.toInt fallback.toInt (.done v) = none ∧
    (Int64.ofInt v).toInt = v := by
  obtain ⟨h₁, h₂, h₃, h₄, h₅, h₆⟩ :=
    correct _ _ _ (word_fits a) (word_fits b) (word_fits fallback)
  exact ⟨h₁, h₂, h₃, h₄, Int64.toInt_ofInt_of_le h₅ (by unfold hi at h₆; omega)⟩

example : afterBlocks (-7) 3 99 3 .entry = some (.done (-2)) := by decide
example : afterBlocks 7 (-3) 99 4 .entry = some (.done (-2)) := by decide
example : afterBlocks lo (-2) 99 4 .entry = some (.done 4611686018427387904) := by decide
example : afterBlocks lo 1 99 3 .entry = some (.done lo) := by decide
example : afterBlocks 100 0 (-1) 5 .entry = some (.done (-1)) := by decide
example : afterBlocks lo (-1) (-2) 6 .entry = some (.done (-2)) := by decide
example : afterBlocks hi (-1) lo 6 .entry = some (.done (-hi)) := by decide
example : afterBlocks hi (-1) lo 5 .entry = some (.join (-hi)) := by decide

#print axioms div_fits
#print axioms div_ok
#print axioms minus_one
#print axioms exceptional
#print axioms visits_bound
#print axioms exact_result
#print axioms correct
#print axioms correct_i64

end BAIFAIProver.SafeDiv
