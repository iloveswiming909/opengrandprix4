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
  owner at 00:05 on 20 Dec, after checkpoint 9c. ~~Rule from tonight: no more `gp4re/`, `config/` or runtime pull
  requests merge before the 21 Dec checkpoint.~~ Lifted the same night: D14 (#119) landed, so the "every second
  day" rule is gone too (section 6).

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

## 6. Pre-nightly merge, lane C re-verifies, rulings (01:38-02:40)

**Merge.** `state/INGAME` at 01:38. Seven `dv` claims were open; by the 02:35 cut-off five had finished
(0x00455200 dv132, 0x00472fc0 dv134 and 0x005cd790 dv125 accepted, committed 71c5200) and dv126 (0x004d2fb0) and
dv127 (0x004e2100) were still running. Merged `origin/main` anyway so tonight's nightly includes #118-#121 (b0cbc43,
clean): #119's D14 fingerprints go into the baseline of a regress that is broad anyway because of #117. #119/#120
change the fingerprint and the claim peek, not a gate a running try depends on. D14 has landed, so the "every second
day" rule and section 0's "no merges before 21 Dec" are lifted.

**Driver restart: not done.** Process command lines cannot be listed from this session (refused again), so the
running driver was not killed. Instead, `state/INGAME` was replaced by `state/STOP`. The old driver launches
nothing, finishes dv126/dv127 and exits by itself ("state/STOP: pool empty, exiting"). The script that would then
remove STOP and start a new driver on #120's code was stopped by Claude Code under low system memory at about 02:38,
together with the re-verify batch. **So `state/STOP` is still there, and after dv126/dv127 no driver runs.** Owner,
once the old driver has exited: `del state\STOP`, then `.venv\Scripts\python.exe tools\laneb_driver.py`. It
pauses by itself while `build/nightly/RUNNING` exists.

**Tests after the merge.** `test_claim_peek`, `test_laneb_driver`, `test_dep_fingerprint` and `test_input_layouts`:
40 OK, 5 skipped. The `alloc(data, heap=False)` mock was already fixed on main (cd145ca), so item 33 is closed.

**Lane C re-verify batch** (#118 "For the lead" 1-2; `work try --accept` as lead, 4 at once, sources from
`build/scratch/<addr>/cand.cpp`, archived as the next `vN.cpp`):

| Addr | Change | Result |
|---|---|---|
| 0x00494690 | lane C spec (`camera_00494690`), rename `FUN_` -> `Spray_UpdateCameraEmitter` | ACCEPTED: blocks 15/15, directions 19/20 with the two dead waivers; `0x49490c:taken` open (refused); the 252 unvaried bytes are the runtime/constant ranges of the ruling |
| 0x004ae2c0 | lane C primary (null-safe) spec | ACCEPTED: blocks 33/34, directions 41/42; missing block 0x4ae2c9 / `0x4ae2c7:fallthrough` (the Unlock edge), covered by lane C's second spec (200/200 in their run): manual evidence, not a waiver (reachable); item 35 |
| 0x004841d0 | `globals=layout=wheelqueues_00643b20` | ACCEPTED: 19/19 blocks, 20/20 directions with the two dead waivers |
| 0x0048d8d0 | wheel-queue layout, inline queue fields removed, rename -> `CarRenderer_ReleaseAll` | ACCEPTED: 21/21 blocks, 22/22 directions with the dead waiver; 214 unvaried bytes = filename literals + the CRT ranges of the ruling |
| 0x004d9350 | lane C spec with the three callee-read globals | **not run to the end**: killed with the batch (low memory). Accepted source unchanged; rerun `work try 0x004d9350 build/scratch/004d9350/cand.cpp --accept` |

