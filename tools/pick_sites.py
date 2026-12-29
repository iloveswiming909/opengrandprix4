"""Pick [snapshot_sites] for a capture session across the game's phases (plan C1, phase 2).

    .venv\\Scripts\\python.exe tools/pick_sites.py                 # print the sites and the JSON summary
    .venv\\Scripts\\python.exe tools/pick_sites.py --write         # also replace [snapshot_sites] in runtime/GP4/gp4hook.ini

A site is a `call rel32` whose target's entry state the hook snapshots; `gp4re capture derive` then
gives every function the target calls (statically or not) its own entry states. So a good target
has many todo/deferred functions below it. For each phase the script scores the phase's functions
by the todo/deferred functions in their static callee closure (call and tail edges, depth <= 5)
that no earlier pick already covers, and picks greedily. Phases:

  front-end      goal race-mark0 (launch to menu)
  session-load   goal race-mark1 (menu to session loaded)
  pre-race       goal race-mark2 (loaded to green light)
  race           goal race-mark3 (the race)
  pit-stop       around 0x4e61d0 (START_RACE_PITSTOP_SEQUENCE) and 0x4798b0 (pit HUD texts)
  replay         around 0x4dcbd0 / 0x4dd490 / 0x4dc340 (replay buffer) and 0x4d8940
  renderer       the bridges replay stubs (0x51f391 sky, 0x51f849 pit crew, 0x51f299 renderer
                 chain, 0x51f1f7 sound) and 0x44a280 (CGP4Device::RenderBlit), with their callees

--large N picks for the large open functions instead (item 61): one site per todo/deferred function of at
least N bytes, a call of that function itself, largest first; --skip leaves out functions a worker holds.

Each site is checked like `gp4re runtime install` checks patches (a decoded `call rel32`, not
inside a hook's jmp). Nothing is written to the ledger.
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from collections import defaultdict
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO))

from gp4re import runtime as rtm  # noqa: E402
from gp4re.paths import db_path  # noqa: E402

PHASE_GOALS = {"front-end": "race-mark0", "session-load": "race-mark1", "pre-race": "race-mark2", "race": "race-mark3"}
PHASE_SEEDS = {
    "pit-stop": [0x4E61D0, 0x4E5A20, 0x4798B0, 0x51F849],
    "replay": [0x4DCBD0, 0x4DD490, 0x4DC340, 0x4D8940],
    "renderer": [0x51F391, 0x51F849, 0x51F299, 0x51F1F7, 0x44A280],
}
# once-per-session phases take a few snapshots each; per-frame ones are spread over the session
SCHEDULE = {
    "front-end": "first=3 every=40 max=6 heap=6 wait=1",
    "session-load": "first=3 every=20 max=6 heap=6 wait=1",
    "pre-race": "first=3 every=100 max=6 heap=6 wait=1",
    "race": "first=2 every=400 max=8 heap=8 wait=0",
    "pit-stop": "first=4 every=10 max=8 heap=8 wait=1",
    "replay": "first=3 every=200 max=8 heap=8 wait=0",
    "renderer": "first=2 every=600 max=6 heap=6 wait=0",
}
# early snapshots plus a spread over the session; first=/every= count the calls of that site
LARGE_SCHEDULE = "first=2 every=300 max=5 heap=5 wait=0"
DEPTH = 5
ORDER = ("race", "pit-stop", "renderer", "replay", "pre-race", "session-load", "front-end")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--per-phase", type=int, default=6)
    ap.add_argument("--write", action="store_true", help="replace [snapshot_sites] in runtime/GP4/gp4hook.ini")
    ap.add_argument("--large", type=int, default=0, metavar="N", help="sites on the open functions of N bytes or more")
    ap.add_argument("--skip", default="", help="with --large: comma-separated addresses to leave out")
    ap.add_argument("--out", default=str(REPO / "build" / "phase2" / "sites.json"))
    a = ap.parse_args()

    con = sqlite3.connect(f"file:{db_path()}?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    state = {r["addr"]: r["state"] for r in con.execute("SELECT addr, state FROM ledger")}
    ext = {r["addr"]: (r["end_addr"], r["kind"]) for r in con.execute("SELECT addr, end_addr, kind FROM functions")}
    callees, callers = defaultdict(set), defaultdict(set)
    for r in con.execute("SELECT src, dst FROM edges WHERE kind IN ('call','tail')"):
        callees[r["src"]].add(r["dst"])
        callers[r["dst"]].add(r["src"])
    goals = defaultdict(set)
    for r in con.execute("SELECT goal, addr FROM goals WHERE goal LIKE 'race-mark%'"):
        goals[r["goal"]].add(r["addr"])
    open_set = {a for a, s in state.items() if s in ("todo", "deferred")}
    executed = set().union(*goals.values()) if goals else set()

    def closure(t: int) -> set[int]:
        seen, frontier = {t}, [t]
        for _ in range(DEPTH):
            nxt = []
            for f in frontier:
                for c in callees.get(f, ()):
                    if c not in seen and ext.get(c, (0, ""))[1] == "game":
                        seen.add(c)
                        nxt.append(c)
            frontier = nxt
        return seen

    found: dict[str, set[int]] = {p: goals.get(g, set()) for p, g in PHASE_GOALS.items()}
    for p, seeds in PHASE_SEEDS.items():
        s = set()
        for x in seeds:
            s |= {x} | callers.get(x, set()) | callees.get(x, set())
        found[p] = s
    # per-frame phases pick first: a target that runs every frame gives many derived states, a
    # once-per-session one gives one per session, so the closures they share go to the former
    phases = {p: found[p] for p in ORDER}

    rt = rtm.runtime_dir()
    cm = rtm.CodeMap(rt / "GP4.exe", con)
    from capstone import CS_ARCH_X86, CS_MODE_32, Cs
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    from gp4re.verify import gp4_binary
    gb = gp4_binary()
    hooks = sorted(int(m.group(1), 16) for m in re.finditer(r"^0x([0-9a-f]{8})=\d", (rt / "gp4hook.ini").read_text(), re.M))

    def site_for(t: int) -> int | None:
        """A decoded `call t` in a caller that ran in game (a coverage goal), else in any live caller."""
        cands = sorted(callers.get(t, ()), key=lambda c: (c not in executed, c))
        for c in cands:
            if state.get(c) == "excluded" or ext.get(c, (0, ""))[1] != "game":
                continue
            end = ext[c][0]
            code = gb.read(c, end - c)
            for ins in md.disasm(code, c):
                if ins.mnemonic == "call" and ins.bytes[0] == 0xE8 and int.from_bytes(ins.bytes[1:5], "little", signed=True) + ins.address + 5 == t:
                    va = ins.address
                    cm.add_candidates([c])
                    if (cm.is_start(va) or cm.flags[va - cm.lo] & rtm.ALT_START) and rtm.clash(va, 5, hooks) is None \
                            and va not in hooks and not cm.hazard(va, 5):
                        return va
        return None

    covered: set[int] = set()
    picks = []
    if a.large:
        skip = {int(x, 16) for x in a.skip.split(",") if x}
        big = sorted((t for t in open_set - skip if ext.get(t, (0, ""))[1] == "game" and ext[t][0] - t >= a.large),
                     key=lambda t: t - ext[t][0])
        missed = []
        for t in big:
            site = site_for(t)
            if site is None:
                missed.append(t)
                continue
            gain = (closure(t) & open_set) - covered
            covered |= gain
            picks.append({"phase": f"large, {ext[t][0] - t} bytes", "site": site, "target": t, "state": state.get(t),
                          "new_open_below": len(gain), "schedule": LARGE_SCHEDULE})
        print(f"; {len(big)} open functions of {a.large}+ bytes; no patchable direct call: "
              + (" ".join(f"0x{t:08x}" for t in missed) or "none"))
        phases = {}
    used_targets: set[int] = set()
    for phase, members in phases.items():
        # the [telemetry] entry tap already snapshots the sim step at every step snapshot
        cands = [t for t in members if ext.get(t, (0, ""))[1] == "game" and state.get(t) != "excluded"
                 and t != rtm.TELEMETRY_ENTRY]
        clos = {t: closure(t) & open_set for t in cands}
        n = 0
        while n < a.per_phase:
            best = max(cands, key=lambda t: (len(clos[t] - covered) if t not in used_targets else -1, -t), default=None)
            if best is None or best in used_targets or not (clos[best] - covered):
                break
            used_targets.add(best)
            site = site_for(best)
            if site is None:
                continue
            gain = clos[best] - covered
            covered |= gain
            picks.append({"phase": phase, "site": site, "target": best, "state": state.get(best),
                          "new_open_below": len(gain), "schedule": SCHEDULE[phase]})
            n += 1

    lines = ["; C1 phase 2 (tools/pick_sites.py): one capture session across every phase",
             f"; {len(picks)} sites; {len(covered)} todo/deferred functions in their static closures (depth {DEPTH})"]
    for p in picks:
        lines.append(f"0x{p['site']:08x}={p['schedule']} ; {p['phase']} -> 0x{p['target']:08x} "
                     f"[{p['state']}] +{p['new_open_below']} open below")
    print("\n".join(lines))
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    Path(a.out).write_text(json.dumps({"picks": [{**p, "site": f"0x{p['site']:08x}", "target": f"0x{p['target']:08x}"}
                                                 for p in picks], "open_covered": len(covered)}, indent=1) + "\n")
    if a.write:
        ini = rt / "gp4hook.ini"
        text = ini.read_text(errors="replace")
        m = re.search(r"^\[snapshot_sites\][^\n]*\n(.*?)(?=^\[|\Z)", text, re.M | re.S)
        body = "\n".join(lines) + "\n\n"
        text = (text[:m.start(1)] + body + text[m.end(1):]) if m else text.rstrip() + "\n\n[snapshot_sites]\n" + body
        ini.write_text(text)
        print(f"wrote [snapshot_sites] in {ini}")


if __name__ == "__main__":
    main()
