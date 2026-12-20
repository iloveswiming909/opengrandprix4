"""Import the laptop's name proposals (docs/names/proposed-*.tsv) into the ledger (phase 3, C9).

    .venv\\Scripts\\python.exe tools/import_names.py [--dry-run] [--report build/names/import.tsv]

The proposal files are read only (laptop paths are never edited). Each row becomes a `names` row
with its evidence, its source file and a confidence:

    high            -> confirmed
    medium, low     -> provisional (AGENTS.md rule 8: marked as provisional)
    existing, ambiguous -> never imported (listed)
    agrees          -> no change

A row is skipped, and listed with the reason, when:
- the address already has a different name in the ledger (existing names are never overridden);
- its ident is already the name of another address (ledger or another proposal);
- two proposal files give the same address different idents;
- a `function` row's address is not a function start in the ledger, or a `global` row's address
  is a function start;
- the ident is not a C identifier.
A row whose name the ledger already has is kept as is, except that a `high` row raises a
provisional name to confirmed and appends its evidence.
"""
from __future__ import annotations

import argparse
import csv
import re
import sys
import time
from collections import defaultdict
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO))

from gp4re import db as dbm  # noqa: E402

FILES = ["proposed-gp4pp.tsv", "proposed-strings.tsv", "proposed-r5.tsv", "proposed-classes.tsv", "proposed-wave.tsv"]
KIND = {"function": "func", "global": "global", "class": "class"}
CONF = {"high": "confirmed", "medium": "provisional", "low": "provisional"}
IDENT = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")


def load(names_dir: Path) -> list[dict]:
    rows = []
    for f in FILES:
        p = names_dir / f
        if not p.exists():
            continue
        with p.open(encoding="utf-8", newline="") as fh:
            for r in csv.DictReader(fh, delimiter="\t"):
                r["file"] = f
                r["addr_i"] = int(r["address"], 16)
                rows.append(r)
    return rows


def plan(con, rows: list[dict]) -> tuple[list[dict], list[dict]]:
    """(rows to write, rows skipped), each with an `outcome`/`why`."""
    funcs = {r[0] for r in con.execute("SELECT addr FROM functions")}
    have = {r[0]: (r[1], r[2]) for r in con.execute("SELECT addr, name, conf FROM names")}
    by_name = defaultdict(set)
    for a, (n, _) in have.items():
        by_name[n].add(a)
    take, skip = [], []
    # same address, different idents across files: a conflict between proposals
    idents = defaultdict(set)
    for r in rows:
        if r["confidence"] in CONF:
            idents[r["addr_i"]].add(r["ident"])
    seen = set()
    for r in rows:
        a, ident, conf = r["addr_i"], r["ident"], r["confidence"]
        why = None
        if conf not in CONF and conf != "agrees":
            why = f"confidence '{conf}' is not a proposal"
        elif r["kind"] not in KIND:
            why = f"kind '{r['kind']}' is not a ledger name kind (type names live in the headers)"
        elif not IDENT.fullmatch(ident or ""):
            why = f"ident {ident!r} is not a C identifier"
        elif len(idents[a]) > 1:
            why = "proposal files disagree: " + ", ".join(sorted(idents[a]))
        elif r["kind"] == "function" and a not in funcs:
            why = "not a function start in the ledger"
        elif r["kind"] == "global" and a in funcs:
            why = "a function start, proposed as a global"
        elif a in have and have[a][0] != ident and not have[a][0].startswith(("FUN_", "DAT_")):
            why = f"ledger already names it {have[a][0]}"
        elif by_name.get(ident, set()) - {a}:
            why = f"{ident} already names " + ", ".join(f"0x{x:08x}" for x in sorted(by_name[ident] - {a}))
        if why:
            r["why"] = why
            skip.append(r)
            continue
        if (a, ident) in seen:
            continue                                  # the same proposal in two files
        seen.add((a, ident))
        if conf == "agrees" or (a in have and have[a][0] == ident and
                                (have[a][1] == "confirmed" or CONF[conf] == "provisional")):
            r["outcome"] = "unchanged"
        elif a in have and have[a][0] == ident:
            r["outcome"] = "raised to confirmed"
        else:
            r["outcome"] = f"new ({CONF[conf]})"
        by_name[ident].add(a)
        take.append(r)
    return take, skip


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--names-dir", default=str(REPO / "docs" / "names"))
    ap.add_argument("--report", default=str(REPO / "build" / "names" / "import.tsv"))
    a = ap.parse_args()
    con = dbm.connect(readonly=a.dry_run)
    take, skip = plan(con, load(Path(a.names_dir)))
    now = time.time()
    if not a.dry_run:
        with dbm.tx(con):
            for r in take:
                if r["outcome"] == "unchanged":
                    continue
                ev = f"{r['file']} ({r['confidence']}): {r['evidence']}"
                cur = con.execute("SELECT evidence FROM names WHERE addr=?", (r["addr_i"],)).fetchone()
                if r["outcome"] == "raised to confirmed":
                    con.execute("UPDATE names SET conf='confirmed', evidence=?, ts=? WHERE addr=?",
                                ((cur[0] or "") + " | " + ev, now, r["addr_i"]))
                else:
                    con.execute("INSERT OR REPLACE INTO names(addr, name, kind, type, conf, source, evidence, ts) "
                                "VALUES(?,?,?,?,?,?,?,?)",
                                (r["addr_i"], r["ident"], KIND[r["kind"]], None, CONF[r["confidence"]],
                                 "laptop-names", ev, now))
    rep = Path(a.report)
    rep.parent.mkdir(parents=True, exist_ok=True)
    with rep.open("w", encoding="utf-8", newline="\n") as fh:
        fh.write("address\tident\tkind\tconfidence\tfile\toutcome\n")
        for r in take:
            fh.write(f"{r['address']}\t{r['ident']}\t{r['kind']}\t{r['confidence']}\t{r['file']}\t{r['outcome']}\n")
        for r in skip:
            fh.write(f"{r['address']}\t{r['ident']}\t{r['kind']}\t{r['confidence']}\t{r['file']}\tskipped: {r['why']}\n")
    from collections import Counter
    print(("DRY RUN: " if a.dry_run else "") + f"{len(take)} rows taken {dict(Counter(r['outcome'] for r in take))}, "
          f"{len(skip)} skipped; report {rep}")
    for r in skip:
        if r["confidence"] in CONF:
            print(f"  skipped {r['address']} {r['ident']} ({r['file']}, {r['confidence']}): {r['why']}")


if __name__ == "__main__":
    main()
