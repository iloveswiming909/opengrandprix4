"""Lead helper: find the hook that breaks the game by halving, one in-game run per step.

    python tools/hook_bisect.py init [--before-mark 4]   # suspects = hooks run before that mark
    python tools/hook_bisect.py next                     # write gp4hook.ini with half the suspects off
    python tools/hook_bisect.py init --all               # M3: every hooked function is a suspect
    python tools/hook_bisect.py result crash|ok          # after the user's run
    python tools/hook_bisect.py result diverged|same     # M3: telemetry diff (tools/m3_telemetry.py)
    python tools/hook_bisect.py pin 0x00531f9c ...       # keep these off in every run
    python tools/hook_bisect.py status

Suspects are the hooked functions the coverage run (build/coverage/coverage.raw-2sessions.log, the
last session in it) saw before the given raw mark: a hook that never runs cannot break the run.
Each step turns half the suspects off and keeps every other hook on. "ok" (no crash) means the
culprit is in the half that was off; "crash" means it is in the half left on. The first split puts
R5 and accepted-runtime functions (the least verified) in the half turned off. Only
runtime/GP4/gp4hook.ini changes (the [hooks] lines); the ledger is never touched. State:
build/bisect/state.json.
"""
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
INI = ROOT / "runtime" / "GP4" / "gp4hook.ini"
COV = ROOT / "build" / "coverage" / "coverage.raw-2sessions.log"
STATE = ROOT / "build" / "bisect" / "state.json"
HOOK = re.compile(r"^(0x[0-9a-f]{8})=([01])", re.M)


def hooked() -> list[int]:
    return [int(a, 16) for a, _ in HOOK.findall(INI.read_text())]


def write_ini(off: set[int]) -> None:
    off = set(off) | set(load().get("pinned_off", [])) if STATE.exists() else set(off)
    text = INI.read_text()
    text = HOOK.sub(lambda m: f"{m.group(1)}={'0' if int(m.group(1), 16) in off else '1'}", text)
    INI.write_text(text)


def init(before_mark: int) -> None:
    lines = COV.read_text().splitlines()
    starts = [i for i, l in enumerate(lines) if l.startswith("--- session start")]
    hit = []
    for l in lines[starts[-1]:]:
        if l.startswith(f"--- mark {before_mark} "):
            break
        if l.startswith("0x"):
            hit.append(int(l.split()[0], 16))
    on = set(hooked())
    sus = [a for a in dict.fromkeys(hit) if a in on]
    con = sqlite3.connect(ROOT / "state" / "gp4re.sqlite")
    first = [a for a in sus if (con.execute("SELECT f.region, l.state FROM functions f JOIN ledger l USING(addr) "
                                           "WHERE addr=?", (a,)).fetchone() or ("", ""))[0].startswith("R5")
             or con.execute("SELECT state FROM ledger WHERE addr=?", (a,)).fetchone()[0] == "accepted-runtime"]
    save({"suspects": sus, "first_half": first, "testing": None, "history": []})
    print(f"{len(sus)} suspects; first split turns off {len(first)} (R5 + accepted-runtime)")


def init_all() -> None:
    """M3: a telemetry divergence can come from any hook the race runs; start from every hook."""
    on = [a for a, v in HOOK.findall(INI.read_text()) if v == "1"]
    sus = [int(a, 16) for a in on]
    save({"suspects": sus, "first_half": [], "testing": None, "history": []})
    print(f"{len(sus)} suspects (every hook on in {INI.name})")


def save(s) -> None:
    STATE.parent.mkdir(parents=True, exist_ok=True)
    STATE.write_text(json.dumps(s, indent=1))


def load():
    return json.loads(STATE.read_text())


def nxt() -> None:
    s = load()
    sus = s["suspects"]
    if len(sus) <= 1:
        print("done:", [f"{a:#010x}" for a in sus]); return
    half = s.pop("first_half", None) or sus[:len(sus) // 2]
    s["first_half"] = None
    s["testing"] = half
    save(s)
    write_ini(set(half))
    print(f"run {len(s['history']) + 1}: {len(half)} of {len(sus)} suspects off; launch, press Drive, report crash|ok")


BAD, GOOD = {"crash", "diverged"}, {"ok", "same"}


def result(r: str) -> None:
    if r not in BAD | GOOD:
        sys.exit(f"result must be one of {sorted(BAD | GOOD)}")
    r = "crash" if r in BAD else "ok"
    s = load()
    half, sus = set(s["testing"]), s["suspects"]
    s["suspects"] = [a for a in sus if (a in half) == (r == "ok")]
    s["history"].append({"off": len(half), "of": len(sus), "result": r})
    s["testing"] = None
    save(s)
    write_ini(set())
    print(f"{r}: {len(s['suspects'])} suspects left"
          + (f": {[f'{a:#010x}' for a in s['suspects']]}" if len(s["suspects"]) <= 8 else ""))


if __name__ == "__main__":
    cmd = sys.argv[1]
    if cmd == "init":
        if "--all" in sys.argv:
            init_all()
        else:
            init(int(sys.argv[sys.argv.index("--before-mark") + 1]) if "--before-mark" in sys.argv else 4)
    elif cmd == "next":
        nxt()
    elif cmd == "reapply":              # after `runtime install` rewrote gp4hook.ini with every hook on
        write_ini(set(load().get("testing") or ()))
    elif cmd == "pin":                  # keep these hooks off in every run (a second, separate suspect)
        s = load(); s.setdefault("pinned_off", []).extend(int(a, 16) for a in sys.argv[2:]); save(s)
        print("pinned off:", [f"{a:#010x}" for a in s["pinned_off"]])
    elif cmd == "result":
        result(sys.argv[2])
    else:
        s = load(); print(len(s["suspects"]), "suspects", s["history"])
