#!/usr/bin/env python3
"""How stale is the laptop's frozen ledger? And the one place laptop tools get function states and extents.

Owner rule of 2026-12-09 (3): every function state the laptop prints comes from
progress/ledger.txt (the desktop's export), labelled "state per progress/ledger.txt @ <commit>".
Since session 13 (owner prompt 2026-12-10, phase 2) every start and extent comes from
progress/functions.tsv (addr, end, size, kind, region; every start the analysis knows, todo
included), labelled "extents per progress/functions.tsv @ <commit>". progress/ledger.txt lists only
accepted, accepted-runtime, deferred and excluded rows, so a functions.tsv start absent from it is
`todo`. Only what the export does not carry (edges, globals, jump tables, names, analysis) still
comes from the frozen copy, labelled "frozen ledger, 2026-12-08".

docs/boundaries/applied.tsv is no longer used to infer which starts exist; it only gives the
reason a start changed (`applied_reason()`).

Library use (from another tools/laptop_*.py):

    from laptop_freshness import states_now, functions_now, extents_now, LABEL_NOW, LABEL_EXTENTS, LABEL_FROZEN
    st = states_now()            # addr -> state for every start of progress/functions.tsv
    fn = functions_now()         # addr -> (end, size, kind, region)
    ext = extents_now()          # sorted [(addr, end)]
    gone = gone_now()            # starts the desktop absorbed (kind data)

Run on its own, it compares the frozen ledger (`?immutable=1`, never state/gp4re.sqlite) with
progress/functions.tsv and progress/ledger.txt and writes docs/laptop/freshness.md (with --write;
otherwise prints counts):

    python tools/laptop_freshness.py [--write]
"""
from __future__ import annotations

import argparse
import collections
import functools
import pathlib
import sqlite3
import subprocess

ROOT = pathlib.Path(__file__).resolve().parents[1]
FROZEN = ROOT / "state" / "backups" / "gp4re.20261208-laptop-frozen.sqlite"  # never state/gp4re.sqlite
LEDGER_TXT = ROOT / "progress" / "ledger.txt"
FUNCTIONS_TSV = ROOT / "progress" / "functions.tsv"   # exported since the desktop's phase 2 (2026-12-10)
APPLIED = ROOT / "docs" / "boundaries" / "applied.tsv"
OUT = ROOT / "docs" / "laptop" / "freshness.md"
LABEL_FROZEN = "frozen ledger, 2026-12-08"


def last_commit(path: pathlib.Path) -> str:
    """Short hash of the last commit that changed path."""
    out = subprocess.run(["git", "log", "-1", "--format=%h", "--", str(path)], cwd=ROOT,
                         capture_output=True, text=True).stdout.strip()
    return out or "uncommitted"


def ledger_commit() -> str:
    return last_commit(LEDGER_TXT)


LABEL_NOW = f"state per progress/ledger.txt @ {ledger_commit()}"
LABEL_EXTENTS = f"extents per progress/functions.tsv @ {last_commit(FUNCTIONS_TSV)}"


def frozen_states() -> dict[int, str]:
    con = sqlite3.connect(f"file:{FROZEN}?immutable=1", uri=True)
    try:
        return dict(con.execute("SELECT addr, state FROM ledger"))
    finally:
        con.close()


def frozen_functions() -> dict[int, tuple[int, int, str]]:
    """addr -> (end, size, kind) in the frozen copy (for the freshness report only)."""
    con = sqlite3.connect(f"file:{FROZEN}?immutable=1", uri=True)
    try:
        return {a: (e, s, k) for a, e, s, k in con.execute("SELECT addr, end_addr, size, kind FROM functions")}
    finally:
        con.close()


@functools.lru_cache(maxsize=1)
def functions_now() -> dict[int, tuple[int, int, str, str]]:
    """addr -> (end, size, kind, region), per progress/functions.tsv."""
    out = {}
    for ln in FUNCTIONS_TSV.read_text().splitlines()[1:]:
        p = ln.split("\t")
        if len(p) >= 5 and p[0].startswith("0x"):
            out[int(p[0], 16)] = (int(p[1], 16), int(p[2]), p[3], p[4])
    return out


def extents_now() -> list[tuple[int, int]]:
    """Sorted (addr, end) of every start, per progress/functions.tsv."""
    return sorted((a, v[0]) for a, v in functions_now().items())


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


def applied_reason() -> dict[int, str]:
    """addr -> the change of the last row for it in docs/boundaries/applied.tsv: why a start changed.
    Only a reason column; which starts exist comes from progress/functions.tsv."""
    out = {}
    if not APPLIED.exists():
        return out
    for ln in APPLIED.read_text().splitlines()[1:]:
        p = ln.split("\t")
        if len(p) >= 3 and p[1].startswith("0x"):
            why = p[2] + (f": {p[4]}" if len(p) > 4 and p[4] else "")
            out[int(p[1], 16)] = why if len(why) <= 90 else why[:87] + "..."
    return out


def gone_now() -> set[int]:
    """Starts the desktop absorbed: kind `data` in progress/functions.tsv (excluded)."""
    return {a for a, v in functions_now().items() if v[2] == "data"}


def live_now() -> dict[int, str]:
    """Starts that are functions now (any state but excluded): addr -> state."""
    st = states_now()
    return {a: s for a, s in st.items() if s != "excluded"}


