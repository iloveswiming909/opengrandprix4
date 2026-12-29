"""gp4re command line. Run from the repository root:  python -m gp4re <command> ...

Workers prefix every call with their id:  GP4RE_AGENT=w01 python -m gp4re work claim ...
"""
from __future__ import annotations

import argparse
import json
import re
import sys
import time
from pathlib import Path

from . import db as dbm
from . import work
from .paths import REPO, analysis_dir, find_exe, main_root
from .work import hx, parse_addr


def _p(obj, as_json=False):
    print(json.dumps(obj, indent=1, default=str) if as_json or not isinstance(obj, str) else obj)


# ------------------------------------------------------------------ analyze
def cmd_analyze(a):
    from .analyze import analyze
    from .binary import Binary
    from .classify import classify
    exe = Path(a.exe) if a.exe else find_exe()
    b = Binary.load(exe)
    fp = b.fingerprint()
    (analysis_dir() / "binary.json").write_text(json.dumps(fp, indent=2))
    for w in fp["warnings"]:
        print("warning:", w)
    if any("packed/encrypted" in w for w in fp["warnings"]):
        raise SystemExit("refusing to analyse: the code section is not readable as plain code")
    print(f"{fp['file']} sha256={fp['sha256'][:16]}... base={fp['image_base']} entry={fp['entry']}")
    from .config import cfg
    pinned = cfg()["game"]["sha256"]
    if pinned and pinned != fp["sha256"] and not a.allow_other_exe:
        raise SystemExit(f"this GP4.exe (sha256 {fp['sha256']}) is not the pinned build {pinned} - every address "
                         f"in the project assumes the pinned build. Use --allow-other-exe to analyse it anyway.")
    rows, stats = analyze(b, log=print)
    kinds = classify(rows, b.entry)
    from .classify import tags_for
    for r in rows:
        r["tags"] = tags_for(r)
    regions = []
    rf = REPO / "progress" / "regions.json"
    if rf.exists():
        rj = json.loads(rf.read_text())
        if rj.get("exe_sha256") == fp["sha256"]:
            for g in rj["regions"]:
                regions.append({**g, "start": int(g["start"], 16), "end": int(g["end"], 16)})
        else:
            print("note: progress/regions.json is for a different GP4.exe; regions not applied")
    con = dbm.connect()
    res = dbm.load_analysis(con, rows, stats, fp, kinds, regions)
    with dbm.tx(con):
        if a.fpucw:
            dbm.meta_set(con, "fpucw", int(a.fpucw, 16))
    with open(analysis_dir() / "functions.jsonl", "w") as fh:
        for r in rows:
            fh.write(json.dumps({**r, "strings": {hex(int(k)): v for k, v in r["strings"].items()}}) + "\n")
    import collections
    print(f"functions: {len(rows)}  kinds: {dict(collections.Counter(r['kind'] for r in rows))}")
    print(f"styles: {dict(collections.Counter(r['style'] for r in rows))}")
    print(f"ledger: +{res['new_ledger_rows']} new, {res['orphaned']} orphaned  ->  {dbm.connect and 'state/gp4re.sqlite'}")


def cmd_status(a):
    con = dbm.connect(readonly=True)
    s = work.status(con)
    if a.json:
        return _p(s, True)
    print(f"GP4 progress: {s['progress_pct']}% of game code bytes accepted "
          f"({s['accepted_bytes']}/{s['game_bytes']})   active goal: {s['active_goal']}   x87 CW: {s['fpucw']}")
    print("ledger:", ", ".join(f"{k}={v}" for k, v in sorted(s["by_state"].items())))
    for t, c in s["by_track"].items():
        print(f"  track {t}: " + ", ".join(f"{k}={v}" for k, v in sorted(c.items())))
    for g, c in s["by_region"].items():
        print(f"  region {g}: " + ", ".join(f"{k}={v}" for k, v in sorted(c.items())))
    print(f"fenced regions: {', '.join(s['fence']) or 'none (single ledger)'}")
    print(f"names: {s['names']}  open name conflicts: {s['name_conflicts']}")


