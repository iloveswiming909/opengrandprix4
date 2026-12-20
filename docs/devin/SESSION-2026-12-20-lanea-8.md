# Devin Session 2026-12-20 (Lane A, the 0x005ac700 emu wall)

Worktree `ogp4-devin` (the note ships on branch `devin/ac700-wall-01` from `origin/main`). The one
genuine 300 s emu-wall row of the p7 phase-6 table, left open by PR #117: 0x005ac700
(`VoiceSlotTable_Constructor`). No ledger authority was used.

## Diagnosis: the unbounded capacity is a genuinely non-terminating callee loop

0x005ac700 is nine instructions: forward the capacity argument to the accepted base constructor
0x005a7ab0 (`SlotTable_Constructor`), stamp the vtable, return self. The spec in both the accepted
source and the phase-6 candidate is `thiscall(ptr[0x20]:bytes, u32) -> u32` - an unbounded capacity.

The callee treats the capacity as a **ushort** (stored at +6) and initialises that many slots in a
loop whose counter `uVar3` is also a ushort. A drawn capacity whose low 16 bits are large means up to
65,535 iterations (millions of emulated instructions per case); a capacity of exactly 0xffff makes
the 16-bit counter wrap to 0 before ever reaching it, so the original loop never terminates at all.
That is the 300 s wall, and it is a spec-domain bug, not an oracle limitation: the callee's own
accepted spec already bounds the same argument `u32[0..40]`.

Probe evidence (original only, 6 cases):

- unbounded spec: 3 valid / 6, three timeouts inside the callee's init loop
  (`timeout@0x005a7af4/0x005a7aff/0x005a7b09` - the loop body of 0x005a7ab0);
- bounded spec: 6 valid / 6.

## The fix and the evidence

One-word spec edit in the candidate's GP4_IMPL: `u32` -> `u32[0..40]` (the callee's own accepted
domain; call sites pass small constants, 5 observed). Full gate run of the phase-6 candidate
`build/phase6/candidates/005ac700/v1.cpp` copied unmodified except this edit:

- lint PASS, build PASS, shape PASS tier A (J=1.0);
- **emu PASS 200/200 valid cases** in 10.0 s total, coverage 1/1 blocks (the function has no branches -
  the loop is entirely inside the callee, whose own coverage was earned under its own spec).

## For the lead

- Re-accept `0x005ac700` as a no-model batch with `u32[0..40]` in the spec (the sed in the worktree
  note branch, or edit the GP4_IMPL directly). This closes the last emu-wall row of the p7 phase-6
  table; the other six timeout rows were the compile-cache cost fixed in PR #117, and 0x0041b0ed is
  the separate candidate-side reconstruction timeout noted there.
- Class note for workers (worth a line in the specs module if you agree): a capacity/count argument
  that a callee truncates to a narrower counter needs a bound in the spec even when the full-width
  argument would be technically valid input - the truncation is what makes large values loop forever.

## Next

- Lane-A small items from the p6/p7 lists are closed or handed over; D7 (lifter evaluation) is the
  large remaining item.
