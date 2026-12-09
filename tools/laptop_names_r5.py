#!/usr/bin/env python3
"""docs/names/proposed-r5.tsv from docs/laptop/names-r5.txt (owner answer 2026-12-09 (4), A3).

names-r5.txt is the laptop's record of its 8 R5 names (address, ledger-form name, evidence). Each
row gets the function's state (tools/laptop_freshness.py) and whether the frozen ledger carries the
same name; `medium` when the class name is inferred, `high` otherwise. The ident column is written
by tools/laptop_names_common.py.

    python tools/laptop_names_r5.py
"""
from __future__ import annotations

import pathlib
import sqlite3
import sys

from laptop_names_common import NAMES, write_names  # noqa: E402  (tools/ is sys.path[0])
from laptop_freshness import states_now  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parents[1]
LEDGER = ROOT / "state/backups/gp4re.20261208-laptop-frozen.sqlite"
SRC = ROOT / "docs/laptop/names-r5.txt"


def main():
    db = sqlite3.connect(f"file:{LEDGER}?mode=ro", uri=True)
    names = dict(db.execute("select addr, name from names"))
    state = states_now(dict(db.execute("select addr, state from ledger")))
    rows = []
    for line in SRC.read_text().splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        a, nm, ev = (x.strip() for x in line.split(",", 2))
        addr = int(a, 16)
        ev += f"; ledger {state.get(addr) or 'not queued'}"
        ev += "; ledger name matches (recorded provisional on the laptop)" if names.get(addr) == nm \
            else f"; ledger name {names.get(addr) or 'none'}"
        rows.append((f"0x{addr:08x}", nm, "function", ev, "medium" if "inferred" in ev else "high"))
    n = write_names(NAMES / "proposed-r5.tsv", rows)
    print(f"docs/names/proposed-r5.tsv: {n} rows from {SRC.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
