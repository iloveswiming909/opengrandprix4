# Devin Session 2026-12-19 (Lane B, continuation)

Main checkout `opengrandprix4`; lane B resumed after reviewing `docs/devin/SESSION-2026-12-18-laneb.md` and the lane-A notes. Goal `race`. No stop markers were present (`state/INGAME`, `state/STOP`, `build/nightly/RUNNING` all absent). A Claude/lead batch was visibly active at the first launches, so the four-worker budget applied. Free memory before launch was about 4.26 GB; later samples were 4.16 GB at 17:33 UTC, 3.32 GB at 17:41 UTC, 4.14 GB at 17:56 UTC, 4.08 GB at 18:02 UTC, and 3.70 GB at 18:48 UTC.

## Workers

| Worker | Batch | Function / filter | Result | Attempts | Wall |
|---|---|---|---|---|---|
| dv044 | >512, callees-done+capture-first | 0x00453630 | ended without a summary after one recorded failed emu attempt; still `claimed` | 1 recorded | about 19 min |
| dv045 | >512, callees-done+capture-first | running | - | - | - |
| dv046 | >512, callees-done+capture-first | 0x0055278a | accepted | 1 | about 22 min |
| dv047 | >512, callees-done+capture-first | 0x004f9aa0 | accepted | not in summary | about 15 min |
| dv051 | >512, callees-done+capture-first | 0x004527b0 | accepted | 1 | about 15 min |
| dv052 | >512, callees-done+capture-first | 0x0048ef70 | accepted | 1 | about 6 min |
| dv053 | >512, callees-done+capture-first | 0x00452dc0 | accepted | 3 | about 46 min |

Filter for each: `--min-size 513 --callees-done --capture-first`, N=1 COUNT=1 CAP=4.

`dv046` accepted `0x0055278a` (`src/gp4/asm/0055/0055278a.cpp`, ledger `accepted`). It proposes the provisional name `Fx_SpawnBurst`: the function spawns particle records into free slots of the `0x854414` effect table; eax is the template index of the 13 `0xe0`-byte effect templates at `0x866248`, esi is the owner object, `DAT_00866dc0` is the burst countdown, `DAT_00866e45` the spawned flag, and stc reports a full table or spawn-limit pass. Useful idioms reported: compose lead-authored layouts rather than treating the owner as a whole car record; persistent `gp4::Regs` plus mirrored eax models the eax-eating RNG callee; `imul`+`shrd` is the low32 of the signed 64-bit product shifted right; pushal/popal regs routines can leave the input `Regs` GPRs untouched and merge only flags.

`dv047` accepted `0x004f9aa0` (`src/gp4/c/004f/004f9aa0.cpp`, ledger `accepted`). It proposes the provisional name `Tables_RebuildFromGroups` (behaviour-only evidence: heap-allocates all object tables from Count30/Count54, rebuilds weight/offset/index/kind arrays from group counts 0x34/0x38/0x3c, seeds n54 fixed-size records). Idiom: for thiscall heap-table builders pin count fields 0x30/0x34/0x38/0x3c/0x54 and weight fills so sums stay in bounds; HeapAlloc sizes vary per slot and must match the disassembly one by one; the last HeapAlloc result returns in eax.

`dv051` accepted `0x004527b0` (`src/gp4/c/0045/004527b0.cpp`, ledger `accepted`). It proposes the provisional name `CollisionGrid_ScanTriangles`: the function iterates collision-mesh triangles `[0x9fb0bc]`/`[0x9fb0c4]`, bounds-checks x/z against grid bounds `0x63ede4..0x63edf8`, converts the triangle extent to a clamped cell range and invokes the caller's callback per covered cell. Sole caller `0x00452dc0` passes count callback `0x00452c30` and fill callback `0x00452c60`. Idioms: pin real function-pointer arguments by address (`u32{=0x00452c30,0x00452c60}`) so both sides execute image code; use exact mostly-sets such as `u32{=1,2}` where loose sets break index clamps.

