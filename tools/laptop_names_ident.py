#!/usr/bin/env python3
"""Add the `ident` column to docs/names/proposed-*.tsv (owner ruling 2026-12-09).

`name` stays in the readable `Class::Method` form; `ident` is the ledger and C-symbol form
`Class_Method`. Plain functions and globals carry the same value in both columns.
Constructors (`Class::Class`) become `Class_Constructor`, destructors (`Class::~Class`)
`Class_Destructor` (the ledger has no precedent for either yet), and the vtable slot that runs
the destructor body and then frees the object (MSVC's ``Class::`scalar deleting destructor'``,
e.g. CAAudioDriverDX8EAX slot 6, 0x005ac880) `Class_DeletingDestructor` (owner ruling
2026-12-09). A name already in ledger form
whose prefix is a class named elsewhere in these files (`Class::...`) gets its `Class::Method`
form back in `name`.

Run it after laptop_names_gp4pp.py / laptop_names_strings.py, which write the files without
the column; it is idempotent.

    python tools/laptop_names_ident.py
"""
from __future__ import annotations

import csv
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
FILES = sorted((ROOT / "docs" / "names").glob("proposed-*.tsv"))


def ident(name: str) -> str:
    if "::" not in name:
        return name
    cls, _, meth = name.rpartition("::")
    cls_id = cls.replace("::", "_")
    if "deleting destructor" in meth:
        meth = "DeletingDestructor"
    elif meth == cls.rpartition("::")[2]:
        meth = "Constructor"
    elif meth.startswith("~"):
        meth = "Destructor"
    return re.sub(r"\W", "_", f"{cls_id}_{meth}")


def main():
    tables = {}
    for f in FILES:
        with open(f, newline="") as fh:
            tables[f] = list(csv.DictReader(fh, delimiter="\t"))
    classes = {r["name"].rpartition("::")[0] for rows in tables.values() for r in rows if "::" in r["name"]}
    for f, rows in tables.items():
        n_split = 0
        for r in rows:
            nm = r["name"]
            if "::" not in nm and "_" in nm:
                cls = next((c for c in sorted(classes, key=len, reverse=True)
                            if "::" not in c and nm.startswith(c + "_") and len(nm) > len(c) + 1), None)
                if cls:
                    nm = f"{cls}::{nm[len(cls) + 1:]}"
                    n_split += 1
            r["name"], r["ident"] = nm, ident(nm)
        cols = ["address", "name", "ident", "kind", "evidence", "confidence"]
        with open(f, "w", newline="") as fh:
            w = csv.DictWriter(fh, fieldnames=cols, delimiter="\t", lineterminator="\n", extrasaction="ignore")
            w.writeheader()
            w.writerows(rows)
        n_diff = sum(r["name"] != r["ident"] for r in rows)
        print(f"{f.relative_to(ROOT)}: {len(rows)} rows, {n_diff} with ident != name, {n_split} ledger-form names given Class::")
    return 0


if __name__ == "__main__":
    sys.exit(main())
