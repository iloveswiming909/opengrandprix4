"""The work ledger: the per-function loop shared by workers and the lead.

Worker loop (see .claude/agents/gp4-worker.md and prompts/modules/):
    claim -> show (context packet + protocol modules) -> write build/scratch/<ADDR>/cand.cpp
    -> try (archives it as the next vN.cpp) -> accept | defer

Lead tools: status, sweep, requeue, exclude/include, names conflicts/set, goals, export.
Every command prints compact text for agents; ``--json`` prints machine-readable output.
"""
from __future__ import annotations

import collections
import hashlib
import json
import os
import re
import shutil
import time
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

from . import db as dbm
from . import verify
from .analyze import Analyzer
from .config import queue as queue_cfg
from .paths import REPO, progress_dir
from .spec import parse as parse_spec

DEFAULT_CAP = 8
SCRATCH = REPO / "build" / "scratch"
CAND = "cand.cpp"          # the one file a worker writes; `work try` archives each one as vN.cpp
DONE = dbm.DONE_STATES


def agent_id(args) -> str:
    return getattr(args, "agent", None) or os.environ.get("GP4RE_AGENT") or "lead"


def parse_addr(s: str) -> int:
    return int(s, 16) if not s.lower().startswith("0x") else int(s, 0)


def hx(a: int) -> str:
    return f"0x{a:08x}"


# ===================================================================== fence
def fenced_regions(con) -> list[str]:
    """Region labels (prefixes) this machine must not touch: meta 'fence', comma-separated
    (`gp4re goal fence R5-cpp-mixed`; `gp4re goal fence` clears it; both are logged as `fence`
    events). Used for the R5 split of 2026-12-07; cleared 2026-12-09 when the 2026-12-08 plan made
    the desktop's ledger the single one. Kept for any future region split."""
    return [x.strip() for x in (dbm.meta_get(con, "fence") or "").split(",") if x.strip()]


def fence_problem(con, lo: int, hi: int | None = None) -> str | None:
    """Why [lo, hi) may not be touched here, or None. Uses the regions table, so it also covers
    addresses that are not function starts (globals, types)."""
    fence = fenced_regions(con)
    if not fence:
        return None
    hi = lo + 1 if hi is None else hi
    for (label,) in con.execute("SELECT label FROM regions WHERE start < ? AND end_addr > ?", (hi, lo)):
        if any(label.startswith(f) for f in fence):
            return f"{lo:#010x} is in fenced region {label} (owned by the other machine; meta 'fence')"
    return None


# ===================================================================== claim
def _claim_ranked(con, min_size: int | None = None, max_size: int | None = None,
                  track: str | None = None, region: str | None = None, goal: str | None = None,
                  addr: int | None = None, tag: str | None = None, cluster: int | None = None,
                  callees_done: bool = False, capture_first: bool = False,
                  unblock_first: bool = False) -> tuple[list[dict], float]:
    """The candidate order a claim would use, plus the timestamp its lease checks use."""
    now = time.time()
    goal = goal if goal is not None else dbm.meta_get(con, "active_goal")
    where = ["(l.state='todo' OR (l.state='claimed' AND l.lease_until < :now))", "f.kind='game'"]
    p = {"now": now}
    if addr is not None:
        where = ["l.addr=:addr", "(l.state IN ('todo','deferred') OR (l.state='claimed' AND l.lease_until < :now))"]
        p["addr"] = addr
    if min_size is not None:
        where.append("f.size >= :mn"); p["mn"] = min_size
    if max_size is not None:
        where.append("f.size <= :mx"); p["mx"] = max_size
    if track:
        where.append("l.track = :tr"); p["tr"] = track
    if region:
        where.append("f.region LIKE :rg"); p["rg"] = region + "%"
    if tag:
        where.append("(',' || f.tags || ',') LIKE :tag"); p["tag"] = f"%,{tag},%"
    if goal and addr is None and cluster is None:     # a cluster is claimed whole, whatever the goal
        where.append("l.addr IN (SELECT addr FROM goals WHERE goal=:goal)"); p["goal"] = goal
    for k, f in enumerate(fenced_regions(con)):   # applies to --addr claims too
        where.append(f"COALESCE(f.region, '') NOT LIKE :fence{k}"); p[f"fence{k}"] = f + "%"
    if cluster is not None:
        from . import clusters as _cl
        mem = _cl.build(con)["members"].get(cluster, [])
        where.append(f"l.addr IN ({','.join(str(int(m)) for m in mem) or 'NULL'})")
    sql = f"""
      SELECT l.addr, l.priority, f.size,
        (SELECT COUNT(*) FROM edges e JOIN ledger c ON c.addr=e.dst
          WHERE e.src=l.addr AND c.state NOT IN ('accepted','accepted-runtime','excluded')) AS pending
      FROM ledger l JOIN functions f ON f.addr=l.addr
      WHERE {' AND '.join(where)}"""
    from . import clusters as _cl                  # twins, class clusters, then the rest (phase 3)
    ranked = _cl.order(con, [dict(r) for r in con.execute(sql, p)])
    if callees_done:     # big lane (N1): the packet carries callee contracts, not bodies
        ranked = [r for r in ranked if not r["pending"]]
    if capture_first:    # big lane (N1): captured functions, then what capture sites reach
        rank = capture_reach_rank(con)
        ranked = sorted(ranked, key=lambda r: rank.get(r["addr"], 2))   # stable: keeps cluster order
    if unblock_first:    # lane B's not-ready bands: the callees that hold the most waiting functions first
        w = waiters(con)
        ranked = sorted(ranked, key=lambda r: (r["pending"] > 0, -w.get(r["addr"], 0), r["pending"]))
    return ranked, now


def waiters(con) -> dict[int, int]:
    """For each unfinished function, how many other unfinished functions reach it through unfinished
    callers (reverse call graph over todo/claimed/deferred/orphaned). A todo callee with many waiters
    is the one whose accept (or whose input layout, which its accept settles) unblocks the most
    functions: wave l found every function of 256 bytes or less waiting on an unaccepted callee
    (`work claim --max-size 256 --callees-done --peek`: 0)."""
    open_ = {r[0] for r in con.execute(
        "SELECT addr FROM ledger WHERE state NOT IN ('accepted','accepted-runtime','excluded')")}
    callers: dict[int, list[int]] = {}
    for src, dst in con.execute("SELECT src, dst FROM edges"):
        if src in open_ and dst in open_ and src != dst:
            callers.setdefault(dst, []).append(src)
    out: dict[int, int] = {}
    for a in callers:
        seen, stack = {a}, [a]
        while stack:
            for c in callers.get(stack.pop(), ()):
                if c not in seen:
                    seen.add(c)
                    stack.append(c)
        out[a] = len(seen) - 1
    return out


def _claimable(st, now: float) -> bool:
    return not (st["state"] in DONE or (st["state"] == "claimed" and (st["lease_until"] or 0) >= now))


