# Devin Session 2026-12-19 (Lane A1, waiver-kind pass)

Worktree `ogp4-devin`, branch `devin/coverage-waiver-kind-01`, initially from `origin/main` after PR #112.
This pass took checkpoint item 17 of `docs/SESSION-2026-12-19-desktop-p7.md`: the coverage-waiver `kind`
column. No ledger authority was used. After PR #113 landed, this note was renamed from `lanea-5` to `lanea-6`
because #113 already used the `lanea-5` filename, and `origin/main` was merged into the branch. PR #113 had
committed the lane-B note and the ledger-accepted `00457710` source; the older untracked local copies were moved
aside under `build/untracked-backup-before-merge-114/` for the merge and are not part of this PR. The zero-byte
`nul` remains untracked and outside this PR.

## Item 17: coverage waiver kinds

`specs/coverage_waivers.tsv` is now a seven-column table:

```text
function  block_start  faulting_address  kind  reason  date  by
```

`kind` is exactly `fault` or `dead`. All 74 existing rows were migrated: 38 fault rows and 36 dead rows. The
temporary `dead:` / `dead (throw):` reason prefixes were removed during migration because the kind column now
carries that fact; the proof text itself was kept. The four `_Xlen` throw rows are kind `dead`, matching the
owner's 2026-12-19 ruling that these are dead-code/no-normal-completion waivers rather than ordinary memory
faults.

The parser now schema-checks every row before filtering by function, so a malformed row cannot hide merely
because the current function does not use it. Checks include the exact column count, hex address fields, direction
suffixes, the `fault`/`dead` kind, and the dead-row proof rule. The dead-row lint rule is deliberately simple and
visible in the TSV header: a proof must be explanatory text of at least 24 characters and contain an instruction
address, not just a label or a bare address.

The lint gate calls the same validation before candidates or accepted sources are built, and regress does the
same for each checked function. Emu verdict waiver text now prints the kind explicitly (`fault`/`dead`) with its
evidence address instead of calling every row an original fault.

## Test repair

The pre-existing allocfail test helper constructed `ImportStubs` with `__new__` and had not been updated for the
wall-clock fields added to `stubs.py`, so even the unchanged allocfail tests failed on current `origin/main` with
`AttributeError: wall_live`. The helper now initialises `wall_live` and `input_blocks`; this is test-only setup.

## Validation

Using the main checkout's Python venv (`../opengrandprix4/.venv/Scripts/python.exe`):

- `python -m unittest tests.test_allocfail_waivers -v`: **9/9 OK**. Coverage includes valid fault/dead rows,
  bad kinds, missing dead proofs, direction rows, schema errors in rows for other functions, lint reporting, and
  validation of the committed migrated table.
- `python -m unittest tests.test_allocfail_waivers tests.test_dep_fingerprint tests.test_emu_soundness -v`:
  **62/62 OK**.
- `python -m unittest tests.test_pipeline -v`: **11/11 OK**.
- `python -m compileall -q gp4re tests`: pass.
- `git diff --check`: pass.

## For the lead

- No requeue or name action is needed for this item.
- The proof lint threshold (`24` chars plus an instruction-address reference) is an implementation heuristic,
  not an owner-mandated number. It is documented in the TSV header and can be relaxed if it obstructs a genuine
  concise proof.
- Because `gp4re/emu.py` and `gp4re/verify.py` changed, the existing gate fingerprint rule will make the next
  regress broad. The table migration itself is per-address in the fingerprint as before.

## Next

- Lane A1 checkpoint items not attempted here include the frame-depth/stack-derived-pointer oracle work in
  items 24-25 and the phase-6 timeout investigation in item 23.
