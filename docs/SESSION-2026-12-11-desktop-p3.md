# Session 2026-12-11/12, desktop: production 3

Branch `desktop/production-3` from main b7faa87 (PR #68). Owner away until tomorrow; nothing runs in
game (the run list moves to STATE.md "At the PC", unchanged). Waves of 8-10 workers, a checkpoint after
every wave. Times UTC. Started 19:35.

## 1. Checkpoint 4 (rules changed here only, then frozen)

Code fixes by three lead sub-agents, each with a brief and a test; prompt edits by the lead.

| Item | Result | Test |
|---|---|---|
| twin_retry verdict | `parse_verdict()`: the first failing gate plus its reason line (e.g. `emu: FAIL at case 0 ... mem 0x20000140: original 01 vs reconstruction 8e`); falls back to REFUSED/ERROR/BUILD FAILED, then VERDICT. The old code missed nothing on VERDICT itself: the reason sat on the gate line above it | `tests/test_twin_retry.py` on a rendered brief output; dry run ok |
| Callee-first claim order (d03) | `clusters._callee_first()` at the end of `order()`: a function goes after a todo/deferred callee that is a candidate of the same claim; one whose todo callee is not claimable (outside the filters, deferred, leased) goes to the end with its callers. Only priority rows are exempt (the lead also dropped the sub-agent's twin exemption: twin_retry tries twins first, leftovers wait like the rest) | `tests/test_callee_first.py` 3/3 |
| N before claiming (d05) | worker core: "Before each claim: stop if N are handled, else claim `--count min(COUNT, N - handled)`" | core 7,902 bytes |
| Direction waivers | `specs/coverage_waivers.tsv` block_start accepts `<va>:taken|fallthrough` (same path as `_dead_directions`; validated as a conditional branch of the function; printed; in the fingerprint) | 0x004d4b50 (`0x4d4b5f:taken`, fault 0x4d4b6b) and 0x004d2980 (2 blocks + 4 taken directions, fault 0x5ab790): both ACCEPTED |
| allocfail list form | `allocfail=@8,@16,@24`: in ~half the cases one listed index (uniform, from the case's stream) fails; old forms draw the same numbers (unit test) | 0x004d3af0 (indices @8,@16,@24 by single-index probes): ACCEPTED; 0x004cd220 (`@8`), 0x005b4200 (`allocfail=1`) still 200/200 |
| Boundary rulings | 0x004cade0 new start (aligned, own thiscall frame, only xref the tail jump at 0x509eda; 0x509ed0 44 -> 16 B); 0x00544e7b -> data of 0x00544d1d (loop increment); 0x004302e7 KEPT (0x0042ff39 is accepted and tail-calls it); all 13 extent merges made (no child accepted), and the reruns undid 9 starts left reachable only from inside one body (0x44e08d, 0x512735, 0x512721, 0x5440b1, 0x544233, 0x544514, 0x5445dd, 0x544d1d, 0x5d2d73). 16 rows in `docs/boundaries/rulings-manual.tsv` | `work show` full extents; requeued 0x509ed0, 0x5b4bd0, 0x5b4e30 (the rest were todo already); no accepted extent changed |
| regs.md (d01) | pass the incoming edx through a `__fastcall` edx parameter instead of a literal nullptr | - |
| `work.py` | direction waivers print without the word "block" | - |

0x004d2980's worker candidate had `allocfail=@8`: 17/34 cases fault in the original (inconclusive);
without it 200/200, the four directions after a null 0x5ab750 stay under the threshold.

0x0041df3f re-accepted alone with `wall=1800` (200/200, 6 min 39 s); 0x00424814 regress alone: pass (1 min 40 s).
Unit tests: 253, one failure (`test_readability.test_gp4_field_on_shared_type`), the same on main: pre-existing.
Frozen as wave f at 20:01 (gates 055ecfae6631, headers 0ffea2e42f79, prompts e97db2c5744c). Commit 0d78ee3.

## 2. Big lane re-run (wave f, 10 Opus, one claim each, 20:02-21:36)

The ten claims the usage limit stopped last session (none were pilot picks).

| Worker | Function | Result |
|---|---|---|
| f01 | 0x0045b260 | deferred: only flags differ, set by the epilogue `add esp,0x5c` (stack-pointer artefact), live through 0x00457b80's unknown callers |
| f02 | 0x00483380 | deferred: shape wants `_chkstk` 0x5dd520 (0x40020-byte frame); v1 passes emu 200/200, 34/34 |
| f03 | 0x0048ac10 | ACCEPTED (attempt 2) |
| f04 | 0x0048afa0 | ACCEPTED (attempt 2; audit: early-exit eax) |
| f05 | 0x0048ed40 | ACCEPTED (attempt 2) |
| f06 | 0x00494c30 | ACCEPTED (attempt 1); named Camera_BuildViewMatrix (provisional) |
| f07 | 0x004ad170 | accepted-runtime (GetModuleHandleA not modelled; emu skipped) |
| f08 | 0x0050d8a3 | ACCEPTED (attempt 1, 40/40 blocks) |
| f09 | 0x0050daee | ACCEPTED (attempt 1; audit: table offset 0 only) |
| f10 | 0x0051b814 | deferred, no attempt: ~10^8 instructions per case, probe over wall=3600 |

| Line | Workers | Accepts | Defers | Priced | Priced/accept |
|---|---|---|---|---|---|
| big >512 opus (non-pilot) | 10 | 7 (6 + 1 runtime) | 3 | 1,563.8K | **223.4K** (pilot 209.2K) |
| checkpoint 4 sub-agents (3) | 3 | 4 lead accepts (3 new, 1 re-accept) | - | 1,337.7K | - |
| lead (19:30-21:40) | - | - | - | 1,189.1K | - |

Two of the three deferrals are gate rules, not code (f01 flags, f02 `_chkstk`): with them the lane
would have been 9/10, ~174K per accept. The lane holds on non-pilot claims: 7% above the pilot.
`tools/token_report.py` counts only `gp4-worker` by default: the big lane needs `--agent-type gp4-worker-big`.

## 3. Checkpoint 5: layouts and models (21:40-22:25; four gp4-layout agents, one gate sub-agent)

| Item | What it found / did | Accepted | Unblocked (requeued or noted, priority 1) |
|---|---|---|---|
| L1 base ctor 0x4d4800 inputs (0x004d2330) | the 0x5b2245 fault was never 0x4d4800: arg3 of 0x4d2330 (source, `->+8` read in 0x5b2210) was typed i32; spec `thiscall(ptr[0x90]:bytes, i32, i32, nptr[0x10]:bytes)`: 743/743 valid. The rest of the coverage is on paths where the original faults: 5 waiver rows (block 0x4d239f, 4 taken directions; faults 0x5ab790/0x5ab600, probes @8, @12-@19) | - | 0x004d2330 (on Class_005f0ed4; its cand.cpp has a 0x8a/0x8c offset bug). No other deferred caller of 0x4d4800 |
| L2 global 0x00b475c8 (0x005c9630) | the 0x5cd518 fault was the null D3D device 0x00b2e808; layouts viewstack/viewnode_00b475c8, rscache_00b2dd20, obj/items_005c9630, recs_005c8d90, vtstub_005cb680; type `Rec40_00b475c8` (0x40, node 0x1c) | 0x005c9630 (11/11 blocks) | 12 todo noted: 0x005b9ea0, 0x005b9fe0 (probes 200/200), 0x005cc9f0, 0x005cc820, 0x005c4710, 0x005d22a0, 0x005d3190, 0x005c5540, 0x005b7320, 0x005b6550, 0x005b7260, 0x005d3130 |
| L3 class at ecx of 0x4cd4d0/0x4cd360 | it is `Class_005f0e3c` (size 0x114, : Class_005f0f38; vtables.json merges 0x005f0e3c into 0x005f0e34); header + 15 layouts; +0x54 child is a real SlotTable | 0x004d4b00 (deferred base slot) | 0x004d4bc0 (probe 200/200, 10/10) |
| L4 font manager (laptop model fafd6f7) | model holds with corrections: FontManager 0x14, FontNode 0x2151c, FontListEntry 0x8c (+0x80 points at its own inline name), new FontSizeNode/FontGlyph; size pick returns 0 unless px-size < 99999 (sizes < 80); the load path reads uninitialised stack (hidden input, not just a missing model). Layout `fontmgr_00b2ec28` (+ `fontstyles_00b36ab8`): every lookup hits | 0x005d2ac0 | requeued 0x005bff30, 0x005c0020, 0x005d2a10 (font) and 0x005d5960, 0x005d72b0 (bodies now accepted); font spec noted on 22 todo within 3 levels of GetFont |
| Gate: `_chkstk` (f02) | `shape.COMPILER_IMPLIED = {0x5dd520}`: neither required nor extra | 0x00483380 | - |
| Gate: epilogue flags (f01) | `emu.epilogue_stack_flags()`: when on every exit path the last flag writer is `add/sub esp, imm`, flags are not compared (printed); 8 unit cases incl. negatives. Replay comparison (capture.py) still uses flag_exempt.json only | 0x0045b260 | - |
| Gate: GetModuleHandleA (f07) | stub: 0x400000 for NULL/GP4.exe, else 0 + error 126 | 0x004ad170 accepted-runtime -> accepted (17/17) | - |
| Gate: file-open path (d18) | CreateFileA was modelled; fopen failed because the CRT's stdio was never initialised: `init_calls` += `_ioinit` 0x5e42d1, `_initstdio` 0x5dd62b (+ GetStartupInfoA, SetHandleCount stubs). Changes every function's start state: 18 related accepts re-run, pass; the 03:00 nightly checks the rest. The 0x5e0592 fault was a spec (open set on a %s path argument) | - | 0x004d4690 (200/200, 5/5) noted; 0x0046b1a0 needs the archive pointer 0xa03a18; 0x005aee90 needs MIXR file contents (stays deferred) |

Lead rulings: 5 waiver rows for 0x004d2330 (L1's probes); ADOPTED.md rows for Rec40_00b475c8,
Class_005f0e3c and the renamed FontManager fields. 0x005db088 is `sprintf(buf, "%d", S)` at its
GetFont call, but the ledger names it ReplaceWildCards: for the weekly review.

Tokens: layout agents 5,504.3K priced (4 agents, 3 accepts + 37 functions unblocked or noted; L4
alone was the largest), gate sub-agent 1,660.4K (3 accepts). Layout work costs about 20x a worker
accept; it pays only through what it unblocks, measured in the next waves.

## 4. Wave g (Sonnet, rules frozen as g at 22:21; 22:35-23:03)

Twins first: 2 accepted (0x005b4cc0, 0x005b4e30; extents merged at checkpoint 4); the rest refused as
byte-identical to earlier tries. 30 of the 59 priority items were outside the active goal `race`
(renderer/UI families the layouts opened), so g05, g06, g09, g10 claimed with `--goal ''` (priority
first, then any goal).

| Line | Workers | Accepts | Defers | Priced | Priced/accept | Last wave |
|---|---|---|---|---|---|---|
| head <=48 sonnet COUNT 3 (`--goal ''`) | 1 | 6 | 0 | 92.8K | **15.5K** | 123.6K |
| small 49-256 sonnet COUNT 3 | 6 | 34 | 2 | 1,674.5K | **49.3K** | 95.8K |
| mid 257-512 sonnet COUNT 1 | 3 | 5 | 1 | 811.7K | **162.3K** | 189.7K |
| **Sonnet workers** | 10 | 45 | 3 | 2,579.1K | **57.3K** | 114.3K |
| lead (22:25-23:03) | - | - | - | 414.6K | 9.2K | - |

Of the 45, 17 came from this session's unblocks: layouts (0x004d4bc0, 0x005b7320, 0x005b9fe0,
0x005d22a0, 0x005d3130, 0x005cc820 from L2/L3; 0x005bff30, 0x005d2a10 from L4; 0x004d2330 from L1's
spec + waivers), the file-open fix (0x004d4690), the requeued bodies' destructors (0x005d5960,
0x005d72b0) and priority picks. Priority items with their spec in `why` cost little: small fell to
about half of wave 3. Mid re-measured: 162.3K, below the big lane's 223.4K: keep 257-512 on Sonnet.

g08 (mid) claimed 0x004d6cb0 and left its try running in the background (over 15 min, callee 0x4cc8b0 todo);
no verdict, no defer: its lease runs out by itself. g01 and g09 stopped after one claim and were resumed.

## 5. Audit of the weak passes (one opus sub-agent, 23:05-23:15)

| Function | Verdict | Evidence | Action |
|---|---|---|---|
| 0x005ca570 | **WRONG** | the original compares the 80-bit `(+0x90) - 2*(+0x3b4)` with `+0x170`; the reconstruction narrowed it to double (and the callee 0x005d4fe0's st0 quotient too); with 2^30 / 2^-30 / 2^30 the original writes `+0x178`, the reconstruction does not | fixed (Ext compare, callee via call_regs + out_st), re-accepted on a wider spec with the extreme values, 200/200; module x87.md gained the rule |
| 0x00504bd0 | weak-ok | 12 straight-line instructions, 1:1; callees 0x004ffc50/0x00509ed0 todo, 0x00509c80 deferred | stays accepted-runtime (T2) |
| 0x004debd0 | weak-ok | checked instruction by instruction; only edx on an aliasing-only skip path differs | keep |
| 0x005a94c0 | sound, strengthened | slot was a forwarder: the passed item was not observable | re-accepted with a setter slot (0x004cb030), distinct items |
| 0x005d8610 | weak-ok | faithful; holders pinned to 0x5c1200's early return | keep; strengthen after 0x5b9ea0 + holder layout |
| 0x005a9410 | sound, strengthened | three slots shared one stub: a swap was invisible | re-accepted with three distinct stubs, 8/8 blocks |
| 0x005d83b0 | weak-ok | stores match; SEH matters only if a callee throws | keep |
| 0x005d4910 | sound, strengthened | value 0 + zeroed members hid the paired arguments | re-accepted with paired fields: a swap of +0x18c/+0x194 now fails |
| 0x0048afa0 | weak-ok | all 4 callers overwrite eax first: the liveness "eax read" is false; sNaN->qNaN via fld/fst not reproduced (bit copy) | keep; fix the liveness entry |
| 0x0050daee | sound, strengthened | full 1:1 check | re-accepted with offsets {0,4,8,0xffff} and 3 table pointers, 54/54 |

One wrong pass in ten weak ones: 200 random cases miss magnitude-dependent x87 rounding.

## 6. Nightly 12-12 (03:00-08:03; full regress of 6,450 accepts at 4 jobs, 287 min)

First full regress since checkpoint 3's gate changes and checkpoint 5's start-state change (CRT stdio
init). Verdicts: pass 6,015, pass-pending-runtime 310, fail 125 (12-11 nightly: 5,771 / 305 / 132).
Non-pass that passed on 12-11 or was new: 4, each re-run alone (the nightly overlapped the waves):

| Function | Alone | Cause | Action |
|---|---|---|---|
| 0x005b4480 | pass | 300 s wall under load | none |
| 0x005be2f0 | fail | a caller now reads edx (liveness changed with the ckpt4 boundary rulings; no callees); source leaves edx unset, original edx = arg2 | requeued priority 1 |
| 0x005cf320 | fail | same, original edx = 0x005fa62c | requeued priority 1 |
| 0x004cabf0 | fail | heap words at 0x30000098/0xa0 differ since the CRT stdio init changed the heap's starting state | requeued priority 1 |

3 real breaks out of 6,450; the 125 old failures are the known C6 set. Ghidra re-export and the
nightly probe (40 functions) ran clean.

## 7. Session totals (19:30-08:10)

66 functions accepted (70 accept events with 4 audit re-accepts): big lane 7 (f), Sonnet wave g 45,
twins 2, lead and lead sub-agents 12 (checkpoint 4: 4; checkpoint 5 layouts/gate: 7; audit fix 0x005ca570: 1).
35.22% of game code bytes. Priced: workers 14,810.2K (29 workers), lead 3,996.2K = 60.5K per accept over
the session (the lead's own share during wave g alone: 9.2K). The sub-agent lines (checkpoint 4 1,337.7K, layouts 5,504.3K, gate 1,660.4K)
are inside the workers' total.

## Next checkpoint list (found mid-wave; rules frozen)

- (f02) shape gate: `_chkstk` 0x5dd520 (frames over 4 KB) is compiler-implied; MSVC emits `__chkstk`
  itself only when the frame needs it, our build does not match: treat 0x5dd520 as implied (shape),
  then accept build/scratch/00483380/v1.cpp (emu 200/200, 34/34).
- (f06) idiom: `GP4_GLOBAL` is an lvalue expression, not a declaration (`#define DAT_x GP4_GLOBAL(t, a)`).
- (f07) model GetModuleHandleA (NULL -> 0x400000) in gp4re/stubs.py: 0x004ad170 (CHWMouse ctor) accepted-runtime with
  emu skipped (0/17 blocks); re-verify for T1 after. CHWMouse type (+0 device, +4 arg, +8 created flag).
- Audit (f09): 0x0050daee table only tested at entry offset 0 (slot word always 0). Layout: ebx record shared by
  0x50d530/0x50d8a3/0x50daee (f08, f09).
- Audit (f04): 0x0048afa0 early-exit eax = raw fnstsw word (sticky PE assumed clear); callers' eax read looks false
  (0x4ab4fb masks with 0x4100, others overwrite): liveness review; hit path 0x48b161 / 0x48b12c:taken never reached.
- (f01) 0x0045b260: only flags differ, set by the closing `add esp,0x5c` (stack-pointer artefact), live through
  0x00457b80 (`call; pop; pop; ret 0xc`, unknown callers). Rule: flags whose last writer is the epilogue's
  `add esp,N` are not data; exclude them from the comparison (or settle 0x00457b80's callers). v3.cpp should pass.
- (L4) `readability.adoption_lists` takes the TSV file stem ('R5') as the type, not the `class` column: FontManager
  is never tied to its functions, so packets never show the font layouts (lead wrote them into `why`).
- (L3) `tools/check_types.py` reads only `include/gp4/types/proposed/`; and treats every address in a header as a method.
- (L3) Class_005f0f38::field_058 is loaded as a pointer by 0x004cd4d0 ([+0x58]+0x6c): retype.
- (gate) epilogue-flag rule is emu-only; capture.py's replay comparison still uses flag_exempt.json.
- (twins) twin_retry refuses sources byte-identical to an earlier try even after a gate change: stamp the gate fingerprint into the copy.
- (g09) 0x0054defe tail-jumps (pushfd; pushal; jge) into registered start 0x54e011 whose popal; popal; popfd; ret pops the caller's frame: boundary ruling (shared epilogue, absorb or shape-exempt).
- (g01, g09) workers stop after the first claim although N is not reached (resumed with one line): the core's loop wording still reads as one claim; make it explicit ("repeat steps 1-4 until handled = N").
- Audit (g05): 0x005d4910 pinned value=0 + zeroed members (only the callees' early-return path runs); 0x005d22a0 unvaried D3DX data.
- (g04) 0x005aa600 block 0x5aa63b dead (0x5aaf70 returns 0 whenever id==0xffff): not a fault waiver; a lead dead-path ruling (_dead_directions source) if verified; v3.cpp otherwise matches. Audit: 0x005b7550 child pinned null (skips todo 0x005ccf40).
- (g02) workers saved claim output to a shared build/scratch/claim2.txt that another overwrote: core should name build/scratch/<ID>-claim.txt.
- (audit) liveness: 0x0048afa0's callers overwrite eax (0x488ed0 lea, 0x48ff30/0x491830 mov, 0x4aaec0 fnstsw ax): eax is not read.
