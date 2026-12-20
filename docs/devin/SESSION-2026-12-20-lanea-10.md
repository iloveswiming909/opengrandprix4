# Devin Session 2026-12-20 (Lane A1, item 32: Unicorn timeout units)

Worktree `ogp4-devin`, branch `devin/lanea1-timeout-units-01` from current `origin/main` after PR #134.
This is the p8 checkpoint's first lane-A item. No ledger authority was used.

## Item 32: Unicorn timeout units

`Machine.call(..., timeout_ms=...)` passed the millisecond value directly to `uc.emu_start(timeout=...)`.
Unicorn's timeout argument is microseconds, so a gate run with nominally hundreds of seconds available was
cut off after roughly the same number of microseconds (subject to host timer granularity). This made every
timeout/300 s wall verdict suspect.

`gp4re/emu.py` now converts milliseconds to microseconds at the `emu_start` boundary, with a one-millisecond
floor. The existing hanging-run regression test now both times the run and observes the exact timeout argument
passed to Unicorn: `timeout_ms=5` must reach Unicorn as `5000` and must not complete in under 5 ms. The exact
argument assertion keeps the test meaningful on Windows, where timer granularity can otherwise hide the
microsecond/millisecond distinction behind a 15-16 ms minimum wall time.

## Validation

Using the main checkout's Python venv with `PYTHONPATH="tests;."` after merging current `origin/main`
(PR #134) into the branch:

- `tests.test_emu_soundness tests.test_gate_soundness tests.test_pipeline tests.test_stubs_module`: **92/92 OK**;
- the strengthened hanging-run test failed before the fix (`timeout` was `[5]`, not `[5000]`) and passes after it;
- `python -m compileall -q gp4re tests` and `git diff --check`: pass.

## For the lead

- Merge this as soon as practical, as ordered in the p8 note. It touches `gp4re/emu.py`, so under the current
  fingerprint rules it is a core-gate change.
- After it lands, requeue/re-verify the timeout-affected rows listed in p8 item 32: the 15 deferrals, the
  accepted-runtime/accepted timeout rows, and the seven phase-6 rows whose batch timeout evidence may be
  contaminated by the unit bug. Then re-verify 0x00524568 with `wall=1200`.
- While checking the rest of the A1 list, items 10, 14 and 20 appear already implemented on current main by
  merged PRs #102, #109 and #112 respectively (`caller_stack_difference`, scalar forwarding for register-call
  trampolines, and wide regs argument frames). Item 9 also has the PR #109 evidence-scoped implementation for
  0x0046b080; whether #117's narrower stack-pair canonicalisation should replace that exemption is a lead
  ruling, not new lane-A code.

## Next

- Item 26 (case-budget mode for fixed-size sweep-heavy functions) and item 35 (correlated nested input
  primitives) are the remaining substantial A1 items after the already-merged small items are accounted for.
