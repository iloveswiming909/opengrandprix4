# Session 2026-12-19, desktop, production 7

Branch `desktop/production-7` from `origin/main` (a8e86f6: PRs #90-#100; #98-#100 arrived after the plan was written). Lead on Opus.

## 1. Checkpoint 9 (merge)

- `state/INGAME` created before the switch (16:2x local); Devin's pool was running the 49-256 pilot
  (dv044-dv049). Waited until no `dv` claim was open (10 s idle), then switched.
- The main checkout's uncommitted `tools/hooks/guard.py` edit (Devin lane A's `lane_a_call`, left out of ckpt 8)
  is superseded: #93/#98 landed it on main. Backup of the old diff: `build/guard-local-edit-2026-12-19.patch`.
- Lane B accepts sitting untracked in the main checkout (dv041 0x00524568, dv043 0x004ae2c0, pilot dv044-dv049
  accepts) are committed with this checkpoint.
- Zero-byte `nul` in the main checkout deleted (lane B cleanup request).
- #97 changes `gp4re/liveness.py` and `gp4re/stubs.py`: every fingerprint moves, so the full regress is left to
  tonight's nightly again.

## 2. Regress triage (126 -> 179)

Baseline: the 12-17 nightly (`build/nightly/20261217/regress.jsonl`) has 121 `fail` rows (the "C6 set"; I could not
reproduce the 126 quoted in the plan from any nightly file: 12-17 121, 12-18 129, 12-19 172). Current: 179 `fail` verdicts in
`regress_fp` (12-19 nightly, `--changed`, plus lead tries after it). All 121 old fails still fail; none was fixed.
The 58 new ones:

| Class | n | Functions |
|---|---|---|
| D2 zero-coverage rule (160b0d8, ckpt 8 merge): `pass-pending-runtime` with 0 target blocks hit, all invalid cases external, is now `fail` | 45 | 0x0046b360, 0x00471a80, 0x00471ac0, 0x004d1310, 0x004d4790, 0x004d47b0, 0x00504bd0, 0x00504c00, 0x005111fc, 0x00512bee, 0x00513a58, 0x00513aa0, 0x00513bfb, 0x00513c05, 0x00513c79, 0x0052cbb3, 0x0052d6d0, 0x0052dd8e, 0x0053205f, 0x00532892, 0x005328eb, 0x005368c3, 0x0053d350, 0x005460b3, 0x005460bf, 0x00549d12, 0x0054e233, 0x0054faff, 0x0054fb87, 0x0054fbfb, 0x0054fca4, 0x0054ff2b, 0x0054ff55, 0x005a7a80, 0x005ac540, 0x005ac570, 0x005ac5b0, 0x005ac620, 0x005ac650, 0x005ac690, 0x005c2910, 0x005c7890, 0x005cbe30, 0x005d4400, 0x005d4460 |
| D2 modelled-import rule (same commit): external `ReadFile` cases (unmapped result pointer / huge counts) now count as the model's failure, so pending-runtime -> fail; 2-49 blocks hit | 5 | 0x00532b6a, 0x00532b91, 0x00532bb8, 0x005364c5, 0x00535d14 |
| Old timeout: 300 s wall on generated inputs (also 12-10, 12-12, 12-18; passes on other nights) | 1 | 0x005b4480 |
| Not accepted (todo/deferred): the verdict is a stale try fingerprint, not a regress of accepted code | 7 | 0x00442cf5, 0x004cabf0, 0x0053fdcc, 0x005466af, 0x005a7a10, 0x005b4c60, 0x005be2f0 |

**Rule (lead, ckpt 9): a regress `fail` is a real break, and is requeued, only when a gate reports a mismatch
(emu outputs or memory differ, or lint/build/shape fail) on a function that passed before. Inconclusive verdicts
(zero coverage, invalid cases at a modelled import, wall-clock timeouts) are not breaks: the ledger state stays and
the function goes on the weekly review list.** Real breaks found: 0. Nothing requeued, no ledger state changed.
The 50 D2 functions are accepted-runtime (one, 0x0053205f, accepted) whose pending verdict attested to nothing;
they need specs that reach the body (Devin item below), not new reconstructions.

## 3. Waivers

Owner ruling 2026-12-19: dead-code waivers are allowed (`dead` kind, lead-only after reading the disassembly,
proof with instruction addresses in the reason, same 1-in-20 audit as fault waivers). The gate has no kind column
yet, so the rows use the existing columns with the reason starting `dead:` and `faulting_address` holding the
instruction the proof rests on (header of `specs/coverage_waivers.tsv` updated). The kind column is on Devin's list.

