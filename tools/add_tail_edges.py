"""Lead helper: add the tail edges that run INTO function starts registered after `gp4re analyze`.

    python tools/add_tail_edges.py                 # dry run: the starts tools/add_starts.py added
    python tools/add_tail_edges.py --apply         # back up state/gp4re.sqlite, then insert
    python tools/add_tail_edges.py 0x45ef30 ...    # only these starts

When the analysis ran, a start that was not yet known was only a jump target, so a caller that
jumps into it absorbed its code as a chunk of its own: no `tail` edge, and an extent that runs over
the new start. The shape audit takes a function's original callees from `edges`, so a
reconstruction that calls the start through its original address shows it as an extra callee
(tier C). `tools/add_starts.py` records the edges out of a new start but not the ones into it.

This tool re-explores every function whose extent (addr, end_addr] covers one of the starts, with
every known start in place, and inserts (caller, start, 'tail') for each tail that lands on one of
them. Calls need no repair: a `call` target was always made a start by the analysis. Extents and
sizes are not changed. Each inserted edge is logged as a `tail_edge` event; rerunning inserts
nothing new.
"""
import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from gp4re.analyze import Analyzer   # noqa: E402
from gp4re.verify import gp4_binary  # noqa: E402

DB = ROOT / "state" / "gp4re.sqlite"


def added_starts(con) -> list[int]:
    return sorted({r[0] for r in con.execute("SELECT addr FROM events WHERE event='add_start'")})


def find_tail_edges(con, targets: list[int], b=None) -> list[tuple[int, int]]:
    """(caller, target) tail edges into `targets` that `edges` does not hold yet."""
    b = b or gp4_binary()
    an = Analyzer(b, log=lambda *x: None)
    an.starts = {r[0] for r in con.execute("SELECT addr FROM functions WHERE kind!='data'")} | set(targets)
    tset = set(targets)
    have = {(s, d) for s, d in con.execute("SELECT src, dst FROM edges WHERE kind='tail'")}
    found: set[tuple[int, int]] = set()
    for t in targets:
        callers = [r[0] for r in con.execute(
            "SELECT addr FROM functions WHERE kind!='data' AND addr < ? AND end_addr > ?", (t, t))]
        for c in callers:
            f = an.explore(c, "lead")
            for d in f.tails & tset:
                if d != c and (c, d) not in have:
                    found.add((c, d))
    return sorted(found)


def insert_tail_edges(con, edges: list[tuple[int, int]], why: str) -> None:
    now = time.time()
    with con:
        for c, d in edges:
            con.execute("INSERT OR IGNORE INTO edges VALUES(?,?,?)", (c, d, "tail"))
            con.execute("INSERT INTO events(ts, addr, agent, event, detail) VALUES(?,?,?,?,?)",
                        (now, c, "lead", "tail_edge", json.dumps({"dst": f"{d:#010x}", "why": why})))


def backup() -> Path:
    dest = ROOT / "state" / "backups" / f"gp4re.{time.strftime('%Y%m%d-%H%M%S')}.before-tail-edges.sqlite"
    dest.parent.mkdir(parents=True, exist_ok=True)
    src, out = sqlite3.connect(DB), sqlite3.connect(dest)
    with out:
        src.backup(out)
    out.close()
    src.close()
    return dest


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("addrs", nargs="*", help="starts to repair (default: every add_start event)")
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args()
    con = sqlite3.connect(DB)
    targets = [int(x, 16) for x in a.addrs] or added_starts(con)
    edges = find_tail_edges(con, targets)
    by_dst: dict[int, list[int]] = {}
    for c, d in edges:
        by_dst.setdefault(d, []).append(c)
    for d in sorted(by_dst):
        print(f"{d:#010x} <- {' '.join(f'{c:#010x}' for c in by_dst[d])}")
    print(f"{len(targets)} starts, {len(by_dst)} with new tail callers, {len(edges)} edges")
    if a.apply and edges:
        print(f"backup: {backup()}")
        insert_tail_edges(con, edges, "tail into a start added after analyze")
        print(f"inserted {len(edges)} edges")


if __name__ == "__main__":
    main()
