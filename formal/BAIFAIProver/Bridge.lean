import BAIFAIProver.Pilot

/-! Canonical text of the 51 events for the pinned pilot. The fixture lives
    beside this module. Every row ends in LF, including the last. -/
namespace BAIFAIProver.Bridge
open BAIFAIProver.Pilot

def fixture : String := include_str "pilot-300.txt"

def value : Val → String
  | .num n => toString n
  | .bit b => if b then "true" else "false"
  | .bytes origin bs => "X" ++ toString bs.length ++ "@" ++ toString origin
  | .tag origin payload =>
    (if payload.isSome then "tag1@" else "tag0@") ++ toString origin
  | .unit => "()"

def args : List Val → String
  | [] => ""
  | x :: xs => " " ++ value x ++ args xs

def mnemonic : Nat → String
  | 0x02 => "const_bytes"
  | 0x03 => "copy"
  | 0x16 => "wadd"
  | 0x17 => "wsub"
  | 0x19 => "and_bits"
  | 0x1a => "or_bits"
  | 0x1e => "ushr"
  | 0x21 => "ne"
  | 0x43 => "bytes_concat"
  | 0x45 => "bytes_slice"
  | _ => "unsupported"

def jumpName : Val → String
  | .unit => "jmp"
  | .bit _ => "br"
  | .tag .. => "match"
  | _ => "unsupported"

def rankText : Option Nat → String
  | none => "None"
  | some n => "Some(" ++ toString n ++ ")"

def reg (dst : Nat) (v : Val) : String :=
  "%" ++ toString dst ++ "=" ++ value v

def rowText : Row → String
  | .enter base depth arg =>
    "ENTER " ++ toString base ++ " D" ++ toString depth ++ " " ++ toString arg
  | .region => "REGION body"
  | .store pc code inputs dst v =>
    "F " ++ toString pc ++ " " ++ mnemonic code ++ args inputs ++ " -> " ++ reg dst v
  | .jump pc tested block params =>
    "F " ++ toString pc ++ " " ++ jumpName tested ++ " " ++ value tested ++
      " -> B" ++ toString block ++ args params
  | .rank pc n back previous =>
    "RANK " ++ toString pc ++ " " ++ toString n ++ " back=" ++ value (.bit back) ++
      " previous=" ++ rankText previous
  | .call pc n => "F " ++ toString pc ++ " call " ++ toString n
  | .ret pc v => "F " ++ toString pc ++ " ret " ++ value v
  | .leave base depth v =>
    "LEAVE " ++ toString base ++ " D" ++ toString depth ++ " " ++ value v
  | .bind pc dst v => "BIND " ++ toString pc ++ " " ++ reg dst v
  | .halt v functionalSteps contracts =>
    "HALT returned " ++ value v ++ " F=" ++ toString functionalSteps ++
      " C=" ++ toString contracts

def numbered : Nat → List Row → String
  | _, [] => ""
  | i, r :: rs => toString i ++ " " ++ rowText r ++ "\n" ++ numbered (i+1) rs

def render := numbered 1

set_option maxRecDepth 16384
set_option maxHeartbeats 3000000

theorem printed : render expected = fixture := by decide +kernel

theorem exact_text : (replay 37).map render = some fixture := by
  rw [exact_rows, Option.map_some, printed]

theorem exact_utf8 :
    (replay 37).map (fun rows => (render rows).toUTF8) = some fixture.toUTF8 := by
  rw [exact_rows, Option.map_some, printed]

theorem byte_count : fixture.toUTF8.size = 1572 := by decide +kernel

#print axioms printed
#print axioms exact_text
#print axioms exact_utf8
#print axioms byte_count

end BAIFAIProver.Bridge