def cmd_doctor(a):
    ok = True

    def chk(label, fn):
        nonlocal ok
        try:
            msg = fn()
            print(f"  ok    {label}: {msg}")
        except Exception as e:  # noqa: BLE001
            ok = False
            print(f"  FAIL  {label}: {e}")
    import importlib
    for m in ("pefile", "capstone", "unicorn"):
        chk(f"python module {m}", lambda m=m: importlib.import_module(m).__name__)
    chk("GP4.exe", lambda: str(find_exe()))
    from .msvc import toolchain_desc
    chk("MSVC x86 toolchain", toolchain_desc)
    con = dbm.connect()
    chk("analysis", lambda: f"{con.execute('SELECT COUNT(*) FROM functions').fetchone()[0]} functions"
        if con.execute("SELECT COUNT(*) FROM functions").fetchone()[0] else (_ for _ in ()).throw(
            RuntimeError("run: python -m gp4re analyze")))
    import os
    import shutil
    try:
        from .ghidra import ghidra_dir
        gh = ghidra_dir()
        n = con.execute("SELECT COUNT(*) FROM pseudocode").fetchone()[0]
        print(f"  ok    Ghidra: {gh.name}; pseudocode cached for {n} functions")
    except SystemExit:
        print("  info  Ghidra (optional, adds pseudocode to packets): not installed")
    print(f"  info  main checkout: {main_root()}")
    print(f"  info  claude CLI on PATH (only needed for unattended runs): {shutil.which('claude') or 'not on PATH'}")
    sys.exit(0 if ok else 1)


# ------------------------------------------------------------------ work
def cmd_claim(a):
    con = dbm.connect(readonly=getattr(a, "peek", False))
    agent = work.agent_id(a)
    args = (a.count, a.min_size, a.max_size, a.track, a.region, a.goal,
            parse_addr(a.addr) if a.addr else None, a.tag,
            parse_addr(a.cluster) if getattr(a, "cluster", None) else None)
    kw = {"callees_done": getattr(a, "callees_done", False), "capture_first": getattr(a, "capture_first", False),
          "unblock_first": getattr(a, "unblock_first", False)}
    if getattr(a, "peek", False):
        got = work.peek(con, *args, **kw)
        print(json.dumps({"agent": agent, "empty": not got, "would_claim": len(got)}))
        return
    got = work.claim(con, agent, *args, **kw)
    if not got:
        print(json.dumps({"agent": agent, "empty": True}))
        return
    rows = [con.execute("SELECT f.addr, f.size, f.style, l.track FROM functions f JOIN ledger l ON l.addr=f.addr "
                        "WHERE f.addr=?", (x,)).fetchone() for x in got]
    print(json.dumps({"agent": agent, "empty": False,
                      "claimed": [{"addr": hx(r["addr"]), "name": dbm.name_of(con, r["addr"]), "size": r["size"],
                                   "track": r["track"], "style": r["style"],
                                   "scratch": f"build/scratch/{r['addr']:08x}/"} for r in rows]}))
    if a.context:
        seen = work.modules_shown(con, agent)
        for x in got:
            print()
            print(work.packet(con, x, seen=seen))
        work.modules_shown(con, agent, seen)


def cmd_show(a):
    con = dbm.connect()
    agent = work.agent_id(a)
    seen = work.modules_shown(con, agent)
    print(work.packet(con, parse_addr(a.addr), a.asm, seen=seen))
    work.modules_shown(con, agent, seen)


def cmd_try(a):
    from . import verify as _verify   # [capture-replay patch]
    _verify._REPLAY_OVERRIDE = getattr(a, "replay", "")
    con = dbm.connect()
    addr = parse_addr(a.addr)
    res = work.try_candidate(con, addr, a.file, work.agent_id(a), a.cap, rerun=getattr(a, "rerun", False))
    if a.json:
        _p(res, True)
    else:
        full = work.render_verdict(res)
        brief = work.render_verdict(res, brief=True)
        if brief != full:   # N2/C5: the worker sees the first difference; the rest is in a file
            out = REPO / "build" / "scratch" / f"{addr:08x}" / "last-try.txt"
            out.parent.mkdir(parents=True, exist_ok=True)
            out.write_text(full + "\n", encoding="utf-8")
            brief += f"\n(full output: build/scratch/{addr:08x}/last-try.txt)"
        print(brief)
    ok = res.get("overall") in ("pass", "pass-pending-runtime")
    if ok and a.accept:          # commit this verified pass directly: no second verification
        acc = work.commit(con, addr, work._cand_path(addr, res.get("file") or a.file), res, work.agent_id(a))
        if acc["accepted"]:
            print(f"ACCEPTED {acc['addr']} -> {acc['dest']} ({acc['state']})")
        else:
            print(f"NOT ACCEPTED: {acc['why']}")
            sys.exit(1)
    # non-zero unless it passed, so "try ... && accept ..." only accepts a pass
    sys.exit(0 if ok else 1)


