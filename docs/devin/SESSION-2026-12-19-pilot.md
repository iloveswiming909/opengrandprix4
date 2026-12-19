# Devin Session 2026-12-19 (49-256 byte pilot)

Final record of the lane B pilot requested by the lead in `docs/SESSION-2026-12-18-desktop-p6.md`
("For Devin"). Thirty seed-18 functions, 49-256 bytes, all outside goal `race`; every first pass was
`gp4-worker` with `--addr`, `N=1 COUNT=1 CAP=8`, and every first-pass deferral then received one
`gp4-worker-max` pass, also `CAP=8`.

This is a historical pilot note, not a replacement for the headless driver reports introduced later on
2026-12-19. `docs/PLAN-2026-12-19-devin-first.md` was committed at 18:29 UTC, before the pilot finished
at 19:14 UTC, so its preliminary 16-of-17 figure is superseded by the final measurements here.

## Outcome

**Pilot complete: 29/30 accepted or accepted-runtime after the two free-SWE steps (96.7%).** The
70% threshold in `docs/SPEED-PLAN-2026-12-18.md` is met even before escalation:

| Measure | Strict `accepted` | Including `accepted-runtime` |
|---|---:|---:|
| First SWE pass | 23/30 (76.7%) | 26/30 (86.7%) |
| After SWE-max retry | 24/30 (80.0%) | 29/30 (96.7%) |

The only unresolved function is `0x00524372`, whose blocker is missing coherent mid-session state,
not a candidate-code signal. The five runtime-pending accepts are `0x005325bc`, `0x00535ccf`,
`0x0053d636`, `0x0054f1a1` and `0x005da520`.

## Machine and lane notes

Started at 16:23 UTC with no stop markers, no active ledger leases and 6.14 GiB free memory, so the
first batch used six workers. `state/INGAME` for the checkpoint 9 merge appeared at 16:27 UTC; no
further workers launched while it existed. The already-launched single-claim workers finished and the
lane paused until the marker cleared at 17:01 UTC. After the checkpoint a Claude wave/phase6 batch was
visible, so the baseline was four Devin workers. Observed free memory ranged from 0.71 to 6.90 GiB;
when it fell below 3 GiB launches were reduced to two workers. There were zero INCONCLUSIVE verdicts
in pilot attempts.

## Workers

Wall times are ledger `claim` to final `accept`/`defer` and include heavy machine contention; they are
not pure model time.

