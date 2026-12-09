"""Rule on every disagreement of tools/reconcile_starts.py (phase 1, C4). Deterministic, no tokens.

    python tools/boundary_rulings.py [--out docs/boundaries]

Reads <out>/reconcile.tsv (run tools/reconcile_starts.py first), the ledger and GP4.exe, and writes
<out>/rulings.tsv: one ruling per (category, addr) with its reason. Rows in
<out>/rulings-manual.tsv (same columns; related only for fall-throughs) override the rules. Rulings:

  add-start          register the start (tools/add_starts.py); `+reextent C` shrinks the function
                     whose body contained it
  absorb F           a false start reached only by F's fall-through: mark it kind 'data', exclude
                     it, and re-extend F over it (tools/reextent.py)
  reinclude          an excluded start (excluded upstream, "reason not exported") that is a real
                     second entry: its own function again (todo); the function falling into it
                     tail-calls it
  reextent           the stored extent is stale: rewrite it from the current exploration
  leave              no change; the reason says why

The rules (the plan's: absorb a false start reached only by fall-through; model a real second
entry as its own function):

  out of scope       starts outside GP4's own .text (third-party wrapper sections): leave
  library            disagreements inside excluded library/compiler code (kind crt, d3dx, zlib,
                     libpng, compiler, lib?) or regions R4/R6: leave - excluded wholesale
  tail target        a jump target inside a ledger body: jumped from two or more live functions = a
                     shared tail, add it; jumped only from the function containing it but
                     outside that function's own contiguous run (other LIVE starts in between),
                     and a Ghidra function or 16-byte aligned = a tail-called function the
                     analysis absorbed as a chunk, add it; otherwise an internal label, leave
  jump-table case    a target known only as a jump-table entry: leave (case bodies belong to the
                     switch's function; tools/fix_switches.py attaches them)
  mid-instruction    not an instruction boundary of the decoded ledger body: leave (the scan's
                     xref is a data value that looks like an address)
  fall-through       F excluded: leave. Next start T live: leave (already two functions, F's
                     fall-through is a tail call to T). F ends in a call that does not return:
                     leave. T excluded upstream and reached from another LIVE function (a jump or
                     a ledger edge) or by a scan call/vtable/source xref: reinclude T. Jumps from
                     excluded rows (fragments of the same body), data pointers and table entries do
                     not count.
                     T reached only by the fall-through: absorb T into F, unless F is accepted
                     (verified as is; regrouping waits for the readability pass)
  inside             a start covered mid-instruction by another body: leave when either side is
                     excluded; otherwise listed for a manual ruling
  ledger-only        no other source sees the start: leave (accepted ones are verified; excluded
                     ones are already out; to-do ones are kept as computed-call targets)
  stale-extent       live function: reextent; excluded: leave
  string-start       data: an inline debug string, not code (the function before it jumps over it)
  added              a start this phase added: a lone `ret` is undone (shared epilogue); kept while Ghidra has it, or two live functions (or
                     one other than its container) reach it, or one tail-calls it and it is 16-byte
                     aligned; otherwise undone (data), as are added starts lying mid-instruction
  upstream-only      leave: upstream excluded it, no source here sees a function; the row stays
                     on record in progress/ledger-upstream-d71cbd4.txt
"""
from __future__ import annotations

import argparse
import csv
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from gp4re.analyze import Analyzer           # noqa: E402
from gp4re.verify import gp4_binary          # noqa: E402

LIB_KINDS = {"crt", "crt?", "d3dx", "d3dx?", "zlib", "zlib?", "libpng", "libpng?", "compiler", "lib?"}
LIVE = {"todo", "deferred", "claimed", "accepted", "accepted-runtime"}
UNKNOWN_EXCLUSION = "reason not exported"


