#!/usr/bin/env python3
"""PreToolUse guard for gp4-worker sub-agents (wired in .claude/agents/gp4-worker.md).

Workers may write only build/scratch/. Everything else - src/, include/, progress/,
prompts/, the tools, .claude/, the game folders - belongs to the lead (the gp4re
tools themselves write src/ on accept; the guard only constrains the agent's own
Write/Edit calls and shell commands). Shell commands that change git state, delete
recursively, run inline interpreters, use lead-only gp4re commands or write
outside build/scratch/ are refused.

Claude Code passes the call as JSON on stdin; exit 2 + a reason on stderr blocks
it. Any error inside the guard also blocks (fail closed).

With --devin the same fence guards the Devin worker pool (.devin/hooks.v1.json):
Devin tool names (exec/write/edit/notebook_edit/apply_patch) map onto the same
checks, and a linked git worktree (a .git file, not a directory) bypasses the
guard entirely so Lane A can edit tracked files and run tests there.
"""
from __future__ import annotations

import json
import os
import re
import shlex
import sys
from pathlib import Path

SCRATCH = "build/scratch/"
# --role layout (.claude/agents/gp4-layout.md): the layout and type author also writes layouts,
# adopted type headers and its own build/ files; never include/gp4/types/proposed/ (the laptop's)
ROLE_WRITE = {"worker": (SCRATCH,),
              "layout": ("specs/layouts/", "include/gp4/types/", "build/")}
ROLE_DENY = {"worker": (), "layout": ("include/gp4/types/proposed/",)}
ROLE = "worker"
DEVIN = False
LEAD_ONLY = ("analyze", "exclude", "include", "requeue", "sweep", "names", "goal", "export", "fpucw",
             "runtime", "ghidra", "regress", "capture")
DENY_BASH = [
    (r"\bgit\b(?!\s+(status|diff|log|show)\b)", "git is the lead's (read-only status/diff/log/show are allowed)"),
    (r"\brm\s+(-\w*[rR]\w*|--recursive)\b|\bRemove-Item\b.*-Recurse|\brmdir\s+/s\b", "recursive delete"),
    (r"\b(python[\d.]*|py|node|perl|ruby|bash|sh|pwsh|powershell|cmd)(\.exe)?\s+(-c\b|-e\b|-\s|-$|/c\b|<<|<\s)",
     "inline scripts - run gp4re commands instead"),
    (r"--force\b", "--force is the lead's"),
    (r"\bGP4RE_(HOME|EXE|GAME_DIR|VCVARS)\s*=", "the GP4RE_* paths are fixed"),
    (r"Grand-Prix-4|runtime[\\/]GP4", "the game folders are off limits"),
    (r"\b(curl|wget|Invoke-WebRequest|iwr)\b", "network access"),
    (r"\btools[\\/](twin_retry|wave_freeze|state)\.py\b", "lead-only tool script"),
]
WRITERS = {"tee", "touch", "truncate", "rm", "rmdir", "cp", "mv", "ln", "install", "mkdir", "chmod", "del",
           "copy", "move", "xcopy", "robocopy", "set-content", "out-file", "new-item", "rename-item"}


def deny(reason: str) -> None:
    sys.stderr.write(f"Blocked by the gp4 {ROLE} guard: {reason}\n")
    sys.exit(2)


def is_worktree(project: Path) -> bool:
    return (project / ".git").is_file()


def check_path(raw: str, cwd: Path, project: Path) -> str | None:
    if raw.lower() in ("/dev/null", "nul", "/dev/stdout", "/dev/stderr"):
        return None
    p = Path(os.path.expanduser(raw.replace("\\", "/")))
    p = (p if p.is_absolute() else cwd / p).resolve()
    try:
        rel = p.relative_to(project).as_posix()
    except ValueError:
        return f"{raw} is outside the repository"
    if any((rel + "/").startswith(d) for d in ROLE_DENY[ROLE]):
        return f"{raw}: the laptop's proposals are never edited"
    if any((rel + "/").startswith(d) for d in ROLE_WRITE[ROLE]):
        if ROLE == "layout" and rel.startswith("include/gp4/types/") and "/" in rel[len("include/gp4/types/"):]:
            return f"{raw}: only headers directly in include/gp4/types/"
        return None
    if ROLE == "layout":
        return f"{raw}: the layout author writes only specs/layouts/, include/gp4/types/*.h and build/"
    return f"{raw}: workers write only under {SCRATCH} (src/ is written by `work accept`)"


