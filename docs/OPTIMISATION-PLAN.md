# OpenGP4 Workflow Optimisation Plan

Dec 7, 2026 · @Lee

## Summary

The goal is an executable that behaves exactly like `GP4.exe` and builds from readable source with a modern compiler. It is not a byte-for-byte copy. Byte matching would need the original 2002 Visual C++ 6 toolchain, and it is not required to prove behaviour. Behaviour is proven twice: each function against the original in the emulator, then the whole game by running the same AI race on the original and on the rebuild and comparing telemetry (milestone M3). The biggest speed-up within that goal is to stop writing emulator test inputs by hand and verify on game states recorded in the running game. Alongside that, the 16 GB desktop should hold the single ledger and do all building and verifying, and names and shared types should land when a function is accepted, not in a later pass.

The changes, ranked by expected gain:

| ID | Change | Why it is faster | Needs |
| --- | --- | --- | --- |
| C1 | Verify on real game states instead of hand-written inputs: capture snapshots at many more call sites (menus, session load, race, replay), generate input layouts from the shared headers, and derive suggested specs from how callers use each function | Hand-written specs dominate the work: most of `worker.md` and most deferrals are about input layouts, COM models and coverage. Replay on captured states (tier T1r) already works for the simulation (sessions `c3h` and `c4`) | Capture runs on the desktop with the hook DLL; a header-to-layout generator |
| C2 | Desktop runs the single ledger, all builds and verification, the worker waves, captures and nightly token-free jobs. Laptop becomes lead, reviewer and thin client | Since the fork, every accept has come from the 4 GB laptop at 1-2 workers. Two unsynced ledgers block `gp4re export` | OpenSSH on Windows; a remote mode in `gp4re` |
| C3 | Work class by class with shared headers; names and types land at accept time | 61 names across about 6,000 accepts. Per-file `Unknown_<addr>` structs mean every file gets revisited. With no byte matching to force natural code, readability has to be a rule | AGENTS.md rule 3 rewritten; a layout and type agent |
| C4 | Fix function boundaries once by reconciling three sources: the own analyser, Ghidra, and vtable and call-target scans | Truncated extents cause 16 of R5's 35 deferrals. Missing and false starts keep coming back (81 and 42 restored; about 30 false starts in R2) | Ghidra headless on the desktop |
| C5 | Slim the worker protocol to an 8 KB core in the agent definition; `work show` adds only the topic modules a function needs | Every worker reads 43.7 KB of protocol and notes today, mostly spec grammar its functions never use | None |
| C6 | Compare only the outputs some caller reads (caller liveness) | Removes the deferrals for stack-dependent PF, AF and `ecx`, and the flag-emulation clutter in asm-track code | Lead ruling plus a liveness analysis |
| C7 | Incremental regress keyed on each function's dependencies; full regress nightly | A full regress takes 3 h 15 min at 4 jobs, and checkpoints wait on it | A dependency fingerprint per function |
| C8 | Run token-free automation around the clock on the desktop: twin script, overnight `work probe` runs that pre-check generated specs for the next wave, Ghidra re-export with recovered types | Both machines share one Claude usage limit, so CPU-only work is the free capacity | Task Scheduler jobs |
| C9 | Bulk naming from community knowledge: GP4PP, the GP4Builder track structure, F1GP and GP2 track documentation | Names unblock readability and give the claim order something to group by | One Opus pass, then cheap batches |

The implementing chat should treat each ID as a work item and follow the phases in the roadmap section. It should pass each phase's acceptance check before starting the next. One owner decision remains: the publishing stance now that an official GP4 rerelease is coming (see the shortcuts section). The project description should also change from "byte exact source code" to something like "behaviourally exact, readable source that builds a standalone GP4".

## Current workflow (repo state, 7 December 2026)

The pipeline is a lead plus a worker swarm built around a behavioural oracle. Workers claim functions from a SQLite ledger and write one C++ file per function. `work try --accept` then runs lint, an MSVC build, a shape audit and differential emulation in Unicorn: 200 or more generated cases, at least 90% block and 70% branch coverage, and every register, flag and touched byte compared bit for bit. A twin script retries address-shifted copies first, models escalate from Sonnet to Opus, and checkpoints reach `main` through pull requests.

