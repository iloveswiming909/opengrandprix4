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
them. Calls need no repair: a `call` target was always made a start by the analysis.

The absorbed code also left the caller with the start's own edges and globals (0x005b5530, a
`mov ecx; jmp 0x5d9290` thunk, was charged with 0x5d9290's `jmp 0x5ae990`). With --apply, call/tail
edges and globals that the caller's own body no longer reaches are removed too (`stale_edge`
events). Extents and sizes are not changed. Rerunning finds nothing new.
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


def find_stale(con, targets: list[int], b=None) -> tuple[list[tuple[int, int, str]], list[tuple[int, int]]]:
    """(caller, dst, kind) edges and (caller, gaddr) globals of the callers covering `targets` that
    the caller's own body, explored with every start known, no longer reaches."""
    b = b or gp4_binary()
    an = Analyzer(b, log=lambda *x: None)
    an.starts = {r[0] for r in con.execute("SELECT addr FROM functions WHERE kind!='data'")} | set(targets)
    callers = sorted({r[0] for t in targets for r in con.execute(
        "SELECT addr FROM functions WHERE kind!='data' AND addr < ? AND end_addr > ?", (t, t))})
    edges, globs = [], []
    for c in callers:
        s = an.summarize(an.explore(c, "lead"))
        now = {(d, "call") for d in s["calls"]} | {(d, "tail") for d in s["tails"]}
        edges += [(c, d, k) for d, k in con.execute("SELECT dst, kind FROM edges WHERE src=?", (c,))
                  if (d, k) not in now]
        globs += [(c, g) for (g,) in con.execute("SELECT gaddr FROM func_globals WHERE addr=?", (c,))
                  if g not in set(s["globals"])]
    return sorted(edges), sorted(globs)


def remove_stale(con, edges: list[tuple[int, int, str]], globs: list[tuple[int, int]], why: str) -> None:
    now = time.time()
    with con:
        for c, d, k in edges:
            con.execute("DELETE FROM edges WHERE src=? AND dst=? AND kind=?", (c, d, k))
            con.execute("INSERT INTO events(ts, addr, agent, event, detail) VALUES(?,?,?,?,?)",
                        (now, c, "lead", "stale_edge", json.dumps({"dst": f"{d:#010x}", "kind": k, "why": why})))
        for c, g in globs:
            con.execute("DELETE FROM func_globals WHERE addr=? AND gaddr=?", (c, g))
            con.execute("INSERT INTO events(ts, addr, agent, event, detail) VALUES(?,?,?,?,?)",
                        (now, c, "lead", "stale_edge", json.dumps({"global": f"{g:#010x}", "why": why})))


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
    stale, globs = find_stale(con, targets)
    for c, d, k in stale:
        print(f"stale {k} {c:#010x} -> {d:#010x}")
    for c, g in globs:
        print(f"stale global {c:#010x} -> {g:#010x}")
    print(f"{len(stale)} stale edges, {len(globs)} stale globals")
    if a.apply and (edges or stale or globs):
        print(f"backup: {backup()}")
        insert_tail_edges(con, edges, "tail into a start added after analyze")
        remove_stale(con, stale, globs, "reached only through a start added after analyze")
        print(f"inserted {len(edges)} edges, removed {len(stale)} edges and {len(globs)} globals")


if __name__ == "__main__":
    main()
