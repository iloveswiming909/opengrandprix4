# Lane A1 session 2026-12-22-1: checkpoint closeout for items 36 and 40

Worktree `ogp4-devin`, branch `devin/lanea1-closeout-01` from current `origin/main`. No ledger authority was
used and no game/install file was touched.

## Closeout

The two p8 lane A1 implementation items are already merged:

- item 36, the MSVC vector-state input schema, merged as PR #159 (`devin/lanea1-vector-state-01`);
- item 40, the capture-replay heap bound, merged as PR #166 (`devin/lanea1-capture-cost-01`).

`docs/ITEMS.tsv` still listed both as open, so this PR only corrects those two rows to `landed?` with the
lead-facing follow-up recorded in `closed_by`. No gate, runtime or spec code changes here.

## Evidence already recorded

- Item 36 (`docs/devin/SESSION-2026-12-21-lanea-1.md`): 57/57 targeted input/spec tests, 43/43 capture tests,
  and a scratch 0x004c9060 differential try passed 200/200 cases with the formerly missing empty-vector blocks
  covered.
- Item 40 (`docs/devin/SESSION-2026-12-21-lanea1-2.md`): 44/44 capture tests and 106/106 capture/emu soundness
  tests passed; lazy heap regions now share zero/base pages and derived captures patch page overlays without
  copying whole regions.

## For the lead

1. Item 36 is ready for lane C's 0x004c9060 spec replacement; the lead-owned waiver rows remain the lead's.
2. Item 40 still needs the named phase-6 rows rerun alone at a checkpoint: 0x0041ae6c, 0x00444517,
   0x00443393, and the 0x0041b0ed reconstruction side. The item is marked `landed?` until those reruns are read.
3. No open p8 lane A1 item remains in `docs/ITEMS.tsv` after this closeout.

## Next

Lane A1 has no assigned open row; wait for the next checkpoint list rather than taking A2's model/tool rows.
