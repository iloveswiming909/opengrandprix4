#!/usr/bin/env python3
"""L9 (phase 6 lists), step 2: the exact substitutions for every file flagged by
tools/laptop_phase6.py (build/phase6/flags.json).

Three rules, the three that gp4re/readability.check() reports on the older accepts:

- impl   : the GP4_IMPL name (and every other use of it in the file) becomes the export's name
           (progress/symbols.txt);
- struct : the per-file `Unknown_<addr>` struct becomes the tied adopted type: its definition goes,
           `#include <gp4/types/<Header>.h>` comes in, every `Unknown_<addr>` becomes the type and
           every member use becomes the header's member;
- field  : `GP4_FIELD(type, base, off)` on a pointer of an adopted type becomes `base->member`.

A substitution is mechanical (written to docs/types/phase6-substitutions.tsv) only when it cannot
change behaviour: the header member has the same width AND the same C type as the code's access
(int == int32_t, unsigned == uint32_t, char == int8_t), the header does not mark it partial or
provisional, the adoption row lists no mismatch at that offset, and (struct) every member the code
uses maps that way, the struct is used only through pointers, with no sizeof / offsetof / indexing /
pointer arithmetic, and nested in no other struct. One exception for `field`: a store of the
literal 0 compiles to the same store for any integer or pointer type of that width (`GP4_FIELD(uint32_t, self, 0x170) = 0` ->
`self->field_170 = 0` with field_170 a void*). Anything else goes to build/phase6/not-mechanical.json
with its reason (the session note lists it).

TSV columns: addr, file, line, old, new, rule, evidence. `old` and `new` are whole source lines
(1-based `line`); in them `\\t`, `\\n` and `\\\\` stand for a tab, a newline and a backslash. A row
whose `new` is empty deletes the line. A line touched by several rules is one row (rule `impl+struct`).

    python tools/laptop_phase6_subst.py
"""
from __future__ import annotations

import csv
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO))
from gp4re import readability  # noqa: E402
from gp4re.layout_gen import _S_MEMBER, _S_OFF, _S_SIZE, _S_STRUCT  # noqa: E402

FLAGS = REPO / "build" / "phase6" / "flags.json"
TSV = REPO / "docs" / "types" / "phase6-substitutions.tsv"
NOTMECH = REPO / "build" / "phase6" / "not-mechanical.json"
SUMMARY = REPO / "build" / "phase6" / "summary.json"
TYPES = REPO / "include" / "gp4" / "types"

CANON = {"int": "int32_t", "signed": "int32_t", "signed int": "int32_t", "unsigned": "uint32_t",
         "unsigned int": "uint32_t", "char": "int8_t", "signed char": "int8_t", "unsigned char": "uint8_t",
         "short": "int16_t", "unsigned short": "uint16_t", "long": "int32_t", "unsigned long": "uint32_t",
         "DWORD": "uint32_t", "BYTE": "uint8_t", "WORD": "uint16_t"}
WIDTH = {"int8_t": 1, "uint8_t": 1, "bool": 1, "int16_t": 2, "uint16_t": 2, "int32_t": 4, "uint32_t": 4,
         "float": 4, "double": 8, "int64_t": 8, "uint64_t": 8}
STATUS_RE = re.compile(r"0x[0-9a-fA-F]+\s+(confirmed|probable|partial|declared|provisional)\b")


def canon(t: str) -> str:
    t = " ".join(t.replace("const", " ").split())
    t = re.sub(r"\s*\*", "*", t)
    base = t.rstrip("*")
    return CANON.get(base, base) + "*" * (len(t) - len(base))


def width(t: str) -> int | None:
    return 4 if t.endswith("*") else WIDTH.get(t)


