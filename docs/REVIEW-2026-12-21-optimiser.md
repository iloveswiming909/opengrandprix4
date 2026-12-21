# Workflow review, 21 Dec 2026 (Claude, workflow optimiser)

Scope: the gp4-decomp import (PRs #152, #154), the Devin-first work split since 19 Dec, and what to change.
Read from `origin/main` at 40525e4 (#154) and the open #155. The PC was not reachable from this session, so
nothing here ran MSVC, the ledger or GP4.exe: tests use synthetic inputs, and numbers come from the
committed `progress/` snapshots and session notes.

## 1. Throughput

Accepted functions per `progress/report.json` snapshot:

| Snapshot | Accepted | Accepted-runtime | Deferred | Todo |
|---|---|---|---|---|
| 9 Dec 16:52 | 5,913 | 317 | 157 | 2,199 |
| 12 Dec 08:08 | 6,123 | 324 | 156 | 1,935 |
| 18 Dec 07:59 | 6,186 | 313 | 165 | 1,873 |
| 19 Dec 23:36 | 6,474 | 327 | 193 | 1,539 |
| 20 Dec 18:08 | 6,541 | 323 | 243 | 1,433 |

- 12 to 18 Dec (Claude waves, laptop on types and names): about 10 accepts a day.
- 18 to 20 Dec (Devin-first: lane B driver, lanes A1/A2/C by pull request): about 140 a day, even with
  Devin locked out from 14:20 on 20 Dec. The split is working; keep it.
- Deferred grows (165 -> 243) as the pool hardens. The remaining todo is large-function heavy
  (> 512 bytes: 399; 257-512: 324) and callee-blocked (section 3).

## 2. gp4-decomp import

Done well: names enter as provisional with the full credit as evidence; the clash rule keeps confirmed
names; only names, notes and headers are taken, never their assembly; packets show the note with its
confidence. Upstream (`deoka31/gp4-decomp`) has had no commit since 1ae0bec (release 0.4.1, 21 Nov), so
the import is current and step 1 does not need re-running for upstream changes.

Problem: **step 3 cannot run as written.** 4,781 files through `work try --accept`, each re-running
every gate and the whole-set link (pilot: 29 min each, mostly the replay of 2,314 real states), is weeks at
4 at once with lane B stopped. Until it runs, accepted sources keep `FUN_`/`DAT_` names, which is
definition-of-done item 2.

Change in this pull request: **`tools/equiv_accept.py`** (with `tools/objequiv.py`). A rename or a comment
cannot change behaviour if the compiled object is the same. For each candidate the tool compiles the
accepted source and the candidate through the shared object cache, and compares the COFF objects section by
section and relocation by relocation. The only differences it forgives are the TSV's identifier renames in
symbol names, and the `GP4_IMPL` name string when that string is exactly the old name (a debug string that
contains the name is not forgiven). The passing set is linked once, then committed through `work.commit`
(state and verdict unchanged, event `accept` with `equiv_of`). Everything else falls back to the ordinary
route. The nightly `regress --changed` then re-runs the gates on every renamed file, because its source
fingerprint changed, so the gates still run, at night, when lane B pauses anyway.

The laptop's L9 check (`tools/laptop_phase6_verify.py`) already showed this comparison holds across the 143
phase 6 files. The same tool takes `docs/types/phase6-substitutions.tsv`.

Expected cost: one compile per file (the accepted source's object is usually already in `build/obj` from the
nightly) plus one link per batch of 500: hours instead of weeks. This estimate is unmeasured; the first
batch's `build/equiv/<stamp>/results.jsonl` gives the real figure.

Other import points:
- Step 5 (car record field names, laptop L10) is still open.
- Their `docs/formats/` (circuit `.dat`, `f1gstate.sav`, `f1system.txt`, `.wad`, savegame) are unused. Lane
  C's FILE layouts (items 28, 39, the `f1system.txt` record for 0x0054c2a3) are exactly where they help:
  item 44.

## 3. Lane B claim order

Wave l (p8 section 11): `work claim --max-size 256 --callees-done --peek` found 0 of 120, so every small
function waits on at least one unaccepted callee, and the last Sonnet workers accepted 1 in 24. Lane B's
non-ready bands claimed in cluster order, so they spend workers on functions whose blocker is a callee
nobody is working on.

Change: `work claim --unblock-first` (and in `--peek`) ranks ready functions first, then by how many
unfinished functions reach the candidate through unfinished callers (`work.waiters`), then by fewer pending
callees. The driver's `big`, `mid` and `small` bands use it; the ready bands are unchanged. A leaf that five
callers wait on now goes before a function that waits on three others.

## 4. Lead overhead and visibility

- **The lead's Claude budget goes to prose.** The p8 note is over 40 KB; open items are numbered across the
  p6, p7 and p8 notes, and every Devin lane reads several notes to find its list. STATE's open list also lags
  merges: items 5 (#145), 29 (#150), 35 (#144) and 37 (#148) landed on 20 Dec but are still listed open.
  Change: `docs/ITEMS.tsv`, one row per open item (lane, status, addresses, one line, source, closed by).
  The lead edits a row at a checkpoint instead of re-listing items in the note, and lanes read only their
  rows. Items closed before 20 Dec are not copied; the notes keep their history.
- **Lane B is invisible outside the PC.** `build/laneb/report.md` is not committed, so accept rates per pass,
  free-ladder deferrals and the rate-limit history cannot be reviewed from GitHub. Suggestion for the lead:
  copy the report's measures section into `progress/laneb.md` at each checkpoint.
- **The driver depends on the owner at a terminal.** Two restarts on 20 Dec were refused to the lead's
  session (hidden launch; `devin` not on the Bash tool's PATH). A `tools/start_driver.cmd` the owner runs
  (or a logon task) would make this one click. Not done here: it is the PC's and lane A2's.
- **The Devin rate limit.** The free SWE models locked every lane out for about 20 hours on 20 Dec. #151 makes
  the driver wait for the reset, but the lanes still lose a day. Item 42: budget launches per rolling 24 h
  below the count that hit the limit.

## 5. Main was red

`tests.test_phase6_apply.RealTsvTests` failed on clean main: it expected 143 files and 1,310 rows, but L11
rewrote the TSV (54 files, 223 rows) and the p8 batch re-accepted 11 of those files. `tools/phase6_apply.py`
now recognises a file that already carries its rows (`already_applied`; for a `GP4_IMPL` row only the name is
phase 6's, since lane C may change the spec later) and skips it, and the test no longer pins counts.

## 6. For the owner (a decision, not a change)

MicroProse and Geoff Crammond have announced re-releases of the series on Steam in 2026, GP4 as "Geoff
Crammond Racing 4" (store page live, "coming soon"). Rights to this engine are being actively sold again, and
this fork is public with reconstructed source of that engine. The repo already keeps original bytes and
assets out, but the reconstructions themselves are derived from the game's code. Whether to keep the fork
public (and whether the standalone exe of definition-of-done item 3 is ever distributed) is the owner's call;
this is not legal advice.

## 7. Changes in this pull request

| File | Change |
|---|---|
| `tools/objequiv.py` | COFF parse and the rename-tolerant object comparison (in tools/ so the core gate hash does not move) |
| `tools/equiv_accept.py` | compare, link once per batch, commit (`--commit`: lead, `state/INGAME` required) |
| `gp4re/work.py` | `commit(link=False)` for that batch link; `equiv_of` in the accept event; `waiters()`, `--unblock-first` |
| `gp4re/cli.py` | `work claim --unblock-first` |
| `tools/laneb_driver.py` | non-ready bands use `--unblock-first` |
| `tools/hooks/guard.py` | `tools/equiv_accept.py` is a lead-only script for workers |
| `tools/phase6_apply.py` | already-applied files are skipped, not failed |
| `tests/test_equiv_accept.py`, `tests/test_claim_peek.py`, `tests/test_phase6_apply.py` | tests |
| `docs/ITEMS.tsv` | the open items table |
| `docs/tasks/GP4DECOMP-IMPORT.md` | step 3 by the equivalence route |

In `gp4re/` only `work.py` and `cli.py` change, both in `verify._NON_GATE`, so regress fingerprints do not move
and the nightly stays `--changed`. `verify.fingerprint` (the try-reuse key) hashes every `gp4re/*.py`, so a pass
tried before the merge is re-verified, not reused, at its `work accept`, as after any gp4re change. Merge at a
checkpoint under `state/INGAME` as usual.