def cmd_probe(a):
    """Run only the ORIGINAL on a candidate's spec: are the generated cases valid, where does the
    original stop, which inputs are hidden, what coverage do they reach. No attempt is recorded."""
    from . import verify
    addr = parse_addr(a.addr)
    verify._REPLAY_OVERRIDE = getattr(a, "replay", "")   # [capture-replay patch]
    res = verify.run(addr, candidate=work._cand_path(addr, a.file), agent=work.agent_id(a), cases=a.cases,
                     original_only=True, replay=getattr(a, "replay", ""))
    if a.json:
        return _p(res, True)
    emu = next((g for g in res.get("gates", []) if g["gate"] == "emu"), None)
    if res["overall"] != "probe" or emu is None:
        res["why"] = work._why(res)
        print(work.render_verdict(res))
        sys.exit(1)
    print(f"PROBE {res['addr']}: {emu['passed']} valid / {emu['cases']} cases run on the original")
    if emu.get('replay_cases') is not None:   # [capture-replay patch]
        print(f"  replay: {emu['replay_passed']} ok / {emu['replay_cases']} captured cases, "
              f"{emu['replay_invalid']} invalid")
        for _k, _v in sorted((emu.get('replay_reasons') or {}).items(), key=lambda kv: -kv[1])[:6]:
            print(f"    invalid {_v:4}  {_k}")
    for k, v in sorted(emu.get("invalid_reasons", {}).items(), key=lambda kv: -kv[1]):
        print(f"  invalid {v:4}  {k}")
    for k, v in sorted(emu.get("invalid_sites", {}).items(), key=lambda kv: -kv[1])[:8]:
        print(f"  stopped {v:4}  at {k}")
        hot = (emu.get("invalid_hotspots") or {}).get(k)
        if hot:
            print(f"           {hot}")
    if emu.get("reason"):
        print(f"  {emu['reason']}")
    cov = emu.get("coverage") or {}
    if cov:
        print(f"  coverage: blocks {cov['blocks_hit']}/{cov['blocks_total']}, branch directions "
              f"{cov['branch_directions_hit']}/{cov['branch_directions_total']}")
        if cov.get("missing_blocks"):
            print(f"  missing blocks: {' '.join(cov['missing_blocks'][:12])}")
        if cov.get("missing_branch_directions"):
            print(f"  missing directions: {' '.join(cov['missing_branch_directions'][:12])}")
    for w in emu.get("warnings", []):
        print(f"  warning: {w}")


def cmd_accept(a):
    con = dbm.connect()
    res = work.accept(con, parse_addr(a.addr), a.file, work.agent_id(a))
    if a.json:
        return _p(res, True)
    if res["accepted"]:
        print(f"ACCEPTED {res['addr']} -> {res['dest']} ({res['state']})")
    else:
        print(work.render_verdict(res))
        print("NOT ACCEPTED")
        sys.exit(1)


def cmd_defer(a):
    con = dbm.connect()
    err = work.defer(con, parse_addr(a.addr), work.agent_id(a), a.why, a.needs)
    if err:
        print(err)
        sys.exit(1)
    print(f"DEFERRED {hx(parse_addr(a.addr))}")


def cmd_release(a):
    work.release(dbm.connect(), parse_addr(a.addr), work.agent_id(a), a.note)
    print(f"RELEASED {hx(parse_addr(a.addr))}")


def cmd_name(a):
    con = dbm.connect()
    r = work.name(con, parse_addr(a.addr), a.name, a.type, work.agent_id(a), a.evidence, a.kind, a.force)
    print(f"{hx(parse_addr(a.addr))} {a.name}: {r}")


def _ranges(spec: str):
    if "-" in spec:
        lo, hi = spec.split("-")
        return parse_addr(lo), parse_addr(hi)
    x = parse_addr(spec)
    return x, x + 1


