#!/usr/bin/env python3
"""Check proposed type headers without a compiler (the laptop never compiles).

For every struct in include/gp4/types/proposed/*.h (or the files given), recompute each member's
offset from the member types and pad_ sizes (packed when inside `#pragma pack(push, 1)`,
natural x86 alignment otherwise) and check it against

  * the offset that starts the member's comment (`// 0x02c ...`),
  * the `pad_<off>` name of padding arrays,
  * every `static_assert(offsetof(T, m) == X, ...)`,
  * `static_assert(sizeof(T) == X, ...)` and the `// SIZE 0x...` annotation.

It also requires a status word (confirmed / probable / partial / provisional / declared) on every named member and an
offsetof assert for every named member. A `confirmed` member whose evidence is made only of `(decl ...)`
entries is rejected: a per-file struct declaration is not a use (evidence rule of 2026-12-09). Exit status 1 on any mismatch.

    python tools/laptop_check_layout.py [header.h ...]
"""
from __future__ import annotations

import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
SIZES = {"int8_t": 1, "uint8_t": 1, "char": 1, "bool": 1, "int16_t": 2, "uint16_t": 2,
         "wchar_t": 2, "int32_t": 4, "uint32_t": 4, "float": 4, "int": 4, "unsigned": 4,
         "double": 8, "int64_t": 8, "uint64_t": 8}
MEMBER = re.compile(r"^\s*(?:const\s+)?([A-Za-z_][\w:]*)\s*(\**)\s*([A-Za-z_]\w*)\s*((?:\[[^\]]+\])*)\s*;\s*(?://\s*(.*))?$")
STATUS = re.compile(r"\b(confirmed|probable|partial|provisional|declared)\b")
USE = re.compile(r"\((?!decl)[^)]*\b(r|w|a|rw|ww|rr|rrw|rww|rrww|wa|ra)\b")


def num(s: str) -> int:
    return int(eval(s.replace("u", "").replace("U", ""), {"__builtins__": {}}, {}))  # noqa: S307


def check(path: pathlib.Path, known: dict[str, tuple[int, int]]):
    text = path.read_text()
    errs, structs = [], {}
    packed = False
    lines = text.splitlines()
    i = 0
    while i < len(lines):
        ln = lines[i]
        if re.match(r"\s*#pragma\s+pack\(\s*push\s*,\s*1\s*\)", ln):
            packed = True
        elif re.match(r"\s*#pragma\s+pack\(\s*pop\s*\)", ln):
            packed = False
        m = re.match(r"\s*struct\s+(\w+)\s*\{", ln)
        if not m:
            i += 1
            continue
        name, off, align, members = m.group(1), 0, 1, []
        size_ann = None
        for back in range(i - 1, max(-1, i - 4), -1):
            sm = re.match(r"\s*//\s*SIZE\s+(0x[0-9a-fA-F]+)", lines[back])
            if sm:
                size_ann = int(sm.group(1), 16)
        i += 1
        while i < len(lines) and not re.match(r"\s*\};", lines[i]):
            mm = MEMBER.match(lines[i])
            if mm:
                t, ptr, mname, arr, comment = mm.groups()
                if ptr:
                    tsz = talign = 4
                elif t in SIZES:
                    tsz = talign = SIZES[t]
                elif t in known:
                    tsz, talign = known[t]
                else:
                    errs.append(f"{path.name}:{i + 1}: unknown type {t}")
                    tsz = talign = 1
                cnt = 1
                for d in re.findall(r"\[([^\]]+)\]", arr or ""):
                    cnt *= num(d)
                if not packed:
                    off = (off + talign - 1) // talign * talign
                    align = max(align, talign)
                members.append((mname, off))
                if mname.startswith("pad_"):
                    if int(mname[4:], 16) != off:
                        errs.append(f"{path.name}:{i + 1}: {mname} is at 0x{off:x}")
                else:
                    cm = re.match(r"\s*(0x[0-9a-fA-F]+)", comment or "")
                    if not cm:
                        errs.append(f"{path.name}:{i + 1}: {mname} has no offset comment")
                    elif int(cm.group(1), 16) != off:
                        errs.append(f"{path.name}:{i + 1}: {mname} comment says {cm.group(1)}, computed 0x{off:x}")
                    sm = STATUS.search(comment or "")
                    if not sm:
                        errs.append(f"{path.name}:{i + 1}: {mname} has no status (confirmed/probable/partial/provisional/declared)")
                    elif sm.group(1) == "confirmed":
                        ev = (comment or "")[sm.end():].split(" | ")[0]
                        if "decl" in ev and not USE.search(ev):
                            errs.append(f"{path.name}:{i + 1}: {mname} is confirmed on (decl) evidence only")
                off += tsz * cnt
            elif lines[i].strip() and not lines[i].strip().startswith("//"):
                errs.append(f"{path.name}:{i + 1}: cannot parse member: {lines[i].strip()}")
            i += 1
        if not packed:
            off = (off + align - 1) // align * align
        structs[name] = (off, dict(members))
        known[name] = (off, 1 if packed else align)
        if size_ann is not None and size_ann != off:
            errs.append(f"{path.name}: {name} // SIZE 0x{size_ann:x}, computed 0x{off:x}")
        i += 1

    n_off = 0
    for sm in re.finditer(r"static_assert\(\s*offsetof\(\s*(\w+)\s*,\s*([\w.]+)\s*\)\s*==\s*(0x[0-9a-fA-F]+|\d+)", text):
        s, mname, val = sm.group(1), sm.group(2), num(sm.group(3))
        n_off += 1
        got = structs.get(s, (0, {}))[1].get(mname)
        if got is None:
            errs.append(f"{path.name}: offsetof({s}, {mname}): no such member")
        elif got != val:
            errs.append(f"{path.name}: offsetof({s}, {mname}) asserts 0x{val:x}, computed 0x{got:x}")
    for sm in re.finditer(r"static_assert\(\s*sizeof\(\s*(\w+)\s*\)\s*==\s*(0x[0-9a-fA-F]+|\d+)", text):
        s, val = sm.group(1), num(sm.group(2))
        if s in structs and structs[s][0] != val:
            errs.append(f"{path.name}: sizeof({s}) asserts 0x{val:x}, computed 0x{structs[s][0]:x}")
    asserted = set(re.findall(r"offsetof\(\s*\w+\s*,\s*(\w+)\s*\)", text))
    for s, (_, mem) in structs.items():
        for mname in mem:
            if not mname.startswith("pad_") and mname not in asserted:
                errs.append(f"{path.name}: {s}::{mname} has no offsetof assert")
    named = sum(1 for _, mem in structs.values() for m in mem if not m.startswith("pad_"))
    return errs, structs, named, n_off


def main(argv):
    files = [pathlib.Path(p) for p in argv] or sorted((ROOT / "include/gp4/types/proposed").glob("*.h"))
    known, bad = {}, 0
    for f in files:
        errs, structs, named, n_off = check(f, known)
        for s, (size, _) in structs.items():
            print(f"{f.name}: struct {s} size 0x{size:x}, {named} named members, {n_off} offsetof asserts: "
                  + ("OK" if not errs else f"{len(errs)} error(s)"))
        for e in errs:
            print("  " + e)
        bad += bool(errs)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
