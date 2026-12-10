"""Caller liveness (C6) over the accepted functions: what the emu gate compared before and compares now,
and what the hook restored before (gp4re/preserve.py alone) and restores now.

    python tools/liveness_report.py [--out build/liveness]

Writes <out>/report.tsv (one row per accepted function) and <out>/summary.json, and prints the
summary. `grows` = the new set compares a register bit or flag the old one did not (these need a
regress, phase 4 step 6); `shrinks` = it drops some (regs routines whose callers never read them).
Before C6: regs compared all seven GPRs and six flags (minus specs/flag_exempt.json); compiled
conventions the declared return and ebx/esi/edi/ebp.
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from gp4re import db as dbm, liveness as L                 # noqa: E402
from gp4re.preserve import preserved                       # noqa: E402
from gp4re.verify import accepted_source, gp4_binary       # noqa: E402

FULL = 0xFFFFFFFF


def old_set(sp, flag_exempt: set[str]) -> tuple[dict, set]:
    if sp.conv == "regs":
        return {r: FULL for r in L.REGS}, set(L.FLAGS) - flag_exempt
    regs = {r: FULL for r in ("ebx", "esi", "edi", "ebp")}
    rb = L.RET_BITS.get(sp.ret, 0)
    if rb:
        regs["eax"] = rb
    if sp.ret == "i64":
        regs["edx"] = FULL
    return regs, set()


def new_set(sp, o: L.Outputs, flag_exempt: set[str]) -> tuple[dict, set, frozenset]:
    c = L.compared(sp.conv, sp.ret, o)
    regs = dict(c.regs)
    rb = L.RET_BITS.get(sp.ret, 0)
    if sp.conv != "regs" and rb:
        regs["eax"] = regs.get("eax", 0) | rb
        if sp.ret == "i64":
            regs["edx"] = FULL
    return regs, set(c.flags) - flag_exempt, c.restore


def fmt(regs: dict, flags: set) -> str:
    parts = [r if b == FULL else f"{r}&{b:#x}" for r, b in sorted(regs.items(), key=lambda x: L.REGS.index(x[0])) if b]
    return ",".join(parts + [f for f in L.FLAGS if f in flags])


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(ROOT / "build" / "liveness"))
    a = ap.parse_args()
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    con = dbm.connect()
    L.ensure(con)
    gb = gp4_binary()
    fe_path = ROOT / "specs" / "flag_exempt.json"
    fe = json.loads(fe_path.read_text()) if fe_path.exists() else {}
    rows = con.execute("SELECT l.addr, l.state, f.end_addr FROM ledger l JOIN functions f USING(addr) "
                       "WHERE l.state IN ('accepted', 'accepted-runtime') ORDER BY l.addr").fetchall()
    summ = {"accepted": len(rows), "no_source_or_spec": 0, "grows": 0, "shrinks": 0, "same": 0,
            "grows_scratch_ecx_edx": 0, "grows_flags": 0, "grows_eax": 0,
            "old_restore": 0, "new_restore": 0, "restore_kept": 0, "restore_dropped": 0, "restore_added": 0,
            "regs_flags_dropped": 0, "regs_ecx_dropped": 0, "unknown_callers": 0}
    with (out / "report.tsv").open("w", encoding="utf-8", newline="\n") as fh:
        fh.write("addr\tstate\tconv\tret\tcallers\told_compared\tnew_compared\tchange\told_restore\tnew_restore\n")
        for addr, state, end in rows:
            src = accepted_source(ROOT, addr)
            sp = L.source_spec(src[0]) if src else None
            if sp is None:
                summ["no_source_or_spec"] += 1
                continue
            o = L.outputs(addr)
            exempt = set(fe.get(f"0x{addr:08x}", {}).get("flags", []))
            oregs, oflags = old_set(sp, exempt)
            nregs, nflags, restore = new_set(sp, o, exempt)
            grow = any(nregs.get(r, 0) & ~oregs.get(r, 0) for r in L.REGS) or bool(nflags - oflags)
            shrink = any(oregs.get(r, 0) & ~nregs.get(r, 0) for r in L.REGS) or bool(oflags - nflags)
            change = "grows" if grow else ""
            change += ("+" if grow and shrink else "") + ("shrinks" if shrink else "")
            summ["grows" if grow else ("shrinks" if shrink else "same")] += 1
            if grow and shrink:
                summ["shrinks"] += 1
            if grow:
                summ["grows_scratch_ecx_edx"] += any(nregs.get(r, 0) & ~oregs.get(r, 0) for r in ("ecx", "edx"))
                summ["grows_flags"] += bool(nflags - oflags)
                summ["grows_eax"] += bool(nregs.get("eax", 0) & ~oregs.get("eax", 0))
            if sp.conv == "regs":
                summ["regs_flags_dropped"] += bool(oflags - nflags)
                summ["regs_ecx_dropped"] += bool(oregs["ecx"] & ~nregs.get("ecx", 0))
            old_r = set() if sp.conv == "regs" else preserved(gb.read, addr, end)
            summ["old_restore"] += bool(old_r)
            summ["new_restore"] += bool(restore)
            summ["restore_kept"] += bool(old_r & restore)
            summ["restore_dropped"] += bool(old_r - restore)
            summ["restore_added"] += bool(restore - old_r)
            summ["unknown_callers"] += o.unknown
            fh.write(f"0x{addr:08x}\t{state}\t{sp.conv}\t{sp.ret}\t{'unknown' if o.unknown else 'direct'}\t"
                     f"{fmt(oregs, oflags)}\t{fmt(nregs, nflags)}\t{change}\t{','.join(sorted(old_r))}\t"
                     f"{','.join(sorted(restore))}\n")
    (out / "summary.json").write_text(json.dumps(summ, indent=1) + "\n")
    print(json.dumps(summ, indent=1))


if __name__ == "__main__":
    main()
