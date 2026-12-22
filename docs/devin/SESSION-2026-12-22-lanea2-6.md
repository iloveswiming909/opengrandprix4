# Lane A2 session 2026-12-22-6: item-43 batch-1 fallback judgement rows

Worktree `ogp4-devin2`, branch `devin/lanea2-phase6-judgement-02` from current `origin/main`.
No ledger authority was used, no accepted source under `src/` was hand-edited, and no game/install
file was touched. This continues lanea2-5's phase-6 generator work in a small object-verified batch.

## What landed

`docs/types/phase6-substitutions.tsv` now includes **96 judgement rows** for the seven files the
lead's item-43 batch 1 rejected only at the readability lint:

- `0x0040489c`, `0x00409416`, `0x00409754`, `0x0040f175`, `0x0040f19d` use the adopted
  `CarDynamicData` type;
- `0x00405e19`, `0x0040cee7` use the adopted `TrackSector` type.

These are the rows the desktop note named as batch-1 fallbacks: per-file `Unknown_<addr>` structs
that redeclared shared-type fields. The substitution rows delete those local structs, include the
adopted headers and use the adopted fields, including the explicit same-width/sub-word forms whose
risk text is preserved in the TSV evidence.

One judgement row for `0x0040f19d` is a header-correction row and therefore remains unmerged by
design. It is already obsolete on this tree: `include/gp4/types/CarDynamicData.h` declares
`unk_09a` inside the `speed` storage union.

`tests/test_phase6_merge_judgement.py` now has an item-43 batch-1 integration test and an
idempotence pin, so the rows cannot silently drop out of future merge output.

## Validation

Using the main checkout's Python venv with `PYTHONPATH="tools;tests;."`:

- `python tools/laptop_phase6_judge_verify.py --only 0x0040489c,0x00409416,0x00409754,0x0040f175,0x0040f19d,0x00405e19,0x0040cee7`:
  **7/7 compile object-identical**, 0 comment-only, 0 differ/fail.
- Merge dry run before writing: **96 judgement source rows**, 0 superseded, 0 already merged,
  1 header-only row skipped, output rows 541.
- `python tools/phase6_apply.py --out build/phase6-item43-batch1-test --only <the seven addresses>`:
  **7 files, 96 rows, 7 candidates, 0 failed, 0 already applied**.
- The generated candidates are newline-normalized identical to the compile-verified patched files
  produced by `laptop_phase6_judge_verify.py` for all seven files.
- With the ledger's own implementation names applied in memory (the normal item-43 route runs
  `rename_from_ledger.py` before `phase6_apply.py`), `readability.check` over all seven generated
  candidates reports **no failures**.
- `python -m unittest tests.test_phase6_apply tests.test_phase6_merge_judgement -v`: **31/31 OK**.
- `python -m compileall -q gp4re tools tests`: pass.
- `git diff --check`: pass.

## For the lead

1. The seven files are ready for the normal no-model item-43 route: run `rename_from_ledger.py`
   first as before, then `phase6_apply.py`. Do not hand-edit `src/`; the candidates still must pass
   `work try` / the lead's batch verifier. Object identity here is compile evidence for the
   substitution mechanics, not a substitute for the behavioural gates.
2. This PR touches `docs/types/` and tests only. It does not touch a `gp4re/` gate module and does
   not itself move regress fingerprints.
3. No requeue is requested here beyond the lead's existing item-43 batch processing.

## Next

Continue merging `phase6-judgement.tsv` only in small object-identity-verified batches. The next
batch should be selected by checkpoint value (further item-43 fallbacks first, then small row-count
files), not by merging the whole judgement TSV at once.
