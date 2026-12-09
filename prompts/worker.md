# GP4 worker protocol (moved)

The worker protocol is now a core plus topic modules (phase 0, `docs/OPTIMISATION-PLAN.md` C5):

- the core, at 8 KB or less, is the agent definition `.claude/agents/gp4-worker.md` (part of every
  worker's cached prompt prefix);
- `prompts/modules/*.md` hold the topics (regs/asm track, x87, Win32, COM, spec grammar, the
  simulation, C++ objects, R3, R5); `work show` and `work claim --context` append only the
  modules a function needs (`gp4re/work.py` `modules_for`).

The full text of the former single-file protocol is in git history (before the phase 0 PR).
