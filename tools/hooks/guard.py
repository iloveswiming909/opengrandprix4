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
guard entirely so Lane A can edit tracked files and run tests there: when the
session's project folder is a worktree, and also, call by call, when a session
opened on the main checkout writes into a worktree or runs a command there
(`lane_a_call`; a command carrying a worker's GP4RE_AGENT id never counts).
"""
from __future__ import annotations

import json
import os
import re
import shlex
import sys
import time
from pathlib import Path, PurePosixPath

SCRATCH = "build/scratch/"
# --role layout (.claude/agents/gp4-layout.md): the layout and type author also writes layouts,
# adopted type headers and its own build/ files; never include/gp4/types/proposed/ (the laptop's)
ROLE_WRITE = {"worker": (SCRATCH,),
              "layout": ("specs/layouts/", "include/gp4/types/", "build/"),
              "laptop": ("include/gp4/types/proposed/", "docs/names/", "docs/types/", "docs/laptop/",
                         "docs/t3/", "tools/t3/", "docs/LAPTOP-TASKS.md")}
ROLE_WRITE_GLOBS = {"worker": (), "layout": (), "laptop": ("tools/laptop_*.py",)}
ROLE_DENY = {"worker": (), "layout": ("include/gp4/types/proposed/",), "laptop": ()}
ROLE = "worker"
DEVIN = False
VIBE = False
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
    (r"\btools[\\/](twin_retry|wave_freeze|state|equiv_accept|lane_split)\.py\b", "lead-only tool script"),
]
WRITERS = {"tee", "touch", "truncate", "rm", "rmdir", "cp", "mv", "ln", "install", "mkdir", "chmod", "del",
           "copy", "move", "xcopy", "robocopy", "set-content", "out-file", "new-item", "rename-item"}


def deny(reason: str) -> None:
    sys.stderr.write(f"Blocked by the gp4 {ROLE} guard: {reason}\n")
    _log("deny", reason)
    sys.exit(2)


LOG: Path | None = None   # <project>/build/hooks/guard.log (untracked): every refusal, to diagnose a block
EVENT: dict = {}


def _log(kind: str, reason: str) -> None:
    try:
        if LOG is None:
            return
        LOG.parent.mkdir(parents=True, exist_ok=True)
        data = EVENT.get("tool_input") or {}
        brief = {k: (v if len(str(v)) <= 300 else str(v)[:300] + "...") for k, v in data.items()
                 if k not in ("content", "new_string", "old_string", "new_source")}
        rec = {"t": time.strftime("%Y-%m-%d %H:%M:%S"), "kind": kind, "role": ROLE, "devin": DEVIN,
               "tool": EVENT.get("tool_name"), "keys": sorted(data), "input": brief, "hook_cwd": os.getcwd(),
               "DEVIN_PROJECT_DIR": os.environ.get("DEVIN_PROJECT_DIR"),
               "CLAUDE_PROJECT_DIR": os.environ.get("CLAUDE_PROJECT_DIR"), "reason": reason}
        with open(LOG, "a", encoding="utf-8") as f:
            f.write(json.dumps(rec) + "\n")
    except Exception:
        pass


PATH_KEYS = ("file_path", "path", "notebook_path", "target_file", "filename", "file")


def _path_arg(data: dict) -> str:
    return next((str(data[k]) for k in PATH_KEYS if data.get(k)), "")


def _norm(raw: str) -> str:
    """Normalise a path from Devin/Claude on Windows: quotes, backslashes, MSYS `/c/...` drives."""
    s = str(raw).strip().strip("\"'").replace("\\", "/")
    m = re.match(r"^/([a-zA-Z])(/|$)", s)
    if m:
        s = f"{m.group(1)}:/" + s[3:]
    return s


def is_worktree(project: Path) -> bool:
    return (project / ".git").is_file()


def in_worktree(p: Path) -> bool:
    """True when p lies inside a linked git worktree: the nearest ancestor holding a `.git`
    has a .git FILE (a worktree), not a .git directory (the main checkout)."""
    for d in (p, *p.parents):
        g = d / ".git"
        if g.is_file():
            return True
        if g.is_dir():
            return False
    return False


def _resolve(raw: str, base: Path) -> Path:
    p = Path(os.path.expanduser(_norm(raw)))
    return (p if p.is_absolute() else base / p).resolve()


# a worker's gp4re calls carry its id (.devin/agents/gp4-worker.md); such a call never counts as Lane A's
WORKER_MARK = re.compile(r"\bGP4RE_AGENT\s*=")
CD_PREFIX = re.compile(r"^\s*(?:cd|pushd|set-location|sl)\s+(?:/d\s+)?(\"[^\"]+\"|'[^']+'|[^\s;&|]+)\s*(?:&&|;)",
                       re.I)
GIT_C = re.compile(r"^\s*git(?:\.exe)?\s+-C\s+(\"[^\"]+\"|'[^']+'|\S+)\s", re.I)
PATCH_FILE = re.compile(r"^\*\*\* (?:Add|Update|Delete) File:\s*(.+?)\s*$|^\*\*\* Move to:\s*(.+?)\s*$", re.M)


def lane_a_call(tool: str, data: dict, cwd: Path) -> bool:
    """Devin only: is this call Lane A's own work in a linked worktree (docs/DEVIN-TASKS.md)?

    The fence is for lane B's workers, which run in the main checkout and write only
    build/scratch/. Devin's PreToolUse payload says nothing about which agent made the call, and a
    Lane A session opened on the main checkout (hooks loaded from there) edits ../ogp4-devin by path.
    So the guard judges the call by where it acts: a write whose file is inside a linked worktree, an
    apply_patch whose every file is, or a shell command run there (workdir, a leading `cd <dir> &&`,
    or `git -C <dir>`) that carries no worker mark."""
    if tool in ("write", "edit", "notebook_edit"):
        raw = _path_arg(data)
        return bool(raw) and in_worktree(_resolve(raw, cwd))
    if tool == "apply_patch":
        text = "\n".join(v for v in data.values() if isinstance(v, str))
        files = [a or b for a, b in PATCH_FILE.findall(text)]
        return bool(files) and all(in_worktree(_resolve(f, cwd)) for f in files)
    if tool == "exec":
        cmd = data.get("command", "")
        if WORKER_MARK.search(cmd):
            return False
        where = _resolve(data["workdir"], cwd) if data.get("workdir") else cwd
        m = CD_PREFIX.match(cmd) or GIT_C.match(cmd)
        if m:
            where = _resolve(m.group(1), where)
        return in_worktree(where)
    return False


def check_path(raw: str, cwd: Path, project: Path) -> str | None:
    if raw.lower() in ("/dev/null", "nul", "/dev/stdout", "/dev/stderr"):
        return None
    p = _resolve(raw, cwd)
    try:
        rel = p.relative_to(project).as_posix()
    except ValueError:
        return f"{raw} is outside the repository"
    if any((rel + "/").startswith(d) for d in ROLE_DENY[ROLE]):
        return f"{raw}: the laptop's proposals are never edited"
    if ROLE == "laptop":
        dirs = tuple(d for d in ROLE_WRITE[ROLE] if d.endswith("/"))
        exact = tuple(d for d in ROLE_WRITE[ROLE] if not d.endswith("/"))
        globbed = any(len(PurePosixPath(rel).parts) == len(PurePosixPath(g).parts)
                      and PurePosixPath(rel).match(g) for g in ROLE_WRITE_GLOBS[ROLE])
        if rel in exact or any((rel + "/").startswith(d) for d in dirs) or globbed:
            return None
        return (f"{raw}: the laptop writes only include/gp4/types/proposed/, docs/names/, docs/types/, "
                "docs/laptop/, docs/t3/, tools/laptop_*.py, tools/t3/ and docs/LAPTOP-TASKS.md")
    if any((rel + "/").startswith(d) for d in ROLE_WRITE[ROLE]):
        if ROLE == "layout" and rel.startswith("include/gp4/types/") and "/" in rel[len("include/gp4/types/"):]:
            return f"{raw}: only headers directly in include/gp4/types/"
        return None
    if ROLE == "layout":
        return f"{raw}: the layout author writes only specs/layouts/, include/gp4/types/*.h and build/"
    return f"{raw}: workers write only under {SCRATCH} (src/ is written by `work accept`)"


def bash_targets(cmd: str) -> list[str]:
    try:
        # Windows paths (C:\\Users\\...) would lose their backslashes as posix escapes
        lex = shlex.shlex(re.sub(r"\\(?=[\w.$-])", "/", cmd), posix=True, punctuation_chars=";&|<>")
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
    global LOG, EVENT
    # Devin and Claude send UTF-8; Windows Python would decode stdin as cp1252 and fail closed
    ev = json.loads(sys.stdin.buffer.read().decode("utf-8", "replace") or "{}")
    EVENT = ev
    tool = ev.get("tool_name", "")
    if VIBE:
        # Vibe hooks are project-wide, but the fence is for driver-launched workers only.
        if os.environ.get("GP4_VIBE_WORKER") != "1":
            return
        tool = str(tool).rsplit(".", 1)[-1].lower()
        tool = {"write_file": "write", "edit": "edit", "bash": "exec",
                "windows_shell": "exec", "process_start": "exec"}.get(tool, tool)
    data = ev.get("tool_input") or {}
    here = Path(os.getcwd()).resolve()
    env_dir = os.environ.get("CLAUDE_PROJECT_DIR") or os.environ.get("DEVIN_PROJECT_DIR")
    # without a project variable: the checkout this guard lives in (tools/hooks/guard.py)
    project = Path(_norm(env_dir)).resolve() if env_dir else Path(__file__).resolve().parents[2]
    # GP4_GUARD_LOG: a file to log refusals to, or "off" (the tests: their refusals are deliberate)
    log_env = os.environ.get("GP4_GUARD_LOG", "")
    LOG = None if log_env.lower() == "off" else Path(log_env) if log_env else project / "build" / "hooks" / "guard.log"
    # Devin's payload has no cwd, and its hook process need not start in the project: relative paths
    # then resolve against the project, not wherever the hook happened to run
    if ev.get("cwd"):
        cwd = Path(_norm(ev["cwd"])).resolve()
    else:
        try:
            here.relative_to(project)
            cwd = here
        except ValueError:
            cwd = project
    lane_a = lane_a_call(tool, data, cwd)
    if tool in ("Bash", "exec"):
        cmd = data.get("command", "")
        for top, sub in re.findall(r"\bgp4re\s+(?:--agent\s+\S+\s+)?(\w+)(?:\s+(\w+))?", cmd):
            if top in LEAD_ONLY or (top == "work" and sub in LEAD_ONLY):
                deny(f"`gp4re {top} {sub}`".strip() + " is the lead's")
    if DEVIN and ROLE != "laptop" and (is_worktree(project) or in_worktree(Path.cwd().resolve()) or lane_a):
        return
    if tool in ("Write", "Edit", "MultiEdit", "NotebookEdit", "write", "edit", "notebook_edit"):
        raw = _path_arg(data)
        if not raw:
            deny(f"no file path in the {tool} call (keys: {', '.join(sorted(data)) or 'none'})")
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
            if ROLE == "laptop" and lane_a and why.startswith("git is the lead's"):
                continue
            if re.search(pat, cmd, re.I):
                deny(why)
        for t in bash_targets(cmd):
            why = check_path(t, eff_cwd, project)
            if why:
                deny(why)


if __name__ == "__main__":
    try:
        sys.stderr.reconfigure(encoding="utf-8", errors="replace")
    except Exception:
        pass
    try:
        DEVIN = "--devin" in sys.argv
        VIBE = "--vibe" in sys.argv
        if DEVIN and os.environ.get("GP4_ROLE"):
            ROLE = os.environ["GP4_ROLE"]
        if "--role" in sys.argv:
            ROLE = sys.argv[sys.argv.index("--role") + 1]
        if ROLE not in ROLE_WRITE:
            raise ValueError(f"unknown role {ROLE}")
        main()
    except SystemExit:
        raise
    except Exception as e:  # fail closed
        deny(f"guard error: {type(e).__name__}: {e}")
