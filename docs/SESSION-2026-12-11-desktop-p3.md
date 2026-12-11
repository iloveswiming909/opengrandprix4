# Session 2026-12-11/12, desktop: production 3

Branch `desktop/production-3` from main b7faa87 (PR #68). Owner away until tomorrow; nothing runs in
game (the run list moves to STATE.md "At the PC", unchanged). Waves of 8-10 workers, a checkpoint after
every wave. Times UTC. Started 19:35.

## 1. Checkpoint 4 (rules changed here only, then frozen)

Code fixes by three lead sub-agents, each with a brief and a test; prompt edits by the lead.

| Item | Result | Test |
|---|---|---|
| twin_retry verdict | `parse_verdict()`: the first failing gate plus its reason line (e.g. `emu: FAIL at case 0 ... mem 0x20000140: original 01 vs reconstruction 8e`); falls back to REFUSED/ERROR/BUILD FAILED, then VERDICT. The old code missed nothing on VERDICT itself: the reason sat on the gate line above it | `tests/test_twin_retry.py` on a rendered brief output; dry run ok |
| Callee-first claim order (d03) | `clusters._callee_first()` at the end of `order()`: a function goes after a todo/deferred callee that is a candidate of the same claim; one whose todo callee is not claimable (outside the filters, deferred, leased) goes to the end with its callers. Only priority rows are exempt (the lead also dropped the sub-agent's twin exemption: twin_retry tries twins first, leftovers wait like the rest) | `tests/test_callee_first.py` 3/3 |
| N before claiming (d05) | worker core: "Before each claim: stop if N are handled, else claim `--count min(COUNT, N - handled)`" | core 7,902 bytes |
| Direction waivers | `specs/coverage_waivers.tsv` block_start accepts `<va>:taken|fallthrough` (same path as `_dead_directions`; validated as a conditional branch of the function; printed; in the fingerprint) | 0x004d4b50 (`0x4d4b5f:taken`, fault 0x4d4b6b) and 0x004d2980 (2 blocks + 4 taken directions, fault 0x5ab790): both ACCEPTED |
| allocfail list form | `allocfail=@8,@16,@24`: in ~half the cases one listed index (uniform, from the case's stream) fails; old forms draw the same numbers (unit test) | 0x004d3af0 (indices @8,@16,@24 by single-index probes): ACCEPTED; 0x004cd220 (`@8`), 0x005b4200 (`allocfail=1`) still 200/200 |
| Boundary rulings | 0x004cade0 new start (aligned, own thiscall frame, only xref the tail jump at 0x509eda; 0x509ed0 44 -> 16 B); 0x00544e7b -> data of 0x00544d1d (loop increment); 0x004302e7 KEPT (0x0042ff39 is accepted and tail-calls it); all 13 extent merges made (no child accepted), and the reruns undid 9 starts left reachable only from inside one body (0x44e08d, 0x512735, 0x512721, 0x5440b1, 0x544233, 0x544514, 0x5445dd, 0x544d1d, 0x5d2d73). 16 rows in `docs/boundaries/rulings-manual.tsv` | `work show` full extents; requeued 0x509ed0, 0x5b4bd0, 0x5b4e30 (the rest were todo already); no accepted extent changed |
| regs.md (d01) | pass the incoming edx through a `__fastcall` edx parameter instead of a literal nullptr | - |
| `work.py` | direction waivers print without the word "block" | - |

0x004d2980's worker candidate had `allocfail=@8`: 17/34 cases fault in the original (inconclusive);
without it 200/200, the four directions after a null 0x5ab750 stay under the threshold.

0x0041df3f re-accepted alone with `wall=1800` (200/200, 6 min 39 s); 0x00424814 regress alone: pass (1 min 40 s).
Unit tests: 253, one failure (`test_readability.test_gp4_field_on_shared_type`), the same on main: pre-existing.
Frozen as wave f at 20:01 (gates 055ecfae6631, headers 0ffea2e42f79, prompts e97db2c5744c). Commit 0d78ee3.

## 2. Big lane re-run (wave f, 10 Opus, one claim each, 20:02-21:36)

The ten claims the usage limit stopped last session (none were pilot picks).

| Worker | Function | Result |
|---|---|---|
| f01 | 0x0045b260 | deferred: only flags differ, set by the epilogue `add esp,0x5c` (stack-pointer artefact), live through 0x00457b80's unknown callers |
| f02 | 0x00483380 | deferred: shape wants `_chkstk` 0x5dd520 (0x40020-byte frame); v1 passes emu 200/200, 34/34 |
| f03 | 0x0048ac10 | ACCEPTED (attempt 2) |
| f04 | 0x0048afa0 | ACCEPTED (attempt 2; audit: early-exit eax) |
| f05 | 0x0048ed40 | ACCEPTED (attempt 2) |
| f06 | 0x00494c30 | ACCEPTED (attempt 1); named Camera_BuildViewMatrix (provisional) |
| f07 | 0x004ad170 | accepted-runtime (GetModuleHandleA not modelled; emu skipped) |
| f08 | 0x0050d8a3 | ACCEPTED (attempt 1, 40/40 blocks) |
| f09 | 0x0050daee | ACCEPTED (attempt 1; audit: table offset 0 only) |
| f10 | 0x0051b814 | deferred, no attempt: ~10^8 instructions per case, probe over wall=3600 |

| Line | Workers | Accepts | Defers | Priced | Priced/accept |
|---|---|---|---|---|---|
| big >512 opus (non-pilot) | 10 | 7 (6 + 1 runtime) | 3 | 1,563.8K | **223.4K** (pilot 209.2K) |
| checkpoint 4 sub-agents (3) | 3 | 4 lead accepts (3 new, 1 re-accept) | - | 1,337.7K | - |
| lead (19:30-21:40) | - | - | - | 1,189.1K | - |

Two of the three deferrals are gate rules, not code (f01 flags, f02 `_chkstk`): with them the lane
would have been 9/10, ~174K per accept. The lane holds on non-pilot claims: 7% above the pilot.
`tools/token_report.py` counts only `gp4-worker` by default: the big lane needs `--agent-type gp4-worker-big`.

## Next checkpoint list (found mid-wave; rules frozen)

- (f02) shape gate: `_chkstk` 0x5dd520 (frames over 4 KB) is compiler-implied; MSVC emits `__chkstk`
  itself only when the frame needs it, our build does not match: treat 0x5dd520 as implied (shape),
  then accept build/scratch/00483380/v1.cpp (emu 200/200, 34/34).
- (f06) idiom: `GP4_GLOBAL` is an lvalue expression, not a declaration (`#define DAT_x GP4_GLOBAL(t, a)`).
- (f07) model GetModuleHandleA (NULL -> 0x400000) in gp4re/stubs.py: 0x004ad170 (CHWMouse ctor) accepted-runtime with
  emu skipped (0/17 blocks); re-verify for T1 after. CHWMouse type (+0 device, +4 arg, +8 created flag).
- Audit (f09): 0x0050daee table only tested at entry offset 0 (slot word always 0). Layout: ebx record shared by
  0x50d530/0x50d8a3/0x50daee (f08, f09).
- Audit (f04): 0x0048afa0 early-exit eax = raw fnstsw word (sticky PE assumed clear); callers' eax read looks false
  (0x4ab4fb masks with 0x4100, others overwrite): liveness review; hit path 0x48b161 / 0x48b12c:taken never reached.
- (f01) 0x0045b260: only flags differ, set by the closing `add esp,0x5c` (stack-pointer artefact), live through
  0x00457b80 (`call; pop; pop; ret 0xc`, unknown callers). Rule: flags whose last writer is the epilogue's
  `add esp,N` are not data; exclude them from the comparison (or settle 0x00457b80's callers). v3.cpp should pass.
