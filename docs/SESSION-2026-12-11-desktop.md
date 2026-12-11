# Session 2026-12-11, desktop: production 1

Branch `desktop/production-1` from `main` at `32513c3` (PR #64's merge `511b6ec` plus the review
document). Plan: `docs/OpenGP4 Workflow Review (10 Dec 2026).md`, which wins over HANDOFF where they
differ. Owner decisions for this session: waves approved; up to 512 bytes on Sonnet, over 512 straight to
Opus; stop after the first measured checkpoint before more big-lane spend; calls by written rule,
recorded; deleting anything in `build/captures/` needs the owner; the laptop's paths untouched.

## 1. Before the wave (prompts, gates, tools; frozen afterwards)

### 1a. N2 token accounting: `tools/token_report.py`

Where Claude Code 2.1.341 stores transcripts: the lead in
`~/.claude/projects/<project>/<session>.jsonl`, each sub-agent in
`<session>/subagents/agent-<id>.jsonl` with `agent-<id>.meta.json` (agent type, model). Every
assistant row carries `message.usage` (input, output, cache read, cache write with its 5 min / 1 h
split); one API response is written as several rows repeating the same usage, so the script counts
each `message.id` once. Compaction calls (`subagents/model-calls/`) carry no response usage and are
not counted. Band = the worker's prompt line (FILTERS, COUNT) and model; accepts = its JSON summary.

It reports raw totals and a **priced** column: input-equivalent tokens at API price weights (output
x5, cache write x1.25 for 5 min and x2 for 1 h, cache read x0.1), the best available proxy for what
the usage limit is charged. Tried on 12-10: the phase 3 cluster wave's sonnet workers cost
**867.8K raw / 154.6K priced per accept**, against the "45K" of the old share-of-final-context
measure, and the lead's own line was 2.5x all workers together (it did tooling all day). From here
on, tokens per accept means the priced column; raw totals stay in the tables.

### 1b. N6 STATE.md

`tools/state.py` writes `docs/STATE.md` (3 KB limit, `--check`): counts from `work.status` and the
ledger, plus the hand-written `docs/STATE.in.md` (goal, next step, open decisions, rulings for the
weekly review). SessionStart hook `startup` prints it (`tools/hooks/state_print.py`), next to the
`compact` one. HANDOFF.md cut to current state (4 KB); the old one is
`docs/archive/HANDOFF-history.md`. `prompts/lead.md` preflight step 0 reads STATE.md.

### 1c. Shorter `work try` output

`render_verdict(brief=True)` for `work try`: the first failing case with its first difference
(`+N more differences`), coverage as two counts, build errors as the error lines only, and the
VERDICT line no longer repeats the mismatch. The full text goes to `build/scratch/<addr>/last-try.txt`.
The worker core says so in one line. `tests/test_try_brief.py`.

### 1d. Names at accept

The worker's JSON summary takes an optional `names` list (addr, name, evidence).
`tools/name_batch.py collect` gathers them from the transcripts into a tsv; the lead marks
`approve`; `apply` records the approved ones as provisional names (no `--force`). Accepted sources
are not rewritten (rule 5): a `FUN_` IMPL whose name is approved joins the phase 6 rename list.

### 1e. Big lane

`work claim --callees-done` (every callee accepted or excluded) and `--capture-first` (functions
with captured states of their own, then those the 33 capture-site functions reach in the call
graph, then the rest; cluster order kept within each rank). On 12-11: 520 todo over 512 bytes, 137
with every callee done (101 R2, 22 R5, 14 R3), of which 1 captured directly and 108 reached by a
capture site. **Turn limit:** this Claude Code build accepts `maxTurns` in an agent definition's
frontmatter (its parser rejects a non-positive value), so the big lane has its own agent,
`.claude/agents/gp4-worker-big.md` (generated from the worker core by `tools/wave_freeze.py`; opus,
`maxTurns: 30`), run with N=1, COUNT=1, CAP=10: the turn limit is the per-claim cap. A worker that
hits it ends without a summary; the lead defers its claim at the sweep.

### 1f. N3 freeze

`tools/wave_freeze.py start <wave>` records per-file hashes of the gates (gp4re except runtime.py
and ghidra.py, config, runtime, specs), headers, prompts and hooks in `build/waves/<wave>.json`;
`check <wave>` lists what changed. Rules found mid-wave go to the list at the end of this note.

