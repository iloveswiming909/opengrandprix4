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