0x00524568 waits for item 32, then `wall=1200` and the `Keys_PollViewMode` rename (lane C #121).

**Rulings** (full text in STATE's weekly review): dead waivers 0x004841d0 x2, 0x0048d8d0 x1, 0x00494690
`0x4947d2:taken` + block 0x494a9e (rows in `specs/coverage_waivers.tsv`, each checked in the disassembly);
`0x49490c:taken` refused until there is a rounding-aware proof; the camera dispatch and CRT bytes are runtime or
constant state, not input layouts (items 34 and C); 0x004ae2c0's two-spec union is kept as evidence, with no waiver.

## Next checkpoint (one list for Devin lanes A1, A2, C)

Every open item from p6 (1-16) and p7 (17-25), plus the new ones from tonight. Lanes: **A1** gate, harness, oracle;
**A2** models, stubs, tools; **C** specs, layouts, strengthen requests.

Closed: 1, 2, 3, 4, 16 (section 2) and 17 (#114).

- **32 (A1, first; merge as soon as it lands)** Unicorn timeout units. `Machine.call` passes `timeout_ms` straight
  to `uc.emu_start(timeout=...)` (`gp4re/emu.py:579`), but the Unicorn C API takes **microseconds**, whatever the
  Python docstring says. Confirmed on unicorn 2.1.1: `timeout=100000` stops after 0.1 s and `timeout=1000000`
  after 1.0 s. So `run_timeout_ms()` gives each run about 0.3 s instead of up to 300 s, and every "timeout",
  "300 s wall" and "original run timed out" verdict since the gate began may be this artefact (lane C note
  2026-12-20, "For the lead" 2). Fix: convert at `emu.py:579` (`timeout=max(1000, int(timeout_ms * 1000))`) and
  add a test that tells 5 ms from 5 µs (a hanging run with `timeout_ms=5` must take >= 5 ms of wall time). After
  the merge the lead requeues every deferral and accepted-runtime function whose reason is a timeout, a 300 s wall
  or an original run that timed out, and records the count here. Known set tonight (ledger query on
  `why`/`needs`, 01:45): 15 deferrals (0x0040563c, 0x0044054e, 0x004405a4, 0x00463160, 0x004931c0, 0x004c93a0,
  0x0050b27e, 0x0050b5f7, 0x0050b633, 0x0051b814, 0x0054c2a3, 0x0055379f, 0x005c2560, 0x005d42f0, 0x005d4b10);
  accepted-runtime 0x005b5a60 (emu skipped); the accepted 0x005ac700 (300 s wall at regress) and item 23's 7 phase 6
  rows that hit the 900 s batch timeout (0x00416981, 0x00419070, 0x0041ae6c, 0x0041b0ed, 0x00443393, 0x00444517,
  0x0049eeb0: re-run their `build/phase6/candidates/` as lead, not requeued); plus accepted-runtime rows whose
  last regress verdict is a timeout (query `regress_fp`). Then 0x00524568 is re-verified with `wall=1200`.
- **33 (closed at the merge)** `tests.test_input_layouts.GlobalInputLayoutTests.test_ptr_bias_and_nullable` fails on clean
  `origin/main`: its mock `alloc(data)` does not accept the `heap` keyword the checkpoint heap model passes from
  `global_buffers`. Make the mock `alloc(data, heap=False)` (both lane C notes, #118 "For the lead" 7, #121 4). Already done on main by cd145ca (lane C #118's vec layout
  commit); the test passes after tonight's merge, so nothing is left for A2.
- **34 (A2, new)** Runtime-state list for the unvaried-input warning (ruling in STATE's weekly review): ranges the
  runtime initialises and the game never treats as input (CRT TLS index 0x009ee120, locale 0x00b47830, fd-table
  capacity 0x00b47c20, heap handle/type 0x00b47c40/44, vector-op dispatch 0x009e85a8/0x009e8668/0x009e8754), each
  with the initialising instruction as evidence; the warning stops naming them. Image constants (0x009edc60,
  0x00b49180+12) go into `specs/constants.json` with a write scan instead (C).
- **35 (A1, new)** Spec primitive for correlated nested inputs: a generated pointer that aliases another generated
  pointer (0x004ae2c0: current vertex buffer `0x00a66234` == cache `+0x1fb0`), a condition between fields (lock
  flag `0x00a66238` != 0 only with a non-null buffer), and repeated `points_into` (lane C #121 section 1). Also
  0x004d9350's geometric anchors.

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

## 7. Day session (11:00-): push, PR, main merge, item 32 requeues

- production-8 pushed (664a205), PR #143. `state/INGAME` set at 11:10; `origin/main` (#122-#141) merged (7a089a0).
  One conflict, `specs/coverage_waivers.tsv`: both sides kept (p8's dead waivers, lane C's 11 0x004c9060 rows).
  INGAME removed after the merge.
- **Driver: not restarted.** The owner had restarted it at 11:02 (dv136 fence check, dv137-dv143 launched). #130's
  only change to `tools/laneb_driver.py` is the stdout reconfigure in `--report` (4 lines), which the loop never
  runs; worker tries spawn fresh `gp4re` processes, so they already use the merged `emu.py`. A STOP-and-restart
  would have held launches for up to 150 min for no change in behaviour. Process listing is still refused here.
- **Item 32 requeues (#135 merged):** **15 deferrals requeued** at priority 1 with the item 32 note: 0x0040563c,
  0x0044054e, 0x004405a4, 0x00463160, 0x004931c0, 0x004c93a0, 0x0050b27e, 0x0050b5f7, 0x0050b633, 0x0051b814,
  0x0054c2a3, 0x0055379f, 0x005c2560, 0x005d42f0, 0x005d4b10. 0x0050b27e's note asks for `seed=9` and points at
  #140's `heavy.json` entry (lanea-12). Not timeout-caused any more, requeued anyway as listed: 0x00463160 (D3DCAPS8,
  dv131), 0x004c93a0 (stack-arg relation), 0x0040563c (instruction cap).
  Accepted-runtime rows whose last regress verdict is a timeout: **not requeued**. Last night's nightly ran before
  #135 (03:00, #135 merged 04:12) and has 198 timeout fails, about 30 of them accepted-runtime
  ("original also times out on probe cases"). Tonight's full regress re-reads them under real timeouts; requeue
  only what still fails there. 0x005b5a60 and 0x005ac700 went through the re-accept batch (section 8); the seven
  phase 6 rows were re-run from `build/phase6/candidates/` (section 8).
- **Nightly 20 Dec (pre-#135):** pass 6,218, pass-pending-runtime 229, fail 363: 198 timeout (the unit artefact),
  56 D2 coverage, 105 gate fails known from 19 Dec (C6 set), 2 D2 rows now failing emu (ReadFile model rows,
  section 8) and **2 new breaks**: 0x0044d440 (edx a caller reads: original 0, reconstruction 0xc0de0300) and
  0x00531c8f (pf/af, case 3). Both requeued at priority 1 with the mismatch in the note.

## 8. No-model re-accept batch (lead, `work try --accept`, 4 at once)

Sources: `build/scratch/<addr>/cand.cpp` prepared by `build/lead-20261220/prep.py` (the accepted source, the note's
exact spec edit, the ledger-name rename); phase 6 rows from `build/phase6/candidates/`. Runner and results:
`build/lead-20261220/` (`batch.py`, `results.jsonl`). **25 of 32 ACCEPTED.**

| Addr | Source of the change | Result |
|---|---|---|
| 0x005b5a60 | lanea-6 (critical-section skip off, 0x00b3d32c split) | ACCEPTED (accepted-runtime -> accepted; item 13) |
| 0x0046b280, 0x0046b310 | lanea-6 (skip off) | ACCEPTED both (-> accepted) |
| 0x00493aa0 | lanea-7 (GetAsyncKeyState skip off, v2.cpp) | ACCEPTED (deferred -> accepted); `0x493cec:taken` open, no waiver |
| 0x005ac700 | lanea-8 (`u32[0..40]`, rename `VoiceSlotTable_Constructor`) | ACCEPTED |
| 0x0044d190 | lanea-4 (GetInfo model; cand.cpp's COM spec) | ACCEPTED (deferred -> accepted) |
| 0x00532b6a, 0x00532b91, 0x005364c5 | lanea-3 (ReadFile D2 rows, as is) | NO MATCH, stay accepted-runtime: original cases end external at ReadFile with an unmapped result pointer (a scalar spec where ReadFile's output pointer goes). Not a gate mismatch, so no requeue (item 39) |
| 0x00532bb8 | lanea-3 | NO MATCH, insufficient coverage; stays accepted-runtime (item 39) |
| 0x0046e290, 0x00514ab5 | lanec-2 | ACCEPTED both |
| 0x0047bd90 | lanec-3 | ACCEPTED |
| 0x004c9060 | lanec-4 | ACCEPTED (heap-floor spelling, ruling 8b) |
| 0x00535d14 | lanec-5 (seed 3065489052, rename `FileRecord_Load`) | ACCEPTED (accepted-runtime -> accepted) |
| 0x00524568 | lanec (#121): `wall=1200`, rename `Keys_PollViewMode` | ACCEPTED |
| 0x004d9350 | p8 section 6 leftover (lane C spec) | ACCEPTED |
| 0x004d47b0, 0x004d4790, 0x005ac540, 0x005ac570, 0x005ac5b0, 0x005ac620, 0x005ac650, 0x005ac690 | lanec-8 (`crtw_009edc80`) | ACCEPTED all eight (accepted-runtime -> accepted) |
| 0x00416981, 0x00419070, 0x0049eeb0 | phase 6 rows (item 23) | ACCEPTED |
| 0x0041ae6c, 0x00444517 | phase 6 rows | MemoryError in the capture replay's heap materialisation (host memory with the driver's 7 workers running). Rerun alone: 0x0041ae6c TIMEOUT at 3600 s even without contention, so the cost is the capture replay (`fold_into_gate` -> `derive_captures`), not load; 0x00444517's rerun was stopped. Both stay accepted with their pre-phase-6 sources (item 40) |
| 0x0041b0ed, 0x00443393 | phase 6 rows | TIMEOUT at the batch's 3600 s cap under load. 0x0041b0ed is the known reconstruction-side timeout (lanea-7); both stay accepted with their pre-phase-6 sources |

Not run: 0x0046b360 (lanec-6: needs FileTimeToLocalFileTime, item 37); 0x00536096 (no longer probes clean,
owner decision in STATE).

**Names.** `tools/import_names.py` now reads `docs/names/proposed-wave.tsv` (laptop sessions 34/38/39/41) and
skips row kinds the ledger has no kind for (WheelState is a type name). Imported: 14 new confirmed, 382 new
provisional (306 wave rows, 91 class rows added since the 10 Dec import, less WheelState), 43 skipped
(ambiguous/existing rows; 9 wave rows where the ledger already has another name, e.g. 0x0048d8d0
`CarRenderer_ReleaseAll`). Names 276 -> 672. Report: `build/names/import-2026-12-20.tsv`. Accepted sources keep
FUN_ until their next accept (phase 6 rename list).

**Modules.** Folded into `prompts/modules/`: the model entries for MoveFileA, GetAsyncKeyState and the ReadFile
failure mode (win32), GetInfo (com; removed from "ends external"), lanea-8's capacity-truncation note (specs), the
timeout-units note (specs), and about 45 of the driver report's idioms (regs, x87, specs, cpp, com, win32, r5:
renderer facts). Left out: one-function notes (0x00446240 plane extraction, 0x004af720 grid, 0x0048cbf0 tail) and
dv121's "maxinsn ignored" (the timeout-units artefact).

## 8b. Rulings for the weekly review (p8b)

- **Constant ranges, exact width (lanec-2, lanec-3).** 0x0088febc..0x0088fec4, 0x00817270..0x00817388,
  0x00893eb0..0x00893ed8, 0x00894054..0x00894084, 0x00894088..0x008940aa, 0x009e8668..0x009e874c are kept as
  merged, none broadened. Lead check: a Capstone displacement scan of every ledger function start finds 0 write
  operands in all six (and in 0x00b4772c); 0x009e8668 is referenced only as the `rep movsd` source at 0x578fbb /
  0x578ff6 with ecx = 0x39 dwords, so the range ends exactly at 0x9e874c. 0x00894088's first descriptor has no
  direct references (read through the constant pointer 0x893eb0[0]), as lane C says. The active table 0x9e8580 and
  0x9e8754 stay runtime state (item 34). **New:** 0x00b4772c..0x00b47730 (CRT FP error-control dword, 13 reads,
  no writes) added to `specs/constants.json` at exact width (lanec-2 item 3).
- **lanec-4's 11 waiver rows for 0x004c9060, one by one** (checked against the disassembly):
  1-2 `0x4c90d7:fallthrough`, block 0x4c90d9 (fault): reached only when size+grow is negative as int, i.e.
  n >= 2^30 elements; the fill loop then writes n records, and it faults whether HeapAlloc returns a block or 0
  (a null destination is advanced by 12 before the second store). Accepted.
  3 `0x4c9104:taken` (fault): a null allocation with pos != first advances edx to 12 after the first record; the
  next copy or the fill (n >= 1 on the growth path) stores through [12]. Accepted.
  4 `0x4c912c:taken` (dead): growth needs (end-last)/12 < n unsigned at 0x4c9089, so n > 0. Accepted.
  5 `0x4c917c:taken` (fault): edi = edx + n*12 is 0 only when (k+n)*12 wraps, i.e. k+n >= 2^30, and the earlier
  copies fault first. Accepted.
  6 `0x4c924d:taken` (dead): pos + n*12 <= end on a valid vector, no wrap. Accepted (valid-vector invariant).
  7 `0x4c9294:taken` (dead): this path has (last-pos)/12 < n, and last is re-read unchanged, so n - tail > 0.
  Accepted.
  8 `0x4c9298:taken`, 10 `0x4c930e:taken` (dead): accepted, but the proof is "free capacity >= n >= 1 means an
  allocated buffer, so last + k*12 is never 0", not "the vector is non-empty": appending at last with tail 0 is
  allowed.
  9 `0x4c930a:taken`, 11 `0x4c936a:taken` (dead): n > 0 on the n <= tail path, and n*12 < 2^32. Accepted.
  `0x4c9134:taken` stays unwaived, as lane C asks (reachable with an empty vector and a failed allocation).
- **0x004c9060's heap-floor spelling** (`rec[0x30000d30,...]`, `u32{=0x30000d48,...}`): accepted for the
  re-accept (ACCEPTED, section 8) because the floor is the oracle's deterministic post-init heap base, but it is
  oracle-dependent. Replacement: A1 item 36 (vector-state schema: "last/end/pos are offsets of the pointer
  written in first"); then the spec is rewritten and the waivers re-checked.
- **lanea-12's heavy.json scan claims for 0x0050b27e: confirmed.** `gp4re asm`: pushal at entry, popal at exit, no
  [esp]/[ebp] operand (ebp is written before each use: `mov ebp,0x78`, `mov ebp,eax`), no lahf/pushf/adc/sbb, every
  branch follows an in-body compare; the ledger's analysis gives regs_in '' and flags_in 0 for it and its callees
  0x50a87c, 0x50a952, 0x50b68d. 0x50a87c's `rcl dx,1` takes CF from the `shl ax,1` just before it (in body). So
  `ni_cases: 0` stands.
- **Items closed per lanea-10/11:** 9 (#137 removed the 0x0046b080 strided exemption; #117's canonicalisation
  covers it, 60/60 PASS), 10 (`caller_stack_difference`, #102), 14 (scalar forwarding for register-call
  trampolines, #109), 20 (wide regs argument frames, #112). Also closed: 13 (0x005b5a60 accepted at T1, section
  8), 26 (#140), 27 (#130 GetAsyncKeyState), 32 (#135), 22a (#122), and item 6's five functions (section 8;
  0x00536096 goes to the owner, STATE).
- **Lane A5's vec layouts for 0x0044ef50 and 0x00450b20** (lanea-5 "For the lead"): to lane C as item 38, with
  the two field rows of that note.

## 9. Next checkpoint additions

- **36 (A1)** Vector-state schema: a grouped input that draws first/last/end consistently (last and end as
  offsets of the generated first, empty vectors included), so 0x004c9060 stops spelling the heap floor and covers
  its empty-vector paths in one input distribution (lanec-4 sections 3 and 5).
- **37 (A2)** FileTimeToLocalFileTime (and probably FileTimeToSystemTime) models: pure conversions; then lane C's
  0x0046b360 spec applies as is (lanec-6 section 3).
- **38 (C)** Author the `vec` layouts for 0x0044ef50 (`off 0xba8, record 0xc, capacity_off 0xba0, index_off
  0xbac, free_off 4`) and 0x00450b20 (`off 0x28, record 0x54, capacity_off 0x40, count_off 0xc, index_off 0x34`).
- **39 (C)** crt_filex follow-ups from batch 8 section 5: 0x00471a80/0x00471ac0, 0x005c2910, 0x005d4400/60,
  0x005cbe30; and the four ReadFile D2 rows that still fail (0x00532b6a, 0x00532b91, 0x00532bb8, 0x005364c5:
  ReadFile's result pointer is an unmapped scalar, so the spec needs a pointer there).
- Tonight's full regress: read every timeout row as real; requeue an accepted-runtime row only if it still fails.
- **40 (A1)** Phase 6 rows 0x0041ae6c, 0x00444517, 0x00443393 (and 0x0041b0ed's reconstruction side): a lead try runs
  past 3600 s or out of memory in the capture replay (`capture.py` `materialize_heap` / `derive_captures`, one
  bytearray per captured heap region per capture). Profile one try alone; bound or cache the materialised heaps.

## 10. Lane B accepts during the day (committed with the checkpoint)

0x0050b27e (dv147: the item 32 + item 26 requeue with `seed=9`), 0x00463160 (dv148, accepted-runtime), 0x004c9e80
(dv151), 0x004cc4d0 (dv152), 0x004ce890 (dv153).
