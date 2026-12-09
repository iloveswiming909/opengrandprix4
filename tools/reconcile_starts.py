"""Reconcile function starts from three independent sources (phase 1, C4). Deterministic, no tokens.

    python tools/reconcile_starts.py [--out docs/boundaries]

Sources:
  ledger  the desktop's analysis: every `functions` row except kind 'data' (absorbed false
          starts), explored again with gp4re's Analyzer at the current starts, so each function's
          body is its real instruction set (not the stored extent);
  ghidra  Ghidra's own function list (analysis/ghidra_functions.jsonl, `gp4re ghidra functions`);
  scan    the laptop's L3 scan (docs/t3/starts-scan.tsv: call, tail, vtable, src, table, dptr,
          imm and jtab xref counts per candidate start). Read-only evidence.
plus upstream's snapshot progress/ledger.txt (commit d71cbd4) for starts this fork lacks.

Disagreement categories (one row per start and category):
  missing          a start in Ghidra AND the scan that is not a ledger start
  ghidra-only      a start only Ghidra has
  scan-only        a start only the scan has
  ledger-only      a ledger start neither Ghidra nor the scan has
  inside           a ledger start covered by another ledger function's instructions (its body runs
                   into the start, mid-instruction)
  fallthrough      a ledger function whose instruction falls through (no jmp/ret) into the next
                   ledger start; the next start's state says whether it is excluded
  stale-extent     a stored extent (end_addr, size) that differs from the explored body
  upstream-only    an address in upstream's snapshot with no functions row here
  string-start     a live ledger start whose bytes are an inline NUL-terminated text string (at
                   least 8 printable characters with a space): a debug message a function jumps
                   over and passes by address, registered as a start from its immediate
  added            a start added by a boundary ruling (tools/apply_rulings.py), re-checked against
                   today's live jumpers so a start whose only evidence went away is undone

Each row carries its evidence. Rulings live in docs/boundaries/rulings.tsv (written by
tools/boundary_rulings.py, keyed by category + addr, + the next start for fall-throughs); this report joins them and counts the rows
left without a ruling. Outputs: <out>/reconcile.tsv and <out>/reconcile.md.
"""
from __future__ import annotations

import argparse
import collections
import csv
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from gp4re.analyze import Analyzer           # noqa: E402
from gp4re.verify import gp4_binary          # noqa: E402

TRANSFER = ("jmp", "ret", "retn", "retf", "iret", "iretd", "int3", "hlt", "ud2")
COLS = ["category", "addr", "related", "region", "ledger", "ghidra", "scan", "detail", "ruling", "reason"]


def hx(a: int | None) -> str:
    return f"0x{a:08x}" if a is not None else ""


def load_scan(path: Path) -> dict[int, dict]:
    out = {}
    if not path.exists():
        return out
    with path.open(encoding="utf-8") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            out[int(r["start"], 16)] = r
    return out


def scan_text(r: dict | None) -> str:
    if not r:
        return ""
    parts = [f"{k[2:]}={r[k]}" for k in ("n_call", "n_tail", "n_vtable", "n_src", "n_table", "n_dptr",
                                         "n_imm", "n_jtab") if r.get(k) not in (None, "", "0")]
    return ",".join(parts) or "no xref"


def load_ghidra(path: Path) -> dict[int, dict]:
    out = {}
    if not path.exists():
        return out
    for line in path.open(encoding="utf-8"):
        if line.strip():
            d = json.loads(line)
            out[d["addr"]] = d
    return out


def ghidra_text(g: dict | None) -> str:
    if not g:
        return ""
    t = g["name"] + (" thunk" if g.get("thunk") else "")
    return t + (f" fid={g['fid']}" if g.get("fid") else "")


def upstream_rows(path: Path) -> dict[int, str]:
    out = {}
    if path.exists():
        for line in path.read_text(encoding="utf-8").splitlines():
            if line.startswith("0x"):
                p = line.split()
                out[int(p[0], 16)] = p[1]
    return out


def rkey(category: str, addr: str, related: str) -> tuple[str, int, int]:
    """A ruling's key: a function can fall into several starts, so fall-throughs add the target."""
    return (category, int(addr, 16), int(related, 16) if category == "fallthrough" and related else 0)


def load_rulings(path: Path) -> dict[tuple[str, int, int], tuple[str, str]]:
    out = {}
    if path.exists():
        with path.open(encoding="utf-8") as fh:
            for r in csv.DictReader(fh, delimiter="\t"):
                out[rkey(r["category"], r["addr"], r.get("related", ""))] = (r["ruling"], r["reason"])
    return out


