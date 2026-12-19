#!/usr/bin/env python3
"""L11: judge every item session 28's mechanical test left over
(build/phase6/not-mechanical.json, from tools/laptop_phase6_subst.py).

For each item the script re-runs the substitution analysis and writes the edits
it proposes anyway to docs/types/phase6-judgement.tsv, one row per source line,
with the same old/new conventions as phase6-substitutions.tsv plus a `risk`
column.  Rules:

- struct member of the same width but a different C type:
    - int <-> int: a *read* becomes `static_cast<code-type>(v->member)` (keeps
      the expression's exact type, so compares/widening compile the same); a
      *store* becomes `v->member = ...` (int conversions of the same width are
      bit-identical).  Rule `pun-sign`.
    - pointer <-> integer, pointer <-> pointer, float <-> int:
      `*reinterpret_cast<code-type*>(&v->member)` - an lvalue that aliases the
      same bytes, identical for reads and stores.  Rule `pun-ptr`/`pun-float`.
    - array vs array of same extent: `reinterpret_cast<code-elem*>(v->arr)`.
      Rule `pun-array`.
- header member marked partial/provisional: the substitution is still the
  member; risk says adopting asserts the field (the header owner may promote).
- no header member of the needed width at the offset:
    - offset == start of a wider member: `*reinterpret_cast<code-type*>(&v->m)`
      (low: leading sub-word, little-endian).  Rule `pun-narrow`.
    - inside a wider member or in a gap: `header-correct` row naming the
      member to declare; the cpp row uses the proposed name and is blocked
      on the header edit.
- sizeof/offsetof of the Unknown: `sizeof(T)` when the sizes match, else
  `header-correct`.
- indexing/pointer arithmetic, nesting, by-value use, cast access, an
  expression the tool cannot type: rows are still emitted; risk `verify`
  says the desktop must re-check those uses.
- field rule (`GP4_FIELD(T, base, off)` on an adopted pointer): same decisions
  as struct members; a store of literal 0 was already mechanical.  The
  005be0e0 line that laptop_phase6_verify.py showed code-changing is proposed
  as "keep the macro" (new == old), risk `verify`.

Rows carry rule names: `struct` (boilerplate: def delete, include, rename,
plain member), `pun-*` (punned member access), `field`, `header-correct`
(header edit the cpp rows depend on), `verify` (line kept but flagged).

    python tools/laptop_phase6_judge.py
"""
from __future__ import annotations

import json
import re
import sys
from collections import defaultdict
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO))
sys.path.insert(0, str(REPO / "tools"))
from gp4re import readability  # noqa: E402
import laptop_phase6_subst as S  # noqa: E402

TSV = REPO / "docs" / "types" / "phase6-judgement.tsv"
NOTMECH = REPO / "build" / "phase6" / "not-mechanical.json"

INT_TYPES = {"int8_t", "uint8_t", "bool", "int16_t", "uint16_t", "int32_t",
             "uint32_t", "int64_t", "uint64_t"}

# files/offsets session 28's compiled-code check flagged (build/phase6/code-changing.json
# was on the old machine): judge rows here get a verify risk.
VERIFY_OFFS = {"src/gp4/c/005b/005be0e0.cpp": {0x5c4}}


def is_int(t: str) -> bool:
    return t in INT_TYPES


def lvalue(ctx: str, start: int, end: int) -> bool:
    """Is the span ctx[start:end] (a `v->m` match) stored into / modified?"""
    after = ctx[end:]
    if re.match(r"\s*=(?!=)|\s*(?:[+\-*/%|&^]|<<|>>)=|\s*\+\+|\s*--", after):
        return True
    before = ctx[:start]
    return re.search(r"(?:\+\+|--)\s*$", before) is not None


HS: dict = {}
TYPES = S.TYPES


def header_raw(t: str, path: str) -> str | None:
    """The literal spelling of the top-level member `path` in its header (`const char*`),
    or None for nested members."""
    if "." in path:
        return None
    top = path.split("[")[0]
    hdr = TYPES / HS[t]["header"]
    for line in hdr.read_text(encoding="utf-8").splitlines():
        m = re.match(rf"\s*((?:const\s+)?(?:(?:un)?signed\s+)?[\w:]+)\s*(\**)\s*"
                     rf"{re.escape(top)}\b", line)
        if m:
            return m.group(1).strip() + m.group(2)
    return None


