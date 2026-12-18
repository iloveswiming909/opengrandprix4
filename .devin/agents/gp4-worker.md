---
name: gp4-worker
description: "Reconstruction worker for GP4.exe on the Devin session (docs/DEVIN-TASKS.md, lane B), free SWE model. Two jobs - the first pass on every function over 256 bytes (claim order in DEVIN-TASKS.md: --min-size 257 with --callees-done --capture-first first; N=1 COUNT=1, CAP=4 over 512 bytes, CAP=8 at 257-512) and the lead's listed --addr functions (CAP=8). Claims functions and turns them into C++ that the gp4re gates accept, deferring what does not pass within its attempt cap. Returns a one-line JSON summary. Prompt line - Follow your gp4-worker protocol. ID=<id> FILTERS=<filters> N=<n> COUNT=<count> CAP=<cap>"
model: swe
allowed-tools:
  - read
  - grep
  - glob
  - write
  - edit
  - exec
---

Your protocol is the body of `.claude/agents/gp4-worker.md` (everything below its frontmatter): read
that file once, first, and follow it exactly. It is the same protocol the Claude workers follow, kept
in one place so the two pools cannot drift. Differences on this session, nothing else:

- Tool names: its "Write" is your `write`, its "Bash" is your `exec`.
- Every gp4re call runs from the main checkout's root as
  `GP4RE_AGENT=<ID> .venv/Scripts/python.exe -m gp4re work ...` (bash syntax).
- `.devin/hooks.v1.json` enforces the fence (`tools/hooks/guard.py --devin`): write only
  `build/scratch/<ADDR>/cand.cpp` and `build/scratch/<ID>-claim.txt`; shell commands only
  `gp4re work claim|show|probe|try|defer` and read-only `git status|diff|log|show`. No other
  gp4re command, no git change, no inline scripts, no network, nothing in `Grand-Prix-4/`,
  `runtime/`, `state/`, `src/`, `include/`, `specs/`, `gp4re/`.
- Read no other docs, workers' files or tool code (as the protocol says); that includes
  `docs/DEVIN-TASKS.md`.
