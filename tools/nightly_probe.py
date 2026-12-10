"""Overnight `work probe` of the suggested specs for the next wave (plan C8, phase 2).

    .venv\\Scripts\\python.exe tools/nightly_probe.py [--count 40] [--max-size 400] [--cases 60] [--goal race]

Takes the next `count` todo functions in `work claim` order (read only: nothing is claimed),
writes a stub candidate per function and spec into build/probe/<addr>/ (the stub only carries the
spec: a probe runs the original alone), and probes the original twice: with work show's plain
suggested spec and with the domains suggested from the call sites (gp4re/suggest.py). One JSON line
per function goes to build/probe/nightly-<date>.jsonl: valid cases and coverage for both, so a worker
starts from the spec that already keeps the original's cases valid. No ledger change, no attempt.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO))

from gp4re import suggest, verify, work  # noqa: E402
from gp4re import db as dbm  # noqa: E402

OUT = REPO / "build" / "probe"


def next_wave(con, count: int, max_size: int | None, goal: str | None) -> list[int]:
    goal = goal or dbm.meta_get(con, "active_goal")
    where, p = ["l.state='todo'", "f.kind='game'"], {"n": count}
    if max_size:
        where.append("f.size <= :mx"); p["mx"] = max_size
    if goal:
        where.append("l.addr IN (SELECT addr FROM goals WHERE goal=:goal)"); p["goal"] = goal
    sql = f"""SELECT l.addr, (SELECT COUNT(*) FROM edges e JOIN ledger c ON c.addr=e.dst WHERE e.src=l.addr
              AND c.state NOT IN ('accepted','accepted-runtime','excluded')) AS pending
              FROM ledger l JOIN functions f ON f.addr=l.addr WHERE {' AND '.join(where)}
              ORDER BY l.priority DESC, pending > 0, f.size, l.addr LIMIT :n"""
    return [r[0] for r in con.execute(sql, p)]


def stub(addr: int, spec: str) -> str:
    name = f"FUN_{addr:08x}"
    if spec.startswith("regs("):
        body = f"void __cdecl {name}(gp4::Regs* r) {{ gp4::call_regs(0x{addr:08x}, *r); }}"
    else:
        body = f"int __cdecl {name}() {{ return 0; }}"
    return (f"#include <gp4/gp4.h>\n\n// FUNCTION: GP4 0x{addr:08x}\n// probe stub (tools/nightly_probe.py): carries the spec only\n"
            f"{body}\nGP4_IMPL(0x{addr:08x}, {name}, \"{spec}\")\n")


def probe(addr: int, spec: str, tag: str, cases: int) -> dict:
    d = OUT / f"{addr:08x}"
    d.mkdir(parents=True, exist_ok=True)
    cand = d / f"{tag}.cpp"
    cand.write_text(stub(addr, spec))
    t = time.time()
    try:
        res = verify.run(addr, candidate=cand, agent="nightly-probe", cases=cases, original_only=True)
    except Exception as e:
        return {"spec": spec, "error": f"{type(e).__name__}: {e}"}
    emu = next((g for g in res.get("gates", []) if g["gate"] == "emu"), None)
    if emu is None:
        return {"spec": spec, "error": work._why(res)[:300]}
    cov = emu.get("coverage") or {}
    return {"spec": spec, "status": emu.get("status"), "valid": emu.get("passed", emu.get("passed_before_failure")),
            "cases": emu.get("cases"), "problem": emu.get("mismatch") or emu.get("reason"),
            "blocks": f"{cov.get('blocks_hit')}/{cov.get('blocks_total')}",
            "dirs": f"{cov.get('branch_directions_hit')}/{cov.get('branch_directions_total')}",
            "invalid": dict(sorted((emu.get("invalid_reasons") or {}).items(), key=lambda kv: -kv[1])[:3]),
            "seconds": round(time.time() - t, 1)}


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--count", type=int, default=40)
    ap.add_argument("--max-size", type=int)
    ap.add_argument("--cases", type=int, default=60)
    ap.add_argument("--goal")
    ap.add_argument("--addr", action="append", help="probe these instead of the next wave")
    a = ap.parse_args()
    con = dbm.connect(readonly=True)
    con.row_factory = sqlite3.Row
    b = verify.gp4_binary()
    addrs = [int(x, 16) for x in a.addr] if a.addr else next_wave(con, a.count, a.max_size, a.goal)
    OUT.mkdir(parents=True, exist_ok=True)
    log = OUT / f"nightly-{time.strftime('%Y%m%d')}.jsonl"
    better = same = worse = 0
    for addr in addrs:
        f = con.execute("SELECT * FROM functions WHERE addr=?", (addr,)).fetchone()
        plain = work.suggest_spec(f)
        if plain.startswith("regs("):
            plain = plain.split(" -> ")[0] + " -> (eax, cf, pf, af, zf, sf, of)"
        sug = suggest.suggest(con, b, addr)
        row = {"addr": f"0x{addr:08x}", "size": f["size"], "plain": probe(addr, plain, "plain", a.cases)}
        if sug.get("spec") and sug["spec"] != plain:
            row["suggested"] = probe(addr, sug["spec"], "suggested", a.cases)
            pv, sv = row["plain"].get("valid") or 0, row["suggested"].get("valid") or 0
            better += sv > pv
            worse += sv < pv
            same += sv == pv
        with log.open("a", encoding="utf-8") as fh:
            fh.write(json.dumps(row) + "\n")
        print(json.dumps(row), flush=True)
    print(f"done: {len(addrs)} functions; suggested spec more valid cases on {better}, fewer on {worse}, "
          f"same on {same}; log {log}")


if __name__ == "__main__":
    main()