def claim(con, agent: str, count: int = 1, min_size: int | None = None, max_size: int | None = None,
          track: str | None = None, region: str | None = None, goal: str | None = None,
          addr: int | None = None, tag: str | None = None, cluster: int | None = None,
          callees_done: bool = False, capture_first: bool = False, unblock_first: bool = False) -> list[int]:
    ranked, now = _claim_ranked(con, min_size, max_size, track, region, goal, addr, tag, cluster,
                                callees_done, capture_first, unblock_first)
    got = []
    with dbm.tx(con):
        for a in [r["addr"] for r in ranked]:
            if len(got) >= count:
                break
            # re-check under the lock (Thief3 lesson: never hand out a just-accepted function)
            st = con.execute("SELECT state, owner, lease_until FROM ledger WHERE addr=?", (a,)).fetchone()
            if not _claimable(st, now):
                continue
            con.execute("UPDATE ledger SET state='claimed', owner=?, lease_until=?, updated=? WHERE addr=?",
                        (agent, now + int(queue_cfg("lease_hours") * 3600), now, a))
            dbm.log_event(con, a, agent, "claim")
            got.append(a)
    return got


def peek(con, count: int = 1, min_size: int | None = None, max_size: int | None = None,
         track: str | None = None, region: str | None = None, goal: str | None = None,
         addr: int | None = None, tag: str | None = None, cluster: int | None = None,
         callees_done: bool = False, capture_first: bool = False, unblock_first: bool = False) -> list[int]:
    """The addresses ``claim`` would hand out now, without taking leases or writing events.

    This is necessarily a point-in-time answer: another worker can claim one of the rows between the
    peek and a real claim. The lane-B driver uses only empty/non-empty, for which that race is harmless.
    """
    ranked, now = _claim_ranked(con, min_size, max_size, track, region, goal, addr, tag, cluster,
                                callees_done, capture_first, unblock_first)
    got = []
    for a in [r["addr"] for r in ranked]:
        if len(got) >= count:
            break
        st = con.execute("SELECT state, owner, lease_until FROM ledger WHERE addr=?", (a,)).fetchone()
        if _claimable(st, now):
            got.append(a)
    return got


_REACH: dict[int, int] | None = None


def capture_reach_rank(con) -> dict[int, int]:
    """0 = the function has captured states of its own (build/captures/*/<addr>_*.cap),
    1 = a capture-site function reaches it in the call graph, absent = neither."""
    global _REACH
    if _REACH is not None:
        return _REACH
    from .paths import REPO
    rank: dict[int, int] = {}
    sites: set[int] = set()
    for sj in (REPO / "build" / "captures").glob("*/session.json"):
        try:
            sites |= {int(x, 16) if isinstance(x, str) else int(x) for x in json.loads(sj.read_text()).get("functions", [])}
        except (ValueError, OSError):
            continue
        for cap in sj.parent.glob("*.cap"):
            try:
                rank[int(cap.name.split("_")[0], 16)] = 0
            except ValueError:
                pass
    graph: dict[int, list[int]] = {}
    for src, dst in con.execute("SELECT src, dst FROM edges"):
        graph.setdefault(src, []).append(dst)
    seen, todo = set(sites), list(sites)
    while todo:
        for nxt in graph.get(todo.pop(), ()):
            if nxt not in seen:
                seen.add(nxt)
                todo.append(nxt)
    for a in seen:
        rank.setdefault(a, 1)
    _REACH = rank
    return rank


def release(con, addr: int, agent: str, note: str | None = None) -> None:
    with dbm.tx(con):
        con.execute("UPDATE ledger SET state='todo', owner=NULL, lease_until=NULL, updated=? "
                    "WHERE addr=? AND state='claimed'", (time.time(), addr))
        dbm.log_event(con, addr, agent, "release", note)


# ===================================================================== context packet
_md = Cs(CS_ARCH_X86, CS_MODE_32)


def _analyzer(con, b) -> Analyzer:
    a = Analyzer(b, log=lambda *x: None)
    a.starts = {r[0] for r in con.execute("SELECT addr FROM functions WHERE kind!='data'")}
    return a


def listing(con, b, addr: int, limit: int | None = None) -> list[str]:
    a = _analyzer(con, b)
    f = a.explore(addr)
    names = {}

    def nm(x):
        if x not in names:
            names[x] = dbm.name_of(con, x)
        return names[x]

    out = []
    for i, va in enumerate(sorted(f.insns)):
        if limit and i >= limit:
            out.append(f"  ... {len(f.insns) - limit} more instructions (use --asm for all)")
            break
        ins = f.insns[va]
        note = []
        for tok in re.findall(r"0x[0-9a-f]+", ins.ops):
            v = int(tok, 16)
            if v in b.imports:
                note.append(b.imports[v])
            elif a.in_text(v) and v in a.starts:
                st = con.execute("SELECT state FROM ledger WHERE addr=?", (v,)).fetchone()
                note.append(f"{nm(v)}" + (f" [{st['state']}]" if st else ""))
            elif b.in_image(v) and not a.in_text(v):
                s = b.cstring(v)
                note.append(f'"{s[:60]}"' if s else nm(v))
        out.append(f"  {va:08x}  {ins.mn} {ins.ops}" + (f"    ; {', '.join(note)}" if note else ""))
    return out


