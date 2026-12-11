"""N8: group the accepts that fail the wider C6 comparison by the caller that makes the register live.

For each failing function f and each failing register r (from build/c6/fails.tsv), walk the
liveness call sites upward (gp4re/liveness.py): a site whose caller reads r after the call (set A)
is a root; a site that passes r on through the caller's `ret` (set B) continues at the caller if r
is live out of it; a function with unknown callers whose full set holds r is a root too ("unknown
callers"). The nearest roots name the group. Read only; writes a tsv.

    python tools/n8_groups.py build/c6/fails.tsv --out docs/c6/n8-groups.tsv
"""
from __future__ import annotations

import argparse
import csv
import re
import struct
import sys
from collections import Counter, defaultdict, deque
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))

from gp4re import db as dbm, liveness as L  # noqa: E402

REG_RE = re.compile(r"\b(eax|ecx|edx|ebx|esi|edi|ebp|cf|pf|af|zf|sf|of)\b(?= \(read by a caller| \(read)")


def program(con):
    from gp4re.verify import gp4_binary
    gb = gp4_binary()
    fn = {r[0]: (r[1], r[2], r[3] or "", r[4] or "") for r in
          con.execute("SELECT addr, end_addr, kind, style, source FROM functions")}
    jt: dict[int, list[int]] = {}
    for f, table, n in con.execute("SELECT addr, table_addr, n FROM jtables"):
        try:
            jt.setdefault(f, []).extend(struct.unpack("<%dI" % n, gb.read(table, 4 * n)))
        except Exception:
            pass
    lo = min(s.va for s in gb.sections)
    hi = max(s.end for s in gb.sections)
    image = bytearray(hi - lo)
    for s in gb.sections:
        try:
            image[s.va - lo: s.end - lo] = gb.read(s.va, s.end - s.va)
        except Exception:
            pass
    p = L.Program(gb.read, fn, jt, (lo, bytes(image)), set(gb.imports))
    p.ret_pop = {a: rp or 0 for a, rp in con.execute("SELECT addr, ret_pop FROM functions")}
    return p


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("fails")
    ap.add_argument("--out", required=True)
    a = ap.parse_args()
    con = dbm.connect(readonly=True)
    p = program(con)
    p.solve()
    p.second_pass()
    res = p.solve()
    sites, _stray = p.sites()
    out = {f: v["live"] for f, v in res.items()}
    unknown = {f for f, v in res.items() if v["unknown"]}
    ab: dict[tuple[int, int], tuple[int, int]] = {}

    def site_ab(caller, ret):
        if ret < 0:
            return 0, L.ALL
        if (caller, ret) not in ab:
            ab[(caller, ret)] = p.walk(ret, p.fn[caller][0], caller)
        return ab[(caller, ret)]

    def reader(caller: int, ret: int, bit: int) -> str:
        """Approximate: the first thing on some path from `ret` that reads `bit` before writing it
        (an instruction, a direct callee whose live-in has it, a call table)."""
        end = p.fn[caller][0]
        todo, seen, n = [ret], set(), 0
        while todo and n < 400:
            pc = todo.pop(0)
            while caller <= pc < end and pc not in seen and n < 400:
                seen.add(pc)
                n += 1
                ins = p.insn(pc)
                if ins is None:
                    return f"undecodable@0x{pc:08x}"
                if ins.kind == "call" and ins.target in p.fn:
                    if p.live_in(ins.target) & bit:
                        return f"callee 0x{ins.target:08x}"
                    if p.must_write(ins.target) & bit:
                        break
                elif ins.kind == "icall":
                    tbl = p.icall_table(pc, caller)
                    if tbl:
                        if any(p.live_in(t) & bit for t in tbl):
                            return f"table@0x{pc:08x} ({sum(1 for t in tbl if p.live_in(t) & bit)}/{len(tbl)} entries read it)"
                    elif ins.reads & bit:
                        return f"icall@0x{pc:08x}"
                elif ins.reads & bit and not (ins.opreg and ins.mn == "push"):
                    return f"insn@0x{pc:08x} {ins.mn}"
                if ins.writes & bit:
                    break
                if ins.kind in ("ret", "stop", "ijmp", "ijmp_iat"):
                    break
                if ins.kind == "jmp":
                    if caller <= (ins.target or 0) < end:
                        pc = ins.target
                        continue
                    return f"tail 0x{(ins.target or 0):08x}"
                if ins.kind == "jcc":
                    todo.append(ins.target)
                pc += ins.size
        return "save/restore or long path"

    def ultimate(caller: int, ret: int, bit: int) -> str:
        """Follow `callee X` readers into X's own body until an instruction or table reads the bit."""
        chain, at, start = [], caller, ret
        for _ in range(8):
            r = reader(at, start, bit)
            chain.append(r)
            if not r.startswith("callee "):
                break
            at = start = int(r.split()[1], 16)
        last = chain[-1]
        own = ""
        m = re.search(r"@0x([0-9a-f]+)", last)
        if m:
            o = p.owner(int(m.group(1), 16))
            own = f" in 0x{o:08x}" if o else ""
        return " > ".join(chain) + own

    def roots(f: int, bit: int) -> list[str]:
        found, seen, q = [], {f}, deque([f])
        while q and len(found) < 6:
            t = q.popleft()
            if t in unknown and p.full_set(t) & bit:
                found.append(f"0x{t:08x}:unknown-callers")
            for caller, ret in sites.get(t, []):
                A, B = site_ab(caller, ret)
                if A & bit:
                    found.append(f"0x{caller:08x}:reads:{ultimate(caller, ret, bit)}")
                elif B & bit and out.get(caller, 0) & bit and caller not in seen:
                    seen.add(caller)
                    q.append(caller)
        return found or ["?"]

    rows = []
    with open(a.fails, encoding="utf-8") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            addr = int(r["addr"], 16)
            regs = sorted(set(REG_RE.findall(r["mismatch"]))) or ["?"]
            for reg in regs:
                rs = roots(addr, L.BIT[reg]) if reg in L.BIT else ["?"]
                rows.append({"addr": r["addr"], "reg": reg, "gate": r["gate"], "root": rs[0], "reader": rs[0].split(":", 2)[2] if rs[0].count(":") == 2 else "",
                             "roots": " ".join(rs), "mismatch": r["mismatch"][:200]})
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    with open(a.out, "w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, ["addr", "reg", "gate", "root", "reader", "roots", "mismatch"], delimiter="\t")
        w.writeheader()
        w.writerows(rows)
    by = defaultdict(set)
    for r in rows:
        by[r["root"]].add(r["addr"])
    for k, v in sorted(by.items(), key=lambda kv: -len(kv[1])):
        print(f"{len(v):4}  {k}")


if __name__ == "__main__":
    main()