def states_now(frozen: dict[int, str] | None = None) -> dict[int, str]:
    """addr -> current state for every start of progress/functions.tsv: progress/ledger.txt, else
    `todo`. `frozen` is accepted for old callers and ignored: a frozen start missing from
    functions.tsv is no start now."""
    ex = exported_states()
    return {a: ex.get(a, "todo") for a in functions_now()}


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--write", action="store_true", help=f"write {OUT.relative_to(ROOT)}")
    a = ap.parse_args()
    fz, ffz = frozen_states(), frozen_functions()
    fn, now, why = functions_now(), states_now(), applied_reason()
    only_now = sorted(set(fn) - set(ffz))
    only_fz = sorted(set(ffz) - set(fn))
    both = sorted(set(fn) & set(ffz))
    ext_changed = [x for x in both if fn[x][0] != ffz[x][0]]
    kind_changed = collections.Counter((ffz[x][2], fn[x][2]) for x in both if fn[x][2] != ffz[x][2])
    fz_now = {x: fz.get(x, "todo") for x in ffz}
    changed = collections.Counter((fz_now[x], now[x]) for x in both if fz_now[x] != now[x])
    samples = collections.defaultdict(list)
    for x in both:
        k = (fz_now[x], now[x])
        if k[0] != k[1] and len(samples[k]) < 5:
            samples[k].append(f"0x{x:08x}")
    n_changed = sum(changed.values())
    grew = sum(1 for x in ext_changed if fn[x][0] > ffz[x][0])
    print(f"functions.tsv starts {len(fn):,}; frozen starts {len(ffz):,}; only in functions.tsv {len(only_now)}; "
          f"only frozen {len(only_fz)}; extents changed {len(ext_changed)} (grew {grew}, shrank "
          f"{len(ext_changed) - grew}); kind changed {sum(kind_changed.values())}; state changed {n_changed}")
    if not a.write:
        return 0

    def why_of(x):
        return why.get(x, "-")

    L = ["# Freshness of the laptop's frozen ledger", "",
         f"Generated by `python tools/laptop_freshness.py --write`. Starts and extents: {LABEL_EXTENTS}; "
         f"function states: {LABEL_NOW} (a `functions.tsv` start absent from it is `todo`). Compared "
         f"with the {LABEL_FROZEN} (`state/backups/gp4re.20261208-laptop-frozen.sqlite`, sha256 "
         "`fde2dcaf...00ff40`). The reason column is the last change `docs/boundaries/applied.tsv` records "
         "for the address (`-` when it records none); it is only a reason, never used to decide which "
         "starts exist.", "",
         "| | count |", "|---|---|",
         f"| starts in `progress/functions.tsv` | {len(fn):,} |",
         f"| starts in the frozen copy | {len(ffz):,} |",
         f"| in `functions.tsv`, not in the frozen copy | {len(only_now)} |",
         f"| in the frozen copy, not in `functions.tsv` | {len(only_fz)} |",
         f"| extents that changed (grew / shrank) | {len(ext_changed)} ({grew} / {len(ext_changed) - grew}) |",
         f"| kinds that changed | {sum(kind_changed.values())} |",
         f"| states that changed (frozen start, frozen state vs now) | {n_changed} |", ""]
    newst = collections.Counter((fn[x][2], now[x]) for x in only_now)
    L += ["## Starts in `functions.tsv` that the frozen copy lacks", "",
          "By kind and state: " + (", ".join(f"{k}/{s} {c}" for (k, s), c in newst.most_common()) or "none") + ".", "",
          "| addr | end | kind | state | applied.tsv reason |", "|---|---|---|---|---|"]
    L += [f"| 0x{x:08x} | 0x{fn[x][0]:08x} | {fn[x][2]} | {now[x]} | {why_of(x)} |" for x in only_now]
    L += ["", "## Starts in the frozen copy that `functions.tsv` lacks", "",
          ("None." if not only_fz else "| addr | frozen kind | frozen state | applied.tsv reason |\n|---|---|---|---|\n" +
           "\n".join(f"| 0x{x:08x} | {ffz[x][2]} | {fz_now[x]} | {why_of(x)} |" for x in only_fz)), "",
          "## Extents that changed", "",
          "| addr | frozen end | end now | delta | kind now | state now | applied.tsv reason |", "|---|---|---|---|---|---|---|"]
    L += [f"| 0x{x:08x} | 0x{ffz[x][0]:08x} | 0x{fn[x][0]:08x} | {fn[x][0] - ffz[x][0]:+d} | {fn[x][2]} | {now[x]} | {why_of(x)} |"
          for x in ext_changed]
    L += ["", "## Kinds that changed", "", "| frozen kind | kind now | count |", "|---|---|---|"]
    L += [f"| {f} | {n} | {c} |" for (f, n), c in kind_changed.most_common()]
    L += ["", "## States that changed (frozen starts)", "",
          "| frozen state | state now | count | samples |", "|---|---|---|---|"]
    for (f, n), c in sorted(changed.items(), key=lambda kv: -kv[1]):
        L.append(f"| {f} | {n} | {c} | {', '.join(samples[(f, n)])} |")
    L += ["", "Laptop outputs label states and extents with the labels above; edges, globals, jump tables and "
          f"names that still come from the frozen copy say \"{LABEL_FROZEN}\".", ""]
    OUT.write_text("\n".join(L))
    print(f"wrote {OUT.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
