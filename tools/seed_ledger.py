"""Lead helper: seed a fresh ledger from the committed snapshot progress/ledger.txt.

    python tools/seed_ledger.py            # dry run: report what would change
    python tools/seed_ledger.py --apply    # back up state/gp4re.sqlite, then write

Used when the ledger database (state/, gitignored) does not travel with the repository and
`gp4re analyze` rebuilt it with every function todo. For each `addr state src` row of the
snapshot it sets the ledger state through the gp4re db layer:

  - accepted / accepted-runtime: only if the listed src/ file exists. `src` is set and the
    ledger track follows the folder the source lives in (src/gp4/<track>/). A row the fresh
    analysis classified as library code and excluded is included again (kind 'game'), as
    `gp4re work include` does: the old ledger had it accepted, so it was GP4's own code.
  - deferred / excluded: only rows that are todo now. An exclusion keeps its reason from
    exclusions.tsv beside the snapshot; otherwise `why` names the snapshot. A row excluded now stays so.
Rows that are not functions in the current analysis, and rows not in a todo/excluded state
now, are reported and left alone. Nothing is re-verified: `gp4re regress` decides whether
the seeded accepts still pass. What the snapshot cannot restore: names, goals, attempts,
`best` (the replay sessions T1r verdicts ran on) and the reasons for deferring.
"""
import argparse
import sqlite3
import sys
import time
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from gp4re import db as dbm                    # noqa: E402
from gp4re.paths import db_path, state_dir     # noqa: E402

AGENT = "lead"
TOOL = "seed_ledger"


def read_snapshot(path: Path) -> list[tuple[int, str, str]]:
    rows = []
    for line in path.read_text().splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        parts = line.split()
        rows.append((int(parts[0], 16), parts[1], parts[2] if len(parts) > 2 else ""))
    return rows


def read_reasons(path: Path) -> dict[int, str]:
    """{addr: reason} from progress/exclusions.tsv, written by `gp4re export` beside the snapshot."""
    if not path.exists():
        return {}
    rows = (ln.split("\t", 1) for ln in path.read_text(encoding="utf-8").splitlines()[1:])
    return {int(r[0], 16): r[1] for r in rows if len(r) == 2 and r[1]}


def plan(con, snap: list[tuple[int, str, str]], label: str,
         reasons: dict[int, str] = {}) -> tuple[list[dict], Counter]:
    cur = {r["addr"]: r for r in con.execute(
        "SELECT l.addr, l.state, l.track, f.kind FROM ledger l JOIN functions f ON f.addr=l.addr")}
    changes, skipped = [], Counter()
    for addr, state, src in snap:
        row = cur.get(addr)
        if row is None:
            skipped[f"{state}: not a function in the current analysis"] += 1
            continue
        now_state = row["state"]
        if state in dbm.DONE_STATES:
            if not src or not (ROOT / src).is_file():
                skipped[f"{state}: src file missing ({src or 'none listed'})"] += 1
                continue
            parts = Path(src).parts      # src/gp4/<track>/XXXX/<addr>.cpp
            track = parts[2] if len(parts) > 2 and parts[2] in ("asm", "c") else row["track"]
            if now_state == state and track == row["track"]:
                skipped[f"{state}: already set"] += 1
                continue
            if now_state not in (dbm.TODO, dbm.EXCLUDED, dbm.DEFERRED, dbm.ORPHANED):
                skipped[f"{state}: now {now_state}, left alone"] += 1
                continue
            changes.append({"addr": addr, "from": now_state, "to": state, "src": src, "track": track,
                            "retrack": track != row["track"],
                            "include": now_state == dbm.EXCLUDED, "kind": row["kind"]})
        elif state in (dbm.DEFERRED, dbm.EXCLUDED):
            if now_state == state:
                skipped[f"{state}: already set"] += 1
            elif now_state != dbm.TODO:
                skipped[f"{state}: now {now_state}, left alone"] += 1
            else:
                changes.append({"addr": addr, "from": now_state, "to": state,
                                "why": (state == dbm.EXCLUDED and reasons.get(addr))
                                or f"{state} in {label} (reason not exported)"})
        else:
            skipped[f"{state}: state not seeded"] += 1
    return changes, skipped


def backup() -> Path:
    dest = state_dir() / "backups" / f"gp4re.{time.strftime('%Y%m%d-%H%M%S')}.before-seed.sqlite"
    dest.parent.mkdir(parents=True, exist_ok=True)
    src = sqlite3.connect(db_path())
    out = sqlite3.connect(dest)
    with out:
        src.backup(out)
    out.close()
    src.close()
    return dest


def apply(con, changes: list[dict], label: str) -> None:
    now = time.time()
    with dbm.tx(con):
        for c in changes:
            if c["to"] in dbm.DONE_STATES:
                if c["include"]:
                    con.execute("UPDATE functions SET kind='game', kind_evidence=? WHERE addr=?",
                                (f"included by lead: {c['to']} in {label} (was {c['kind']})", c["addr"]))
                con.execute("UPDATE ledger SET state=?, track=?, src=?, owner=?, lease_until=NULL, why=NULL, "
                            "needs=NULL, updated=? WHERE addr=?",
                            (c["to"], c["track"], c["src"], AGENT, now, c["addr"]))
            else:
                con.execute("UPDATE ledger SET state=?, why=?, owner=NULL, lease_until=NULL, updated=? "
                            "WHERE addr=? AND state=?", (c["to"], c["why"], now, c["addr"], dbm.TODO))
            dbm.log_event(con, c["addr"], AGENT, "seed",
                          {"tool": TOOL, "from": c["from"], "to": c["to"], "snapshot": label,
                           **({"included": c["kind"]} if c.get("include") else {}),
                           **({"track": c["track"]} if c.get("retrack") else {})})


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--snapshot", default="progress/ledger.txt")
    ap.add_argument("--apply", action="store_true", help="write the changes (default: dry run)")
    ap.add_argument("--list", action="store_true", help="print every change")
    a = ap.parse_args()
    snap_path = ROOT / a.snapshot
    label = Path(a.snapshot).as_posix()
    snap = read_snapshot(snap_path)
    con = dbm.connect()
    changes, skipped = plan(con, snap, label, read_reasons(snap_path.parent / "exclusions.tsv"))

    print(f"snapshot {label}: {len(snap)} rows {dict(Counter(s for _, s, _ in snap))}")
    print(f"changes: {len(changes)}")
    for (frm, to), n in sorted(Counter((c['from'], c['to']) for c in changes).items()):
        print(f"  {frm:>16} -> {to:<16} {n}")
    inc = [c for c in changes if c.get("include")]
    if inc:
        names = ", ".join(f"{c['addr']:#010x} ({c['kind']})" for c in inc)
        print(f"  re-included (were excluded as library code): {names}")
    rt = sum(1 for c in changes if c.get("retrack"))
    if rt:
        print(f"  track changed to match src/: {rt}")
    print(f"left alone: {sum(skipped.values())}")
    for why, n in sorted(skipped.items()):
        print(f"  {n:6}  {why}")
    if a.list:
        for c in changes:
            print(f"  {c['addr']:#010x} {c['from']} -> {c['to']}" + (f" {c['src']}" if c.get("src") else ""))
    if not a.apply:
        print("dry run: nothing written (pass --apply to write)")
        return
    if not changes:
        print("nothing to write")
        return
    print(f"backup: {backup()}")
    apply(con, changes, label)
    print(f"applied {len(changes)} changes")


if __name__ == "__main__":
    main()
