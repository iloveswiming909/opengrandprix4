# Session 2026-12-20, desktop, production 8

Branch `desktop/production-8` from `origin/main` (af6bd17: checkpoint 9c #116 and lane A1 #117). Lead on Opus,
Devin-first split (`docs/PLAN-2026-12-19-devin-first.md`, `prompts/lead.md`): no worker waves; the lead's Claude
budget goes to the daily checkpoint, the driver's report, rulings/waivers/names/audits, re-verify batches for lane
C's spec pull requests, and Opus retries of what the driver's free ladder defers.

## 0. Lane B driver (D13)

- `tools/laneb_driver.py` is running headless: `build/laneb/driver.jsonl` has dv081 (fence check) to dv119, with
  workers launched as late as 00:04-00:06 on 20 Dec. It pauses by itself on `build/nightly/RUNNING`, so lane B stays
  paused during tonight's 03:00 nightly. That nightly is a broad regress: #112-#114 and #117 changed `gp4re/emu.py`,
  `verify.py`, `capture.py` and `msvc.py`.
- The lead could not check from here whether the interactive lane B Devin session is closed: listing process
  command lines was refused. Several `devin.exe` processes are running. The owner confirms.
- #117 (lane A1: frame-depth/stack-pair canonicalisation in `emu.py`, compile cache in `msvc.py`) was merged by the
  owner at 00:05 on 20 Dec, after checkpoint 9c. Rule from tonight: no more `gp4re/`, `config/` or runtime pull
  requests merge before the 21 Dec checkpoint.

## 1. Whole-set link regression (fixed)

`src/gp4/c/005a/005a7f80.cpp` still wrote `self->unk_010`. The laptop adoption (5b71dbd, checkpoint 9c) renamed
that field to `object_010` (`Class_005f9e28*`), so every commit-time full link failed. Lane B lost two passing
accepts to it (dv111 and dv117 on 0x0046ece0, dv112 on 0x004edc30), and lane A1's heavy replay tests could not
link either. A full link of the accepted set showed this as the only error.

- 0x005a7f80 re-accepted by the lead with `object_010` and the ledger name `CAAudioDriverBase_Constructor`
  (tier A, emu 200/200, 12/12 blocks).
- 0x0046ece0 (`build/scratch/0046ece0/v3.cpp`) and 0x004edc30 (`v4.cpp`): `work accept` as lead, both ACCEPTED.
- Lesson for checkpoints: after adopting a type header, run the full link before the merge.
  (A2 item 30 below: a full-link check in the adoption tool or in `regress --changed`.)

## 2. Items 1-4, 12, 16 (p6 note): confirmed

| Item | Status | Evidence |
|---|---|---|
| 1 uninitialised stack below callee frames | closed (tool) | #100 (f03d3d4) fills callee-frame stack the same way in both runs. 0x004d5140 is todo for lane B. 0x00463160 requeued (it was deferred on 18 Dec, before the fix); its remaining blocker (null surface output faults at 0x004634e2, lane A note) is item 19b (C). |
| 2 0x00467b50 fault waivers | closed | applied and accepted at checkpoint 9 (p7 section 3) |
| 3 0x004515f0 300 s wall | closed (tool) | #100 bounds the synthetic texture dimensions. 0x004515f0 requeued (deferred 18 Dec, before the fix). |
| 4 0x004a61a0 LockRect `pBits` | closed (tool) | #100 gives rectangle locks writable backing. 0x004a61a0 requeued; lane A's arg-slot reuse note (`[esp+0x48]` row counter) is in its `why`. |
| 12 GetVersion stub | **reopened (A2)** | The stub landed (#102, `stubs.py` GetVersion = XP SP3), but a lead re-verify of 0x00507a20 without `emu=skip:win32 GetVersion` gets coverage 0/6 blocks (not even the entry block). The cases die before the body: the printer path (0x00507bc0, 0x005448eb, the winspool thunks 0x005a4990/96/8a). Still accepted-runtime. |
| 16 lease length | closed | #102: `config/project.toml` `lease_hours = 6` |

Requeued for lane B at priority 1, with a note: 0x00463160, 0x004515f0, 0x004a61a0.

## 3. Names

`docs/naming/laneb-2026-12-20.tsv`: 14 rows from the driver report (0x0046ece0 deduplicated), all approved and
applied as provisional. That includes `CSkyDome_Render` (0x0046ece0, debug strings; a candidate for confirmed) and
`SceneScript_ReadScene` (0x004dbb70, deferred).

## 4. Opus retries ("Deferred after the free ladder", `build/laneb/report.md` 2026-12-20 00:13)

| Addr | Free-ladder blocker | Lead decision |
|---|---|---|
| 0x004edc30, 0x0046ece0 | whole-set link (section 1) | accepted by the lead, no model |
| 0x00446240 | nested callee scratch writes land at different caller-stack addresses | under #117 only an arg-slot write by the candidate is left (section 5): Opus `p8o01` deferred at its cap; next is the regs-adapter entry |
| 0x00493aa0 | unmodelled `GetAsyncKeyState` mid-body: 12 blocks can never be covered | not Opus: A2 item 27 (model) or accepted-runtime |
| 0x0050b27e | 256x256 sweep: infeasible on the emu wall clock | not Opus: A1 item 26 |
| 0x004dbb70 | `.ssc` scene-script FILE* cannot be expressed by inline specs | not Opus: C item 28 |

Wave k's 12 deferrals are not retry candidates (Claude deferrals with written blockers; 0x004ff550 has failed Opus
twice). Lane A1 reports that #117 removes 0x004ff550's frame-depth blocker in a 200-case verify. That is a
no-model lead re-verify of `build/scratch/004ff550/v10.cpp`, read against its unvaried-input warning, after the
nightly (section 5).

## 5. Lead re-verifies (no model)

Run on `desktop/production-8`, so under #117's emu.

- 0x004ff550: `verify --file v10.cpp` gives PASS 200/200, 5/5 blocks. The missing direction `0x4ff56e:taken`
  (count == 0) is dead, because count = (x>>4)+1 is never 0. The 20 unvaried bytes (0x00835846+16, 0x00b2dd0c+4)
  are read only by the callees 0x005b4650 and 0x004ff640, not by this function's logic. ACCEPTED by the lead
  (`work try --rerun --cap 11 --accept`; attempt 11). Item 24/25 A1 frame depth: confirmed done for this one.
- 0x004ff590: no try had been made (deferred on the same frame-depth blocker). Requeued for lane B.
- 0x00446240: `verify --file v9.cpp` still fails, but only on caller-owned stack at entry esp+4 (the arg0 slot):
  the original keeps 0x20000000, the candidate writes a float. That is a candidate bug (MSVC spills a local into
  the argument region), not the harness. Requeued; Opus retry `p8o01` (`gp4-worker-big`) launched from v9.cpp. Result: deferred at the cap (10/10). v10
  moves the body into a noinline helper, but it still writes entry+4, probably because `return Helper(...)` compiled
  to a tail-call `jmp` (unconfirmed). Next try, for the Devin lanes or the lead: a regs-adapter entry
  (`void FUN(gp4::Regs*)` + `GP4_REGS_ARG`) that forwards to the noinline body, so no tail call can happen. The Opus
  retry is used up.

## Next checkpoint (one list for Devin lanes A1, A2, C)

Every open item from p6 (1-16) and p7 (17-25), plus the new ones from tonight. Lanes: **A1** gate, harness, oracle;
**A2** models, stubs, tools; **C** specs, layouts, strengthen requests.

Closed: 1, 2, 3, 4, 16 (section 2) and 17 (#114).

- **5 (C)** 0x005d42c0: apply lane A's source/spec correction (cursor increment, `+0x2bc` pointee
  `ptr[0x20]:{0:u8[1..255],1:u8{=0}}`; `specs/layouts/crt_filex_nul.json` exists since #100); the lead re-verifies.
- **6 (C)** Strengthen: 0x0046e290, 0x00514ab5, 0x0047bd90, 0x004c9060, 0x00535d14, 0x00536096 (p6 text).
- **7 (C)** 0x005c7b30: 8 unvaried bytes `0x00b477b0+8` (layout, or say they are constants).
- **8 (A2)** Heap model: spec/layout form for emulator-heap-owned pointers (`HeapReAlloc`/`HeapFree` of a spec
  block): 0x00454550, 0x004544c0, 0x0045e130, 0x004acc30; also 0x0044ef50 and 0x00450b20 (item 25).
- **9 (A1)** 0x0046b080 stores an esp-derived address into a global record (stable stack addresses; check whether
  #117's stack-pair canonicalisation covers it).
- **10 (A1)** Gate diagnostics: "caller-owned stack memory differs" prints address and both byte strings
  (0x004a92c0 from v9.cpp).
- **11 (A2)** COM models: `IDirect3DVertexBuffer8::Lock` 0x60/0x240 bytes + probe hang guard (0x005ce020);
  `ID3DXMesh::GetAttributeTable` (0x00466ca0); fake-file model behind fopen wrapper 0x46b1a0 (0x004d8020).
- **12 (A2, reopened)** 0x00507a20 runs 0/6 blocks without the GetVersion skip: model the printer path
  (winspool `OpenPrinter`/`DocumentProperties`/`ClosePrinter` thunks 0x005a4996/0x005a4990/0x005a498a, and what
  0x00507bc0/0x005448eb need) so it can leave accepted-runtime.
- **13 (A2)** 0x005b5a60: bound its list/loop so it runs at T1 without the skip (300 s wall).
- **14 (A1)** `call_regs_cdecl` into SEH-framed CRT free 0x5dc114 reports "caller-owned stack memory differs" where
  `cdecl_` passes (j13, j21).
- **15 (C)** Strengthen (wave j list in the p6 note, 22 functions).
- **18 (A2)** `layout_gen`: D3D8 structs of `include/gp4/d3d8.h`, multi-declarator lines.
- **19 (C)** a: `specs/layouts` for `Class_005f04b8` at `0x00a4dc28` (0x0044cc80, 0x0044d290, 0x0044d310) and
  0x004ae2c0's vertex-buffer/cache correlation. b: a coherent surface/texture layout for 0x00463160 (null surface
  output at 0x004634e2); a narrow fault waiver only for proven null-output paths, which the lead checks.
- **20 (A1)** regs specs with more than 6 stack arguments (0x004aaae0, 52 args).
- **21 (C)** Lane B strengthen requests (p7 text: 0x004bc8c0, 0x004eb480, 0x004e8b50, 0x004fab60, 0x004545e0,
  0x004d9350, 0x00494690, 0x00524568, 0x004ae2c0).
- **22** a **(A2)** ReadFile failing-call mode (0x00535d14 `0x535fe1` and 4 more). b **(C)** specs for the 50 D2
  functions of p7 section 2.
- **23 (A2)** Phase 6 TSV: 17 lint failures (`Unknown_<addr>` -> adopted types; 0x005bd350/0x005bd540 fields) and the
  7 timeouts. Lane A1 (#117) says the timeout rows can rerun as a no-model batch now; 0x0041b0ed is a reconstruction
  timeout and 0x005ac700 is a real 300 s wall.
- **24** (wave k batch 1):
  - **C** 0x004fcb60 collision mesh globals (0x009edc60, 0x009ee120, 0x009f1280, 0x009fb0ac); 0x0054c39b combined
    layout pool_005387dc + slots_005388ed + pool_00538921; 0x0054c2a3 bound for the f1system.txt record at
    0x833b4a; 0x0055379f bound for fx owner state / 0x00866478 / 0x00866e14; strengthen 0x004841d0, 0x00506c40,
    0x0045a580, 0x004fd4a0, 0x004cb6c0, 0x004c2c70, 0x0046b4a0, 0x005d2050, 0x00450ec0, 0x005b8d30, 0x0049dab0.
  - **A2** `MoveFileA` model (0x0054c39b).
  - **A1** frame depth for a callee that stores a stack address (0x004ff550, 0x004ff590): done by #117.
    0x004ff550 was accepted by the lead (section 5); 0x004ff590 is requeued for lane B.
- **25** (wave k batch 2):
  - **A2** `IDirect3DDevice8::GetInfo` model (ids 5, 6) for 0x0044d190; heap-model block for 0x0044ef50
    (+0xba0/+0xba8) and 0x00450b20 (+0x28/+0x40/+0x34) (with item 8).
  - **C** paired null/capacity fill for 0x0044ef50 / 0x00450b20 if the heap model is late; a non-empty 0x5b7920
    list for 0x00503c50; strengthen 0x0048aa70, 0x005bc080, 0x004fb030, 0x005c1f20, 0x004d4dc0,
    0x00487750/0x004877e0/0x0048b1f0 (25-record list), 0x004a1e40.
  - **A1** prologue in try output / oracle rule for stack-derived pointers a callee stores (0x004ff550,
    0x004ff590 via 0x004ff640): done by #117, as in item 24.
    Item 26's 0x00446240 half: #117 settled the nested-callee part, and what is left is the candidate's own bug.
- **26 (A1, new)** Sweep-heavy functions: a reduced-case or case-budget mode for fixed-size table sweeps
  (0x0050b27e: 256x256, two packed-normal callee calls per texel; dv084/dv105). (0x00446240's nested-callee
  stack writes are settled by #117; see section 5.)
- **27 (A2, new)** `GetAsyncKeyState` model (0x00493aa0: 12 blocks behind the call; dv095/dv097), or the owner
  rules it accepted-runtime with in-game verification.
- **28 (C, new)** `crt_filex_004dbb70`: a FILE with valid lock storage (stream+0x20 critical section), consistent
  cnt/flag/base, and `_ptr`/`_base` aliased to a valid `.ssc` script built from the keyword tables (scene ids
  0x660a76/0x660a94, event id 0x660c9a, effects 0x660ab8..0x660c7a, events 0x665748..0x6660a8), plus the format at
  0x642998 and the 15 fx case-index bytes at 0x4dc198 (dv108/dv115).
- **29 (C, new)** Driver strengthen requests (report 2026-12-20): 0x0048d8d0 (0x00643b78..0x00643ba7), 0x00456190,
  0x004cb100 (likely constants: say so), 0x00493aa0 (CRT 0x00b4772c+4), 0x00504da0, 0x004af720, 0x00453ab0 (spatial
  index 0x9fb0a0/a4/a8 with aliasing), 0x0047c3b0, 0x004ee7b0 (ctx aliasing), 0x004e9ad0 (multi-row), 0x004edc30
  and 0x0046ece0 (0x009e85a8/0x009e8668/0x009e8754/0x009f05f8). The shared 36 bytes at `0x009ee120+4`,
  `0x00a532b4+24`, `0x00b47c40+8` (0x004af720, 0x00504da0 and item 21's four) as one layout.
- **30 (A2, new)** Header adoption check: after adopting a type, rebuild every accepted source that includes the
  header (or run a full link), so a renamed field fails at adoption and not at the next accept (section 1).

- **31 (A2, new)** 0x00446240: retry with a regs-adapter entry forwarding to the noinline body of
  `build/scratch/00446240/v10.cpp`, or a lint/try hint that flags `return Helper(...)` tail calls in arg-slot cases.

Idioms from the driver report (about 40) go into `prompts/modules/` at the 21 Dec checkpoint, not tonight.
