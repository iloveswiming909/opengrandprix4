"""Class clusters and the claim order (phase 3, C3; docs/OPTIMISATION-PLAN.md "Choosing the next function").

A cluster is one vtable: its slot functions plus the functions that store or compare its address
(constructors and destructors reference the vtable, `func_globals`). The vtables come from the
laptop's scan `docs/t3/vtables.json` (read only). That file merges neighbouring tables (its README:
"0x005f9a04 runs on through 0x005f9a10 and later tables"), so a table is cut at the first slot whose
own address is another table's start or is referenced by code. A function in the slots of 3 or more
tables and at most 8 bytes long is a generic stub (`ret`, `xor eax,eax; ret 8`...) and belongs to
no cluster; any other shared function goes to the lowest-addressed table that has it (a base
class's inherited methods go to the base).

Claim order (work claim):
1. twins: an accepted function with the same normalised code (tools/twin_retry.py's rule);
2. class clusters, one at a time (the cluster with the fewest open methods first, so a cluster
   is finished), inside a cluster constructor and destructor first, then leaves before callers
   (fewest open in-cluster callees), then size;
3. everything else, as before (pending callees last, then size).
Priority (`ledger.priority`) still overrides all. Size bands choose the model and attempt cap
only (prompts/lead.md); `--min-size/--max-size` remain as filters for the lead.
"""
from __future__ import annotations

import json
from collections import Counter, defaultdict
from functools import lru_cache
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
VTABLES = REPO / "docs" / "t3" / "vtables.json"
GENERIC_MIN = 3


def _load_raw(path: Path = VTABLES) -> dict[int, list[int]]:
    if not path.exists():
        return {}
    d = json.loads(path.read_text(encoding="utf-8"))
    return {int(k, 16): [int(x, 16) for x in v] for k, v in d.items()}


def split_tables(raw: dict[int, list[int]], referenced: set[int]) -> dict[int, list[int]]:
    """Cut each merged table at every slot whose address is another table's start or is referenced
    by code; the tail from that address on becomes a table of its own."""
    starts = set(raw) | referenced
    out: dict[int, list[int]] = {}
    for vt, slots in raw.items():
        cur = vt
        for k, f in enumerate(slots):
            here = vt + 4 * k
            if k and here in starts:
                cur = here
            if cur in out and k and here == cur and cur != vt and cur in raw:
                break                                  # the rest is that table's own entry
            out.setdefault(cur, []).append(f)
    return out


def build(con, path: Path = VTABLES) -> dict:
    """{"of": {func: vtable}, "role": {func: 0 ctor/dtor | 1 method}, "members": {vtable: [funcs]}}"""
    raw = _load_raw(path)
    if not raw:
        return {"of": {}, "role": {}, "members": {}}
    lo, hi = min(raw), max(raw) + 4 * max(len(v) for v in raw.values())
    refs = defaultdict(set)                                # vtable-range global -> functions using it
    for f, g in con.execute("SELECT addr, gaddr FROM func_globals WHERE gaddr BETWEEN ? AND ?", (lo, hi)):
        refs[g].add(f)
    tables = split_tables(raw, set(refs))
    funcs = {r[0]: r[1] for r in con.execute("SELECT addr, size FROM functions")}
    seen = Counter(f for slots in tables.values() for f in set(slots))
    of, role, members = {}, {}, defaultdict(list)
    for vt in sorted(tables):
        for f in sorted(refs.get(vt, ())):                 # stores/compares the vtable: ctor, dtor
            if f in funcs and f not in of:
                of[f], role[f] = vt, 0
                members[vt].append(f)
        for f in tables[vt]:
            if f in funcs and f not in of and not (seen[f] >= GENERIC_MIN and (funcs[f] or 0) <= 8):
                of[f], role[f] = vt, 1
                members[vt].append(f)
    return {"of": of, "role": role, "members": dict(members)}


