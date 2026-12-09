#!/usr/bin/env python3
"""Export the laptop's R5 ledger rows that differ from the split baseline (read-only).

The laptop ledger began on 2026-12-07 as a copy of the desktop's ledger; that copy is kept as
state/backups/gp4re.20261207-191516.split-baseline.sqlite (taken before session 1's first write).
This script compares the frozen laptop ledger (state/backups/gp4re.20261208-laptop-frozen.sqlite,
the ledger as it stood when L0 froze it) with it for every function in R5
(0x005a4000 <= addr < 0x005da800) and writes docs/laptop/r5-ledger.jsonl, one JSON object per
differing function, sorted by address, keys in a fixed order:

  addr, state, track, src, why, needs, attempts, best, name, name_kind, name_conf,
  name_evidence, baseline_state, new_start [, end_addr, size]

end_addr and size are given for new starts (addresses not in the baseline `functions` table)
and also for existing functions whose extent changed. When a function's outgoing edges or
imports changed (add_starts rewrites a caller's tail jump: tail edge added, stale call/tail or
import edge dropped), the row also carries edges_added / edges_removed ([dst, kind] pairs) and
imports_added / imports_removed; these keys come last and appear only when non-empty.

Both databases are opened with sqlite3 `?mode=ro` URIs, never through gp4re.db.connect() (which
runs schema DDL and sets WAL). state/gp4re.sqlite is never opened (owner ruling 2026-12-09); --live
only names the file to compare and defaults to the frozen backup. Nothing is written except the JSONL (and only with --write).

Checks (non-zero exit if any fails): every non-empty `src` exists in git (HEAD), the names in
docs/laptop/names-r5.txt all appear in the export with the same name, and optional expected totals
(--expect state=N ...) match the live R5 counts.

  python tools/laptop_export_r5.py --write \
      --expect accepted+accepted-runtime=808 deferred=35 todo=507 new-excluded=3
"""
from __future__ import annotations

import argparse
import collections
import json
import pathlib
import re
import sqlite3
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
LIVE = ROOT / "state" / "backups" / "gp4re.20261208-laptop-frozen.sqlite"  # never state/gp4re.sqlite
BASELINE = ROOT / "state" / "backups" / "gp4re.20261207-191516.split-baseline.sqlite"
OUT = ROOT / "docs" / "laptop" / "r5-ledger.jsonl"
NAMES_TXT = ROOT / "docs" / "laptop" / "names-r5.txt"
LO, HI = 0x005A4000, 0x005DA800

LEDGER_COLS = ("state", "track", "src", "why", "needs", "attempts", "best")
NAME_COLS = ("name", "kind", "conf", "evidence")


