#!/usr/bin/env python3
"""Run the car/sector tracer on the register bases of the audit's no-header clusters (read-only).

Owner answer 2026-12-10 (12.2): before a cluster gets README notes, the tracer is run on its bases; a base that
traces to a car origin makes that file a CarDynamicData user (its adoption list), and layout-only matches still do
not count. `tools/laptop_trace_bases.py` skips these bases: they are members of per-file structs whose names do
not say car (`kind=member`), so it never asks. This tool asks `Tracer.entry` the same question, as a car and as a
sector, for every register base (`r->esi`, `(T*)r->edi`, `param1:ecx`, ...) of the cluster files given, and prints
one row per (file, struct, register, kind). It writes nothing unless --write: then docs/types/cluster-traces.tsv.

    python tools/laptop_trace_clusters.py 0x004105c7 0x0041073d ...  [--write]
"""
from __future__ import annotations

import argparse
import csv
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import laptop_field_usage as fu  # noqa: E402
import laptop_trace_bases as tb  # noqa: E402

OUT = ROOT / "docs/types/cluster-traces.tsv"
REG = re.compile(r"\br->(e[abcd]x|e[sd]i|ebp)\b|\bs\.(e[abcd]x|e[sd]i|ebp)\b|param1:(ecx)")


def bases(addrs):
    out = {}
    with open(fu.OUT, newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            if r["addr"] not in addrs or r["rw"] == "decl" or not r["struct"]:
                continue
            m = REG.search(r["base_origin"])
            if m:
                reg = next(g for g in m.groups() if g)
                out.setdefault((r["addr"], r["struct"], reg), set()).add(r["base"])
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("addrs", nargs="+")
    ap.add_argument("--write", action="store_true")
    a = ap.parse_args()
    addrs = {f"0x{int(x, 16):08x}" for x in a.addrs}
    t = tb.Tracer()
    rows = []
    for (addr, struct, reg), names in sorted(bases(addrs).items()):
        f = int(addr, 16)
        for kind in ("car", "sector"):
            t.why = ""
            ev = t.entry(f, reg, kind) or (t.why or ("no callers" if not t.callers.get(f) else "no direct call site"))
            t.memo = {k: v for k, v in t.memo.items() if v}
            st = "untraced" if ev.startswith(("stopped", "no ", "untraced ")) else "traced"
            rows.append((addr, struct, "/".join(sorted(names)), reg, kind, st, ev))
    for r in rows:
        print("\t".join(r))
    if a.write:
        with open(OUT, "w", newline="") as fh:
            w = csv.writer(fh, delimiter="\t", lineterminator="\n")
            w.writerow(["func", "struct", "base", "reg", "kind", "status", "evidence"])
            w.writerows(rows)
    return 0


if __name__ == "__main__":
    sys.exit(main())
