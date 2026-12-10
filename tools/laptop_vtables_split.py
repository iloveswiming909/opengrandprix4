"""Regenerate build/types/classes/_vtables_split.json with the desktop's split (laptop session 18, read-only).

Owner answer 2026-12-10 (8) A3: where the laptop's vtable split and `gp4re/clusters.py` differ, the
laptop uses the desktop's. This tool cuts `docs/t3/vtables.json` with `gp4re.clusters.split_tables`
(at every slot that is another table's start or is referenced by code), taking the references from the
frozen ledger's `func_globals` (opened `?immutable=1`). Row format is unchanged:
[accepted storers, slot count, vtable, storers]. Storers are kept from session 4's store scan for every
table it already had (the functions that store the vtable: constructors, destructors); `func_globals` also
lists functions that only compare or read it (8 tables would gain such rows), which would change the
method counts. A table new to the split takes its `func_globals` references.

Session 4's one-off split had 196 tables; this one has 195. The difference is the library table
0x005f1aa8 (D3DX region, slot functions kind `lib`): session 4 cut it at 0x005f1ae8 (16 + 11 slots),
but no function in the ledger and no dword in GP4.exe references 0x005f1ae8, so it stays one table of 27.

    python tools/laptop_vtables_split.py [--write]
"""
from __future__ import annotations

import argparse
import json
import pathlib
import sqlite3
import sys
from collections import defaultdict

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
from gp4re.clusters import _load_raw, split_tables  # noqa: E402  (pure functions; no ledger access)

FROZEN = ROOT / "state/backups/gp4re.20261208-laptop-frozen.sqlite"
OUT = ROOT / "build/types/classes/_vtables_split.json"


def accepted() -> set[int]:
    out = set()
    for line in (ROOT / "progress/ledger.txt").read_text().splitlines():
        p = line.split()
        if len(p) >= 2 and p[1].startswith("accepted"):
            out.add(int(p[0], 16))
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--write", action="store_true")
    a = ap.parse_args()
    raw = _load_raw()
    con = sqlite3.connect(f"file:{FROZEN}?immutable=1", uri=True)
    lo, hi = min(raw), max(raw) + 4 * max(len(v) for v in raw.values())
    refs = defaultdict(set)
    for f, g in con.execute("SELECT addr, gaddr FROM func_globals WHERE gaddr BETWEEN ? AND ?", (lo, hi)):
        refs[g].add(f)
    tables = split_tables(raw, set(refs))
    acc = accepted()
    old = {r[2]: r for r in json.loads(OUT.read_text())} if OUT.exists() else {}
    rows = []
    for vt in sorted(tables):
        key = f"0x{vt:08x}"
        st = [int(x, 16) for x in old[key][3]] if key in old else sorted(refs.get(vt, ()))
        rows.append([sum(f in acc for f in st), len(tables[vt]), key, [f"0x{f:08x}" for f in st]])
    new = {r[2]: r for r in rows}
    print(f"tables {len(rows)} (was {len(old)}); only old {sorted(set(old) - set(new))}; "
          f"only new {sorted(set(new) - set(old))}; slot count changed "
          f"{[(k, old[k][1], new[k][1]) for k in sorted(set(old) & set(new)) if old[k][1] != new[k][1]]}; "
          f"storers changed {[k for k in sorted(set(old) & set(new)) if old[k][3] != new[k][3]]}")
    if a.write:
        OUT.write_text(json.dumps(rows))
        print(f"wrote {OUT.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
