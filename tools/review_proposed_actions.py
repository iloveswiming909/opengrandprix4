"""Review the laptop's docs/t3/proposed-actions.tsv against the desktop's ledger and rulings.

    python tools/review_proposed_actions.py [--apply]

Writes docs/boundaries/proposed-actions-review.tsv: every proposed row with a decision (apply /
done / reject) and the reason. Deterministic, no tokens. Decisions:

  exclude-compiler   apply when the bytes are `mov eax, FuncInfo; jmp ...` and the FuncInfo starts
                     with the magic 0x19930520 and the row is excluded: re-kind 'compiler'
  merge-eh-block     apply when the row is excluded and the parent is a functions row: record the
                     parent in `why` (an EH funclet is part of the parent's non-contiguous body,
                     never a function); the state stays excluded and the kind is kept
  absorb-start       apply when the start is excluded, game scope, and its owner is not accepted /
                     accepted-runtime / deferred (a verified owner keeps the shape it was verified
                     with; phase 1 rule); then kind data + reextent of the owner. Live starts,
                     library rows and verified owners are rejected with the reason
  grow-extent        done when the owner's exploration already covers the block; otherwise reject
                     (the analyzer cannot reach it from the owner by direct control flow, so a
                     re-extent changes nothing; jump-table blocks are tools/fix_switches.py's)
  register-second-entry  done when the entry is already a live function; apply (reinclude as
                     todo) when it is excluded with "reason not exported", game scope, and the
                     evidence has a call, vtable or source reference; otherwise reject
  add-start          apply for game rows with a call reference; reject data lookalikes and library
  mark-noreturn      done: no ledger change needed, the rulings already leave the fall-throughs
                     that end in these calls (they come from excluded fragments)
Library-scope rows are rejected throughout (library code is excluded wholesale, rule 9).
"""
from __future__ import annotations

import argparse
import csv
import json
import sqlite3
import struct
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))

from gp4re.analyze import Analyzer           # noqa: E402
from gp4re.verify import gp4_binary          # noqa: E402

