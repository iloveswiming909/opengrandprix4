"""Lead helper: undo `goal_remove` events (re-add the members they removed).

    python tools/goal_restore.py --why "<reason>" [--match "<text in the removal's why>"]
                                 [--also GOAL] [--dry]

Selects every `goal_remove` event whose detail `why` contains --match, re-adds (goal, addr) to
`goals`, and logs one `goal_add` event per row actually added (detail: goal, why, and the id of the
event it undoes). --also GOAL adds the same addresses to a further goal (e.g. `race`, the union
the removed members were left out of), logged the same way. A backup of the database is written
to state/backups/ first.
"""
import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DB = ROOT / "state" / "gp4re.sqlite"


def backup(con: sqlite3.Connection, tag: str) -> Path:
    out = ROOT / "state" / "backups" / f"gp4re.{time.strftime('%Y%m%d-%H%M%S')}.{tag}.sqlite"
    out.parent.mkdir(parents=True, exist_ok=True)
    dst = sqlite3.connect(out)
    con.backup(dst)
    dst.close()
    return out


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--why", required=True)
    ap.add_argument("--match", default="")
    ap.add_argument("--also", action="append", default=[])
    ap.add_argument("--dry", action="store_true")
    a = ap.parse_args()
    con = sqlite3.connect(DB)
    evs = []
    for eid, addr, detail in con.execute(
            "SELECT id, addr, detail FROM events WHERE event='goal_remove' ORDER BY id"):
        d = json.loads(detail or "{}")
        if a.match in (d.get("why") or ""):
            evs.append((eid, addr, d["goal"]))
    if not evs:
        sys.exit("no matching goal_remove events")
    todo = [(eid, addr, g) for eid, addr, g in evs] + \
           [(eid, addr, g) for g in a.also for eid, addr, _ in evs]
    have = set(con.execute("SELECT goal, addr FROM goals"))
    add = []
    seen = set()
    for eid, addr, g in todo:
        if (g, addr) in have or (g, addr) in seen:
            continue
        seen.add((g, addr))
        add.append((eid, addr, g))
    by_goal = {}
    for _, _, g in add:
        by_goal[g] = by_goal.get(g, 0) + 1
    print(f"matching goal_remove events: {len(evs)}; rows to add: {len(add)} {by_goal}")
    if a.dry or not add:
        return
    print("backup:", backup(con, "before-goal-restore").relative_to(ROOT))
    now = time.time()
    with con:
        for eid, addr, g in add:
            con.execute("INSERT INTO goals(goal, addr) VALUES(?,?)", (g, addr))
            con.execute("INSERT INTO events(ts, addr, agent, event, detail) VALUES(?,?,?,?,?)",
                        (now, addr, "lead", "goal_add",
                         json.dumps({"goal": g, "why": a.why, "undoes": eid})))
    for g, n in con.execute("SELECT goal, COUNT(*) FROM goals GROUP BY goal ORDER BY goal"):
        print(f"  {g}: {n}")


if __name__ == "__main__":
    main()
