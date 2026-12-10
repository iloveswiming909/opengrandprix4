#!/usr/bin/env python3
"""How stale is the laptop's frozen ledger? And the one place laptop tools get function states.

Owner rule of 2026-12-09 (3): every function state the laptop prints comes from
progress/ledger.txt (the desktop's export), labelled "state per progress/ledger.txt @ <commit>".
Anything still read from the frozen ledger (extents, edges, globals, names) is labelled
"frozen ledger, 2026-12-08". progress/ledger.txt lists only accepted, accepted-runtime, deferred
and excluded rows, so a frozen start that is absent from it is reported as `todo`.

Library use (from another tools/laptop_*.py):

    from laptop_freshness import states_now, LABEL_NOW, LABEL_FROZEN
    st = states_now()            # addr -> state, todo for frozen starts the export omits
    gone = gone_now()            # starts the desktop absorbed (docs/boundaries/applied.tsv)

Until `progress/functions.tsv` exists (session 11, owner prompt 2026-12-10), the desktop's record of
applied boundary changes, docs/boundaries/applied.tsv, is read too: a start the desktop re-included,
re-kinded or added counts as a live function with the state it records (so new `todo` starts are
visible), and a start it absorbed (now `excluded/data`) counts as gone.

Run on its own, it compares the frozen ledger (`?immutable=1`, never state/gp4re.sqlite) with
progress/ledger.txt and writes docs/laptop/freshness.md (with --write; otherwise prints counts):

    python tools/laptop_freshness.py [--write]
"""
from __future__ import annotations

import argparse
import collections
import pathlib
import sqlite3
import subprocess

ROOT = pathlib.Path(__file__).resolve().parents[1]
FROZEN = ROOT / "state" / "backups" / "gp4re.20261208-laptop-frozen.sqlite"  # never state/gp4re.sqlite
LEDGER_TXT = ROOT / "progress" / "ledger.txt"
FUNCTIONS_TSV = ROOT / "progress" / "functions.tsv"   # requested 2026-12-09; not exported yet
APPLIED = ROOT / "docs" / "boundaries" / "applied.tsv"
OUT = ROOT / "docs" / "laptop" / "freshness.md"
LABEL_FROZEN = "frozen ledger, 2026-12-08"


def ledger_commit() -> str:
    """Short hash of the last commit that changed progress/ledger.txt."""
    out = subprocess.run(["git", "log", "-1", "--format=%h", "--", str(LEDGER_TXT)], cwd=ROOT,
                         capture_output=True, text=True).stdout.strip()
    return out or "uncommitted"


LABEL_NOW = f"state per progress/ledger.txt @ {ledger_commit()}"


def frozen_states() -> dict[int, str]:
    con = sqlite3.connect(f"file:{FROZEN}?immutable=1", uri=True)
    try:
        return dict(con.execute("SELECT addr, state FROM ledger"))
    finally:
        con.close()


def exported_states() -> dict[int, str]:
    out = {}
    for ln in LEDGER_TXT.read_text().splitlines():
        p = ln.split()
        if p and p[0].startswith("0x"):
            out[int(p[0], 16)] = p[1]
    return out


def exported_src() -> dict[int, str]:
    """addr -> accepted source path, per progress/ledger.txt (third column)."""
    out = {}
    for ln in LEDGER_TXT.read_text().splitlines():
        p = ln.split()
        if len(p) > 2 and p[0].startswith("0x"):
            out[int(p[0], 16)] = p[2]
    return out


def applied_now() -> dict[int, tuple[str, str, str]]:
    """addr -> (state, kind, change) of the last row for it in docs/boundaries/applied.tsv.
    Not used once progress/functions.tsv exists (it then has every start with its state)."""
    out = {}
    if FUNCTIONS_TSV.exists() or not APPLIED.exists():
        return out
    for ln in APPLIED.read_text().splitlines()[1:]:
        p = ln.split("\t")
        if len(p) >= 4 and p[1].startswith("0x") and "/" in p[3]:
            st, kind = p[3].split("/", 1)
            out[int(p[1], 16)] = (st, kind, p[2])
    return out


def gone_now(applied: dict | None = None) -> set[int]:
    """Starts the desktop absorbed: the last applied change leaves them excluded with kind data."""
    applied = applied_now() if applied is None else applied
    return {a for a, (st, kind, _) in applied.items() if st == "excluded" and kind == "data"}


def live_applied(applied: dict | None = None) -> dict[int, str]:
    """Starts the desktop re-included, re-kinded or added that are still functions: addr -> state."""
    applied = applied_now() if applied is None else applied
    return {a: st for a, (st, kind, _) in applied.items() if not (st == "excluded" and kind == "data")}


