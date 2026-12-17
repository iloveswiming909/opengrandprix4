#!/usr/bin/env python3
"""Name proposals from GP4PP's addresses for this GP4.exe build (read-only).

GP4PP (github.com/Oggo87/GP4PP, MIT; clone at ~/ref/GP4PP) declares the GP4 addresses it calls
or reads as `DWORD <name> = 0x...;` (and a few `addressToValue<T>(0x...)` reads). This tool takes
every such named address, skips patch-site names (…StartAddress, …JumpBackAddress, …Patch…,
…Operands, UnkFunction…, meth_0x…), checks it against the frozen ledger and writes
docs/names/proposed-gp4pp.tsv:

  address  name  kind  evidence  confidence

kind is `function` when the address is a function start in the ledger, `global` when it is in a
data section and accepted/analysed code refers to it (func_globals), `code` (a mid-function
address: not proposed) otherwise. Confidence: high when GP4PP calls the function (or reads the
global) with that role and the ledger agrees on the start; medium when the GP4PP name is generic.
Existing ledger names are reported and never overridden.

    python tools/laptop_names_gp4pp.py
"""
from __future__ import annotations

import csv
import pathlib
import re
import sqlite3
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from gp4re.binary import Binary  # noqa: E402
from gp4re.paths import find_exe  # noqa: E402
from laptop_names_common import write_names  # noqa: E402
from laptop_freshness import states_now, exported_src, LABEL_FROZEN  # noqa: E402

GP4PP = pathlib.Path.home() / "ref/GP4PP"
LEDGER = ROOT / "state/backups/gp4re.20261208-laptop-frozen.sqlite"
OUT = ROOT / "docs/names/proposed-gp4pp.tsv"
DECL = re.compile(r"\bDWORD\s+([A-Za-z_]\w*)\s*=\s*(0x[0-9A-Fa-f]{8})\s*;")
SKIP = re.compile(r"(StartAddress\d*|JumpBack\w*|Patch\w*|Operands|^UnkFunction\d*$|^meth_0x|^shader|Address$)", re.I)
GENERIC = re.compile(r"(^(Unk|unk|field|ptr[A-Z]?)|Addr_0x)")
# Where the body contradicts GP4PP's name (the name describes GP4PP's hook, not the function), the behaviour wins:
# addr -> (name, evidence, confidence). Laptop session 26 (2026-12-17), desktop finding in
# docs/SESSION-2026-12-11-desktop-p3.md (0x005db088 is sprintf(buf, "%d", S) at its GetFont call).
BEHAVIOUR = {
    0x005DB088: ("sprintf",
                 "the body is the VC6 CRT sprintf: a string FILE on the stack (_ptr = _base = buf, _cnt = 0x7fffffff, "
                 "_flag = 0x42 _IOWRT|_IOSTRG), _output(&f, fmt, &args) (0x005e0129), then the terminator "
                 "(--_cnt >= 0 ? *_ptr = 0 : _flsbuf(0, &f), 0x005e0011), returns _output's count; 133 callers "
                 "(e.g. GetFont 0x005b9740 with \"%d\" at 0x00642998). GP4PP's `ReplaceWildCards` names its own hook "
                 "at the game's asset-path sprintf calls (it calls 0x005db088 only as a \"dummy call\" before its "
                 "wildcard code), not this function. Library code (AGENTS.md rule 9): stays excluded",
                 "high"),
}


def gp4pp_decls():
    """addr -> (GP4PP name, [file:line, ...]) for every `DWORD <name> = 0x...` declaration kept."""
    seen = {}
    for path in sorted(GP4PP.rglob("*.[ch]*")):
        if ".git" in path.parts:
            continue
        for ln, line in enumerate(path.read_text(encoding="latin-1").splitlines(), 1):
            for m in DECL.finditer(line):
                name, addr = m.group(1), int(m.group(2), 16)
                if SKIP.search(name):
                    continue
                rel = f"{path.relative_to(GP4PP)}:{ln}"
                if addr in seen:
                    seen[addr][1].append(rel)
                    continue
                seen[addr] = (name, [rel])
    return seen


def main():
    db = sqlite3.connect(f"file:{LEDGER}?mode=ro", uri=True)
    funcs = {a: s for a, s in db.execute("select addr, size from functions")}
    state = states_now(dict(db.execute("select addr, state from ledger")))  # per progress/ledger.txt
    names = dict(db.execute("select addr, name from names"))
    grefs = {}
    for a, n in db.execute("select gaddr, count(*) from func_globals group by gaddr"):
        grefs[a] = n
    b = Binary.load(find_exe())
    rows, seen = [], gp4pp_decls()
    # rule (c), owner answer 2026-12-10 (8): the binary's own string beats a community name
    from laptop_names_strings import build_rows
    strname = {int(r[0], 16): r[1] for r in build_rows(db) if r[0] != "-" and r[4] in ("high", "medium")}
    import subprocess
    commit = subprocess.run(["git", "-C", str(GP4PP), "rev-parse", "--short", "HEAD"], capture_output=True, text=True).stdout.strip()
    for addr, (name, refs) in sorted(seen.items()):
        sec = b.section_of(addr)
        if addr in funcs:
            kind = "function"
            ev = f"GP4PP {', '.join(refs)} (`DWORD {name}`), used by its patch code; ledger function start ({state.get(addr) or 'not queued'})"  # the label is in docs/names/README.md
        elif sec is not None and not sec.executable:
            kind = "global"
            ev = f"GP4PP {', '.join(refs)} (`DWORD {name}`); {sec.name} data, referred to by {grefs.get(addr, 0)} function(s) in the ledger"
        else:
            kind = "code"
            ev = f"GP4PP {', '.join(refs)}: not a function start in the ledger; not proposed"
        conf = "medium" if GENERIC.search(name) or kind == "code" else "high"
        if kind == "global" and not grefs.get(addr):
            conf = "medium"
        if addr in names:
            ev += f"; ledger already names it {names[addr]}"
            conf = "existing" if names[addr] != name else "agrees"
        if strname.get(addr) and strname[addr] != name and conf in ("high", "medium"):
            ev += f"; the binary's own string names it `{strname[addr]}` (proposed-strings.tsv), which wins (rule (c)): kept as an alias"
            conf = "alias"
        if addr in BEHAVIOUR:
            bname, bev, conf = BEHAVIOUR[addr]
            ev = f"{bev}; GP4PP {', '.join(refs)} (`DWORD {name}`) is kept as evidence only; ledger state {state.get(addr) or 'not queued'}"
            if addr in names and names[addr] != bname:
                ev += f"; ledger names it {names[addr]} (to be renamed)"
            name = bname
        rows.append((f"0x{addr:08x}", name, kind, ev, conf))
    write_names(OUT, (r for r in rows if r[2] != "code"))  # with the ident column (A3)
    from collections import Counter
    c = Counter((r[2], r[4]) for r in rows)
    print(f"{OUT.relative_to(ROOT)}: {sum(1 for r in rows if r[2] != 'code')} rows (GP4PP {commit[:40]}); " +
          ", ".join(f"{k}/{v} {n}" for (k, v), n in sorted(c.items())))


if __name__ == "__main__":
    sys.exit(main())
