# Devin Session 2026-12-20 (Lane A, ReadFile failure mode)

Worktree `ogp4-devin`, branch `devin/readfile-fail-01` from `origin/main` after PR #119. This pass took
the A2/model half of checkpoint item 22 (`docs/SESSION-2026-12-19-desktop-p7.md`): a modelled `ReadFile`
failure path for `0x00535d14`'s refused `0x535fe1` coverage block and the four other ReadFile D2 rows. The
spec/layout half of item 22 remains lane C work. No ledger authority was used. (`SESSION-2026-12-20-lanea-2.md`
is the D15 note in PR #120; this separate branch uses `-3` so the two pending notes do not collide.)

## Item 22: seeded `ReadFile` failure mode

The fake file system previously returned failure for an invalid or closed handle, but a valid handle's read
always succeeded. `0x00535d14` has a real error path when `ReadFile` returns 0; the lead therefore refused a
dead-code waiver for `0x535fe1` and asked for a failing model.

`ImportStubs.read_file` now gives a nonzero-byte read on a valid handle a seeded one-in-eight I/O-device
failure (`ERROR_IO_DEVICE`, return 0). The failure writes a zero bytes-read dword when the caller supplied
that output pointer, leaves the destination buffer and file position untouched, and otherwise preserves the
existing deterministic fake-file semantics. Overlapped reads and counts above `MAX_IO` remain outside the
model, as before.

The failure draw uses a per-case stream independent of the other stub random streams. Adding it therefore
does not change heap contents, file contents, clocks or other model draws for runs whose ReadFile call
sequence is unchanged. Since the stream is reset from the same case seed in the original and reconstruction,
equal call sequences still see equal failure decisions; different call sequences remain import-log mismatches.

## Test repair

`tests/test_stubs_wallclock.py`'s invariance monkeypatch still had the pre-heap-input `CaseGen` signature and
failed on current `origin/main` with `unexpected keyword argument 'heap_base'`. It now forwards `**kw`. This
is test-only repair needed to run the wall-clock/stub regression set; no oracle behaviour changed.

## Validation

Using the main checkout's Python venv (`../opengrandprix4/.venv/Scripts/python.exe`):

- `python -m unittest tests.test_emu_soundness tests.test_dep_fingerprint tests.test_ckpt8_rules
  tests.test_stubs_module -v`: **92/92 OK**. New coverage proves that valid reads have both seeded success
  and failure outcomes, a failure returns 0 with zero bytes read and no buffer/position mutation, and the
  failure stream does not perturb other stub random streams.
- `python -m unittest tests.test_stubs_wallclock -v` against a copied backup ledger and read-only game path:
  **10/10 OK** (142 s; includes the original-run invariance cases).
- `python -m compileall -q gp4re tests`: pass.
- `git diff --check`: pass.
- Real oracle probe of the existing `src/gp4/c/0053/00535d14.cpp`, again with a copied backup ledger:
  lint pass, build pass, shape pass tier A; emulation compared **231 valid cases successfully with no
  output/memory mismatch** (13 invalid). Coverage is still inconclusive overall at 37/57 blocks and 44/76
  branch directions because unrelated input paths remain unvaried, but the previously refused ReadFile-error
  block **`0x535fe1` is now hit**. This is evidence for the model change, not a claim that lane C's broader
  strengthening work is complete.

## For the lead

- No dead-code waiver is requested for `0x535fe1`; the model now reaches it honestly.
- After merge, re-verify the five ReadFile D2 rows (`0x00532b6a`, `0x00532b91`, `0x00532bb8`,
  `0x005364c5`, `0x00535d14`) as a no-model batch or let the D14-scoped nightly pick them up. They remain
  accepted-runtime unless a real gate mismatch appears.
- `0x00535d14` still needs lane C strengthening for the other uncovered paths; the probe's remaining missing
  blocks are not evidence of a reconstruction break.

## Next

- The spec/layout half of item 22 (the 50 D2 functions' body-reaching specs) remains for lane C.
- The remaining heap/COM/layout parts of checkpoint items 24-25 remain open.
- D7 lifter evaluation and D5 standalone-build work remain the larger lane-A engineering items.
