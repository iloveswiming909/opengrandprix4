# docs/t3

T3 byte matching was dropped (owner, 2026-12-08). `tools/t3/boundaries.py` and the object map stay in use for L1 and L3.

## L3: function-boundary evidence (laptop, 2026-12-09)

`tools/laptop_starts_scan.py` reads GP4.exe (pefile + capstone, read-only), the frozen laptop
ledger, the 196 split vtables, the accepted sources and `progress/ledger.txt`. It is deterministic
and costs no model tokens (about 110 s, peak RSS about 600 MB). Re-run:

    python tools/laptop_starts_scan.py

Outputs: `starts-scan.tsv` (11785 candidate starts, xref counts per source: call,
tail, vtable, src, table, dptr, imm, jtab), `disagreements.tsv`, `fallthrough-14.md`,
`starts-scan-summary.json`. These are recommendations only: the desktop makes the rulings.

| kind | R1 | R2 | R3 | R4 | R5 | R6 | total |
|---|---|---|---|---|---|---|---|
| missing | 12 | 45 | 231 | 17 | 39 | 80 | 424 |
| inside | 3 | 558 | 664 | 130 | 202 | 111 | 1668 |
| fallthrough | 1 | 177 | 26 | 33 | 106 | 27 | 370 |
| upstream-only | 0 | 5 | 196 | 0 | 0 | 0 | 201 |
| ledger-only | 164 | 499 | 946 | 52 | 302 | 119 | 2082 |

- **missing**: a scanned start in no ledger extent. **inside**: a scanned start strictly inside an
  extent (393), or a ledger start inside the previous function's contiguous extent (1,275 over
  506 functions; 149 of those starts have no xref).
- **fallthrough**: the last real instruction (alignment filler skipped) runs into the next start:
  70 false starts, 182 real second entries, 118 ending in a `call` (most likely a
  callee that never returns, so not a real fall-through).
- **upstream-only**: all 201 are `excluded` rows of upstream's snapshot (5 in R2, 196 in R3); the
  scan finds an xref for 39. HANDOFF items 3 and 5 wait on this list before `gp4re export`.
- **ledger-only**: ledger starts with no xref of any kind; 268 of them only as a jump-table case
  label. These are candidate false starts, though many will be reached by computed calls.
- 532 ledger functions have `end_addr` beyond `addr + size` (non-contiguous); the scan uses the
  contiguous extent.