def bash_targets(cmd: str) -> list[str]:
    try:
        lex = shlex.shlex(cmd, posix=True, punctuation_chars=";&|<>")
        lex.whitespace_split = True
        toks = list(lex)
    except ValueError:
        return ["<unparsable command>"]
    out, seg = [], []
    for t in toks + [";"]:
        if t and set(t) <= set(";&|"):
            out += _seg_targets(seg)
            seg = []
        else:
            seg.append(t)
    return out


def _seg_targets(seg: list[str]) -> list[str]:
    out, words, i = [], [], 0
    while i < len(seg):
        t = seg[i]
        if t.isdigit() and i + 1 < len(seg) and seg[i + 1][:1] in "<>":
            i += 1
            continue
        if t in (">&", "<&"):
            i += 2
            continue
        if t in (">", ">>", ">|", "&>"):
            if i + 1 < len(seg) and not seg[i + 1].startswith("&"):
                out.append(seg[i + 1])
            i += 2
            continue
        if t in ("<", "<<", "<<<"):
            i += 2
            continue
        words.append(t)
        i += 1
    while words and re.fullmatch(r"\w+=.*", words[0]):
        words.pop(0)
    if not words:
        return out
    c = os.path.basename(words[0]).lower().replace(".exe", "")
    args = [w for w in words[1:] if not w.startswith("-")]
    if c in WRITERS:
        out += args[-1:] if c in ("cp", "mv", "ln", "install", "copy", "move", "xcopy", "robocopy") else args
    elif c == "sed" and any(w.startswith("-i") for w in words[1:]):
        out += args[1:]
    return out


def main() -> None:
    ev = json.load(sys.stdin)
    tool = ev.get("tool_name", "")
    data = ev.get("tool_input") or {}
    cwd = Path(ev.get("cwd") or os.getcwd()).resolve()
    project = Path(os.environ.get("CLAUDE_PROJECT_DIR") or os.environ.get("DEVIN_PROJECT_DIR") or cwd).resolve()
    if DEVIN and is_worktree(project):
        return
    if tool in ("Write", "Edit", "MultiEdit", "NotebookEdit", "write", "edit", "notebook_edit"):
        raw = data.get("file_path") or data.get("notebook_path") or ""
        why = check_path(raw, cwd, project)
        if why:
            deny(why)
        # workers write build/scratch/<addr>/cand.cpp; `work try` archives each try as the next vN.cpp
        # itself (docs/OPTIMISATION-PLAN.md: the laptop saw workers overwrite v1/v2 three times)
        p = Path(os.path.expanduser(raw.replace("\\", "/")))
        if re.fullmatch(r"v\d+\.cpp", p.name):
            deny(f"{raw}: write build/scratch/<addr>/cand.cpp; `work try` numbers and archives versions itself")
        return
    if tool == "apply_patch":
        deny("apply_patch is not allowed for workers; use write/edit under build/scratch/")
    if tool in ("Bash", "exec"):
        cmd = data.get("command", "")
        eff_cwd = cwd
        if data.get("workdir"):
            wd = Path(os.path.expanduser(str(data["workdir"]).replace("\\", "/")))
            eff_cwd = (wd if wd.is_absolute() else cwd / wd).resolve()
            try:
                eff_cwd.relative_to(project)
            except ValueError:
                deny(f"workdir {data['workdir']} is outside the repository")
        for pat, why in DENY_BASH:
            if re.search(pat, cmd, re.I):
                deny(why)
        m = re.findall(r"\bgp4re\s+(?:--agent\s+\S+\s+)?(\w+)(?:\s+(\w+))?", cmd)
        for top, sub in m:
            if top in LEAD_ONLY or (top == "work" and sub in LEAD_ONLY):
                deny(f"`gp4re {top} {sub}`".strip() + " is the lead's")
        for t in bash_targets(cmd):
            why = check_path(t, eff_cwd, project)
            if why:
                deny(why)


if __name__ == "__main__":
    try:
        DEVIN = "--devin" in sys.argv
        if "--role" in sys.argv:
            ROLE = sys.argv[sys.argv.index("--role") + 1]
            if ROLE not in ROLE_WRITE:
                raise ValueError(f"unknown role {ROLE}")
        main()
    except SystemExit:
        raise
    except Exception as e:  # fail closed
        deny(f"guard error: {e}")
