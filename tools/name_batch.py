"""Names at accept (review N/1d): collect the workers' proposed names and apply the approved ones.

Workers put optional `"names": [{"addr", "name", "evidence"}]` in their JSON summary. This reads
the summaries from the session transcripts (no model tokens; same reader as token_report.py),
writes one tsv per wave for the lead's batch review, and applies the rows marked approved as
**provisional** names (`work name` without --force; a conflict goes to names_proposed).

Accepted sources are not rewritten (only `work accept` writes src/): a function whose GP4_IMPL
still says FUN_ after approval joins the phase 6 rename list (readability lint).

    python tools/name_batch.py collect --since 2026-12-11T09:00 --out docs/naming/wave1.tsv
    (edit the tsv: approve = y | n, with a note for n)
    python tools/name_batch.py apply docs/naming/wave1.tsv
"""
from __future__ import annotations

import argparse
import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))
import token_report as tr  # noqa: E402

NAME_RE = re.compile(r"^[A-Z][A-Za-z0-9]*(_[A-Za-z0-9]+)*$")
COLS = ["addr", "name", "evidence", "agent", "state", "current", "approve", "note"]


def collect(a):
    since = tr.ts(a.since) if a.since else None
    until = tr.ts(a.until) if a.until else None
    pd = tr.project_dir()
    from gp4re import db as dbm
    con = dbm.connect(readonly=True)
    rows = []
    for sub in pd.glob("*/subagents"):
        for t in sub.glob("agent-*.jsonl"):
            if not any(True for _ in tr.usage_rows(t, since, until)):
                continue
            s = tr.summary_json(tr.final_report(t)) or {}
            for n in s.get("names") or []:
                try:
                    addr = int(str(n.get("addr")), 16)
                except ValueError:
                    continue
                st = con.execute("SELECT state FROM ledger WHERE addr=?", (addr,)).fetchone()
                cur = con.execute("SELECT name, conf FROM names WHERE addr=?", (addr,)).fetchone()
                name = str(n.get("name", ""))
                auto = "" if NAME_RE.match(name) else "n"
                rows.append({"addr": f"0x{addr:08x}", "name": name, "evidence": str(n.get("evidence", "")),
                             "agent": s.get("agent", "?"), "state": st[0] if st else "?",
                             "current": f"{cur[0]} ({cur[1]})" if cur else "",
                             "approve": auto, "note": "name style" if auto else ""})
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    with open(a.out, "w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, COLS, delimiter="\t")
        w.writeheader()
        w.writerows(sorted(rows, key=lambda r: r["addr"]))
    print(f"{len(rows)} proposals -> {a.out}")


REPLACE = "replaces our provisional "    # tools/import_gp4decomp.py step 2 rule


def replace_provisional(con, dbm, addr, old, new, kind, evidence):
    """Swap one provisional name for another (still provisional); never touches a confirmed name."""
    import time
    with dbm.tx(con):
        cur = con.execute("SELECT name, conf, evidence FROM names WHERE addr=?", (addr,)).fetchone()
        if cur is None or cur[0] != old or cur[1] != "provisional":
            return f"skipped: current is {tuple(cur[:2]) if cur else None}, the row expected {old} (provisional)"
        ev = f"{evidence}; replaced provisional {old} (its evidence: {cur[2]})"
        con.execute("UPDATE names SET name=?, kind=?, source='lead', evidence=?, ts=? WHERE addr=?",
                    (new, kind, ev, time.time(), addr))
        con.execute("UPDATE names_proposed SET resolved=1 WHERE addr=? AND name=?", (addr, new))
        return f"replaced {old}"


def apply(a):
    from gp4re import db as dbm, work
    con = dbm.connect()
    n = 0
    with open(a.tsv, encoding="utf-8") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            if r.get("approve", "").strip().lower() not in ("y", "yes"):
                continue
            kind = (r.get("kind") or "func").strip() or "func"     # imported batches carry func | global
            who = "worker " if r.get("agent", "") not in ("gp4-decomp",) else ""
            note = r.get("note") or ""
            if note.startswith(REPLACE):
                if not a.replace_provisional:
                    print(f"{r['addr']} {r['name']}: held ({note}; pass --replace-provisional)")
                    continue
                old = note[len(REPLACE):].split(":")[0].strip()
                res = replace_provisional(con, dbm, int(r["addr"], 16), old, r["name"], kind,
                                          f"{who}{r['agent']}: {r['evidence']} (provisional, batch "
                                          f"{Path(a.tsv).name}, {note})")
                print(f"{r['addr']} {r['name']}: {res}")
                n += 1
                continue
            res = work.name(con, int(r["addr"], 16), r["name"], None, "lead",
                            f"{who}{r['agent']}: {r['evidence']} (provisional, batch {Path(a.tsv).name})",
                            kind, False)
            print(f"{r['addr']} {r['name']}: {res}")
            n += 1
    print(f"{n} approved rows applied")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sp = ap.add_subparsers(dest="cmd", required=True)
    c = sp.add_parser("collect")
    c.add_argument("--since")
    c.add_argument("--until")
    c.add_argument("--out", required=True)
    c.set_defaults(fn=collect)
    p = sp.add_parser("apply")
    p.add_argument("tsv")
    p.add_argument("--replace-provisional", action="store_true",
                   help="apply rows whose note says 'replaces our provisional X' (never a confirmed name)")
    p.set_defaults(fn=apply)
    a = ap.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()
