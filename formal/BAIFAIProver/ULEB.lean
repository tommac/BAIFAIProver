import Std

/-! The abstract byte stream is a list of naturals. Reject non-bytes on read.
    The encoder and decoder are independent definitions. -/
namespace BAIFAIProver.ULEB

abbrev Bytes := List Nat
abbrev Word := BitVec 64

def encode (n : Nat) : Bytes :=
  if n < 128 then [n] else (n % 128 + 128) :: encode (n / 128)
termination_by n
decreasing_by omega

/-- Read at most five digits. On the fifth byte only the low four bits may be set.
    The second component is the unconsumed input. -/
def read : Nat → Bytes → Option (Nat × Bytes)
  | 0, _ | _, [] => none
  | k+1, b :: bs =>
    if 256 ≤ b ∨ (k = 0 ∧ 16 ≤ b) then none
    else if b < 128 then some (b, bs)
    else (read k bs).map (fun (q, tail) => (b - 128 + 128 * q, tail))

def read32 := read 5

theorem encode_short {n : Nat} (h : n < 128) : encode n = [n] := by
  rw [encode, ite_eq_left h]

theorem encode_long {n : Nat} (h : 128 ≤ n) :
    encode n = (n % 128 + 128) :: encode (n / 128) := by
  rw [encode, ite_eq_right (Nat.not_lt_of_ge h)]

theorem byte_range (n : Nat) : ∀ b ∈ encode n, b < 256 := by
  induction n using Nat.strongRecOn with
  | ind n ih =>
    by_cases h : n < 128
    · rw [encode_short h]
      simp only [List.mem_singleton]
      intro b hb
      omega
    · rw [encode_long (by omega)]
      intro b hb
      rcases List.mem_cons.mp hb with rfl | hb
      · omega
      · exact ih (n / 128) (by omega) b hb

/-- Last slot has four payload bits, every preceding slot has seven. -/
theorem read_encode (k n : Nat) (tail : Bytes) (h : n < 16 * 128^k) :
    read (k+1) (encode n ++ tail) = some (n, tail) ∧
    (encode n).length ≤ k+1 := by
  induction k generalizing n with
  | zero =>
    have hn : n < 16 := by simpa using h
    rw [encode_short (by omega), List.singleton_append, read, ite_eq_right (by omega),
      ite_eq_left (by omega)]
    exact ⟨rfl, Nat.le_refl _⟩
  | succ k ih =>
    by_cases hs : n < 128
    · rw [encode_short hs, List.singleton_append, read, ite_eq_right (by omega), ite_eq_left hs]
      exact ⟨rfl, by simp⟩
    · rw [Nat.pow_succ, ← Nat.mul_assoc] at h
      obtain ⟨hr, hl⟩ := ih (n / 128) ((Nat.div_lt_iff_lt_mul (by decide : 0 < 128)).mpr h)
      rw [encode_long (by omega), List.cons_append, read, ite_eq_right (by omega),
        ite_eq_right (by omega), hr, Option.map_some, Nat.add_sub_cancel]
      refine ⟨?_, Nat.succ_le_succ hl⟩
      exact congrArg (fun v => some (v, tail)) (Nat.mod_add_div n 128)

theorem roundtrip32 (n : Nat) (h : n < 2^32) (tail : Bytes) :
    read32 (encode n ++ tail) = some (n, tail) ∧ (encode n).length ≤ 5 :=
  read_encode 4 n tail h

/-- Minimal among *all* representations the reader accepts, even when it
    accepts padding. The untouched suffix is included in the accounting. -/
theorem shortest (k : Nat) (xs tail : Bytes) (n : Nat) (h : read k xs = some (n, tail)) :
    (encode n).length + tail.length ≤ xs.length := by
  induction k generalizing xs n with
  | zero => simp [read] at h
  | succ k ih =>
    cases xs with
    | nil => simp [read] at h
    | cons b bs =>
      rw [read] at h
      split at h
      · contradiction
      · rename_i guard
        split at h
        · rename_i low
          obtain ⟨rfl, rfl⟩ := Option.some.inj h |> Prod.mk.inj
          simp [encode_short low, Nat.add_comm]
        · rename_i high
          cases hr : read k bs with
          | none => simp [hr] at h
          | some p =>
            obtain ⟨q, rest⟩ := p
            rw [hr, Option.map_some] at h
            obtain ⟨rfl, rfl⟩ := Option.some.inj h |> Prod.mk.inj
            have hi := ih bs q hr
            by_cases hs : b - 128 + 128*q < 128
            · rw [encode_short hs, List.length_singleton, List.length_cons]
              omega
            · have hq : (b - 128 + 128*q) / 128 = q := by omega
              rw [encode_long (by omega), hq, List.length_cons, List.length_cons]
              omega

end BAIFAIProver.ULEB
