# Handoff (2026-12-07)

Read this first, then `AGENTS.md`, `docs/WORKLOAD.md` and `docs/SESSION-2026-12-06-linux.md`.

## State

`main` at `98afb84` (PR #5). Ledger: 5,699 accepted, 307 accepted-runtime, 119 deferred,
2,353 to do; 32.57% of game code bytes on this fork's analysis (12,735 functions). Everything
accepted is verified on behaviour (T1, some T2). Nothing is byte-matched (T3).

| Date | PR | What landed |
|---|---|---|
| 12-07 | #5 | Windows PC set up (MSVC 19.44); `tools/add_tail_edges.py` (53 edges into 40 restored starts); shape audit counts base-register accesses; the parity-flag failures are MSVC 19.52, not the reconstructions; `0x005b1ab0` passes |
| 12-07 | #4 | `tools/twin_retry.py` never replaces an existing source |
| 12-07 | #3 | shape audit counts negated add/sub immediates; `work requeue` takes accepted rows; twin run accepted 32 with no model tokens |
| 12-06 | #2 | msvc-wine toolchain on Linux; `tools/seed_ledger.py` rebuilt the ledger from `progress/ledger.txt`; 81 missing starts restored |
| 12-06 | #1 | `docs/WORKLOAD.md`, `tools/twin_retry.py`, tiered lead playbook |

## Machines

| Machine | Role | Toolchain | Limits |
|---|---|---|---|
| Windows PC: Ryzen 5 2600, 16 GB, Windows 11 | main; Claude Code via `claude remote-control` | native MSVC 19.44 (VS 2022 Build Tools); run tools with `.venv\Scripts\python.exe` | ran out of memory at `--jobs 6`: use 2-3 and measure |
| Linux Mint laptop, 4 GB | backup | MSVC 19.52 under Wine (msvc-wine, `~/opt/msvc`) | `--jobs 1`, batches of 50 at most |

`state/gp4re.sqlite` is not in git. The PC holds the current copy; copy it when switching
machines (with its `-wal`/`-shm` files, Claude Code closed).

## Regress status

About 1,914 of 5,975 seeded accepts regressed; about 4,090 above `0x0044d280` not yet. Ten
laptop failures still fail on the PC (six coverage failures with 0 valid cases for the original,
two other coverage failures, one timeout, one with invalid cases); 20 laptop failures not re-run.
The PC driver appends one JSON line per function to `build/regress-win/results.jsonl`: skip what
is there when restarting.

## Behavioural work, in order (before any workers)

1. Finish regress at `--jobs 2` or 3; measure memory per job first.
2. Lead: re-accept `0x0040a115`, accept `0x005b1ab0`; requeue or rewrite `0x0054defe` and
   `0x0053832b` (they inline error-report blocks instead of calling them: rule 6); look into
   missing callee `0x5ae990` in `0x005b5530` and `0x005c2a10`.
3. Restore the active goal (`race-mark0`) and the 61 names in `progress/symbols.txt`.
4. Check the self-referencing tables (`0x546838`, `0x54d7ac`) before applying `tools/fix_switches.py`.
5. Ask upstream for its ledger's replay records (`best` field) and `build/captures/`.
6. First wave per `docs/WORKLOAD.md`: Haiku trial (40) against Sonnet (40), 4-6 workers on the PC.

## Road to a matching decompilation (T3)

1. Target: per-function byte matches first, then a whole-exe relink. No relocations, so every
   absolute address must match exactly.
2. Toolchains (Rich header, `docs/STRATEGY.md`): VC6 C++ builds 8047, 8168, 8569, 8966; VC6 SP5 +
   Processor Pack build 9044 (193 objects); MASM 6.13 (39) and 6.14 (1); pre-release VC7 build
   9178 (85, probably D3DX, excluded). Expect more than one VC6 service pack; map objects to
   builds. The owner supplies licensed copies into `toolchain/msvc6` (`config/project.toml`).
3. Flags: compile 5-10 small accepted C functions from R5/R2 with candidate options (`/O2` or
   `/Ox`, `/G5` or `/G6`, `/Oy`, `/Gs`) until bytes match; record per region.
4. Byte gate: `gp4re match <addr>` - compile with VC6, take the function's bytes from the COFF
   object, resolve calls and absolute references against GP4.exe, report % match; runs after
   the emu gate, which stays as regression check. Sources already carry reccmp-style
   `// FUNCTION: GP4 0x...` annotations, so reccmp (github.com/isledecomp/reccmp) may be adapted.
5. Matching workers: new protocol starting from the accepted behavioural source (statement
   order, types, temporaries); cheap model tiers plus a random-permutation script for the last
   few instructions.
6. Asm track (R1 core, much of R3): register-level C++ cannot byte-match. Only 39 MASM objects
   exist for ~3,000 asm-track functions, so many may be inline `__asm` in VC6 C files. Settle
   which before choosing MASM files or inline asm.
7. Files and link order: recover object boundaries (region fingerprints, padding, string
   pools), assign functions to source files, link with linker 6.0 in the original order.
8. Data: `GP4_GLOBAL(addr)` globals become real definitions at their original addresses in
   `.data`/`.rdata` (overlaps the definition of done's extracted data tables).

Owner decisions pending: per-function matching only or full relink; obtaining licensed VC6
(with Processor Pack) and MASM 6.13.

## Never

Start `/gp4-lead` before regress is finished; change ledger states because of regress; push to
`main` (branches and PRs only); write inside `Grand-Prix-4/`.