### 1g. Laptop headers re-adopted

`tools/check_types.py` on the 19 new and 18 changed headers: 36 pass; `Class_005f9e9c` reported
one straddle, `+0x4/4` in `0x005a77a0`. Read by hand: the header itself records that 0x005a77a0 is
called on the object at `+0x24`, so its `ecx` is not a Class_005f9e9c; adopted on that ruling.
`tools/adopt_types.py` now merges ADOPTED.md's field rows (it used to rewrite them from the headers
of one run only), takes `--stamp`/`--phase`, and `--ruled NAME="why"`. 61 headers adopted
(ADOPTED.md lists 60 with fields; GP4PPFlags is enumerations), `layout_gen` wrote 25 layouts.

`regress --changed` after the adoption (`build/p1/regress-changed-1g.txt`) ran all 6263 accepted
functions (the headers are in every function's fingerprint): 6077 pass, 186 fail. 134 failures are
the known C6 list (`build/c6/fails.tsv`); 39 more already failed in the 10 Dec nightly. That
leaves 13 new failures. The 03:00 nightly was running at the same time, and `gp4re regress` builds
into the shared `build/regress/`. Re-run one at a time through `tools/regress_batch.py`, 11 pass.
The other two fail the C6 edx check: 0x005cfd20 includes no adopted header, and 0x005bd470
(`Class_005fa138`) fails the same way as the C6 list. **No header broke anything; nothing was
requeued.** Both go on the next N8 pass (next checkpoint list).
Rule recorded: never trust `gp4re regress` while the nightly is running; use `regress_batch.py`
(per-process builds) or wait.

## 6. In-game work, prepared (not run; needs the owner at the PC)

### N4: no sound for capture runs

`python -m gp4re runtime launch --no-sound` writes `[runtime] no_sound=1` into
`runtime/GP4/gp4hook.ini` (the runtime copy only, never `Grand-Prix-4/`); `--sound` writes 0; with
neither flag the ini is left alone. At attach the hook (`install_no_sound`, `hook/src/gp4hook.cpp`)
points GP4's dsound.dll imports (ordinal 11 DirectSoundCreate8, ordinal 2 DirectSoundEnumerateA) at
stubs: create returns `DSERR_NODRIVER`, enumerate lists nothing. **Untested in game.** The game
path for "no sound device" has not been watched; if GP4 refuses to start or shows a dialog, set
`no_sound=0` and report what it showed. The CD-image checklist is in `docs/STATE.md` ("At the PC").

### D3D call-stream pilot (review N1: an oracle for renderer code the emulator cannot run)

Hook side (`hook/src/d3dlog.{h,cpp}`, `[d3dlog] enabled=1 frames=30`): redirects the
Direct3DCreate8 import, patches `IDirect3D8::CreateDevice` (vtable slot 15), then every slot of the
device's vtable (97) with a thunk that logs `C <slot> <caller> <args> [#<hash of pointed-to data>]`
to `runtime/GP4/d3dcalls.log`. It starts at the first F9 mark and stops after `frames` Present
calls (`F <n>` lines). Compiles; not run in game.
Diff side: `python tools/d3d_diff.py A/d3dcalls.log B/d3dcalls.log` attributes each call to the
GP4 function that made it (ledger, or the reconstruction's symbol in `build/hook/dinput8.map`) and
compares per-function sequences frame by frame from frame 1; exit 0 when identical.

Pilot functions (renderer, ten, all todo now; reconstructed by the big lane or the bands, then
verified this way): 0x004abc00, 0x004b2180, 0x0045ec10, 0x0044d440 (D3DStateCache_Flush; N8
requeue), 0x004f9f00, 0x004f9aa0, 0x0047fac0, 0x004dfaf0, 0x0044a000, 0x004727e0. (0x004d5740 left
out: audio.)

Run steps (owner at the PC, CD image mounted):
1. `python -m gp4re runtime prepare` then `GP4RE_HOOKS=0 python -m gp4re runtime install`
   (originals only), and add `[d3dlog]` `enabled=1` `frames=30` to `runtime/GP4/gp4hook.ini`.
2. `python -m gp4re runtime launch --no-sound`; load a saved replay, pause it on a fixed view,
   press F9 once, wait a few seconds, quit. Copy `runtime/GP4/d3dcalls.log` to `build/d3d/A/`.
3. A second identical run to `build/d3d/A2/`; `tools/d3d_diff.py build/d3d/A/d3dcalls.log
   build/d3d/A2/d3dcalls.log` must print IDENTICAL. If it does not, the paused scene is not
   deterministic and the pilot needs a different scene before any reconstruction is judged.
4. With some pilot functions accepted: `python -m gp4re runtime install` (hooks on), same run to
   `build/d3d/B/`, then `tools/d3d_diff.py build/d3d/A/d3dcalls.log build/d3d/B/d3dcalls.log
   --funcs <accepted pilot addresses>`.

### M3

Unchanged: as written in `docs/SESSION-2026-12-10-desktop.md`, Q7.

## 2. The 12-11 nightly (03:00-08:36; ran alongside waves 1-2)

`build/nightly/20261211/`: 5771 pass, 305 pass-pending-runtime, 132 fail (80 C6 register
compares, 18 shape, 15 coverage, 11 other, 8 wall-clock timeouts). Only 7 failures are new
against the 12-10 nightly and the C6 list: 2 C6 (0x005bd470, 0x005cfd20: N8 list), 5 others.
Re-run alone on a quiet machine (`build/p1/nightly-rerun-alone.jsonl`), the 8 timeouts plus the
5 new: 9 of 13 pass (contention). Still failing alone: the four 12-10 timeouts 0x00408478,
0x0040b0ac, 0x0041df3f, 0x00422642. None mismatched: each passes 140-172 cases before the 300 s
wall, on 12-10 and alone today. **Ruling: not breaks; nothing requeued.** Give them a `wall=`
in their specs (next checkpoint list).
Checkpoint 1's 248-function sample: 8 fails, 7 of them already failing in this nightly (old
gates); the 8th, 0x004d7e50 (timeout under load), passes alone. No checkpoint-1 regression found.

## 3. N8: C6 failures grouped by the caller that makes the register live

`tools/n8_groups.py` (output `build/c6/n8-groups.tsv`) builds the liveness program and, for each
row of `build/c6/fails.tsv` (copied from the C6 tree; 134 functions, 153 failing registers), walks
up to the caller or dispatcher whose code reads the register (0x00531f9c's group first). Rulings in
`docs/c6/n8-rulings.tsv` (addr, reg, gate, root, reader, rule, action, note):

| Rule | Rows | Action | When |
|---|---|---|---|
| R1 | 59 (55 functions) | requeue, with note | a caller reads eax, or an instruction or call table reads ecx/edx (includes the 0x00531f9c dispatcher group) |
| R2 | 23 | keep, with note | only unknown callers of hand-written code (liveness assumes everything is read) |
| R3 | 71 | keep, with note | reader not resolved by the approximate walk (save/restore or long path) |

Applied: 55 requeued (backup `state/backups/gp4re-2026-12-11-before-n8.sqlite`). Widening a
caller's contract was not used: no group had a caller whose read was provably dead. R2 and R3 are
listed in STATE.md for the owner's weekly review.

## 4. Wave 1 (rules frozen 03:54, `build/waves/wave1.json`; `check` at the checkpoint: unchanged)

Twins first: `tools/twin_retry.py --try` accepted 8 of 51 (43 released to todo), no model tokens.
Then 21 Sonnet workers, b01-b21: head (<=48) 5, small (49-256) 10, mid (257-512) 6. The nightly
regress (4 processes) ran alongside the whole wave.
Result (ledger sweep, which matches the summaries): **89 accepted, 47 deferred** by workers, plus 8
twins: 97 accepts.

Every worker stopped after its first claim (see the next checkpoint list). Each was resumed with
one SendMessage line; a resumed worker is one transcript, so it is counted once below.

### Tokens: wave 1

Window 03:54 to 04:31 UTC, `tools/token_report.py --since 2026-12-11T03:54:00`. Priced = input +
5 x output + 1.25 x cache write + 0.1 x cache read.

| Line | Workers | Accepts | Defers | Total | Total/accept | Priced | Priced/accept |
|---|---|---|---|---|---|---|---|
| head <=48 sonnet COUNT 1 | 3 | 24 | 12 | 5,133.2K | 213.9K | 961.5K | 40.1K |
| head <=48 sonnet COUNT 3 | 2 | 18 | 6 | 3,304.0K | 183.6K | 671.0K | 37.3K |
| small 49-256 sonnet COUNT 1 | 5 | 20 | 10 | 9,831.7K | 491.6K | 1,874.7K | 93.7K |
| small 49-256 sonnet COUNT 3 | 5 | 21 | 9 | 8,700.0K | 414.3K | 1,802.6K | 85.8K |
| mid 257-512 sonnet COUNT 1 | 6 | 6 | 10 | 8,678.7K | 1,446.4K | 1,867.3K | 311.2K |
| **workers** | 21 | 89 | 47 | 35,647.6K | 400.5K | 7,177.0K | 80.6K |
| **lead** | - | - | - | 12,711.4K | 142.8K | 1,622.2K | 18.2K |
| **all** | | 89 | | 48,359.0K | 543.4K | 8,799.2K | 98.9K |

**COUNT 3 against COUNT 1** (bands up to 256 bytes): COUNT 3 is cheaper per accept in both, by 7%
(head 37.3K vs 40.1K priced) and 8% (small 85.8K vs 93.7K), with similar accept rates (head 75%
vs 67%, small 70% vs 67%). Small samples (2-5 workers a line); the difference is within what one
hard function moves. Ruling: COUNT 3 stays the default for the bands up to 256 bytes (cheaper or
equal, fewer claim round trips); re-measure once the early-stop fix lands, since resumes add a
turn to every worker.

Against 12-10 (same measure, `token_report` on 12-10's transcripts): cluster Sonnet was 154.6K
priced per accept; wave 1 workers 80.6K. The mid band is the expensive line (311.2K, 6 accepts in
16): its cluster is the allocation-failure family (next checkpoint list).

### Checkpoint 1 (after wave 1): what changed

- Audit, 1 in 20 (5 read: 0x004cd0e0, 0x00449060, 0x005c2890, 0x005d5570, 0x004caf30): no
  requeue. 0x004cd0e0 keeps its per-file struct: no adopted type covers that object (its +0 values
  are not vtables); the object goes on the layout list.
- Names: `docs/naming/wave1.tsv`, 4 proposals, all approved as provisional (behavioural evidence).
- The two most-requested needs were fixed (gates and runtime; wave 2 is frozen after them):
  - `; allocfail=<n>` (gp4re/spec.py, stubs.py, emu.py, capture.py): in about half the cases one
    of the first n HeapAlloc calls of the case returns 0, from a random stream of its own (other
    draws unchanged; off unless named). Checked on b18's 0x005b4200: probe 200/200 valid, blocks
    4/4 (with a 1-in-4 rate instead, 66 of 200 cases faulted in callees, hence "one of the first n").
  - `gp4::call_regs_cdecl(addr, regs, args)` (include/gp4/gp4.h, src/gp4/runtime/gp4_rt.cpp):
    one naked stub per argument count 1..6, `lea esp,[esp+4*N]` after the call (flags kept; no
    free register and no static state). Checked on b08's 0x004d4990 (the base destructor of the
    0x004cxxxx-0x004dxxxx UI family): 200/200, blocks 10/10; accepted by the lead to unblock the
    family (b08's candidate, one call changed).
  - Worker core: "N is the total; COUNT is per claim; one summary" at the top of the loop; cand.cpp
    is written with Write/Edit; trimmed from 8.9 KB to 8.0 KB (8180 bytes). Modules: `regs.md`
    (call_regs_cdecl), `specs.md` (allocfail).
- Regress ruling: every fingerprint changed (gates), but the changes are additive (an option off
  unless named, new runtime symbols). `regress_batch.py` runs wave 1's accepts and 150 random older
  accepts now; the full set is re-verified by the next nightly.

## 5. Big-lane pilot (wave 2, rules frozen 04:51, `build/waves/wave2.json`; `check`: unchanged)

Ten `gp4-worker-big` workers (opus, `maxTurns: 30`), c01-c10, `--min-size 513 --callees-done
--capture-first`, N=1 COUNT=1 CAP=10. Alongside: two Sonnet retry workers (c11, c12, `--max-size
512`) for the 13 deferrals requeued at checkpoint 1.

| Worker | Function | Result |
|---|---|---|
| c01 | 0x0050c5e4 | accepted, try 1 (regs, pushal/popal; provisional name Map_MarkLineCells proposed) |
| c02 | 0x005ca040 | accepted, try 1 (35/35 blocks) |
| c03 | 0x0045e7e0 CGP4Shader_CreateAll | accepted, try 2 (`allocfail=18`, 57/58 blocks) |
| c04 | 0x0044ed00 | deferred: a branch needs the fake current directory to be a drive root |
| c05 | 0x005c4d50 | accepted, try 1 (Class_005fa228 constructor) |
| c06 | 0x004debd0 | accepted, try 4 (on the audit list: edx:eax and flags via an 8-byte struct return) |
| c07 | 0x005ae9c0 | accepted, try 1 (`allocfail=1`) |
| c08 | 0x0047bd90 | turn cap (30) after 7 tries; deferred by the lead (last diff: caller-owned stack) |
| c09 | 0x0050d530 | accepted, try 1 (also bit-exact on 58 captured states) |
| c10 | 0x005aa160 | deferred: null-allocation blocks reachable only where the original then faults |

| Line | Workers | Accepts | Total/accept | Priced | Priced/accept |
|---|---|---|---|---|---|
| big >512 opus (maxTurns 30) | 10 | 7 | 730.1K | 1,464.6K | **209.2K** |
| retries <=512 sonnet COUNT 1 (c11, c12) | 2 | 3 | 1,051.3K | 611.0K | 203.7K |
| lead (04:51 to the end of wave 2) | - | - | - | 901.7K | 128.8K per pilot accept |

**Against Sonnet** (same measure): wave 1's Sonnet mid band (257-512 bytes) cost 311.2K priced per
accept and all wave 1 Sonnet workers 80.6K; Opus on functions over 512 bytes cost 209.2K, 70%
accepted. (The 168.7K of 12-10 was the old measure.) Ruling (N1 stands): over 512 bytes goes
to Opus. The pilot claims were the easiest of the lane (every callee done, capture-reached
first), so the cost will rise as the lane goes on; re-measure per checkpoint. Stopped here, as
the owner asked, before spending more on the big lane.

Retries (c11, c12): 3 accepted (0x0045df90, 0x004d4800, 0x005b1a10 (weak: count pinned to 0)),
6 deferred again. The null-allocation family needs the pinpoint `allocfail=@<k>` and a coverage
waiver (next checkpoint list); 0x004cac70 needs the SEH `fs:[0]` ecx ruling.

## Next checkpoint list (rules found mid-wave 1; not applied while frozen)

- Worker core is 8.9 KB, over the 8 KB target: trim at the next checkpoint.
- COUNT 1 workers stop after their first function (b02, b06, b07, b10; this build's
  SubagentHandback ends a sub-agent at its first report). Handled in wave 1 without a prompt
  change: the lead resumes each with SendMessage ("N is the total, claim again until N or
  empty"). Next checkpoint: say in the core that the summary is sent once, after N functions.
  Token accounting: a resumed worker is one transcript, so token_report counts it once.
- 0x005cfd20 and 0x005bd470 fail the C6 edx check (found by the 1g regress, never in
  `build/c6/fails.tsv`): put them through the N8 grouping.
- `gp4re regress` builds into the shared `build/regress/`: give it a per-process directory like
  `regress_batch.py`, or refuse to run while the nightly holds it.
- 0x005b4ce0 (b02): 16 unvaried bytes at 0x00b3d52c (gadget table read by 0x005b78d0); layout.
- (b05) SEH destructors whose callers read eax leak the prologue's `fs:[0]` load: add an fs:[0]
  read primitive to `gp4.h` (e.g. `gp4::seh_head()`) or a lint exemption; unblocks 0x004cad20.
- (b08) The guard blocks shell writes that name `cand.cpp`; workers fall back to Write. Say so in
  the core, or allow it.
- The early stop also hits COUNT 3 workers (b05): every worker stops after its first claim.
- (b03) Extents truncated by false starts: merge 0x005cd50e into 0x005cd4d0, 0x005bd7dd into
  0x005bd760, 0x005cd46c and 0x005cd4ba into 0x005cd420 (boundary ruling, then requeue).
- (b03) Shape tier C on 0x0047dcd0: imports called through registers loaded at entry
  (0x5f02a0/0x5f02a4) are not recorded for the original; emu 200/200.
- Audit: 0x004cd0e0 (b14) has a per-file `Unknown_4cd0e0` struct (rule 3); check at the audit.
- Recurring (b07 0x004cac70, b11 0x0045df90, b16 0x004d2330): constructors whose allocation-failure branch the emulator never reaches fail coverage. Add an allocation-failure model (HeapAlloc/0x446a40 return 0 in some cases) or a lead coverage exemption for those blocks.
- Recurring (b04 0x005bb130, b12 0x005b4e30): no `call_regs_cdecl` (cdecl callee, caller cleans, GPRs and flags returned); `call_regs_stdcall` unbalances the stack. Add it to the runtime. Same family: SEH prologue exit registers (fs:0) in 0x005b9d10 and 0x004cad20.
- Ruling (wave 1): b17 not resumed and no new mid workers; the mid band's cluster (0x004cxxxx-0x004dxxxx UI constructors on 0x00446a40) is stopped by the allocation-failure coverage blocker (7 deferrals: 0x004cac70, 0x0045df90, 0x004d2330, 0x004d4800, 0x004d2980, 0x005b4200, + 0x004d2980's base 0x004d4800). Fix the blocker first.
- Wave 2: the reworded core did not stop the early stop (c12 stopped after its first claim). It is the harness's SubagentHandback (ends the sub-agent at its first report), not the wording. Options: keep resuming (one line per worker), or launch N=1 workers and count each as one claim (costs a fresh context per function).
- (c10, 0x005aa160) Null-allocation blocks whose every continuation faults in the original (sub-objects used unchecked) stay uncovered even with allocfail: they need a lead coverage waiver (blocks reachable only on paths where the original crashes). Candidate build/scratch/005aa160/v2.cpp matches on every valid case.
- Audit: 0x004debd0 (c06) reproduces edx:eax and the cmp flags by returning an 8-byte struct (codegen-dependent); a regs routine would state it. Read at the next audit.
- (c12, 0x004cd220) allocfail needs a pinpoint form: `allocfail=@<k>` = exactly the k-th HeapAlloc of the case fails (in about half the cases). The base constructor 0x004d4800 allocates first, so its derived classes' own null branch is the k-th call; allocfail=<n> (one of the first n) also fails the base's allocations and the original faults.

### Tokens: wave 2, the two Sonnet retry workers only (c11, c12; the big lane is in section 5)

Window 2026-12-11T04:51:00+00:00 to now (UTC). Counted from the transcripts by `tools/token_report.py` (one row per API response). Total = input + output + cache read + cache write. Priced = input-equivalent at API price weights (output x5, cache write x1.25 (5 min) / x2 (1 h), cache read x0.1). Compaction calls are not recorded with usage.

| Line | Workers | Accepts | Defers | Input | Output | Cache read | Cache write | Total | Total/accept | Priced | Priced/accept |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 0-512 sonnet COUNT 1 | 2 | 1 | 1 | 0.1K | 25.3K | 2,464.9K | 123.8K | 2,614.1K | 2,614.1K | 527.6K | 527.6K |
| **workers** | 2 | 1 | 1 | 0.1K | 25.3K | 2,464.9K | 123.8K | 2,614.1K | 2,614.1K | 527.6K | 527.6K |
| **lead** | - | - | - | 0.1K | 8.2K | 6,838.3K | 32.7K | 6,879.3K | 6,879.3K | 790.2K | 790.2K |
| **all** | | 1 | | | | | | 9,493.4K | 9,493.4K | 1,317.8K | 1,317.8K |

Workers without a JSON summary (counted, 0 accepts): c11.
- (c11) SEH-prologue constructors whose callers read ecx (saved fs:[0]; the build has /EHs-c-): ecx exemption or an fs:[0] primitive (same family as 0x004cad20, 0x005b9d10, 0x004cac70).
- Four heavy 12-06 accepts time out at the 300 s emu wall even alone, with every case passed (0x00408478, 0x0040b0ac, 0x0041df3f, 0x00422642): re-accept with `; wall=900` (lead) or raise the nightly's wall for them.