def cmd_exclude(a, include=False):
    con = dbm.connect()
    lo, hi = _ranges(a.target)
    fp_ = work.fence_problem(con, lo, hi)
    if fp_:
        sys.exit(f"refused: {fp_}")
    with dbm.tx(con):
        if include:
            n = con.execute("UPDATE ledger SET state='todo', why=NULL, updated=? WHERE addr>=? AND addr<? "
                            "AND state='excluded'", (time.time(), lo, hi)).rowcount
            con.execute("UPDATE functions SET kind='game', kind_evidence='included by lead' "
                        "WHERE addr>=? AND addr<?", (lo, hi))
        else:
            n = con.execute("UPDATE ledger SET state='excluded', why=?, owner=NULL, updated=? WHERE addr>=? "
                            "AND addr<? AND state IN ('todo','deferred','claimed')",
                            (a.why or "excluded by lead", time.time(), lo, hi)).rowcount
            con.execute("UPDATE functions SET kind=COALESCE(?, kind) WHERE addr>=? AND addr<?", (a.kind, lo, hi))
            if a.kind == "data":   # a false start inside another function: its parent's 'tail' edge is not a call
                con.execute("DELETE FROM edges WHERE kind='tail' AND dst>=? AND dst<?", (lo, hi))
        dbm.log_event(con, lo, work.agent_id(a), "include" if include else "exclude",
                      {"hi": hi, "n": n, "why": getattr(a, "why", None)})
    print(f"{'included' if include else 'excluded'} {n} functions in {hx(lo)}-{hx(hi)}")


def cmd_requeue(a):
    """deferred/claimed/orphaned -> todo; also accepted/accepted-runtime, which the lead playbook
    requeues after an audit rejects an accept or regress breaks one. The accepted source stays in
    src/ (the set keeps linking) until a new accept replaces it. --note is kept in `why` and in
    the event log, so the next worker sees why the function is back."""
    con = dbm.connect()
    with dbm.tx(con):
        n = 0
        for s in a.addrs:
            addr = parse_addr(s)
            row = con.execute("SELECT state FROM ledger WHERE addr=?", (addr,)).fetchone()
            k = con.execute("UPDATE ledger SET state='todo', owner=NULL, lease_until=NULL, priority=?, attempts=0, "
                            "why=COALESCE(?, why), updated=? WHERE addr=? AND state IN "
                            "('deferred','claimed','orphaned','accepted','accepted-runtime')",
                            (a.priority, a.note, time.time(), addr)).rowcount
            if k:
                dbm.log_event(con, addr, work.agent_id(a), "requeue",
                              {"from": row["state"], "priority": a.priority, "note": a.note})
            n += k
    print(f"requeued {n}")


def cmd_sweep(a):
    _p(work.sweep(dbm.connect(), a.hours), True)


def cmd_names(a):
    con = dbm.connect()
    if a.action == "conflicts":
        for r in con.execute("SELECT p.*, n.name AS cur FROM names_proposed p LEFT JOIN names n ON n.addr=p.addr "
                             "WHERE p.resolved=0 ORDER BY p.addr"):
            print(f"{hx(r['addr'])} current={r['cur']} proposed={r['name']} by {r['agent']}: {r['evidence']}")
    elif a.action == "list":
        for r in con.execute("SELECT * FROM names ORDER BY addr"):
            print(f"{hx(r['addr'])} {r['name']} {r['kind']} {r['conf']} {r['type'] or ''}")


