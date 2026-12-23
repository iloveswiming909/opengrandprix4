# Devin lane A2 session, 2026-12-23 (1)

Worktree `ogp4-devin2`, branch `devin/lanea2-items45-47-49-01`, merged through the
23 December checkpoint before validation. No ledger-only accept was invented by the lane and no
file in the user's install was touched; the source files in the branch are the exact output of
ledger-side accepts/reused tries.

## Item 45: item-43 readability fallback substitutions

All 63 fallback files were triaged:

- 58 object-identical files were merged as one batch. The final dry run is idempotent:
  **1,167 judgement rows, 1,167 already merged, 0 superseded, 15 header-only rows skipped,
  1,707 output rows**.
- `0x0041ae6c`, `0x0041b0ed`, `0x004aeca0` and `0x005a7ab0` were already in their accepted or
  mechanical-substitution form; there were no judgement rows to merge for them.
- `0x004d2980` remains intentionally unmerged as a mechanical object-identity row: the adopted-type
  form produces the same stores in a different order. Its behavioural accept (`accept-004d2980`,
  emu 200/200, full coverage) is separate evidence and is not a reason to claim object identity.

Validation: `tests.test_phase6_merge_judgement` passes, including the real-TSV item-45
idempotence pin.

## Item 47: legacy no-reason deferral sweep

All 86 rows in `docs/sweeps/legacy-deferrals-2026-12-22.txt` were probed with the current oracle
(190 s sweep). Classes:

- 47 fault-only;
- 14 timeout-only;
- 11 valid partial coverage;
- 10 invalid/mixed;
- 4 external-only.

69 rows that still have no valid input shape now carry dated blocker and needs text in the live
ledger (`lanea2 legacy probe 2026-12-23`). The 17 rows with valid original execution evidence are
for the lead to requeue to the normal free ladder rather than receiving a spurious blocker:

`0x00445a59`, `0x00445c3c`, `0x004712c0`, `0x0047f2f0`, `0x00483830`, `0x004ad850`,
`0x00506ad0`, `0x005074a0`, `0x0051cfa7`, `0x00527d63`, `0x00530a9f`, `0x0053116e`,
`0x00541828`, `0x005418dd`, `0x0054bd3d`, `0x0054e59e` and `0x0054fe80`.

## Item 49: emulator and import models

The model blockers named by the 14 deferrals were implemented and validated: CRT time and rand
state, per-case current-directory roots, adapter vendor/device/GUID state, D3DX CPU-dispatch
initialisation and thunk state, Bink imports, ID3DXMesh attribute/buffer state, larger vertex-buffer
locks, per-case COM pins and the heavy-case budgets needed by fixed-size renderer sweeps.

Live-ledger result: 13 of the 14 rows are accepted (`0x0044ed00`, `0x0044f0a0`, `0x00458110`,
`0x00466ca0`, `0x00483660`, `0x0048cbf0`, `0x004a92c0`, `0x004abc00`, `0x004bb8b0`,
`0x005074e0`, `0x005ce020`, `0x005da240`, `0x005da4d0`).

The remaining row, `0x004b3f60`, is no longer an emulator-model blocker. Candidate
`build/scratch/004b3f60/v8.cpp` passes all gates after the checkpoint merge:
lint/build/shape/emu pass, emu **200/200 valid**, 52/56 blocks and 50/62 branch directions.
The decisive missing piece was the exact signed-zero x87 cross-product residue left in `edx` when
the strips are culled; the tail path remains zero because COM calls clobber `edx`. This is ready
for the lead's normal accept/reuse route; lane A2 did not use ledger authority for it.

## Validation after merging the checkpoint

- the oracle/model subset before stacking lane A1 (`tests.test_emu_soundness`,
  `tests.test_input_layouts`, `tests.test_stubs_module`, `tests.test_com_d3d_lock`,
  `tests.test_com_dsound_lock`, `tests.test_correlated_inputs`,
  `tests.test_phase6_merge_judgement`): **176/176 OK**;
- the post-stack suite with `tests.test_capture` added: **224/224 OK in 68.056 s**;
- `verify.run(0x004b3f60, build/scratch/004b3f60/cand.cpp)` after the checkpoint merge and again
  after the final lane-A1 stack merge: **overall pass**, emu 200/200 valid;
- `python -m compileall -q gp4re tools tests` and `git diff --check`: pass;
- item-45 merge dry run: idempotent as above.

## For the lead

1. Accept or requeue `0x004b3f60` with `build/scratch/004b3f60/v8.cpp`; the post-merge verifier
   output is `build/lanea-work/verify-004b3f60-postmerge.json` in this worktree.
2. Requeue the 17 item-47 rows listed above to the free ladder. The other 69 now have current
   blocker/needs text and should stay deferred until their named layouts/models exist.
3. Do not treat `0x004d2980`'s object-order difference as a failed behavioural accept; only the
   mechanical object-identity merge was skipped.

## Next

Stack/merge this with the lane-A1 infrastructure branch, run the combined test set once more, and
let the nightly measure the new COM/Bink/D3DX model cost before broadening any heavy-case budget.