| Item | Value | Where it comes from |
| --- | --- | --- |
| Ledger (desktop) | 5,700 accepted, 307 accepted-runtime, 119 deferred, 2,394 to do; 32.3% of game-code bytes | `docs/HANDOFF.md` |
| Left to do by region | R2 renderer about 1,236; R5 507; R3 433; R1 1 | `README.md` status (October), laptop session 2 |
| Names | 61 (6 confirmed) plus 8 in R5 | `progress/symbols.txt`, `docs/laptop/names-r5.txt` |
| Laptop throughput | 167 accepts in one session with 2 Sonnet workers; about 1.6M worker tokens, 9.6K per accept. The head band rose from 4.6K to 11K per accept as easy functions ran out | `docs/laptop/SESSION-2026-12-07-2.md` |
| Desktop output since the fork | Infrastructure only (regress, restored starts, analysis fixes); no worker wave yet | `docs/HANDOFF.md` |
| Cost of one verify | 2-6 s for simple functions; 300 s wall-clock cap; replay tries take minutes; 280 MB to 1.3 GB per worker | Session notes |
| Build | One `cl` call takes about 2 s under Wine; a cold whole-set build takes 3.3 h on one laptop core | `docs/SESSION-2026-12-06-linux.md` |
| Full regress | 4,144 functions in 3 h 15 min at `--jobs 4` on the desktop | `docs/HANDOFF.md` |
| Worker protocol | `prompts/worker.md` 33.5 KB plus `docs/laptop/worker-notes.md` 10.2 KB, read by every worker | Repo |

What slows it down:

1. **Spec work dominates.** Most of `worker.md`, and most deferrals, are about making the emulator run the original: input layouts, COM and DirectX models, Win32 stubs, coverage exemptions and stack-dependent flags. Of R5's 35 deferrals, 16 are truncated extents, 6 are oracle or COM gaps, and the rest wait on layouts or callees.
2. **The strong machine is idle.** All 200 accepts since the fork came from the 4 GB laptop running one or two workers.
3. **Two ledgers.** The desktop and laptop SQLite ledgers are never synced, `gp4re export` is frozen, and reconciling them is left to the owner.
4. **Readability is postponed.** Accepted code works at the level of registers and offsets, with per-file `Unknown_<addr>` structs and `FUN_` names. A second pass is already owed on about 6,000 files.
5. **Analysis drift.** Missing starts (81, then 42 more restored), truncated extents and false starts keep producing deferrals and rework.
6. **Two compilers.** The reference is MSVC 19.44 on the desktop, but the laptop runs 19.52 under Wine, and parity-flag failures were traced to 19.52.

## Agent rules review

