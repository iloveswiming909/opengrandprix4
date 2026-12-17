#!/usr/bin/env python3
"""L9 (phase 6 lists): run gp4re/readability.py's check() over every accepted file, as a library.

check() needs a ledger connection for `names` (rule 2a) and `func_imports`, `func_globals`,
`functions` (reserved identifiers, class clusters). The laptop never opens state/gp4re.sqlite, so:

1. the frozen backup state/backups/gp4re.20261208-laptop-frozen.sqlite is copied to a throwaway
   ~/.cache/gp4re-ro/phase6/gp4re.sqlite (fresh every run; the laptop_ro.py route);
2. today's names are overlaid on the copy: its `names` table (69 rows, 2026-12-08) is replaced by
   progress/symbols.txt (the export at the commit `progress/` was last written); its `functions`
   rows get the starts and sizes of progress/functions.tsv (82 starts are newer than the copy);
3. the copy is reopened read-only (`mode=ro`) and handed to check().

gp4re/ is imported, never edited. Output: build/phase6/flags.json (not committed), one row per
flagged file: {addr, file, region, problems}.

    python tools/laptop_phase6.py            # writes build/phase6/flags.json, prints counts
    python tools/laptop_phase6.py --patched  # the same over build/phase6/patched/ copies where they exist
                                             # (after laptop_phase6_verify.py): build/phase6/flags-patched.json
"""
from __future__ import annotations

import json
import shutil
import sqlite3
import sys
from collections import Counter
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO))
FROZEN = REPO / "state" / "backups" / "gp4re.20261208-laptop-frozen.sqlite"
COPY = Path.home() / ".cache" / "gp4re-ro" / "phase6" / "gp4re.sqlite"
OUT = REPO / "build" / "phase6" / "flags.json"


def export_names() -> dict[int, tuple[str, str, str]]:
    """{addr: (name, kind, conf)} from progress/symbols.txt."""
    out = {}
    for line in (REPO / "progress" / "symbols.txt").read_text(encoding="utf-8").splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        p = line.split()
        out[int(p[0], 16)] = (p[1], p[2] if len(p) > 2 else "func", p[3] if len(p) > 3 else "")
    return out


def export_functions() -> dict[int, tuple[int, str, str]]:
    """{addr: (size, kind, region)} from progress/functions.tsv."""
    out = {}
    rows = (REPO / "progress" / "functions.tsv").read_text(encoding="utf-8").splitlines()[1:]
    for line in rows:
        a, _end, size, kind, region = line.split("\t")[:5]
        out[int(a, 16)] = (int(size), kind, region)
    return out


def accepted() -> list[tuple[int, Path]]:
    out = []
    for line in (REPO / "progress" / "ledger.txt").read_text(encoding="utf-8").splitlines():
        p = line.split()
        if len(p) >= 3 and p[1] == "accepted":
            out.append((int(p[0], 16), REPO / p[2]))
    return out


def prepare() -> sqlite3.Connection:
    COPY.parent.mkdir(parents=True, exist_ok=True)
    for suffix in ("", "-wal", "-shm", "-journal"):
        q = Path(str(COPY) + suffix)
        if q.exists():
            q.unlink()
    shutil.copyfile(FROZEN, COPY)
    w = sqlite3.connect(COPY)
    w.execute("DELETE FROM names")
    w.executemany("INSERT INTO names(addr, name, kind, conf, source) VALUES (?,?,?,?,'progress/symbols.txt')",
                  [(a, n, k, c) for a, (n, k, c) in export_names().items()])
    have = {r[0] for r in w.execute("SELECT addr FROM functions")}
    cols = [r[1] for r in w.execute("PRAGMA table_info(functions)")]
    for a, (size, _k, _r) in export_functions().items():
        if a in have:
            w.execute("UPDATE functions SET size=? WHERE addr=?", (size, a))
        elif "size" in cols:
            w.execute("INSERT INTO functions(addr, size) VALUES (?,?)", (a, size))
    w.commit()
    w.close()
    return sqlite3.connect(f"file:{COPY}?mode=ro", uri=True)


def main(argv: list[str]) -> int:
    patched = "--patched" in argv
    if not FROZEN.exists():
        raise SystemExit(f"frozen backup missing: {FROZEN}")
    con = prepare()
    from gp4re import clusters, readability
    # check() calls clusters.build(con) once per file; the connection is read-only and the same
    # for every file, so build it once (in this process only; gp4re/ is not edited)
    built = clusters.build(con)
    clusters.build = lambda _con, *a, **k: built
    funcs = export_functions()
    flagged, missing, checked = [], [], 0
    for addr, path in accepted():
        if patched:
            pp = OUT.parent / "patched" / path.relative_to(REPO)
            if not pp.exists():
                continue
            path = pp
        if not path.exists():
            missing.append(f"{addr:#010x}")
            continue
        checked += 1
        probs = readability.check(con, addr, path.read_text(encoding="utf-8"))
        if probs:
            flagged.append({"addr": f"{addr:#010x}", "file": str(path.relative_to(REPO)).replace("build/phase6/patched/", ""),
                            "region": funcs.get(addr, (0, "", "?"))[2], "problems": probs})
    out = OUT.with_name("flags-patched.json") if patched else OUT
    OUT.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps({"checked": checked, "missing": missing,
                               "flagged": flagged}, indent=1), encoding="utf-8")
    rules = Counter()
    for f in flagged:
        for p in f["problems"]:
            rules[p.split(":")[0] + ":" + p.split(":")[1].split()[0] + " " + p.split(":")[1].split()[1]] += 1
    print(f"checked {checked}, missing {len(missing)}, flagged {len(flagged)}")
    for k, v in rules.most_common():
        print(f"  {v:5d}  {k}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
