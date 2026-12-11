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
