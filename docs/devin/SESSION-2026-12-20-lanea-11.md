# Lane A session 11 (A1): item 26 - heavy-entry hidden-input budgets for fixed-work sweeps

Branch `devin/lanea1-heavy-sweep-01` (worktree `ogp4-devin`), from origin/main 540cfdf.

## What item 26 needed

0x0050b27e (`Renderer_BuildShadeMaps`, provisional) is the class example: a fixed 256x256 texel
sweep (the word counters step 0x100 through full 16-bit wraps - constants, not data) with a
packed-normal callee pair and one or two shade-curve calls per texel. dv084/dv105 deferred it as
wall-infeasible and the p8 list sent it to A1 for "a reduced-case or case-budget mode".

## Measurements (lane A, this session)

- One full original run with the worker's pinned spec **terminates**: about **16.6M instructions**
  (fast-mode completion in 16.4 s at about 1.0M insns/s). The pinned case is bounded; the earlier
  non-completion was cost, not an unbounded loop.
- Hooked gate rate on this machine (with the nightly regress running): about **226k insns/s**, so
  one full hooked run costs **about 74 s**. (Note the machine was under the nightly's 4 workers;
  idle should be faster.)
- Cost law of the current gate: each hidden-input-checked case pays 1 + 15 + 1 full runs (the
  hidden-input variations are 15 full runs: 8 registers, 6 flags, 1 stack-noise), and **every**
  coverage-novel case is variation-checked, not just the first `ni_cases`. For a sweep, both
  byte-complementary cases are coverage-novel, so even `cases=2, ni_cases=1` costs about 34 runs
  (about 40 minutes). The default 200 cases would cost hours.
- With `seed=9` in the spec, the deterministic draws of cases 0-1 are
  (0x009beb69,0x009beb6a) = (0,0) and (1,0xff) - fully complementary, so both directions of the
  data-dependent byte branches are covered **within the two cases** and the coverage search needs
  no extra sweep runs. The unpinned seed draws 69=0 for cases 0-4 (first 69=1 at case 5), which
  would have made coverage impossible inside the heavy case cap.

## The change

`specs/heavy.json` already was the reduced-case mode. What was missing for sweeps is the
hidden-input multiplier, so:

- A heavy entry may now set **`ni_cases: 0`**, which skips the hidden-input variation runs entirely,
  including the new-path checks. This is only for routines whose evidence shows no register, flag or
  stack input is read anywhere in the call tree (pushal/popal discipline, all memory operands
  absolute or computed in body, no caller-stack reads, callees with inputless or fully declared
  accepted specs): then every input is declared, varied data and the variations - each a full run of
  a fixed-work routine - cannot teach anything. The verdict warning says the checks were skipped.
  Default behaviour is unchanged (`ni_cases` absent still means 1, and non-heavy functions are
  untouched).
- heavy.json entry for 0x0050b27e: `cases=2, ni_cases=0` with the evidence above - gate cost is
  4 full runs (about 5 minutes) instead of about 34.
- The wall-inconclusive message now points fixed-work routines at heavy.json instead of only
  suggesting a layout.
- Regression tests: `test_heavy_entry_zero_ni_cases_skips_hidden_input_checks` (proves the skip,
  including the new-path rule, since the first valid case is always coverage-novel) and
  `test_heavy_entry_default_ni_cases_still_detects_hidden_inputs` (the default still catches an
  undeclared register input). All 60 test_emu_soundness tests pass.

## End-to-end validation

`build/item26_verify_full.py` ran the real candidate (worktree copy of
`build/scratch/0050b27e/cand.cpp`, with `seed=9` added and the ledger's provisional name applied)
through the full verify pipeline, with the timeout-units correction applied at runtime (scaling
the millisecond value passed to Unicorn's microsecond parameter - exactly what #135, since merged,
does in the tree). Result (build/item26-verify-full.json):

- lint PASS, build PASS, shape PASS; emu: **2/2 cases pass bit-exact, 0 invalid**; the verdict
  warning confirms the hidden-input checks were skipped.
- Call accounting: exactly 4 sweep runs - original 74.8 s (16,513,809 insns, matching the fast-mode
  estimate) and 61.2 s (14.4M, the shorter 6a=0xff case), reconstruction 208.8 s (50.8M) and
  142.4 s (38.3M) - total 490 s wall on the nightly-loaded machine, far inside the spec's 3600 s.
  No variation runs fired. (The reconstruction is about 3x the original's instruction count:
  compiled C++ against hand-written asm - it dominates the cost.)
- Verdict: inconclusive, coverage 28/53 blocks, 24/48 directions. The pivot is `0x50b432:fallthrough`
  never hit: the sign-extended normal-map byte sums never go negative on the static table data, so
  the whole negative path (most of the missing blocks) never executes. This is ordinary
  spec-strength iteration for the worker - the normal map 0x0096a3d8 is read input data that the
  spec never varies (see the unvaried-inputs warning: 1215 bytes). The mode itself behaves exactly
  as designed: before it, the function could not finish one case inside any wall; now it produces
  a precise coverage report within 8 minutes.

Seed analysis detail: the unpinned spec draws 69=0 for cases 0-4 (first 69=1 at case 5); `seed=9`
makes cases 0-1 fully complementary (69,6a) = (0,0)/(1,0xff). `build/item26_seedsearch.py` recomputes
draws for any seed.

## For the lead

1. ~~#135 must merge before any heavy try~~ - merged during this session (e9c60cb), so production
   tries already have correct timeout units. Note the unfixed behaviour fully explains the old
   "wall-infeasible" deferrals: every long run died at ~0.3 s as an invalid timeout and the gate
   burned its whole wall in retries.
2. The candidate spec needs `seed=9` (or the draws shift coverage out of the two-case budget).
   The seed-pinned draws are deterministic; if the gfields list changes, recompute them (script:
   `build/item26_seedsearch.py` in the lane worktree, trivially re-runnable).
3. heavy.json entries are lead-proven: the ni_cases 0 evidence for 0x0050b27e is written out in
   the entry; please re-check the scan claims (no pre-write register reads, no flag consumption,
   no caller-stack reads) before merging.
4. The normal map 0x0096a3d8 is read but never varied by the spec (constant image data in both
   runs). The comparison is still bit-exact on it, but the proof covers only the shipped table.
   If the lead wants it varied, that is a lane C strengthen item; it does not change the cost law.
5. Requeues after #135 merges as listed in session note lanea-10 (the 15 deferrals, the timeout
   rows, the seven phase-6 rows, 0x00524568 at wall=1200). 0x0050b27e can go back to lane B once
   this lands: the mode is proven, the worker only needs the seed in the spec.