| Worker | Function | Pass | Result | Recorded attempts | Wall / note |
|---|---|---|---|---:|---|
| dv044 | 0x00457710 | first | operational empty claim, no attempt | 0 | lease released; not a model outcome |
| dv045 | 0x00459770 | first | accepted | 1 | 7.6 min |
| dv046 | 0x00465c70 | first | accepted | 1 | 12.0 min; proposes `ShaderParams_Init` |
| dv047 | 0x004d8fe0 | first | accepted | 1 | 7.4 min |
| dv048 | 0x004f3ff0 | first | operational empty claim, no attempt | 0 | lease released; not a model outcome |
| dv049 | 0x004fe210 | first | accepted | 3 | 13.4 min |
| dv050 | 0x00457710 | first retry | accepted | 1 | 31.7 min under phase6/wave load |
| dv051 | 0x004f3ff0 | first retry | accepted | 2 | 2.5 min |
| dv052 | 0x004fe490 | first | accepted | 1 | 4.7 min |
| dv053 | 0x00503e40 | first | accepted | 1 | 8.9 min |
| dv054 | 0x00506390 | first | accepted | 1 | 3.2 min; proposes `DInput_EnumDevicesCallback` |
| dv055 | 0x00507740 | first | operational cwd error, no claim/attempt | 0 | retried as dv057; not a model outcome |
| dv056 | 0x00524372 | first | deferred | 2 | 24.7 min; no valid 50-tick sim input domain |
| dv057 | 0x00507740 | first retry | deferred | 0 | 8.0 min; unmodelled `IDirectPlay4A::EnumSessions` |
| dv058 | 0x0053118d | first | accepted | 1 | 18.2 min; proposes `SaveGconfigTxt` |
| dv059 | 0x005325bc | first | accepted-runtime | 1 | 9.6 min; proposes `Menu_RunCommand25Loop` |
| dv060 | 0x00524372 | SWE-max | deferred | 1 more (3 total) | 7.6 min; still missing coherent session state |
| dv061 | 0x00507740 | SWE-max | accepted | 1 | 13.2 min; proposes `DirectPlay_EnumSessions` |
| dv062 | 0x00535ccf | first | deferred | 4 | 40.9 min under heavy load; text-resolver data hole |
| dv063 | 0x00536920 | first | accepted | 1 | 10.1 min; proposes `Frontend_ShowMessageBox` |
| dv064 | 0x0053d636 | first | accepted-runtime | 1 | 17.2 min |
| dv065 | 0x0053ecaf | first | accepted | 1 recorded + free lint fix | 5.6 min |
| dv066 | 0x0053fdcc | first | accepted | 1 | 1.0 min |
| dv067 | 0x00540711 | first | accepted | 1 | 4.6 min |
| dv068 | 0x0054f1a1 | first | accepted-runtime | 1 | 8.2 min; proposes `FrontEnd_TrackSelectScreen` |
| dv069 | 0x005b05f0 | first | accepted | 1 | 5.5 min; proposes `MixFile_WriteMixrHeader` |
| dv070 | 0x005b0970 | first | accepted | 2 | 4.2 min; proposes `MixFile_WriteGlobalsChunk` |
| dv071 | 0x00535ccf | SWE-max | accepted-runtime | 1 more (5 total) | 8.2 min; proposes `FileRecord_LoadOrReportError` |
| dv072 | 0x005b7620 | first | accepted | 1 | 3.4 min |
| dv073 | 0x005b8ec0 | first | accepted | 1 | 8.3 min; proposes `Format_FloatWithSuffixU16` |
| dv074 | 0x005c3d20 | first | accepted | 1 | 1.3 min |
| dv075 | 0x005cba10 | first | accepted | 1 | 1.1 min; proposes `Gauge_AdvanceValue` |
| dv076 | 0x005cd180 | first | accepted | 2 | 7.9 min |
| dv077 | 0x005d8fa0 | first | accepted | 1 | 3.8 min |
| dv078 | 0x005d9f20 | first | accepted | 3 | 9.3 min; proposes `Gadget_FillVertexColours` |
| dv079 | 0x005da520 | first | deferred | 0 | 3.9 min; unmodelled `_BinkClose@4` coverage |
| dv080 | 0x005da520 | SWE-max | accepted-runtime | 1 | 3.6 min; proposes `Video_ReleaseObjects` |

## D11 measures

Measured over the 34 non-operational one-function workers above, using ledger claim-to-final time:

- First pass: 26 accepted/accepted-runtime in about 4.80 worker-hours = **5.4 accepts per worker-hour**.
- SWE-max escalation: 3 recovered in about 0.54 worker-hours = **5.5 accepts per worker-hour**.
- Whole pilot: 29 accepted/accepted-runtime in about 5.35 worker-hours = **5.4 accepts per worker-hour**.
- INCONCLUSIVE verdicts: **0**.
- Frontier/quota workers: **0**; no paid escalation was needed.
- These numbers are pessimistic as model costs because several workers ran beside the lead's phase6 batch,
  Claude wave workers, twin retries and unit-test emulation; `dv050` and `dv062` are especially inflated.

## Worker findings and idioms

- `0x00457710` is a shift-twin of accepted `0x00457790` (flag bit 3 versus bit 4); reusing the twin's
  pack and thiscall spec passed first try.
- Zero-init constructors: size pointer specs to largest displacement + 8 when the suggested size
  undercovers unconditional tail writes (dv045).
- Table-driven globals need a layout entry for pointer-table contents; a degenerate argument range such
  as `i32[14..14]` can pin the only layouted index (dv046).