def suggest_spec(f, ret_hint: str = "i32") -> str:
    regs = [r for r in (f["regs_in"] or "").split(",") if r]
    bases = json.loads(f["reg_bases"] or "{}")
    if f["style"] == "asm-like":
        args = []
        for r in regs:
            if r in bases:
                args.append(f"{r}:ptr[{hex(min(max(bases[r], 0x40), 0x4000))}]:bytes")
            else:
                args.append(f"{r}:u32")
        if f["fpu_in"]:
            args.append("st0:f64")
        return f"regs({', '.join(args)}) -> (<outputs: registers/st/cf/zf the callers consume>)"
    n = f["args_est"] or ((f["ret_pop"] or 0) // 4)
    conv = {"thiscall": "thiscall", "fastcall": "fastcall"}.get(f["style"]) or \
        ("stdcall" if (f["ret_pop"] or 0) > 0 else "cdecl")
    args = ["ptr[0x100]:bytes"] if conv == "thiscall" else []
    if conv == "thiscall" and f["ret_pop"]:
        n = f["ret_pop"] // 4
    args += ["i32"] * n
    return f"{conv}({', '.join(args)}) -> {ret_hint}"


def call_sites(con, b, callee: int, limit: int = 3) -> list[str]:
    out = []
    callers = [r[0] for r in con.execute("SELECT src FROM edges WHERE dst=? LIMIT ?", (callee, limit))]
    a = _analyzer(con, b)
    for c in callers:
        f = a.explore(c)
        ins = [f.insns[v] for v in sorted(f.insns)]
        for k, i in enumerate(ins):
            if i.mn in ("call", "jmp") and i.ops == hex(callee):
                lo, hi = max(0, k - 4), min(len(ins), k + 7)
                out.append(f"  in {dbm.name_of(con, c)} ({hx(c)}):")
                out += [f"    {'>' if j == k else ' '} {ins[j].va:08x}  {ins[j].mn} {ins[j].ops}" for j in range(lo, hi)]
                break
    return out


MODULES = REPO / "prompts" / "modules"
_DX = re.compile(r"(?i)d3d|dinput|dsound|directinput|directsound")


def modelled_callees(con, addr: int) -> list[int]:
    """The callees with a contract in specs/callee_models.json that this function's call tree reaches
    first: the ones its spec should name in model=."""
    try:
        from .calleemodel import FILE
        known = {int(a, 16) for a in json.loads(FILE.read_text(encoding="utf-8"))["callees"]}
    except (OSError, ValueError, KeyError):
        return []
    seen, todo, hit = {addr}, [addr], set()
    while todo:
        for (d,) in con.execute("SELECT dst FROM edges WHERE src=?", (todo.pop(),)):
            if d in known:
                hit.add(d)
            elif d not in seen:
                seen.add(d)
                todo.append(d)
    return sorted(hit - {addr})


def modules_for(con, f) -> list[str]:
    """The protocol modules (prompts/modules/<name>.md) a function needs, from its traits. The
    worker core (.claude/agents/gp4-worker.md) covers everything else."""
    addr, region = f["addr"], f["region"] or ""
    l = con.execute("SELECT track FROM ledger WHERE addr=?", (addr,)).fetchone()
    regs_in = [x for x in (f["regs_in"] or "").split(",") if x]
    imps = [r[0] for r in con.execute("SELECT import FROM func_imports WHERE addr=?", (addr,))]
    has_globals = con.execute("SELECT 1 FROM func_globals WHERE addr=? LIMIT 1", (addr,)).fetchone()
    has_jt = con.execute("SELECT 1 FROM jtables WHERE addr=? LIMIT 1", (addr,)).fetchone()
    out = []
    if (l and l["track"] == "asm") or f["style"] == "asm-like" or f["flags_in"] or f["fpu_in"] \
            or any(r != "ecx" for r in regs_in):
        out.append("regs")
    if f["x87"] or f["fpu_in"]:
        out.append("x87")
    if any(not _DX.search(i) for i in imps):
        out.append("win32")
    if f["indirect_calls"] or any(_DX.search(i) for i in imps):
        out.append("com")
    if has_globals or regs_in or f["style"] == "thiscall" or (f["args_est"] or 0) > 0:
        out.append("specs")
    if region.startswith("R1"):
        out.append("sim")
    if f["style"] == "thiscall" or region.startswith(("R2", "R5")):
        out.append("cpp")
    if modelled_callees(con, addr):
        out.append("models")
    if region.startswith("R3") or has_jt:
        out.append("r3")
    if region.startswith("R5"):
        out.append("r5")
    try:
        from . import readability
        if readability.tied_types(con, addr):
            out.append("types")
    except Exception:
        pass
    return out


_IMPL_SPEC = re.compile(r'GP4_IMPL\(\s*0x[0-9a-fA-F]+\s*,\s*(\w+)\s*,\s*((?:"(?:[^"\\]|\\.)*"\s*)+)')


MODULES_TTL = 6 * 3600


def modules_shown(con, agent: str, seen: set | None = None) -> set:
    """Protocol modules already printed to this worker (phase 4 token trim: a worker reads each module
    once per session, not once per packet). Named workers only (GP4RE_AGENT / --agent; not the lead),
    forgotten after six hours. With `seen`, records it and returns it."""
    import time as _t
    if agent == "lead":
        return set() if seen is None else seen
    key = f"modules_shown:{agent}"
    if seen is None:
        v = dbm.meta_get(con, key) or {}
        return set(v.get("m", [])) if _t.time() - v.get("t", 0) < MODULES_TTL else set()
    with dbm.tx(con):
        dbm.meta_set(con, key, {"t": _t.time(), "m": sorted(seen)})
    return seen


def callee_lines(con, xs: list[int]) -> list[str]:
    """One line per callee: address, name, state and its contract - the accepted GP4_IMPL spec, or
    for an unreconstructed callee its entry registers, flags, stack pops and suggested spec."""
    out = []
    for x in xs:
        st = con.execute("SELECT state, src FROM ledger WHERE addr=?", (x,)).fetchone()
        fx = con.execute("SELECT * FROM functions WHERE addr=?", (x,)).fetchone()
        head = f"{hx(x)} {dbm.name_of(con, x)} [{st['state'] if st else '?'}]"
        spec = ""
        if st and st["state"] in ("accepted", "accepted-runtime") and st["src"] and (REPO / st["src"]).exists():
            m = _IMPL_SPEC.search((REPO / st["src"]).read_text(errors="replace"))
            if m:
                spec = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(2)))
                spec = re.sub(r"\s+", " ", spec.split(";")[0])
        if not spec and fx:
            bits = [f"in {fx['regs_in']}"] if fx["regs_in"] else []
            if fx["flags_in"]:
                bits.append("reads flags")
            if fx["ret_pop"]:
                bits.append(f"ret {fx['ret_pop']}")
            spec = "; ".join(bits + [f"suggested {suggest_spec(fx)}"])
        out.append(f"{head} {spec[:220]}")
    return out


_FIELD = re.compile(r"^\s+(?!//)(.+?;)\s*//\s*0x([0-9a-fA-F]+)\b\s*(\w*)")


def type_slice(b, lo: int, hi: int, t: str) -> list[str]:
    """The declarations of shared type t (and its bases) at offsets [reg + disp] operands of the
    function [lo, hi) touch, with their status word; evidence comments and untouched fields left out."""
    import capstone
    from capstone import x86_const as X
    from . import readability
    from .layout_gen import parse_structs
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    disps = set()
    for i in md.disasm(b.read(lo, hi - lo), lo):
        for o in i.operands:
            if o.type == X.X86_OP_MEM and o.mem.base not in (0, X.X86_REG_ESP) and 0 <= o.mem.disp < 0x10000:
                disps.add(o.mem.disp)
    disps.add(0)                                     # the vtable / first field
    known = {}
    files = {}
    for h in sorted(readability.TYPES_DIR.glob("*.h")):
        st = parse_structs(h.read_text(encoding="utf-8"))
        known.update(st)
        for n in st:
            files[n] = h
    out, name = [], t
    while name in files:
        text = files[name].read_text(encoding="utf-8")
        m = re.search(r"struct\s+" + re.escape(name) + r"\b[^{;]*\{(.*?)^\};", text, re.S | re.M)
        rows = []
        for line in (m.group(1) if m else "").splitlines():
            fm = _FIELD.match(line)
            if fm:
                rows.append((int(fm.group(2), 16), fm.group(1).strip(), fm.group(3)))
        rows.sort()
        for k, (off, decl, status) in enumerate(rows):
            end = rows[k + 1][0] if k + 1 < len(rows) else off + 8
            if status == "unknown" or decl.startswith("uint8_t pad_"):
                continue
            if any(off <= d < end for d in disps):
                out.append(f"  +0x{off:03x} {decl}" + (f"  // {status}" if status else "") +
                           (f"  ({name})" if name != t else ""))
        name = known.get(name, {}).get("base")
    return out


COMMUNITY_NOTES = REPO / "analysis" / "gp4decomp" / "notes.jsonl"   # tools/import_gp4decomp.py writes it
_community: dict | None = None


def community_note(addr: int, path: Path | None = None) -> dict | None:
    """gp4-decomp's behaviour note for addr (deoka31, MIT), loaded once per process; None without the file."""
    global _community
    if path is not None or _community is None:
        notes = {}
        src = path or COMMUNITY_NOTES
        if src.exists():
            for line in src.read_text(encoding="utf-8").splitlines():
                try:
                    d = json.loads(line)
                    notes[int(d["addr"], 16)] = d
                except (ValueError, KeyError, TypeError):
                    continue
        if path is not None:
            return notes.get(addr)
        _community = notes
    return _community.get(addr)


