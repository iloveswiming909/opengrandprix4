#!/usr/bin/env python3
"""Name proposals from GP4's own `Class::Method` debug strings (read-only: the frozen ledger).

A string such as "CGP4Font::Load - failed ..." names the method that prints it. For every string in
the ledger's strings table that starts with `Class::Method`, this tool lists the functions that
refer to it (func_globals) and proposes `Class::Method` for the referring function when exactly
one function refers to it and that function refers to no other method's strings. Several
referrers (or a method name shared by several strings with different referrers) get no proposal; they are listed with confidence `ambiguous` for a human.

Confidence: high when the single referrer is also the only function referring to any string of
that Class::Method; medium when the string reads like a call-site message about another method
("... failed calling X::Y"); ambiguous otherwise. Existing ledger names are reported, never
overridden.

    python tools/laptop_names_strings.py   # writes docs/names/proposed-strings.tsv
"""
from __future__ import annotations

import collections
import csv
import pathlib
import re
import sqlite3
import sys

from laptop_names_common import write_names  # noqa: E402
from laptop_freshness import states_now  # noqa: E402  (tools/ is sys.path[0])

ROOT = pathlib.Path(__file__).resolve().parents[1]
LEDGER = ROOT / "state/backups/gp4re.20261208-laptop-frozen.sqlite"
OUT = ROOT / "docs/names/proposed-strings.tsv"
CM = re.compile(r"^\s*([A-Za-z_]\w*)::(~?[A-Za-z_]\w*)")


def build_rows(db):
    """The proposal rows (address, name, kind, evidence, confidence), before rule (c)'s alias notes."""
    names = dict(db.execute("select addr, name from names"))
    state = states_now(dict(db.execute("select addr, state from ledger")))  # per progress/ledger.txt
    by_method = collections.defaultdict(list)  # "C::m" -> [(gaddr, text, [funcs])]
    for g, text in db.execute("select gaddr, text from strings"):
        m = CM.match(text or "")
        if not m:
            continue
        fs = [a for (a,) in db.execute("select addr from func_globals where gaddr = ?", (g,))]
        by_method[f"{m.group(1)}::{m.group(2)}"].append((g, text, fs))
    rows = []
    for meth, items in sorted(by_method.items()):
        funcs = sorted({f for _, _, fs in items for f in fs})
        quotes = "; ".join(f'0x{g:08x} "{t.strip()[:70]}"' for g, t, _ in items[:2])
        if len(funcs) == 1:
            f = funcs[0]
            callsite = any(re.search(r"\b(call(ing)?|after|from)\b", t, re.I) for _, t, _ in items)
            conf = "medium" if callsite else "high"
            ev = f"only function referring to {quotes}"
            if len(items) > 2:
                ev += f" (+{len(items) - 2} more strings of {meth})"
            ev += f"; ledger {state.get(f) or 'not queued'}"  # the label is in docs/names/README.md
            if f in names:
                ev += f"; ledger already names it {names[f]}"
                conf = "existing"
            rows.append((f"0x{f:08x}", meth, "function", ev, conf))
        else:
            for f in funcs or [None]:
                rows.append((f"0x{f:08x}" if f else "-", meth, "function",
                             f"{len(funcs)} functions refer to {quotes}; no single owner", "ambiguous"))
    # a function that refers to the strings of two different methods prints messages about its
    # callees (or is shared code): no single name
    per_func = collections.defaultdict(set)
    for r in rows:
        if r[0] != "-":
            per_func[r[0]].add(r[1])
    rows = [r if len(per_func.get(r[0], ())) < 2 or r[4] == "existing" else
            (r[0], r[1], r[2], r[3] + f"; it also refers to the strings of {', '.join(sorted(per_func[r[0]] - {r[1]}))}",
             "ambiguous") for r in rows]
    return rows


def main():
    db = sqlite3.connect(f"file:{LEDGER}?mode=ro", uri=True)
    rows = build_rows(db)
    # rule (c), owner answer 2026-12-10 (8): the binary's own string beats a community name; a GP4PP
    # name for the same function is kept as an alias (proposed-gp4pp.tsv marks that row `alias`)
    from laptop_names_gp4pp import gp4pp_decls
    decls = gp4pp_decls()
    out = []
    for r in rows:
        if r[0] != "-" and r[4] in ("high", "medium") and int(r[0], 16) in decls:
            gname, grefs = decls[int(r[0], 16)]
            if gname != r[1]:
                r = (r[0], r[1], r[2], r[3] + f"; GP4PP's `{gname}` ({grefs[0]}) is kept as an alias (rule (c))", r[4])
        out.append(r)
    rows = out
    write_names(OUT, rows)  # with the ident column (A3)
    c = collections.Counter(r[4] for r in rows)
    print(f"{OUT.relative_to(ROOT)}: {len(rows)} rows from {len({r[1] for r in rows})} Class::Method names; {dict(c)}")


if __name__ == "__main__":
    sys.exit(main())
