# docs/t3

T3 byte matching was dropped (owner, 2026-12-08). `tools/t3/boundaries.py` and the object map stay in use for L1 and L3.

## L3: function-boundary evidence (laptop, 2026-12-09; reworked in sessions 6 and 7, 2026-12-09)

`tools/laptop_starts_scan.py` reads GP4.exe (pefile + capstone, read-only), the frozen laptop
ledger, the 196 split vtables, the accepted sources and `progress/ledger.txt`. It is deterministic
and costs no model tokens (about 70 s, peak RSS about 80 MB). Re-run:

    python tools/laptop_starts_scan.py

Outputs: `starts-scan.tsv` (11,785 candidate starts: xref counts per source, holders, region,
scope), `disagreements.tsv`, `fallthrough-14.md`, `noreturn-candidates.tsv`, `upstream-only.tsv`,
`starts-scan-summary.json`, and **`proposed-actions.tsv`, the one file the desktop needs** (below).
Recommendations only: the desktop makes the rulings.

**Holders.** Every `table`, `dptr` and `imm` xref is classified by what holds it: `seh` (an entry
of one of the 23 VC6 `_except_handler3` scope tables, 55 sites), `cxx-eh` (C++ EH FuncInfo
unwind actions and catch handlers, 240 FuncInfos, 548 sites, plus the 151 pushed `__ehhandler`
stubs), `vtable` (a dword run the code stores into memory; 10 sites), `callback` (a run or pointer
the code uses, or an immediate pushed, stored or moved into a register that is then called; 193
data sites, 584 immediates) or `unknown` (3,073 data sites, 101 immediates). `unknown:string` (298)
and `unknown:halfwords` (409) are unheld dwords inside a structure the scan identified (session 7,
stricter than session 6's hint, which marked 292 and 473): the tail of a NUL-terminated string of
at least 4 characters that starts after a NUL or on a 4-byte boundary after a dword holding one, or
one element of an array of 16-bit pairs below 0x100 with a consistent stride (4 to 24 bytes, at
least 4 elements, 3 non-zero). The structure is written as evidence. A start reached through
`seh`/`cxx-eh` is an **eh block** (a piece of the named parent); `vtable`/`callback` make it a
**real entry**; only `unknown:string`/`unknown:halfwords` and no other reference of any kind make
it a **data lookalike** (a false start); any other `unknown` leaves it **undecided**.

**Scope.** `library` = R4, R6 and any non-game ledger kind (compiler, crt, d3dx, libpng, zlib,
lib?); everything else `game`. The desktop's rulings are about game code; library rows stay listed.

| kind | R1 | R2 | R3 | R4 | R5 | R6 | **game** | library |
|---|---|---|---|---|---|---|---|---|
| missing-function | 0 | 0 | 0 | 0 | 1 | 1 | **1** | 1 |
| orphan-block | 12 | 41 | 227 | 15 | 24 | 78 | **304** | 93 |
| data-lookalike | 0 | 0 | 1 | 2 | 9 | 0 | **10** | 2 |
| missing-undecided | 0 | 4 | 3 | 0 | 5 | 1 | **12** | 1 |
| inside | 3 | 558 | 664 | 130 | 202 | 111 | **1,407** | 261 |
| fallthrough | 1 | 177 | 26 | 33 | 106 | 27 | **308** | 62 |
| upstream-only | 0 | 5 | 196 | 0 | 0 | 0 | **201** | 0 |
| ledger-only | 164 | 499 | 946 | 52 | 302 | 119 | **1,835** | 247 |

- **missing** (424 before) is now split. **missing-function** (call, vtable, callback, src or C++
  EH funclet evidence): 1 in game code (0x005d0000, a pushed immediate and a data pointer) and 1 in
  the CRT. **orphan-block** (only tail-jump, jump-table or SEH evidence, outside every extent):
  304 in game code, owned by 180 functions (0x004f3780 owns 14); the `detail` column names the
  function whose extent to grow. **missing-undecided**: 12 in game code (22 in session 6; 10 are now `data-lookalike`).
  None of the old 424 had call evidence: 207 were tail-only and 178 jump-table-only.
- **inside** (rows; an address nested in several extents counts once per container), game: 628
  real entries, 389 undecided, 193 data lookalikes, 197 with no xref (ledger starts inside the
  previous extent). Library: 135 / 42 / 66 / 12, plus 6 eh blocks.
- **fallthrough**, game: 168 real second entries, 2 extents to grow, 19 undecided, 17 false starts
  (data lookalike), 1 false start, 97 ending in a proved noreturn call, 4 in an indirect call.
  Library: 48 real second entries, 5 undecided, 6 data lookalikes, 1 noreturn, 1 indirect, 1 eh block.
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

### Owner answers of 2026-12-09 (2), applied in session 7

1. **Data lookalikes.** A start whose only references are `unknown:string` or `unknown:halfwords`
   dwords, inside an identified structure, with no other reference of any kind, is a **false start
   (data lookalike)**; the structure is in the evidence. Any other `unknown` stays undecided.
   Game code: missing-undecided 22 -> 12 (10 are now `data-lookalike`, not starts at all);
   fall-through undecided 36 -> 19 (17 data lookalikes); inside rows undecided 582 -> 389 (193
   rows, 88 distinct ledger starts, are data lookalikes).
2. **EH blocks belong to the parent.** C++ catch handlers, unwind actions and SEH filter/handler
   blocks are pieces of the parent's (non-contiguous) extent, never functions. No scanned start
   outside the ledger turned out to be one (the 304 game orphan blocks and the missing-function row
   are unchanged). The EH blocks are **ledger starts**: 529, all already `excluded` (429 kind
   `compiler`, 20 `crt`, 80 `game`), 520 with a game parent, 9 with a library parent; they sit in
   `.text$x` at the end of the image (R6) and take their parent's scope. The 240 `__ehhandler`
   stubs (`mov eax, FuncInfo; jmp __CxxFrameHandler`, magic 0x19930520) are compiler code: all are
   ledger starts, all already `excluded`, but none is kind `compiler` (137 `game`, 103 `crt`); the
   recommendation is to re-kind them `compiler: eh stub`. 152 are pushed by a known parent (scope
   from the parent, game); 88 have no prologue found (scope from the region, library).
3. **Ends in call with a callee that can return.** The callers of the 10 unproved callees run on
   into the next start: 15 rows, now **real second entry** (13: the next start has references) or
   **extent to grow** (2: it has none). Game: 3 + 2; library: 10 + 0. The proved noreturn pair
   (0x0044a973, 0x0044f099) keeps its 98 `ends in call` rows (97 game, 1 library). The 5 rows that
   end in an **indirect** call (`call [reg+d]`, no callee to prove; 4 game, 1 library) are now
   labelled `ends in call (indirect)` and left alone (open question in the session note).
4. **Layout-only ties stay out of the evidence**: recorded in `docs/types/README.md`.

**The 14 cases** (`fallthrough-14.md`). Before (session 6): 8 real second entries, 4 undecided,
1 false start, 1 ends in call. After: **8 real second entries, 3 false starts (data lookalike), 1
undecided, 1 false start, 1 ends in call (indirect)**. 0x005c0059 (halfword pairs), 0x005c5345 and
0x005d7061 (both string tails: `...shadowmap]`) are data lookalikes. **0x005bffa4 stays
undecided**: its one reference, 0x00811e8c, holds `a4 ff 5b 00`, the signed 16-bit pair (-92, 91)
in an array of 24-byte records of signed 16-bit values ((90, -91) at 0x00811e74, (-32768, -32768)
at 0x00811ea4). It is packed data, but the identified-structure rule asks for pairs below 0x100 and
0xffa4 is not one, so the rule as written does not cover it. If signed pairs (-256..255) were
allowed, it would become a data lookalike. 0x005bd760 ends in an indirect virtual call (`call
[edx+0x30]` at 0x005bd7da), not one of the 10 unproved callees.

### `proposed-actions.tsv`: the action list for the desktop

One row per action, in the order to apply them: game rows first, then library; within a scope by
action (`exclude-compiler`, `mark-noreturn`, `add-start`, `absorb-start`, `merge-eh-block`,
`grow-extent`, `register-second-entry`), then confidence, then address. Columns: `action`, `addr`,
`target` (owner function, or the container/caller), `scope`, `confidence` (`proved` / `strong` /
`weak`), `evidence` (starts with the frozen ledger's `state/kind`), `command`. Plain tabs, no
quoting: a command pastes as is. **Nothing is applied on the laptop.**

| action | game | library | what the command does |
|---|---|---|---|
| exclude-compiler | 152 proved | 88 proved | `gp4re work exclude ADDR --kind compiler`: already excluded, so it only re-kinds the stub |
| mark-noreturn | 2 proved | 0 | no tool yet: the analyzer derives noreturn itself (`gp4re/analyze.py` pass 2) |
| add-start | 1 strong, 1 weak | 1 strong, 1 weak | `tools/add_starts.py` (then `tools/reextent.py --force` on the container, if any) |
| absorb-start | 259 strong | 49 strong | `gp4re work exclude ADDR --kind data` + `tools/reextent.py --apply OWNER` |
| merge-eh-block | 520 strong | 9 strong | no tool yet: a non-contiguous chunk; `reextent` follows control flow and never reaches a funclet |
| grow-extent | 298 strong, 9 weak | 84 strong, 9 weak | `tools/reextent.py --force --apply OWNER` (orphan blocks); exclude + reextent (2 fall-throughs) |
| register-second-entry | 364 strong, 29 weak | 95 strong, 22 weak | no tool yet: the modelling rule of REQUESTS 2026-12-07 |
| **total** | **1,635** | **358** | 1,993 rows (session 8; session 7: 1,600 / 353 / 1,953) |

- `absorb-start`: ledger starts that are false starts (no xref, or data lookalike) inside another
  extent or reached only by fall-through. 52 of the 227 game rows are already `accepted` or
  `accepted-runtime` and 3 `deferred`; `work exclude` leaves accepted rows alone, so their command
  is flagged for a ruling first. 152 are already `excluded` (the command then only re-kinds them
  `data` and re-extents the owner).
- `grow-extent` `strong` = one owner (the function whose tail jump or jump table reaches the block);
  `weak` = several owners.
- `register-second-entry` `strong` = the second entry also has a call, vtable slot or source call;
  `weak` = only a tail jump or a callback holder.
- Not in the list: undecided starts, `ends in call` rows (handled by `mark-noreturn`), indirect
  ends, data-lookalike addresses outside the ledger (nothing to do), `upstream-only` and
  `ledger-only` (their own files).

### Owner answers of 2026-12-09 (3), applied in session 8

1. **Internal labels.** The data-lookalike rule is unchanged (16-bit pairs below 0x100, no signed
   pairs). New rule: a start whose only code references come from inside the preceding function
   p's own extent is an **internal label** of p, and is absorbed into p whatever unheld data dwords
   (lookalike or not) point at it. Those references are jmp/jcc, a case of a jump table p owns, and
   p's own straight-line code running into it: nested inside p's extent, or p's last instruction is
   neither terminal nor a call. Any call, source call, vtable slot, immediate, or callback, vtable,
   SEH or C++ EH holder rules it out. `0x005bffa4` is now an internal label of `0x005bff30`. It has
   no jump at all; `0x005bff30`'s `mov eax, [esi+0x1bc]` at 0x005bff9e runs straight into it. This
   matches the desktop's ruling. The rule also settles:
   - fall-through undecided: game 19 -> 2, library 5 -> 0;
   - fall-through data lookalikes: game 17 -> 1, library 6 -> 0;
   - fall-through false start: game 1 -> 0;
   - inside undecided: game 389 -> 305, library 42 -> 38;
   - inside data lookalikes: game 193 -> 154, library 66 -> 56;
   - inside "real entry" (reached only by jumps from the preceding function): game 628 -> 526,
     library 135 -> 119;
   - in all: internal labels 243 inside + 35 fall-through in game code, 33 + 11 in library code.
   Jumps that stay inside the jumping function's extent are now recorded (`ijmp`, kept out of the
   `n_*` xref columns).
2. **Indirect-call ends return.** `call [reg+d]` / `call [mem]` counts as returning unless the slot is
   an import in `NORETURN_IMPORTS` (`call [reg+d]` vtable slots are not resolved statically). Of the
   5 rows, the 4 game rows return: 3 real second entries (0x004679e7 and 0x00495a66, both
   `call [esi-0x3d]`, an odd operand that suggests data decoded as code, and 0x005bd760) and 1
   extent to grow (0x005b0037). The library row 0x005de9ff ends in `call [0x5f01e0]` =
   `__imp_ExitProcess` and is noreturn. `0x005bd760` -> real second entry into `0x005bd7dd` (`call [edx+0x30]`), as the
   desktop re-included it.
3. **The 14 cases** now agree with the desktop's phase 1 exactly: 9 real second entries, 4 internal
   labels (`0x005bffa4`, `0x005c0059`, `0x005c5345`, `0x005d7061`, which the desktop absorbed), and
   1 `false start` row. That row is the one the desktop calls "not a fall-through"; the 14 list
   counts it separately.
4. **Upstream-only** fell from 201 to 8 because `progress/ledger.txt` was re-exported in phase 1, not
   because of a rule.

### `proposed-actions-open.tsv`: what the desktop has not ruled on

The desktop's phase 1 rulings stand. `docs/boundaries/rulings.tsv` (by `addr`, and by `related` for
fall-throughs) and `docs/boundaries/applied.tsv` settle 988 of the 1,993 actions: 399 grow-extent,
288 absorb-start, 284 register-second-entry, 11 merge-eh-block, 4 add-start, 1 mark-noreturn and
1 exclude-compiler. The other 1,005 rows were open in session 8; after session 9's moot rule (below), **988 rows** are in `proposed-actions-open.tsv`, with a `state_now`
column from `progress/ledger.txt` (that file omits todo rows: absent means `todo`, or `not a start`).

