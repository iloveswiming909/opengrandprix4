#!/usr/bin/env python3
"""Re-accept behaviour-neutral edits (renames, credit comments, phase 6 substitutions) by object
equivalence instead of the full gates. Lead only, no model, driver paused (state/INGAME).

Why: gp4decomp-import step 3 has ~4,780 accepted files to rename. Through `work try --accept` each
one re-runs every gate (the pilot took 29 min, mostly replaying 2,314 real states) and links the whole
set: days of machine time. A rename that leaves the compiled object the same cannot change behaviour,
so the old verdict carries over.

For each candidate `<cands>/<addr8>/cand.cpp` (written by tools/phase6_apply.py from a substitution
TSV):
1. the function is accepted or accepted-runtime and has exactly one source in src/;
2. the candidate lints clean (`verify.lint_candidate`, the readability check);
3. the accepted source and the candidate compile (msvc's object cache) to objects that are the same
   apart from the TSV's renames (tools/objequiv.py: sections, bytes, relocations).
Every candidate that passes all three goes into ONE whole-set link with all of them swapped in; if that
links, each is committed through `work.commit` (src/ + ledger, state and verdict unchanged, event
`accept` with `equiv_of`). Anything else is listed for the ordinary route
(`work try <addr> <cand> --accept`), never committed here.

The nightly `regress --changed` re-verifies every committed file (its source, so its fingerprint,
changed): the gates still run on the new text, at night.

    python tools/equiv_accept.py --tsv docs/types/rename-substitutions.tsv --cands build/phase6/rename
    python tools/equiv_accept.py ... --commit [--limit 500] [--only 0x...,...]

Without --commit it only compares and writes the report. Report: build/equiv/<stamp>/results.jsonl
plus a JSON summary on stdout.
"""
from __future__ import annotations

import argparse
import csv
import json
import os
import re
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO))
sys.path.insert(0, str(REPO / "tools"))

IMPL_NAME = re.compile(r"GP4_IMPL\(\s*0x[0-9a-fA-F]+\s*,\s*([A-Za-z_][A-Za-z0-9_]*)")
WORD = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")


def unesc(s: str) -> str:
    out, i = [], 0
    while i < len(s):
        if s[i] == "\\" and i + 1 < len(s):
            out.append({"t": "\t", "n": "\n", "\\": "\\"}.get(s[i + 1], s[i + 1]))
            i += 2
        else:
            out.append(s[i])
            i += 1
    return "".join(out)


def renames_for(rows: list[dict]) -> tuple[list[tuple[str, str]], list[tuple[str, str]]]:
    """(symbol renames, GP4_IMPL name renames) a file's substitution rows make.

    A row's old and new lines are compared word by word; each identifier that changed is a rename
    (FUN_x -> Name, DAT_x -> Name, Unknown_x -> Type). Lines that do not line up word for word (a
    credit line added, a line rewritten) contribute nothing: such an edit must then leave the object
    byte-identical on its own, or the file falls back to the gates."""
    syms: list[tuple[str, str]] = []
    impl: list[tuple[str, str]] = []
    for r in rows:
        old, new = unesc(r["old"]), unesc(r["new"])
        mo, mn = IMPL_NAME.search(old), IMPL_NAME.search(new)
        if mo and mn and mo.group(1) != mn.group(1) and (mo.group(1), mn.group(1)) not in impl:
            impl.append((mo.group(1), mn.group(1)))
        for m in re.finditer(r"\b(Unknown_\w+) -> (\w+);", r.get("evidence") or ""):   # phase 6 struct rows
            if (m.group(1), m.group(2)) not in syms:
                syms.append((m.group(1), m.group(2)))
        a, b = WORD.findall(old), WORD.findall(new)
        if len(a) != len(b):
            continue
        pairs = {x: y for x, y in zip(a, b) if x != y}
        # the line must be the old line with only those identifiers swapped (same punctuation, spacing)
        if not pairs or WORD.sub(lambda m: pairs.get(m.group(0), m.group(0)), old) != new:
            continue
        for x, y in pairs.items():
            if (x, y) not in syms:
                syms.append((x, y))
    return syms, impl


def load_tsv(tsv: Path) -> dict[int, list[dict]]:
    by: dict[int, list[dict]] = {}
    with tsv.open(newline="", encoding="utf-8") as fh:
        for r in csv.DictReader(fh, delimiter="\t", quoting=csv.QUOTE_NONE):
            by.setdefault(int(Path(r["file"]).stem, 16), []).append(r)
    return by