VERIFIED = ("accepted", "accepted-runtime", "deferred")
LIVE = ("todo", "deferred", "claimed", "accepted", "accepted-runtime")


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args()
    rows = list(csv.DictReader((ROOT / "docs" / "t3" / "proposed-actions.tsv").open(encoding="utf-8"), delimiter="\t"))
    con = sqlite3.connect(ROOT / "state" / "gp4re.sqlite")
    b = gp4_binary()
    led = {r[0]: {"kind": r[1], "state": r[2] or "", "why": r[3] or ""} for r in con.execute(
        "SELECT f.addr, f.kind, l.state, l.why FROM functions f LEFT JOIN ledger l USING(addr)")}
    an = Analyzer(b, log=lambda *x: None)
    an.starts = {x for x, v in led.items() if v["kind"] != "data"}
    bodies = {}
    gp = ROOT / "analysis" / "ghidra_functions.jsonl"
    ghidra = {json.loads(l)["addr"] for l in gp.open()} if gp.exists() else set()

    def covers(owner, x):
        if owner not in bodies:
            f = an.explore(owner)
            bodies[owner] = {k for va, i in f.insns.items() for k in range(va, va + i.size)}
        return x in bodies[owner]

    out = []
    for r in rows:
        act, x, scope, ev = r["action"], int(r["addr"], 16), r["scope"], r["evidence"]
        tg = [int(t, 16) for t in r["target"].split(",") if t]
        v = led.get(x, {"kind": None, "state": "", "why": ""})
        dec, why, plan = "reject", "", None
        if scope == "library" and act != "exclude-compiler":
            why = "library scope: excluded wholesale (rule 9); nothing reconstructed changes"
        elif act == "exclude-compiler":
            raw = b.read(x, 10)
            fi = struct.unpack_from("<I", raw, 1)[0] if raw[:1] == b"\xb8" else None
            magic = struct.unpack("<I", b.read(fi, 4))[0] if fi and b.section_of(fi) else None
            if raw[:1] == b"\xb8" and raw[5:6] == b"\xe9" and magic == 0x19930520 and v["state"] == "excluded":
                if v["kind"] == "compiler":
                    dec, why = "done", "already kind compiler"
                else:
                    dec, why, plan = "apply", f"verified: mov eax,0x{fi:08x} (FuncInfo magic 0x19930520); jmp", ("kind", "compiler", f"compiler: eh stub (__ehhandler, FuncInfo 0x{fi:08x})")
            else:
                why = f"bytes do not verify as an __ehhandler stub (state {v['state']}, magic {magic and hex(magic)})"
        elif act == "merge-eh-block":
            p = tg[0] if tg else None
            if v["state"] == "excluded" and p in led:
                dec, why, plan = "apply", f"EH funclet of 0x{p:08x}: recorded as part of its parent; stays excluded", ("why", None, f"eh block of 0x{p:08x} (catch/unwind/SEH funclet: part of the parent's non-contiguous body, not a function)")
            else:
                why = f"state {v['state'] or 'none'} / parent {'known' if p in led else 'unknown'}: not applied"
        elif act == "absorb-start":
            o = tg[0] if tg else None
            os_ = led.get(o, {}).get("state", "")
            if v["state"] != "excluded":
                e = [f"{k} from 0x{src:08x}" for src, k in con.execute("SELECT src, kind FROM edges WHERE dst=?", (x,))][:3]
                why = (f"start is {v['state']}: a live function on the desktop"
                       f"{' (Ghidra function)' if x in ghidra else ''}{'; ledger ' + ', '.join(e) if e else ''}; not absorbed")
            elif v["kind"] == "data":
                dec, why = "done", "already absorbed (kind data)"
            elif os_ in VERIFIED:
                why = f"owner 0x{o:08x} is {os_}: verified with its current extent; absorbing would change its shape (phase 1 rule); regrouping waits for the readability pass"
            elif o is None or o not in led:
                why = "owner unknown"
            else:
                dec, why, plan = "apply", f"false start (laptop: {ev.split(';')[0][:60]}); owner 0x{o:08x} is {os_ or 'excluded'}", ("absorb", o, None)
        elif act == "grow-extent":
            hit = [o for o in tg if o in led and covers(o, x)]
            if hit:
                dec, why = "done", f"already inside 0x{hit[0]:08x}'s explored body"
            elif any(led.get(o, {}).get("state") == "excluded" for o in tg):
                why = "owner excluded: not reconstructed"
            else:
                why = "the analyzer does not reach it from the owner by direct control flow; a re-extent changes nothing (jump-table blocks: tools/fix_switches.py)"
        elif act == "register-second-entry":
            strong = any(k in ev for k in ("call:", "vtable:", "src:"))
            if v["state"] in LIVE:
                dec, why = "done", f"already its own function ({v['state']})"
            elif v["state"] == "excluded" and "reason not exported" in v["why"] and strong and v["kind"] == "game":
                dec, why, plan = "apply", "real second entry with a call/vtable/source reference, excluded upstream without a reason: reinclude as todo", ("reinclude", None, None)
            elif v["state"] == "excluded":
                why = f"excluded with a reason ({v['kind']}: {v['why'][:60]}) or only weak evidence; kept"
            else:
                why = f"state {v['state'] or 'none'}"
        elif act == "add-start":
            if x in led:
                dec, why = "done", f"already a row ({v['state']}/{v['kind']})"
            elif "call:" in ev:
                dec, why, plan = "apply", f"called ({ev[:40]}): a function start", ("add", tg[0] if tg else None, None)
            else:
                why = "only data-pointer/immediate references (a data lookalike)"
        elif act == "mark-noreturn":
            dec, why = "done", "agreed: the fall-throughs ending in calls to it come from excluded fragments and are left (docs/boundaries/rulings.tsv); no ledger change"
        out.append({**r, "decision": dec, "reason": why, "_plan": plan})

    with (ROOT / "docs" / "boundaries" / "proposed-actions-review.tsv").open("w", encoding="utf-8", newline="\n") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["action", "addr", "target", "scope", "confidence", "decision", "reason"])
        for o in out:
            w.writerow([o["action"], o["addr"], o["target"], o["scope"], o["confidence"], o["decision"], o["reason"]])
    import collections
    print(json.dumps({f"{k[0]}:{k[1]}": n for k, n in collections.Counter((o["action"], o["decision"]) for o in out).items()}))
    if not a.apply:
        return
    from goal_restore import backup
    print("backup", backup(con, "proposed-actions"))
    now = time.time()
    regrow, force, adds = set(), set(), []
    with con:
        for o in out:
            if o["decision"] != "apply":
                continue
            x = int(o["addr"], 16)
            kind, arg, why = o["_plan"]
            if kind == "kind":
                con.execute("UPDATE functions SET kind=? WHERE addr=?", (arg, x))
                con.execute("UPDATE ledger SET why=?, updated=? WHERE addr=?", (why, now, x))
            elif kind == "why":
                con.execute("UPDATE ledger SET why=?, updated=? WHERE addr=?", (why, now, x))
            elif kind == "absorb":
                con.execute("UPDATE functions SET kind='data' WHERE addr=?", (x,))
                con.execute("UPDATE ledger SET why=?, updated=? WHERE addr=?",
                            (f"false start (absorb into 0x{arg:08x}, laptop proposed-actions): {o['evidence'][:200]}", now, x))
                regrow.add(arg)
            elif kind == "reinclude":
                con.execute("UPDATE ledger SET state='todo', why=NULL, updated=? WHERE addr=?", (now, x))
                force.add(x)
            elif kind == "add":
                adds.append((x, arg))
                continue
            con.execute("INSERT INTO events(ts, addr, agent, event, detail) VALUES(?,?,?,?,?)",
                        (now, x, "lead", "boundary_ruling", json.dumps({"ruling": f"laptop {o['action']}",
                                                                         "reason": o["reason"]})))
    py = sys.executable
    for x, cont in adds:
        subprocess.run([py, "tools/add_starts.py", "--why", "boundary ruling: laptop proposed add-start (called)", f"0x{x:08x}"], cwd=ROOT, check=True)
        if cont:
            force.add(cont)
    if regrow:
        subprocess.run([py, "tools/reextent.py", "--apply", *[f"0x{x:08x}" for x in sorted(regrow)]], cwd=ROOT, check=True)
    if force:
        subprocess.run([py, "tools/reextent.py", "--force", "--apply", *[f"0x{x:08x}" for x in sorted(force)]], cwd=ROOT, check=True)
    print(f"applied: {sum(o['decision'] == 'apply' for o in out)} rows; regrown {len(regrow)}, forced {len(force)}, added {len(adds)}")


if __name__ == "__main__":
    main()