Keep the rules that make autonomy safe (the verifier decides, write fences, honest deferral). Change the one rule that most hurts readability (rule 3's "naming and structs later"). Drop the house rules that exist only to work around tooling gaps; fix the tooling instead.

### AGENTS.md "Rules that survive compaction"

| Rule | Verdict | Reason | Change |
| --- | --- | --- | --- |
| 1. `Grand-Prix-4/` is read-only; no original bytes in git | Keep | Cheap, and protects the owner legally | None |
| 2. Only GP4's own code; wrapper sections out of scope | Keep | Correct scoping | None |
| 3. One goal at a time; mechanical first; naming, structs and modernisation are later passes | Change | One goal at a time is right (the MW2 lesson). Postponing names and structs is what produces 6,000 files of `FUN_` names and `Unknown_<addr>` structs that all need a second visit. Matching decompilations such as LEGO Island name and type as they go, one class at a time | Keep "one goal". Replace the rest with: shared types from `include/gp4/types/` and evidenced names are written at accept time; modernisation (portable maths, refactors) stays a later pass |
| 4. The verifier decides; never claim parity from reading code | Keep | The core of the method | Applies equally to the whole-game telemetry check |
| 5. Workers write only `build/scratch/`; only `work accept` writes `src/`; only the lead edits shared files | Keep, adjust | The fence is good, but it blocks the layout author from `specs/layouts/` although `prompts/layout.md` allows it, so the lead installs drafts by hand | Add a `gp4-layout` agent type allowed to write `specs/layouts/` and `include/gp4/types/`. Have the tool number scratch files (below) |
| 6. Calls to unreconstructed functions go through original addresses | Keep (emu track) | The emulator and hooks need it | In the standalone build, calls link by symbol to the reconstructed functions |
| 7. x87 fidelity: `gp4::x87::*`, no `<math.h>`, no `volatile`, no inline asm | Keep (asm track) | Bit-exact x87 depends on it | None; the standalone build keeps x87 code generation (/arch:IA32) |
| 8. Names need evidence | Keep, cheaper | Right standard, but naming is stalled at 61 | Allow provisional names from strings, vtable class, RTTI-like strings and community documents in bulk batches (C9); confirm later |
| 9. Library and compiler code excluded | Keep, automate | Correct, but triage costs model time | Identify by signatures built from the real libraries (zlib, libpng 1.0.5, the VC6 CRT, D3DX8) in Ghidra's Function ID |
| 10. Defer honestly | Keep | An explained blocker is worth more than a forced pass | Add: when 3 or more deferrals share a blocker, the lead fixes it before further claims in that family |

### Worker protocol, playbook and house rules

| Rule | Verdict | Reason | Change |
| --- | --- | --- | --- |
| Every worker reads all of `prompts/worker.md` (33.5 KB) plus `worker-notes.md` (10.2 KB) | Change | About 11K tokens per worker before any work, mostly D3D, DirectInput, replay and spec grammar a given function never touches | 8 KB core in `.claude/agents/gp4-worker.md` (part of every worker's shared prompt prefix, so it is cached). `work show` appends only the modules a function needs, chosen from its imports, COM slots, x87 use and track (C5) |
| "List the folder before every Write; never overwrite a `vN.cpp`" | Drop | Workers broke it 4 times in one session; it also costs a tool call per attempt | Workers always write `build/scratch/<addr>/cand.cpp`; `work try` archives it as the next `vN.cpp` itself |
| Compare all seven GPRs and all six arithmetic flags on `regs` routines | Change | Causes the stack-dependent PF, AF and `ecx` deferrals (0x5c2450, 0x5a7740, 0x5aaf70) and fills asm-track code with parity helpers nobody reads | Compare what some direct caller reads, from a liveness scan of every call site. Keep full comparison only for functions with indirect or unknown callers, and make the hook restore the same set (C6) |
| 200 cases, 90% block and 70% branch coverage per function | Keep (emu track) | Needed for behavioural evidence | Let captured game states (C1) count toward coverage, as tier T1r already does |
| Regress every accepted function at each checkpoint | Change | 3 h 15 min on the desktop; at most 50 per batch on the laptop | Re-verify only functions whose recorded dependencies (headers, layouts, runtime, gate version) changed; full regress nightly on the desktop (C7) |
| Audit 1 in 20 new accepts | Keep, refocus | Catches register transliteration and invented names | Add lint checks for readability: no new `Unknown_<addr>` struct when a shared type covers the offsets; naming-convention check in the style of isledecomp's `ncc` |
| Haiku trial before each band | Drop | The owner has already ruled Haiku out | Remove from `prompts/lead.md` and `docs/WORKLOAD.md` |
| Ledgers never synced; `gp4re export` desktop-only and frozen until the owner reconciles | Drop | A symptom of the split ledger | One ledger on the desktop (C2) |
| Spec slips do not use up an attempt | Keep, enforce | The laptop saw slips counted as attempts | `work try` refunds attempts that fail at spec parsing |
| Workers read no other docs or tool source; the lead reads only JSON summaries; prompts change only at checkpoints | Keep | Good token discipline | None |

## Finding and verifying functions

The projects that produce readable code work one class at a time with shared headers, and feed what they learn back into the disassembler so each function starts from a better draft than the last. Behavioural projects such as re3 and gta-reversed also prove their work in the running game, the approach this repo's hook DLL already follows. GP4 already uses reccmp's `// FUNCTION: GP4 0x...` annotation, so the conventions carry over without byte matching.

### Methods to import

| Method | Who uses it | How it fits GP4 | Effort |
| --- | --- | --- | --- |
| Verify on recorded game states (C1) | This repo's replay sessions `c3h` and `c4` (tier T1r); re3 and gta-reversed swap reversed functions into the running game | Capture snapshots at many more sites: front end, session load, race, pit stop, replay, renderer entry points. Any function called inside a captured one gets real entry states automatically. Hand-written specs then cover only the paths the recordings miss | Medium: capture config and runs on the desktop |
| Layouts generated from shared headers | None found; follows from C3 | One source of truth: `include/gp4/types/*.h` plus field annotations (ranges, nullable, real vtable) generate `specs/layouts/*.json`. Writing a type once gives both the readable struct and the emulator input | Medium |
| Specs suggested from caller usage | This repo's `work show` already prints how callers use outputs | Extend it to propose argument domains from the call sites (constants passed, ranges checked, pointer sizes from the largest offset) and pre-check them with `work probe` overnight (C8) | Low to medium |
| Header first, class by class | LEGO Island and LEGO Racers ([reccmp](https://github.com/isledecomp/reccmp)): `// VTABLE:` and `// SIZE` annotations, one header and one `.cpp` per class | Claim all methods of one vtable cluster together. One worker writes the class header once and every method uses it. The laptop's `tools/t3/boundaries.py` already maps 68 vtables and their method spans | Low |
| Ghidra round trip | reccmp's Ghidra import script; [rebrew](https://github.com/maci0/rebrew) `sync --pull-structs` | After each checkpoint, push accepted names, signatures and shared structs into the Ghidra project, then re-export pseudocode for the todo functions. Each wave starts from better pseudocode | Low to medium (`tools/ghidra/ExportDecomp.java` exists) |
| Skeleton from pseudocode | rebrew `skeleton --decomp --xrefs` | The context packet always carries typed Ghidra pseudocode as the starting draft. Today it is included only "if cached" | Low once Ghidra runs nightly |
| Readability lint | LEGO Island's `ncc` naming-convention checker and `decomplint` | Fail accepts that add an `Unknown_<addr>` struct where a shared type covers the offsets, or that break naming conventions. With no byte matching, this is what keeps code natural | Low |
| Whole-game behaviour check | Milestone M3 in `docs/STRATEGY.md` | Same AI race with hooks off and on, telemetry compared. Later the same race on the standalone build. This is the final proof of identical behaviour | Medium: per-tick telemetry site and car-state layout |

### Finding function boundaries (C4)

Fix boundaries once, before the renderer push, instead of deferral by deferral.

1. Build one start list from three independent sources: the own recursive-descent analyser, Ghidra's auto-analysis, and the vtable and call-target scans (`tools/t3/boundaries.py`, call targets in accepted sources).
2. Flag every disagreement: a start in one source and not another, an extent that runs into a start, a fall-through into an excluded start. The laptop's REQUESTS.md already describes the fall-through pattern (14 functions).
3. The lead rules on the list once, with evidence, and applies it with `tools/add_starts.py` and `tools/reextent.py`. Rules: absorb false starts reached only by fall-through; model real second entries as separate functions.
4. Re-run after each analysis change; it is deterministic and costs no tokens.

### Choosing the next function

Today `work claim` orders by priority, then pending callees, then size. Change it to:

1. **Twins first**: the script, as now.
2. **Class clusters** for C++ (R2, R5): claim a vtable's methods together, constructor and destructor first, since they reveal the layout.
3. **Bottom-up inside a cluster**: leaves before callers, so callees are already named and typed.
4. **Race coverage** for the simulation: weight functions that run in a race once milestone M2 is redone (HANDOFF item 4).
5. **Size bands** decide only the model and cap, not the order.

## Desktop and laptop split

Move all compute to the desktop and give the laptop the work that needs judgement but little CPU. Since the fork, the 4 GB laptop has produced every accept while the 16 GB desktop did infrastructure; this split reverses that.

[diagram in the owner's copy: proposed machine split · desktop computes, laptop steers]

Every try, regress and in-game check runs on the desktop against one ledger. The laptop reaches it by remote control or SSH, and both machines meet in pull requests.

### Desktop (Windows 11, Ryzen 5 2600, 16 GB, GTX 1070)

- Holds the only `state/gp4re.sqlite`. Claims from either machine go through it, so `gp4re export` is unfrozen and nothing needs reconciling later.
- Runs the lead session and 4-6 workers. HANDOFF measured regress workers at 100-350 MB and found 4 jobs safe; start at 4 workers and add more while at least 3 GB stays free.
- Runs in-game checks natively. The hook DLL, coverage import (M2), captures and the M3 telemetry diff need the game running, and Windows with a GTX 1070 sidesteps the Direct3D 8 under Wine risk.
- Runs token-free jobs from Task Scheduler: incremental regress after each merge, a full regress nightly, the twin script, overnight work probe runs that pre-check generated specs, a Ghidra re-export with the latest names and types, and a progress report.

### Laptop (Linux Mint, 4 GB)

- The owner's control point: `claude remote-control` into the desktop lead, which is already how the desktop is driven.
- A second Claude session for low-CPU judgement work: shared headers and layouts (C3), bulk naming from community sources (C9), readability audits and T3 research. Its output lands as pull requests that the desktop picks up at its next checkpoint.
- Optionally 1-2 workers with a `GP4RE_REMOTE` setting, so that `work claim`, `try`, `probe`, `accept` and `defer` run on the desktop over SSH. One ledger, one compiler.
- MSVC 19.52 under Wine is retired, and with it the 19.44 versus 19.52 differences.

### Repo changes

- `gp4re`: a remote mode over SSH to the desktop's OpenSSH server (an optional Windows 11 feature).
- `docs/LAPTOP-TASKS.md` and `docs/HANDOFF.md`: replace the R5 region fence with this role split. Copy the laptop's R5 ledger rows into the desktop ledger once; the regions never overlapped, so it is a row copy.
- Both sessions draw on the same Claude plan, so a second session adds parallelism, not budget. Spend it on work that unblocks many functions at once (types, names, boundary rulings), not on more workers.

If the laptop must stay independent, keep the R5 fence but sync ledger rows by region through a git-tracked JSONL export and import at every pull.

## Shortcuts from existing work

No public decompilation or recompilation of GP2, GP3 or GP4 turned up, so there is no code to import. The shortcuts are names and data layouts from the modding community, library signatures, and the tooling of other VC6-era PC decompilations. An official rerelease built from the original source changes the strategic picture and needs an owner decision.

| Resource | What it gives | How to use it | Value |
| --- | --- | --- | --- |
| [GP4PP / GP4MemLib](https://github.com/Oggo87/GP4PP) (Oggo87, MIT) | Patch addresses for this exact build; the `CarDynamicData` layout credited to René Smit and Paulo Blanco | Already a lead. Do one full pass that turns every address and field into names and shared types with evidence | High |
| [GP4 community tools](https://fongugp4.blogspot.com/p/gp4-editors-tools.html): GP4 Memory Access (Carl\_gpgames, Zaz, Öggo), CSM and TSM (Zaz), GPxPatch (René Smit), GP4 Tweaker, GP4 Fun | Code-injection points, memory maps of race state, file loaders | Ask the authors for their address lists through the Grand Prix Games forum; each confirmed address is a named function or global | High if shared |
| [GP4Builder .dat structure](https://f1virtual.blogspot.com/2011/05/step-by-step-understanding-dat-file.html) (Lo2k) | Track files split into track sectors, pitlane sectors, CC line, cameras, GP4Info and magic data | Types and names for R3's track loader and the simulation's track walkers (`TrackSegment` in the definition of done) | Medium-high |
| [ArgDocs F1GP track format](https://argtools.com/argdocs/file-formats/track), GP2 track format and Paul Hoad's GP2 track editor source ([F1GP/WC development page](https://sites.google.com/view/f1gpwc/development)) | The lineage of Crammond's track data: sections, racing line, track data header | Cross-check field meanings in GP3-heritage code; verify each against GP4 before naming | Medium |
| [Revs, fully documented](https://revs.bbcelite.com/) (Mark Moxon, BBC Micro) | Crammond's 1985 model of track sections and segments | Vocabulary only; 6502 code, nothing to port | Low |
| [GP2Mem](https://github.com/ilya-ssh/GP2Mem) | GP2 memory editor | Compare shared data structures across the series | Low |
| zlib, libpng 1.0.5, DirectX 8 SDK D3DX8, VC6 CRT | The excluded libraries in R4 and R6 | Build Ghidra Function ID databases from the real libraries to auto-exclude and name library code. In a later full relink, link the real libraries | Medium |
| [DXVK 2.4 or later](https://www.gamingonlinux.com/2024/07/dxvk-24-brings-d8vk-for-direct3d-8-support-frame-rate-limiter-adjustments-lots-of-game-fixes/) | Direct3D 8 on Vulkan under Wine | Makes in-game checks (T2) possible on Linux. Simpler still: run them natively on the Windows desktop with its GTX 1070 | Medium |
| [CMR2Decomp](https://github.com/CMR2Decomp/CMR2Decomp) and its native port [OpenCMR2](https://sourceforge.net/projects/opencmr2.mirror/) | Proof that a VC6 racing game can go from reccmp matching to an SDL3 port on Windows, Linux, macOS and Android | A model for the endgame (`gp4lift`, `libgp4sim`) and the order of work | Medium |

### The GCR4 rerelease (owner decision)

- MicroProse is rereleasing GP4 as [Geoff Crammond Racing 4](https://store.steampowered.com/app/3603740); Steam lists it as coming soon.
- [Traxion reports](https://traxion.gg/?p=110544) that GCR4 uses a modified version of the original source code, moved from DirectX 8 to DirectX 11, with a mod manager.
- Consequences:
  - Part of the "plays well on modern systems" aim will be met officially for players.
  - Its executable is a different build; the tools refuse it, as `docs/WORKLOAD.md` already notes.
  - The legal grey area in `docs/STRATEGY.md` section 7 matters more now that the rights holder is active. Keep the repository private until the owner decides otherwise.
- Worth checking at launch: if GCR4 ships with symbols, RTTI or debug strings, a BinDiff-style comparison could carry function names across to GP4.exe. That would be a large naming shortcut, but only if its licence allows that kind of analysis.

## Roadmap

Seven phases, each closed by a check the implementing chat can run. Phases 0 and 1 remove the plumbing problems that cost time whatever else changes. Phase 2 attacks the main cost, hand-written test inputs. Phase 5 is the definition of done's standalone build, proven by the same whole-game telemetry check as phase 4.

[diagram in the owner's copy: roadmap · 7 phases, each closed by a gate]

Phase 4 needs only the captures and hooks, so it can run alongside phases 2 and 3 on the desktop.

### Files and tools by phase

| Phase | Touches |
| --- | --- |
| 0 | `gp4re/work.py` and `gp4re/db.py` (remote mode, scratch archiving to `vN.cpp`, refunds for spec slips); `gp4re/verify.py` (per-function dependency fingerprints); `.claude/agents/gp4-worker.md` and `prompts/worker.md` split into a core plus `prompts/modules/*.md`; `tools/hooks/guard.py`; `prompts/lead.md`, `docs/WORKLOAD.md`, `docs/HANDOFF.md`, `docs/LAPTOP-TASKS.md`; remove the T3 byte-matching track from `AGENTS.md`, `docs/STRATEGY.md` and `docs/HANDOFF.md` |
| 1 | `gp4re/analyze.py`; `gp4re/ghidra.py` (Linux headless as well as `.bat`, nightly export); `tools/add_starts.py`, `tools/reextent.py`, `tools/t3/boundaries.py`; a new reconciliation report; Function ID databases under `toolchain/` |
| 2 | `hook/` and `gp4hook.ini` (`[snapshot_sites]` across front end, session load, race, replay); `gp4re/capture.py` (import, derived states); a header-to-layout generator writing `specs/layouts/`; `gp4re/work.py` (`work show` spec suggestions from call sites); overnight `work probe` jobs |
| 3 | `work claim` ordering by class cluster; `include/gp4/types/`; a new `.claude/agents/gp4-layout.md`; readability lint in the verifier |
| 4 | `gp4re/shape.py` and `gp4re/emu.py` (liveness-based output sets); `hook/src/adapter.cpp` (restore the same set); `gp4re/runtime.py` |
| 5 | A build that links every `src/gp4/**` file directly (calls by symbol, globals defined in `.data`); extracted data tables; the VC++ runtime, D3DX8, zlib and libpng linked in; `docs/LIFT_DESIGN.md` |
| 6 | `src/gp4/**` (shared types and names replace offsets and `Unknown_<addr>` structs); `progress/symbols.txt` through `gp4re export` |

### If things go differently

- **Captures under-deliver** (for example, the renderer does not run in the captured states). Keep hand-written specs for those families, and put the layout author on the most-requested layouts first.
- **A function differs in-game but passed the emulator.** Treat it as a gap in the emulator model: requeue it, add a capture site that reaches it, and add the case to the regression tests.
- **Usage limits bite.** Cut workers before cutting phases 0 and 1; they save tokens on every later function.
- **Byte matching becomes wanted later.** Nothing here rules it out. Accepted sources keep their `// FUNCTION:` annotations, so a matching pass with the original compiler could start from them.

Each phase ends as now, with a checkpoint pull request and a session note that records tokens per accept. The HANDOFF rule stays: no `/gp4-lead` wave until the owner says so.

## Sources

Repository (`iloveswiming909/opengrandprix4`, `main` at merge of PR #13, 7 December 2026): `AGENTS.md`, `prompts/worker.md`, `prompts/lead.md`, `.claude/agents/gp4-worker.md`, `.claude/settings.json`, `docs/HANDOFF.md`, `docs/WORKLOAD.md`, `docs/LAPTOP-TASKS.md`, `docs/STRATEGY.md`, `docs/RESEARCH.md`, `docs/VERIFIED.md`, `docs/SESSION-2026-12-06-linux.md`, `docs/laptop/SESSION-2026-12-07-2.md`, `docs/laptop/worker-notes.md`, `docs/laptop/REQUESTS.md`, `progress/report.json`, `README.md`, sampled sources in `src/gp4/`.

Decompilation tooling and projects:

- [reccmp](https://github.com/isledecomp/reccmp) and the [LEGO Island tools README](https://git.mattkc.com/isledecomp/isle/raw/branch/master/tools/README.md)
- [LEGO Racers decompilation](https://github.com/isledecomp/racers)
- [CMR2Decomp](https://github.com/CMR2Decomp/CMR2Decomp) and [OpenCMR2](https://sourceforge.net/projects/opencmr2.mirror/)
- [rebrew](https://github.com/maci0/rebrew)
- [DXVK 2.4 adds Direct3D 8](https://www.gamingonlinux.com/2024/07/dxvk-24-brings-d8vk-for-direct3d-8-support-frame-rate-limiter-adjustments-lots-of-game-fixes/)

GP4 and Crammond community:

- [Geoff Crammond Racing 4 on Steam](https://store.steampowered.com/app/3603740); [Traxion on the GCR4 mod manager and source](https://traxion.gg/?p=110544); [Traxion on DX11 and modding](https://traxion.gg/?p=108059)
- [GP4 editors and tools list](https://fongugp4.blogspot.com/p/gp4-editors-tools.html)
- [GP4 .dat track file structure](https://f1virtual.blogspot.com/2011/05/step-by-step-understanding-dat-file.html)
- [GP4PP](https://github.com/Oggo87/GP4PP)
- [ArgDocs F1GP track file format](https://argtools.com/argdocs/file-formats/track); [F1GP/WC development resources](https://sites.google.com/view/f1gpwc/development)
- [Revs, fully documented source](https://revs.bbcelite.com/)
- [GP2Mem](https://github.com/ilya-ssh/GP2Mem)

The web sources were read through search results; page fetches were unavailable during this session, so check each link before relying on a detail.
