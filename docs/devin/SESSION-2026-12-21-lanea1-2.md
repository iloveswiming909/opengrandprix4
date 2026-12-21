# Lane A session 2 (A1): item 40 - capture replay heap memory

Worktree `ogp4-devin`, branch `devin/lanea1-capture-cost-01` (merged `origin/main` into the
branch first; the branch was 15 commits behind). No ledger authority was used and no game or
install file was touched.

## Item 40

`docs/SESSION-2026-12-20-desktop-p8.md` item 40: phase-6 rows `0x0041ae6c`, `0x00444517`,
`0x00443393` (and the `0x0041b0ed` reconstruction side) ran past 3600 s or out of memory in
capture replay (`capture.py materialize_heap / derive_captures`, one bytearray per captured
heap region per capture). The ask was to profile one try alone and bound or cache the heaps.

## Change

The branch already carried commit `09237e6` "Bound capture heap memory during replay"
(LazyHeapRegion: a v2 heap region is represented as page-composed lazy bytes, base pages are
shared, changed pages are overlays; heap base records dedupe all-zero pages to `_ZERO_PAGE`).
This session completes the item:

- `gp4re/capture.py`: when mapping the low-stack arena and unmapped heap pages for a replay,
  do not store a full zero `pristine` page image for those regions. `_pristine_page` returns a
  shared zero page when a mapped region has no pristine image recorded, so reset/baseline reads
  keep the same semantics without allocating 4 KiB per page.
- `gp4re/emu.py`: the same missing-pristine fallback (`_ZERO_PAGE`) for the baseline/reset
  pristine reads and for the `pristine_of` closures used by differential/capture comparison.
- `gp4re/capture.py` `_materializer`: when a derived capture patches pages inside a lazy v2
  heap region, keep the region lazy: copy only the overlay mapping and replace the touched
  pages (whole-page overlays are shared by reference; partial pages are patched against
  `raw._page(pg)`). Non-lazy heap bytes still use the bytearray patch path.
- `tests/test_capture.py`: adds
  `test_derived_materializer_patches_lazy_pages_without_copying_the_region`, proving a derived
  materializer patches a lazy heap region without copying the whole region and preserves the
  final bytes.

## Validation

Using the main checkout's venv with `PYTHONPATH="tests;."` in the worktree:

- `python -m compileall -q gp4re tests/test_capture.py`: pass.
- `python -m unittest tests.test_capture -v`: 44/44 OK.
- `python -m unittest tests.test_capture tests.test_emu_soundness -v`: 106/106 OK (one
  timing-sensitive timeout test flaked on the first combined run under load; it passes in
  isolation and on re-run).
- `git diff --check`: pass.

## Limits / not done

- I did not run the named phase-6 rows (`0x0041ae6c`, `0x00444517`, `0x00443393`, and the
  `0x0041b0ed` reconstruction side) end-to-end here: that needs the live ledger/runtime
  capture replay path. The change bounds the materialisation path named by item 40; the lead
  should rerun those rows alone after merge.

## For the lead

1. Re-run item 40's phase-6 rows alone after merge (`0x0041ae6c`, `0x00444517`,
   `0x00443393`; `0x0041b0ed` reconstruction side) and confirm the capture-replay MemoryError
   is gone / where the remaining cost is.
2. If replay still retains too much heap, the next step is to avoid retaining untouched lazy
   heap regions per derived capture (share parent regions when no page in the region is
   touched) or cap the derived-capture fanout.