`dv052` accepted `0x0048ef70` (`src/gp4/c/0048/0048ef70.cpp`, ledger `accepted`). It proposes the provisional name `CCarDynamicTexture_InitRectTable`: the only caller is `CCarDynamicTexture_CreateVertexBuffer`; the function sets the object's slot-count field at `+0x8b24` to 14 and fills each slot through rect-slot writer `FUN_0048ed40`. Idiom: MSVC builds large fastcall stack-arg lists as two 16-byte scratch blocks written through esp/ebp plus two pushes; `gp4::thiscall_` handles the edx slot so calls read as plain ten-argument calls.

`dv053` accepted `0x00452dc0` (`src/gp4/c/0045/00452dc0.cpp`, ledger `accepted`) after three attempts: emu PASS 200/200 cases, 43/43 blocks, 45/50 branch directions. It is the collision-grid builder, calling `0x004527b0` for count/fill passes plus CRT ceil/ftol/qsort. Important resolution: the persistent `caller-owned stack memory differs` failure was not only missing arg-slot writes; the compiled candidate itself spilled temporaries into dead argument slots. The accepted candidate captures incoming argument bit-patterns at entry, and a `static __declspec(noinline)` marking helper first restores those bits into the slots, then performs the marking-counter writes, making final slot contents bit-exact either way. The five uncovered branch directions are count==0 skip paths.

`dv044` ended with an empty completion notification. Its one recorded attempt on `0x00453630` failed only at `caller-owned stack memory differs`; the ledger row remains `claimed`, so it was not re-claimed here. Per the lane rules its lease can expire or the lead can sweep/defer it.

## Operational notes

- Externally launched lane B workers are active beyond this session's control. `dv050` accepted `0x00457710`; at 18:02 UTC `dv062` (`0x00535ccf`), `dv063`, and `dv064` (`0x0053d636`) were visibly running. At 18:48 UTC an external `dv073` was probing `0x005b8ec0`.
- Because external IDs now reach at least `dv073`, no replacement was launched after either `dv052` or `dv053`. If this session launches any further worker, first re-scan active IDs; currently `dv074` is the minimum safe-looking next ID, but even that must be rechecked.
- Pre-existing scratch files for `dv044`, `dv046` and `dv049` predate this session's launch. The accidental overlap of `dv044`-`dv046` with stale earlier scratch use is recorded here rather than hidden.
- `dv052`/`dv053` were launched when memory was about 4.14 GB and only one worker from this session was visible. The external higher-ID workers appeared afterwards.

## D11 measures

- Summarised completions so far: 5 accepts / 5 workers (`dv046`, `dv047`, `dv051`, `dv052`, `dv053`). `dv044` is excluded as an errored/no-summary worker, matching the prior session's treatment of dv038.
- No INCONCLUSIVE verdict reported.
- Frontier accepts / quota: none.

## For the lead

- `0x00453630` is still `claimed` by no-summary worker `dv044` after one failed emu attempt (`caller-owned stack memory differs`). Either let the lease expire or sweep/defer it; candidate archive is `build/scratch/00453630/v1.cpp`.
- Strengthen `0x004f9aa0`: widen weight fields 0x44-0x50 to `i32[0..2]` with `Count54 >= 2*Count30` to cover the inner-scatter backedge `0x4f9bd2:taken`.
- `0x00452dc0` has five uncovered branch directions reported as the count==0 skip paths; no waiver was requested by the worker, but the exact set may be useful if coverage is reviewed.
- Provisional names proposed: `Fx_SpawnBurst` for `0x0055278a`; `Tables_RebuildFromGroups` for `0x004f9aa0`; `CollisionGrid_ScanTriangles` for `0x004527b0`; `CCarDynamicTexture_InitRectTable` for `0x0048ef70` (evidence above).

## Next

- Record dv045's outcome; do not refill while external higher-ID workers are active.
- Before any future launch, scan the currently active `GP4RE_AGENT=dv*` IDs again.