def member_expr(code_ct: str, code_arr: bool, code_cnt: int, hdr: dict, var: str,
                lv: bool, t: str | None = None) -> tuple[str, str, str]:
    """(replacement for `v->m`, rule, risk) for a same-offset header slot.  code_ct is the
    member's literal spelling (may carry const and non-canonical spellings like `char`)."""
    hct, path = hdr["ctype"], hdr["path"]
    base = S.canon(code_ct)
    st = f"; member is {hdr['status']} in {hdr['header']}: adopting asserts it" \
        if hdr.get("status") in ("partial", "provisional") else ""
    if code_arr:
        if hdr["array"] and hdr.get("count", code_cnt) == code_cnt and S.width(hct) == S.width(base):
            if hct == base:
                return f"{var}->{path}", "struct", "identical: same array declaration"
            return (f"(reinterpret_cast<{code_ct}*>(const_cast<void*>"
                    f"(static_cast<const void*>(&{var}->{hdr['whole']}[0]))))", "pun-array",
                    f"identical: {code_ct}[{code_cnt}] viewed through {hct}[{code_cnt}]")
        return "", "header-correct", \
            f"header has no {code_ct}[{code_cnt}] array at the offset (header member is {hct})"
    if hct == base:
        # canon hides spelling differences that are real C++ type differences
        # (`const char*` vs `const int8_t*`): keep the code's spelling via a pun unless the
        # header's literal member type matches (or is unknown - canon equal is then trusted).
        hr = header_raw(t, path) if t else None
        if (hr is None and code_ct == base) or (hr is not None and hr == code_ct):
            return f"{var}->{path}", "struct", "identical: same C type" + st
        return (f"(*reinterpret_cast<{code_ct}*>(const_cast<void*>"
                f"(static_cast<const void*>(&{var}->{path}))))", "pun-ptr",
                f"identical: aliases the same {S.width(base)} bytes ({code_ct} vs the header's "
                f"{hr or hct})" + st)
    if is_int(base) and is_int(hct) and S.width(base) == S.width(hct):
        if lv:
            return f"{var}->{path}", "struct", \
                f"identical: store of same width ({code_ct} -> {hct} keeps the bits)" + st
        return (f"static_cast<{code_ct}>({var}->{path})", "pun-sign",
                f"identical: {hct} read back as {code_ct} (same bits, same expression type)" + st)
    if S.width(base) is not None and S.width(base) == S.width(hct):
        kind = "pun-float" if "float" in (base, hct) or "double" in (base, hct) else "pun-ptr"
        # a value cast reads the same bytes without an aliased lvalue, which MSVC can
        # schedule differently (0x005b2470).  Only for reads of non-const top-level
        # members: reinterpret_cast must not drop the header's cv-qualification.
        hr = header_raw(t, path) if t else None
        if kind == "pun-ptr" and not lv and hr is not None and not hr.startswith("const "):
            return (f"reinterpret_cast<{code_ct}>({var}->{path})", kind,
                    f"identical: same-width value cast ({code_ct} vs {hr})" + st)
        # via void*: legal whatever the member's cv-qualification (T** -> const U** is not)
        return (f"(*reinterpret_cast<{code_ct}*>(const_cast<void*>"
                f"(static_cast<const void*>(&{var}->{path}))))", kind,
                f"identical: aliases the same {S.width(base)} bytes ({code_ct} vs {hct})" + st)
    return "", "header-correct", f"width differs: {code_ct} vs {hct}"


def covering(hs, t: str, fl, off: int):
    """The slot/member containing `off` when no exact member starts there."""
    best = None
    for s in fl(t):
        w = S.width(s["ctype"]) or 0
        if s["off"] <= off < s["off"] + w:
            best = s
    return best