def cmd_goal(a):
    con = dbm.connect()
    if a.action == "list":
        for r in con.execute("SELECT goal, COUNT(*) n FROM goals GROUP BY goal"):
            print(f"{r['goal']}: {r['n']} functions")
        print("active:", dbm.meta_get(con, "active_goal"))
        print("fenced regions:", work.fenced_regions(con) or "none")
    elif a.action == "set":
        with dbm.tx(con):
            dbm.meta_set(con, "active_goal", a.name)
        print("active goal:", a.name)
    elif a.action == "clear":
        with dbm.tx(con):
            dbm.meta_set(con, "active_goal", None)
        print("active goal cleared")
    elif a.action == "closure":
        print(f"goal {a.name}: {work.goal_closure(con, a.name, parse_addr(a.arg), a.depth)} functions")
    elif a.action == "import":
        print(f"goal {a.name}: +{work.goal_import(con, a.name, Path(a.arg))} functions from {a.arg}")
    elif a.action == "fence":
        with dbm.tx(con):
            old = dbm.meta_get(con, "fence")
            dbm.meta_set(con, "fence", a.name or None)
            dbm.log_event(con, None, work.agent_id(a), "fence", {"old": old, "new": a.name or None})
        print("fenced regions:", work.fenced_regions(con) or "none")
    elif a.action == "region":
        with dbm.tx(con):
            n = con.execute("INSERT OR IGNORE INTO goals SELECT ?, addr FROM functions WHERE region LIKE ? "
                            "AND kind='game'", (a.name, a.arg + "%")).rowcount
        print(f"goal {a.name}: +{n} functions from region {a.arg}")


def cmd_asm(a):
    from .verify import gp4_binary
    print("\n".join(work.listing(dbm.connect(readonly=True), gp4_binary(), parse_addr(a.addr))))


def cmd_xref(a):
    con = dbm.connect(readonly=True)
    x = parse_addr(a.addr)
    for label, sql in (("called by", "SELECT src AS a FROM edges WHERE dst=?"),
                       ("calls", "SELECT dst AS a FROM edges WHERE src=?"),
                       ("referenced by (data)", "SELECT addr AS a FROM func_globals WHERE gaddr=?")):
        rows = [r["a"] for r in con.execute(sql, (x,))]
        if rows:
            print(f"{label} ({len(rows)}): " + ", ".join(f"{hx(r)} {dbm.name_of(con, r)}" for r in rows[:60]))


def cmd_find(a):
    con = dbm.connect(readonly=True)
    pat = re.compile(a.pattern, re.I)
    for r in con.execute("SELECT s.gaddr, s.text FROM strings s"):
        if pat.search(r["text"]):
            users = [u[0] for u in con.execute("SELECT addr FROM func_globals WHERE gaddr=?", (r["gaddr"],))]
            print(f'{hx(r["gaddr"])} "{r["text"][:70]}" <- ' + ", ".join(hx(u) for u in users[:6]))
    for r in con.execute("SELECT addr, name FROM names"):
        if pat.search(r["name"]):
            print(f"{hx(r['addr'])} name {r['name']}")


def cmd_verify(a):
    from . import verify
    verify._REPLAY_OVERRIDE = getattr(a, "replay", "")   # [capture-replay patch]
    res = verify.run(parse_addr(a.addr), candidate=Path(a.file) if a.file else None, agent=work.agent_id(a),
                     cases=a.cases, replay=getattr(a, "replay", ""))
    res["why"] = work._why(res)
    _p(res, True) if a.json else print(work.render_verdict(res))


def cmd_regress(a):
    """Re-run every gate on every accepted function (or, with --changed, on those whose dependency
    fingerprint changed); report any that no longer pass. The whole set is built once; the gates run
    in --jobs processes. Each verdict's fingerprint is recorded (regress_fp; never ledger state)."""
    import os
    from . import verify
    con = dbm.connect()
    rows = con.execute("SELECT addr, state FROM ledger WHERE state IN ('accepted','accepted-runtime') "
                       "ORDER BY addr").fetchall()
    if a.addr:
        wanted = {int(x, 16) for x in a.addr}
        rows = [r for r in rows if r["addr"] in wanted]
    jobs = a.jobs or max(1, (os.cpu_count() or 4) - 2)
    run, fps = verify.regress_changed(con, [r["addr"] for r in rows])
    if a.changed:   # incremental: only functions whose dependency fingerprint changed (nightly: full)
        print(f"regress --changed: {len(run)} of {len(rows)} accepted functions changed since their last regress")
        rows = [r for r in rows if r["addr"] in set(run)]
        if not rows:
            sys.exit(0)
    broken, weak = [], []
    for addr, res in verify.regress([r["addr"] for r in rows], a.cases, jobs):
        verify.record_regress(con, addr, fps.get(addr, ""), res["overall"])
        ok = res["overall"] in ("pass", "pass-pending-runtime")
        print(f"{hx(addr)} {dbm.name_of(con, addr)}: {res['overall']}", flush=True)
        if not ok:
            broken.append(addr)
            print("   " + (res.get("why") or work._why(res))[:400], flush=True)
        emu = next((g for g in res.get("gates", []) if g["gate"] == "emu"), {})
        if emu.get("unvaried_inputs"):
            weak.append(addr)
            print(f"   weak: unvaried data inputs {emu['unvaried_inputs'][:6]}")
    print(f"regression: {len(rows) - len(broken)}/{len(rows)} accepted functions still pass; "
          f"{len(weak)} rest partly on unvaried game data")
    sys.exit(1 if broken else 0)