def ro(path: pathlib.Path) -> sqlite3.Connection:
    con = sqlite3.connect(f"file:{path}?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    return con


def rows(con, sql, key="addr"):
    return {r[key]: dict(r) for r in con.execute(sql, (LO, HI))}


def load(con):
    ledger = rows(con, "SELECT addr, state, track, src, why, needs, attempts, best "
                       "FROM ledger WHERE addr >= ? AND addr < ?")
    names = rows(con, "SELECT addr, name, kind, conf, evidence FROM names "
                      "WHERE addr >= ? AND addr < ?")
    funcs = rows(con, "SELECT addr, end_addr, size FROM functions WHERE addr >= ? AND addr < ?")
    edges = collections.defaultdict(set)
    for src, dst, kind in con.execute("SELECT src, dst, kind FROM edges WHERE src >= ? AND src < ?",
                                      (LO, HI)):
        edges[src].add((f"0x{dst:08x}", kind))
    imports = collections.defaultdict(set)
    for addr, imp in con.execute("SELECT addr, import FROM func_imports WHERE addr >= ? AND addr < ?",
                                 (LO, HI)):
        imports[addr].add(imp)
    return ledger, names, funcs, edges, imports


def git_files() -> set[str]:
    out = subprocess.run(["git", "ls-tree", "-r", "--name-only", "HEAD"], cwd=ROOT,
                         check=True, capture_output=True, text=True).stdout
    return set(out.splitlines())


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--live", type=pathlib.Path, default=LIVE)
    ap.add_argument("--baseline", type=pathlib.Path, default=BASELINE)
    ap.add_argument("--out", type=pathlib.Path, default=OUT)
    ap.add_argument("--write", action="store_true", help="write the JSONL (default: dry run)")
    ap.add_argument("--expect", nargs="*", default=[],
                    help="state=N checks on live R5 totals; states may be joined with '+'; "
                         "'new-excluded' counts existing functions excluded since the baseline")
    a = ap.parse_args()
    if a.live.resolve() == (ROOT / "state" / "gp4re.sqlite").resolve():
        sys.exit("refused: the laptop never opens state/gp4re.sqlite (LAPTOP-TASKS.md fence)")

    live_l, live_n, live_f, live_e, live_i = load(ro(a.live))
    base_l, base_n, base_f, base_e, base_i = load(ro(a.baseline))

    out, problems = [], []
    for addr in sorted(set(live_l) | set(live_n)):
        lrow = live_l.get(addr, {})
        brow = base_l.get(addr, {})
        nrow, bn = live_n.get(addr, {}), base_n.get(addr, {})
        new_start = addr not in base_f
        extent_changed = (not new_start and addr in live_f
                          and (live_f[addr]["end_addr"], live_f[addr]["size"])
                          != (base_f[addr]["end_addr"], base_f[addr]["size"]))
        e_add = sorted(live_e.get(addr, set()) - base_e.get(addr, set()))
        e_rem = sorted(base_e.get(addr, set()) - live_e.get(addr, set()))
        i_add = sorted(live_i.get(addr, set()) - base_i.get(addr, set()))
        i_rem = sorted(base_i.get(addr, set()) - live_i.get(addr, set()))
        changed = (new_start or extent_changed or e_add or e_rem or i_add or i_rem
                   or any(lrow.get(c) != brow.get(c) for c in LEDGER_COLS)
                   or any(nrow.get(c) != bn.get(c) for c in NAME_COLS))
        if not changed:
            continue
        rec = {"addr": f"0x{addr:08x}"}
        for c in LEDGER_COLS:
            rec[c] = lrow.get(c)
        rec["name"] = nrow.get("name")
        rec["name_kind"] = nrow.get("kind")
        rec["name_conf"] = nrow.get("conf")
        rec["name_evidence"] = nrow.get("evidence")
        rec["baseline_state"] = brow.get("state")
        rec["new_start"] = new_start
        if new_start or extent_changed:
            f = live_f.get(addr, {})
            rec["end_addr"] = f"0x{f['end_addr']:08x}" if f.get("end_addr") is not None else None
            rec["size"] = f.get("size")
        for k, v in (("edges_added", e_add), ("edges_removed", e_rem),
                     ("imports_added", i_add), ("imports_removed", i_rem)):
            if v:
                rec[k] = [list(x) for x in v] if k.startswith("edges") else v
        out.append(rec)

    # src paths must exist in git
    tracked = git_files()
    for r in out:
        if r["src"] and r["src"] not in tracked:
            problems.append(f"src not in git: {r['addr']} {r['src']}")
    # all accepted R5 rows (not only the changed ones) should have their source in git
    for addr, r in live_l.items():
        if r["state"].startswith("accepted") and r["src"] and r["src"] not in tracked:
            problems.append(f"accepted src not in git: 0x{addr:08x} {r['src']}")

    # names cross-check
    by_addr = {r["addr"]: r for r in out}
    for line in NAMES_TXT.read_text().splitlines():
        m = re.match(r"\s*(0x[0-9a-fA-F]+),\s*([A-Za-z_]\w*)", line)
        if not m:
            continue
        key = f"0x{int(m.group(1), 16):08x}"
        r = by_addr.get(key)
        if r is None or r["name"] != m.group(2):
            problems.append(f"names-r5.txt {key} {m.group(2)}: export has "
                            f"{None if r is None else r['name']}")
    extra = [r["addr"] for r in out if r["name"] and r["addr"] not in
             {f"0x{int(m, 16):08x}" for m in re.findall(r"^(0x[0-9a-fA-F]+),", NAMES_TXT.read_text(), re.M)}]
    if extra:
        problems.append(f"names in export but not in names-r5.txt: {extra}")

    # summaries
    live_tot = collections.Counter(r["state"] for r in live_l.values())
    diff_tot = collections.Counter(r["state"] for r in out)
    trans = collections.Counter((r["baseline_state"], r["state"]) for r in out)
    # existing functions newly excluded (new starts excluded on registration are counted apart)
    new_excl = sum(1 for r in out if r["state"] == "excluded" and not r["new_start"]
                   and r["baseline_state"] != "excluded")
    new_start_excl = sum(1 for r in out if r["state"] == "excluded" and r["new_start"])
    print(f"baseline: {a.baseline.name}")
    print(f"live R5 totals: {dict(sorted(live_tot.items()))}")
    print(f"exported rows: {len(out)}  by state: {dict(sorted(diff_tot.items()))}")
    print("transitions (baseline -> live):")
    for (b, l), n in sorted(trans.items(), key=lambda kv: (str(kv[0][0]), kv[0][1])):
        print(f"  {b!s:>16} -> {l:<16} {n}")
    print(f"new starts: {sum(r['new_start'] for r in out)}  "
          f"extent changed: {sum(1 for r in out if 'end_addr' in r and not r['new_start'])}  "
          f"edges changed: {sum(1 for r in out if 'edges_added' in r or 'edges_removed' in r)}  "
          f"named: {sum(1 for r in out if r['name'])}\n"
          f"newly excluded: {new_excl} existing + {new_start_excl} new start(s)")

    for e in a.expect:
        k, v = e.split("=")
        got = new_excl if k == "new-excluded" else sum(live_tot[s] for s in k.split("+"))
        if got != int(v):
            problems.append(f"expected {k}={v}, got {got}")

    if problems:
        print("PROBLEMS:", *problems, sep="\n  ")
        return 1
    if a.write:
        a.out.parent.mkdir(parents=True, exist_ok=True)
        with open(a.out, "w", newline="\n") as fh:
            for r in out:
                fh.write(json.dumps(r, ensure_ascii=False) + "\n")
        print(f"wrote {a.out.relative_to(ROOT)} ({len(out)} lines)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
