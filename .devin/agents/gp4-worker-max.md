---
name: gp4-worker-max
description: "Free SWE Max escalation worker for GP4.exe on the Devin session (docs/DEVIN-TASKS.md, lane B, model ladder step 2). Retries one function over 256 bytes that gp4-worker deferred at its first-pass cap, claimed directly by --addr <ADDR> (deferred rows need no lead requeue), N=1 COUNT=1 CAP=10. Same protocol as gp4-worker. Returns a one-line JSON summary. Prompt line - Follow your gp4-worker protocol. ID=<id> FILTERS=<filters> N=<n> COUNT=<count> CAP=<cap>"
model: swe-2-1-max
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

- You get ONE function that the first free SWE pass deferred; its packet carries those attempts. Spend
  your turns on attempts, not exploration. Nothing counts your turns here, so count them yourself:
  after 25 tool calls without `ACCEPTED`, defer it with what you learned
  (`work defer <ADDR> "<blocker>" --needs "<what>"`).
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
