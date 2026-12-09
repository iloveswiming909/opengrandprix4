"""Lead helper: import a ledger export (docs/laptop/r5-ledger.jsonl, task L0) into the single ledger.

    python tools/import_ledger_jsonl.py docs/laptop/r5-ledger.jsonl --why "<reason>" [--dry]

One JSON row per function whose state differs from the split baseline (fields: addr, state,
track, src, why, needs, attempts, best, name*, baseline_state, new_start, end_addr, size,
edges_added/removed, imports_added/removed). For each row:

- new starts (`new_start`) are registered first with tools/add_starts.py (its own events, tail
  edges and stale-edge cleanup); their extent must come out as the export's end_addr/size;
- the desktop row must still be in `baseline_state` (otherwise the row is skipped and reported:
  both machines changed it);
- an accepted or accepted-runtime row is imported only if its `src` exists in the tree; otherwise
  it is skipped and reported;
- state, track, src, why, needs, attempts and best are set; edge and import differences the
  analysis has not already applied are applied; a name is added when the address has none;
- each change is logged as one `ledger_import` event (detail: old row, new row, edge/import/name
  changes, why).

A backup of the database is written to state/backups/ first.
"""
import argparse
import json
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DB = ROOT / "state" / "gp4re.sqlite"
sys.path.insert(0, str(Path(__file__).resolve().parent))
from goal_restore import backup  # noqa: E402

COLS = ("state", "track", "src", "why", "needs", "attempts", "best")


def h(x: str | None) -> int | None:
    return int(x, 16) if x else None


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("jsonl")
    ap.add_argument("--why", required=True)
    ap.add_argument("--dry", action="store_true")
    a = ap.parse_args()
    rows = [json.loads(line) for line in open(a.jsonl, encoding="utf-8") if line.strip()]
    con = sqlite3.connect(DB)
    con.row_factory = sqlite3.Row
    known = {r[0] for r in con.execute("SELECT addr FROM functions")}
    starts = [r["addr"] for r in rows if r.get("new_start") and h(r["addr"]) not in known]
    print(f"{len(rows)} rows; new starts to register: {len(starts)}")
    if a.dry:
        return
    print("backup:", backup(con, "before-ledger-import").relative_to(ROOT))
    if starts:
        con.close()
        subprocess.run([sys.executable, str(ROOT / "tools" / "add_starts.py"), "--why",
                        f"{a.why} (new start in {Path(a.jsonl).name})", *starts], check=True)
        con = sqlite3.connect(DB)
        con.row_factory = sqlite3.Row
    skipped, done, counts = [], 0, {}
    now = time.time()
    with con:
        for r in rows:
            addr = h(r["addr"])
            cur = con.execute("SELECT * FROM ledger WHERE addr=?", (addr,)).fetchone()
            fn = con.execute("SELECT end_addr, size FROM functions WHERE addr=?", (addr,)).fetchone()
            if cur is None or fn is None:
                skipped.append((r["addr"], "no ledger/function row")); continue
            if r.get("new_start") and (r.get("end_addr") and fn["end_addr"] != h(r["end_addr"])
                                       or r.get("size") and fn["size"] != r["size"]):
                skipped.append((r["addr"], f"extent {fn['end_addr']:#x}/{fn['size']} != export"))
                continue
            base = r.get("baseline_state") or "todo"   # new starts: add_starts made them todo
            if cur["state"] != base:
                skipped.append((r["addr"], f"desktop state {cur['state']} != baseline {base}"))
                continue
            if r["state"].startswith("accepted") and not (r.get("src") and (ROOT / r["src"]).is_file()):
                skipped.append((r["addr"], f"accepted but source missing: {r.get('src')}"))
                continue
            old = {k: cur[k] for k in COLS}
            new = {k: r.get(k) for k in COLS}
            new["attempts"] = new["attempts"] or 0
            change = {}
            for s, d, kind in map(lambda e: (addr, h(e[0]), e[1]), r.get("edges_added") or []):
                if con.execute("INSERT OR IGNORE INTO edges VALUES(?,?,?)", (s, d, kind)).rowcount:
                    change.setdefault("edges_added", []).append([f"{d:#010x}", kind])
            for s, d, kind in map(lambda e: (addr, h(e[0]), e[1]), r.get("edges_removed") or []):
                if con.execute("DELETE FROM edges WHERE src=? AND dst=? AND kind=?", (s, d, kind)).rowcount:
                    change.setdefault("edges_removed", []).append([f"{d:#010x}", kind])
            for imp in r.get("imports_added") or []:
                if con.execute("INSERT OR IGNORE INTO func_imports VALUES(?,?)", (addr, imp)).rowcount:
                    change.setdefault("imports_added", []).append(imp)
            for imp in r.get("imports_removed") or []:
                if con.execute("DELETE FROM func_imports WHERE addr=? AND import=?", (addr, imp)).rowcount:
                    change.setdefault("imports_removed", []).append(imp)
            if r.get("name") and not con.execute("SELECT 1 FROM names WHERE addr=?", (addr,)).fetchone():
                clash = con.execute("SELECT addr FROM names WHERE name=?", (r["name"],)).fetchone()
                if clash:
                    skipped.append((r["addr"], f"name {r['name']} already at {clash[0]:#x}"))
                else:
                    con.execute("INSERT INTO names(addr, name, kind, type, conf, source, evidence, ts) "
                                "VALUES(?,?,?,?,?,?,?,?)",
                                (addr, r["name"], r.get("name_kind") or "func", None,
                                 r.get("name_conf") or "provisional", "laptop", r.get("name_evidence"), now))
                    change["name"] = r["name"]
            if old == new and not change:
                continue
            con.execute("UPDATE ledger SET state=?, track=?, src=?, why=?, needs=?, attempts=?, best=?, "
                        "owner=NULL, lease_until=NULL, updated=? WHERE addr=?",
                        (*[new[k] for k in COLS], now, addr))
            con.execute("INSERT INTO events(ts, addr, agent, event, detail) VALUES(?,?,?,?,?)",
                        (now, addr, "lead", "ledger_import",
                         json.dumps({"why": a.why, "from": Path(a.jsonl).name,
                                     "old": {k: old[k] for k in ("state", "src", "attempts")},
                                     "new": {k: new[k] for k in ("state", "src", "attempts")},
                                     **change})))
            done += 1
            counts[r["state"]] = counts.get(r["state"], 0) + 1
    print(f"imported {done} rows {counts}; skipped {len(skipped)}")
    for s in skipped:
        print("  skipped", *s)


if __name__ == "__main__":
    main()