def check_one(con, addr: int, cand: Path, rows: list[dict], cache) -> dict:
    """One candidate against its accepted source. {'addr', 'ok', 'why', ...}."""
    import objequiv
    from gp4re import db as dbm, readability, verify
    out = {"addr": f"0x{addr:08x}", "cand": str(cand), "ok": False}
    st = con.execute("SELECT state, best FROM ledger WHERE addr=?", (addr,)).fetchone()
    if st is None or st["state"] not in dbm.DONE_STATES:
        out["why"] = f"ledger state {st['state'] if st else 'missing'}: only accepted functions take this route"
        return out
    srcs = verify.accepted_source(REPO, addr)
    if len(srcs) != 1:
        out["why"] = f"expected one accepted source, found {len(srcs)}"
        return out
    if not cand.exists():
        out["why"] = "candidate missing (run tools/phase6_apply.py first)"
        return out
    probs = verify.lint_candidate(addr, cand) + readability.check(con, addr, cand.read_text(errors="replace"))
    if probs:
        out["why"] = "lint: " + "; ".join(probs)[:300]
        return out
    o1, e1 = cache.object(srcs[0])
    o2, e2 = cache.object(cand)
    if o1 is None or o2 is None:
        out["why"] = "build failed: " + (e1 or e2 or "")[-300:]
        return out
    syms, impl = renames_for(rows)
    d = objequiv.difference(objequiv.coff(o1.read_bytes()), objequiv.coff(o2.read_bytes()), syms + impl, impl)
    if d:
        out["why"] = f"object differs: {d}"
        return out
    out.update(ok=True, state=st["state"], src=str(srcs[0].relative_to(REPO).as_posix()),
               best=st["best"], name=(IMPL_NAME.search(cand.read_text(errors="replace")) or [None, None])[1])
    return out


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--tsv", type=Path, required=True)
    ap.add_argument("--cands", type=Path, required=True, help="phase6_apply.py --out directory")
    ap.add_argument("--only", default="", help="comma-separated hex addresses")
    ap.add_argument("--limit", type=int, default=500, help="candidates per run (default 500)")
    ap.add_argument("--commit", action="store_true", help="link the passing set once and commit it (lead)")
    a = ap.parse_args(argv)

    import objequiv
    from gp4re import db as dbm, msvc, work
    from gp4re.paths import build_dir, state_dir
    agent = os.environ.get("GP4RE_AGENT") or "lead"
    if a.commit and agent != "lead":
        print(json.dumps({"refused": "--commit is the lead's (GP4RE_AGENT is " + agent + ")"}))
        return 2
    if a.commit and not (state_dir() / "INGAME").exists():
        print(json.dumps({"refused": "set state/INGAME first so lane B launches nothing while src/ changes"}))
        return 2
    con = dbm.connect()
    rows = load_tsv(a.tsv)
    only = {int(x, 16) for x in a.only.split(",") if x.strip()}
    addrs = sorted(x for x in rows if not only or x in only)[:a.limit]
    cache = objequiv.ObjectCache(REPO)
    run = build_dir() / "equiv" / time.strftime("%Y%m%d-%H%M%S")
    run.mkdir(parents=True, exist_ok=True)
    results = []
    with (run / "results.jsonl").open("w", encoding="utf-8") as fh:
        for addr in addrs:
            r = check_one(con, addr, a.cands / f"{addr:08x}" / "cand.cpp", rows[addr], cache)
            results.append(r)
            fh.write(json.dumps({k: v for k, v in r.items() if k != "best"}) + "\n")
            fh.flush()
    ok = [r for r in results if r["ok"]]
    summary = {"run": str(run), "checked": len(results), "equivalent": len(ok),
               "fallback": [f"{r['addr']}: {r['why']}" for r in results if not r["ok"]][:40],
               "fallback_count": len(results) - len(ok)}
    if a.commit and ok:
        swap = {REPO / r["src"]: Path(r["cand"]) for r in ok}
        files = [swap.get(p, p) for p in msvc.sources(REPO)]
        b = msvc.build_recon(files=files, root=REPO, out_dir=run / "link", out_name="equiv")
        if b["status"] != "pass":
            summary["committed"] = 0
            summary["link"] = {"status": "fail", "file": b.get("file"), "log": (b.get("log") or "")[-800:]}
            print(json.dumps(summary, indent=1))
            return 1
        done = 0
        for r in ok:
            best = json.loads(r["best"] or "{}")
            res = {"addr": r["addr"], "overall": "pass" if r["state"] == dbm.ACCEPTED else "pass-pending-runtime",
                   "brief": {**best, "equiv": {"of": r["src"], "tool": "equiv_accept", "ts": int(time.time())}},
                   "name": r["name"], "reused": True, "equiv_of": r["src"], "gates": []}
            c = work.commit(con, int(r["addr"], 16), Path(r["cand"]), res, "lead", link=False)
            done += bool(c.get("accepted"))
            if not c.get("accepted"):
                summary.setdefault("commit_refused", []).append(f"{r['addr']}: {c.get('why')}")
        summary["committed"] = done
    print(json.dumps(summary, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