def community_lines(note: dict | None) -> list[str]:
    if not note or not (note.get("text") or "").strip():
        return []
    conf = f", [{note['conf']} %]" if note.get("conf") is not None else ""
    text = note["text"].strip()[:1200]
    return [f"   community note (gp4-decomp by deoka31, MIT{conf}; a lead, not evidence of behaviour):"] + \
        [f"     {t}" for t in text.splitlines()]


def packet(con, addr: int, full_asm: bool = False, seen: set | None = None) -> str:
    """seen: module names already printed by this command (claim --context prints several
    packets; each module appears once)."""
    b = verify.gp4_binary()
    f = con.execute("SELECT * FROM functions WHERE addr=?", (addr,)).fetchone()
    if not f:
        return f"{hx(addr)}: not a known function start"
    l = con.execute("SELECT * FROM ledger WHERE addr=?", (addr,)).fetchone()
    L = []
    L.append(f"== {hx(addr)} {dbm.name_of(con, addr)}  size={f['size']} insns={f['n_insn']} branches={f['n_cond']} "
             f"x87={f['x87']}  track={l['track']} style={f['style']} region={f['region']} kind={f['kind']} "
             f"state={l['state']} attempts={l['attempts']}" + (f" tags={f['tags']}" if f["tags"] else ""))
    nm = con.execute("SELECT name, conf FROM names WHERE addr=?", (addr,)).fetchone()
    if nm and nm["name"] and not nm["name"].startswith("FUN_"):
        L.append(f"   name: {nm['name']} ({nm['conf']}) - the GP4_IMPL name to use")
    L.extend(community_lines(community_note(addr)))
    ins = []
    if f["regs_in"]:
        ins.append(f"registers consumed on entry: {f['regs_in']}")
    try:                                   # caller liveness (C6): the outputs the emu gate compares
        from . import liveness as _L
        o = _L.outputs(addr)
        if o.known:
            scratch = _L.names(o.direct & (_L.SCRATCH | _L.ALL_FLAGS))
            ins.append("callers read after the call: " + (", ".join(scratch) or "no scratch register or flag")
                       + (" (some callers unknown: the convention's full set applies)" if o.unknown else "")
                       + ("; the original keeps " + ", ".join(_L.names(o.preserved)) + " (the hook restores it)"
                          if o.preserved & o.direct else ""))
    except Exception:
        pass
    if f["flags_in"]:
        ins.append("reads EFLAGS set by the caller")
    if f["fpu_in"]:
        ins.append("consumes values already on the x87 stack")
    if f["has_frame"]:
        ins.append(f"ebp frame, ~{f['args_est']} stack args")
    if f["ret_pop"]:
        ins.append(f"ret {f['ret_pop']} (callee pops {f['ret_pop'] // 4} dwords)")
    if ins:
        L.append("   " + "; ".join(ins))
    L.append(f"   suggested spec: {suggest_spec(f)}")
    try:
        from . import suggest as _sg
        L += _sg.packet_lines(con, b, addr)
    except Exception as e:                       # a suggestion never breaks the packet
        L.append(f"   (domain suggestions unavailable: {type(e).__name__}: {e})")
    nm = con.execute("SELECT * FROM names WHERE addr=?", (addr,)).fetchone()
    if nm:
        L.append(f"   name: {nm['name']} {nm['type'] or ''} ({nm['conf']}, {nm['source']}: {nm['evidence'] or ''})")
    xs = [r["a"] for r in con.execute("SELECT src AS a FROM edges WHERE dst=? LIMIT 12", (addr,))]
    if xs:
        L.append(f"   callers ({len(xs)}): " + ", ".join(f"{hx(x)} {dbm.name_of(con, x)}" for x in xs))
    xs = [r["a"] for r in con.execute("SELECT DISTINCT dst AS a FROM edges WHERE src=? ORDER BY dst", (addr,))]
    if xs:
        # phase 4 token trim: each callee's contract, so a worker need not `work show` its callees
        L.append(f"   callees ({len(xs)}; call each through its original address with this contract):")
        L += [f"     {line}" for line in callee_lines(con, xs)]
    imps = [r[0] for r in con.execute("SELECT import FROM func_imports WHERE addr=?", (addr,))]
    if imps:
        slots = {v: k for k, v in b.imports.items()}
        L.append("   imports (call through GP4_IAT(type, slot)): " +
                 ", ".join(f"{i} @{slots.get(i, 0):#x}" for i in imps))
    gl = [r[0] for r in con.execute("SELECT gaddr FROM func_globals WHERE addr=? ORDER BY gaddr", (addr,))]
    if gl:
        parts = []
        for g in gl[:40]:
            s = b.cstring(g)
            parts.append(f'{hx(g)} "{s[:50]}"' if s else f"{hx(g)} {dbm.name_of(con, g)}")
        L.append(f"   globals ({len(gl)}): " + ", ".join(parts))
    twins = [r[0] for r in con.execute("SELECT addr FROM functions WHERE norm_hash=? AND addr!=? LIMIT 8",
                                       (f["norm_hash"], addr))]
    if twins:
        tw = []
        for t in twins:
            st = con.execute("SELECT state, src FROM ledger WHERE addr=?", (t,)).fetchone()
            tw.append(f"{hx(t)} [{st['state']}{' ' + st['src'] if st['src'] else ''}]")
        L.append("   byte-identical twins (modulo addresses): " + ", ".join(tw))
    if l["why"]:
        L.append(f"   previous deferral: {l['why']}" + (f" | needs: {l['needs']}" if l["needs"] else ""))
    prior = list(con.execute("SELECT * FROM attempts WHERE addr=? ORDER BY id DESC LIMIT 3", (addr,)))
    for a in prior:
        s = json.loads(a["summary"] or "{}")
        L.append(f"   attempt by {a['agent']} ({a['file']}): {a['verdict']} {s.get('why', '')[:200]}")
    slot_evidence = " ".join([l["why"] or "", l["needs"] or ""] +
                             [(json.loads(a["summary"] or "{}").get("why", "") if (a["summary"] or "").startswith("{") else a["summary"] or "")
                              for a in prior])
    if "caller-owned" in slot_evidence or "entry-esp arg" in slot_evidence or "arg slots" in slot_evidence:
        L.append("   harness note: the regs adapter accepts any number of argN dwords. For wide/many-arg specs "
                 "declare the GP4_IMPL function void __cdecl Name(gp4::Regs* r) (no argN parameters), copy inputs "
                 "with GP4_REGS_ARG(n, type) or contiguous structs at GP4_REGS_ARG_SLOT(first), forward them to a "
                 "noinline body, and in the GP4_IMPL entry frame write caller-owned entry-ESP slots only with "
                 "GP4_WRITE_REGS_ARG(n, type, value). This keeps MSVC from reusing the compared slots as parameter scratch.")
    ps = con.execute("SELECT * FROM pseudocode WHERE addr=?", (addr,)).fetchone()
    if ps:
        L.append(f"--- {ps['tool']} pseudocode ({ps['signature']})")
        L += ["  " + x for x in ps["code"].splitlines()[:120]]
    if f["style"] == "asm-like":
        cs = call_sites(con, b, addr)
        if cs:
            L.append("--- call sites (what the caller does with the outputs)")
            L += cs
    L.append("--- disassembly")
    L += listing(con, b, addr, None if full_asm else 400)
    nb = con.execute("SELECT l.addr, l.src FROM ledger l JOIN functions f ON f.addr=l.addr WHERE f.region=? "
                     "AND l.state IN ('accepted','accepted-runtime') ORDER BY ABS(l.addr-?) LIMIT 1",
                     (f["region"], addr)).fetchone()
    if nb and nb["src"] and (REPO / nb["src"]).exists():
        src = (REPO / nb["src"]).read_text(errors="replace").splitlines()
        L.append(f"--- nearest accepted function in this region: {nb['src']}")
        L += ["  " + x for x in src[:45]]
    try:                                          # phase 3: the shared type and the name to use
        from . import readability
        for t in sorted(readability.tied_types(con, addr)):
            h = readability.adopted()[t]["header"]
            fields = type_slice(b, f["addr"], f["end_addr"], t)
            L.append(f"--- shared type: {t} (#include <gp4/types/{h}>; layout type_{t}): the {len(fields)} "
                     f"field(s) at offsets this function touches; open the header only for a field not listed")
            L += fields
    except Exception as e:
        L.append(f"--- shared types unavailable: {e}")
    seen = set() if seen is None else seen
    mods = modules_for(con, f)
    L.append("--- protocol modules for this function: " + (", ".join(mods) or "none (the core covers it)"))
    if "models" in mods:
        reach = modelled_callees(con, addr)
        if len(reach) <= 32:
            L.append("--- callees that cannot run in the emulator: add this to the spec: model=" +
                     "+".join(f"{a:#x}" for a in reach))
        state = REPO / "build" / "scratch" / f"{addr:08x}" / "state.cpp"
        if state.exists() and (spec := _IMPL_SPEC.search(state.read_text(encoding="utf-8", errors="replace"))):
            L.append(f"--- tested start state: the original runs with this spec (build/scratch/{addr:08x}/state.cpp); keep "
                     "it and add what the body needs: " + " ".join(spec[2].split()))
    for m in mods:
        if m in seen:
            L.append(f"--- protocol module: {m} (printed above)")
            continue
        seen.add(m)
        L.append(f"--- protocol module: {m}")
        L += (MODULES / f"{m}.md").read_text(encoding="utf-8").splitlines()
    return "\n".join(L)


