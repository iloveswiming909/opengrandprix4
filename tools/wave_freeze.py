"""N3: freeze the gates, the lint and the prompts for the length of a wave.

`start` records a fingerprint of every file that decides or steers a try (gp4re, config, the
runtime, include/gp4, specs, the agent definitions and prompt modules) in build/waves/<wave>.json,
regenerates the big-lane agent definition from the worker core, and prints one line for the
session note. `check` lists what changed since: a non-empty list mid-wave means a rule leaked in;
it belongs on the session note's "next checkpoint" list instead.

    python tools/wave_freeze.py start wave1
    python tools/wave_freeze.py check wave1
    python tools/wave_freeze.py big-agent      # only regenerate .claude/agents/gp4-worker-big.md
"""
from __future__ import annotations

import argparse
import datetime as dt
import hashlib
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
GROUPS = {
    "gates": ["gp4re/*.py", "gp4re/lift/**/*.py", "config/*.toml", "src/gp4/runtime/**/*", "specs/*.json",
              "specs/layouts/*.json"],
    "headers": ["include/gp4/**/*.h"],
    "prompts": [".claude/agents/*.md", "prompts/*.md", "prompts/modules/*.md"],
    "hooks": ["tools/hooks/*.py", ".claude/settings.json"],
}
# not read by claim/show/try/accept: in-game launch and Ghidra export may change during a wave
NOT_FROZEN = {"gp4re/runtime.py", "gp4re/ghidra.py"}
BIG_TURNS = 30   # per-claim cap of the big lane (N=1, COUNT=1): one claim per worker


def files(groups=None) -> dict[str, dict[str, str]]:
    out = {}
    for g, pats in GROUPS.items():
        if groups is not None and g not in groups:
            continue
        d = {}
        for pat in pats:
            for p in sorted(ROOT.glob(pat)):
                rel = p.relative_to(ROOT).as_posix()
                if p.is_file() and "__pycache__" not in p.parts and rel not in NOT_FROZEN:
                    d[p.relative_to(ROOT).as_posix()] = hashlib.sha1(p.read_bytes()).hexdigest()[:12]
        out[g] = d
    return out


def digest(d: dict[str, str]) -> str:
    h = hashlib.sha1()
    for k in sorted(d):
        h.update(f"{k}:{d[k]}\n".encode())
    return h.hexdigest()[:12]


def gates_fingerprint() -> str:
    """The "gates" digest `start` prints (gates 055ecfae6631): what decides a try's verdict."""
    return digest(files(["gates"])["gates"])


def big_agent() -> Path:
    src = (ROOT / ".claude/agents/gp4-worker.md").read_text(encoding="utf-8")
    src = src.replace("name: gp4-worker\n", "name: gp4-worker-big\n", 1)
    src = re.sub(r"^description: .*$",
                 "description: Opus retry worker for GP4.exe (one function over 256 bytes that the Devin pool deferred "
                 f"and the lead chose to retry, --addr, one claim per worker, {BIG_TURNS} turns at most). Same protocol "
                 "as gp4-worker. Returns a one-line JSON summary.",
                 src, count=1, flags=re.M)
    src = src.replace("model: sonnet\n", f"model: opus\nmaxTurns: {BIG_TURNS}\n", 1)
    src = src.replace("---\n\n", "---\n\n<!-- generated from gp4-worker.md by tools/wave_freeze.py; edit that file -->\n"
                      "Big lane: you get ONE function, usually one the Devin pool deferred; its packet carries those "
                      "attempts. Spend your turns on attempts, "
                      "not exploration; when about 5 turns are left and it does not pass, defer it with what you "
                      "learned.\n\n", 1)
    out = ROOT / ".claude/agents/gp4-worker-big.md"
    out.write_text(src, encoding="utf-8")
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=["start", "check", "big-agent"])
    ap.add_argument("wave", nargs="?")
    a = ap.parse_args()
    if a.cmd == "big-agent":
        print(big_agent())
        return
    rec_path = ROOT / "build" / "waves" / f"{a.wave}.json"
    if a.cmd == "start":
        big_agent()
        f = files()
        rec = {"wave": a.wave, "at": dt.datetime.now().isoformat(timespec="seconds"),
               "digest": {g: digest(d) for g, d in f.items()}, "files": f}
        rec_path.parent.mkdir(parents=True, exist_ok=True)
        rec_path.write_text(json.dumps(rec, indent=1), encoding="utf-8")
        print(f"wave {a.wave} frozen at {rec['at']}: " + ", ".join(f"{g} {v}" for g, v in rec["digest"].items()))
        return
    rec = json.loads(rec_path.read_text(encoding="utf-8"))
    now = files()
    changed = []
    for g, d in now.items():
        old = rec["files"].get(g, {})
        for k in sorted(set(d) | set(old)):
            if d.get(k) != old.get(k):
                changed.append(f"{g}: {k} " + ("added" if k not in old else "removed" if k not in d else "changed"))
    print(f"wave {a.wave}: " + ("unchanged since " + rec["at"] if not changed else f"{len(changed)} changes"))
    for c in changed:
        print("  " + c)
    sys.exit(1 if changed else 0)


if __name__ == "__main__":
    main()