- Thiscall flag-test tables can leave edx live: write `regs(...) -> (eax, edx); pop=4`, reproduce leftover
  edx exactly and keep eax upper bits from entry (dv051).
- `pushal`/`popal` call sites make caller GPRs inputs. Wrappers inside them are often regs routines that
  preserve upper bits or thread one `gp4::Regs` through `call_regs*` while retaining only the final flags
  (dv052, dv056, dv059, dv064, dv065, dv071, dv072).
- CRT `_ftol`/`__ftol` consumers that take st0 use `Regs.st_in=1`, `x87::set_in_st`, then `call_regs`;
  eax/edx carry the truncated integer result (dv049, dv078).
- Front-end cases dying as external `user32.dll!PeekMessageA` use `emu=skip:win32 PeekMessageA`; pinning a
  callee record-table head empty is useful wrapper isolation but leaves a strengthening item (dv068).
- When a caller reads edx after a thiscall, returning `__int64` can place the exact edx:eax pair without
  register shuffling (dv078).
- MSVC6 FILE-writing callees need the pinned 0x20-byte FILE shape; partial-register pushes carry prior
  upper bits where deterministic (dv069/dv070).
- `0x00b471c4` slot-table dispatch entries must be non-null when a matched node kind calls through the
  object vptr; null slots are invalid original cases (dv076).
- A data-resident stdcall test method with the correct ret arity can exercise an unmodelled COM
  enumeration slot and invoke the original callback with controlled descriptors (dv061). This is a gate
  technique, not a substitute for the real COM model.
- An SEH-protected thiscall constructor can remain a plain fastcall body; use packed byte-array structs
  for callee-built regions and name only tail fields the constructor writes (dv074).

## Operational findings

- Parallel `--addr ... --context` claims can commit the lease before packet generation finishes. If the
  context command times out or produces no JSON, a retry reports `empty: true` because the worker's own
  lease is active. dv044 and dv048 ended without attempting; their leases were released by the orchestrator
  with explicit ledger notes and no candidate/attempt existed. Later workers received an operational note
  to treat this as a context-generation loss and continue from `work show`.
- dv055 ran its first shell command outside the main checkout, saw no `.venv`, and deferred before any
  claim. Later prompts explicitly named `C:\Users\Juan gaming pc\opengrandprix4` as the main checkout.
- Neither operational failure is counted as a model outcome above.

## Provisional name proposals

| Address | Proposed name | Evidence summary |
|---|---|---|
| 0x00465c70 | `ShaderParams_Init` | fills a shader-parameter record from `GetShader(i)`; behaviour-only |
| 0x00506390 | `DInput_EnumDevicesCallback` | stores `guidInstance`, detects Thrustmaster device names |
| 0x00507740 | `DirectPlay_EnumSessions` | invokes vtable slot matching `IDirectPlay4A::EnumSessions`, returns session count |
| 0x005078b0 | `NetPlay_EnumSessionsCallback` | callback shape and session-table writes (supporting callee, not a pilot function) |
| 0x00524372 | `Sim_RunUntilFlag` | spins sim ticks until session/flag bits stop it; function remains deferred |
| 0x0053118d | `SaveGconfigTxt` | delete/save strings and `FileRecord_Save` call |
| 0x005325bc | `Menu_RunCommand25Loop` | command 0x25 dispatcher entry and menu loop evidence |
| 0x00535ccf | `FileRecord_LoadOrReportError` | calls `FileRecord_Load`, reports only on CF error |
| 0x00536920 | `Frontend_ShowMessageBox` | copies two message strings and invokes the MessageBoxExA-shaped dialog |
| 0x0054f1a1 | `FrontEnd_TrackSelectScreen` | track selector loop, reloads per-track record on case 3 |
| 0x005b05f0 | `MixFile_WriteMixrHeader` | writes `MIXR` plus five count fields and terminator |
| 0x005b0970 | `MixFile_WriteGlobalsChunk` | writes `GLOB`/`GFAD`/`GGRO` chunks; sibling writer evidence |
| 0x005b8ec0 | `Format_FloatWithSuffixU16` | `%6f`, truncation and suffix into a u16 string; behaviour-only |
| 0x005cba10 | `Gauge_AdvanceValue` | advance-value twin of accepted set-value `0x005cb9c0` |
| 0x005d9f20 | `Gadget_FillVertexColours` | locks vertex buffer and writes colour dword over scaled vertex range |
| 0x005da520 | `Video_ReleaseObjects` | closes Bink handle and releases stream vertex buffer/video texture |