# ===================================================================== try / accept / defer
def _cand_path(addr: int, file: str) -> Path:
    p = Path(file)
    return p if p.is_absolute() else (REPO / p)


def try_candidate(con, addr: int, file: str, agent: str, cap: int, record: bool = True,
                  rerun: bool = False) -> dict:
    """rerun (lead only): re-verify an unchanged file after a tooling/exemption/layout change."""
    cand = _cand_path(addr, file)
    if not cand.exists():
        return {"overall": "error", "why": f"{file} does not exist"}
    if rerun and agent != "lead":
        return {"overall": "refused", "why": "--rerun is for the lead (tooling or exemption changes)"}
    src_sha = hashlib.sha1(cand.read_bytes()).hexdigest()[:16]
    prev = con.execute("SELECT id, file FROM attempts WHERE addr=? AND src_sha=?", (addr, src_sha)).fetchone()
    if prev and record and not rerun:
        return {"overall": "refused", "why": f"byte-identical to an earlier attempt ({prev['file']}); change something"}
    archived = None
    if record and not rerun and cand.name == CAND:
        cand = archived = archive_candidate(cand)   # cand.cpp -> the next free vN.cpp, which is what is tried
    replay = verify._REPLAY_OVERRIDE             # the CLI's --replay sessions, recorded with the attempt
    fp = verify.fingerprint(cand, replay=replay)  # taken before the run: what this verdict is about
    res = verify.run(addr, candidate=cand, agent=agent)
    # lint (annotation/spec syntax), build and spec-parse failures are mechanical: they do not use
    # up the cap (prompts/worker.md promises spec slips are free; the laptop saw them counted)
    counted = not any(g["gate"] in ("lint", "build", "spec") and g["status"] == "fail" for g in res["gates"])
    res["why"] = _why(res)
    if record:
        n_prev = con.execute("SELECT COUNT(*) FROM attempts WHERE addr=? AND verdict!='build-failed'", (addr,)).fetchone()[0]
        res["attempt"] = n_prev + (1 if counted else 0)
        res["cap"] = cap
        same = None
        if res.get("code_sha"):
            same = con.execute("SELECT file FROM attempts WHERE addr=? AND code_sha=? ORDER BY id LIMIT 1",
                               (addr, res["code_sha"])).fetchone()
        if same:
            res["same_code_as"] = same["file"]
        verdict = res["overall"] if counted else "build-failed"
        with dbm.tx(con):
            con.execute("INSERT INTO attempts(addr, agent, ts, file, src_sha, code_sha, verdict, summary) "
                        "VALUES(?,?,?,?,?,?,?,?)",
                        (addr, agent, time.time(), _rel(cand), src_sha, res.get("code_sha"), verdict,
                         json.dumps({"why": res["why"], "gates": _brief(res), "fp": fp, "name": res.get("name"),
                                     **({"replay": replay} if replay else {})})))
            if counted:
                con.execute("UPDATE ledger SET attempts=attempts+1, updated=? WHERE addr=?", (time.time(), addr))
    if archived is not None:
        res["file"] = _rel(archived)
    return res


def archive_candidate(cand: Path) -> Path:
    """Copy a worker's build/scratch/<addr>/cand.cpp to the next free vN.cpp beside it (never
    overwriting one) and return that path. Workers always write cand.cpp; numbering is the tool's."""
    nums = [int(m.group(1)) for f in cand.parent.glob("v*.cpp") for m in [re.fullmatch(r"v(\d+)\.cpp", f.name)] if m]
    dest = cand.parent / f"v{max(nums, default=0) + 1}.cpp"
    shutil.copyfile(cand, dest)
    return dest


def accept(con, addr: int, file: str, agent: str) -> dict:
    """Commit a passing candidate. A passing try of these exact bytes whose fingerprint (gates,
    headers, runtime, specs, config) still matches is reused; anything else is verified again."""
    fp_ = fence_problem(con, addr)
    if fp_:
        return {"accepted": False, "addr": f"0x{addr:08x}", "overall": "refused", "why": fp_}
    cand = _cand_path(addr, file)
    if not cand.exists():
        return {"accepted": False, "overall": "error", "why": f"{file} does not exist"}
    src_sha = hashlib.sha1(cand.read_bytes()).hexdigest()[:16]
    # the NEWEST try of these bytes decides: a pass later contradicted (e.g. by a replay mismatch) is no pass
    prev = con.execute("SELECT verdict, summary, code_sha FROM attempts WHERE addr=? AND src_sha=? "
                       "AND verdict != 'build-failed' ORDER BY id DESC LIMIT 1", (addr, src_sha)).fetchone()
    s = json.loads(prev["summary"] or "{}") if prev else {}
    if prev and prev["verdict"] not in ("pass", "pass-pending-runtime"):
        return {"accepted": False, "addr": f"0x{addr:08x}", "overall": "refused",
                "why": f"the newest try of these bytes ended {prev['verdict']}: {s.get('why', '')}"}
    replay = s.get("replay", "")                # re-verify on the same replay sessions as that try
    if prev and s.get("fp") == verify.fingerprint(cand, replay=replay):
        res = {"addr": f"0x{addr:08x}", "overall": prev["verdict"], "gates": [], "brief": s["gates"],
               "name": s.get("name"), "reused": True, "code_sha": prev["code_sha"],
               **({"replay": replay} if replay else {})}
    else:
        res = verify.run(addr, candidate=cand, agent=agent, replay=replay)
        res["why"] = _why(res)
        if res["overall"] not in ("pass", "pass-pending-runtime"):
            return {"accepted": False, **res}
    return commit(con, addr, cand, res, agent)


