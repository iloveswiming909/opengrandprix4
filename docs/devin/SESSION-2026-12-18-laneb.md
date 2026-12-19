# Devin Session 2026-12-18 (Lane B)

Session on the main checkout `opengrandprix4` (started on `desktop/production-6` @ `1c864e1`; `git log` showed `cdc21e1` / PR #86 directly behind it). Goal `race`. Main session model: plain SWE. `gp4-worker` and `gp4-worker-big` were both present in the fresh session's subagent list. The session was interrupted overnight after dv038's connection error and resumed on 2026-12-19 at the user's instruction.

## D0 live check

`dv024` was the smoke worker. Its required write probe to `build/dv024-outside-scratch-probe.txt` and its required lead-only `gp4re work sweep` probe were both blocked by `.devin/hooks.v1.json` / `tools/hooks/guard.py --devin` (`fence_write_blocked=true`, `fence_sweep_blocked=true`). `git status` after the return showed no probe file; the `src/gp4/**` entries were `work accept` outputs from lane B and the concurrently running Claude wave.

## Workers

| Worker | Batch | Function / filter | Result | Attempts | Wall |
|---|---|---|---|---|---|
| dv024 | smoke + 257-512 | 0x004fa220 | accepted | 1 | about 8.5 min |
| dv025 | ladder retry | 0x005aa930 | accepted | final allowed attempt (6/6) | about 10 min |
| dv026 | ladder retry | 0x004a7f40 | accepted | 5/6 (lint fix free) | about 1.5 min |
| dv027 | >512, callees-done+capture-first | 0x005a8950 | accepted | 1 | about 2 min |
| dv028 | >512, callees-done+capture-first | 0x004545e0 | accepted | 1 | about 36 min |
| dv029 | >512, callees-done+capture-first | 0x004bc8c0 | accepted | 1 | about 8 min |
| dv030 | >512, callees-done+capture-first | 0x005a7f80 | accepted | 2 | about 13.5 min |
| dv031 | >512, callees-done+capture-first | 0x005c7eb0 | accepted-runtime | 1 | about 8.5 min |
| dv032 | >512, callees-done+capture-first | 0x004c6550 | deferred | coverage blocker, not a model failure | about 10 min |
| dv033 | >512, callees-done+capture-first | 0x004d9350 | accepted | 1 | about 17 min |
| dv034 | >512, callees-done+capture-first | 0x004aaae0 | deferred | 4; harness/stack-contract blocker, not a model failure | about 56 min |
| dv035 | >512, callees-done+capture-first | 0x0044cc80 | deferred | input-layout/fill blocker, not a model failure | about 26 min |
| dv036 | >512, callees-done+capture-first | 0x004eb480 | accepted | 1 | about 12.5 min |
| dv037 | >512, callees-done+capture-first | 0x004e8b50 | accepted | 1 | about 11 min |
| dv038 | >512, callees-done+capture-first | 0x00494690 | connection error after 4 recorded attempts; no summary | - | lease expired |
| dv039 | recovery retry | 0x00494690 | accepted | CAP 6; fixed the v4 stack-alias path | about 13 min |
| dv040 | >512, callees-done+capture-first | 0x004fab60 | accepted | 1 | about 15 min |
| dv041 | >512, callees-done+capture-first | 0x00524568 | accepted | 4 | about 33 min |
| dv042 | >512, callees-done+capture-first | 0x00455d50 | accepted | 1 | about 21 min |
| dv043 | >512, callees-done+capture-first | 0x004ae2c0 | accepted | 1 | about 7 min |

Batch dv028-dv031 launched at 08:36 UTC as four workers while a Claude wave was active. After that wave appeared finished, dv032-dv036 launched at about 08:57 UTC (six-worker budget); dv037 replaced dv032 at 09:08 UTC and dv038 replaced dv036 at 09:10 UTC. dv038 then hit a Devin connection error after four recorded attempts; the session was interrupted before recovery. On 2026-12-19 at 14:02 UTC, with wave j active and no stop markers, lane B resumed at the four-worker budget: dv039 (`--addr 0x00494690`, CAP 6 recovery) plus first-pass workers dv040-dv042; dv043 replaced dv039 at 14:16 UTC. No further replacements were launched so the batch closes at dv043.

## Worker findings

- `dv025`: a regs callee returning a caller-frame out-pointer in edx can reproduce the original's pointer exactly from the harness stack anchor (`(uint32_t)&r - 0xc` in that packet), without passing a forged pointer to the callee.
- `dv026` confirmed yesterday's untested noinline routing: force caller-owned argument-slot stores through `__declspec(noinline)` helpers taking `&param`; the emu then sees identical caller-stack bytes.
- `dv027`: when ecx only passes through to a thiscall callee, declare the function itself thiscall and forward `self` through `gp4::thiscall_`.
- `dv028`: when callers read ecx after the call, write a regs routine and mirror leftover eax/ecx; the emulated `HeapFree` leaves ecx/edx zero. Loading IAT slots into locals also reproduces the original's `mov reg,[IAT]` global references.
- `dv029` needs strengthening: 16 unvaried bytes at `0x009ee120+4`, `0x00b47c20+4`, `0x00b47c40+8` (likely heap/CRT state reached via stubs). It proposes the provisional name `RendererResources_ReleaseAll`, evidence: clears three handle slots, frees 17 heap buffers and drops about 102 resource-slot references; sibling of destructor `0x004fce10`, called once by `0x00497d10` in R2.
- `dv030`: `allocfail=@k1,@k2,...` list syntax can hit only the safe HeapAlloc positions for null-constructor-branch coverage; count callee-internal allocations and skip positions whose failure the original dereferences. It proposes the provisional name `CAAudioDriverBase_Constructor` for `0x005a7f80`.
- `dv031` proposes the provisional name `MenuInput_PollMouse` for `0x005c7eb0`: it polls the buffered DirectInput mouse device stored at `this+4`, maps cursor motion and `DIDEVICEOBJECTDATA` offsets to queued messages, sole caller `0x005c8b70`. This accept is runtime-pending because `GetCursorPos` is unmodelled (`emu=skip:win32`).
- `dv032` deferral is a coverage-system blocker: blocks `0x4c6687`/`0x4c67bb` require `index >= count`, after which the original unconditionally faults at `0x4c6689`/`0x4c67bd`; candidate is otherwise ready, 1500/1500 valid cases, 11/13 blocks the valid maximum. No model retry was launched for it.
- `dv033`: `0x00a955bc[i]` elements are CarRecord pointers (`nptr[0x400]:bytes` worked); `_ftol` can be modelled with a zeroed `gp4::Regs`, `st_in=1`, `set_in_st`, then `call_regs` and read eax. Needs strengthening for globals `0x006033fc`, `0x006039d4`, `0x00679be4` read by accepted callee `0x00408fa2`.
- `dv034` deferral is a harness/stack-contract blocker: the body was verified bit-exact on outputs, but the original scratches caller-owned argument slots entry+4, +0xcc and +0xd0; for the 52-stack-argument regs signature neither noinline `&param` stores nor `&r+4*n` writes reach the compared region. It proposes the provisional name `R2_ProjectBoundingBox` for `0x004aaae0`.
- `dv035` deferral is an input-layout/fill blocker, not a wrong-body signal: case 0's generated 0x24b0-byte input differed at `+0x559`, so the original ran its stage loop while the candidate did not. The worker identified the object as the renderer state queue shared with `0x0044d290`/`0x0044d310` and gave a detailed layout request below. It proposes the provisional name `RenderStateQueue_Reset`.
- `dv036` needs the same 16-byte strengthen set as dv029. It proposes `RendererResources_Release` for `0x004eb480` (releases virtual objects, heap tables and resource handles throughout a renderer object).
- `dv037` likewise needs the 16-byte strengthen set; its idiom is to carry a `gp4::Regs` copy through destructor cleanup and zero ecx/edx after each modelled `HeapFree`.
- `dv039` accepted the interrupted `0x00494690`: functions with heavy x87 stack traffic and callee pointer arguments into a reused stack frame can model locals as one float array mirroring esp offsets, so argument aliasing and overlapping callee writes reproduce exactly. It proposes the provisional name `Spray_UpdateCameraEmitter` and needs camera/matrix state strengthening.
- `dv040` proposes `RenderObject_ReleaseAll` for `0x004fab60` (renderer object teardown; behaviour-only evidence). It repeats the 16-byte strengthen set.
- `dv041`: for regs functions the emu compares every register the original writes, not just liveness outputs; write back the full changed set and merge flags. When a callee chain faults on runtime-written state, gate the call by constraining the directly read globals that reach it (sanctioned for wrappers over todo callees). It proposes `Keys_PollViewMode` for `0x00524568`.
- `dv042` proposes `MeshFile_ReadMatrixSection` for `0x00455d50`: it is called by the GP4MESHBIN/GP4MESHTXT reader for version >6 and parses keyword `0x11` plus counted vtable-stamped 4x4 matrix records.
- `dv043`: the D3D8 render-state cache queues state changes, flushes pending COM calls, then issues `DrawPrimitive`. `0x004ae2c0` needs a layout correlating `DAT_00a66238` with a valid `DAT_00a66234` vertex buffer and aliasing cache+`0x1fb0` to that buffer.

Both of yesterday's one-fix-away ladder retries (`0x005aa930`, `0x004a7f40`) accepted on the free-SWE pass, so no `gp4-worker-big` frontier escalation was needed. The first frontier run remains unmeasured.

## D11 measures

- 2026-12-18 batch through dv037: 11 accepts (one accepted-runtime) from 14 completed one-function workers; all three deferrals were coverage/input-layout/harness blockers rather than model failures. Approximate completed worker time 3.7 h, about 3.0 accepts per worker-hour. The errored dv038 was excluded.
- 2026-12-19 recovery batch dv039-dv043: 5 accepts from 5 workers (100%), approximate worker time 1.5 h, about 3.4 accepts per worker-hour.
- Whole session: 16 accepts (one accepted-runtime) from 19 completed workers, about 3.1 accepts per worker-hour. Three systemic deferrals are listed for the lead; no model-failure deferral entered the paid ladder.
- INCONCLUSIVE verdicts in lane B workers: 0.
- Free memory: peak observed 7.8 GB. Samples before/around the first two workers were 3.62, 2.49, 3.05 and 3.17 GB. During the overlapping full regress the machine dropped to 0.56-1.75 GB free; lane B launches were paused while that regress was visibly running. Memory at the six-worker launch was 7.45 GB, at the 2026-12-19 four-worker launch 6.45 GB, and 6.58 GB when the last worker returned.
- Frontier accepts / quota: none; no frontier worker ran.

## Operational notes

- A full `tools/nightly.py` / `regress_batch.py --all --jobs 4` run started at 03:00 on 2026-12-18 and was still visibly active after 08:00, but no `build/nightly/RUNNING` file existed (the run predated the D9 merge, so the running process did not carry the new marker). Lane B initially paused, resumed two already-required workers at 08:33 when memory recovered, and expanded at 08:36 only when the regress was at 6484/6502 with 5.5 GB free. The regress reached `done 6502 in 20205s` at about 08:39 UTC.
- At 08:48 `tools/hooks/guard.py` in the main checkout was modified concurrently by another session/the user (lane-A worktree detection). It was not written by a lane B worker; workers were fenced throughout. That change allowed this required note to be written in `ogp4-devin`.
- A zero-byte untracked `nul` appeared in the main checkout at 09:04 during the six-worker batch, apparently a Windows shell redirection artefact from the build path rather than a source write. It is still present and left for the lead/owner to remove or rule on.
- The main checkout advanced to checkpoint 8b (`f0b03684`) while the 2026-12-19 recovery batch was finishing. The last two lane B accept files (`0x004ae2c0`, `0x00524568`) were still untracked `work accept` outputs at note time.

## For the lead

- Coverage waiver request: `0x004c6550` blocks `0x4c6687`, `0x4c67bb` and directions `0x4c6674:taken`, `0x4c67a8:taken`; the original faults on the required `index>=count` path. Candidate in `build/scratch/004c6550/cand.cpp` is otherwise ready (1500/1500 valid).
- Layout request: renderer state-queue object used by `0x0044cc80`, `0x0044d290` and `0x0044d310` (global `0x00a4dc28`): `Current34[256]@0x34`, `Flags434@0x434`, `Slot574[256]@0x574`, `Pending674[256]@0x674`, `Count@0xe74`, TSS tables `0xe78..0x1f78` (incl. `Pending1778@0x1778`, `Count1f78@0x1f78`), stage arrays `0x1f7c/0x1f9c`, dirty `0x1fa4`, bound pointers `0x1fb0/0x1fc0/0x1fd0/0x1fd4`, device ptr `IDirect3DDevice8@0x8`; or a ruling that shared fill for large pointer blocks is deterministic across the two runs.
- Harness/idiom ruling wanted for `0x004aaae0`: a regs function with 52 stack arguments whose original scratches caller-owned entry-esp argument slots (entry+4, +0xcc, +0xd0). The body otherwise matches outputs bit-exactly; the missing piece is how the harness lays out more than six stack arguments for regs specs / how a candidate can write those slots.
- Provisional names proposed above: `RendererResources_ReleaseAll` (`0x004bc8c0`), `CAAudioDriverBase_Constructor` (`0x005a7f80`), `MenuInput_PollMouse` (`0x005c7eb0`), `RendererResources_Release` (`0x004eb480`), `RenderStateQueue_Reset` (`0x0044cc80`), `R2_ProjectBoundingBox` (`0x004aaae0`), `Spray_UpdateCameraEmitter` (`0x00494690`), `RenderObject_ReleaseAll` (`0x004fab60`), `Keys_PollViewMode` (`0x00524568`), `MeshFile_ReadMatrixSection` (`0x00455d50`).
- Strengthen requests: the repeated 16 unvaried bytes at `0x009ee120+4`, `0x00b47c20+4`, `0x00b47c40+8` (`0x004bc8c0`, `0x004eb480`, `0x004e8b50`, `0x004fab60`); `0x004545e0` texture-manager slot table `Buffer04` null branch `0x454730:taken`; `0x004d9350` globals `0x006033fc`, `0x006039d4`, `0x00679be4`; `0x00494690` camera/matrix and table state; `0x00524568` safe `0x00525752` idiv domain plus about 823 bytes of callee-read save/mode state; `0x004ae2c0` vertex-buffer/cache correlation.
- Ruling/cleanup wanted on the zero-byte root `nul` artefact.

## Next

- Continue `--min-size 513 --callees-done --capture-first` until it returns empty, then move down the documented claim order.
- Keep the four-worker cap while a Claude wave is active; use six only when none is.
- Retry genuine model-failure deferrals on the free ladder; the three deferrals here instead need the lead rulings/layouts above.
