# Devin lane A1 session, 2026-12-23 (2)

Worktree `ogp4-devin`, branch `devin/lanea1-items40-46-51-01`, merged through the
23 December checkpoint before validation. No file in the user's install was touched.

## Item 40: capture heap streaming and bounded derived-state memory

The capture-replay heap path no longer materialises a second contiguous copy of every large
v2 heap record:

- framed zlib heap/base records decompress straight into page-sized objects;
- lazy base/overlay composition reads those pages without first joining the record;
- a derived capture keeps only its target-hit page overlay and rereads the parent capture only
  in the rare from-scratch application path;
- `Machine` now revisions every write by dirty page, and capture derivation rereads a dirty page
  at a target hit only when that page was written since the previous hit.

Validation:

- `tests.test_capture`: 48/48 OK before the checkpoint merge;
- post-merge `tests.test_capture tests.test_emu_soundness tests.test_input_layouts
  tests.test_stubs_module tests.test_com_d3d_lock`: 168/168 OK;
- `python -m compileall -q gp4re tools tests`: pass;
- `git diff --check`: pass;
- `0x00444517` memory profile (`build/lanea-work/item40-00444517-samples.jsonl`):
  4,007 s window, peak 0.590 GiB, final 0.402 GiB, no monotone growth. The run still had no
  verdict when the profile window was stopped, so the memory bound is validated but the parent-run
  cost remains honestly open in `docs/ITEMS.tsv`.

## Item 46 closeout

The cube-surface parent-container model and aligned-DXT retry evidence are in lanea1-1. This branch
also carries the small generic spec/emulator piece the retry needed: `com=<iface>{key=int|int}` now
resolves each alternative per case instead of requiring one fixed dimensions/format choice. The live
ledger now has `0x004623a0` as `accepted-runtime` (attempt 9), so the item is closed. The lane's
last pre-runtime try (`try-004623a0-aligneddxt`) had reached 178 matching cases rather than the old
case-127 DXT-noise mismatch.

## Item 51 closeout

The gate/stack work from lanea1-1 is now reflected in the live ledger:
`0x0046b080`, `0x004aaae0`, `0x004fcec0` and `0x005ccc50` are accepted. `0x004d2fb0` and
`0x005c2b80` are still deferred, but their deferrals predate the new callee-frame/input/import
diagnostics, so they are requeue candidates rather than evidence that the emulator feature is missing.
The row is marked `partly landed`.

## For the lead

1. Requeue `0x004d2fb0` and `0x005c2b80` for a normal free-ladder retry; the worker should use the
   new generated-input dump and import trace on any remaining emu failure.
2. Item 40 still needs a runtime-side answer if capture replay of `0x00444517` must finish inside
   the regression budget. The memory failure mode is bounded; the remaining cost is parent execution
   time, not heap materialisation growth.
3. The accepted reconstruction sources for the item-46/51 rows are included here exactly as the
   ledger-side accept output; the oracle/gate infrastructure and the accepted output are intentionally
   in separate commits.

## Next

Merge the lane-A infrastructure first, then the lane-A2 model/integration branch. Watch the first
nightly timing for the cost of write-revision tracking and the call-boundary stack fill; both are
correctness-first implementations and can be optimised if the nightly shows them hot.