def commit(con, addr: int, cand: Path, res: dict, agent: str, link: bool = True) -> dict:
    """Write src/ and the ledger for a verified pass (res: a passing verify.run result, or a reused
    one carrying 'brief'). The whole set must still link with the new source in it.

    link=False only for tools/equiv_accept.py, which links the whole batch once (every candidate of
    the batch swapped in) before it commits any of them."""
    fp_ = fence_problem(con, addr)
    if fp_:
        return {"accepted": False, "addr": f"0x{addr:08x}", "overall": "refused", "gates": [], "why": fp_}
    veto = replay_veto(con, addr, cand, res)
    if veto:
        return {"accepted": False, "addr": f"0x{addr:08x}", "overall": "refused", "gates": [], "why": veto}
    b = verify.full_link(REPO, addr, cand, agent) if link else {"status": "pass"}
    if b["status"] != "pass":
        return {"accepted": False, "addr": f"0x{addr:08x}", "overall": "fail", "gates": [b],
                "why": f"the whole reconstruction set no longer links with this source: {b.get('log', '')[-800:]}"}
    l = con.execute("SELECT track FROM ledger WHERE addr=?", (addr,)).fetchone()
    dest = REPO / "src" / "gp4" / l["track"] / f"{addr:08x}"[:4] / f"{addr:08x}.cpp"
    dest.parent.mkdir(parents=True, exist_ok=True)
    for old in verify.accepted_source(REPO, addr):  # one home per function (e.g. a track change)
        if old.resolve() != dest.resolve():
            old.unlink()
    shutil.copyfile(cand, dest)
    state = dbm.ACCEPTED if res["overall"] == "pass" else dbm.ACCEPTED_RT
    brief = dict(res.get("brief") or _brief(res))
    if res.get("replay"):
        brief["replay"] = res["replay"]          # regress and re-verifies repeat the same replay gates
    with dbm.tx(con):
        con.execute("UPDATE ledger SET state=?, owner=?, lease_until=NULL, src=?, best=?, why=NULL, needs=NULL, "
                    "updated=? WHERE addr=?",
                    (state, agent, _rel(dest), json.dumps(brief), time.time(), addr))
        if res.get("name") and not re.fullmatch(r"FUN_[0-9a-fA-F]{8}", res["name"]):
            _propose_name(con, addr, res["name"], None, agent, "name used by the accepted reconstruction", "func")
        dbm.log_event(con, addr, agent, "accept", {"state": state, "src": _rel(dest),
                                                   **({"reused_try": True} if res.get("reused") else {}),
                                                   **({"equiv_of": res["equiv_of"]} if res.get("equiv_of") else {})})
    return {"accepted": True, "state": state, "dest": _rel(dest), **res}


_REPLAY_SESSION = re.compile(r"replay case ([A-Za-z0-9_.-]+)/")


def replay_veto(con, addr: int, cand: Path, res: dict) -> str | None:
    """Why this pass may not be committed, or None. A real game state on which these bytes - or any
    source compiling to the same code - once MISMATCHED is a counterexample: a later pass counts only
    if it ran on that session too and under different tooling (a fixed oracle could explain a false
    mismatch). A pass that left the session out, or merely changed comments, does not."""
    src_sha = hashlib.sha1(cand.read_bytes()).hexdigest()[:16]
    code = res.get("code_sha")
    now = set(filter(None, (res.get("replay") or "").split("+")))
    fp_now = verify.fingerprint(cand, replay=res.get("replay") or "")
    rows = con.execute("SELECT id, file, summary FROM attempts WHERE addr=? AND (src_sha=? OR (code_sha IS NOT NULL "
                       "AND code_sha=?)) ORDER BY id", (addr, src_sha, code or "")).fetchall()
    for r in rows:
        try:
            s = json.loads(r["summary"] or "{}")
        except ValueError:
            continue
        text = " ".join([s.get("why") or "", str(((s.get("gates") or {}).get("emu") or {}).get("reason") or "")])
        hit = _REPLAY_SESSION.search(text)
        if not hit or "replay case" not in text:
            continue
        failed_on = {hit.group(1)} | set(filter(None, (s.get("replay") or "").split("+")))
        if not failed_on <= now:
            return (f"attempt {r['id']} ({r['file']}) of the same code mismatched on real states of session(s) "
                    f"{'+'.join(sorted(failed_on))}: try again with --replay {'+'.join(sorted(failed_on | now))}")
        if s.get("fp") == fp_now:
            return f"attempt {r['id']} ({r['file']}) mismatched under the same tooling and sessions: no pass to commit"
    return None


def defer(con, addr: int, agent: str, why: str, needs: str | None) -> str | None:
    """Move a function to deferred. Refuses to unset an accepted state: a lead slip once turned a
    committed pass back into work-in-progress (requeue is the deliberate way to reopen one)."""
    with dbm.tx(con):
        row = con.execute("SELECT state FROM ledger WHERE addr=?", (addr,)).fetchone()
        if row and row[0] in dbm.DONE_STATES:
            return (f"refused: {hx(addr)} is already {row[0]} "
                    "(use `work requeue` to reopen an accepted function)")
        con.execute("UPDATE ledger SET state='deferred', owner=?, lease_until=NULL, why=?, needs=?, updated=? "
                    "WHERE addr=?", (agent, why, needs, time.time(), addr))
        dbm.log_event(con, addr, agent, "defer", {"why": why, "needs": needs})
    return None


def _rel(p: Path) -> str:
    try:
        return p.resolve().relative_to(REPO.resolve()).as_posix()
    except ValueError:
        return str(p)


def _brief(res: dict) -> dict:
    out = {}
    for g in res.get("gates", []):
        k = g["gate"]
        if k == "emu":
            out[k] = {x: g.get(x) for x in ("status", "passed", "invalid", "cases", "mismatch", "reason", "coverage",
                                             "non_interference", "tier", "replay_cases", "replay_passed",
                                             "union_coverage", "note", "obligations", "waivers", "invalid_sites",
                                             "invalid_hotspots", "invalid_hotspot_data") if g.get(x) is not None}
        elif k == "shape":
            out[k] = {"tier": g.get("tier"), "missing_callees": g.get("missing_callees"),
                      "extra_callees": g.get("extra_callees"), "globals_jaccard": g.get("globals_jaccard")}
        else:
            out[k] = g["status"]
    return out