def header_row(hs, t: str, path: str, old_new: tuple[str, str], off: int, ctype: str,
               ev: str) -> dict | None:
    """Build a header-correct row against the decl line of `path`'s top member."""
    hdr = hs[t]["header"]
    top = path.split("[")[0].split(".")[0]
    text = (REPO / "include" / "gp4" / "types" / hdr).read_text(encoding="utf-8")
    for i, line in enumerate(text.splitlines()):
        if re.search(rf"\b{re.escape(top)}\b\s*(\[|;)", line) and "//" in line or \
                re.search(rf"\b{re.escape(top)}\b", line):
            return {"file": f"include/gp4/types/{hdr}", "line": i + 1,
                    "old": S.esc(line), "new": S.esc(old_new[1] if old_new else line),
                    "rule": "header-correct", "evidence": ev,
                    "risk": f"declares {ctype} at +{off:#x} (affects every {t} adopter)"}
    return None


def unesc(s: str) -> str:
    out, i = [], 0
    while i < len(s):
        if s[i] == "\\" and i + 1 < len(s):
            out.append({"t": "\t", "n": "\n", "\\": "\\"}[s[i + 1]])
            i += 2
        else:
            out.append(s[i])
            i += 1
    return "".join(out)


def judge_struct(f, hs, fl, adop, names, rows, mech):
    """Emit judgement rows for a struct-rule item.  Returns list of notes."""
    addr = int(f["addr"], 16)
    path = REPO / f["file"]
    text = path.read_text(encoding="utf-8")
    lines = text.split("\n")
    work = list(lines)
    merged = set()                              # lines where a mechanical row also edits
    for r in mech:
        i = int(r["line"]) - 1
        if work[i] == unesc(r["old"]):
            work[i] = unesc(r["new"])
            merged.add(i)
    new = list(work)
    why = defaultdict(set)
    ev = defaultdict(list)
    notes = []

    def setline(i, s, rule, e, risk=None):
        new[i] = s
        why[i].add(rule)
        ev[i].append(e)
        if risk:
            risks[i].append(risk)

    risks = defaultdict(list)

    m = None
    for p in f["problems"]:
        m = re.match(r"readability: struct (\w+) redeclares (\w+)", p)
        if m:
            break
    if not m:
        return [f"{f['addr']}: could not find the Unknown struct name"]
    sname = m.group(1)
    t0 = m.group(2) if m.lastindex and m.lastindex >= 2 else None

    sm = None
    for sm in readability.STRUCT_RE.finditer(text):
        if sm.group(1) == sname:
            break
    mem = S.members(sm.group(2)) if sm else None
    if not mem:
        return [f"{f['addr']}: {sname} body not parsed"]
    rest = text[:sm.start()] + text[sm.end():]
    rest_code = re.sub(r"//[^\n]*", "", rest)

    usage_notes = []
    if re.search(rf"\b(?:sizeof|offsetof|alignof)\s*\(\s*(?:struct\s+)?{sname}\b", rest_code):
        usage_notes.append("sizeof/offsetof")
    if re.search(rf"\b{sname}\b\s*(?:&|\w|\[)", rest_code) or re.search(rf"\b{sname}\s*\*\s*\*", rest_code):
        usage_notes.append("by-value/ref/pointer-to-pointer")
    vars_ = set(re.findall(rf"\b{sname}\s*\*\s*(?:const\s+)?(\w+)", rest_code))
    vars_ |= set(re.findall(rf"\bauto\s*\*?\s*(\w+)\s*=\s*reinterpret_cast<\s*(?:const\s+)?{sname}\s*\*",
                            rest_code))
    for v in vars_:
        if re.search(rf"(?<![\w>.])(?:\+\+|--)\s*{v}\b|\b{v}\s*(?:\[|\+\+|--|[+-]\s*(?![>=]))", rest_code):
            usage_notes.append(f"indexing/arith on {v}")
    if len(re.findall(rf"<\s*{sname}\s*\*\s*>\s*\([^;]*?\)\s*->", rest_code)):
        usage_notes.append("member access straight on a cast")
    for o in readability.STRUCT_RE.finditer(rest):
        if re.search(rf"\b{sname}\b", o.group(2)):
            usage_notes.append(f"nested in struct {o.group(1)}")

    by_name = {x["name"]: x for x in mem}
    # members() canons the type (char->int8_t, const dropped); keep the raw spelling too, for
    # pun expressions (`const char*` must not become `const int8_t*`: different C++ types)
    for x in mem:
        cm = re.search(rf"(?:^|;)\s*((?:const\s+)?(?:(?:un)?signed\s+)?[\w:]+)\s*(\**)\s*"
                       rf"{re.escape(x['name'])}\b", sm.group(2))
        x["raw"] = (cm.group(1).strip() + cm.group(2)) if cm else x["ctype"]
    other_members = set()
    for o in readability.STRUCT_RE.finditer(rest):
        for x in S.members(o.group(2)) or []:
            other_members.add(x["name"])
    uses = []                     # (line index, var, member name)
    for i, s in enumerate(new):
        sc = (s or "").split("//")[0]
        for v, mn in re.findall(r"\b(\w+)\s*->\s*(\w+)", sc):
            if v in vars_:
                uses.append((i, v, mn))
    used = {mn for _, _, mn in uses}
    for mn in by_name:
        n_all = len(re.findall(rf"(?:->|\.)\s*{mn}\b", rest_code))
        n_mine = sum(1 for _, _, x in uses if x == mn)
        if n_all > n_mine and mn not in other_members:
            usage_notes.append(f"{mn} used through an expression the tool cannot type")

    # pick the type (same scoring as the mechanical pass)
    types = ([t0] if t0 else []) + [t for t in sorted(set(readability.adoption_lists().get(addr, ())))
                                   if t != t0]
    best = None
    for t in types:
        if t not in hs:
            continue
        slots = defaultdict(list)
        for s_ in fl(t):
            slots[s_["off"]].append(s_)
        e_row, bad = S.row_evidence(adop.get(addr, []), t)
        score = 0
        for mn in used & set(by_name):
            x = by_name[mn]
            cand = [s_ for s_ in slots.get(x["off"], []) if S.width(s_["ctype"]) == S.width(x["ctype"])]
            if not cand:
                score += 1
        cand_ = (score, t, e_row, bad)
        if best is None or cand_[0] < best[0]:
            best = cand_
        if not score:
            break
    if best is None:
        return [f"{f['addr']}: no adopted type for {sname}"]
    _, t, e_row, bad = best
    # a member typed `sname*` (self-referential) names the deleted struct: use `t` in exprs
    for x in mem:
        x["ctype"] = re.sub(rf"\b{sname}\b", t, x["ctype"])
        x["raw"] = re.sub(rf"\b{sname}\b", t, x["raw"])

    slots = defaultdict(list)
    for s_ in fl(t):
        slots[s_["off"]].append(s_)

    hsize = hs[t].get("size")
    extent = max((x["off"] + (S.width(x["ctype"]) or 0) * x["count"]) for x in mem)
    size_note = ""
    if hsize is not None and hsize != extent and \
            any("sizeof" in u or "indexing" in u for u in usage_notes):
        size_note = f"sizeof {sname} {extent:#x} vs {t} {hsize:#x} matters here"

    # per-member decisions
    dec = {}      # member name -> dict(kind, path, ctype, expr builder)
    header_fixes = []
    for mn in sorted(used & set(by_name)):
        x = by_name[mn]
        cand = [s_ for s_ in slots.get(x["off"], []) if S.width(s_["ctype"]) == S.width(x["ctype"])]
        if x["array"]:
            arr = [s_ for s_ in slots.get(x["off"], []) if s_["array"]]
            if arr:
                # an array member of the right element type serves decay and a[i] identically
                # whatever its declared bound (union byte-views deliberately differ)
                n = sum(1 for s_ in fl(t) if s_["whole"] == arr[0]["whole"])
                dec[mn] = {"hdr": arr[0], "kind": "arr", "count": n}
                continue
            dec[mn] = {"hdr": None, "kind": "header-correct",
                       "why": f"{mn} (+{x['off']:#x}, {x['ctype']}[{x['count']}])"}
            header_fixes.append((mn, x))
            continue
        if cand:
            c = cand[0]
            if c["ctype"] == x["ctype"] and c["status"] in ("partial", "provisional"):
                dec[mn] = {"hdr": c, "kind": "provisional", "status": c["status"]}
            elif c["ctype"] == x["ctype"] and x["off"] in bad:
                dec[mn] = {"hdr": c, "kind": "adoption-mismatch"}
            else:
                dec[mn] = {"hdr": c, "kind": "expr"}
            continue
        cov = covering(hs, t, fl, x["off"])
        if cov is not None:
            delta = x["off"] - cov["off"]
            if delta == 0:
                dec[mn] = {"hdr": cov, "kind": "narrow", "delta": 0}
            else:
                dec[mn] = {"hdr": cov, "kind": "header-correct",
                           "why": f"{mn} (+{x['off']:#x}) is inside {t}.{cov['path']} "
                                  f"(+{cov['off']:#x}, {cov['ctype']}) at byte {delta}"}
                header_fixes.append((mn, x))
        else:
            dec[mn] = {"hdr": None, "kind": "header-correct",
                       "why": f"{mn} (+{x['off']:#x}) has no header member"}
            header_fixes.append((mn, x))

    # the header-correct rows first
    for mn, x in header_fixes:
        prop = f"{x['ctype']} unk_{x['off']:03x}"
        cov = covering(hs, t, fl, x["off"])
        if cov:
            delta = x["off"] - cov["off"]
            where = (f"inside {t}.{cov['path']} (+{cov['off']:#x}, {cov['ctype']}) at byte {delta}"
                     if delta else f"at the start of wider {t}.{cov['path']} ({cov['ctype']})")
            prop = (f"{x['ctype']} unk_{x['off']:03x} (sub-field of {cov['path']}: union or "
                    f"reinterpret access) for {t} at +{x['off']:#x}")
        else:
            where = "in a gap/pad of the header"
            prop = f"{x['ctype']} unk_{x['off']:03x} for {t} at +{x['off']:#x}"
        rows.append({"addr": f["addr"], "file": f"include/gp4/types/{hs[t]['header']}",
                     "line": "", "old": "", "new": f"declare {prop}",
                     "rule": "header-correct",
                     "evidence": f"{f['file']} uses {sname}.{mn} ({x['ctype']}) at +{x['off']:#x}; {where}",
                     "risk": "header change - affects every adopted file of " + t})

    # boilerplate rows: drop the definition, add the include, rename the type
    s0 = text[:sm.start()].count("\n")
    s1 = text[:sm.end()].count("\n")
    dele = set(range(s0, s1 + 1))
    if s0 > 0 and lines[s0 - 1].strip().startswith("#pragma pack(push") and s1 + 1 < len(lines) \
            and lines[s1 + 1].strip().startswith("#pragma pack(pop"):
        dele |= {s0 - 1, s1 + 1}
    e_base = (e_row or f"tied to {t} (class cluster)") + f"; include/gp4/types/{hs[t]['header']}"
    for i in sorted(dele):
        setline(i, None, "struct", f"definition of {sname} replaced by {t}; {e_base}")
    inc = f"#include <gp4/types/{hs[t]['header']}>"
    if inc not in text:
        gi = next((i for i, s in enumerate(lines) if s.strip() == "#include <gp4/gp4.h>"), 0)
        cur = new[gi] if new[gi] is not None else lines[gi]
        setline(gi, cur + "\n" + inc, "struct", f"{t} is declared in include/gp4/types/{hs[t]['header']}")
    for i, s in enumerate(lines):
        if i in dele:
            continue
        cur = new[i]
        if cur and re.search(rf"static_assert\s*\(\s*sizeof\s*\(\s*{sname}\b", cur):
            setline(i, None, "struct",
                    f"the assert pinned the local view; {t}'s own static_assert keeps it; {e_base}")
            continue
        if cur and re.search(rf"\b{sname}\b", cur):
            cur = re.sub(rf"\b{sname}\b", t, cur)
            risk = "verify: " + "; ".join(usage_notes) if usage_notes else None
            setline(i, cur, "struct", f"{sname} -> {t}; {e_base}", risk)
    if size_note:
        notes.append(f"{f['addr']}: {size_note}")

    # member uses
    for i, v, mn in uses:
        if mn not in dec:
            continue
        d = dec[mn]
        x = by_name[mn]
        cur = new[i]
        if cur is None:
            continue
        mm = re.search(rf"\b{re.escape(v)}\s*->\s*{re.escape(mn)}\b", cur)
        if not mm:
            continue
        if d["kind"] == "header-correct":
            prop_name = f"unk_{x['off']:03x}"
            rep = f"{v}->{prop_name}"
            rule = "header-correct"
            risk = "blocked on the header-correct row for " + t
        else:
            c = d["hdr"]
            lv = lvalue(cur, mm.start(), mm.end())
            if d["kind"] == "narrow":
                rep = (f"(*reinterpret_cast<{x['raw']}*>(const_cast<void*>"
                       f"(static_cast<const void*>(&{v}->{c['path']}))))")
                rule, risk = "pun-narrow", \
                    f"identical: leading sub-word of {t}.{c['path']} ({c['ctype']}), little-endian"
            elif d["kind"] == "arr":
                c = d["hdr"]
                if c["ctype"] == x["ctype"].removeprefix("const ").strip():
                    rep = f"{v}->{c['whole']}"
                    rule = "struct"
                    risk = ("identical: same array declaration" if d["count"] == x["count"]
                            else f"identical: {x['ctype']}[{x['count']}] accessed through "
                                 f"{c['ctype']}[{d['count']}]; the declared bound differs")
                else:
                    rep = (f"(reinterpret_cast<{x['raw']}*>(const_cast<void*>"
                           f"(static_cast<const void*>(&{v}->{c['whole']}[0]))))")
                    rule = "pun-array"
                    risk = (f"identical: {x['ctype']}[{x['count']}] viewed through "
                            f"{c['ctype']}[{d['count']}]")
            elif d["kind"] in ("provisional", "adoption-mismatch"):
                rep = f"{v}->{c['path']}"
                rule = "struct"
                risk = (f"member is {d.get('status')} in {c['header']}: adopting asserts it"
                        if d["kind"] == "provisional"
                        else "the adoption row lists a mismatch at this offset")
            else:
                rep, rule, risk = member_expr(x["raw"], x["array"], x["count"], c, v, lv, t)
                if not rep:
                    rep = f"{v}->unk_{x['off']:03x}"
                    risk = "blocked on the header-correct row for " + t
        cur = cur[:mm.start()] + rep + cur[mm.end():]
        setline(i, cur, rule,
                f"{mn} -> {t}.{d['hdr']['path'] if d['hdr'] else prop_name} (+{x['off']:#x}"
                + (f", {d['hdr']['ctype']}, {d['hdr']['status']}, {d['hdr']['header']}" if d["hdr"] else "")
                + f"); {e_row or 'class cluster'}", risk)

    for i in sorted(why):
        rs_ = "; ".join(dict.fromkeys(risks[i])) if risks[i] else "identical by construction"
        if i in merged:
            rs_ += "; supersedes the phase6-substitutions.tsv row for this line"
        rows.append({"addr": f["addr"], "file": f["file"], "line": i + 1, "old": S.esc(lines[i]),
                     "new": "" if new[i] is None else S.esc(new[i]),
                     "rule": "+".join(sorted(why[i])),
                     "evidence": " | ".join(dict.fromkeys(ev[i])), "risk": rs_})
    return notes


