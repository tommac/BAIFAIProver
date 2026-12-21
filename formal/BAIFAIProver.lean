import BAIFAIProver.Pipeline
import BAIFAIProver.Bridge
import BAIFAIProver.Pilot
import BAIFAIProver.SafeDiv
import BAIFAIProver.Visits
import BAIFAIProver.Rename

/-! Kernel-reported dependencies for the public claims. -/

open BAIFAIProver
#print axioms ULEB.table_eq
#print axioms ULEB.u8_slice
#print axioms ULEB.u8_correct
#print axioms ULEB.byte_range
#print axioms ULEB.roundtrip32
#print axioms ULEB.shortest
#print axioms ULEB.loop_correct
#print axioms ULEB.guest_correct
#print axioms ULEB.guest_roundtrip
#print axioms ULEB.guest_minimal
#print axioms ULEB.example300
#print axioms Trace.sound
#print axioms Trace.join
#print axioms Trace.complete_agree
#print axioms ULEB.checked_output
#print axioms ULEB.rows300_ok
#print axioms ULEB.rows300_bad
#print axioms SSA.dense
#print axioms SSA.injective
#print axioms SSA.onto
#print axioms SSA.transfer_same
#print axioms SSA.write_same
#print axioms SSA.step_same
#print axioms SSA.run_same
#print axioms SSA.dense_preserves

namespace BAIFAIProver.ULEB

-- Regression examples. The public statements above quantify over arbitrary inputs.
example : read32 [0xac, 2, 99] = some (300, [99]) := by decide
example : read32 [0x80] = none := by decide
example : read32 [0x80, 0] = some (0, []) := by decide
example : read32 [0xff, 0xff, 0xff, 0xff, 0x0f] = some (4294967295, []) := by decide
example : read32 [0x80, 0x80, 0x80, 0x80, 0x10] = none := by decide
example : read32 [0x80, 0x80, 0x80, 0x80, 0x80, 0] = none := by decide
example : read32 [256] = none := by decide

set_option maxRecDepth 4096 in
example : guest 0 = some [0] ∧ guest 127 = some [127] ∧
    guest 128 = some [128, 1] ∧ guest 4294967296 = some [0] ∧
    guest 18446744073709551615 = some [0xff, 0xff, 0xff, 0xff, 0x0f] := by
  decide +kernel

end BAIFAIProver.ULEB

namespace BAIFAIProver.SSA.Example

-- Two sparse destinations, a simultaneous swap, and a branch with a leading payload.
def defs := [91, 7]
def numbering := dense defs (by decide)
def first : Defined defs := ⟨91, by decide⟩
def second : Defined defs := ⟨7, by decide⟩
example : (numbering.tag first).val = 0 ∧ (numbering.tag second).val = 1 := by decide

def code : Code (Defined defs) Nat
  | 0 => some (.inst first List.head? [.param 0])
  | 1 => some (.jump ⟨2, [.param 1, .param 0]⟩)
  | 2 => some (.inst second List.head? [.param 1])
  | 3 => some (.select (.reg second) (fun v => some (v, [42]))
      [⟨4, []⟩, ⟨5, [.reg first, .param 0]⟩])
  | 4 => some (.trap "unexpected arm")
  | 5 => some (.ret (.param 2))
  | _ => none

def initial : State (Defined defs) Nat := .live 0 (fun _ => none) [1, 9]
theorem original : Trace.run (step code) 5 initial = some (.stop (.ok 9)) := by rfl
example : Trace.run (step (renamed numbering code)) 5 (state numbering initial) =
    some (.stop (.ok 9)) :=
  dense_preserves defs (by decide) code initial 5 _ original

end BAIFAIProver.SSA.Example
