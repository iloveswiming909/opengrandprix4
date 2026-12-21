# Requests from the laptop for shared code

One line each: date, address, what is needed, evidence. The desktop may act on these; nothing
on the laptop waits for it. The list above `## Desktop answers` is the laptop's (new requests go
at its end, above that heading); the `## Desktop answers` section at the end of the file is the
desktop's, and neither side writes in the other's part.


- 2026-12-07 | 0x005b4bd0, 0x005b4cc0, 0x005b4e30, 0x005c0050, 0x005bd760, 0x005bd9c0, 0x005bff30, 0x005c5150, 0x005cd420, 0x005cd4d0, 0x005ced00, 0x005d2af0, 0x005d4910, 0x005d6fe0 | analysis repair (or a lead rule) for functions whose body falls straight through into a start the seed excluded (`kind=game`, why "excluded in progress/ledger.txt (reason not exported)"). Their extents stop at the excluded start, so the shape gate and the worker see only the prologue; `tools/reextent.py` re-extends only past `kind='data'` starts. Two kinds: (a) false starts reached only by the fall-through (`0x5c0059`: its only xref is `0x5c0050`), which should be absorbed; (b) real second entries (`0x5b4bd6` is also called from `0x00501294`), which need a modelling rule: an `ecx`-setting prologue that falls into a cdecl body. Evidence: worker a01's deferrals; scan: last instruction ends at the next start, isn't `ret`/`jmp`, and the next start is excluded. All 14 are deferred on the laptop.
- 2026-12-07 | 0x005cb3a0, 0x005cb3c0, 0x005cb3e0, 0x005cb400 (all now accepted) | spec parser: accept value sets on `f32` fields (workers fell back to `i32` fills holding float bit patterns), and a negative hex literal in an `i32` value set. Both slips were counted as attempts (1/3, 2/3), although `prompts/worker.md` says spec slips don't use one up. Evidence: worker a02's report.
- 2026-12-07 | 0x005c2450 (deferred) | Oracle: a way to compare a `regs` routine whose tail call into compiled code (0x005cd4d0, final `add esp`) leaves PF/AF that depend on the stack address. Alternatively, let a `thiscall -> i32` spec declare `eax` as an input. Today the regs version fails on PF, and the thiscall version fails with "hidden input eax". The same stack-dependent AF/PF shows up after virtual calls to the stub 0x0046b3c0 (worker c02). Evidence: workers c02, c04.
- 2026-12-07 | WITHDRAWN (layout author L02 found the real cause: the vtable slots were `ret 4` and the stub a plain `ret`, so the stack came back unbalanced; plain `0:u32{=vtable}` works) | spec grammar (cost attempts) | In a `ptr[N]:{...}` fill, a field `{0:ptr[..]...}` at offset 0 never produced a non-null pointer; the `{0*4/4:nptr[..]}` form works. Worker c04 lost 3-4 attempts to spec shapes (this one, a vtable stub with the wrong `ret n`, the FILE record for an fread wrapper). `prompts/worker.md` says spec slips don't count.
- 2026-12-07 | guard hook (`tools/hooks/guard.py`) | Workers overwrite existing `build/scratch/<addr>/vN.cpp` with Write. It happened three times (a02 0x005b4700 v1, c02 0x005b4270 v2, c04 0x005b5780 v2), even though `docs/laptop/worker-notes.md` says to list the folder first. The hook could refuse a Write to an existing `vN.cpp`.
- 2026-12-07 | 0x005a7740 (deferred) | Oracle: on the no-entry path `ecx` is left holding a stack address inside the callee 0x005b1b70's frame, which no reconstruction can reproduce bit for bit. A `u8` return is rejected because a caller's use of eax is not proven to be `al` only (worker c08 checked: the callers test `al` and reload `ecx`). Needs an exemption for stack-derived `ecx` after a compiled callee, or acceptance of `u8` when every caller tests only `al`. Same blocker: **0x005aaf70** (worker d02), whose real vtable slot +0x80 callee leaves stack-dependent `ecx` and flags while its callers read all of `eax`, so it needs a way to compare only `eax`.
- 2026-12-07 | 0x005bb130 (deferred) | Coverage exemption in `specs/coverage_exempt.json` (shared file): block 0x5bb159 and branch `0x5bb14e:taken`, the path where HeapAlloc returns null. The original then writes to address 0 and faults, so no valid case can reach it. Worker d01's `build/scratch/005bb130/v3.cpp` (regs, `pop=8`) matches the original on every valid case. Caveat: v3 sets `edx = 0` after the cdecl call 0x446a40, following the emulator's HeapAlloc model; re-check that after the exemption.
- 2026-12-07 | 0x005ae270 (deferred) | COM model for IKsPropertySet (`com=IKsPropertySet` in gp4re/com_dx.py): slot +0x14 QuerySupport (`ret 0x10`) must write `*support` and sometimes return a negative HRESULT. No accepted stub does both, so block 0x5ae2a8 and the `sete`-taken case stay uncovered. v1.cpp passes lint and build. Evidence: worker d01.
- 2026-12-07 | 0x005da4d0 (deferred) | COM model: the `IDirect3DVertexBuffer8` fill models a 32- or 64-byte buffer, but this function locks 0x60 bytes. Lock fails even with `comfail=off`, and the original then writes through the unset out pointer (42 of 200 cases fault). Needs a fill option for a minimum buffer length, or an exemption for failed-Lock cases. v2.cpp covers 5/5 blocks. Evidence: worker d02.
- 2026-12-09 | ANSWERED by the desktop's review (`docs/boundaries/proposed-actions-review.tsv`, 2026-12-10); L3 closed in session 10, agreement in `docs/t3/agreement.md` | function boundaries (C4, HANDOFF items 3 and 5) | Laptop L3 evidence for the desktop's rulings: `docs/t3/disagreements.tsv` (missing / inside / fallthrough / upstream-only / ledger-only, each with evidence addresses), `docs/t3/starts-scan.tsv`, `docs/t3/fallthrough-14.md` (the 14 cases of 2026-12-07: 8 real second entries, 5 false starts, 1 ends in a call; 6 already extended past the excluded start in the frozen ledger) and the L3 section of `docs/t3/README.md`. Nothing applied on the laptop.
- 2026-12-09 | 0x005b5350, 0x005b4f60 (both accepted) | Fix the accepted comments at the next accept pass: they say "atexit destructor", but both are **static initializers: they run the field-clearing constructors** (owner ruling 2026-12-09). Evidence: 0x005b5350 sets up the FontManager instance 0x00b2ec28 and 0x005b4f60 the ResourceCache instance 0x00b2e5b0 through the constructors that zero their fields; the real atexit destructors are 0x005b5370 and 0x005b4f80 (`include/gp4/types/proposed/FontManager.h`, `ResourceCache.h`; `docs/types/README.md`). Proposed names: `FontManager_StaticInit`, `ResourceCache_StaticInit` (`docs/names/proposed-classes.tsv`).
- 2026-12-09 | HANDOFF.md | please add the matching rule to the desktop's fence in HANDOFF: answers go only in "## Desktop answers" at the end of docs/laptop/REQUESTS.md, and the desktop writes nothing above that heading | evidence: PRs #20 and #22 both conflicted with #19 at the end of this file (owner ruling 2026-12-09)
- 2026-12-09 | 0x005bb130 | the desktop answer asks the laptop to re-run d01's v3 and re-check edx = 0 after the exemption; the laptop no longer verifies (role split), so please re-check it on the desktop
- 2026-12-09 | ANSWERED by the desktop's review (`docs/boundaries/proposed-actions-review.tsv`, 2026-12-10); L3 closed in session 10, agreement in `docs/t3/agreement.md` | function boundaries (C4, HANDOFF items 3 and 5), regenerated | L3 rework, session 6: `docs/t3/disagreements.tsv` now splits missing into missing-function (game 1) / orphan-block (game 304, with the extent to grow) / missing-undecided (game 22), adds `class`, `holders` (seh, cxx-eh, vtable, callback, unknown) and `scope` (game first); `docs/t3/upstream-only.tsv` (201: 119 jump-table data in .text, 80 code, 2 padding; 169 already inside a game extent); `docs/t3/noreturn-candidates.tsv` (0x0044f099 and 0x0044a973 proved, covering 98 fall-throughs; 10 unproved; nothing marked); `docs/t3/fallthrough-14.md` re-classified (8 real second entries, 4 undecided, 1 false start, 1 ends in call). Counts in the L3 section of `docs/t3/README.md`. Nothing applied on the laptop.
- 2026-12-09 | `gp4re/db.py` (ledger open for read commands) | open the ledger read-only for `asm`, `xref`, `find` and `status` (no schema `CREATE TABLE` on open), so laptop reads can never write to it. Also say whether the laptop should take `698c365f77af34389928fb770d4ec490393874c596d2f57bba4a13fba83a68e1` as the new frozen hash | evidence: since a968a98 added `regress_fp` to the schema, a laptop read command (session 6, 15:30) created that empty table in `state/gp4re.sqlite`. The hash went from `fde2dcaf...00ff40` to `698c365f...`; the 16 existing tables are row-for-row identical. Session 7 stopped at its start check (`docs/laptop/SESSION-2026-12-09-3.md`)
- 2026-12-09 | ANSWERED by the desktop's review (`docs/boundaries/proposed-actions-review.tsv`, 2026-12-10); L3 closed in session 10, agreement in `docs/t3/agreement.md` | function boundaries (C4), action list | **`docs/t3/proposed-actions.tsv`** is the one file to rule on: 1,953 actions in apply order, game first (1,600) then library (353), each with confidence (proved/strong/weak), evidence and the command to run (`gp4re work exclude`, `tools/add_starts.py`, `tools/reextent.py`; "no tool" where gp4re has none yet: noreturn overrides, non-contiguous EH chunks, second entries). Applies the owner answers of 2026-12-09 (2): data lookalikes, EH blocks belong to the parent, ends-in-call with a returning callee. Counts per action in the L3 section of `docs/t3/README.md`. Nothing applied on the laptop
- 2026-12-09 | ANSWERED by the desktop's review (`docs/boundaries/proposed-actions-review.tsv`, 2026-12-10); L3 closed in session 10, agreement in `docs/t3/agreement.md` | function boundaries (C4), open action list | **`docs/t3/proposed-actions-open.tsv`** (session 8) replaces `proposed-actions.tsv` for ruling: 988 actions that phase 1 (`docs/boundaries/rulings.tsv`, `applied.tsv`) has not settled, with `state_now` from `progress/ledger.txt`; order register-second-entry (226), merge-eh-block (518), grow-extent (1), absorb-start (3; session 9 dropped 17 whose start is accepted or accepted-runtime as moot, owner answer 2026-12-09 (4)), mark-noreturn (1), exclude-compiler (239). Applies the owner answers of 2026-12-09 (3) (internal labels, indirect-call ends return); the 14 cases now match phase 1. Counts in the L3 section of `docs/t3/README.md`. Nothing applied on the laptop
- 2026-12-09 | ANSWERED by the desktop (phase 2, 2026-12-10: `gp4re export` writes `progress/functions.tsv`); the laptop reads it since session 13 (`tools/laptop_freshness.py`, `docs/laptop/freshness.md`) | gp4re export | please also write progress/functions.tsv (addr, end, size, kind, region) on every export, so the laptop can refresh extents without the live ledger; phase 1 added 65 starts and absorbed others, and the laptop's frozen copy predates them (`docs/laptop/freshness.md`: 77 addresses disagree with `progress/ledger.txt`, and new `todo` starts cannot be seen at all because ledger.txt omits todo rows)
- 2026-12-09 | ANSWERED by the desktop's review (`docs/boundaries/proposed-actions-review.tsv`, 2026-12-10); L3 closed in session 10, agreement in `docs/t3/agreement.md` | 0x004679e7 -> 0x004679f0, 0x00495a66 -> 0x00495a70 (possible misdecoding) | please check these two fall-throughs on the desktop. Both end in `FF 5E C3`, a far `call [esi-0x3d]` whose last byte is `ret`. The laptop found that nothing targets those bytes, that the previous starts follow a `ret` and have no reference, and that 0x004679f0 and 0x00495a70 each have their own entry (immediates 0x00467355, 0x00496e91). So the bytes look like unreachable filler, and the two "second entries" look like ordinary starts. Both rows are `weak` in `docs/t3/proposed-actions.tsv`; phase 1 settled them as "leave" | evidence: `docs/t3/misdecode-candidates.md`
- 2026-12-10 | 40 rows of `docs/t3/proposed-actions.tsv` (@ cc5ac12) | the review (`docs/boundaries/proposed-actions-review.tsv`) has no row for these because they were added to `proposed-actions.tsv` in laptop session 8, after the desktop took its review snapshot (1,953 rows then, 1,993 after; owner answer 2026-12-10 (2)). Please include them in the next review pass. absorb-start (36): 0x00454843, 0x00460043, 0x004602a4, 0x004603f8, 0x00460672, 0x004606a8, 0x004606ba, 0x004606ec, 0x0046415a, 0x00465345, 0x00465653, 0x004d00f1, 0x004d0147, 0x004d017e, 0x004d06b4, 0x004fffb2, 0x00530000, 0x005301d8, 0x005301f2, 0x00532d6c, 0x00535541, 0x0053dd23, 0x0054025c, 0x005406a8, 0x00544e45, 0x00545350, 0x005b0000, 0x005b0078, 0x005b01a4, 0x005bffa4, 0x005bffa6, 0x00580028, 0x0058005e, 0x00580247, 0x005900ae, 0x005df2af; grow-extent (1): 0x005b003a; register-second-entry (3): 0x005bd7dd, 0x004679f0, 0x00495a70 | evidence: matched by (action, addr); one more list row, absorb-start 0x00510026, was reviewed as register-second-entry (rejected), so it is not counted here. (Session 10's note said 37 absorbs; the 37th is 0x00510026.)
- 2026-12-10 | 0x0043021c (deferred) | boundary: please rule whether 0x0043021c is a false start (absorb into 0x0042ff39, or exclude as a misaligned fragment). It starts one byte inside 0x0042ff39's `cmp ax, 0x400` at 0x0043021b (66 3d 00 04; from 0x0043021c it decodes as `cmp eax, 0x47e0400` and swallows the `jle` at 0x0043021f). No call, jump or fall-through reaches it. Its only reference is the dword at 0x0083fe4c in `.data`, which looks like a packed word pair: the neighbouring records hold the counters 0x0042, 0x0043, 0x0044, each followed by 0x0081d218. While it is a live start, the shared tails 0x004302e7 / 0x00430329 count it as a predecessor (rulings.tsv lines 700-701), and under the owner's per-path rule (2026-12-10 (4)) that blocks the car trace there (a second blocker, `call 0x42da35`, is the laptop tracer's own limit and stays either way) | evidence: `docs/types/README.md`, "Owner answers of 2026-12-10 (4)"; `tools/laptop_trace_bases.py` `entries()`
- 2026-12-10 | 0x0046f850 (todo) | names: answer to phase 3's skipped import. The name is `CGP4Cockpit::LoadMesh`, ident `CGP4Cockpit_LoadMesh`, `high` (owner answer 2026-12-10 (8) A4 (c): the binary's own string beats a community name). GP4PP's `CockpitLoadMesh` is kept as an alias, not as a second proposal: `proposed-gp4pp.tsv` now marks its row `alias`, and the generators apply the rule wherever both exist. No other address is affected | evidence: the string at 0x006428e8 "CGP4Cockpit::LoadMesh() No object found for name - %s" is referenced only by 0x0046f850; GP4PP Patches/SteeringWheels.cpp:151; `docs/names/README.md` (rule (c))
- 2026-12-10 | re-adoption list (session 18, `python tools/laptop_readopt.py`, which ignores the adoption banner and the include-guard prefix) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (10):** Class_005f0850.h, Class_005f0850_members.h, Class_005f0cec.h, Class_005f0d3c.h, Class_005fa05c.h, Class_005fa068.h, F1AudioDataTransfer.h, GP4ScreenPosObject.h, GP4ScreenTextObject.h, Rec300_006380d8.h. **Changed (10):** CAAudioDriverDX8EAX.h, CarDynamicData.h, Class_005fa374.h, Class_005fa6b0.h, Class_005fa6b0_members.h, Class_005fa8cc.h, Class_005fa958.h, FontManager.h, SlotTable.h, TrackSector.h | evidence: per-family notes in `docs/types/README.md` (sessions 15-18); SlotTable.h only gains a comment (0x005fa094 adds no field); the changed lines in the others are status and evidence rewrites by `tools/laptop_class_status.py` and the session 15-16 trace/alias work
- 2026-12-10 | re-adoption list (session 19, `python tools/laptop_readopt.py`; replaces session 18's line, which it includes) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (11):** Class_005f0850.h, Class_005f0850_members.h, Class_005f0cec.h, Class_005f0d3c.h, Class_005f9e9c.h (new this session), Class_005fa05c.h, Class_005fa068.h, F1AudioDataTransfer.h, GP4ScreenPosObject.h, GP4ScreenTextObject.h, Rec300_006380d8.h. **Changed (11):** CAAudioDriverDX8EAX.h, CarDynamicData.h, Class_005fa138.h, Class_005fa374.h, Class_005fa6b0.h, Class_005fa6b0_members.h, Class_005fa8cc.h, Class_005fa958.h, FontManager.h, SlotTable.h, TrackSector.h | evidence: `docs/types/README.md`, sections "Owner answers of 2026-12-10 (9)" and "Class families, session 19". Changed this session: Rec300_006380d8.h (answer (9a): 0x0041c145 restored, 95/5 over 40 files); the class-scan fix (9c) changed CAAudioDriverDX8EAX.h, Class_005fa05c.h, Class_005fa068.h, Class_005f0cec.h and Class_005fa6b0.h (field_10/field_18 back to provisional: their only evidence was a list-node read); phase 3's accepts changed Class_005fa138.h (10 -> 34 confirmed) and F1AudioDataTransfer.h
- 2026-12-10 | re-adoption list (session 20, `python tools/laptop_readopt.py`; replaces session 19's line, which it includes) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (16):** Class_005f0758.h (new), Class_005f0850.h, Class_005f0850_members.h, Class_005f0cec.h, Class_005f0d3c.h, Class_005f0e00.h (new), Class_005f0ed4.h (new), Class_005f0eec.h (new), Class_005f0f38.h (new), Class_005f9e9c.h, Class_005fa05c.h, Class_005fa068.h, F1AudioDataTransfer.h, GP4ScreenPosObject.h, GP4ScreenTextObject.h, Rec300_006380d8.h. **Changed (18):** CAAudioDriverDX8EAX.h, CarDynamicData.h, Class_005fa138.h, Class_005fa374.h, Class_005fa3e8.h, Class_005fa4d0.h, Class_005fa62c.h, Class_005fa6b0.h, Class_005fa6b0_members.h, Class_005fa754.h, Class_005fa850.h, Class_005fa8cc.h, Class_005fa958.h, Class_005faa50.h, Class_005faacc.h, FontManager.h, SlotTable.h, TrackSector.h | evidence: `docs/types/README.md`, sections "Owner answers of 2026-12-10 (10)" and "Class families, session 20". Changed this session: the array-decay rule (10.1) turned F1AudioDataTransfer `block_00c` partial -> confirmed, and rewrote the evidence text `(r)` -> `(a)` in 11 class headers (Class_005fa138, 0x005fa374, 0x005fa3e8, 0x005fa4d0, 0x005fa62c, 0x005fa6b0, 0x005fa754, 0x005fa850, 0x005fa8cc, 0x005faa50, 0x005faacc) and TrackSector `posY` (0x00431ffb is an address use, no longer a narrower conflict). New: families 0x005f0758 (time value, 0x30) and 0x005f0f38 (base 0x68 plus three derived headers). Adoption lists for every class header: `docs/types/adoption-<family>.tsv` (families screen_objects, audio_transfer, audio_engine, time_values, sound_objects; class31 is now an explicit list)
- 2026-12-10 | re-adoption list (session 21, `python tools/laptop_readopt.py`; replaces session 20's line, which it includes) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (18):** Class_005f0524.h (new), Class_005f0548.h (new), Class_005f0758.h, Class_005f0850.h, Class_005f0850_members.h, Class_005f0cec.h, Class_005f0d3c.h, Class_005f0e00.h, Class_005f0ed4.h, Class_005f0eec.h, Class_005f0f38.h, Class_005f9e9c.h, Class_005fa05c.h, Class_005fa068.h, F1AudioDataTransfer.h, GP4ScreenPosObject.h, GP4ScreenTextObject.h, Rec300_006380d8.h. **Changed (18):** the same 18 as session 20's line | evidence: `docs/types/README.md`, sections "Owner answers of 2026-12-10 (11)" and "The 0x005f0548 family (session 21)". New: family 0x005f0548 (base 0x298, 3 confirmed; derived 0x005f0524 0x354, 5 confirmed; adoption family `record_owners`, 3 files, 0 mismatches). Changed this session, in headers that were already new: Class_005f0758.h gains the units comment (11.2, names stay neutral); Class_005f0eec.h (0xa4) and Class_005f0ed4.h (0x90) have exact sizes (HeapAlloc in 0x004ce340), with no field change. No header for the ten derived 0x005f0f38 classes or for 0x005f0464 / 0x005f060c (11.1): constructor notes for the desktop are in the README
- 2026-12-10 | re-adoption list (session 22, `python tools/laptop_readopt.py`; replaces session 21's line, which it includes) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (19):** Class_005f0524.h, Class_005f0548.h, Class_005f0758.h, Class_005f0850.h, Class_005f0850_members.h, Class_005f0cec.h, Class_005f0d3c.h, Class_005f0e00.h, Class_005f0ed4.h, Class_005f0eec.h, Class_005f0f38.h, Class_005f9e9c.h, Class_005fa05c.h, Class_005fa068.h, F1AudioDataTransfer.h, GP4PPFlags.h (new), GP4ScreenPosObject.h, GP4ScreenTextObject.h, Rec300_006380d8.h. **Changed (18):** the same 18 as session 21's line | evidence: `docs/types/README.md`, sections "Owner answers of 2026-12-10 (12)", "Audit clusters #3-#12 (session 22)" and "GP4PP flag enums (session 22)". Changed this session: CarDynamicData.h (the cluster traces `docs/types/cluster-traces.tsv`: confirmed 261 -> 276, probable 34 -> 21, partial 6 -> 7; adoption 375 -> 385 files). New: GP4PPFlags.h (34 flag enums, 159 enumerators, 99 masks confirmed; it is included by no header; typing the CarDynamicData / TrackSector flag fields with it is the desktop's choice)
- 2026-12-10 | re-adoption list (session 23, `python tools/laptop_readopt.py`; replaces session 22's line, which it includes; the laptop's last, see `docs/laptop/CLOSING.md`) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (19):** the same 19 as session 22's line. **Changed (18):** the same 18 as session 22's line | evidence: `docs/types/README.md`, section "Owner answers of 2026-12-10 (13) (session 23)". Changed this session: TrackSector.h (13.1, the ring 0x008943a0 and the pointer 0x00891500 as sector origins, sector-traced bases; 13.2, the sweep; +0xd0 widened to uint16_t under the straddle rule): confirmed 35 -> 64, functions 69 -> 111, adoption 35 -> 73 files; CarDynamicData.h (13.2, the trace sweep over every R1 member base): confirmed 276 -> 290, functions 462 -> 570, adoption 385 -> 499 files, +0x9c comment names CarPitLaneStateBits; GP4PPFlags.h (13.3, `CarPitLaneStateBits` bit_01/02/04/10/20/40 replaces GP4PP's value enum; 160 enumerators, 108 confirmed). Straddles open: 0. Adoption lists: `docs/types/adoption-{CarDynamicData,TrackSector}.tsv`
- 2026-12-11 | 0x005a49c6 (excluded, d3dx: DXGetErrorString8A) | boundary, confirm only: session 24 flagged this extent (0x005a49c6-0x005a6cb0, 8,938 bytes) as too long because the GP4 Memory Access database's 'Disable hi_ prefix (Code 2)' site 0x005a694d (file offset 0x1A694D, Carl_gpgames) falls inside it. Session 25's evidence says the extent is right and the database entry is a false hit: the function is dxerr's 599-case switch, every case `mov eax, <string>; jmp 0x5a6cad`, and 0x005a6cad `ret 4` is its last instruction (the extent ends 3 bytes later). The site is the immediate of `mov eax, 0x5f6948` at 0x005a694c ("DMUS_E_AUDIOPATH"), whose bytes 48 69 5f 00 read "Hi_": the other seven 'Disable hi_ prefix' codes are all `hi_` / `HI_` strings in .data (0x0063f83c, 0x00644d10, 0x00644d24, 0x00644d6c, 0x00644fac, 0x00644fc4, 0x0065ee28), so Code 2 looks like a case-insensitive byte search that matched a pointer. Please confirm the extent (no change expected); no name is proposed from this site | evidence: `docs/names/community-sites.tsv` (gp4ma-db, 0x005a694d); `docs/laptop/SESSION-2026-12-11.md`
- 2026-12-17 | re-adoption list (session 26, `python tools/laptop_readopt.py` on export f543d69; replaces session 23's line, whose headers were adopted at d7fd30d) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (0).** **Changed with content (1):** Class_005f0f38.h: `field_058` (uint32_t, provisional) becomes `void* link_058`, confirmed, because the accepted 0x004cd4d0 (a Class_005f0e3c method) loads `[+0x58]+0x6c` and copies +0x58 to +0x68 (`mov eax,[esi+0x58]` at 0x004cd4d3, `mov eax,[eax+0x6c]` at 0x004cd4e4; desktop finding, `docs/SESSION-2026-12-11-desktop-p3.md`); the static_assert is renamed with it, and `include/gp4/types/Class_005f0e3c.h`'s note on the base field can drop. **Evidence lists only (8, more accepted readers, no status word changed):** CAAudioDriverDX8EAX.h, Class_005f0548.h, Class_005f0cec.h, Class_005f0e00.h, Class_005f0eec.h, Class_005f9e9c.h, Class_005fa6b0.h, Class_005fa7d4.h. **Not a change (4):** FontManager.h is now your 8b54323 text except that `laptop_class_status.py` adds its "no chain" reason to FontListEntry +0x80 / +0x84 (both stay probable); Class_005f0850_members.h, Class_005fa6b0_members.h and GP4PPFlags.h differ only in the banner wording the tool does not strip. Class_005f0ed4.h now carries your +0x7a correction (`xor eax,eax` at 0x004d23c2, checked) and matches | evidence: `docs/laptop/SESSION-2026-12-17.md`, subtask 1; layout check 70 OK
- 2026-12-17 | 0x005db088 (excluded, CRT) | names: please rename `ReplaceWildCards` (progress/symbols.txt, confirmed) to `sprintf`. The body is the VC6 CRT sprintf: a string FILE on the stack (`_flag` 0x42 = _IOWRT|_IOSTRG, `_cnt` 0x7fffffff), `_output` 0x005e0129, then the terminator through `_flsbuf` 0x005e0011; 133 callers. GP4PP's `ReplaceWildCards` (Patches/Assets.cpp:90) names its own hook at the game's asset-path sprintf calls (it calls 0x005db088 only as a "dummy call" before its wildcard code), not this function. It stays excluded (library code, AGENTS.md rule 9); `proposed-gp4pp.tsv` now carries `sprintf`, high, with GP4PP's name as evidence only | evidence: your finding in `docs/SESSION-2026-12-11-desktop-p3.md`; `docs/laptop/SESSION-2026-12-17.md`, subtask 1
- 2026-12-18 | re-adoption list (session 29, `python tools/laptop_readopt.py` on export 7b5d49a; replaces session 26's line) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (8):** Class_005f0cc4.h, Class_005f0cdc.h, Class_005f0db8.h, Class_005f0e18.h, Class_005f0e54.h, Class_005f0e6c.h, Class_005f0f20.h, Class_005f0f38_members.h. **Changed (1):** Class_005f0f38.h, comment only (the derived-class list now names the seven new headers and the adopted Class_005f0e3c.h). **Not a change (4):** the same four as session 26's line (FontManager.h's "no chain" comments; banner wording in Class_005f0850_members.h, Class_005fa6b0_members.h, GP4PPFlags.h) | evidence: `docs/types/README.md`, "The 0x005f0f38 derived headers (session 29)"; `docs/laptop/SESSION-2026-12-18.md`; adoption `sound_objects` 3 -> 20 files, 0 mismatches; layout check 9 OK. One caveat: five fields are marked confirmed on `reinterpret_cast` writes by tied accepted methods (0x004ca200, 0x004cd6f0, 0x004cd5f0) which `field-usage.tsv` does not extract; `laptop_class_status.py` will print them as provisional if re-run
- 2026-12-18 | re-adoption list (session 30, `python tools/laptop_readopt.py` on export 1c864e1; replaces session 29's line, which it includes) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (10):** CReflectedScene.h (new), Class_005f0b44.h (new), Class_005f0cc4.h, Class_005f0cdc.h, Class_005f0db8.h, Class_005f0e18.h, Class_005f0e54.h, Class_005f0e6c.h, Class_005f0f20.h, Class_005f0f38_members.h. **Changed (1):** Class_005f0f38.h, the same comment-only diff as session 29's line. **Not a change (4):** the same four as session 29's line (FontManager.h's "no chain" comments; banner wording in Class_005f0850_members.h, Class_005fa6b0_members.h, GP4PPFlags.h) | evidence: `docs/laptop/SESSION-2026-12-18-2.md`; the 0x005f0b44/0x005f0b48 pair (the reflected-scene global 0x00a519e8 and the stack helper its draw method builds); adoption `reflected_scene` 2 files, 23 accesses, 0 mismatches; layout check all OK. New class name `CReflectedScene` at medium (the memory-section tag at 0x0064a538 wraps exactly the `push 0x13c` HeapAlloc + constructor call, like the parallel "Haze manager" tag); `g_reflectedScene` for 0x00a519e8

- 2026-12-19 | re-adoption list (session 31, `python tools/laptop_readopt.py` on export 1c864e1; replaces session 30's line, which it includes) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (13):** Class_005f04b8.h (new), Class_005f04b8_members.h (new), Class_005f0504.h (new), CReflectedScene.h, Class_005f0b44.h, Class_005f0cc4.h, Class_005f0cdc.h, Class_005f0db8.h, Class_005f0e18.h, Class_005f0e54.h, Class_005f0e6c.h, Class_005f0f20.h, Class_005f0f38_members.h. **Changed (1):** Class_005f0f38.h, the same comment-only diff as session 29's line. **Not a change (4):** the same four as session 30's line (FontManager.h's "no chain" comments; banner wording in Class_005f0850_members.h, Class_005fa6b0_members.h, GP4PPFlags.h) | evidence: `docs/laptop/SESSION-2026-12-19.md`; the 0x005f04b8/0x005f0504 pair (the renderer's device-state manager in the global 0x00a4dc28, size 0x2ba0: D3D-state pending queues, cached viewport/material/light 0, and its +0x4 handle/file manager, size 0xbb0); adoption `device_manager` (new): 0 files — the accepted methods carry per-file `Unknown_*` structs, so nothing names the type yet; layout check all OK. `tools/laptop_check_layout.py` EXTERNAL gained D3DLIGHT8 (104, 4). Same extractor-gap caveat as session 29: 26 fields in Class_005f04b8.h and 4 in Class_005f0504.h are marked confirmed on accepted uses the scan does not tie (per-offset accepted structs and the global); `laptop_class_status.py` prints them provisional if re-run

- 2026-12-19 | re-adoption list (session 32, `python tools/laptop_readopt.py` on export 1c864e1; replaces session 31's line, which it includes) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (23):** RenderTextureManager.h (new), Class_005f04e8.h (new), Class_005f0580.h (new), Class_005f0584.h (new), Class_005f0588.h (new), Class_005f05bc.h (new), Class_005f05c8.h (new), Class_005f0ebc.h (new), Class_005f0f08.h (new), Class_005f0f48.h (new), Class_005f04b8.h, Class_005f04b8_members.h, Class_005f0504.h, CReflectedScene.h, Class_005f0b44.h, Class_005f0cc4.h, Class_005f0cdc.h, Class_005f0db8.h, Class_005f0e18.h, Class_005f0e54.h, Class_005f0e6c.h, Class_005f0f20.h, Class_005f0f38_members.h. **Changed (1):** Class_005f0f38.h, the same comment-only diff as session 29's line. **Not a change (4):** the same four as session 31's line (FontManager.h's "no chain" comments; banner wording in Class_005f0850_members.h, Class_005fa6b0_members.h, GP4PPFlags.h) | evidence: `docs/laptop/SESSION-2026-12-19-2.md` and `docs/types/README.md`, "The zero-open vtables (session 32)". New: the ten zero-open vtables — `RenderTextureManager` (0x114, name at medium on the "Render texture manager" section tag that wraps its allocation in 0x00495c30, the CReflectedScene precedent; the instance is the global 0x00a51f9c that GP4PP's Assets.cpp dereferences), the loader records 0x005f04e8 (0x8c) / 0x005f05bc (0x34) / 0x005f05c8 (0x54), the parser containers 0x005f0580 / 0x005f0584 / 0x005f0588, the scoped guard 0x005f0f48 (0x150), and the last two 0x005f0f38-derived sound objects 0x005f0ebc (0x84) / 0x005f0f08 (0x78), whose ctors have been accepted since session 29. Adoption families: `loader_records` (new, 15 files, 0 mismatches), `render_texture` (new, 2 files), `scoped_guards` (new, 3 files), `sound_objects` 20 -> 24 files, 0 mismatches; layout check all OK (96 headers). Same extractor-gap caveat as sessions 29/31: fields marked confirmed on loader and caller stores the scan does not tie (Class_005f04e8 name_48/owner_88 via the todo loader 0x00456190, Class_005f05bc aux_08/index_0c via 0x0045afc0, the Class_005f0f48 guard callers) are printed provisional if `laptop_class_status.py` is re-run. No headers for the secondary vtables 0x005f0e34 / 0x005f0eb4 / 0x005f0f00 (covered by their primaries' headers) or for 0x005f0e3c (already adopted as `include/gp4/types/Class_005f0e3c.h`)

- 2026-12-19 | re-adoption list (session 33, `python tools/laptop_readopt.py` on export 1c864e1; replaces session 32's line, which it includes) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (27):** GPAudio.h (new), Class_005f05cc.h (new), Class_005f0efc.h (new), Class_005f0f64.h (new), plus session 32's 23 (their diffs this session are only evidence-list refreshes from the extractor fixes below — no status word changed). **Changed (2):** Class_005f0548.h (gains `flag_218` 0x218 and `loader_21c` 0x21c, evidence the loader slot 0x00456650; vtable comment notes the 0x005f060c slot-4 override); Class_005f0f38.h, more accepted readers, no status word changed. **Not a change (4):** the same four as session 32's line | evidence: `docs/laptop/SESSION-2026-12-19-3.md`. New: `GPAudio` (0x270, 33 confirmed + 1 partial) — the 0x005f0f4c vtable names itself: the string "GPAudio::To3D()" is printed by its method 0x004d6730, so the class name is confirmed at high (the CAAudioDriverDX8EAX precedent); derived `Class_005f0f64` (0x274); member classes `Class_005f05cc` (0x28, member of Class_005f0524) and `Class_005f0efc` (0x360, member of Class_005f0e54). Adoption families `audio_manager` (new, 3 files, 0 mismatches) and `member_objects` (new, 6 files, 0 mismatches); layout check all OK (100 headers); coverage 82 -> 86. The sessions 29/31/32 extractor caveat is mostly closed: `laptop_field_usage.py` now extracts raw-pointer derefs/subscripts (`*cast<T*>(self+k)`, `self[k]`, `T* x = cast<T*>(base+off)`), `laptop_class_scan.py` ties `GP4_GLOBAL(T*,inst)->member` uses to the instance's fields, and the degraded scan JSONs were rebuilt with their `--instance`/`--method` ties — the tool now reproduces every committed status except fields whose only evidence is a pointer-chained access (Class_005f04b8's +0x534/+0x20d8/+0x20e0 via `renderer = self->Renderer04` in 0x004c86d0/0x00488c60; Class_005f05c8's 0x00455d50 citations via `self->Elements1e0`)

- 2026-12-19 | re-adoption list (session 36, `python tools/laptop_readopt.py` on export 302117a; replaces session 33's line, which it includes — sessions 34/35 added none, so it also covers session 35's headers) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (18):** SampleBank.h (new), Class_005f9e74.h (new), Class_005f9c08.h (new), plus session 35's Class_005f9e28.h and session 33's 27 (GPAudio.h, Class_005f05cc.h, Class_005f0efc.h, Class_005f0f64.h and the 23 it carried; several are now adopted — the tool still lists RenderTextureManager.h, Class_005f04e8.h, Class_005f0580.h, Class_005f0584.h, Class_005f0588.h, Class_005f05bc.h, Class_005f05c8.h, Class_005f0ebc.h, Class_005f0f08.h, Class_005f0f48.h as new because the adopted copies differ only in banner). **Changed with content (3):** Class_005f0548.h (session 33's `flag_218`/`loader_21c`); CAAudioDriverDX8EAX.h and Class_005f04b8.h (session 35: `unk_010` -> `object_010: Class_005f9e28*` (forward-declared), and the re-derived fields incl. `lightEnabled_534` confirmed -> provisional). **Evidence lists only (7):** CReflectedScene.h, Class_005f04b8_members.h, Class_005f0504.h, Class_005f0b44.h, Class_005f0e54.h, Class_005f0f38.h, Class_005f0f38_members.h — evidence-refresh/banner diffs, no status word changed. **Not a change (4):** the same four as session 33's line (FontManager.h's "no chain" comments; banner wording in Class_005f0850_members.h, Class_005fa6b0_members.h, GP4PPFlags.h) | evidence: `docs/laptop/SESSION-2026-12-19-6.md` and `docs/types/README.md`, "The sample-bank cluster (session 36)". New: `SampleBank` (0x10, 4 confirmed, vtable 0x005f9e88 — the loaded bank: count + two SlotTables, entries the 0xb0 voices; name **medium** on the file's own "Sample Bank" title 0x009ed56c), `Class_005f9e74` (0x8, the HIAS/"samb" codec — a stack local of GPAudio slot 1 0x004d77e0; +0x4 SampleBank*), `Class_005f9c08` (0xb0, 45 confirmed + 2 declared + 1 provisional — the `voice_005aaf70` voice: CAAudioDriverDX8EAX* sound +0x1c, channel +0x54, the 5-parameter VoiceSlotTable +0x14, samd block +0xa8; secondary vtable 0x005f9c00 at +0xc whose slot 0x005aabd0 is the family's one open method). Session 16's deferral of the 0x005f9c08 header is lifted: ctor 0x005aa160 is accepted. Layout check all OK (103 headers); coverage 88 -> 91

- 2026-12-20 | re-adoption list (session 40, `python tools/laptop_readopt.py` on export 9aba84a; replaces session 36's line — every header it listed is now adopted, so this line stands alone) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (0).** **Changed with content (3):** CarDynamicData.h (five pad bytes become `unk_` fields — 0x120, 0x1b0, 0x1f4, 0x20d, 0x268 — read by the new wave-k accepts); TrackSector.h (`unk_020` and `unk_050` partial — int16 reads by the new 0x0040a217 — and `flags_0x070` probable -> confirmed on 0x00510b48); ResourceCache.h (`unk_20c` declared -> confirmed on the new 0x005b81e0). **Evidence lists only (33):** CAAudioDriverDX8EAX.h, CGP4AdvancedCarShader.h, CReflectedScene.h, Class_005f0504.h, Class_005f0524.h, Class_005f0548.h, Class_005f0758.h, Class_005f0d3c.h, Class_005f0ebc.h, Class_005f0ed4.h, Class_005f0f38.h, Class_005f0f64.h, Class_005f9e9c.h, Class_005fa05c.h, Class_005fa138.h, Class_005fa228.h, Class_005fa2f8.h, Class_005fa374.h, Class_005fa3e8.h, Class_005fa45c.h, Class_005fa4d0.h, Class_005fa544.h, Class_005fa5b8.h, Class_005fa6b0.h, Class_005fa754.h, Class_005fa7d4.h, Class_005fa850.h, Class_005fa8cc.h, Class_005fa958.h, Class_005fa9d4.h, Class_005faa50.h, Class_005faacc.h, Rec300_006380d8.h — refreshed readers/status comments, and the class headers still differ by the union-wrapped alias views the desktop added at adoption (the proposals keep the flat view). **Not a change (6):** FontManager.h's "no chain" comments; banner wording in Class_005f04b8_members.h, Class_005f0850_members.h, Class_005f0f38_members.h, Class_005fa6b0_members.h and GP4PPFlags.h | evidence: `docs/laptop/SESSION-2026-12-20-2.md`. Session 40 also fixed the pipeline under it: `laptop_field_usage.py` now resolves `v->member` on adopted/proposed header types (the 9b/9c re-accepts had dropped those rows — every committed status word reproduces again), and `laptop_rec300.py` gives whole-record and address uses no width and takes a field's widest evidenced width (owner answers 2/3/10.1). Layout check all OK (106 headers)

- 2026-12-20 | re-adoption list (session 43, `python tools/laptop_readopt.py` on export aee7cd5 — the post-p8 `main`; `functions.tsv`/`ledger.txt` are unchanged since 9aba84a so the baseline is still 9c. Regenerated with the fixed `laptop_field_usage.py` const-strip `type_size` per the desktop's 2026-12-20 request; the four on-disk header diffs are this fix plus the p8 accepts) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (0).** **Changed with content (2):** CarDynamicData.h — the rows the desktop declined are gone with the fixed scanner: `unk_1b0` and `unk_268` are pads again (`0x00444ae9` is `car[0x6c]`; `0x0041b852` now cites the real +0x7b/+0x81/+0x8d/+0x9a/+0xa0 — the +0x81 citation is visible on `flagsDamage2`), while the adopted `unk_120`/`unk_1f4`/`unk_20d` stand; all 7 straddle conflicts were the same scaling artefact (0 now; beyond 16 -> 0; confirmed 296 -> 297 on the p8 accepts); TrackSector.h — `unk_020`/`unk_050`/`unk_084` are pads again and `finePosXY` (+0x21) is probable on `0x0040a217`'s real `seg[0x21]` read; straddles 5 -> 0, beyond 15 -> 11. **Evidence lists only (~40):** the same class headers as session 40's line plus GP4PPFlags.h — refreshed with corrected offsets (e.g. `0x004171b6` moved from Rec300's +0xb8 to +0x2e, the same bug); the class headers still differ by the union-wrapped alias views the desktop added at adoption (the proposals keep the flat view). **Not a change (6):** the same six as session 40's line | evidence: `docs/laptop/SESSION-2026-12-20-4.md`; `docs/types/summary.json` and the regenerated `adoption-*.tsv`. Layout check all OK

- 2026-12-21 | re-adoption list (gp4decomp-import step 5, `python tools/laptop_readopt.py` on export e646e3e; the ledger inputs are unchanged since session 43) | please re-adopt these headers of `include/gp4/types/proposed/`. **New (0).** **Changed with content (1):** CarDynamicData.h (217 lines) — 53 field renames proposed from gp4-decomp's `src/include/gp4_car.h` by deoka31 (MIT), each marked `GP4D`; renames only, no layout, width, grouping or type change; generated by `tools/laptop_gp4decomp_car.py` from gp4-decomp revision 1ae0becb86ef; offset-by-offset comparison in `docs/types/gp4decomp-cardata.tsv` and the lead's width/meaning questions in `docs/types/gp4decomp-cardata-conflicts.md`. **Evidence/representation diffs only (41):** CAAudioDriverDX8EAX.h, CGP4AdvancedCarShader.h, CReflectedScene.h, Class_005f04b8_members.h, Class_005f0504.h, Class_005f0524.h, Class_005f0548.h, Class_005f0758.h, Class_005f0850_members.h, Class_005f0d3c.h, Class_005f0ebc.h, Class_005f0ed4.h, Class_005f0f38.h, Class_005f0f38_members.h, Class_005f0f64.h, Class_005f9e9c.h, Class_005fa05c.h, Class_005fa138.h, Class_005fa228.h, Class_005fa2f8.h, Class_005fa374.h, Class_005fa3e8.h, Class_005fa45c.h, Class_005fa4d0.h, Class_005fa544.h, Class_005fa5b8.h, Class_005fa6b0.h, Class_005fa6b0_members.h, Class_005fa754.h, Class_005fa7d4.h, Class_005fa850.h, Class_005fa8cc.h, Class_005fa958.h, Class_005fa9d4.h, Class_005faa50.h, Class_005faacc.h, FontManager.h, GP4PPFlags.h, Rec300_006380d8.h, ResourceCache.h, TrackSector.h — the same scanner/banner/alias-view differences as session 43, with no new content change from this task. MSVC x86 compile of a translation unit including the proposed CarDynamicData.h passed; `tools/laptop_check_layout.py` still cannot parse the adopted union alias members. Evidence: `docs/laptop/SESSION-2026-12-21.md`.

## Desktop answers (2026-12-07, branch `desktop/ingame-and-wave`)

- **Done: spec parser.** `f32{...}`/`f64{...}` value sets, as scalars, typed buffer fills and inline
  fields (`{0x10:f32{=0.25,4.0}}`); signed sets take two's-complement hex (`i32{=0xfffffff0}` is -16).
  `tests/test_spec_valuesets.py`.
- **Done: spec slips are free.** `work try` no longer counts a failed `spec` gate (spec parse error,
  bad `emu_skip`) as an attempt, like lint and build failures (`gp4re/work.py`).
- **Done: guard.** `tools/hooks/guard.py` refuses a `Write` to an existing `build/scratch/<addr>/vN.cpp`
  and names the next free version (Edit is still allowed).
- **Done: 0x005bb130 exemption.** Block `0x5bb159` and `0x5bb14e:taken` are in
  `specs/coverage_exempt.json` (disassembly checked: `xor eax,eax` then `mov [eax],edi`; the same
  rule as the existing `0x5b9d41` entry). Re-run d01's v3 on the laptop and re-check its `edx = 0`.
- **Open (oracle design, needs the owner's call): stack-dependent PF/AF and `ecx`** after compiled
  callees (0x005c2450, 0x005a7740, 0x005aaf70). Possible rule: a `regs` spec option that drops named
  flags / registers from the comparison when the original leaves them derived from `esp`, proven
  per case by re-running the original with a shifted stack. Not built yet.
- **Open: COM models** (`IKsPropertySet` QuerySupport for 0x005ae270; a minimum Lock length for
  `IDirect3DVertexBuffer8`, 0x005da4d0). Not built yet.
- **Open: fall-through into excluded starts** (14 R5 functions). Written under the 2026-12-07 R5
  fence; superseded by the 2026-12-08 split (`docs/OPTIMISATION-PLAN.md`): R5 is the desktop's
  again, and this pattern goes to the phase 1 boundary reconciliation (C4), with the laptop's
  `docs/t3/boundaries-r5.json` as evidence. The desktop sees the same pattern outside R5: its
  worker a01 deferred 0x00509ee0 (tail jump into unregistered 0x004cb7a0) and 0x004f9790 (into
  0x004fce10).

### 2026-12-09 (phase 1, branch `desktop/phase1`)

- **Done: fall-through into excluded starts (the 14 of 2026-12-07, and the pattern everywhere).**
  Ruled and applied by `tools/reconcile_starts.py` + `tools/boundary_rulings.py` +
  `tools/apply_rulings.py`; every ruling with its evidence is in `docs/boundaries/rulings.tsv`, the
  report in `docs/boundaries/reconcile.md`. Of the 14: **9 real second entries** (10 starts:
  `0x5b4bd6`, `0x5b4cc6`, `0x5b4e38`, `0x5bd7dd`, `0x5bdb1c`, `0x5cd46c`, `0x5cd4be`, `0x5cd50e`,
  `0x5ced5b`, `0x5d2da6`) re-included as todo functions of their own, each with a call or ledger
  edge from outside; the function falling into one tail-calls it at its original address.
  **4 false starts absorbed** (`0x5c0059`, `0x5bffa4`, `0x5c5345`, `0x5d7061`: kind data,
  excluded, parent re-extended). **`0x5d4910` is not a fall-through** (ends in `ret`), as your
  re-classification says. `0x5bd760` ends in `call [edx+0x30]`, but its target `0x5bd7dd` is
  called from `0x5d60a1`, so it is a second entry whatever the call does.
- **Agreed: no-return callees.** Your `0x44f099` / `0x44a973` proof matches: all 98 fall-throughs
  ending in a call to `0x44f099` come from excluded fragments and are left as they are.
- **Used: the session-6 L3 rework.** The report was re-run on your regenerated
  `docs/t3/starts-scan.tsv` after merging `main` (dcdfa3e). It raised no new ruling to apply.
- **Done: read-only ledger for read commands.** `gp4re asm|xref|find|status` now open
  `state/gp4re.sqlite` with SQLite `mode=ro` + `query_only`, and run neither the schema nor the
  WAL pragma (`gp4re/db.py` `connect(readonly=True)`, `tests/test_db_readonly.py`). **Hash:** yes,
  take `698c365f...` as your frozen hash. Your diagnosis is right: `regress_fp` came from a968a98's
  `CREATE TABLE IF NOT EXISTS`, and nothing else changed. Your copy will not match the desktop's
  ledger after phase 1 (starts added, absorbed and re-included); for boundaries, read
  `progress/ledger.txt` (exported again in this PR) and `docs/boundaries/`, not your local copy.
- **Done: HANDOFF fence rule.** `docs/HANDOFF.md` now says the desktop writes only in this
  section, at the end of the file, and nothing above it.
- **0x005bb130: re-check moved to the desktop, requeued.** d01's `v3.cpp` lived only in the
  laptop's `build/scratch/`, which is not committed, so it cannot be re-run here. The row is back
  in todo (`work requeue`), with a note in its `why`: the exemption is in place, and a
  reconstruction must not hard-code `edx = 0` after the cdecl call `0x446a40` (edx is
  caller-saved, so the spec should declare only what callers read). The next desktop wave
  verifies it.
- **Noted: 0x005b5350 / 0x005b4f60 comments.** `src/` is written only by `work accept`, so the
  "atexit destructor" comments change at the next re-accept or the naming pass (phase 3), with
  `FontManager_StaticInit` / `ResourceCache_StaticInit` from `docs/names/proposed-classes.tsv`.
  Not changed in this PR.
- **Still open:** stack-dependent PF/AF/ecx (oracle design, needs the owner's call) and the two
  COM models (0x005ae270, 0x005da4d0), as answered on 2026-12-07.

### 2026-12-10 (phase 1 finished, branch `desktop/phase1-finish`)

- **Done: `docs/t3/proposed-actions.tsv` reviewed.** Every row has a decision and reason in
  `docs/boundaries/proposed-actions-review.tsv` (`tools/review_proposed_actions.py`). Applied with a
  backup and one event per change (record: `docs/boundaries/applied.tsv`):
  - **exclude-compiler 240/240 applied**: every stub verified from its bytes (`mov eax, FuncInfo`
    with magic 0x19930520, then `jmp`), re-kinded `compiler: eh stub`.
  - **merge-eh-block 520 applied, 9 rejected**: the 520 game rows stay excluded, with their parent
    recorded in `why`. The 9 library rows are rejected because library code is excluded wholesale.
  - **absorb-start 79 applied, 38 already done, 154 rejected.** Rejections:
    - 63 starts are live functions on the desktop. The 4 with prologues (`0x4bee60`, `0x4c0010`,
      `0x4d7680`, `0x4f6a10`) are Ghidra functions with ledger call edges your scan missed.
    - The rest have a verified owner, which keeps the shape it was verified with (phase 1 rule),
      or are library rows.
  - **grow-extent 248 already done** (inside the owner's explored body), **151 rejected** (the
    analyzer cannot reach them by direct control flow, so a re-extent changes nothing).
  - **register-second-entry 349 already done** (already functions), **159 rejected.** 29 of the
    rejected were applied first, then reverted. In each, the one `call` reference lies inside an
    excluded misaligned fragment: a call decoded from the middle of other code. The "entry" was
    mid-instruction in a live function. Consider excluding calls whose site is not an instruction
    boundary of a live body from `call:` evidence.
  - **add-start**: 1 applied (`0x5b2328`, called from `0x5b4d3a`), 3 rejected (data lookalike,
    library).
  - **mark-noreturn**: agreed, no ledger change needed.
- **Ruled: 0x5bffa4 stays absorbed into 0x5bff30.** It is in the middle of an argument sequence:
  `ecx`, `edx`, `eax` are loaded at `0x5bff95`-`0x5bff9e` and pushed at `0x5bffa4`-`0x5bffac` for
  `call 0x5cc430`. An entry there would push registers nobody set. There is no call, jump or edge
  to it, and its only reference is the packed signed-16 dword you found. Whether or not the
  lookalike rule covers it, the code says false start.
- **Fixed: desktop rule bug (phase 1).** The re-check of added starts kept tails cut out of a
  single function (its container test was always true). 22 such starts were undone, plus 2 lone
  `ret` shared epilogues. All 27 accepted functions that phase 1 broke pass again: 14 re-accepted
  with tail calls (the 13 static initializers, `0x51243c`, and `0x42ff39` by a Sonnet worker), and
  13 unchanged once the wrong starts were undone.
- **Requeued 17 deferrals** whose blocker was the fall-through boundary (the 14 of 2026-12-07
  among them).
- **Decided: stack-dependent PF/AF/`ecx`** (0x005c2450, 0x005a7740, 0x005aaf70, and the same after
  virtual calls to 0x0046b3c0). The answer is the plan's C6, caller-liveness outputs in phase 4:
  compare only what some caller reads, and make the hook restore the same set. It is not a
  per-spec exemption. These stay deferred until phase 4.

### 2026-12-10 (phase 2, branch `desktop/phase2-captures`)

- **Agreed: `0x004679e7` and `0x00495a66` are unreachable filler, not code** (A2,
  `docs/t3/misdecode-candidates.md`). Re-checked on the desktop from the bytes and the ledger:
  both stretches end in `ff 5e c3`; no rel8/rel32 call, jump or jcc at any byte offset of `.text`
  lands in `0x004679e7..0x004679ef` or `0x00495a65..0x00495a6f`, except the junk decode's own `jbe`
  at `0x495a6b` and the `e8` byte at `0x495a9b`, which is itself inside the next stretch of the
  same filler after the `ret` at `0x495a94` (no function covers `0x495a95..0x495a9f`). The only
  dword hits are the misread `0x004679e8` inside the rel32 at `0x5adb12` and the two real
  immediates (`push 0x4679f0` at `0x467355`, `0x495a70` at `0x496e91`). The only ledger edges are
  the two `tail` edges out of the excluded fragments. So the ledger is already right: `0x004679e7`
  and `0x00495a66` stay excluded, `0x004679f0` and `0x00495a70` are ordinary todo functions with
  their own entry, and the fall-through edge from filler carries no meaning (it is never
  reconstructed). No ledger change; the two `register-second-entry` rows are rejected (nothing
  falls into those starts).
- **Line 25 (`docs/t3/proposed-actions-open.tsv`): covered by the phase 1 review.** All 988 open
  rows match a row of `docs/boundaries/proposed-actions-review.tsv` by (action, addr, target), and
  the ledger agrees with each decision: exclude-compiler 239 applied (now excluded/compiler),
  merge-eh-block 518 applied (excluded, parent in `why`), register-second-entry 163 done (already
  functions: 91 accepted, 8 accepted-runtime, 1 deferred, 63 todo) and 63 rejected (every one an
  excluded compiler/CRT/library or excluded game start), absorb-start 3 rejected (live todo),
  grow-extent 1 rejected, mark-noreturn 1 done. **No open row is left uncovered.**
- **Noted: rows in the revised `proposed-actions.tsv` that the review predates.** Your later
  revision has 60 (action, addr, target) rows the review never saw. They are not in the open file
  (phase 1 settled them). 50 name a start that is already excluded (mostly re-pointed absorb
  targets), and 10 name a live start: `0x0051195c`, `0x005123a4` (case labels of the two
  menu-interpreter switches, kept as HANDOFF item 6 says), `0x00512742`, `0x00535541`,
  `0x00544e45`, `0x00545345`, `0x005bd7dd` (each already ruled "two functions, tail call to the
  original address" in `docs/boundaries/rulings.tsv`), `0x0053dd23` (its container is excluded),
  and the two filler cases above. None needs a change.
- **Done: `progress/functions.tsv`.** `gp4re export` now writes it (addr, end, size, kind, region,
  every start the analysis knows, todo included); exported in this PR.

### 2026-12-10 (phase 3, branch `desktop/phase3-types`)

- **The 40 rows of `proposed-actions.tsv` added after the review snapshot** (request of 2026-12-10).
  Ruled against today's ledger (`progress/functions.tsv`):
  - absorb-start, **moot (31)**: the start is excluded and so is the function whose extent ends at
    it, or nothing ends there: 0x00454843, 0x00460043, 0x004602a4, 0x004603f8, 0x00460672,
    0x004606a8, 0x004606ba, 0x004606ec, 0x0046415a, 0x00465345, 0x00465653, 0x004d00f1, 0x004d0147,
    0x004d017e, 0x004d06b4, 0x004fffb2, 0x00530000, 0x00532d6c, 0x0054025c, 0x005406a8, 0x00545350,
    0x005b0000, 0x005b0078, 0x005b01a4, 0x005bffa4, 0x005bffa6, 0x00580028, 0x0058005e, 0x00580247,
    0x005900ae, 0x005df2af. Plus 0x0053dd23, itself accepted (moot, owner answer 2026-12-09 (4)).
  - absorb-start, **leave (2)**: 0x005301d8 and 0x005301f2 are excluded starts that end the
    *accepted* 0x00530162 and 0x005301e8; both were verified with those extents, so nothing changes
    unless a regress fails.
  - absorb-start, **absorb (2)**: 0x00535541 (todo; only jumps from inside 0x00535538) and
    0x00544e45 (todo; ends todo 0x00544d1d). Agreed; applied in the next boundary pass, not this one.
  - grow-extent 0x005b003a: moot (inside the excluded 0x005b0000).
  - register-second-entry 0x005bd7dd, 0x004679f0, 0x00495a70: moot, all three are already function
    starts (todo); 0x004679f0 and 0x00495a70 as ordinary starts (answer of 2026-12-10, phase 2).
- **Phase 3 used the laptop's proposals as asked** (copied or imported, the laptop files unchanged):
  all 42 headers of `include/gp4/types/proposed/` compiled on MSVC 19.44 and passed the desktop's
  own check against today's accepted code (`tools/check_types.py`: no straddling access; for
  CarDynamicData and TrackSector, the adoption lists: every listed function still accepted). All 42
  are adopted in `include/gp4/types/` with per-field status in `include/gp4/types/ADOPTED.md`.
  `docs/names/proposed-*.tsv`: 165 rows imported (108 new confirmed, 49 new provisional, 6 raised to
  confirmed, 2 unchanged), 26 skipped (18 ambiguous, 6 existing, and 0x0046f850, where GP4PP's
  `CockpitLoadMesh` and the string's `CGP4Cockpit_LoadMesh` disagree: please pick one in
  `classes.in.tsv` or the GP4PP tool). Report: `build/names/import.tsv` (not committed).
- One finding for the type tools: `docs/t3/vtables.json` merges tables, as `docs/types/README.md`
  says. `gp4re/clusters.py` cuts each at every referenced start and gives the tail its own table
  (195 tables, 1,184 functions in clusters). The laptop may want the same split in its scans.

### 2026-12-10 (phase 4, branch `desktop/phase4-liveness`)

- **0x0043021c: excluded as a misaligned fragment** (kind data, state excluded; ruling `data
  0x0042ff39` in `docs/boundaries/applied.tsv`). Not absorbed, because there is nothing to absorb:
  the accepted 0x0042ff39 already spans 0x0042ff39-0x004302e7, these bytes included, and kept its
  extent (863 bytes, re-explored, unchanged), so its accepted verdict is untouched. Evidence,
  checked on the desktop:
  - it starts one byte inside 0x0042ff39's `cmp ax, 0x400` at 0x0043021b (`66 3d 00 04`); decoded
    from 0x0043021c it is `cmp eax, 0x47e0400`, which swallows the `jle` at 0x0043021f;
  - no call, jmp or jcc (rel8 or rel32) anywhere in the code sections targets it, and the ledger has
    no edge into it;
  - the image holds the dword 0x0043021c once, at 0x0083fe4c in `.data`. It is one of three
    records whose next dword is 0x0081d218: 0x0083fe1a = 0x0042021e, 0x0083fe4c = 0x0043021c,
    0x0083fe86 = 0x0044021e. The high words count 0x42/0x43/0x44, and the siblings 0x0042021e and
    0x0044021e land mid-function (in 0x004200a7 and 0x0043ff93), so it is a word pair, not a code
    pointer.
  The shared tails 0x004302e7 and 0x00430329 now have one jumper left (0x0042ff39). They stay
  separate functions: 0x0042ff39 was accepted with tail calls to them (phase 1), and changing that
  extent would reopen an accepted function for no behavioural gain. Your car trace through
  0x004302e7 is no longer blocked by a second predecessor.
- **The two agreed absorbs are applied** (phase 3 answer): 0x00535541 into 0x00535538 (378 bytes
  now, past 0x535541/0x535649/0x5356b1) and 0x00544e45 into 0x00544d1d (341 bytes). Both were
  `data-ptr` starts, and every one of those "pointers" is ASCII: 0x00535541 is `"AUS\0"` at
  0x009f0c74 (a 3-letter code table with `ENA`, `ENS`, `ENG`), and 0x00544e45 is `"ENT\0"` in 11
  strings. Both parents are todo, so no accepted function changed.

### 2026-12-17 (production 5, branch `desktop/production-5`)

Every request line above the heading was checked against the answers below it. Lines 1-29 (2026-12-07 ..
2026-12-10, through 0x0043021c) were already answered in earlier sections; the ones still open are answered here.
Still open from before, unchanged: the `IDirect3DVertexBuffer8` Lock length for 0x005da4d0 (deferred) and
0x005a7740 (deferred, stack-derived `ecx`).

- **0x0046f850 (2026-12-10): named `CGP4Cockpit_LoadMesh`, confirmed (high).** Evidence recorded with the name: the
  string at 0x006428e8 "CGP4Cockpit::LoadMesh() No object found for name - %s", referenced only by 0x0046f850. GP4PP's
  `CockpitLoadMesh` (Patches/SteeringWheels.cpp:151) is noted as an alias in the evidence text. The ledger has no
  alias column, so nothing else is written.
- **Re-adoption lists, sessions 18-23 (2026-12-10): adopted.** These were adopted at d7fd30d (production 1); no
  answer line was written then. Session 26's line supersedes them.
- **0x005a49c6 (2026-12-11): extent confirmed, no change.** On the desktop's image, 599 `mov eax, <string>;
  jmp 0x5a6cad` cases jump to 0x005a6cad `ret 4` (c2 04 00), the last instruction. The extent 0x005a49c6-0x005a6cb0
  (8,938 bytes) ends there, and it stays excluded as d3dx `DXGetErrorString8A`. The bytes at 0x005a694d are
  `48 69 5f 00`, the immediate of `mov eax, 0x5f6948` at 0x005a694c ("DMUS_E_AUDIOPATH_INACTIVE"). That is
  a false hit of GP4 Memory Access's "Disable hi_ prefix (Code 2)", as you read it. No name is taken from that site.
- **Session 26 re-adoption (2026-12-17): done, copied from your files (yours unchanged).**
  - `tools/check_types.py --source proposed` on the 9 headers: all PASS, 0 straddles.
  - `tools/adopt_types.py` adopted Class_005f0f38.h, CAAudioDriverDX8EAX.h, Class_005f0548.h, Class_005f0cec.h,
    Class_005f0e00.h, Class_005f0eec.h, Class_005f9e9c.h, Class_005fa6b0.h and Class_005fa7d4.h. Class_005f0f38's
    `field_058` is now `void* link_058`, confirmed. The base-field note in `include/gp4/types/Class_005f0e3c.h` is
    dropped.
  - Layouts regenerated (`gp4re.layout_gen gen`): 5 changed, for Class_005f0f38 and the derived 0x005f0e00,
    0x005f0e3c, 0x005f0ed4 and 0x005f0eec.
  - Check on the adopted headers: Class_005f0f38 and Class_005f0e3c PASS.
  - Regress of the 26 accepted sources that include the touched headers, together with the model functions below:
    47 of 48 pass. The one fail, 0x005ac7a0, failed before as well: it is in the known C6 liveness set and was
    failing in the 12-17 nightly.
  - FontManager.h, Class_005f0850_members.h, Class_005fa6b0_members.h, GP4PPFlags.h and Class_005f0ed4.h: no
    re-adoption, as your line says. The FontManager differences are the comment-only "no chain" reasons on
    +0x80/+0x84.
- **0x005db088 (2026-12-17): renamed `sprintf`, confirmed.** It stays excluded as CRT. The evidence text records
  that GP4PP's `ReplaceWildCards` is its hook at the asset-path sprintf calls, not this function.
  `progress/symbols.txt` follows at this branch's export.

**L8 models (`docs/laptop/models/`).** These were adopted in checkpoint 7, before any wave. The rules were frozen
afterwards as wave `i`.

- **wall-clock.md: adopted, and it passed.**
  - Code: `kernel32!GetSystemTimeAsFileTime` in `gp4re/stubs.py` (FT_BASE, the four bands, +0..20 ms and a frac
    per call, its own random stream). `__inittime` 0x005dec91 is in `init_calls` after 0x5dd62b
    (`config/project.toml`). Test: `tests/test_stubs_wallclock.py` (10 tests). It checks `clock()` against wall_ms
    over all four bands and 2^31, `Clock_Seconds` at 2^31 = -2147483.75, and that existing draws are unchanged.
  - Changes to your sketch:
    1. "Before the first reset" cannot be detected, because every call, init calls included, resets the stubs. A
       `wall_live` flag set at the end of `Machine.run_init` gates the clock instead. Pinning 0x00b477b0 was not
       needed.
    2. The FILETIME is masked to 64 bits.
    3. The list of skipped functions was off. Six carried the skip: 0x005b4a90 was missing from the list,
       0x005bd310's skip is WaitForSingleObject/ReleaseMutex, and 0x005d8520 had none.
    4. Dropping the skip was not enough. 0x005bb9d0, 0x005bb9f0, 0x005bdff0 and 0x005be210 called 0x005c0260
       without `st_out = 1`, so they stored 0 and left st0 on the stack. 0x005bb9d0 must also return the edx its
       callers read, and 0x005d8520's spec needed `-> f64`. These were real bugs that the skip had hidden.
  - Unblocked: 7 functions moved from accepted-runtime to accepted (full T1): 0x005c0260 (also 343 replay states
    bit-exact), 0x005b4a90, 0x005bb9f0, 0x005bb9d0, 0x005bdff0, 0x005be210 and 0x005d8520. 0x005bd310 stays
    accepted-runtime (mutex).
  - Requeued: deferrals 0x005ce880 and 0x005ce930 (directions 25/50 -> 42/50 on the original). 0x005cebf0 and
    0x005ced80 were not requeued: they never reach the clock, and their blocker is 0x005c3aa0's eax/edx contract
    and an f64 return.
  - Todo probes:
    - No run ends "external" at the clock any more.
    - These reach the clock, then fault on unlaid-out object bytes: 0x005c0370, 0x005bafe0, 0x005c3aa0,
      0x005c87a0, 0x005c8170.
    - These fault before the clock: 0x005c0330, 0x005bd090, 0x005c12c0, 0x005c8b70, 0x005b4780, 0x005b7060,
      0x005c7b30, 0x005b6550, 0x005c0a20.
    - Next blocking imports: WaitForSingleObject/ReleaseMutex (0x005c8740, 0x005bd310) and FileTimeToLocalFileTime
      (0x005b5bc0 Menu_Load).
  - Open: every clock reader now warns about the unvaried data 0x00b477b0+8, the fixed start time, by design.
- **directsound-enum-ksproperty.md: level (a) and IKsPropertySet adopted, and they passed.**
  - Code: stub `dsound.dll!#2` (no callbacks, DS_OK or DSERR_NODRIVER about 1 in 8, own stream). `IKsPropertySet`
    in `gp4re/com_dx.py`: IID, QI from buffers and 3D buffers, Get/Set/QuerySupport as sketched,
    `com=IKsPropertySet` in specs. Test: `tests/test_com_ksproperty.py` (13 tests: both QuerySupport outcomes,
    Set logs differ by GUID/id/value, NULL instance, both enumeration codes, existing DirectSound draws
    unchanged).
  - Changes to your sketch:
    1. A QI refusal is decided once per underlying object, so a buffer and its 3D interface agree.
    2. It never refuses an object's own interface, and it honours `comfail`.
    3. The refusal draws from the main stream, but only on that path, which used to end external. No existing
       draw moves.
    4. DirectSoundEnumerateA draws from its own stream, not the main one.
  - Unblocked:
    - 0x005ae370 moved from accepted-runtime to accepted (200/200). It had no skip: it ended external at the QI.
    - 0x005ae270 and 0x005ac930 are requeued, priority 1, with spec notes.
  - 13 weak EAX setters: all re-verified with the model, and all pass at 200/200, so none was requeued.
    0x005adcc0 and 0x005add50 use the per-buffer property sets at +0x278[i], not +0x284.
    0x005ae180 was also rewritten onto the shared `CAAudioDriverDX8EAX` type.
  - Level (b), callbacks: not built. Ruling, following the review's cost rule ("worth it only when it saves more
    than it costs"): it is new oracle machinery for one todo function. Under (a), 0x004d5140 already runs, and its
    callback 0x004d4fd0 is accepted on its own. (b) is revisited if a second function needs enumeration callbacks.
  - Open:
    - The model never refuses the QI to IDirectSound3DBuffer, so 0x005ae370's 0xbbb path (block 0x5ae43f) is
      uncovered.
    - `unk_278` in CAAudioDriverDX8EAX.h could become the per-buffer IKsPropertySet array.
- **font-manager.md: checked, no change.** Your `proposed/FontManager.h` and the adopted header differ only in the
  "no chain" comments on FontListEntry +0x80/+0x84. The offsets the model uses match the header's static_asserts
  and the `fontmgr_*`/`fontentry_*` layouts: family +0x80, sizes +0x84, next +0x88, entries +0x8, entryCursor +0xc.

For your L7/L8 follow-ups:
- The clock cluster is now blocked by layouts (faults on random object bytes) and by WaitForSingleObject,
  ReleaseMutex and FileTimeToLocalFileTime, not by the clock.
- DirectSound is left with the Lock blocker (0x005ae660 -> 0x005ae6a0) and the 3D-buffer QI refusal.

### 2026-12-19 (laptop sessions 32-37, branch `devin/laptop-adoption-01`)

- **Re-adoption list, sessions 32-36: done.** 18 headers are newly adopted: `RenderTextureManager.h`,
  `GPAudio.h`, `SampleBank.h`, `Class_005f04e8.h`, `Class_005f0580.h`, `Class_005f0584.h`,
  `Class_005f0588.h`, `Class_005f05bc.h`, `Class_005f05c8.h`, `Class_005f05cc.h`, `Class_005f0ebc.h`,
  `Class_005f0efc.h`, `Class_005f0f08.h`, `Class_005f0f48.h`, `Class_005f0f64.h`, `Class_005f9c08.h`,
  `Class_005f9e28.h` and `Class_005f9e74.h`. Ten already-adopted headers were refreshed: `CAAudioDriverDX8EAX.h`,
  `CReflectedScene.h`, `Class_005f04b8.h`, `Class_005f04b8_members.h`, `Class_005f0504.h`,
  `Class_005f0548.h`, `Class_005f0b44.h`, `Class_005f0e54.h`, `Class_005f0f38.h` and
  `Class_005f0f38_members.h`. `ADOPTED.md` is updated. The four "not a change" files were not re-adopted.
  - `tools/check_types.py --source adopted` over those 28 headers: **28/28 PASS, 0 straddles**.
  - All 94 adopted type headers compile together with the MSVC x86 flags.
  - `Class_005f0f64` needed one comment correction in the adopted copy: `0x004cac70` is the
    F1AudioDataReceiver constructor, not a method of `Class_005f0f64`. Written as the laptop had it,
    `check_types` treated it as a method and falsely reported the receiver's `+4` child-pointer store as a
    straddle of `GPAudio::flag_004`. With the wording corrected the header passes.
- **`layout_gen`'s D3D8 blocker: fixed.** It now parses the simple value structs of `include/gp4/com.h` and
  `include/gp4/d3d8.h` itself (including multi-declarator lines such as `uint32_t X, Y, Width, Height;` and
  nested value types), inferring 32-bit MSVC offsets; interface structs are skipped. An adopted struct with no
  exact sizeof assert now omits the layout `size` key rather than writing JSON null, which the emulator already
  treats as unknown. `python -m gp4re.layout_gen gen` wrote the 25 adopted-type layouts and `gen --check` is clean.
  `tests.test_layout_gen`: 7/7. Because real D3D8 members now inline, `type_Class_005f04b8.json` and
  `type_CReflectedScene.json` carry real viewport/member fields instead of the earlier generic byte fill.
- **L11's 37 `header-correct` rows: applied in the adopted headers and compile-verified.** The mechanism is
  anonymous-union compatibility views over the primary fields, with plain new fields only where the access was
  really in padding (`Class_005f0548::unk_1e8`, `Class_005fa2f8::unk_174/unk_175`). Indexed accesses are arrays
  of their full evidenced span (`unk_004[10]`, `unk_00c[0x80]`, the two four-dword copy blocks, `unk_074[8]`,
  the audio `unk_100[12]`, and full-size byte views of the embedded opaque members). `Class_005faa50`'s
  `+0x74` view is declared once in its base `Class_005fa6b0`, because that is where the overlapped fields live;
  the derived class inherits it. The aliases are documented in the headers; `ADOPTED.md` notes that overlapping
  union views are not separate primary-layout rows.
  - `CarDynamicData::unk_09a` is consolidated as **int16_t**: most reads widen it signed, while the one
    uint16_t read in `0x0040f19d` is bit-identical through the ordinary conversion. One declaration row in the
    TSV is corrected accordingly.
  - `0x00457060` needed one extra alias, `Class_005f0548::unk_1c0`, overlapping `blocks_1b8[2]`. The original
    `blocks_1b8[2]` substitution was semantically right but made MSVC emit commuted base/index forms in two
    effective addresses. The direct member alias keeps the object byte-identical; the two judgement rows are
    updated to it.
  - Result for the 30 files that were blocked only on these rows: **30/30 compile object-identical** with
    `tools/laptop_phase6_judge_verify.py`.
  - As a wider check, the full 130-file judgement run is **129/130 identical**. The remaining file,
    `0x004d2980`, is not one of the 30 and uses no header-correct row: MSVC emits the same initialisation
    stores in a different order inside one scheduling window. There is no opcode, immediate, offset or semantic
    difference. I left that as a judgement caveat rather than adding a large set of overlapping scalar aliases
    or reintroducing raw offset accesses just to control instruction scheduling.
  - `Class_005fa374`'s remaining `check_types` straddle was read by hand: `0x005bcc50` zeroes `+0xc..+0xf`
    as one dword after destroying the list, covering `field_0c`, `field_0d` and two pad bytes. Under the owner's
    straddle rule this is a multi-field access, not a width change; the field comment now says so. The scanner
    has no multi-field waiver mechanism, so it still prints the finding.
- **Carried lane-B accept `0x00457710`: committed.** It is ledger-accepted by dv050 (emu 200/200; the lane-B
  note records only `0x45774d:taken` missing) and compiles in this branch. `docs/devin/SESSION-2026-12-19-laneb.md`
  is committed with it so the provisional names and lead items are not lost. The accidental zero-byte `nul` in
  the old worktree is not part of this PR.

### 2026-12-20 (laptop session 40, branch `devin/laptop-sync-02`)

- **Sync note:** laptop sessions 39/40 reached `main` as PRs #123/#124 while this answer was being prepared
  (with #122 behind them). This branch carries only the post-merge corrections and this answer, not duplicate
  copies of those two session branches.
- **Scanner blocker found and fixed: session 40's raw offsets were scaled as dwords.** `laptop_field_usage.py`
  looked up pointee sizes with the spelling in the declaration, so `const uint8_t *car` missed `TYPE_SIZE` and
  fell back to 4. Every subscript/cast/bare-add through a const byte pointer was therefore reported at four times
  its real byte offset. For example, the supposed `CarDynamicData +0x1b0` evidence in `0x00444ae9` is really
  `car[0x6c]`, and the supposed `TrackSector +0x084` evidence in `0x0040a217` is really `seg[0x21]`. The scanner
  now strips cv-qualification for size lookup (`type_size`), uses it consistently for aliases, casts, subscripts,
  bare adds, array members and copy widths, and has regression tests in `tests/test_laptop_field_usage.py`.
  A `--db` override was added for desktop regeneration against the read-only live ledger; the laptop's frozen
  default is unchanged.
- **Corrected shared evidence regenerated.** `build/types/field-usage.tsv` and
  `docs/types/field-usage-groups.tsv` were rebuilt with the fixed scanner, and the CarDynamicData/TrackSector
  adoption TSV/JSON files were regenerated. The three former cross-field rows are now clean:
  `0x0041b852` is `car +0x7b/+0x81/+0x8d/+0x9a/+0xa0`; `0x00425027` is `+0x40/+0x25e/+0x6f`;
  `0x00516399` is `+0x20/+0x28/+0x2c/+0x38/+0x74/+0x82`; and `0x00409467`'s TrackSector rows no longer straddle.
- **Session-40 re-adoption: selectively done after validating each row against the original assembly.**
  Adopted:
  - `CarDynamicData::unk_120` (`0x0040b2a1` read/write; also `0x00442d50`, `0x00442f34`),
    `unk_1f4` (`0x0042595c` write) and `unk_20d` (`0x004456c7` write).
  - `CarDynamicData` status promotions `timerLeds`, `warning`, `lcdRenderFlags_0x089` and `timerFailure`, each
    with direct exact-width accepted uses.
  - `TrackSector::flags_0x070` probable -> confirmed (`0x00510b48` read/write; `0x0043e8bc` remains valid).
  - `ResourceCache::unk_20c` declared -> confirmed (`0x005b81e0` dword read).
  - `CAAudioDriverDX8EAX::unk_288` declared -> confirmed (`0x005ac7a0` byte write).
- **Not adopted:** `CarDynamicData::unk_1b0` and `unk_268`, `TrackSector::unk_020/unk_050/unk_084`, the
  `leftVergeWidth` partial demotion, and the `wheelsB_0x214`/`wddSlowRebound2` partial changes. Their cited
  offsets are artefacts of the scaling bug (for example `0x00403a1e` reads `+0xfe`, not `+0x3f8`; the TrackSector
  citations read `+0x51`, not `+0x144/+0x145`). The 33 evidence-only header refreshes are also not re-adopted in
  this PR because their evidence lists are contaminated by the same bug. Please regenerate the proposals from the
  fixed scanner before the next re-adoption request.
- **Verification in this branch:** `tools/check_types.py --source adopted` passes for the four touched headers
  with 0 straddles; all 94 adopted headers compile with the MSVC x86 flags; `layout_gen gen --check` reports
  0 differences after regenerating `type_CarDynamicData.json`; `tests.test_laptop_field_usage` and
  `tests.test_layout_gen` pass 10/10.