## For the lead

1. **Pilot decision:** threshold met. First-pass SWE was 23/30 strict accepted and 26/30 including
   accepted-runtime; after the free max step it is 24/30 strict and 29/30 including runtime. This confirms
   the owner/lead decision already made in `docs/PLAN-2026-12-19-devin-first.md` from the preliminary
   partial count.
2. `0x00524372` is the only final deferral. It needs replay capture `c4`/`c3h` or a coherent session
   layout for the remaining about 158 unvaried state bytes and the `0x0042251d` fault chain. The max worker
   says `build/scratch/00524372/v1.cpp` is a lint/build/shape-passing register-faithful candidate with
   mass-table pins and should be reused. No further model retry is useful on current evidence.
3. Runtime/model needs exposed by passes:
   - a real `IDirectPlay4A::EnumSessions` model (vtbl+0x34, six stack arguments, ret 0x18, invokes
     `0x005078b0`); dv061 passed with a synthetic correctly-sized test method;
   - `_BinkClose@4` Win32/Bink modelling, so `0x005da520` can leave runtime-pending state;
   - map/fill the text-table region past `0x836846`, especially id `0xb22` at `0x8384ce`, so
     `0x00535ccf` screen mode `0x00a562e9=0` can be exercised.
4. Strengthening requests: shader pointer table `0x009fb3f8` all 16 entries (`0x00465c70`); pinned callee
   chain/null-return branches for `0x004fe210`; settings state `0x00b348f8`/`0x00b35418`/`0x00b36aa4`
   (`0x00503e40`); file-record table `0x8272xx` and counter `0x81ea40` (`0x0053118d`); 4 bytes at
   `0x00b2dd0c` (`0x00507740`); 16 dialog-state bytes (`0x00536920`); about 70 bytes of callee state
   (`0x0053d636`); about 211 bytes around `0x00668f68`/`0x006699xx` (`0x0053ecaf`); 8 bytes at
   `0x00838c5c` (`0x0053fdcc`); option-record table plus about 5.7 KiB of front-end state
   (`0x0054f1a1`); FileRecord record sizes/header modes (`0x00535ccf`); `0x00b36aa4` once
   `0x005ccf40` exists (`0x005b7620`); 8 bytes at `0x00b2f494+4`/`0x00b47670+4` (`0x005cd180`).
5. Provisional names are listed above. The clearest batches are the MixFile writer siblings, the
   DirectPlay enumeration pair, `SaveGconfigTxt`, `Frontend_ShowMessageBox`, `Gauge_AdvanceValue` and
   `Video_ReleaseObjects`; the rest are behaviour-only unless the lead has stronger evidence.
6. Tooling follow-up for lane A: make `work claim --addr ... --context` recoverably print/claim before
   expensive packet generation, or make a same-owner retry recognise its active lease instead of reporting
   `empty: true`. Two of the first six pilot workers were lost to that race despite doing no work.

## Next

- No chat-orchestrated lane B continuation: `tools/laneb_driver.py` is now the worker pool, and its
  reports supersede session notes for new batches.
- Carry the unresolved `0x00524372` blocker and the model/strengthening requests above into the driver's
  "For the lead" / lane C queues if they are not already covered.
- Keep the memory-sensitive worker scaling; the pilot produced no INCONCLUSIVE verdicts even under heavy
  wave/phase6 contention.
