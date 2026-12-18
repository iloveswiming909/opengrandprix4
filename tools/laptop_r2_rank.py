#!/usr/bin/env python3
"""Rank the R2 (renderer) class clusters by open work (L10, docs/LAPTOP-TASKS.md).

Read-only: the frozen ledger for the vtable references (`?mode=ro`, never state/gp4re.sqlite),
progress/functions.tsv for extents and regions, progress/ledger.txt for states (a start absent
from it is `todo`), docs/t3/vtables.json for the raw tables, split the way gp4re/clusters.py
cuts them (a table ends at every slot address that code references or that starts another
table). A function in the slots of 3+ tables and at most 8 bytes is a generic stub and joins
no cluster; any other shared slot goes to the lowest-addressed table.

"Open" is the wave's view: state todo or deferred (the desktop reclaims deferrals). A cluster
counts as R2 when at least half of its member bytes lie in R2-cpp-renderer.

    python tools/laptop_r2_rank.py            # ranked table, all R2 clusters
    python tools/laptop_r2_rank.py --all      # every cluster, any region
    python tools/laptop_r2_rank.py --json     # machine-readable
"""
from __future__ import annotations

import argparse
import collections
import json
import pathlib
import re
import sqlite3
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))
from gp4re.clusters import split_tables, _load_raw  # noqa: E402
from laptop_freshness import functions_now, states_now  # noqa: E402

LEDGER = ROOT / "state/backups/gp4re.20261208-laptop-frozen.sqlite"
PROPOSED = ROOT / "include/gp4/types/proposed"
OPEN_STATES = {"todo", "deferred"}
GENERIC_MIN = 3
HEX = re.compile(r"0x00([0-9a-f]{6})")


def vtable_refs(con, lo: int, hi: int) -> dict[int, set[int]]:
    refs = collections.defaultdict(set)
    for f, g in con.execute(
        "SELECT addr, gaddr FROM func_globals WHERE gaddr BETWEEN ? AND ?", (lo, hi)
    ):
        refs[g].add(f)
    return refs


def header_of(tables: list[int]) -> dict[int, str]:
    """vtable address -> proposed header that names it, if one does."""
    out = {}
    for h in sorted(PROPOSED.glob("*.h")):
        text = h.read_text(encoding="utf-8", errors="replace")
        for m in HEX.finditer(text):
            a = int(m.group(0), 16)
            if a in tables and a not in out:
                out[a] = h.name
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--all", action="store_true", help="list every cluster, not only R2")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args()

    raw = _load_raw()
    lo = min(raw)
    hi = max(raw) + 4 * max(len(v) for v in raw.values())
    con = sqlite3.connect(f"file:{LEDGER}?mode=ro", uri=True)
    refs = vtable_refs(con, lo, hi)
    tables = split_tables(raw, set(refs))

    funcs = functions_now()                       # addr -> (end, size, kind, region)
    states = states_now()                         # addr -> state (todo when no ledger row)
    seen = collections.Counter(f for slots in tables.values() for f in set(slots))
    heads = header_of(list(tables))

    # member assignment, same rule as gp4re/clusters.py build(): referencing functions first
    # (ctor/dtor), then slots; shared slots to the lowest table; generic stubs to none.
    of: dict[int, tuple[int, int]] = {}           # func -> (vtable, role)  0 ctor/dtor, 1 slot
    for vt in sorted(tables):
        for f in sorted(refs.get(vt, ())):
            if f in funcs and f not in of:
                of[f] = (vt, 0)
        for f in tables[vt]:
            if (
                f in funcs
                and f not in of
                and not (seen[f] >= GENERIC_MIN and funcs[f][1] <= 8)
            ):
                of[f] = (vt, 1)

    members = collections.defaultdict(list)
    for f, (vt, role) in of.items():
        members[vt].append((f, role))

    rows = []
    for vt in sorted(tables):
        mem = members.get(vt, [])
        if not mem:
            continue
        tot_bytes = sum(funcs[f][1] for f, _ in mem)
        r2_bytes = sum(funcs[f][1] for f, _ in mem if funcs[f][3] == "R2-cpp-renderer")
        open_m = [(f, r) for f, r in mem if states.get(f, "todo") in OPEN_STATES]
        open_b = sum(funcs[f][1] for f, _ in open_m)
        by_state = collections.Counter(states.get(f, "todo") for f, _ in mem)
        regions = collections.Counter(funcs[f][3] for f, _ in mem)
        rows.append({
            "vtable": f"0x{vt:08x}",
            "slots": len(tables[vt]),
            "members": len(mem),
            "bytes": tot_bytes,
            "r2_share": round(r2_bytes / tot_bytes, 3) if tot_bytes else 0.0,
            "open": len(open_m),
            "open_bytes": open_b,
            "states": dict(by_state.most_common()),
            "region": regions.most_common(1)[0][0],
            "header": heads.get(vt, ""),
        })

    r2 = [r for r in rows if r["r2_share"] >= 0.5]
    show = rows if args.all else r2
    show = sorted(show, key=lambda r: (-r["open_bytes"], -r["open"], r["vtable"]))
    if args.json:
        print(json.dumps(show, indent=1))
        return 0

    print(f"{'vtable':<11} {'slots':>5} {'mem':>4} {'open':>4} {'open_B':>7} "
          f"{'bytes':>7} {'R2':>5}  states  region  header")
    for r in show:
        st = ",".join(f"{k}:{v}" for k, v in r["states"].items())
        print(f"{r['vtable']:<11} {r['slots']:>5} {r['members']:>4} {r['open']:>4} "
              f"{r['open_bytes']:>7} {r['bytes']:>7} {r['r2_share']:>5}  {st:<38} "
              f"{r['region']}  {r['header']}")
    print(f"\n{len(r2)} R2 clusters (member bytes >= half R2), "
          f"{sum(r['open'] for r in r2)} open methods, "
          f"{sum(r['open_bytes'] for r in r2)} open bytes. "
          f"len(tables)={len(tables)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