| Function | Rows | Kind and proof (short; full text in the tsv) | Result |
|---|---|---|---|
| 0x005bcc50 | 6 directions `0x5bcc76/83/90/9d/aa/b7:taken` | dead: esi=edi (0x5bcc5f), edi tested non-null on every entry, ebx=0 throughout | v4.cpp ACCEPTED (lead `--rerun`) |
| 0x00471ce0 | 4 blocks + 7 directions (0x471d1b..0x471d2b); block 0x471d0f + `0x471d0d:fallthrough`; `0x471d5d:taken`, `0x471d61:taken` | dead: `[ebp+4]=0` at 0x471cfa; strlen > 0xfffffffd impossible; `[ebp+0xc]=0` at 0x471d00 with ebx!=0. The worker's list also named 0x471d57-0x471d6c: those are reachable (non-empty string) and were not waived | v1.cpp ACCEPTED |
| 0x00475b40 | blocks 0x475b56, 0x475b6f (+ fallthroughs): "dead (throw)"; blocks 0x475b8b, 0x475ba6, 0x475baa + 4 directions: dead | 0x475b56/0x475b6f are reachable with huge counts, but the original calls `_Xlen` 0x5ec1c0 there, which throws (no normal completion, recorded with faulting_address 0x5ec1c0, for the owner's audit); ebx==0 needs the add to wrap, which first goes through `_Xlen` | v2.cpp re-run: 39/200 cases invalid for the original (faults in callee 0x472030 and the copy); requeued priority 1 with a spec note |
| 0x0045eda0 | block 0x45ee21 + `0x45ee10:taken` | dead: esi==1 is the only value reaching 0x45ee10 | no candidate existed (j30 deferred without one); requeued priority 1 |
| 0x00535d14 | block 0x535fcf + `0x535d75:taken` | dead: callee 0x53644d ends `clc` -> ret | `0x535fe1` **refused**: it follows `ReadFile` (0x5a48f4) returning != 1, a real error path; needs a failing ReadFile model (Devin item 22). Still accepted-runtime (9 other blocks open: strengthen item 6 of p6) |
| 0x004c6550 | fault: blocks 0x4c6687, 0x4c67bb + `0x4c6674:taken`, `0x4c67a8:taken` | `xor eax,eax; mov ecx,[eax+0xc]` faults at 0x4c6689 / 0x4c67bd | the lane B cand indexed `Records1b4` with a 0x10-byte struct while the original strides 0x34 (`13*4*idx`): lead padded `Rec_004c6550` to 0x34, then ACCEPTED |
| 0x00467b50 | fault: 7 blocks + 7 taken directions (lane A note 2026-12-19, each checked in the disassembly) | `xor r,r; mov x,[r+0xc]` faults | v1.cpp ACCEPTED (713 B, Devin's deferral; blocks 44/44) |

## 4. Lane B "For the lead" (`docs/devin/SESSION-2026-12-18-laneb.md`)

- Fault waiver 0x004c6550 (rule of 2026-12-11): see section 3.
- Laptop sessions 29-31 adopted (`check_types` PASS on all 12 class headers, then `adopt_types.py`):
  Class_005f0cc4, _0cdc, _0db8, _0e18, _0e54, _0e6c, _0f20, _0f38 (session 29), CReflectedScene, Class_005f0b44
  (30), Class_005f04b8, Class_005f0504 (31). The two member headers (`Class_005f04b8_members.h`,
  `Class_005f0f38_members.h`) copied with the adopted banner and guard; all 12 compile together (MSVC 19.44).
  `layout_gen gen` aborts on `D3DVIEWPORT8` members (Class_005f04b8 +0x1c, CReflectedScene +0x18/+0x3c): it only
  knows adopted structs. Layouts generated with a lead wrapper that also feeds it `include/gp4/d3d8.h`'s structs;
  the viewport members come out with no fields (generic byte fill: no wrong offsets). 14 `type_*.json` written.
- 10 provisional names applied through `name_batch` (`docs/naming/laneb-2026-12-18.tsv`); two are on deferred
  functions (0x0044cc80, 0x004aaae0): provisional only.
- `nul` deleted.

## 5. Phase 6 batch

D4 route (ckpt 8 ruling): `tools/phase6_apply.py` wrote 143 candidates (1,310 rows); each went through
`work try <addr> build/phase6/candidates/<addr>/cand.cpp --accept` as lead, 4 at a time next to Devin's pool
(runner `build/phase6/run_batch.py`, results `build/phase6/results.jsonl`). Failures are left alone: the accepted
source stays, nothing requeued.

| Result | n | Functions |
|---|---|---|
| ACCEPTED (source now uses the adopted types/names) | 111 | see `results.jsonl` |
| Skipped: regress already fails (C6 set), cannot pass | 7 | 0x0040f943, 0x004362cd, 0x0044d290, 0x00453330, 0x005a7ab0, 0x005be0e0, 0x005cb460 |
| Lint readability: a per-file `Unknown_<addr>` struct (or `GP4_FIELD`) the TSV left in place redeclares an adopted type | 17 | 0x00448e40, 0x00448fd0, 0x005a7b40, 0x005a7e50, 0x005b3b80, 0x005b7d80, 0x005b9640, 0x005b96d0, 0x005bd350, 0x005bd540, 0x005cad60, 0x005cae50, 0x005cb080, 0x005cb150, 0x005cb440, 0x005cb940, 0x005cb970 |
| Lead cap of 900 s per try reached (heavy emulation, 0.5-1.2 GB per process) | 7 | 0x00416981, 0x00419070, 0x0041ae6c, 0x0041b0ed, 0x00443393, 0x00444517, 0x0049eeb0 |
| emu 300 s wall clock | 1 | 0x005ac700 |

The first run (one slow function holding the in-order output, no per-try cap) was stopped and restarted with the
skip list, a 900 s cap and results written as they complete; 5 functions it had already accepted were taken
from the ledger.

## Next checkpoint (for Devin lane A)

Items 1-16 of `docs/SESSION-2026-12-18-desktop-p6.md` stay open unless #97 closed them. Added at ckpt 9:

17. (done: #114 typed the waivers by kind; wave k rows merged into that format) Coverage waiver `kind` column (`fault` | `dead`) in `specs/coverage_waivers.tsv`, checked by the gate and the
    lint (dead rows need a proof reason; owner ruling 2026-12-19). Migrate the rows whose reason starts `dead:`.
18. `layout_gen`: know the D3D8 structs of `include/gp4/d3d8.h` (`D3DVIEWPORT8` and friends), including
    multi-declarator lines (`uint32_t X, Y, Width, Height;`), so `layout_gen gen` runs without the lead wrapper.
19. `specs/layouts` json for the renderer state-queue object `Class_005f04b8` at `0x00a4dc28` (adopted this
    checkpoint) for 0x0044cc80, 0x0044d290, 0x0044d310; and 0x004ae2c0's vertex-buffer/cache correlation.
20. Harness: regs specs with more than 6 stack arguments, so a candidate can write caller-owned entry-esp argument
    slots (0x004aaae0, 52 args: entry+4, +0xcc, +0xd0).
21. Lane B strengthen requests: the shared 16 unvaried bytes at `0x009ee120+4`, `0x00b47c20+4`, `0x00b47c40+8`
    (0x004bc8c0, 0x004eb480, 0x004e8b50, 0x004fab60); 0x004545e0 slot table `Buffer04` null branch
    `0x454730:taken`; 0x004d9350 globals `0x006033fc`, `0x006039d4`, `0x00679be4`; 0x00494690 camera/matrix and
    table state; 0x00524568 safe `0x00525752` idiv domain plus ~823 bytes of callee-read save/mode state;
    0x004ae2c0 vertex-buffer/cache correlation.
22. ReadFile model: a failing-call mode (return 0) so 0x00535d14's `0x535fe1` (and the 4 other ReadFile D2 fails
    of section 2) can be covered; and specs for the 50 D2 functions of section 2 that reach their bodies.

23. Phase 6 TSV: the 17 lint failures of section 5 need their remaining `Unknown_<addr>` structs (and the two
    `GP4_FIELD(..., self, 0x164/0x17c)` of 0x005bd350/0x005bd540) mapped to the adopted types; regenerate those
    rows, and the lead re-runs them. The 7 timeouts: find why a phase 6 try of 0x00416981 (66 B) runs over 15 min
    when a plain `verify` of a neighbour takes 16 s.

24. Wave k batch 1 needs: 0x004fcb60 collision mesh globals (0x009edc60, 0x009ee120, 0x009f1280, 0x009fb0ac) so
    0x00453330 queries hit; 0x0054c39b combined layout pool_005387dc + slots_005388ed + pool_00538921 and a MoveFileA
    model; 0x0054c2a3 bound for the f1system.txt record at 0x833b4a (+0x38 buffer, +0x40 length); 0x0055379f bound
    for fx owner state / 0x00866478 / 0x00866e14; frame-depth handling for a callee that stores a stack address
    (0x004ff550, 0x004ff590, unless the Opus retry passes). Strengthen: 0x004841d0 (0x4c-byte records at self+0x24),
    0x00506c40 (vtable +0x98 beyond DirectPlay), 0x0045a580 (0x0063ef90), 0x004fd4a0 (0x006698e8), 0x004cb6c0
    (0x0051ade3 table), 0x004c2c70 (car records 0x0066ff60, 0x00675958), 0x0046b4a0, 0x005d2050 (CRT stream
    globals), 0x00450ec0 (+0x2c items), 0x005b8d30 (0x00b308d8), 0x0049dab0 (0x007c2acc, car +0x7f).

25. Wave k batch 2 needs: `IDirect3DDevice8::GetInfo` model (ids 5, 6) for 0x0044d190; heap-model block or paired
    null/capacity fill for 0x0044ef50 (+0xba0/+0xba8) and 0x00450b20 (+0x28/+0x40/+0x34); a non-empty 0x5b7920 list
    (layout or captured state) for 0x00503c50; try output showing the compiled prologue, or an oracle rule for
    stack-derived pointers a callee stores (0x004ff550, 0x004ff590 via 0x004ff640 -> 0xa69878/0xa6987c). Strengthen:
    0x0048aa70 (0x009edc60+4), 0x005bc080 (0x009f05f8..0x009f06db), 0x004fb030 (0x00a9ec60), 0x005c1f20 (+0x170 hit
    list), 0x004d4dc0 (vtable +8 writing the out item), 0x00487750/0x004877e0/0x0048b1f0 (0x009e858c, 0x009e8668,
    0x009e8754; a 25-record parent/child/sibling list instead of the pinned 3-cycle), 0x004a1e40 (16-byte set).

## For Devin

- Retry 0x00446620 (big): #97's library-call liveness fix removes the ecx/edx blocker; the remaining one is
  `caller-owned stack memory differs` (6-arg call sites, 5 used: arg-slot reuse). Start from
  `build/scratch/00446620/v1.cpp`.
- Lane A note 2026-12-19 (`docs/devin/SESSION-2026-12-19-lanea.md`), "For the lead": 0x00467b50 waivers applied
  and accepted here (section 3). 0x005d42c0: lane A's source/spec correction (cursor increment, `+0x2bc` pointee
  `ptr[0x20]:{0:u8[1..255],1:u8{=0}}`) for the lane B pool to apply and re-verify (accepted-runtime today).
  0x004a61a0: arg-slot reuse (`[esp+0x48]` row counter), a candidate fix for the pool. 0x00463160: ten invalid
  cases fault the original at 0x004634e2 (null surface output): a coherent surface/texture layout first; a
  narrow fault waiver only for proven null-output paths, which the lead then checks.

## 6. Wave k (frozen 2026-12-19T18:19:58Z; Sonnet `--max-size 256 N=6 COUNT=3 CAP=8`, one Opus retry, at most 6 in flight)

Batches of about 12 workers with a sweep between batches; at each sweep a claim older than 90 minutes with no
summary is deferred (until Devin's item 16, lease length, lands). Twin script run first (result below).

| Batch | Workers | Accepted | Deferred | Notes |
|---|---|---|---|---|
| 1 | k01-k12 Sonnet | 59 by workers (incl. 0x00475b40 and 0x0045eda0, the ckpt 9 waiver requeues) + 4 by the lead after fault/dead waivers (0x004df470, 0x00485080, 0x005badf0 with `allocfail=1` removed, 0x0050aa00 dead) | 9: 0x00481660, 0x00481720 (callee 0x471890 overruns the 256-wchar buffer onto the return address), 0x004ff550, 0x004ff590 (callee 0x004ff640 stores a stack address: frame depth), 0x004fcb60 (collision mesh globals layout), 0x00509ed0 (tail jmp into todo 0x4cade0), 0x0054c2a3 (300 s wall, f1system.txt record), 0x0054c39b (pool/slot layouts, MoveFileA), 0x0055379f (300 s wall, fx state) | twin script before k: 0x0050c846, 0x0050e2da accepted; 4 released. Opus retries from this batch: 0x004ff550 (k13), 0x00481660 (k14) |
| 2 | k13-k24 (Sonnet k15-k20, k22; Opus k13, k14, k21, k23, k24) | 35 by workers (Opus: 0x005bb260 k21, 0x00481660 k24; 0x00481720 by Sonnet k16 from k24's spec) + 1 by the lead after a dead waiver (0x004ddee0, 6 blocks; `0x4ddf0f:taken` not waived) | 6 new: 0x0044d190 (COM `IDirect3DDevice8::GetInfo`), 0x0044ef50 (+0xba0 count / +0xba8 table correlation or heap model), 0x00450b20 (heap block at +0x28), 0x004bcfc0 (jmp thunk to todo 0x004be5c0), 0x00503c50 (list always empty after 0x5b7920: not waived, 23/27 blocks), 0x004ff550 again (Opus k23, 10 tries: frame 4 B deeper) | k13/k14 (Opus) found their targets claimed by Sonnet k15, which took the priority-1 requeues first: Opus retries now launch before Sonnet, at default priority |

### Wave k closed early (2026-12-19, owner instruction)

The worker bands are reassigned to Devin's SWE pool, so wave k stops after two full batches. Batch 3 (Sonnet k25-k30)
started at 22:1x and every worker stopped on the 5-hour usage limit before a first attempt: their 18 claims were
released to `todo` with a note (0x00440516, 0x0044a4c0, 0x0046f3d0, 0x0050f83d, 0x0050f853, 0x0050f8a1, 0x0051f849,
0x005a7770, 0x005b6c00, 0x005b6d50, 0x005b6ee0, 0x005b96c0, 0x005bf820, 0x005bf8f0, 0x005c12c0, 0x005c20b0,
0x005c25a0, 0x005d1fa0). `wave_freeze.py check k`: unchanged since 2026-12-19T18:19:58.

Wave k total: 94 worker accepts (Opus 2 of 5 retries: 0x005bb260, 0x00481660; two Opus retries found their claim
taken) and 5 lead accepts after waivers (0x004df470, 0x00485080, 0x005badf0, 0x0050aa00, 0x004ddee0); 12 deferred,
all with a written blocker on items 24 and 25 above. Audit picks for the next 1-in-20 audit: 0x004ff640 (`buf[0xfc]`
sized to match the original stack address), 0x004ab6e0 (arguments as one by-value struct so its stores to its own
argument slots survive), 0x00487650 and 0x0048b1f0 (sibling list pinned to a 3-cycle plus `maxinsn`).
Also in this checkpoint: 19 Devin pool accepts (dv045-dv107) whose sources were untracked in the main checkout.

### Tokens: k

Window 2026-12-19T18:19:58+00:00 to now (UTC). Counted from the transcripts by `tools/token_report.py` (one row per API response). Total = input + output + cache read + cache write. Priced = input-equivalent at API price weights (output x5, cache write x1.25 (5 min) / x2 (1 h), cache read x0.1). Compaction calls are not recorded with usage.

| Line | Workers | Accepts | Defers | Input | Output | Cache read | Cache write | Total | Total/accept | Priced | Priced/accept |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 0-256 <synthetic> COUNT 3 | 7 | 0 | 0 | 0.1K | 35.6K | 2,382.0K | 186.1K | 2,603.8K | - | 648.8K | - |
| 0-256 sonnet COUNT 3 | 18 | 81 | 21 | 1.6K | 538.0K | 52,149.2K | 1,637.0K | 54,325.7K | 670.7K | 9,952.6K | 122.9K |
| retry opus COUNT 1 | 5 | 2 | 0 | 0.1K | 31.4K | 1,074.3K | 195.4K | 1,301.2K | 650.6K | 508.8K | 254.4K |
| **workers** | 30 | 83 | 21 | 1.8K | 605.0K | 55,605.5K | 2,018.5K | 58,230.7K | 701.6K | 11,110.3K | 133.9K |
| **lead** | - | - | - | 0.2K | 38.9K | 23,959.4K | 483.1K | 24,481.6K | 295.0K | 3,556.8K | 42.9K |
| **all** | | 83 | | | | | | 82,712.3K | 996.5K | 14,667.1K | 176.7K |

Workers without a JSON summary (counted, 0 accepts): k28, k27, k02, k29, k30, k23, k18, k26, k25.
