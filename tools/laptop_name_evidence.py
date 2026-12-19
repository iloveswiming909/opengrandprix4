#!/usr/bin/env python3
"""Dump the naming evidence for a list of function addresses (L12).

Read-only: the frozen ledger opened `?immutable=1` (never state/gp4re.sqlite), the committed
`progress/` snapshots for current states and names, `docs/t3/vtables.json` for vtable slots,
and the `docs/names/` + `docs/naming/` tables for hits in already-mined sources. For each
address it prints the current ledger.txt state, the frozen name (if any), the strings and
other globals the frozen analysis records for the function, its imports, call edges, the
vtables that hold it as a slot, name-table hits, and the accepted source's GP4_IMPL line.

    python tools/laptop_name_evidence.py 0x0045ad10 0x005aa930
    python tools/laptop_name_evidence.py --file addrs.txt
"""
from __future__ import annotations

import argparse
import csv
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FROZEN = ROOT / "state/backups/gp4re.20261208-laptop-frozen.sqlite"
HEXADDR = re.compile(r"0x[0-9a-fA-F]+")


def ledger_states() -> dict[int, str]:
    out = {}
    for line in (ROOT / "progress/ledger.txt").read_text().splitlines():
        if line.startswith("0x"):
            a, state = line.split()[:2]
            out[int(a, 16)] = state
    return out


def export_names() -> dict[int, tuple[str, str]]:
    out = {}
    for line in (ROOT / "progress/symbols.txt").read_text().splitlines():
        if line.startswith("0x"):
            p = line.split("\t") if "\t" in line else line.split()
            if len(p) >= 4:
                out[int(p[0], 16)] = (p[1], p[3])
    return out


def vtable_slots() -> dict[int, list[str]]:
    out: dict[int, list[str]] = {}
    vt = json.loads((ROOT / "docs/t3/vtables.json").read_text())
    for tab, slots in vt.items():
        for i, s in enumerate(slots):
            out.setdefault(int(s, 16), []).append(f"{tab}[{i}]")
    return out


def name_file_hits() -> dict[int, list[str]]:
    out: dict[int, list[str]] = {}
    for tsv in sorted((ROOT / "docs/names").glob("*.tsv")) + sorted(
        (ROOT / "docs/naming").glob("*.tsv")
    ):
        try:
            rows = csv.DictReader(tsv.open(newline="", encoding="utf-8"), delimiter="\t")
        except OSError:
            continue
        for r in rows:
            raw = r.get("addr") or r.get("address") or ""
            m = HEXADDR.match(raw.strip())
            if m:
                nm = r.get("name") or r.get("label") or ""
                out.setdefault(int(m.group(0), 16), []).append(f"{tsv.name}:{nm}")
    return out


def src_impl(addr: int) -> str:
    for p in (ROOT / "src/gp4").glob(f"*/{addr:04x}*/{addr:08x}.cpp"):
        for line in p.read_text(encoding="utf-8", errors="replace").splitlines():
            if line.startswith("GP4_IMPL"):
                return f"{p.relative_to(ROOT)} :: {line.strip()}"
        return str(p.relative_to(ROOT))
    return ""


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("addrs", nargs="*")
    ap.add_argument("--file")
    args = ap.parse_args()
    addrs = list(args.addrs)
    if args.file:
        addrs += HEXADDR.findall(Path(args.file).read_text())
    if not addrs:
        ap.error("no addresses")

    states = ledger_states()
    exp = export_names()
    vts = vtable_slots()
    hits = name_file_hits()
    con = sqlite3.connect(f"file:{FROZEN}?immutable=1", uri=True)
    con.row_factory = sqlite3.Row

    for raw in addrs:
        x = int(raw, 16)
        print(f"== 0x{x:08x}  state={states.get(x, '?')}")
        fn = con.execute("SELECT name, conf, kind FROM names WHERE addr=?", (x,)).fetchone()
        if x in exp:
            print(f"   export name: {exp[x][0]} ({exp[x][1]})")
        if fn:
            print(f"   frozen name: {fn['name']} ({fn['conf']}, {fn['kind']})")
        f = con.execute("SELECT kind, region, size FROM functions WHERE addr=?", (x,)).fetchone()
        if f:
            print(f"   kind={f['kind']} region={f['region']} size={f['size']}")
        for r in con.execute(
            "SELECT g.gaddr, s.text FROM func_globals g JOIN strings s ON s.gaddr=g.gaddr"
            " WHERE g.addr=? ORDER BY g.gaddr", (x,)):
            print(f"   string 0x{r['gaddr']:08x} {r['text'][:90]!r}")
        others = [f"0x{r[0]:08x}" for r in con.execute(
            "SELECT g.gaddr FROM func_globals g LEFT JOIN strings s ON s.gaddr=g.gaddr"
            " WHERE g.addr=? AND s.gaddr IS NULL ORDER BY g.gaddr", (x,))]
        if others:
            print(f"   globals: {', '.join(others[:16])}{' …' if len(others) > 16 else ''}")
        for r in con.execute("SELECT import FROM func_imports WHERE addr=?", (x,)):
            print(f"   import {r['import']}")
        for label, q in (("callers", "SELECT src AS a FROM edges WHERE dst=?"),
                         ("callees", "SELECT dst AS a FROM edges WHERE src=?")):
            rows = []
            for r in con.execute(q, (x,)):
                nm = con.execute("SELECT name FROM names WHERE addr=?", (r["a"],)).fetchone()
                tag = exp.get(r["a"], (nm["name"] if nm else "",))[0]
                rows.append(f"0x{r['a']:08x}{':' + tag if tag else ''}")
            if rows:
                print(f"   {label} ({len(rows)}): {', '.join(rows[:24])}{' …' if len(rows) > 24 else ''}")
        if x in vts:
            print(f"   vtable slots: {', '.join(vts[x])}")
        if x in hits:
            print(f"   name files: {', '.join(hits[x])}")
        impl = src_impl(x)
        if impl:
            print(f"   src: {impl}")
        print()
    return 0


if __name__ == "__main__":
    sys.exit(main())