def judge_field(f, hs, fl, adop, rows, mech):
    """Emit judgement rows for a field-rule item: only the conflicting GP4_FIELDs."""
    addr = int(f["addr"], 16)
    text = (REPO / f["file"]).read_text(encoding="utf-8")
    lines = text.split("\n")
    work = list(lines)
    merged = set()
    for r in mech:
        i = int(r["line"]) - 1
        if work[i] == unesc(r["old"]):
            work[i] = unesc(r["new"])
            merged.add(i)
    code = re.sub(r"//[^\n]*", "", text)
    var_type = {}
    for t, v in re.findall(r"\b(\w+)\s*\*\s*(?:const\s+)?(\w+)\s*[,)=;]", code):
        if t in hs:
            var_type[v] = t

    for i, s in enumerate(work):
        for fm in re.finditer(r"GP4_FIELD\(\s*([\w:]+)\s*,\s*(\w+)\s*,\s*(0x[0-9a-fA-F]+|\d+)\s*\)", s):
            ty, base, off = fm.groups()
            t = var_type.get(base)
            o = readability._num(off)
            if t is None or o is None or readability.adopted()[t]["fields"].get(o) != readability.W.get(ty):
                continue
            slot = [s_ for s_ in fl(t) if s_["off"] == o and S.width(s_["ctype"]) == readability.W.get(ty)]
            c = slot[0] if slot else None
            e_row, bad = S.row_evidence(adop.get(addr, []), t)
            zero_store = re.match(r"\s*=\s*0[uU]?\s*;", s[fm.end():]) is not None \
                and (not c or c["ctype"] not in ("float", "double")) and S.canon(ty) not in ("float", "double")
            # skip the occurrences the mechanical TSV already carries
            if c and c["ctype"] == S.canon(ty) and c["status"] not in ("partial", "provisional") \
                    and o not in bad:
                continue
            if zero_store:
                continue
            if c is None:
                rep = fm.group(0)
                rule, risk = "header-correct", f"{t} has no {readability.W.get(ty)}-byte member at +{o:#x}"
            else:
                lv = re.match(r"\s*=(?!=)", s[fm.end():]) is not None
                if c["status"] in ("partial", "provisional"):
                    rep, rule = f"{base}->{c['path']}", "field"
                    risk = f"member is {c['status']} in {c['header']}: adopting asserts it"
                else:
                    rep, rule, risk = member_expr(S.canon(ty), False, 1, c, base, lv, t)
                    if not rep:
                        rep = fm.group(0)
                        risk = "blocked on a header-correct row"
            if f["file"] in VERIFY_OFFS and o in VERIFY_OFFS[f["file"]]:
                risk = ("verify: session 28 flagged a substitution at this offset as code-changing; "
                        "this proposal needs laptop_phase6_verify.py. " + risk)
            if i in merged:
                risk += "; supersedes the phase6-substitutions.tsv row for this line"
            cur = s.replace(fm.group(0), rep, 1)
            rows.append({"addr": f["addr"], "file": f["file"], "line": i + 1,
                         "old": S.esc(lines[i]), "new": S.esc(cur), "rule": rule,
                         "evidence": f"+{o:#x} -> {t}.{c['path'] if c else '?'} "
                                     + (f"({c['ctype']}, {c['status']}, {c['header']})" if c else "")
                                     + (f"; {e_row}" if e_row else ""),
                         "risk": risk})