def cmd_export(a):
    print("wrote", ", ".join(work.export(dbm.connect())))


def cmd_fpucw(a):
    con = dbm.connect()
    with dbm.tx(con):
        dbm.meta_set(con, "fpucw", int(a.value, 16))
    print("x87 control word for the emulator oracle:", a.value)


def cmd_liveness(a):
    from . import liveness as L
    con = dbm.connect()
    if a.rebuild:
        d = L.build(con)
        print(f"liveness: {len(d['functions'])} functions, conservative exits {d['exits']}, recursion {d['cycles']}")
    else:
        L.ensure(con)
    for x in a.addrs:
        addr = int(x, 16)
        o = L.outputs(addr)
        print(f"0x{addr:08x}: callers {'unknown (full set)' if o.unknown else 'direct'}; read after the call: "
              f"{', '.join(L.names(o.direct)) or 'nothing'}; original keeps {', '.join(L.names(o.preserved)) or '-'}")
        for conv in ("regs", "thiscall"):
            c = L.compared(conv, "i32", o)
            regs = ", ".join(r if b == 0xFFFFFFFF else f"{r}&{b:#x}" for r, b in c.regs.items())
            print(f"  as {conv}: compares {regs}; flags {', '.join(sorted(c.flags)) or '-'}"
                  + (f"; hook restores {', '.join(sorted(c.restore))}" if c.restore else ""))


def cmd_ghidra(a):
    from . import ghidra
    ghidra.main(a)


def cmd_capture(a):   # [capture-replay patch]
    from . import capture
    if a.caction == "import":
        _p(capture.cmd_import(a.src, a.name, REPO, move=a.move), True)
    elif a.caction == "stats":
        _p(capture.cmd_stats(REPO), True)
    elif a.caction == "list":
        _p(capture.cmd_list(parse_addr(a.addr), REPO), True)
    elif a.caction == "derive":
        _p(capture.cmd_derive(a.sessions or "", REPO, a.only), True)
    elif a.caction == "entries":
        _p(capture.cmd_entries(a.sessions or "", REPO, a.only), True)
    elif a.caction == "states":
        _p(capture.cmd_states(REPO, a.min), True)


def cmd_runtime(a):
    from . import runtime
    runtime.main(a)