# ------------------------------------------------------------------ adopted headers, with names
def headers() -> dict[str, dict]:
    """{struct: {base, size, header, members: [{name, ctype, dims, off, status}]}} of every adopted header."""
    out = {}
    for h in sorted(TYPES.glob("*.h")):
        text = h.read_text(encoding="utf-8")
        cur = None
        u_runs = None          # inside `union {`: cumulative uoff per open run ([] = broken)
        for line in text.splitlines():
            m = _S_STRUCT.match(line)
            if m:
                cur = out.setdefault(m.group(1), {"base": m.group(2), "size": None, "header": h.name, "members": [], "unions": []})
                u_runs = None
                continue
            if cur is not None and line.startswith("}"):
                cur = None
                u_runs = None
                continue
            if cur is not None:
                if re.match(r"\s*union\s*\{", line):
                    u_runs = [0]
                    u_grp = []
                    cur["unions"].append(u_grp)
                    continue
                if u_runs is not None:
                    if re.match(r"\s*struct\s*\{", line):
                        u_runs.append(0)
                        continue
                    if line.strip() == "};":
                        u_runs.pop()       # ends an inner `struct {}` run, or the union itself
                        if not u_runs:
                            u_runs = None
                        continue
                mm = _S_MEMBER.match(line)
                if mm:
                    ctype, name, dims, comment = mm.groups()
                    st = STATUS_RE.search(comment or "")
                    mem = {"name": name, "ctype": canon(ctype),
                           "dims": [int(d, 0) for d in re.findall(r"\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]", dims or "")],
                           "off": None, "status": st.group(1) if st else "unmarked"}
                    cur["members"].append(mem)
                    if u_runs is not None and u_runs[-1] is not None:
                        # members of an inner `struct {}` run advance sequentially; members
                        # declared directly on the union are alternatives, each at uoff 0
                        mem["uoff"] = u_runs[-1] if len(u_runs) > 1 else 0
                        u_grp.append(mem)
                        if len(u_runs) > 1:
                            w = width(mem["ctype"])
                            if w is None:
                                u_runs[-1] = None     # unknown member size: the run's uoffs stop here
                            else:
                                cnt = 1
                                for d in mem["dims"]:
                                    cnt *= d
                                u_runs[-1] += w * cnt
        for sname, f, off in _S_OFF.findall(text):
            for mem in out.get(sname, {}).get("members", []):
                if mem["name"] == f:
                    mem["off"] = int(off, 0)
        for sname, n in _S_SIZE.findall(text):
            if sname in out:
                out[sname]["size"] = int(n, 0)
        # union members carry no asserts: off = the union's base + their running uoff, the
        # base taken from any member of the same union an assert resolved
        for s in out.values():
            for grp in s.pop("unions", []):
                for mem in grp:
                    if mem.get("off") is not None and mem.get("uoff") is not None:
                        base = mem["off"] - mem["uoff"]
                        for m2 in grp:
                            if m2["off"] is None:
                                m2["off"] = base + m2["uoff"]
                        break
    return out


def flat(hs: dict, name: str, at: int = 0, prefix: str = "", status: str | None = None) -> list[dict]:
    """Every scalar/pointer slot of `name`: {off, ctype, path, status, header}. Bases first;
    embedded structs give `a.b`, arrays `a[k]`."""
    s = hs[name]
    out = []
    if s["base"] and s["base"] in hs:
        out += flat(hs, s["base"], at, prefix, status)
    for m in s["members"]:
        if m["off"] is None or m["name"].startswith(("pad", "_pad")):
            continue
        st = status or m["status"]
        count = 1
        for d in m["dims"]:
            count *= d
        ct = m["ctype"]
        if ct in hs and not ct.endswith("*"):
            step = hs[ct]["size"] or 0
            for k in range(count):
                p = f"{prefix}{m['name']}" + (f"[{k}]" if m["dims"] else "") + "."
                out += flat(hs, ct, at + m["off"] + k * step, p, st)
            continue
        w = width(ct)
        if w is None:
            continue
        for k in range(count):
            out.append({"off": at + m["off"] + k * w, "ctype": ct, "header": s["header"], "status": st,
                        "path": f"{prefix}{m['name']}" + (f"[{k}]" if m["dims"] else ""),
                        "whole": f"{prefix}{m['name']}", "array": bool(m["dims"])})
    return out


# ------------------------------------------------------------------ adoption rows (the evidence)
def adoption_rows() -> dict[int, list[dict]]:
    out = defaultdict(list)
    for p in sorted((REPO / "docs" / "types").glob("adoption-*.tsv")):
        stem = p.stem[len("adoption-"):]
        with p.open(encoding="utf-8") as fh:
            for r in csv.DictReader(fh, delimiter="\t"):
                r["_type"] = (r.get("class") or "").strip() or stem
                r["_list"] = p.name
                out[int(r["function"], 16)].append(r)
    return out


