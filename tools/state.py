"""N6: generate docs/STATE.md (3 KB or less) - what a session needs at start.

Counts come from the ledger (read-only); the active goal, open decisions, next step and the
rulings for the owner's weekly review come from docs/STATE.in.md, which the lead edits by hand
(short bullets only). The SessionStart "startup" hook prints docs/STATE.md
(tools/hooks/state_print.py); history lives in docs/archive/.

    python tools/state.py            # write docs/STATE.md
    python tools/state.py --check    # fail if it would exceed 3 KB
"""
from __future__ import annotations

import argparse
import datetime as dt
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "state" / "gp4re.sqlite"
SRC = ROOT / "docs" / "STATE.in.md"
OUT = ROOT / "docs" / "STATE.md"
LIMIT = 3072


def counts(c: sqlite3.Connection) -> list[str]:
    sys.path.insert(0, str(ROOT))
    from gp4re import db as dbm, work
    s = work.status(dbm.connect(readonly=True))
    st, goal = s["by_state"], s["active_goal"]
    lines = [f"- Ledger: accepted {st.get('accepted', 0):,}, accepted-runtime {st.get('accepted-runtime', 0):,}, "
             f"deferred {st.get('deferred', 0):,}, todo {st.get('todo', 0):,}, excluded {st.get('excluded', 0):,}; "
             f"{s['progress_pct']}% of game code bytes."]
    if goal and goal != "-":
        g = dict(c.execute("""select l.state, count(*) from goals g join ledger l using(addr)
                              where g.goal=? group by l.state""", (goal,)))
        lines.append(f"- Active goal `{goal}`: todo {g.get('todo', 0):,}, deferred {g.get('deferred', 0):,}, "
                     f"accepted {g.get('accepted', 0) + g.get('accepted-runtime', 0):,}.")
    bands = c.execute("""select sum(f.size<=48), sum(f.size between 49 and 128), sum(f.size between 129 and 256),
                                sum(f.size between 257 and 512), sum(f.size>512)
                         from ledger l join functions f using(addr) where l.state='todo'""").fetchone()
    lines.append("- Todo by size: " + ", ".join(f"{n} {b}" for n, b in
                 zip(["<=48", "49-128", "129-256", "257-512", ">512"], [n or 0 for n in bands])) + " (size in bytes: count).")
    names = c.execute("select count(*), sum(conf='confirmed') from names").fetchone()
    prop = c.execute("select count(*) from names_proposed where resolved=0").fetchone()[0]
    lines.append(f"- Names {names[0]} ({names[1] or 0} confirmed); {prop} proposals open.")
    rf = dict(c.execute("select overall, count(*) from regress_fp group by overall"))
    if rf:
        lines.append("- Last regress verdicts: " + ", ".join(f"{k} {v}" for k, v in sorted(rf.items(), key=lambda x: -x[1])) + ".")
    return lines


def build() -> str:
    c = sqlite3.connect(f"file:{DB.as_posix()}?mode=ro", uri=True)
    head = [f"# STATE (generated {dt.datetime.now().strftime('%Y-%m-%d %H:%M')} by `tools/state.py`; edit `docs/STATE.in.md`)", ""]
    head += counts(c)
    body = SRC.read_text(encoding="utf-8").strip() if SRC.exists() else ""
    return "\n".join(head) + "\n\n" + body + "\n"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    text = build()
    n = len(text.encode("utf-8"))
    if n > LIMIT:
        print(f"docs/STATE.md would be {n} bytes (limit {LIMIT}): shorten docs/STATE.in.md", file=sys.stderr)
        sys.exit(1)
    if not a.check:
        OUT.write_text(text, encoding="utf-8")
    print(f"docs/STATE.md: {n} bytes")


if __name__ == "__main__":
    main()