def build_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(prog="gp4re", description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--agent", help="agent id (default: $GP4RE_AGENT or 'lead')")
    sub = p.add_subparsers(dest="cmd", required=True)

    s = sub.add_parser("analyze", help="(lead) fingerprint + discover functions + classify + load the ledger")
    s.add_argument("--exe"); s.add_argument("--fpucw", help="x87 control word for the oracle, e.g. 007f")
    s.add_argument("--allow-other-exe", action="store_true", help="analyse a build other than the pinned one")
    s.set_defaults(fn=cmd_analyze)
    s = sub.add_parser("status"); s.add_argument("--json", action="store_true"); s.set_defaults(fn=cmd_status)
    sub.add_parser("doctor").set_defaults(fn=cmd_doctor)

    w = sub.add_parser("work", help="the per-function loop").add_subparsers(dest="wcmd", required=True)
    s = w.add_parser("claim")
    s.add_argument("--count", type=int, default=1); s.add_argument("--min-size", type=int)
    s.add_argument("--max-size", type=int); s.add_argument("--track", choices=["asm", "c"])
    s.add_argument("--region"); s.add_argument("--goal"); s.add_argument("--addr")
    s.add_argument("--tag", help="only functions tagged e.g. physics, car, ai, track")
    s.add_argument("--cluster", help="only the methods of this vtable's class cluster (gp4re/clusters.py)")
    s.add_argument("--callees-done", action="store_true",
                   help="big lane: only functions whose callees are all accepted or excluded")
    s.add_argument("--capture-first", action="store_true",
                   help="big lane: functions with captured states first, then those capture sites reach")
    s.add_argument("--unblock-first", action="store_true",
                   help="ready functions first, then those that the most unfinished functions wait on")
    s.add_argument("--context", action="store_true", help="print each claimed function's context packet")
    s.add_argument("--peek", action="store_true",
                   help="print how many functions the filters would claim, without claiming them")
    s.set_defaults(fn=cmd_claim)
    s = w.add_parser("show"); s.add_argument("addr"); s.add_argument("--asm", action="store_true"); s.set_defaults(fn=cmd_show)
    s = w.add_parser("try"); s.add_argument("addr"); s.add_argument("file")
    s.add_argument("--replay", default="")   # [capture-replay patch]
    s.add_argument("--rerun", action="store_true", help="lead only: re-verify an unchanged file")
    s.add_argument("--cap", type=int, default=work.DEFAULT_CAP); s.add_argument("--json", action="store_true")
    s.add_argument("--accept", action="store_true", help="commit it if it passes (no second verification)")
    s.set_defaults(fn=cmd_try)
    s = w.add_parser("probe", help="run only the original on the candidate's spec (validity, coverage)")
    s.add_argument("addr"); s.add_argument("file"); s.add_argument("--cases", type=int)
    s.add_argument("--replay", default="")   # [capture-replay patch]
    s.add_argument("--json", action="store_true"); s.set_defaults(fn=cmd_probe)
    s = w.add_parser("accept"); s.add_argument("addr"); s.add_argument("file"); s.add_argument("--json", action="store_true")
    s.set_defaults(fn=cmd_accept)
    s = w.add_parser("defer"); s.add_argument("addr"); s.add_argument("why"); s.add_argument("--needs")
    s.set_defaults(fn=cmd_defer)
    s = w.add_parser("release"); s.add_argument("addr"); s.add_argument("--note"); s.set_defaults(fn=cmd_release)
    s = w.add_parser("name"); s.add_argument("addr"); s.add_argument("name"); s.add_argument("--type")
    s.add_argument("--evidence", required=True); s.add_argument("--kind", default="func", choices=["func", "global", "type"])
    s.add_argument("--force", action="store_true", help="(lead) set as confirmed, resolving conflicts")
    s.set_defaults(fn=cmd_name)
    s = w.add_parser("exclude", help="(lead) addr or start-end"); s.add_argument("target"); s.add_argument("--why")
    s.add_argument("--kind"); s.set_defaults(fn=cmd_exclude)
    s = w.add_parser("include", help="(lead) addr or start-end"); s.add_argument("target")
    s.set_defaults(fn=lambda a: cmd_exclude(a, include=True))
    s = w.add_parser("requeue", help="(lead) deferred/accepted -> todo"); s.add_argument("addrs", nargs="+")
    s.add_argument("--priority", type=int, default=1)
    s.add_argument("--note", help="why it is back in the queue (kept in the ledger's why)")
    s.set_defaults(fn=cmd_requeue)
    s = w.add_parser("sweep", help="(lead) batch report"); s.add_argument("--hours", type=float, default=6)
    s.set_defaults(fn=cmd_sweep)

    s = sub.add_parser("names", help="(lead) naming pass"); s.add_argument("action", choices=["conflicts", "list"])
    s.set_defaults(fn=cmd_names)
    s = sub.add_parser("goal", help="(lead) scope the queue")
    s.add_argument("action", choices=["list", "set", "clear", "closure", "import", "region", "fence"])
    s.add_argument("name", nargs="?"); s.add_argument("arg", nargs="?"); s.add_argument("--depth", type=int, default=6)
    s.set_defaults(fn=cmd_goal)
    s = sub.add_parser("asm"); s.add_argument("addr"); s.set_defaults(fn=cmd_asm)
    s = sub.add_parser("xref"); s.add_argument("addr"); s.set_defaults(fn=cmd_xref)
    s = sub.add_parser("find", help="search strings and names"); s.add_argument("pattern"); s.set_defaults(fn=cmd_find)
    s = sub.add_parser("verify", help="run the gates without recording an attempt")
    s.add_argument("addr"); s.add_argument("--file"); s.add_argument("--cases", type=int)
    s.add_argument("--replay", default="")   # [capture-replay patch]
    s.add_argument("--json", action="store_true"); s.set_defaults(fn=cmd_verify)
    sub.add_parser("export", help="(lead) write progress/ snapshots").set_defaults(fn=cmd_export)
    s = sub.add_parser("regress", help="re-verify every accepted function")
    s.add_argument("--cases", type=int, default=100)
    s.add_argument("--jobs", type=int, help="worker processes (default: CPUs - 2)")
    s.add_argument("--addr", nargs="*", help="only these accepted functions (hex)")
    s.add_argument("--changed", action="store_true",
                   help="only functions whose dependency fingerprint changed since their last regress")
    s.set_defaults(fn=cmd_regress)
    s = sub.add_parser("liveness", help="caller liveness (C6): what callers read after each function returns")
    s.add_argument("addrs", nargs="*"); s.add_argument("--rebuild", action="store_true")
    s.set_defaults(fn=cmd_liveness)
    s = sub.add_parser("fpucw", help="(lead) set the oracle's x87 control word"); s.add_argument("value")
    s.set_defaults(fn=cmd_fpucw)
    s = sub.add_parser("ghidra", help="(lead) optional Ghidra pseudocode export/import")
    s.add_argument("action", choices=["analyze", "functions", "export", "import"]); s.add_argument("--limit", type=int)
    s.set_defaults(fn=cmd_ghidra)
    s = sub.add_parser("capture", help="import/inspect in-game capture sessions (T1r replay)")   # [capture-replay patch]
    csub = s.add_subparsers(dest="caction", required=True)
    ci = csub.add_parser("import"); ci.add_argument("src"); ci.add_argument("--session", dest="name")
    ci.add_argument("--move", action="store_true", help="move the files instead of copying them (saves disk)")
    csub.add_parser("stats")
    cl = csub.add_parser("list"); cl.add_argument("addr")
    cd = csub.add_parser("derive", help="entry states of every function a captured one calls (derived.json)")
    cd.add_argument("sessions", nargs="?", help="s1+s2 (default: every session)")
    cd.add_argument("--only", help="comma-separated parent functions to run")
    ce = csub.add_parser("entries", help="which functions each snapshot's run enters (entries.json): replays skip the rest")
    ce.add_argument("sessions", nargs="?", help="s1+s2 (default: every session)")
    ce.add_argument("--only", help="comma-separated parent functions to run")
    cs = csub.add_parser("states", help="todo/deferred functions by number of real entry states")
    cs.add_argument("--min", type=int, default=8)
    s.set_defaults(fn=cmd_capture)
    s = sub.add_parser("runtime", help="(lead) prepare/run the in-game T2 harness")
    s.add_argument("action", choices=["prepare", "install", "uninstall", "coverage-import", "launch", "preflight", "verify"])
    s.add_argument("arg", nargs="?", help="preflight/verify: the At-the-PC step (smoke, m3-off, m3-on, capture, d3d or 2-6)")
    s.add_argument("--hooks", choices=["on", "off"], help="install: every reconstruction hooked or listed off "
                   "(overrides GP4RE_HOOKS; `set` in PowerShell does not set an environment variable)")
    s.add_argument("--step", help="launch: run the preflight for this step after the sound setting and refuse to launch on a FAIL")
    snd = s.add_mutually_exclusive_group()
    snd.add_argument("--no-sound", dest="sound", action="store_false", default=None,
                     help="launch: the hook gives GP4 no DirectSound device ([runtime] no_sound=1; capture runs)")
    snd.add_argument("--sound", dest="sound", action="store_true", help="launch: sound on ([runtime] no_sound=0)")
    pin = s.add_mutually_exclusive_group()
    pin.add_argument("--pin-seed", dest="pin", action="store_true", default=None,
                     help="preflight/launch: pin the race-sim random generators at every session start "
                          "([determinism] pin_seed=1; M3)")
    pin.add_argument("--free-seed", dest="pin", action="store_false",
                     help="preflight/launch: leave them as the game runs them ([determinism] pin_seed=0)")
    s.set_defaults(fn=cmd_runtime)
    return p


def main(argv=None):
    a = build_parser().parse_args(argv)
    a.fn(a)