def states_now(frozen: dict[int, str] | None = None) -> dict[int, str]:
    """addr -> current state: progress/ledger.txt, plus `todo` for frozen starts it omits, plus the
    live starts of docs/boundaries/applied.tsv that it omits (new or re-included `todo` starts)."""
    frozen = frozen_states() if frozen is None else frozen
    now = exported_states()
    extra = {a: st for a, st in live_applied().items() if a not in now}
    return {**{a: "todo" for a in frozen if a not in now}, **extra, **now}


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--write", action="store_true", help=f"write {OUT.relative_to(ROOT)}")
    a = ap.parse_args()
    fz, ex = frozen_states(), exported_states()
    now = states_now(fz)
    ap_rows = applied_now()
    live, gone = live_applied(ap_rows), gone_now(ap_rows)
    only_now = sorted(set(now) - set(fz))
    # what applied.tsv settles that progress/ledger.txt alone cannot show
    new_live = sorted(a for a in live if a not in ex and a not in fz)            # new todo starts
    reinc = sorted(a for a in live if a not in ex and a in fz and fz[a] != live[a])  # frozen starts made live again
    gone_listed = sorted(a for a in gone if a in ex)       # absorbed: listed as plain `excluded`
    gone_frozen_live = sorted(a for a in gone if fz.get(a) not in (None, "excluded"))
    changed = collections.Counter((fz[x], now[x]) for x in fz if fz[x] != now[x])
    samples = collections.defaultdict(list)
    for x in sorted(fz):
        if fz[x] != now[x] and len(samples[(fz[x], now[x])]) < 5:
            samples[(fz[x], now[x])].append(f"0x{x:08x}")
    n_changed = sum(changed.values())
    print(f"frozen starts {len(fz):,}; exported rows {len(ex):,}; new desktop starts {len(only_now)}; "
          f"state changed {n_changed}; applied.tsv: {len(ap_rows)} addresses, live {len(live)}, gone {len(gone)}; "
          f"settled: new todo {len(new_live)}, re-included {len(reinc)}, absorbed {len(gone_listed)}")
    if not a.write:
        return 0
    L = ["# Freshness of the laptop's frozen ledger", "",
         f"Generated by `python tools/laptop_freshness.py --write`, {LABEL_NOW}, against the "
         f"{LABEL_FROZEN} (`state/backups/gp4re.20261208-laptop-frozen.sqlite`, sha256 `fde2dcaf...00ff40`).",
         "`progress/ledger.txt` omits `todo` rows, so a frozen start that is missing from it counts as `todo`.",
         "Until `gp4re export` writes `progress/functions.tsv` (REQUESTS 2026-12-09), the desktop's",
         "`docs/boundaries/applied.tsv` fills the gap (session 11): a start it re-included, re-kinded or added",
         "is a live function with the state it records, and a start it absorbed (`excluded/data`) is gone.", "",
         "| applied.tsv (last row per address) | count |", "|---|---|",
         f"| addresses with an applied change | {len(ap_rows):,} |",
         f"| live functions (re-included, re-kinded, added) | {len(live):,} |",
         f"| gone (absorbed, `excluded/data`) | {len(gone):,} |", "",
         "| what applied.tsv settles that `progress/ledger.txt` cannot show | count |", "|---|---|",
         f"| new desktop starts that are `todo` (absent from the export, not frozen starts) | {len(new_live)} |",
         f"| frozen starts re-included as `todo` (the export omits todo rows) | {len(reinc)} |",
         f"| absorbed starts (the export lists them as plain `excluded`) | {len(gone_listed)} |",
         f"| of those, live in the frozen copy | {len(gone_frozen_live)} |",
         f"| **addresses settled** | **{len(new_live) + len(reinc) + len(gone_listed)}** |", "",
         "| | count |", "|---|---|",
         f"| frozen ledger starts | {len(fz):,} |",
         f"| rows in `progress/ledger.txt` | {len(ex):,} |",
         f"| new desktop starts (export or applied.tsv), not frozen starts | {len(only_now)} |",
         f"| frozen starts whose state changed | {n_changed} |",
         f"| **addresses where the two disagree** | **{len(only_now) + n_changed}** |", "",
         "| frozen state | state now | count | samples |", "|---|---|---|---|"]
    for (f, n), c in sorted(changed.items(), key=lambda kv: -kv[1]):
        L.append(f"| {f} | {n} | {c} | {', '.join(samples[(f, n)])} |")
    newst = collections.Counter(now[x] for x in only_now)
    L += ["", "New desktop starts by state: " + (", ".join(f"{s} {c}" for s, c in newst.most_common()) or "none")
          + (f" (e.g. {', '.join(f'0x{x:08x}' for x in only_now[:5])})." if only_now else "."), "",
          "Laptop outputs label function states with the first label above; extents, edges, globals and "
          "names that still come from the frozen copy say \"frozen ledger, 2026-12-08\".", ""]
    OUT.write_text("\n".join(L))
    print(f"wrote {OUT.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