Rows are dropped as moot when the state changed in a way that means the desktop already acted (a
non-start became a start, a start was re-included, or was excluded where the action excludes it).
Session 8 dropped 0 that way: the frozen ledger and `progress/ledger.txt` disagree on only 77
addresses, and every one of them is already settled by phase 1.

**Moot absorbs (owner answer 2026-12-09 (4), session 9).** An `absorb-start` whose start is now
accepted or accepted-runtime is moot: its behaviour is already verified as two functions, and phase
1 leaves such cases alone. **17 dropped**, with the reason "behaviour already verified as two
functions". They are all 17 game rows of session 8's 20 that were accepted or accepted-runtime: 2
internal labels (0x0051195c, 0x005123a4) and 15 jump-table cases. Absorbs whose start is todo,
deferred or excluded stay proposed: 3 remain, all todo (0x004bee60, 0x004d7680, 0x00532ec8).

Order: register-second-entry, merge-eh-block, grow-extent, absorb-start, add-start, mark-noreturn,
exclude-compiler; game before library within each.

| action | game | library |
|---|---|---|
| register-second-entry | 150 strong, 15 weak | 59 strong, 2 weak |
| merge-eh-block | 518 strong | 0 |
| grow-extent | 1 strong | 0 |
| absorb-start | 3 strong (17 more dropped as moot) | 0 |
| add-start | 0 | 0 |
| mark-noreturn | 1 proved | 0 |
| exclude-compiler | 151 proved | 88 proved |
| **total** | **839** | **149** |

**Possible misdecoding (session 9, A2).** 0x004679e7 and 0x00495a66 end in `FF 5E C3` (a far
`call [esi-0x3d]`; `C3` is `ret`). The bytes are unreachable filler: nothing targets them, and both
next starts have their own entries. Their `register-second-entry` rows (settled by phase 1, so not
open) stay `weak`, with the evidence: `misdecode-candidates.md`.

