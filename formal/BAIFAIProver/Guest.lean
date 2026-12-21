import BAIFAIProver.ULEB

/-! Manual transcription of bin.u8 and bin.uleb128 at BAIFAI 92054d7.
    Words use 64-bit bit patterns. The loop counter is a natural ranking
    function with zero denoting exhaustion. -/
namespace BAIFAIProver.ULEB

/-- Literal data in bin.u8, instruction %0, displayed sixteen bytes at a time. -/
def table : Bytes := [
  0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
  0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
  0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
  0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
  0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f,
  0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f,
  0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f,
  0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f,
  0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f,
  0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f,
  0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf,
  0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf,
  0xc0, 0xc1, 0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xcb, 0xcc, 0xcd, 0xce, 0xcf,
  0xd0, 0xd1, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xdb, 0xdc, 0xdd, 0xde, 0xdf,
  0xe0, 0xe1, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xeb, 0xec, 0xed, 0xee, 0xef,
  0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff]

set_option maxRecDepth 2048 in
theorem table_eq : table = List.range 256 := by rfl

def slice (bs : Bytes) (lo hi : Nat) : Option Bytes :=
  if lo ≤ hi ∧ hi ≤ bs.length then some ((bs.drop lo).take (hi-lo)) else none

def u8 (x : Word) : Bytes :=
  let i := x &&& 255
  let j := i + 1
  (slice table i.toNat j.toNat).getD []

theorem low_byte (x : Word) : (x &&& 255).toNat = x.toNat % 256 := by
  rw [BitVec.toNat_and]
  exact Nat.and_two_pow_sub_one_eq_mod _ 8

theorem u8_slice (x : Word) :
    slice table (x &&& 255).toNat ((x &&& 255) + 1).toNat = some [x.toNat % 256] := by
  rw [BitVec.toNat_add, low_byte, show (1 : Word).toNat = 1 from rfl, table_eq]
  have bound : x.toNat % 256 + 1 ≤ 256 := by omega
  rw [Nat.mod_eq_of_lt (by omega : x.toNat % 256 + 1 < 2^64)]
  unfold slice
  rw [List.length_range, ite_eq_left ⟨by omega, bound⟩, Nat.add_sub_cancel_left,
    List.take_one, List.head?_drop, List.getElem?_range (by omega)]
  rfl

theorem u8_correct (x : Word) : u8 x = [x.toNat % 256] := by
  unfold u8
  dsimp only
  rw [u8_slice]
  rfl

theorem low_seven (x : Word) : (x &&& 127).toNat = x.toNat % 128 := by
  rw [BitVec.toNat_and]
  exact Nat.and_two_pow_sub_one_eq_mod _ 7

theorem set_high_bit (x : Word) :
    ((x &&& 127) ||| 128).toNat = x.toNat % 128 + 128 := by
  rw [BitVec.toNat_or, low_seven]
  exact Nat.or_two_pow_eq_add_of_lt (n := 7) (by omega)

theorem shift_seven (x : Word) : (x >>> 7).toNat = x.toNat / 128 := by
  rw [BitVec.toNat_ushiftRight, Nat.shiftRight_eq_div_pow]

/-- Header parameters are remaining value, accumulated bytes and rank.
    One invocation visits block 1 then either block 2 or block 3. -/
def loop : Nat → Word → Bytes → Option Bytes
  | 0, _, _ => none
  | rank+1, x, acc =>
    let digit := x &&& 127
    let next := x >>> 7
    if next ≠ 0 then loop rank next (acc ++ u8 (digit ||| 128))
    else some (acc ++ u8 digit)

def guest (x : Word) := loop 6 (x &&& 4294967295) []

theorem loop_correct (rank : Nat) (x : Word) (acc : Bytes)
    (h : (encode x.toNat).length ≤ rank) :
    loop rank x acc = some (acc ++ encode x.toNat) := by
  induction rank generalizing x acc with
  | zero =>
    by_cases hs : x.toNat < 128
    · simp [encode_short hs] at h
    · simp [encode_long (Nat.le_of_not_lt hs)] at h
  | succ k ih =>
    have hz : x >>> 7 = 0 ↔ x.toNat < 128 := by
      rw [BitVec.toNat_eq, shift_seven, show (0 : Word).toNat = 0 from rfl]
      omega
    rw [loop]
    by_cases hs : x.toNat < 128
    · rw [ite_eq_right (fun ne => ne (hz.mpr hs)), encode_short hs,
        u8_correct, low_seven, Nat.mod_eq_of_lt hs, Nat.mod_eq_of_lt (by omega)]
    · rw [encode_long (by omega), List.length_cons] at h
      have smaller : (encode (x >>> 7).toNat).length ≤ k := by
        rw [shift_seven]
        omega
      rw [ite_eq_left (mt hz.mp hs), ih _ _ smaller, shift_seven, u8_correct, set_high_bit,
        Nat.mod_eq_of_lt (by omega : x.toNat % 128 + 128 < 256),
        encode_long (Nat.le_of_not_lt hs), List.append_assoc, List.singleton_append]

theorem mask32 (x : Word) : (x &&& 4294967295).toNat = x.toNat % 2^32 := by
  rw [BitVec.toNat_and]
  exact Nat.and_two_pow_sub_one_eq_mod _ 32

/-- The original six-count loop returns in at most five visits.
    Every visit emits exactly one byte, even when the input is zero. -/
theorem guest_correct (x : Word) :
    guest x = some (encode (x.toNat % 2^32)) ∧
    loop 5 (x &&& 4294967295) [] = guest x ∧
    (encode (x.toNat % 2^32)).length ≤ 5 := by
  have bound := (roundtrip32 _ (Nat.mod_lt x.toNat (by decide)) []).2
  have h : (encode (x &&& 4294967295).toNat).length ≤ 5 := by
    rw [mask32]
    exact bound
  unfold guest
  rw [loop_correct 6 _ _ (Nat.le.step h), loop_correct 5 _ _ h, mask32, List.nil_append]
  exact ⟨rfl, rfl, bound⟩

theorem guest_roundtrip (x : Word) (tail : Bytes) :
    (guest x).bind (fun bs => read32 (bs ++ tail)) = some (x.toNat % 2^32, tail) := by
  rw [(guest_correct x).1]
  exact (roundtrip32 _ (Nat.mod_lt x.toNat (by decide)) tail).1

theorem guest_minimal (x : Word) (out xs tail : Bytes) (hout : guest x = some out)
    (hxs : read32 xs = some (x.toNat % 2^32, tail)) :
    out.length + tail.length ≤ xs.length := by
  rw [(guest_correct x).1] at hout
  rw [← Option.some.inj hout]
  exact shortest 5 xs tail _ hxs

theorem example300 : guest 300 = some [0xac, 0x02] := by
  rw [(guest_correct 300).1]
  change some (encode 300) = _
  rw [encode_long (by decide), encode_short (by decide)]

end BAIFAIProver.ULEB
