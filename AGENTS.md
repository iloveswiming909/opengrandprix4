# AGENTS.md - GP4 reverse-engineering workspace

Canonical operating guide for every agent (Claude Code, Codex, ...) and human
working here. `CLAUDE.md` only points here.

**Goal:** recover Grand Prix 4 (`GP4.exe`, 2002, Geoff Crammond / Simergy,
32-bit x86) as readable C++ whose behaviour is *proven* equal to the original,
function by function, starting with the simulation core - then lift that into a
standalone library (`libgp4sim`).

**Definition of done (the user's, 2026-10-22):**
1. Every function of GP4's own code - core, legacy, renderer and mixed - is readable C++ proven
   identical. Only third-party libraries (Visual C++ runtime, D3DX8, zlib, libpng) are left out.
2. It is code a person can work with: real names, structures (`CarRecord`, `TrackSegment`, ...)
   instead of raw offsets, normal function signatures, named variables instead of reads at original
   memory addresses. This naming/structure pass matters as much as the decompiling.
3. It builds into a standalone exe: the data tables extracted, the real VC++ runtime, D3DX8, zlib
   and libpng linked in; art and sound still come from the user's install.
Current order: the simulation first (goal `sim`, verified on real game states captured by the
in-game hook), then the rest.

## Map

| Path | What | Who writes |
|---|---|---|
| `Grand-Prix-4/` | the user's GP4 install - **read-only input, never modified, never committed** | nobody |
| `gp4re/` | the pipeline (`python -m gp4re ...`) | lead / humans |
| `state/gp4re.sqlite` | shared analysis + work ledger + names (WAL, atomic claims) | the tools |
| `analysis/` | generated fingerprint, function list, Ghidra exports | the tools |
| `src/gp4/{asm,c}/XXXX/<addr>.cpp` | accepted reconstructions, one function per file | `work accept` only |
| `src/gp4/runtime/` | registry bounds, `gp4_call_regs`, freestanding CRT shims | lead |
| `include/gp4/` | `gp4.h` conventions, `x87.h` bit-exact primitives, `types/` recovered layouts | lead |
| `specs/layouts/` | emulator input layouts for pointer arguments | lead |
| `build/scratch/<addr>/cand.cpp` | worker candidate (`work try` archives each try as `vN.cpp`) | workers |
| `hook/` | in-game harness (`dinput8.dll` proxy) | lead |
| `.claude/agents/gp4-worker.md` + `prompts/modules/`, `prompts/lead.md` | the worker protocol (core + topic modules), the lead playbook | lead |
| `docs/DEVIN-TASKS.md`, `.devin/` | the Devin session's task list, fence and worker profiles | Devin (by pull request) |
| `progress/` | committed snapshots: `regions.json`, `report.json`, `symbols.txt`, `ledger.txt` | `gp4re export` |
| `runtime/GP4/` | a COPY of the game for in-game testing | `gp4re runtime` |
| `docs/` | `STRATEGY.md` (why it is built this way), `RESEARCH.md` (the field, with sources) | humans |

## Roles

- **Lead** (one session, `/gp4-lead`, playbook `prompts/lead.md`): scopes goals,
  launches `gp4-worker` sub-agents in size bands, sweeps, settles names and
  layouts between batches, audits, exports, commits checkpoints.
- **Worker** (`.claude/agents/gp4-worker.md`: the protocol core; `work show` appends the
  `prompts/modules/*.md` a function needs): claim -> show -> write
  `build/scratch/<addr>/cand.cpp` -> `try --accept` | `defer`.
  Fenced by `tools/hooks/guard.py` to `build/scratch/`.
- **Twin script** (`tools/twin_retry.py`, run by the lead): tries an accepted twin's
  source, addresses rewritten, before any model is spent on a function.
- **Model tiers** (`docs/WORKLOAD.md` section 2, from 2026-12-19):
  1. twin script;
  2. OpenCode's free models, run headless by `tools/laneb_driver.py`; Devin SWE, then SWE Max, take over only
     while no OpenCode model can run (owner, 2026-12-22; one pool at a time, `docs/WORKLOAD.md` section 8);
  3. Claude Opus for the deferrals the lead picks;
  4. defer.

  Until 3 January 2027 (owner, 2026-12-22) Claude Sonnet workers also fill driver slots the free pools cannot
  (`--claude-fill`, `docs/WORKLOAD.md` section 8).

  No Haiku (both trials, `docs/WORKLOAD.md`). Sonnet waves only if the driver cannot run. A function moves up
  one tier only after failing its cap. The lead runs on Opus and reads only JSON summaries, the driver's
  report and sweeps. Checkpoints go to `checkpoint/*` branches and reach `main` through pull requests.
- **Sessions** (`docs/WORKLOAD.md` section 8; `docs/PLAN-2026-12-19-devin-first.md`):
  - lane B: `tools/laneb_driver.py` runs OpenCode workers headless on every function, or Devin SWE workers when
    no OpenCode model can run; the lease in `tools/laneb_pool.py` lets only one pool run lane B at a time;
  - Devin lanes A1 and A2: engineering by pull request from their own worktrees (`docs/DEVIN-TASKS.md`);
  - Devin lane C: specs and layouts by pull request;
  - the Claude lead: ledger authority, checkpoints, rulings, Opus retries;
  - the laptop on the Codex CLI (Devin CLI when Codex is out): proposals by pull request, no ledger
    (`docs/LAPTOP-TASKS.md`).

  Devin's SWE models use no plan usage; Fusion and frontier models do, so no Devin lane uses them.

## The loop

```
python -m gp4re work claim --count 2 --max-size 48 --context   # atomic, leased 2h
python -m gp4re work show 0x00401d80                           # context packet
python -m gp4re work probe 0x00401d80 build/scratch/00401d80/cand.cpp        # original only: are the cases valid?
python -m gp4re work try 0x00401d80 build/scratch/00401d80/cand.cpp --accept  # archive as vN.cpp, verify, commit a pass
python -m gp4re work defer 0x00401da2 "needs body layout" --needs "layout of the edx block"
```

A try links only the runtime and the candidate (reconstructions call each other through original
addresses); the commit links the whole set once. A standalone `work accept` reuses a passing try
whose fingerprint (candidate, gp4re, headers, runtime, specs, config) is unchanged. `regress`
builds once and runs the gates in a process pool (`--jobs`).

Gates on every try (all must pass): **lint** (annotation + one `GP4_IMPL`,
banned constructs) -> **build** (MSVC x86, `/arch:IA32` x87) -> **shape**
(callees/imports/globals vs the original; tier C fails) -> **emu** (the
original and the reconstruction run on identical generated inputs in one
Unicorn address space; return values, the registers and flags some caller
reads after the call (caller liveness, `gp4re/liveness.py`; everything when a
caller is unknown), x87 outputs and every touched byte must match, bit-exact
by default; the hook restores the scratch registers callers read and the
original provably keeps, and the gate models that restore).

## Verification tiers

| Tier | Oracle | Proves |
|---|---|---|
| T0 | build + shape audit | it compiles and touches what the original touches |
| T1 | differential emulation (`gp4re/emu.py`) | same outputs and memory effects on generated inputs |
| T2 | in-game hooks (`hook/`, `gp4re runtime`) | the game still runs identically with the reconstruction swapped in; coverage + telemetry |
| T3 | dropped (owner decision, 2026-12-08): byte matching is not a goal; see `docs/OPTIMISATION-PLAN.md` | - |

## Rules that survive compaction

1. `Grand-Prix-4/` is the user's install: never write, move or delete anything in it. Original
   bytes and assets are never committed (see `.gitignore`).
2. Only GP4's own code is analysed. Non-standard PE sections (third-party wrapper stubs) are
   out of scope; the tools exclude them and nobody works around that.
3. One goal at a time (MW2 post-mortem lesson). Shared types from `include/gp4/types/` and
   evidenced names are written at accept time: an accept uses the adopted type for offsets it
   covers and the ledger's names for its callees, not a per-file `Unknown_<addr>` struct or `FUN_`.
   Modernisation (portable maths, refactors) stays a separate, later pass.
4. The verifier decides, not the model: a function is done only when `work accept` prints
   ACCEPTED. Never claim parity from reading code.
5. Workers write only `build/scratch/`; only `work accept` writes `src/`; only the lead edits
   `include/`, `specs/`, `prompts/`, regions, names (`--force`) and exclusions. The Devin session changes
   `gp4re/`, `tools/`, `include/` and `specs/` only in its worktree, by pull requests the lead merges at checkpoints.
6. Calls to unreconstructed GP4 functions go through their original addresses
   (`gp4::cdecl_<addr, R>`, `gp4::call_regs`); never re-implement a callee inline.
7. x87 fidelity: `gp4::x87::*` for transcendental/rounding instructions, original load/store
   widths and operation order; no `<math.h>`, no `volatile`, no inline asm in reconstructions.
8. Names need evidence (strings, callers, behaviour, vtable class, community references like
   GP4PP). A name is **confirmed** (direct evidence) or **provisional** (indirect or
   behaviour-only, marked as such in the ledger and in the source's comment); provisional names may
   be written in bulk batches and confirmed later. Without evidence keep `FUN_`/`DAT_`/`UnknownXX`.
9. Library code (CRT, D3DX, zlib, libpng, dxerr) and compiler artefacts are excluded, not
   reconstructed.
10. Defer honestly. An explained blocker is a good outcome; a forced pass is not.

## Known facts (verified 2026-10-02)

- `GP4.exe` sha256 `2046f390...4a926b12`, 6,275,072 bytes, image base `0x400000`, **no
  relocations** (fixed addresses: ideal for hooks and emulation), linker 6.0.
- 12,838 functions found; 10,528 game functions queued (3,127 asm track, 7,401 C track);
  2,310 library/compiler functions excluded up front.
- Same build GP4PP targets (its patch `0x488661`/`0x488668` matches byte for byte), so GP4PP's
  addresses and `CarDynamicData` layout (credited to Rene Smit and Paulo Blanco) are usable
  leads - verify before naming from them.
- The core runs the FPU at `0x037F` (set by its own `fninit` in `0x527453`; round-down
  mode `0x077F` for table lookups). The oracle uses it and runs `0x527453` first.
- Region map: `progress/regions.json`; details and evidence: `docs/STRATEGY.md`.