def twins(con) -> set[int]:
    """Functions with an accepted twin: same norm_hash and size (grouped here: the self-join has no index)."""
    groups = defaultdict(list)
    for addr, h, size, state, src in con.execute(
            "SELECT f.addr, f.norm_hash, f.size, l.state, l.src FROM functions f JOIN ledger l USING(addr) "
            "WHERE f.norm_hash IS NOT NULL"):
        groups[(h, size)].append((addr, state == "accepted" and src is not None))
    out = set()
    for g in groups.values():
        acc = {a for a, ok in g if ok}
        if acc:
            out |= {a for a, _ in g if a not in acc or len(acc) > 1}
    return out


def order(con, rows: list[dict]) -> list[dict]:
    """Sort claim candidates; each row has addr, priority, size, pending."""
    cl = build(con)
    of, role = cl["of"], cl["role"]
    tw = twins(con)
    open_ = {r["addr"] for r in rows}
    # open methods per cluster, and open in-cluster callers per function (leaves first)
    n_open = Counter(of[a] for a in open_ if a in of)
    in_callees = Counter()
    for src, dst in con.execute("SELECT src, dst FROM edges WHERE kind IN ('call','tail')"):
        if src in open_ and dst in open_ and of.get(src) is not None and of.get(src) == of.get(dst):
            in_callees[src] += 1

    def key(r):
        a = r["addr"]
        if a in tw:
            band = (0, 0, 0, 0, 0)
        elif a in of:
            band = (1, n_open[of[a]], of[a], role[a], in_callees[a])
        else:
            band = (2, 0, 0, 0, 0)
        return (-(r["priority"] or 0), band, r["pending"] > 0, r["size"], a)

    return _callee_first(con, sorted(rows, key=key), open_, tw)


def _callee_first(con, ranked: list[dict], open_: set[int], tw: set[int]) -> list[dict]:
    """Callee-first pass over an ordered candidate list (one edges query).

    A function with a direct callee that is still todo/deferred goes after that callee when the
    callee is itself a candidate of this claim; when the callee is not a candidate (outside the
    claim's filters, deferred, held by another worker) the function goes to the end, behind the
    rest of its priority band. Prioritised functions are left where they are.
    """
    ids = [r["addr"] for r in ranked]
    if not ids:
        return ranked
    todo_callees = defaultdict(set)                    # src -> direct callees still todo/deferred
    q = ("SELECT e.src, e.dst FROM edges e JOIN ledger c ON c.addr=e.dst "
         "WHERE e.kind IN ('call','tail') AND e.src!=e.dst AND c.state IN ('todo','deferred')")
    for src, dst in con.execute(q):
        if src in open_:
            todo_callees[src].add(dst)
    if not todo_callees:
        return ranked
    by = {r["addr"]: r for r in ranked}
    exempt = lambda a: bool(by[a]["priority"])  # twins are tried by twin_retry first; leftovers wait for callees too
    blocked = {a for a in ids if a in todo_callees and not exempt(a)
               and any(c not in open_ for c in todo_callees[a])}
    grew = True
    while grew:                                        # a caller of a deprioritised callee waits too
        grew = False
        for a in ids:
            if a not in blocked and not exempt(a) and any(c in blocked for c in todo_callees.get(a, ())):
                blocked.add(a)
                grew = True
    pos = {a: i for i, a in enumerate(ids)}
    out, state = [], {}

    def place(a):                                      # callees (candidates) first; cycles: first wins
        if state.get(a):
            return
        state[a] = 1
        if not exempt(a):
            for c in sorted(todo_callees.get(a, ()), key=lambda c: pos.get(c, 0)):
                if c in by and c not in blocked:
                    place(c)
        out.append(by[a])

    for a in ids:
        if a not in blocked:
            place(a)
    out.extend(by[a] for a in ids if a in blocked)
    # a prioritised row must stay ahead of the unprioritised ones: stable re-sort on priority only
    return sorted(out, key=lambda r: -(r["priority"] or 0))
