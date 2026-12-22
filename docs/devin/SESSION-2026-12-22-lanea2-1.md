# Lane A session 1 (A2): item 42 - rolling 24h Devin launch budget

Worktree `ogp4-devin2`, branch `devin/lanea2-launch-budget-01` from `origin/main`.

## Item 42

`docs/ITEMS.tsv` item 42 / REVIEW-2026-12-21: "driver rate-limit budget: count Devin worker
launches per rolling 24 h and stop at a set share of the count that hit the hidden limit on
20 Dec, so the lanes are never locked out for ~20 h again".

## Measurement (the count that hit the hidden limit)

From `build/laneb/driver.jsonl` in the main checkout (read-only):

- 20 Dec, dv152 (rc=0) and dv153 (rc=0) finished normally; dv154 was the first worker the
  hidden free-model limit cut off (started 13:18 UTC, error at ~13:29 UTC: "Reached free
  model rate limit ... reset in 30 minutes (at 14:01 UTC)"; dv155-dv160+ then failed the
  same way, the reset horizon stretching into the ~20 h lockout).
- When dv154 launched, **74 lane B worker launches sat in the preceding 24 h** (76 by the
  time its error printed; dv155/dv156 launched after or as the limit fired). 74 is the
  conservative measurement - every one of them contributed to the usage that tripped the
  limit.

The budget therefore defaults to 70% of 74 = **51 launches per rolling 24 h**
(`DEVIN_LAUNCHES_AT_LIMIT_24H = 74`, `DEVIN_LAUNCH_BUDGET_SHARE = 0.70`,
`DEVIN_LAUNCH_BUDGET_24H = 51` in `tools/laneb_driver.py`).

## What landed

`tools/laneb_driver.py`:

- every Devin worker launch (including the fence check) is appended to
  `build/laneb/launches.jsonl` **at launch time**, so in-flight workers count;
- `devin_launch_times()` reads `launches.jsonl` plus the historical `driver.jsonl` rows
  (pre-journal runs exist only there), deduplicated by (id, start); OpenCode rows and rows
  outside the window are filtered out;
- `Driver.devin_launch_budget_exceeded()` reports (over, count, resume time). With n
  launches in the window and budget b, the count drops below b when the (n - b)-th oldest
  launch ages out - that is the resume time;
- `ensure_control` does not even acquire the Devin pool while the budget is spent, so the
  fence check (a launch itself) cannot cross it; the standby note says when the oldest
  launch leaves the window;
- the run loop pauses new launches when the budget is hit and re-checks inside the launch
  burst loop (a launch mid-burst can itself be the one that crosses the budget);
- handover reuses the token-budget pattern: if another pool (or a standby driver for one)
  can take lane B now, the Devin pool is marked exhausted in the lease until the resume
  time, not for a fixed recheck period - accurate because launches only age out;
- `reserve_yields` no longer hands lane B from OpenCode's reserve models to a Devin pool
  that could not launch anyway;
- `--devin-launch-budget-24h` CLI override (0 disables; default 51).

Tests in `tests/test_laneb_driver.py`: the pure window/dedupe/pool-filter reader, the
budget arithmetic and resume time, acquisition blocking in `ensure_control`, a whole
paused-then-resumed run mirroring `test_run_pauses_when_token_budget_exceeded`, and the
default-constant pin.

## Validation

- `python -m unittest tests.test_laneb_driver`: 24/24 OK (6 nt-skipped).
- `python -m unittest tests.test_laneb_pool`: 44/44 OK.
- `python -m unittest discover tests`: see the pull request body.

## Known limitation

The rolling window sees only lane B's own launches. Interactive lane usage (lane A/C
sessions like this one) spends from the same hidden account budget and is invisible to the
counter; the 30% headroom below the observed count partly covers that. If the lanes ever
get locked out again, the share should drop (or the count include interactive sessions
from the Devin CLI's sessions.db, which records only tokens, not launches - a launch count
is not recoverable from it).

## For the lead

1. The driver change is backwards compatible: older `driver.jsonl` rows without a backend
   field count as Devin only when the id starts with `dv`, and the journal simply does not
   exist for old runs - the reader unions both sources.
2. If a driver is already running when this merges, it keeps its old behaviour until
   restarted; the budget only exists in the new process.
3. ITEMS.tsv row 42 is updated in this branch to `landed?` with this PR's number.

## Next

- Lane A2 items 31 (0x00446240 regs-adapter or tail-call lint hint) and 30 (adoption-time
  build check) remain open, in that order.