def compute(con, b, ghidra: dict, scan: dict, upstream: dict) -> list[dict]:
    regions = con.execute("SELECT start, end_addr, label FROM regions ORDER BY start").fetchall()

    def region(a):
        return next((lab.split("-")[0] for lo, hi, lab in regions if lo <= a < hi), "?")

    led = {r[0]: {"kind": r[1], "state": r[2] or "", "end": r[3], "size": r[4]} for r in con.execute(
        "SELECT f.addr, f.kind, l.state, f.end_addr, f.size FROM functions f LEFT JOIN ledger l ON l.addr=f.addr")}
    starts = {a for a, v in led.items() if v["kind"] != "data"}
    an = Analyzer(b, log=lambda *x: None)
    an.starts = set(starts)
    owner: dict[int, int] = {}            # byte -> first function whose instruction covers it
    bounds: dict[int, int] = {}           # instruction start -> function (boundary inside a body)
    bodies = {}
    rows = []
    jumps: dict[int, set[int]] = collections.defaultdict(set)   # target -> functions jumping to it
    refs: dict[int, set[int]] = collections.defaultdict(set)    # ledger call/tail edges: dst -> srcs
    for src, dst in con.execute("SELECT src, dst FROM edges WHERE kind IN ('call', 'tail')"):
        refs[dst].add(src)

    def lstate(a):
        v = led.get(a)
        return f"{v['state']}/{v['kind']}" if v else ""

    def add(cat, a, related=None, detail=""):
        rows.append({"category": cat, "addr": hx(a), "related": hx(related), "region": region(a),
                     "ledger": lstate(a), "ghidra": ghidra_text(ghidra.get(a)) if a in ghidra else "",
                     "scan": scan_text(scan.get(a)) if a in scan else "", "detail": detail})

    for a in sorted(starts):
        f = an.explore(a)
        bodies[a] = f
        if not f.insns:
            add("stale-extent", a, None, "does not decode as an instruction at the current starts")
        else:
            hi = max(v + f.insns[v].size for v in f.insns)
            size = sum(i.size for i in f.insns.values())
            v = led[a]
            if (v["end"], v["size"]) != (hi, size):
                add("stale-extent", a, None, f"stored end {hx(v['end'])} size {v['size']}; explored end {hx(hi)} "
                                             f"size {size}")
        for va, ins in f.insns.items():
            if ins.mn.startswith("j") or ins.mn.startswith("loop"):
                try:
                    t = int(ins.ops, 16)
                except ValueError:
                    t = None
                if t is not None:
                    jumps[t].add(a)
            bounds.setdefault(va, a)
            for k in range(va, va + ins.size):
                owner.setdefault(k, a)
        # fall-through: an instruction ending exactly at another start, without a transfer
        for va, ins in f.insns.items():
            nxt = va + ins.size
            if nxt != a and nxt in starts and ins.mn not in TRANSFER:
                if ins.mn.startswith("j") or ins.mn.startswith("loop") or ins.mn == "jecxz":
                    kind = "conditional jump"
                elif ins.mn == "call":
                    kind = f"ends in call {ins.ops}"
                else:
                    kind = f"last insn {ins.mn}"
                add("fallthrough", a, nxt, f"{kind} at {hx(va)}; next start {lstate(nxt)}")

    # a ledger start covered mid-instruction by another function's body
    for s in sorted(starts):
        o = owner.get(s)
        if o is not None and o != s and s not in bodies[o].insns:
            add("inside", s, o, f"covered mid-instruction by {hx(o)}")

    def xrefs(t, exclude=()):
        j = sorted(jumps.get(t, set()) - set(exclude))
        e = sorted(refs.get(t, set()) - set(exclude))
        return (f"jumped from {','.join(hx(x) for x in j[:6])}{'+' if len(j) > 6 else ''}" if j else "no ledger jump") + \
               "; " + (f"ledger edges from {','.join(hx(x) for x in e[:6])}{'+' if len(e) > 6 else ''}" if e else "no ledger edge")

    for r in rows:      # fall-through targets: who else reaches them
        if r["category"] == "fallthrough":
            r["detail"] += "; next start " + xrefs(int(r["related"], 16), exclude=(int(r["addr"], 16),))
    live = {a for a in starts if led[a]["state"] not in ("excluded", "")}
    for a in sorted(live):     # inline debug strings registered as functions
        m = re.match(rb"[\x20-\x7e]{8,}\x00", b.read(a, 96))
        if m and b" " in m.group(0):
            prev = max((x for x in live if x < a), default=None)
            add("string-start", a, prev, f"inline string {m.group(0)[:-1].decode('ascii')!r} "
                                         f"({len(m.group(0))} bytes with its NUL)")
    added = {r[0] for r in con.execute("SELECT addr FROM events WHERE event='add_start' "
                                       "AND detail LIKE '%boundary ruling%'")}
    for a in sorted(added & starts):
        lj = sorted(x for x in jumps.get(a, set()) - {a} if led.get(x, {}).get("state") not in ("excluded", "", None))
        le = sorted(x for x in refs.get(a, set()) - {a} if led.get(x, {}).get("state") not in ("excluded", "", None))
        o = owner.get(a)
        mid = o is not None and o != a and a not in bodies[o].insns
        add("added", a, o if o != a else None,
            f"live jumpers {','.join(hx(x) for x in lj) or 'none'}; live ledger edges {','.join(hx(x) for x in le) or 'none'}"
            f"{'; covered mid-instruction by ' + hx(o) if mid else ''}; aligned16 {a % 16 == 0}")
    gset, sset = set(ghidra), set(scan)
    for a in sorted((gset | sset) - starts):
        if not b.section_of(a) or not (b.section_of(a).characteristics & 0x20000000):
            continue
        where = (f"instruction boundary inside {hx(bounds[a])}" if a in bounds else
                 f"mid-instruction inside {hx(owner[a])}" if a in owner else "outside every ledger body")
        dat = "; ledger row kind data" if a in led else ""
        cat = "missing" if a in gset and a in sset else "ghidra-only" if a in gset else "scan-only"
        add(cat, a, bounds.get(a) or owner.get(a), where + dat + "; " + xrefs(a))
    for a in sorted(starts - gset - sset):
        add("ledger-only", a, None, f"kind {led[a]['kind']}; {xrefs(a)}")
    for a in sorted(set(upstream) - set(led)):
        where = (f"instruction boundary inside {hx(bounds[a])}" if a in bounds else
                 f"mid-instruction inside {hx(owner[a])}" if a in owner else "outside every ledger body")
        add("upstream-only", a, bounds.get(a) or owner.get(a), f"upstream {upstream[a]}; {where}; {xrefs(a)}")
    return rows