def mismatch_offs(row: dict) -> set[int]:
    return {int(x, 16) for x in re.findall(r"(0x[0-9a-fA-F]+)\s+\w", row.get("mismatches") or "")}


def row_evidence(rows: list[dict], t: str) -> tuple[str, set[int]]:
    mine = [r for r in rows if r["_type"] == t]
    if not mine:
        return "", set()
    bad = set()
    for r in mine:
        bad |= mismatch_offs(r)
    r = mine[0]
    who = r.get("class") or r.get("base") or t
    return f"{r['_list']} {r['function']} {who} ({r['kind']})", bad


# ------------------------------------------------------------------ per-file structs
DECL_RE = re.compile(r"^\s*(?:const\s+)?((?:unsigned|signed)\s+\w+|[\w:]+)\s*(\**)\s*([^;]+);")


def members(body: str) -> list[dict] | None:
    """{off, ctype, name, array} of a packed per-file struct body (readability.struct_members, plus the type)."""
    out, at = [], 0
    for line in re.sub(r"/\*.*?\*/", "", body, flags=re.S).replace(";", ";\n").splitlines():
        m = DECL_RE.match(line.split("//")[0])
        if not m or m.group(1).split()[0] in ("struct", "class", "union", "enum", "using", "typedef", "return"):
            continue
        t, tstars = m.group(1), m.group(2)
        for k, decl in enumerate(m.group(3).split(",")):
            if k == 0 and tstars:
                decl = tstars + decl
            dm = re.fullmatch(r"\s*(\**)\s*(\w+)\s*((?:\[[^\]]+\])*)\s*", decl)
            if not dm:
                if "(" in decl:
                    break
                return None
            stars, name, dims = dm.groups()
            ct = canon(t + stars)
            w = width(ct)
            if w is None:
                return None
            n = 1
            for d in re.findall(r"\[([^\]]+)\]", dims or ""):
                v = readability._dim(d)
                if v is None:
                    return None
                n *= v
            out.append({"off": at, "ctype": ct, "name": name, "array": bool(dims), "count": n})
            at += w * n
    return out


def esc(s: str) -> str:
    return s.replace("\\", "\\\\").replace("\t", "\\t").replace("\n", "\\n")