def main() -> int:
    flags = json.loads((REPO / "build" / "phase6" / "flags.json").read_text(encoding="utf-8"))
    hs = S.headers()
    HS.update(hs)
    cache = {}

    def fl(t):
        if t not in cache:
            cache[t] = S.flat(hs, t)
        return cache[t]

    adop = S.adoption_rows()
    names = {}
    for line in (REPO / "progress" / "symbols.txt").read_text(encoding="utf-8").splitlines():
        if line.strip() and not line.startswith("#"):
            p = line.split()
            names[int(p[0], 16)] = (p[1], p[3] if len(p) > 3 else "")

    notmech = json.loads(NOTMECH.read_text(encoding="utf-8"))
    f_by_file = {f["file"]: f for f in flags["flagged"]}
    mech_by_file = defaultdict(list)
    import csv
    with (REPO / "docs" / "types" / "phase6-substitutions.tsv").open(encoding="utf-8") as fh:
        for r in csv.DictReader(fh, delimiter="\t", quoting=csv.QUOTE_NONE):
            mech_by_file[r["file"]].append(r)

    rows, notes = [], []
    for x in notmech:
        f = f_by_file[x["file"]]
        mech = mech_by_file.get(f["file"], [])
        if x["rule"] == "struct":
            notes += judge_struct(f, hs, fl, adop, names, rows, mech)
        elif x["rule"] == "field":
            judge_field(f, hs, fl, adop, rows, mech)

    with TSV.open("w", encoding="utf-8", newline="") as fh:
        fh.write("addr\tfile\tline\told\tnew\trule\tevidence\trisk\n")
        for r in rows:
            fh.write("\t".join(str(r[k]) for k in ("addr", "file", "line", "old", "new",
                                                  "rule", "evidence", "risk")) + "\n")
    print(f"items {len(notmech)}, rows {len(rows)}")
    for n in notes:
        print("note:", n)
    return 0


if __name__ == "__main__":
    sys.exit(main())