def _why(res: dict) -> str:
    for g in res.get("gates", []):
        if g["status"] == "fail":
            if g["gate"] in ("lint", "registry", "spec"):
                return f"{g['gate']}: " + "; ".join(g.get("problems", []))
            if g["gate"] == "build":
                return f"build: {g.get('file')}: {g.get('log', '')[-600:]}"
            if g["gate"] == "shape":
                return (f"shape tier C: missing callees {g['missing_callees']} extra {g['extra_callees']} "
                        f"imports -{g['missing_imports']} +{g['extra_imports']} globals J={g['globals_jaccard']} "
                        f"missing {g['missing_globals'][:6]} extra {g['extra_globals'][:6]}")
            if g["gate"] == "emu":
                if g.get("reason"):
                    return "emu: " + g["reason"] + (f" ({g['problems']})" if g.get("problems") else "")
                return f"emu case {g.get('case')}: inputs {g.get('inputs')} -> {g.get('mismatch')}"
    e = next((g for g in res.get("gates", []) if g["gate"] == "emu"), {})
    if e.get("status") == "inconclusive":
        if e.get("reason"):
            return "emu inconclusive: " + e["reason"]
        sites = sorted((e.get("invalid_sites") or {}).items(), key=lambda kv: -kv[1])[:4]
        where = (" at " + ", ".join(f"{k} x{v}" for k, v in sites)) if sites else ""
        hot_rows = sorted((e.get("invalid_hotspots") or {}).items(),
                          key=lambda kv: -(e.get("invalid_sites") or {}).get(kv[0], 0))[:2]
        hot = ("; " + "; ".join(f"{k}: {v}" for k, v in hot_rows)) if hot_rows else ""
        return f"emu inconclusive: {e.get('invalid')} of {e.get('cases')} cases invalid for the ORIGINAL " \
               f"({e.get('invalid_reasons')}{where}{hot}) - improve the spec (pointer sizes/fills, ranges)"
    return ""


def _first_diff(text: str) -> tuple[str, int]:
    """The first of the '; '-separated differences in a mismatch, and how many follow it."""
    parts = [x for x in (text or "").split("; ") if x]
    if not parts:
        return text or "", 0
    first = parts[0]
    rest = parts[1:]
    if first.startswith("stack balance") and rest and not rest[0].startswith(("mem ", "e", "x87", "st", "flag")):
        first, rest = first + "; " + rest[0], rest[1:]
    return first, len(rest)


def _build_errors(log: str) -> str:
    lines = [ln for ln in (log or "").splitlines() if " error " in ln or ": error" in ln or "fatal error" in ln]
    if lines:
        more = f"\n... {len(lines) - 6} more errors" if len(lines) > 6 else ""
        return "\n".join(lines[:6]) + more
    return (log or "")[-1200:]


def render_verdict(res: dict, brief: bool = False) -> str:
    """brief (work try): the first failing case with its first differing register or byte only;
    the full text goes to a file (cli.cmd_try)."""
    if res.get("overall") in ("refused", "error"):
        return f"{res['overall'].upper()}: {res['why']}"
    L = []
    if "attempt" in res:
        L.append(f"ATTEMPT {res['attempt']}/{res['cap']}  {res['addr']} {res.get('name', '')}")
    if res.get("file"):
        L.append(f"archived as {res['file']}")
    for g in res["gates"]:
        k, s = g["gate"], g["status"]
        if k == "shape":
            L.append(f"shape  {s.upper()} tier {g['tier']}  callees -{g['missing_callees']} +{g['extra_callees']}  "
                     f"imports -{g['missing_imports']} +{g['extra_imports']}  globals J={g['globals_jaccard']}"
                     f"  x87 {g['x87']['original']}/{g['x87']['reconstruction']}"
                     f"  branches {g['branches']['original']}/{g['branches']['reconstruction']}")
        elif k == "emu":
            if s == "pass":
                L.append(f"emu    PASS {g['passed']}/{g['cases'] - g['invalid']} valid cases"
                         + (f" ({g['invalid']} invalid for the original)" if g["invalid"] else ""))
            elif s == "fail":
                if "case" in g and brief:
                    first, more = _first_diff(g.get('mismatch') or g.get('reason') or "")
                    L.append(f"emu    FAIL at case {g['case']} inputs={g.get('inputs')}\n       {first}"
                             + (f"\n       (+{more} more differences in the full output)" if more else ""))
                elif "case" in g:
                    L.append(f"emu    FAIL at case {g['case']} inputs={g.get('inputs')}\n       {g.get('mismatch') or g.get('reason')}")
                else:
                    L.append(f"emu    FAIL {g.get('reason') or g.get('problems')}")
                if not brief:
                    if g.get("input_dump"):
                        L.append("       generated inputs:")
                        L += ["         " + x for x in g["input_dump"]]
                    if g.get("import_trace"):
                        L.append("       modelled imports (arguments -> result):")
                        L += ["         " + x for x in g["import_trace"]]
            else:
                L.append(f"emu    {s.upper()} {g.get('reason') or g.get('invalid_reasons')}")
            coverage = g.get("coverage")
            if coverage and brief and isinstance(coverage, dict) and "blocks_hit" in coverage:
                L.append(f"       coverage: blocks {coverage['blocks_hit']}/{coverage['blocks_total']}, directions "
                         f"{coverage.get('branch_directions_hit')}/{coverage.get('branch_directions_total')}")
            elif coverage:
                L.append(f"       coverage: {coverage}")
            if g.get("tier") == "T1r":
                L.append(f"       {g.get('note')}")
            if g.get("obligations"):
                ob = g["obligations"]
                L.append(f"       open obligation: {ob['label']} paths ({ob['blocks']} blocks, {ob['branches']} directions) "
                         f"are not verified (specs/coverage_obligations.json)")
            for w in g.get("waivers", []):
                L.append(f"       coverage waiver applied: {w if ':' in str(w) else 'block ' + str(w)} (specs/coverage_waivers.tsv)")
            for w in g.get("warnings", []):
                L.append(f"       warning: {w}")
        elif k == "build" and s == "fail":
            log = g.get('log', '')
            L.append(f"BUILD FAILED ({g.get('file')}) - not counted as an attempt\n"
                     + (_build_errors(log) if brief else log[-2500:]))
        else:
            probs = g.get("problems")
            L.append(f"{k:6} {s.upper()}" + (f"  {probs}" if probs else ""))
    if res.get("same_code_as"):
        L.append(f"note: same compiled code as {res['same_code_as']} - that change did nothing")
    if res.get("field_macros"):
        L.append(f"note: {res['field_macros']} GP4_FIELD uses - declare a struct when the layout is clear")
    tag = {"pass": "PASS", "pass-pending-runtime": "PASS (pending in-game check)", "fail": "NO MATCH"}.get(
        res["overall"], res["overall"])
    why = res.get("why") or ""
    if brief and why.startswith("emu case"):
        why = "emu mismatch (above)"
    elif brief and len(why) > 300:
        why = why[:300] + " ..."
    L.append(f"VERDICT: {tag}" + (f" - {why}" if res["overall"] == "fail" and why else ""))
    return "\n".join(L)