def main() -> int:
    flags = json.loads(FLAGS.read_text(encoding="utf-8"))
    hs = headers()
    flats = {}

    def fl(t):
        if t not in flats:
            flats[t] = flat(hs, t)
        return flats[t]

    names = {}
    for line in (REPO / "progress" / "symbols.txt").read_text(encoding="utf-8").splitlines():
        if line.strip() and not line.startswith("#"):
            p = line.split()
            names[int(p[0], 16)] = (p[1], p[3] if len(p) > 3 else "")
    adop = adoption_rows()
    cc = REPO / "build" / "phase6" / "code-changing.json"
    code_changing = {(x["file"], x["line"]) for x in json.loads(cc.read_text())} if cc.exists() else set()
    if any(not x[0].startswith("src/") for x in code_changing):
        raise SystemExit("code-changing.json: unexpected entry")
    rows, notmech, per_file = [], [], []

    for f in flags["flagged"]:
        addr = int(f["addr"], 16)
        path = REPO / f["file"]
        text = path.read_text(encoding="utf-8")
        lines = text.split("\n")
        new = list(lines)
        why = defaultdict(set)            # line index -> rules
        ev = defaultdict(list)            # line index -> evidence
        status = {}                       # rule -> "mechanical" | reason
        code = re.sub(r"//[^\n]*", "", text)

        def setline(i, s, rule, e):
            new[i] = s
            why[i].add(rule)
            if e not in ev[i]:
                ev[i].append(e)

        # ---- impl
        for p in f["problems"]:
            m = re.match(r"naming: GP4_IMPL name (\w+) should be (\w+)", p)
            if not m:
                continue
            old, want = m.groups()
            conf = names.get(addr, ("", ""))[1]
            e = f"progress/symbols.txt@0c82750: {want} ({conf or 'no conf'})"
            # other accepted files that name it: in comments the rename is text only; in code it is not mechanical
            other_rows, in_code = [], []
            for q in sorted((REPO / "src" / "gp4").rglob("*.cpp")):
                if q == path:
                    continue
                qt = q.read_text(encoding="utf-8")
                if not re.search(rf"\b{old}\b", qt):
                    continue
                qrel = q.relative_to(REPO).as_posix()
                if re.search(rf"\b{old}\b", re.sub(r"//[^\n]*", "", qt)):
                    in_code.append(qrel)
                    continue
                for j, s in enumerate(qt.split("\n")):
                    if re.search(rf"\b{old}\b", s):
                        other_rows.append({"addr": f["addr"], "file": qrel, "line": j + 1, "old": esc(s),
                                           "new": esc(re.sub(rf"\b{old}\b", want, s)), "rule": "impl",
                                           "evidence": e + f"; comment in a caller's file names {f['addr']}"})
            if in_code:
                status["impl"] = f"{old} is also used in the code of {', '.join(in_code[:3])}"
                continue
            rows.extend(other_rows)
            for i, s in enumerate(new):
                if re.search(rf"\b{old}\b", s):
                    setline(i, re.sub(rf"\b{old}\b", want, s), "impl", e)
            status["impl"] = "mechanical"

        # ---- struct
        for p in f["problems"]:
            m = re.match(r"readability: struct (\w+) redeclares (\w+)", p)
            if not m:
                continue
            sname, t0 = m.groups()
            reasons = []
            sm = None
            for sm in readability.STRUCT_RE.finditer(text):
                if sm.group(1) == sname:
                    break
            mem = members(sm.group(2)) if sm else None
            if not mem:
                status["struct"] = f"{sname}: body not parsed"
                continue
            rest = text[:sm.start()] + text[sm.end():]
            rest_code = re.sub(r"//[^\n]*", "", rest)
            # how the struct is used
            for o in readability.STRUCT_RE.finditer(rest):
                if re.search(rf"\b{sname}\b", o.group(2)):
                    reasons.append(f"nested in struct {o.group(1)}")
            if re.search(rf"\b(?:sizeof|offsetof|alignof)\s*\(\s*(?:struct\s+)?{sname}\b", rest_code):
                reasons.append("sizeof/offsetof of the struct")
            if re.search(rf"\b{sname}\b\s*(?:&|\w|\[)", rest_code) or re.search(rf"\b{sname}\s*\*\s*\*", rest_code):
                reasons.append("used by value, by reference or as a pointer-to-pointer")
            vars_ = set(re.findall(rf"\b{sname}\s*\*\s*(?:const\s+)?(\w+)", rest_code))
            for v in vars_:
                if re.search(rf"(?<![\w>.])(?:\+\+|--)\s*{v}\b|\b{v}\s*(?:\[|\+\+|--|[+-]\s*(?![>=]))", rest_code):
                    reasons.append(f"indexing or pointer arithmetic on {v}")
            casts = len(re.findall(rf"<\s*{sname}\s*\*\s*>\s*\([^;]*?\)\s*->", rest_code))
            if casts:
                reasons.append("member access straight on a cast (no named variable)")
            # member uses through the struct's variables
            by_name = {x["name"]: x for x in mem}
            other_members = set()
            for o in readability.STRUCT_RE.finditer(rest):
                for x in members(o.group(2)) or []:
                    other_members.add(x["name"])
            uses = []                     # (line index, var, member name)
            for i, s in enumerate(lines):
                sc = s.split("//")[0]
                for v, mn in re.findall(r"\b(\w+)\s*->\s*(\w+)", sc):
                    if v in vars_:
                        uses.append((i, v, mn))
            used = {mn for _, _, mn in uses}
            for mn in by_name:
                n_all = len(re.findall(rf"(?:->|\.)\s*{mn}\b", rest_code))
                n_mine = sum(1 for _, _, x in uses if x == mn)
                if n_all > n_mine and mn not in other_members:
                    reasons.append(f"{mn} used through an expression the tool cannot type")
            # choose the type: the flagged one, else another tied one that maps everything
            best = None
            for t in [t0] + sorted(set(readability.adoption_lists().get(addr, ())) - {t0}):
                if t not in hs:
                    continue
                slots = defaultdict(list)
                for s_ in fl(t):
                    slots[s_["off"]].append(s_)
                e_row, bad = row_evidence(adop.get(addr, []), t)
                mapping, why_not = {}, []
                for mn in sorted(used & set(by_name)):
                    x = by_name[mn]
                    w = width(x["ctype"])
                    if x["array"]:
                        if x["off"] in slots and any(s_["array"] and s_["path"].endswith("[0]") for s_ in slots[x["off"]]):
                            cand = [s_ for s_ in slots[x["off"]] if s_["array"] and s_["ctype"] == x["ctype"]]
                            if cand:
                                mapping[mn] = (cand[0]["whole"], cand[0])
                                continue
                        why_not.append(f"{mn} (+{x['off']:#x}, {x['ctype']}[{x['count']}]) is an array the header does not declare the same way")
                        continue
                    cand = [s_ for s_ in slots.get(x["off"], []) if width(s_["ctype"]) == w]
                    if not cand:
                        why_not.append(f"{mn} (+{x['off']:#x}, {w} B): the header has no {w}-byte field there")
                        continue
                    c = cand[0]
                    if c["ctype"] != x["ctype"]:
                        why_not.append(f"{mn} (+{x['off']:#x}) is {x['ctype']}, {t}.{c['path']} is {c['ctype']}")
                    elif c["status"] in ("partial", "provisional"):
                        why_not.append(f"{t}.{c['path']} (+{x['off']:#x}) is {c['status']} in {c['header']}")
                    elif x["off"] in bad:
                        why_not.append(f"the adoption row lists a mismatch at +{x['off']:#x}")
                    else:
                        mapping[mn] = (c["path"], c)
                cand_ = (len(why_not), t, mapping, why_not, e_row)
                if best is None or cand_[0] < best[0]:
                    best = cand_
                if not why_not:
                    break
            _, t, mapping, why_not, e_row = best
            reasons += why_not
            if reasons:
                status["struct"] = f"{sname} -> {t}: " + "; ".join(dict.fromkeys(reasons))
                continue
            hdr = hs[t]["header"]
            e_base = (e_row or f"tied to {t} (class cluster)") + f"; include/gp4/types/{hdr}"
            # the definition (and a surrounding #pragma pack pair when it held only this struct)
            s0 = text[:sm.start()].count("\n")
            s1 = text[:sm.end()].count("\n")
            dele = set(range(s0, s1 + 1))
            if s0 > 0 and lines[s0 - 1].strip().startswith("#pragma pack(push") and s1 + 1 < len(lines) \
                    and lines[s1 + 1].strip().startswith("#pragma pack(pop"):
                dele |= {s0 - 1, s1 + 1}
            for i in sorted(dele):
                setline(i, None, "struct", f"definition of {sname} replaced by {t}; {e_base}")
            inc = f"#include <gp4/types/{hdr}>"
            if inc not in text:
                gi = next((i for i, s in enumerate(lines) if s.strip() == "#include <gp4/gp4.h>"), 0)
                cur = new[gi] if new[gi] is not None else lines[gi]
                setline(gi, cur + "\n" + inc, "struct", f"{t} is declared in include/gp4/types/{hdr}")
            for i, s in enumerate(lines):
                if i in dele:
                    continue
                cur = new[i]
                if re.search(rf"\b{sname}\b", cur):
                    cur = re.sub(rf"\b{sname}\b", t, cur)
                    setline(i, cur, "struct", f"{sname} -> {t}; {e_base}")
            for i, v, mn in uses:
                if mn not in mapping:
                    continue
                path_, c = mapping[mn]
                cur = re.sub(rf"\b{v}\s*->\s*{mn}\b", f"{v}->{path_}", new[i])
                setline(i, cur, "struct", f"{mn} -> {t}.{path_} (+{by_name[mn]['off']:#x}, {c['ctype']}, "
                                          f"{c['status']}, {c['header']}); {e_row or 'class cluster'}")
            status["struct"] = "mechanical"

        # ---- field
        fprobs = [p for p in f["problems"] if "GP4_FIELD" in p]
        if fprobs:
            var_type = {}
            for t, v in re.findall(r"\b(\w+)\s*\*\s*(?:const\s+)?(\w+)\s*[,)=;]", code):
                if t in hs:
                    var_type[v] = t
            reasons, done = [], 0
            for i, s in enumerate(lines):
                cur = new[i] if new[i] is not None else s
                for fm in list(re.finditer(r"GP4_FIELD\(\s*([\w:]+)\s*,\s*(\w+)\s*,\s*(0x[0-9a-fA-F]+|\d+)\s*\)", cur)):
                    ty, base, off = fm.groups()
                    t = var_type.get(base)
                    o = readability._num(off)
                    if t is None or o is None or readability.adopted()[t]["fields"].get(o) != readability.W.get(ty):
                        continue          # padding or not the adopted pointer: the check does not flag it
                    slot = [s_ for s_ in fl(t) if s_["off"] == o and width(s_["ctype"]) == readability.W.get(ty)]
                    if not slot:
                        reasons.append(f"line {i + 1}: {t} +{o:#x}: no named slot")
                        continue
                    c = slot[0]
                    e_row, bad = row_evidence(adop.get(addr, []), t)
                    # a store of 0 is the same instruction for any integer or pointer type of the width;
                    # not for float/double (the compiler loads a float constant: checked by laptop_phase6_verify.py)
                    zero_store = re.match(r"\s*=\s*0[uU]?\s*;", cur[fm.end():]) is not None \
                        and c["ctype"] not in ("float", "double") and canon(ty) not in ("float", "double")
                    if c["status"] in ("partial", "provisional"):
                        reasons.append(f"line {i + 1}: {t}.{c['path']} (+{o:#x}) is {c['status']}")
                        continue
                    if canon(ty) != c["ctype"] and not zero_store:
                        reasons.append(f"line {i + 1}: GP4_FIELD({ty}, {base}, {off}) but {t}.{c['path']} is {c['ctype']}")
                        continue
                    if o in bad and not zero_store:
                        reasons.append(f"line {i + 1}: the adoption row lists a mismatch at +{o:#x}")
                        continue
                    if (f["file"], i + 1) in code_changing:
                        reasons.append(f"line {i + 1}: {base}->{c['path']} changes the compiled code (laptop_phase6_verify.py)")
                        continue
                    cur = cur.replace(fm.group(0), f"{base}->{c['path']}", 1)
                    setline(i, cur, "field", f"+{o:#x} -> {t}.{c['path']} ({c['ctype']}, {c['status']}, {c['header']})"
                                             + (" [store of 0]" if canon(ty) != c["ctype"] else "")
                                             + (f"; {e_row}" if e_row else ""))
                    done += 1
            status["field"] = "mechanical" if not reasons else "; ".join(reasons)
            status["field_done"] = done

        # ---- rows: only the rules that are mechanical; a line keeps the edits of those rules only
        # new[] holds only mechanical edits (impl and struct edit nothing unless the whole rule is
        # mechanical; field edits each occurrence that is)
        mech = {r for r in ("impl", "struct", "field") if status.get(r) == "mechanical"}
        for i in sorted(why):
            rows.append({"addr": f["addr"], "file": f["file"], "line": i + 1, "old": esc(lines[i]),
                         "new": "" if new[i] is None else esc(new[i]), "rule": "+".join(sorted(why[i])),
                         "evidence": " | ".join(ev[i])})
        for r, v in status.items():
            if r in ("impl", "struct", "field") and v != "mechanical":
                notmech.append({"addr": f["addr"], "file": f["file"], "region": f["region"], "rule": r, "reason": v})
        per_file.append({"addr": f["addr"], "file": f["file"], "region": f["region"],
                         "rules": sorted(r for r in status if r in ("impl", "struct", "field")),
                         "mechanical": sorted(mech),
                         "fully": all(status[r] == "mechanical" for r in status if r in ("impl", "struct", "field"))})

    with TSV.open("w", encoding="utf-8", newline="") as fh:
        fh.write("addr\tfile\tline\told\tnew\trule\tevidence\n")
        for r in rows:
            fh.write("\t".join(str(r[k]) for k in ("addr", "file", "line", "old", "new", "rule", "evidence")) + "\n")
    NOTMECH.write_text(json.dumps(notmech, indent=1), encoding="utf-8")
    SUMMARY.write_text(json.dumps(per_file, indent=1), encoding="utf-8")
    c = Counter()
    for p in per_file:
        for r in p["rules"]:
            c[(r, p["region"], r in p["mechanical"])] += 1
    print(f"rows {len(rows)}, files {len(per_file)}, fully mechanical {sum(p['fully'] for p in per_file)}, "
          f"not-mechanical items {len(notmech)}")
    for k, v in sorted(c.items()):
        print(" ", k, v)
    return 0


if __name__ == "__main__":
    sys.exit(main())