def h(x: str) -> int | None:
    return int(x, 16) if x else None


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(ROOT / "docs" / "boundaries"))
    a = ap.parse_args()
    out = Path(a.out)
    rows = list(csv.DictReader((out / "reconcile.tsv").open(encoding="utf-8"), delimiter="\t"))
    con = sqlite3.connect(ROOT / "state" / "gp4re.sqlite")
    led = {r[0]: {"kind": r[1], "state": r[2] or "", "why": r[3] or ""} for r in con.execute(
        "SELECT f.addr, f.kind, l.state, l.why FROM functions f LEFT JOIN ledger l ON l.addr=f.addr")}
    starts = sorted(x for x, v in led.items() if v["kind"] != "data")
    live_starts = sorted(x for x, v in led.items() if v["kind"] != "data" and v["state"] in LIVE)
    b = gp4_binary()
    an = Analyzer(b, log=lambda *x: None)
    an.starts = set(starts)
    import bisect

    def next_start(x):      # the next LIVE start: excluded rows (tables, fragments) do not end a run
        i = bisect.bisect_right(live_starts, x)
        return live_starts[i] if i < len(live_starts) else 1 << 32

    def in_scope(x):
        sec = b.section_of(x)
        return bool(sec and sec.in_scope and sec.characteristics & 0x20000000)

    def returns(callee):
        f = an.explore(callee)
        return any(i.mn in ("ret", "retn") for i in f.insns.values()) or bool(f.tails) or f.indirect_jumps > 0

    def lib(x):
        v = led.get(x)
        return v is not None and (v["kind"] in LIB_KINDS)

    scan = {}
    with (ROOT / "docs" / "t3" / "starts-scan.tsv").open(encoding="utf-8") as fh:
        for sr in csv.DictReader(fh, delimiter="\t"):
            scan[int(sr["start"], 16)] = sr
    manual = {}
    mp = out / "rulings-manual.tsv"
    if mp.exists():
        for r in csv.DictReader(mp.open(encoding="utf-8"), delimiter="\t"):
            manual[(r["category"], r["addr"], r.get("related") or "")] = (r["ruling"], r["reason"])

    res = []
    for r in rows:
        cat, x, rel, reg, det, scantxt = r["category"], h(r["addr"]), h(r["related"]), r["region"], r["detail"], r["scan"]
        scan_ = scantxt
        st = led.get(x, {}).get("state", "")
        jumped = re.search(r"jumped from ([0-9a-fx,+]+)", det)
        jsrc = {int(t, 16) for t in jumped.group(1).rstrip("+").split(",")} if jumped else set()
        edges = re.search(r"ledger edges from ([0-9a-fx,+]+)", det)
        esrc = {int(t, 16) for t in edges.group(1).rstrip("+").split(",")} if edges else set()
        allsrc = sorted(jsrc | esrc)
        # only live functions make a reference count: excluded rows are fragments, data or library
        jsrc = {t for t in jsrc if led.get(t, {}).get("state") in LIVE}
        esrc = {t for t in esrc if led.get(t, {}).get("state") in LIVE}
        ruling, reason = "leave", ""
        mk = (cat, r["addr"], r["related"] if cat == "fallthrough" else "")
        if mk in manual:
            ruling, reason = manual[mk]
        elif not in_scope(x):
            reason = "outside GP4's own code sections (third-party wrapper, out of scope by rule 2)"
        elif cat in ("missing", "ghidra-only", "scan-only"):
            if reg in ("R4", "R6") or (rel is not None and lib(rel)):
                reason = f"inside library/CRT code ({reg}{', container kind ' + led[rel]['kind'] if rel in led else ''}), excluded wholesale"
            elif rel is not None and led.get(rel, {}).get("state") == "excluded":
                reason = f"inside {r['related']}, which is excluded ({led[rel]['why'][:60]}); not reconstructed"
            elif "mid-instruction" in det:
                reason = f"not an instruction boundary of {r['related']}'s decoded body; the xref ({scantxt or 'Ghidra'}) is a data value"
            elif "outside every ledger body" in det:
                if scantxt and set(k.split("=")[0] for k in scantxt.split(",")) <= {"jtab"}:
                    reason = "jump-table case label outside any decoded body (case bodies belong to the switch's function)"
                elif jsrc or esrc:
                    ruling, reason = "add-start", "code outside every ledger body, reached by " + det.split("; ", 1)[1]
                else:
                    reason = f"code outside every ledger body with no ledger jump or edge ({scantxt or r['ghidra']}); unreferenced by GP4's analysed code"
            elif scantxt and set(k.split("=")[0] for k in scantxt.split(",")) <= {"jtab"} and not jsrc - {rel}:
                reason = f"jump-table case of {r['related']} (case bodies belong to the switch's function)"
            elif len(an.explore(x).insns) == 1 and next(iter(an.explore(x).insns.values())).mn in ("ret", "retn"):
                reason = "a lone `ret` shared by its jumpers: a shared epilogue, not a function"
            elif len(jsrc) >= 2 or (jsrc - {rel}) or (esrc - {rel}):
                ruling = f"add-start+reextent {r['related']}"
                reason = f"shared tail: jumped from {len(jsrc | esrc)} functions ({', '.join(f'0x{t:08x}' for t in sorted(jsrc | esrc)[:4])})"
            elif jsrc == {rel} and rel is not None and x >= next_start(rel) and (r["ghidra"] or x % 16 == 0):
                ruling = f"add-start+reextent {r['related']}"
                reason = (f"tail-called function absorbed as a chunk: only {r['related']} jumps to it, from outside "
                          f"its own run (next start after it 0x{next_start(rel):08x})" +
                          (f"; Ghidra: {r['ghidra']}" if r["ghidra"] else ""))
            else:
                reason = (f"internal label of {r['related']}: jumped only from it" +
                          (" and inside its own run" if rel is None or x < next_start(rel) else
                           ", beyond its run but neither a Ghidra function nor 16-byte aligned"))
        elif cat == "fallthrough":
            f, t = x, rel
            fs, ts = led[f]["state"], led[t]["state"]
            tind = (jsrc | esrc) - {f}
            sr = scan.get(t) or {}
            strong = {k: sr.get(k) for k in ("n_call", "n_vtable", "n_src") if sr.get(k) not in (None, "", "0")}
            if strong and not tind:
                tind = {-1}
            if fs == "excluded":
                reason = f"{r['addr']} is excluded (kind {led[f]['kind']}); not reconstructed"
            elif ts in LIVE:
                reason = f"already two functions: {r['addr']} falls into {r['related']} ({ts}), a tail call to its original address"
            elif "ends in call 0x" in det and not returns(int(det.split("ends in call ")[1].split()[0], 16)):
                reason = f"ends in a call to {det.split('ends in call ')[1].split()[0]}, which never returns (no ret in its body)"
            elif lib(t) or UNKNOWN_EXCLUSION not in led[t]["why"]:
                reason = f"{r['related']} is excluded with a reason ({led[t]['kind']}: {led[t]['why'][:70]}); kept"
            elif tind:
                ruling = "reinclude"
                reason = (f"real second entry: {r['related']} is also reached from "
                          f"{', '.join(f'0x{s:08x}' for s in sorted(tind - {-1})[:4]) or 'outside the function'}"
                          f"{' (scan ' + ','.join(k[2:] + '=' + v for k, v in strong.items()) + ')' if strong else ''}"
                          f"{'; ledger edge from ' + ', '.join(f'0x{s:08x}' for s in allsrc if s != f) if any(s != f for s in allsrc) else ''}"
                          f"; its own function, "
                          f"{r['addr']} tail-calls it")
            elif fs in ("accepted", "accepted-runtime"):
                reason = (f"false start reached only by the fall-through, but {r['addr']} is accepted (verified "
                          f"calling it at its original address); regrouping waits for the readability pass")
            else:
                ruling, reason = f"absorb {r['addr']}", f"false start: reached only by {r['addr']}'s fall-through"
        elif cat == "inside":
            if st == "excluded" or led.get(rel, {}).get("state") == "excluded":
                reason = f"{'it' if st == 'excluded' else r['related']} is excluded; the other body's decode overlaps it"
            else:
                ruling, reason = "", "both live: needs a manual ruling"
        elif cat == "ledger-only":
            if st in ("accepted", "accepted-runtime"):
                reason = "verified reconstruction; reached only through computed calls, tables or fall-through"
            elif st == "excluded":
                reason = f"already excluded ({led[x]['kind']})"
            else:
                reason = "kept as a computed-call target: no static xref in any source (" + det.split("; ", 1)[1] + ")"
        elif cat == "stale-extent":
            if st in LIVE:
                ruling, reason = "reextent", "stored extent differs from the exploration at today's starts: " + det
            else:
                reason = "excluded; its stored extent is not used"
        elif cat == "string-start":
            ruling, reason = f"data {r['related']}", f"not code: {det}; the code before it jumps over it"
        elif cat == "added":
            lj = [int(t, 16) for t in re.findall(r"0x[0-9a-f]{8}", det.split(";")[0])]
            le = [int(t, 16) for t in re.findall(r"0x[0-9a-f]{8}", det.split(";")[1])]
            body = an.explore(x)
            if len(body.insns) == 1 and next(iter(body.insns.values())).mn in ("ret", "retn"):
                src_ = sorted(set(lj) | set(le))
                parent = f"0x{src_[0]:08x}" if src_ else "0x%08x" % max(s for s in live_starts if s < x)
                ruling, reason = (f"data {parent}", "undo: a lone `ret` shared by its jumpers is a shared epilogue, "
                                  "not a function (a caller cannot tail-call it and keep its return value)")
            elif "covered mid-instruction" in det:
                ruling, reason = f"data {r['related']}", "undo: added this phase, but it lies mid-instruction in a live body"
            elif r["ghidra"]:
                reason = f"kept: Ghidra has a function here ({r['ghidra']})"
            elif len(set(lj) | set(le)) >= 2:
                # an added start owns its own bytes, so it has no container here: what counts is two
                # distinct live functions reaching it (fixed 2026-12-10; the old "other than its
                # container" test was always true and kept tails cut out of a single function)
                reason = f"kept: reached from {len(set(lj) | set(le))} live functions ({det.split(';')[0]})"
            elif lj and x % 16 == 0:
                reason = f"kept: tail-called from {det.split(';')[0][13:]} and 16-byte aligned"
            else:
                src_ = sorted(set(lj) | set(le))
                parent = r["related"] or (f"0x{src_[0]:08x}" if src_ else "0x%08x" % max(s for s in live_starts if s < x))
                ruling, reason = (f"data {parent}",
                                  f"undo: an added start reached from fewer than two live functions and not a "
                                  f"Ghidra function; it goes back into {parent} ({det})")
        elif cat == "upstream-only":
            if scantxt:
                reason = f"upstream excluded it; here a jump-table case label ({scantxt}) with no function start; on record in progress/ledger-upstream-d71cbd4.txt"
            else:
                reason = ("upstream excluded it; no source here sees a function (" + det.split("; ", 1)[1] +
                          "); on record in progress/ledger-upstream-d71cbd4.txt")
        res.append({"category": cat, "addr": r["addr"], "related": r["related"] if cat == "fallthrough" else "",
                    "ruling": ruling, "reason": reason})
    with (out / "rulings.tsv").open("w", encoding="utf-8", newline="\n") as fh:
        w = csv.DictWriter(fh, ["category", "addr", "related", "ruling", "reason"], delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(res)
    import collections
    print(dict(collections.Counter((x["category"], x["ruling"].split(" ")[0] or "(none)") for x in res)))


if __name__ == "__main__":
    main()
