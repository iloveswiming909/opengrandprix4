# docs/t3

T3 byte matching was dropped (owner, 2026-12-08). `tools/t3/boundaries.py` and the object map stay in use for L1 and L3.

## L3: function-boundary evidence (laptop, 2026-12-09; reworked in session 6, 2026-12-09)

`tools/laptop_starts_scan.py` reads GP4.exe (pefile + capstone, read-only), the frozen laptop
ledger, the 196 split vtables, the accepted sources and `progress/ledger.txt`. It is deterministic
and costs no model tokens (about 70 s, peak RSS about 80 MB). Re-run:

    python tools/laptop_starts_scan.py

Outputs: `starts-scan.tsv` (11,785 candidate starts: xref counts per source, holders, region,
scope), `disagreements.tsv`, `fallthrough-14.md`, `noreturn-candidates.tsv`, `upstream-only.tsv`,
`starts-scan-summary.json`. Recommendations only: the desktop makes the rulings.

**Holders.** Every `table`, `dptr` and `imm` xref is classified by what holds it: `seh` (an entry
of one of the 23 VC6 `_except_handler3` scope tables, 55 sites), `cxx-eh` (C++ EH FuncInfo
unwind actions and catch handlers, 240 FuncInfos, 548 sites, plus the 151 pushed `__ehhandler`
stubs), `vtable` (a dword run the code stores into memory; 10 sites), `callback` (a run or pointer
the code uses, or an immediate pushed, stored or moved into a register that is then called; 193
data sites, 584 immediates) or `unknown` (3,073 data sites, 101 immediates). `unknown:string` (292)
and `unknown:halfwords` (473) mark unheld dwords inside ASCII text or among 16-bit pairs: data that
only looks like a code address. A start reached only through `seh`/`cxx-eh` is a **handler block**
(absorb into the named parent); `vtable`/`callback` make it a **real entry**; `unknown` leaves it
**undecided** (not a false start).

**Scope.** `library` = R4, R6 and any non-game ledger kind (compiler, crt, d3dx, libpng, zlib,
lib?); everything else `game`. The desktop's rulings are about game code; library rows stay listed.

| kind | R1 | R2 | R3 | R4 | R5 | R6 | **game** | library |
|---|---|---|---|---|---|---|---|---|
| missing-function | 0 | 0 | 0 | 0 | 1 | 1 | **1** | 1 |
| orphan-block | 12 | 41 | 227 | 15 | 24 | 78 | **304** | 93 |
| missing-undecided | 0 | 4 | 4 | 2 | 14 | 1 | **22** | 3 |
| inside | 3 | 558 | 664 | 130 | 202 | 111 | **1,407** | 261 |
| fallthrough | 1 | 177 | 26 | 33 | 106 | 27 | **308** | 62 |
| upstream-only | 0 | 5 | 196 | 0 | 0 | 0 | **201** | 0 |
| ledger-only | 164 | 499 | 946 | 52 | 302 | 119 | **1,835** | 247 |

- **missing** (424 before) is now split. **missing-function** (call, vtable, callback, src or C++
  EH funclet evidence): 1 in game code (0x005d0000, a pushed immediate and a data pointer) and 1 in
  the CRT. **orphan-block** (only tail-jump, jump-table or SEH evidence, outside every extent):
  304 in game code, owned by 180 functions (0x004f3780 owns 14); the `detail` column names the
  function whose extent to grow. **missing-undecided**: 22 in game code, only unknown holders.
  None of the old 424 had call evidence: 207 were tail-only and 178 jump-table-only.
- **inside**, game: 628 real entries, 582 undecided, 197 with no xref (ledger starts inside the
  previous extent). Library adds 6 handler blocks.
- **fallthrough**, game: 165 real second entries, 36 undecided, 1 false start, 106 ending in a
  `call`. Library: 38 / 11 / 0 / 12, plus 1 handler block.
- **noreturn** (`noreturn-candidates.tsv`): the 118 "ends in call" rows: 113 end in a direct call
  (12 distinct callees), 5 in an indirect call (no callee to prove).
  Proved bottom-up (every path ends in a proved callee, an ExitProcess-style import, `int3`/`hlt`
  or `jmp $`): **0x0044a973** (a lone `int3`) and **0x0044f099** (`push ecx; push eax; call
  0x0044a973`), which together cover 98 of the 113 rows (97 through 0x0044f099, for example
  0x0044b3fa and 0x004513a9). The other 10 reach a `ret` or an indirect jump, so no proof (4 game,
  6 CRT). Nothing is marked noreturn here; the desktop rules.
- **upstream-only** (`upstream-only.tsv`, HANDOFF items 3 and 5): all 201 are game code (196 in
  R3, 5 in R2), all upstream `excluded`. Today 119 are **data in `.text`** (jump-table entries;
  115 inside an existing extent), 80 decode as **code** (52 inside an extent, 28 not) and 2 are
  padding. 169 of 201 are already covered by a game function's extent. Only 1 of the 80 code
  addresses has real-entry evidence and 6 are undecided; 73 have no xref at all.
- **ledger-only**: ledger starts with no xref of any kind; 268 of them only as a jump-table case
  label. Candidate false starts, though many will be reached by computed calls.
- 532 ledger functions have `end_addr` beyond `addr + size` (non-contiguous); the scan uses the
  contiguous extent.
