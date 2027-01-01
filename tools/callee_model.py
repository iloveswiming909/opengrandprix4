"""What a callee model must cover (gp4re/calleemodel.py): facts for one or more callees of a target.

    python tools/callee_model.py <target> <callee> [<callee> ...]
    python tools/callee_model.py --callee <callee> [...]          # the callee's own facts only

For each callee: the registers it (or a callee of its) may read before writing (the entry's ``in``
must list them), its ret pop, whether it is a pushal/popal bridge (keeps every register), and every
global that the target refers to and the callee's call tree may write (``writes`` must cover each one
the target reads again after the call). Read-only; writes through pointers are not seen.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

import capstone  # noqa: E402
from capstone import x86 as X  # noqa: E402


def program():
    import struct
    from gp4re import db as dbm, liveness
    from gp4re.verify import gp4_binary
    con, gb = dbm.connect(), gp4_binary()
    fn = {r[0]: (r[1], r[2], r[3] or "", r[4] or "") for r in
          con.execute("SELECT addr, end_addr, kind, style, source FROM functions")}
    jt, tables = {}, {}
    for f, table, n in con.execute("SELECT addr, table_addr, n FROM jtables"):
        try:
            tables.setdefault(f, {})[table] = list(struct.unpack("<%dI" % n, gb.read(table, 4 * n)))
            jt.setdefault(f, []).extend(tables[f][table])
        except Exception:
            pass
    p = liveness.Program(gb.read, fn, jt, (gb.sections[0].va, b""), set(gb.imports))
    p.import_pop = {slot: 4 * liveness.IMPORT_ARGS[n] for slot, name in gb.imports.items()
                    if (n := name.split("!", 1)[-1]) in liveness.IMPORT_ARGS}
    p.resolve_pops({a: rp for a, rp in con.execute("SELECT addr, ret_pop FROM functions")})
    p.lib_rows, p.fragments = liveness.ledger_view(con, fn)
    p.jt_tables = tables
    return con, gb, fn, p


def tree(con, root: int) -> set[int]:
    seen, todo = set(), [root]
    while todo:
        a = todo.pop()
        if a not in seen:
            seen.add(a)
            todo += [d for (d,) in con.execute("SELECT dst FROM edges WHERE src=?", (a,))]
    return seen


def main(argv: list[str]) -> int:
    from gp4re import liveness
    if len(argv) < 2:
        print(__doc__)
        return 2
    target = None if argv[0] == "--callee" else int(argv[0], 16)
    con, gb, fn, p = program()
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    own = sorted(g for (g,) in con.execute("SELECT gaddr FROM func_globals WHERE addr=?", (target or 0,)))
    cache: dict[int, list] = {}

    def body(a):
        if a not in cache:
            end = fn[a][0] if a in fn else a
            cache[a] = list(md.disasm(gb.read(a, end - a), a)) if end > a else []
        return cache[a]
    for c in (int(x, 16) for x in argv[1:]):
        reads = liveness.names(p.live_in(c))
        ins = body(c)
        bridge = bool(ins) and ins[0].mnemonic == "pushal"
        pops = sorted({i.op_str for i in ins if i.mnemonic == "ret"})
        whole = tree(con, c)
        writes: dict[int, set[int]] = {}
        for f in whole:
            for i in body(f):
                for op in i.operands:
                    if op.type == X.X86_OP_MEM and op.access & capstone.CS_AC_WRITE:
                        d = op.mem.disp & 0xFFFFFFFF
                        if d >= 0x5F0000:
                            for g in own:
                                if g < d + op.size and d < g + 4 or (op.mem.base or op.mem.index) and d <= g < d + 0x40:
                                    writes.setdefault(g, set()).add(f)
        print(f"{c:#010x} size {len(ins)} insns, tree {len(whole)}: reads {' '.join(reads) or '-'}; "
              f"ret {pops or '-'}{'; pushal bridge' if bridge else ''}")
        for g, fs in sorted(writes.items()):
            print(f"    may write {g:#010x} ({', '.join(f'{f:#x}' for f in sorted(fs)[:4])})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
