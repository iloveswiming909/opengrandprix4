#!/usr/bin/env python3
"""Shared writer for docs/names/proposed-*.tsv (owner answer 2026-12-09 (4), A3).

Every names tool writes its file through `write_names`, which fills the `ident` column. Name files
are only ever generated, never edited by hand; hand judgments live in the tools' inputs
(`docs/names/classes.in.tsv`, `docs/laptop/names-r5.txt`), which have no `ident` column.

`name` is the readable form (`Class::Method`); `ident` is the ledger and C-symbol form
(`Class_Method`). Plain functions and globals carry the same value in both columns. Constructors
(`Class::Class`) become `Class_Constructor`, destructors (`Class::~Class`) `Class_Destructor`, and
the vtable slot that runs the destructor body and then frees the object (MSVC's
``Class::`scalar deleting destructor'``) `Class_DeletingDestructor` (owner rulings 2026-12-09).
A name in ledger form whose prefix is a class named in any name file (`FontManager_StaticInit`)
gets its `Class::Method` form back in `name` (`FontManager::StaticInit`).
"""
from __future__ import annotations

import csv
import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parents[1]
NAMES = ROOT / "docs" / "names"
CLASSES_IN = NAMES / "classes.in.tsv"
COLS = ["address", "name", "ident", "kind", "evidence", "confidence"]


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


def known_classes(extra_names=()) -> set[str]:
    """Classes named (`Class::...`) in the class input, the generated name files and `extra_names`."""
    names = list(extra_names)
    for f in sorted(NAMES.glob("proposed-*.tsv")) + [CLASSES_IN]:
        if f.exists():
            with open(f, newline="") as fh:
                names += [r["name"] for r in csv.DictReader(fh, delimiter="\t")]
    return {n.rpartition("::")[0] for n in names if "::" in n}


def class_form(name: str, classes: set[str]) -> str:
    if "::" in name or "_" not in name:
        return name
    cls = next((c for c in sorted(classes, key=len, reverse=True)
                if "::" not in c and name.startswith(c + "_") and len(name) > len(c) + 1), None)
    return f"{cls}::{name[len(cls) + 1:]}" if cls else name


def write_names(path: pathlib.Path, rows, split_ledger_form: bool = True) -> int:
    """rows: (address, name, kind, evidence, confidence). Writes `path` with the ident column."""
    rows = list(rows)
    classes = known_classes(r[1] for r in rows) if split_ledger_form else set()
    path.parent.mkdir(parents=True, exist_ok=True)
    with open(path, "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(COLS)
        for a, nm, kind, ev, conf in rows:
            nm = class_form(nm, classes) if split_ledger_form else nm
            w.writerow([a, nm, ident(nm), kind, ev, conf])
    return len(rows)


def read_input(path: pathlib.Path):
    """A hand-kept input TSV (address, name, kind, evidence, confidence; no ident)."""
    with open(path, newline="") as fh:
        rows = list(csv.DictReader(fh, delimiter="\t"))
    if rows and "ident" in rows[0]:
        raise SystemExit(f"{path}: inputs carry no ident column (it is generated)")
    return [(r["address"], r["name"], r["kind"], r["evidence"], r["confidence"]) for r in rows]
