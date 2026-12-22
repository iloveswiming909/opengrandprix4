# Lane A1 session 2026-12-22-3: aggregated timeout hotspots in lane-B rows

Worktree `ogp4-devin`, branch `devin/lanea1-hotspot-report-01` from current `origin/main`.
No ledger authority was used and no game/install file was touched. This is the follow-up named by
lanea1-2: aggregate hotspot evidence across invalid cases and carry it into the lane-B driver's
machine-readable rows.

## What landed

`gp4re/emu.py`:

- timeout hotspot samples are now aggregated across every invalid original case at the same stop
  site, instead of keeping whichever case last wrote the site's display string;
- the emu gate also returns `invalid_hotspot_data`: structured `{samples, functions, eips}` rows
  with padded addresses, sample counts and percentages. The existing `invalid_hotspots` display
  string remains for probe and worker-facing output;
- the data is diagnostic only. It does not affect coverage, memory comparison, register comparison
  or verdicts.

`gp4re/work.py` keeps `invalid_sites`, `invalid_hotspots` and `invalid_hotspot_data` in the brief
attempt summary recorded by `work try` (a non-gate output path).

`tools/laneb_driver.py`:

- after a worker finishes, the driver reads the newest attempt row for each deferred address as
  that worker and adds the structured payload as `deferred[].timeout_hotspots` in `driver.jsonl`;
- no worker-protocol change is needed: the data comes from the oracle's recorded attempt, not from
  asking the model to copy a line correctly;
- `report.md` renders the busiest hotspot beside the deferred-after-ladder row while the JSONL row
  keeps the full machine-readable data.

## Tests

- `tests.test_emu_soundness.OracleSoundnessTests.test_timeout_reports_hotspot_function` now checks
  the structured payload and that function sample counts are aggregated over both invalid cases.
- `tests.test_try_brief` checks that the structured payload survives `_brief` for the driver.
- `tests.test_laneb_driver` checks the pure hotspot rendering, reading the worker's attempt row,
  enrichment of the finished worker summary/JSONL row, and report rendering.

Validation commands and results are in the pull request body.

## For the lead

1. **Fingerprint impact:** `gp4re/emu.py` is a shared core-gate module, so merging this PR moves the
   regress fingerprint broadly, exactly as lanea1-2 did. `gp4re/work.py` is non-gate and
   `tools/laneb_driver.py` does not affect verification. Time the merge with other core-gate work.
2. Hotspot percentages are sampled approximations aggregated over invalid cases. They identify the
   callee or loop to inspect first; they do not prove where all time was spent and never change a verdict.
3. No function was requeued. Once this is live, second-pass deferral rows should carry the hotspot
   payload automatically whenever the deferral followed a recorded try.

## Next

Lane A1 still has no numbered open `docs/ITEMS.tsv` row. The large unclaimed lane-A engineering item
remains D7's 20-function lifter evaluation unless the next checkpoint list gives a nearer gate/harness item.