def write(rows: list[dict], rulings: dict, out: Path) -> dict:
    out.mkdir(parents=True, exist_ok=True)
    unruled = collections.Counter()
    for r in rows:
        ru = rulings.get(rkey(r["category"], r["addr"], r["related"]))
        r["ruling"], r["reason"] = ru if ru else ("", "")
        if not ru or not ru[0]:      # a row whose ruling is empty is still open
            unruled[r["category"]] += 1
    with (out / "reconcile.tsv").open("w", encoding="utf-8", newline="\n") as fh:
        w = csv.DictWriter(fh, COLS, delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(rows)
    cats = ["missing", "ghidra-only", "scan-only", "ledger-only", "inside", "fallthrough", "stale-extent",
            "upstream-only"]
    regs = sorted({r["region"] for r in rows})
    by = collections.Counter((r["category"], r["region"]) for r in rows)
    rul = collections.Counter((r["category"], r["ruling"].split(":")[0] or "(none)") for r in rows)
    L = ["# Function-boundary reconciliation", "",
         "Generated by `tools/reconcile_starts.py` (deterministic, no tokens): the ledger's analysis, "
         "Ghidra's own function list and the laptop's `docs/t3/starts-scan.tsv`, plus upstream's snapshot. "
         "Rulings come from `docs/boundaries/rulings.tsv` (`tools/boundary_rulings.py`); every row is in "
         "`reconcile.tsv`.", "",
         "## Disagreements by region", "",
         "| category | " + " | ".join(regs) + " | total |", "|---|" + "---|" * (len(regs) + 1)]
    for c in cats:
        L.append(f"| {c} | " + " | ".join(str(by[(c, g)]) for g in regs) +
                 f" | {sum(by[(c, g)] for g in regs)} |")
    L.append(f"| **all** | " + " | ".join(str(sum(by[(c, g)] for c in cats)) for g in regs) + f" | {len(rows)} |")
    L += ["", "## Rulings", "", "| category | ruling | rows |", "|---|---|---|"]
    for (c, k), n in sorted(rul.items()):
        L.append(f"| {c} | {k} | {n} |")
    L += ["", f"**Rows without a ruling: {sum(unruled.values())}**" +
          (f" ({dict(unruled)})" if unruled else ""), ""]
    (out / "reconcile.md").write_text("\n".join(L), encoding="utf-8", newline="\n")
    return {"rows": len(rows), "unruled": sum(unruled.values()), "by_category": dict(collections.Counter(
        r["category"] for r in rows))}


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(ROOT / "docs" / "boundaries"))
    ap.add_argument("--ghidra", default=str(ROOT / "analysis" / "ghidra_functions.jsonl"))
    ap.add_argument("--scan", default=str(ROOT / "docs" / "t3" / "starts-scan.tsv"))
    ap.add_argument("--upstream", default=str(ROOT / "progress" / "ledger-upstream-d71cbd4.txt"))
    a = ap.parse_args()
    up = Path(a.upstream)
    if not up.exists():
        up = ROOT / "progress" / "ledger.txt"
    con = sqlite3.connect(ROOT / "state" / "gp4re.sqlite")
    ghidra = load_ghidra(Path(a.ghidra))
    if not ghidra:
        sys.exit(f"no Ghidra function list at {a.ghidra}: run `python -m gp4re ghidra functions`")
    rows = compute(con, gp4_binary(), ghidra, load_scan(Path(a.scan)), upstream_rows(up))
    out = Path(a.out)
    print(json.dumps(write(rows, load_rulings(out / "rulings.tsv"), out)))


if __name__ == "__main__":
    main()