# ===================================================================== names
def _propose_name(con, addr, name, typ, agent, evidence, kind="func"):
    cur = con.execute("SELECT name FROM names WHERE addr=?", (addr,)).fetchone()
    if cur is None:
        con.execute("INSERT INTO names VALUES(?,?,?,?,?,?,?,?)",
                    (addr, name, kind, typ, "provisional", agent, evidence, time.time()))
        return "set"
    if cur["name"] == name:
        if typ:
            con.execute("UPDATE names SET type=COALESCE(type, ?) WHERE addr=?", (typ, addr))
        return "same"
    con.execute("INSERT INTO names_proposed(addr, name, type, agent, evidence, ts) VALUES(?,?,?,?,?,?)",
                (addr, name, typ, agent, evidence, time.time()))
    return f"conflict with '{cur['name']}' - recorded for the lead's naming pass"


def name(con, addr, nm, typ, agent, evidence, kind, force=False):
    fp_ = fence_problem(con, addr)
    if fp_:
        return f"refused: {fp_}"
    with dbm.tx(con):
        if force:
            con.execute("INSERT OR REPLACE INTO names VALUES(?,?,?,?,?,?,?,?)",
                        (addr, nm, kind, typ, "confirmed", agent, evidence, time.time()))
            con.execute("UPDATE names_proposed SET resolved=1 WHERE addr=?", (addr,))
            return "set (confirmed)"
        return _propose_name(con, addr, nm, typ, agent, evidence, kind)


# ===================================================================== lead tools
def status(con) -> dict:
    by_state = collections.Counter()
    bytes_state = collections.Counter()
    by_track = collections.defaultdict(collections.Counter)
    by_region = collections.defaultdict(collections.Counter)
    for r in con.execute("SELECT l.state, l.track, f.size, f.kind, f.region FROM ledger l "
                         "JOIN functions f ON f.addr=l.addr"):
        by_state[r["state"]] += 1
        bytes_state[r["state"]] += r["size"]
        if r["kind"] == "game":
            by_track[r["track"]][r["state"]] += 1
            by_region[(r["region"] or "?").split("-")[0]][r["state"]] += 1
    # excluded rows (libraries, false starts, data, funclets of accepted functions) are not GP4 functions to recover
    game_bytes = con.execute("SELECT SUM(f.size) FROM functions f JOIN ledger l USING(addr) WHERE f.kind='game' "
                             "AND l.state != 'excluded'").fetchone()[0] or 1
    done_bytes = sum(bytes_state[s] for s in DONE)
    return {
        "functions": sum(by_state.values()), "by_state": dict(by_state),
        "by_track": {k: dict(v) for k, v in by_track.items()},
        "by_region": {k: dict(v) for k, v in sorted(by_region.items())},
        "fence": fenced_regions(con),
        "game_bytes": game_bytes, "accepted_bytes": done_bytes,
        "progress_pct": round(100 * done_bytes / game_bytes, 3),
        "active_goal": dbm.meta_get(con, "active_goal"),
        "names": con.execute("SELECT COUNT(*) FROM names").fetchone()[0],
        "name_conflicts": con.execute("SELECT COUNT(*) FROM names_proposed WHERE resolved=0").fetchone()[0],
        "fpucw": hex(dbm.meta_get(con, "fpucw") or __import__("gp4re.config", fromlist=["oracle"]).oracle("fpu_cw")),
    }


def sweep(con, since_h: float) -> dict:
    t0 = time.time() - since_h * 3600
    per = collections.defaultdict(collections.Counter)
    reasons = collections.Counter()
    needs = collections.Counter()
    for e in con.execute("SELECT * FROM events WHERE ts>=?", (t0,)):
        per[e["agent"]][e["event"]] += 1
        if e["event"] == "defer" and e["detail"]:
            d = json.loads(e["detail"])
            reasons[re.sub(r"0x[0-9a-f]+", "X", (d.get("why") or "")[:60])] += 1
            if d.get("needs"):
                needs[d["needs"][:120]] += 1
    att = con.execute("SELECT verdict, COUNT(*) n FROM attempts WHERE ts>=? GROUP BY verdict", (t0,)).fetchall()
    return {"since_hours": since_h, "agents": {k: dict(v) for k, v in per.items()},
            "attempt_verdicts": {r["verdict"]: r["n"] for r in att},
            "top_deferral_reasons": reasons.most_common(15), "needs": needs.most_common(25),
            "open_name_conflicts": con.execute("SELECT COUNT(*) FROM names_proposed WHERE resolved=0").fetchone()[0]}


def goal_closure(con, goal: str, root: int, depth: int) -> int:
    seen, frontier = {root}, [root]
    for _ in range(depth):
        nxt = []
        for a in frontier:
            for (d,) in con.execute("SELECT dst FROM edges WHERE src=?", (a,)):
                if d not in seen:
                    seen.add(d)
                    nxt.append(d)
        frontier = nxt
    with dbm.tx(con):
        con.executemany("INSERT OR IGNORE INTO goals VALUES(?,?)", [(goal, a) for a in seen])
    return len(seen)


def goal_import(con, goal: str, path: Path) -> int:
    addrs = {int(m, 16) for m in re.findall(r"0x[0-9a-fA-F]{6,8}", path.read_text(errors="replace"))}
    known = {r[0] for r in con.execute("SELECT addr FROM functions")}
    hit = sorted(addrs & known)
    with dbm.tx(con):
        con.executemany("INSERT OR IGNORE INTO goals VALUES(?,?)", [(goal, a) for a in hit])
    return len(hit)


def export(con) -> list[str]:
    pd = progress_dir()
    st = status(con)
    (pd / "report.json").write_text(json.dumps(st, indent=2, sort_keys=True) + "\n")
    lines = ["# addr name kind conf type  (gp4re export; source of truth is the shared ledger DB)"]
    for r in con.execute("SELECT * FROM names ORDER BY addr"):
        lines.append(f"{hx(r['addr'])} {r['name']} {r['kind']} {r['conf']} {r['type'] or ''}".rstrip())
    (pd / "symbols.txt").write_text("\n".join(lines) + "\n")
    acc = ["# addr state src"]
    for r in con.execute("SELECT addr, state, src FROM ledger WHERE state IN ('accepted','accepted-runtime',"
                         "'deferred','excluded') ORDER BY addr"):
        acc.append(f"{hx(r['addr'])} {r['state']} {r['src'] or ''}".rstrip())
    (pd / "ledger.txt").write_text("\n".join(acc) + "\n")
    # Every function start the analysis knows, with its extent, kind and region: the boundary
    # list the laptop and outside readers work from without the DB.
    fn = ["addr\tend\tsize\tkind\tregion"]
    for r in con.execute("SELECT addr, end_addr, size, kind, region FROM functions ORDER BY addr"):
        fn.append(f"{hx(r['addr'])}\t{hx(r['end_addr'])}\t{r['size']}\t{r['kind'] or ''}\t{r['region'] or ''}")
    (pd / "functions.tsv").write_text("\n".join(fn) + "\n", newline="\n")
    # why each excluded row is left out: ledger.txt holds only states, and tools/seed_ledger.py needs the reasons
    ex = ["addr\treason"] + [f"0x{a:08x}\t{' '.join((w or '').split())}" for a, w in con.execute(
        "SELECT addr, why FROM ledger WHERE state='excluded' ORDER BY addr")]
    (pd / "exclusions.tsv").write_text("\n".join(ex) + "\n", encoding="utf-8", newline="\n")
    return ["progress/report.json", "progress/symbols.txt", "progress/ledger.txt", "progress/functions.tsv",
            "progress/exclusions.tsv"]
