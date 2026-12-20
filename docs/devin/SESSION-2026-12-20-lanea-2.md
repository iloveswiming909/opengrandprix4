# Devin Session 2026-12-20 (Lane A, D15 claim peek)

Worktree `ogp4-devin`, branch `devin/claim-peek-01` from `origin/main` after PR #119. This pass took
lane-A item D15 from `docs/DEVIN-TASKS.md`: a read-only `work claim --peek` so the lane-B driver does not
spend a worker only to discover that a band is empty. No ledger authority was used.

## D15: `work claim --peek`

`gp4re work claim` now accepts `--peek`. It applies the same filters, claim ordering, callee filtering,
capture-first ordering and live-lease checks as a real claim, then prints one JSON object:

```json
{"agent": "laneb-driver", "empty": false, "would_claim": 3}
```

The count is capped by `--count`, because that is the number the corresponding real claim could hand out.
The peek takes no leases, writes no events and opens the ledger with `dbm.connect(readonly=True)`. The
candidate-ranking part of `work.claim` is shared rather than duplicated, so the probe cannot drift from the
real filters.

`tools/laneb_driver.py` runs the probe before launching a band worker. A confident zero rests that band for
30 minutes immediately. A nonzero answer launches as before; if the probe itself errors or times out, the
driver prints a warning and keeps the old behaviour (launch one worker, then rest the band if it claims
nothing), so a probe problem cannot silently stop lane B.

## Validation

Using the main checkout's Python venv (`../opengrandprix4/.venv/Scripts/python.exe`):

- `python -m unittest tests.test_claim_peek tests.test_laneb_driver tests.test_fence tests.test_db_readonly -v`:
  **23 run, 18 pass, 5 existing Windows shebang skips, no failures**. New coverage includes filter use,
  no-lease/no-event behaviour, live-lease exclusion, CLI JSON output, exact `--goal ''` argument splitting,
  skipping an empty band without a worker, and the probe-error fallback.
- `python -m compileall -q gp4re tools tests`: pass.
- `git diff --check`: pass.
- End-to-end read-only probe against a copy of backup ledger
  `state/backups/gp4re.20261211-194224.rulings.sqlite`:
  `{"agent": "lead", "empty": false, "would_claim": 3}`; the copied SQLite file hash was unchanged.

## For the lead

- No requeue, naming or ledger action is needed.
- When this reaches the main checkout, restart or reload the lane-B driver before relying on the probe; an
  already-running driver process keeps its old code.
- The first probe benefit is operational rather than a ledger metric: empty bands should now appear in the
  driver console as `peek <band>: empty; resting 30 min` without a `dvNNN` worker-hour.

## Next

- Item 22's ReadFile failing-call mode remains open for A2.
- The remaining layout/heap/COM parts of checkpoint items 24-25 remain open.
- D7 lifter evaluation and D5 standalone-build work remain the larger lane-A engineering items.
