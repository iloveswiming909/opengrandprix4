"""Apply docs/boundaries/rulings.tsv to the ledger (phase 1, C4).

    python tools/apply_rulings.py [--dry] [--out docs/boundaries]

Backs the database up first (state/backups/gp4re.<ts>.rulings.sqlite), then for each ruling:

  data C / absorb F  the false start T (the row's addr for `data`, the fall-through target for
                     `absorb`) becomes kind 'data', state excluded, with the ruling's reason; C/F
                     is re-explored (tools/reextent.py) and grows over it
  reinclude          T goes back from excluded to todo (why cleared) and is re-explored with
                     --force; F already stops at T, so F's fall-through is a tail call to T
  add-start[+reextent C]   tools/add_starts.py registers the start (tail edges from the
                     functions jumping to it included); C is re-explored with --force and shrinks
  reextent           tools/reextent.py --force on the row's addr

Every change is an `events` row (agent lead, event boundary_ruling / the tools' own events) and a
line in build/boundary-apply.log. Rulings already applied are skipped, so the tool can be rerun.

    python tools/apply_rulings.py --history

writes <out>/applied.tsv from the events table: every ruling applied (boundary_ruling events and
the starts add_starts.py registered for a boundary ruling or for fix_switches), with its reason.
Applied rulings disappear from rulings.tsv on the next pass (the disagreement is gone), so this
file is their record.
"""
from __future__ import annotations

import argparse
import csv
import json
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
PY = sys.executable
LOG = ROOT / "build" / "boundary-apply.log"


def log(msg: str) -> None:
    print(msg)
    with LOG.open("a", encoding="utf-8") as fh:
        fh.write(f"{time.strftime('%Y-%m-%d %H:%M:%S')} {msg}\n")


def run(args: list[str], dry: bool) -> None:
    log("  $ " + " ".join(args[1:]))
    if dry:
        return
    p = subprocess.run(args, cwd=ROOT, capture_output=True, text=True)
    for line in (p.stdout + p.stderr).strip().splitlines()[-3:]:
        log("    " + line)
    if p.returncode:
        raise SystemExit(f"failed: {' '.join(args)}")


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(ROOT / "docs" / "boundaries"))
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--history", action="store_true", help="write <out>/applied.tsv from the events")
    a = ap.parse_args()
    out = Path(a.out)
    if a.history:
        con = sqlite3.connect(ROOT / "state" / "gp4re.sqlite")
        rows = []
        for ts, addr, ev, d in con.execute(
                "SELECT ts, addr, event, detail FROM events WHERE event IN ('boundary_ruling', 'add_start') "
                "ORDER BY ts, id"):
            d = json.loads(d or "{}")
            if ev == "add_start":
                why = d.get("why", "")
                if "boundary ruling" not in why and "fix_switches" not in why and "switch" not in why:
                    continue
                rows.append((ts, addr, "add-start", why))
            else:
                extra = d.get("parent") or d.get("from") or ""
                rows.append((ts, addr, f"{d['ruling']} {extra}".strip(), d.get("reason", "")))
        now = {r[0]: (r[1], r[2]) for r in con.execute(
            "SELECT f.addr, f.kind, l.state FROM functions f LEFT JOIN ledger l USING(addr)")}
        with (out / "applied.tsv").open("w", encoding="utf-8", newline="\n") as fh:
            fh.write("date\taddr\tchange\tnow\treason\n")
            for ts, addr, ch, why in rows:
                k, st_ = now.get(addr, ("", ""))
                fh.write(f"{time.strftime('%Y-%m-%d %H:%M', time.localtime(ts))}\t0x{addr:08x}\t{ch}\t"
                         f"{st_}/{k}\t{why}\n")
        print(f"wrote {len(rows)} applied rulings to {out / 'applied.tsv'}")
        return
    rulings = [r for r in csv.DictReader((out / "rulings.tsv").open(encoding="utf-8"), delimiter="\t")
               if r["ruling"] and r["ruling"] != "leave"]
    con = sqlite3.connect(ROOT / "state" / "gp4re.sqlite")
    if not a.dry and rulings:
        from goal_restore import backup
        log(f"backup {backup(con, 'rulings')}")
    st = lambda x: (con.execute("SELECT f.kind, l.state FROM functions f LEFT JOIN ledger l USING(addr) "
                                "WHERE addr=?", (x,)).fetchone() or (None, None))
    now = time.time()
    reextent, force = set(), set()
    order = {"data": 0, "absorb": 0, "reinclude": 1, "add-start": 2, "add-start+reextent": 2, "reextent": 3}
    for r in sorted(rulings, key=lambda r: (order[r["ruling"].split()[0]], r["addr"])):
        verb, *arg = r["ruling"].split()
        addr = int(r["addr"], 16)
        if verb in ("data", "absorb"):
            t = addr if verb == "data" else int(r["related"], 16)
            parent = int(arg[0], 16)
            if st(t)[0] == "data":
                continue
            log(f"{verb}: 0x{t:08x} -> kind data, excluded; re-extend 0x{parent:08x} ({r['reason']})")
            if not a.dry:
                with con:
                    con.execute("UPDATE functions SET kind='data' WHERE addr=?", (t,))
                    con.execute("UPDATE ledger SET state='excluded', why=?, updated=? WHERE addr=?",
                                (f"false start ({verb} into 0x{parent:08x}): {r['reason']}"[:400], now, t))
                    con.execute("INSERT INTO events(ts, addr, agent, event, detail) VALUES(?,?,?,?,?)",
                                (now, t, "lead", "boundary_ruling", json.dumps(
                                    {"ruling": verb, "parent": hex(parent), "reason": r["reason"]})))
            reextent.add(parent)
        elif verb == "reinclude":
            t = int(r["related"], 16)
            if st(t)[1] != "excluded":
                continue
            log(f"reinclude: 0x{t:08x} excluded -> todo ({r['reason']})")
            if not a.dry:
                with con:
                    con.execute("UPDATE ledger SET state='todo', why=NULL, updated=? WHERE addr=?", (now, t))
                    con.execute("INSERT INTO events(ts, addr, agent, event, detail) VALUES(?,?,?,?,?)",
                                (now, t, "lead", "boundary_ruling", json.dumps(
                                    {"ruling": "reinclude", "from": r["addr"], "reason": r["reason"]})))
            force.add(t)
        elif verb.startswith("add-start"):
            if st(addr)[0] is not None:
                continue
            log(f"add-start: 0x{addr:08x} ({r['reason']})")
            run([PY, "tools/add_starts.py", "--why", f"boundary ruling: {r['reason']}"[:300], r["addr"]], a.dry)
            if arg:
                force.add(int(arg[0], 16))
        elif verb == "reextent":
            force.add(addr)
    if reextent:
        run([PY, "tools/reextent.py", "--apply"] + [f"0x{x:08x}" for x in sorted(reextent)], a.dry)
    if force:
        run([PY, "tools/reextent.py", "--force", "--apply"] + [f"0x{x:08x}" for x in sorted(force)], a.dry)
    log(f"done: {len(rulings)} rulings, {len(reextent)} grown, {len(force)} forced re-extents")


if __name__ == "__main__":
    main()
