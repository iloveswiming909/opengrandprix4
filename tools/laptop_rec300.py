#!/usr/bin/env python3
"""The 0x300-byte records of the global array at 0x006380d8 (laptop session 15, read-only).

Inputs: build/types/field-usage.tsv (tools/laptop_field_usage.py), GP4.exe and the frozen ledger
(through tools/laptop_trace_bases.py's Tracer), progress/functions.tsv (extents). Nothing else.

1. Trace (kind `rec300`): for every register-passed R1 base in accepted code, walk back from the
   callers as laptop_trace_bases.py does, with one more origin: `mov/lea reg, 0x006380d8 + k*0x300`
   (an element start; an interior address is not an origin), and `add/sub reg, k*0x300` keeps walking
   (stepping the array). Written to docs/types/traced-rec300.tsv (its own file, so the car/sector
   outputs that the other tools read are untouched).
2. Car index check: every instruction in GP4.exe's live functions whose memory operand, `mov`/`lea`
   immediate or `add` immediate falls in 0x006380d8..0x00638cd7, and every `imul` by 0x300: printed
   with the function, so a car-indexed access would show (an index register, or a stride of 0x300
   applied to a value loaded from the car).
3. Evidence: field-usage rows tied to the array, by
     global   the group g:0x006380d8 (a GP4_ARRAY / constant base; offsets folded modulo 0x300),
     traced   a register base traced in step 1,
     alias    a per-file struct pointer that the function binds only to the array (session 16: proved by
              AliasProver from the source, no hand list).
   Each row's element offset and width, and the per-file declarations (`decl`) of the structs those
   files use for the element.

4. Header (--header): include/gp4/types/proposed/Rec300_006380d8.h from the evidence file, with the
   status words of docs/types/README.md: confirmed (a tied use with the field's width), declared (only
   per-file declarations), no probable (every use found is tied). Signedness: the type most uses read.

    python tools/laptop_rec300.py            # writes traced-rec300.tsv, build/types/rec300-evidence.json
    python tools/laptop_rec300.py --header   # writes the header from the evidence file (no trace)
"""
from __future__ import annotations

import collections
import csv
import json
import pathlib
import re
import sys

from capstone import x86

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import laptop_field_usage as fu  # noqa: E402
import laptop_gen_gp4pp_type as gen  # noqa: E402
import laptop_trace_bases as tb  # noqa: E402

ARR, STRIDE, COUNT = 0x006380D8, 0x300, 4
END = ARR + STRIDE * COUNT  # 0x00638cd8: the next global (28 functions refer to it on its own)
OUT = ROOT / "docs/types/traced-rec300.tsv"
EVID = ROOT / "build/types/rec300-evidence.json"
GROUP = "g:0x006380d8"
# session 15's hand-checked alias list (5 files). Session 16 replaces it with the proof below
# (alias_proof); the addresses are kept only to report how many of them the proof covers.
HAND_ALIASES_S15 = ("0x004178e0", "0x0041f805", "0x0041c145", "0x004200a7", "0x004190d7")


# ---- alias proof (session 16, owner answer 2026-12-10 (6) A2) ---------------------------------------
# A per-file struct pointer is a tie only if, in the function that declares it, every assignment is the
# array's global base plus a constant or a bounded loop index (or another pointer proved the same way),
# every step is a whole element (pointer of a 0x300-byte struct moved by a constant), its address is
# never taken, and nothing else writes it. A parameter is proved through every call site in the file.
# Register copies (`c.ebx`) count only if the Regs object is never passed to a call or copied whole.

_COMMENT = re.compile(r"//[^\n]*|/\*.*?\*/", re.S)
_INT = re.compile(r"^(0x[0-9a-fA-F]+|\d+)[uUlL]*$")
_GP4_ARRAY = re.compile(r"^GP4_ARRAY\(\s*(?:const\s+)?\w+\s*,\s*(0x[0-9a-fA-F]+|\d+)[uU]?\s*\)$")
_CAST = re.compile(r"^(?:reinterpret_cast|static_cast)\s*<[^<>]*>\s*\((.*)\)$", re.S)
_CCAST = re.compile(r"^\(\s*(?:const\s+)?\w+\s*\*\s*\)\s*(.*)$", re.S)
_ADDR_ELEM = re.compile(r"^&\s*(.+?)\s*\[([^\[\]]+)\]$", re.S)
_REGF = re.compile(r"^(\w+)\s*(?:\.|->)\s*(e[abcd]x|esi|edi|ebp)$")
_CALL0 = re.compile(r"^(\w+)\s*\(\s*\)$")
_IDENT = re.compile(r"^[A-Za-z_]\w*$")


def _int(e):
    m = _INT.match(e.strip())
    return int(m.group(1), 0) if m else None


def _strip_parens(e):
    e = e.strip()
    while e.startswith("(") and e.endswith(")"):
        d = 0
        for i, ch in enumerate(e):
            d += {"(": 1, ")": -1}.get(ch, 0)
            if d == 0 and i < len(e) - 1:
                return e
        e = e[1:-1].strip()
    return e


def _split_top(e, seps):
    """Split at the last top-level binary operator in seps; returns (left, op, right) or None."""
    d = 0
    for i in range(len(e) - 1, 0, -1):
        ch = e[i]
        d += {")": 1, "]": 1, "(": -1, "[": -1}.get(ch, 0)
        if d == 0 and ch in seps and e[i - 1] not in "+-<>=!&|*/" and e[i + 1:i + 2] not in ("+", "-", "="):
            return e[:i].strip(), ch, e[i + 1:].strip()
    return None


def _expr_at(text, i):
    """The expression that starts at text[i] and ends at the first top-level ';' or ',' (or an unmatched ')')."""
    d, j = 0, i
    while j < len(text):
        ch = text[j]
        if ch in "([{":
            d += 1
        elif ch in ")]}":
            if d == 0:
                break
            d -= 1
        elif ch in ";," and d == 0:
            break
        j += 1
    return text[i:j].strip()


def _args(text, i):
    d, cur, out = 0, [], []
    while i < len(text):
        ch = text[i]
        if ch in "([{":
            d += 1
        elif ch in ")]}":
            if d == 0:
                out.append("".join(cur).strip())
                return out
            d -= 1
        elif ch == "," and d == 0:
            out.append("".join(cur).strip())
            cur = []
            i += 1
            continue
        cur.append(ch)
        i += 1
    return out


class _Src:
    """One accepted file: its top-level functions (name, params, body) and per-file struct sizes."""

    def __init__(self, path):
        raw = (ROOT / path).read_text(errors="replace")
        self.text = _COMMENT.sub(" ", raw)
        self.funcs = []
        t, d, i, last = self.text, 0, 0, 0
        while i < len(t):
            ch = t[i]
            if ch == "{" and d == 0:
                head = t[last:i]
                k, dd = i + 1, 1
                while k < len(t) and dd:
                    dd += {"{": 1, "}": -1}.get(t[k], 0)
                    k += 1
                m = re.search(r"(\w+)\s*\(((?:[^()]|\([^()]*\))*)\)\s*(?:const\s*)?$", head)
                if m and not re.search(r"\b(?:struct|class|union|enum|namespace)\b[^;]*$", head):
                    self.funcs.append(dict(name=m.group(1), params=m.group(2), body=t[i + 1:k - 1]))
                i = last = k
                continue
            if ch in ";}" and d == 0:
                last = i + 1
            i += 1
        self.sizes = {}
        for name, off, ctype, _m in fu.struct_rows(raw):
            if off is None:
                self.sizes[name] = None
                continue
            base = re.sub(r"\[.*\]$", "", ctype)
            cnt = re.search(r"\[(.+)\]$", ctype)
            n = fu.eval_int(cnt.group(1)) if cnt else 1
            w = 4 if base.endswith("*") else fu.TYPE_SIZE.get(base)
            if name in self.sizes and self.sizes[name] is None:
                continue
            self.sizes[name] = off + w * n if (w and n is not None) else None
        for m in re.finditer(r"static_assert\(\s*sizeof\(\s*(\w+)\s*\)\s*==\s*(0x[0-9a-fA-F]+|\d+)", self.text):
            self.sizes[m.group(1)] = int(m.group(2), 0)

    def func_of_var(self, v):
        """Functions that declare v as a struct pointer (parameter or local)."""
        pat = re.compile(r"(\w+)\s*\*\s*(?:const\s+)?" + re.escape(v) + r"\b(?!\s*\()")
        return [(f, pat.search(f["params"]) is not None, pat.findall(f["params"] + ";" + f["body"]))
                for f in self.funcs if pat.search(f["params"]) or pat.search(f["body"])]


def _index_ok(idx, body):
    k = _int(idx)
    if k is not None:
        return 0 <= k < COUNT
    if not _IDENT.match(idx.strip()):
        return False
    v = re.escape(idx.strip())
    m = re.search(r"for\s*\(\s*(?:\w+\s+)?" + v + r"\s*=\s*(\w+)\s*;\s*" + v + r"\s*(<|<=)\s*(\w+)[uU]?\s*;", body)
    if not m or _int(m.group(1)) is None or _int(m.group(3)) is None:
        return False
    hi = _int(m.group(3)) - (1 if m.group(2) == "<" else 0)
    writes = re.findall(r"(?<![\w.>])" + v + r"\s*(?:[-+*/|&^]?=(?!=)|\+\+|--)|(?:\+\+|--)\s*" + v + r"\b", body)
    return 0 <= _int(m.group(1)) and hi < COUNT and len(writes) == 2  # the init and the increment only


class AliasProver:
    def __init__(self):
        self.src = {}
        self.cache = {}

    def get(self, path):
        if path not in self.src:
            self.src[path] = _Src(path)
        return self.src[path]

    def expr(self, s, f, e, depth):
        """Why expression e (in function f of file s) is an element pointer of the array, or None."""
        if depth > 8:
            return None
        e = _strip_parens(e)
        m = _CAST.match(e) or _CCAST.match(e)
        if m:
            return self.expr(s, f, m.group(1), depth + 1)
        m = _GP4_ARRAY.match(e)
        if m:
            return "GP4_ARRAY base" if int(m.group(1), 0) == ARR else None
        k = _int(e)
        if k is not None:
            return f"element start 0x{k:08x}" if element_start(k) else None
        m = _ADDR_ELEM.match(e)
        if m:
            inner = self.expr(s, f, m.group(1), depth + 1)
            return f"&[{m.group(2).strip()}] of ({inner})" if inner and _index_ok(m.group(2), f["body"]) else None
        sp = _split_top(e, "+-")
        if sp:
            left, op, right = sp
            lk, rk = fu.eval_int(left), _int(right)
            if lk is not None and rk is not None:
                v = lk + rk if op == "+" else lk - rk
                return f"element start 0x{v:08x}" if element_start(v) else None
            inner = self.expr(s, f, left, depth + 1)
            return f"({inner}) {op} {right}" if inner and rk is not None and 0 <= (rk if op == "+" else -rk) < COUNT else None
        m = _CALL0.match(e)
        if m:
            g = [x for x in s.funcs if x["name"] == m.group(1)]
            if len(g) != 1:
                return None
            rets = re.findall(r"\breturn\b([^;]*);", g[0]["body"])
            why = [self.expr(s, g[0], r, depth + 1) for r in rets]
            return f"{m.group(1)}() returns {why[0]}" if rets and all(why) else None
        m = _REGF.match(e)
        if m:
            return self.regfield(s, f, m.group(1), m.group(2), depth)
        if _IDENT.match(e):
            return self.var(s, f, e, depth + 1)
        return None

    def regfield(self, s, f, obj, reg, depth):
        b = f["body"]
        o = re.escape(obj)
        # the Regs object written whole: unproved, except its own declaration (`gp4::Regs c = *r;`) before the
        # first assignment of obj.reg, which the assignments below then override
        first_set = re.search(r"(?<![\w])" + o + r"\s*(?:\.|->)\s*" + reg + r"\s*[-+*/|&^]?=(?!=)", b)
        for m in re.finditer(r"(?<![\w.>])" + o + r"\s*=(?!=)", b):
            decl = re.search(r"\b[\w:]+\s+$", b[max(0, m.start() - 40):m.start()])
            if not (decl and decl.group(0).strip() not in ("return", "else") and first_set
                    and m.start() < first_set.start()):
                return None
        # passed to a call (by value, reference or pointer): unproved, except (owner answer 2026-12-10 (9a))
        # `gp4::call_regs(<addr>, obj)` to callees that each leave `reg` unchanged or rewrite it only with the
        # identical constant origin, when every assignment of obj.reg is that one constant
        passed = list(re.finditer(r"[(,]\s*&?\s*" + o + r"\s*[,)]", b))
        targets = []
        for m in passed:
            head = b[max(0, m.start() - 80):m.start() + 1]
            cm = re.search(r"\bcall_regs\s*(?:<[^<>]*>)?\s*\(\s*(0x[0-9a-fA-F]+)[uU]?\s*,\s*$", head)
            if not cm:
                return None
            targets.append(int(cm.group(1), 16))
        sets = [(m.group(1), _expr_at(b, m.end())) for m in
                re.finditer(r"(?<![\w])" + o + r"\s*(?:\.|->)\s*" + reg + r"\s*([-+*/|&^]?=)(?!=)", b)]
        if not sets or any(op != "=" for op, _ in sets):
            return None
        why = [self.expr(s, f, x, depth + 1) for _, x in sets]
        if not all(why):
            return None
        if targets:
            ks = {_int(x) for _, x in sets}
            if len(ks) != 1 or None in ks:
                return None
            k = next(iter(ks))
            t = _tracer()
            if not all(t.preserves(g, reg, const=k) for g in targets):
                return None
            return (f"{obj}.{reg} = {why[0]}; kept across call_regs " +
                    ", ".join(f"0x{g:08x}" for g in dict.fromkeys(targets)) + f" (unchanged or = 0x{k:08x} only, 9a)")
        return f"{obj}.{reg} = {why[0]}"

    def var(self, s, f, v, depth):
        key = (id(s), f["name"], v)
        if key in self.cache:
            return self.cache[key]
        self.cache[key] = None  # cycles are unproved
        self.cache[key] = r = self._var(s, f, v, depth)
        return r

    def _var(self, s, f, v, depth):
        q = re.escape(v)
        decl = re.compile(r"(\w+)\s*\*\s*(?:const\s+)?" + q + r"\b(?!\s*\()")
        pm = decl.search(f["params"])
        types = set(decl.findall(f["params"] + ";" + f["body"]))
        if not types:
            return None
        b = f["body"]
        if re.search(r"&\s*" + q + r"\b(?!\s*(?:\[|->|\.))", b):
            return None  # address taken
        sets = [_expr_at(b, m.end()) for m in re.finditer(r"(?<![\w.>])" + q + r"\s*=(?!=)", b)]
        other = re.findall(r"(?<![\w.>])" + q + r"\s*([*/|&^%]=|<<=|>>=)", b)
        steps = re.findall(r"(?<![\w.>])" + q + r"\s*(\+\+|--|\+=|-=)\s*([\w]*)|(\+\+|--)\s*" + q + r"\b", b)
        if other:
            return None
        if steps:
            if any(s.sizes.get(t) != STRIDE for t in types):
                return None  # a step of a struct pointer is a whole element only if the struct is 0x300
            if any(op in ("+=", "-=") and _int(k) is None for op, k, _ in steps):
                return None
        why = []
        if pm:
            idx = [x.strip() for x in _args(f["params"] + ")", 0)].index(next(
                x.strip() for x in _args(f["params"] + ")", 0) if decl.search(x)))
            calls = []
            for g in s.funcs:
                for m in re.finditer(r"(?<![\w.>])" + re.escape(f["name"]) + r"\s*\(", g["body"]):
                    a = _args(g["body"], m.end())
                    calls.append(self.expr(s, g, a[idx], depth + 1) if idx < len(a) else None)
            if not calls or not all(calls):
                return None
            why.append(f"parameter {v} of {f['name']} at {len(calls)} call sites: {calls[0]}")
        for x in sets:
            w = self.expr(s, f, x, depth + 1)
            if not w:
                return None
            why.append(f"{v} = {w}")
        if not why:
            return None
        if steps:
            why.append(f"{len(steps)} whole-element steps")
        return "; ".join(dict.fromkeys(why))

    def prove(self, path, base):
        """Why the per-file pointer `base` in file `path` only ever holds an element of the array, or None."""
        key = (path, base)
        if key not in self.cache:
            s = self.get(path)
            fs = s.func_of_var(base)
            res = [self.var(s, f, base, 0) for f, _p, _t in fs]
            self.cache[key] = res[0] if fs and all(res) else None
        return self.cache[key]


PROVER = AliasProver()


_TRACER = []


def _tracer():
    if not _TRACER:
        _TRACER.append(RecTracer())
    return _TRACER[0]


def alias_tie(r) -> bool:
    """A member row tied through a proved alias (the replacement of session 15's hand list)."""
    return r.get("kind") == "member" and bool(PROVER.prove(r["file"], r["base"]))


def element_start(v: int) -> bool:
    return ARR <= v < END and (v - ARR) % STRIDE == 0


class RecTracer(tb.Tracer):
    def classify(self, ins, reg, kind):
        if kind != "rec300":
            return super().classify(ins, reg, kind)
        m, ops = ins.mnemonic, ins.operands
        writes = ops and ops[0].type == x86.X86_OP_REG and ins.reg_name(ops[0].reg) == reg
        if m == "popal" or (m in ("pop", "xchg") and writes):
            return ("stop",)
        if not writes or m in ("cmp", "test", "push"):
            return ("pass",)
        src = ops[1] if len(ops) > 1 else None
        here = f"0x{ins.address:08x} {m} {ins.op_str}"
        if src is None:
            return ("stop",)
        if m in ("add", "sub") and src.type == x86.X86_OP_IMM and src.imm % STRIDE == 0:
            return ("pass",)
        if m == "mov" and src.type == x86.X86_OP_REG:
            r2 = ins.reg_name(src.reg)
            return ("follow", r2, kind, here) if r2 in tb.REG32 else ("stop",)
        if m == "mov" and src.type == x86.X86_OP_IMM and element_start(src.imm & 0xFFFFFFFF):
            return ("ev", f"{here} (array 0x006380d8, element {((src.imm & 0xFFFFFFFF) - ARR) // STRIDE})")
        if m == "lea" and src.type == x86.X86_OP_MEM and src.mem.base == 0 and src.mem.index == 0 \
                and element_start(src.mem.disp & 0xFFFFFFFF):
            return ("ev", f"{here} (array 0x006380d8)")
        return ("stop",)


def candidates():
    out = set()
    with open(fu.OUT, newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            if r["rw"] == "decl" or r["region"] != "R1" or fu.group_key(r).startswith("g:"):
                continue
            m = tb.WANT.search(r["base_origin"])
            if m:
                out.add((int(r["addr"], 16), m.group(1)))
    return out


def scan_index(t: RecTracer):
    """Every live instruction that addresses the array or multiplies by its stride."""
    hits = []
    for f in sorted(t.ext):
        for ins in t.insns(f):
            for o in ins.operands:
                v = None
                if o.type == x86.X86_OP_MEM and o.mem.base == 0 and ARR <= (o.mem.disp & 0xFFFFFFFF) < END:
                    v = o.mem.disp & 0xFFFFFFFF
                    idx = ins.reg_name(o.mem.index) if o.mem.index else ""
                elif o.type == x86.X86_OP_MEM and ARR <= (o.mem.disp & 0xFFFFFFFF) < END:
                    v, idx = o.mem.disp & 0xFFFFFFFF, ins.reg_name(o.mem.index) if o.mem.index else ins.reg_name(o.mem.base)
                elif o.type == x86.X86_OP_IMM and ARR <= (o.imm & 0xFFFFFFFF) < END:
                    v, idx = o.imm & 0xFFFFFFFF, ""
                if v is not None:
                    hits.append(dict(func=f"0x{f:08x}", at=f"0x{ins.address:08x}", ins=f"{ins.mnemonic} {ins.op_str}",
                                     element=(v - ARR) // STRIDE, off=f"0x{(v - ARR) % STRIDE:x}", index=idx))
            if ins.mnemonic == "imul" and any(o.type == x86.X86_OP_IMM and o.imm == STRIDE for o in ins.operands):
                hits.append(dict(func=f"0x{f:08x}", at=f"0x{ins.address:08x}", ins=f"{ins.mnemonic} {ins.op_str}",
                                 element=None, off=None, index="imul 0x300"))
    return hits


HEADER = ROOT / "include/gp4/types/proposed/Rec300_006380d8.h"
PADNAME = re.compile(r"^(?:Unknown|Pad|pad|_pad|reserved)", re.I)
WIDTH_T = {1: "uint8_t", 2: "uint16_t", 4: "uint32_t", 8: "double"}


def write_header() -> int:
    e = json.loads(EVID.read_text())
    e["evidence"] = [x for x in e["evidence"] if x["tie"] != "untied"]  # session 16: an unproved alias is no tie
    uses = collections.defaultdict(list)
    for x in e["evidence"]:
        uses[x["o"]].append(x)
    fields = {}
    for o, xs in uses.items():
        ws = {x["w"] for x in xs if x["w"] and "a" not in x["rw"]}
        if not ws:
            continue  # whole-record copies and address uses carry no field width (owner answer 10.1)
        assert len(ws) <= 2, f"0x{o:x}: widths {ws}"
        w = max(ws)  # narrower accesses inside the field are conflicts, noted by "also read as"
        xs = [x for x in xs if x["w"] is not None]
        types = collections.Counter(x["ctype"].replace("const ", "") for x in xs)
        ctype = collections.Counter(
            x["ctype"].replace("const ", "") for x in xs if x["w"] == w and "a" not in x["rw"]
        ).most_common(1)[0][0]
        by = collections.OrderedDict()
        for x in sorted(xs, key=lambda x: x["addr"]):
            by.setdefault(x["addr"], [set(), x["tie"]])[0].add(x["rw"])
        items = [f"{a} ({''.join(sorted(v[0]))}, {v[1]})" for a, v in by.items()]
        more = f" +{len(items) - 3}" if len(items) > 3 else ""
        other = [f"{t} ({n} use{'s' if n > 1 else ''})" for t, n in types.most_common() if t != ctype]
        note = f"also read as {', '.join(other)}" if other else ""
        fields[o] = dict(w=w, ctype=ctype, status="confirmed",
                         ev=", ".join(items[:3]) + more, note=note)
    decl = collections.defaultdict(set)
    for d in e["decl"]:
        if PADNAME.match(d["member"]) and "[" in d["ctype"]:
            continue  # a filler array
        if d["o"] not in fields and d["o"] < STRIDE:
            decl[(d["o"], d["ctype"])].add((d["addr"], d["member"]))
    for (o, ctype), fs in sorted(decl.items()):
        w = gen.ctype_size(ctype)
        if not w:
            continue
        fields[o] = dict(w=w, ctype=ctype, status="declared",
                         ev=", ".join(f"{a} (decl {m})" for a, m in sorted(fs)), note="")
    # no field may overlap another
    offs = sorted(fields)
    for a, b in zip(offs, offs[1:]):
        assert a + fields[a]["w"] <= b, f"overlap 0x{a:x}/0x{b:x}"
    tied = sorted({x["addr"] for x in e["evidence"]})
    ties = collections.Counter(x["tie"] for x in e["evidence"])
    tie_files = {k: len({x["addr"] for x in e["evidence"] if x["tie"] == k}) for k in ties}
    traced = e["traced"]
    L = []
    L += ["// Rec300_006380d8: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).",
          "// Generated by tools/laptop_rec300.py --header (laptop sessions 15-16). Function states: progress/ledger.txt;",
          "// extents: progress/functions.tsv; call edges: frozen ledger, 2026-12-08 (tools/laptop_freshness.py).",
          "//",
          "// One element of the global array at 0x006380d8: Rec300_006380d8[4].",
          "//   size 0x300   the original steps the array by 0x300 (12 `add ebx, 0x300` in tied functions, e.g.",
          "//                0x004121c7 at 0x004122fd); accepted code uses constant offsets k*0x300 + off up to",
          "//                0xbc8; 16 accepted files assert `sizeof(<per-file struct>) == 0x300`",
          "//   count 4      the next global any function refers to is 0x00638cd8 = 0x006380d8 + 4*0x300 (28",
          "//                functions use it on its own); 0x006383d8 / 0x006386d8 / 0x006389d8 (elements 1-3)",
          "//                are referred to directly; accepted loops run k = 0..3 (0x0041f805, 0x004190d7, 0x004200a7)",
          "// Ties (evidence rule of 2026-12-09):",
          f"//   global  the base is GP4_ARRAY / a constant at 0x006380d8 (+ k*0x300), constant offsets ({tie_files.get('global', 0)} files)",
          f"//   traced  a register base whose callers load `mov ebx, 0x6380d8` (docs/types/traced-rec300.tsv, {len(traced)} bases,",
          f"//           {tie_files.get('traced', 0)} files)",
          f"//   alias   a per-file struct pointer that the function binds only to the array ({tie_files.get('alias', 0)} files;",
          "//           proved from the source by AliasProver in tools/laptop_rec300.py: every assignment is the",
          "//           array base plus a constant or bounded loop index, steps are whole elements, nothing else",
          "//           writes it; session 16, replacing session 15's hand list)",
          "// Car: no traced car index reaches the array. The only computed index (0x0041e069, `imul edx, edx,",
          "//   0x300` then [edx + 0x6383a4]) is the global [0x0062789c], checked < 4. It is not merged with",
          "//   CarDynamicData. Behaviour pairs element i with wheel i: 0x0041062a writes elements 2/3 at",
          "//   +0x2c4/+0x2c8 when it clears the car's GP4PP per-wheel tyreLoad_0x2EC wheels 2/3, and elements",
          "//   0/1 with wheels 0/1; 0x004190d7 pairs element i with byte i of car +0x240. Name: none with a",
          "//   string; `low` proposal WheelState (README), not applied.",
          "// Status words: confirmed = used with this width through a tie above (function (rw, tie));",
          "//   declared = declared by a per-file struct and never used (a declaration is not a use).",
          "#ifndef GP4_TYPES_PROPOSED_REC300_006380D8_H",
          "#define GP4_TYPES_PROPOSED_REC300_006380D8_H",
          "",
          "#include <stddef.h>",
          "#include <stdint.h>",
          "",
          "#pragma pack(push, 1)",
          "// SIZE 0x300",
          "struct Rec300_006380d8 {"]
    pos, names = 0, []
    for o in sorted(fields):
        f = fields[o]
        if o > pos:
            L.append(f"    uint8_t pad_{pos:03x}[0x{o - pos:x}];")
        name = f"unk_{o:03x}"
        names.append((name, o))
        decl_t = f"{f['ctype']} {name};"
        tail = f" | {f['note']}" if f["note"] else ""
        L.append(f"    {decl_t:<26}// 0x{o:03x} {f['status']}: {f['ev']}{tail}")
        pos = o + f["w"]
    if pos < STRIDE:
        L.append(f"    uint8_t pad_{pos:03x}[0x{STRIDE - pos:x}];")
    L += ["};", "#pragma pack(pop)", ""]
    for name, o in names:
        L.append(f'static_assert(offsetof(Rec300_006380d8, {name}) == 0x{o:x}, "Rec300_006380d8::{name}");')
    L += ['static_assert(sizeof(Rec300_006380d8) == 0x300, "sizeof Rec300_006380d8 (stride)");',
          'static_assert(sizeof(Rec300_006380d8) * 4 == 0x00638cd8 - 0x006380d8, "four elements up to the next global");',
          "", "#endif  // GP4_TYPES_PROPOSED_REC300_006380D8_H", ""]
    HEADER.write_text("\n".join(L))
    c = collections.Counter(f["status"] for f in fields.values())
    print(f"{HEADER.relative_to(ROOT)}: {len(fields)} fields {dict(c)}; tied files {len(tied)} {tie_files}")
    return 0


def main() -> int:
    if "--header" in sys.argv:
        return write_header()
    t = RecTracer()
    rows = []
    for f, reg in sorted(candidates()):
        t.why = ""
        ev = t.entry(f, reg, "rec300")
        t.memo = {k: v for k, v in t.memo.items() if v}
        if ev:
            rows.append((f"0x{f:08x}", reg, "rec300", "traced", ev))
    with open(OUT, "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["func", "reg", "kind", "status", "evidence"])
        w.writerows(rows)
    print(f"{OUT.relative_to(ROOT)}: {len(rows)} traced (function, register) bases "
          f"of {len(candidates())} R1 register bases tried")

    car = gen.load_traced("car")
    sec = gen.load_traced("sector")
    both = sorted({(f, r) for f, r, *_ in rows} & (car | sec))
    print("also traced as car/sector:", both or "none")

    hits = scan_index(t)
    indexed = [h for h in hits if h["index"]]
    print(f"array references in GP4.exe: {len(hits)} in {len({h['func'] for h in hits})} functions; "
          f"indexed or imul 0x300: {len(indexed)}")
    for h in indexed:
        print("  ", h)

    # evidence rows
    gen.TRACED = OUT
    acc, decl = gen.load_evidence({GROUP}, re.compile(r"Unknown_006380d8|_Wheel$"), None, STRIDE, set(), "rec300")
    ev = []
    for r in acc:
        tie = None
        if fu.group_key(r) == GROUP:
            tie = "global"
        elif r["traced"]:
            tie = "traced"
        elif alias_tie(r):
            tie = "alias"
        if not tie:
            tie = "untied"
        ev.append(dict(addr=r["addr"], file=r["file"], kind=r["kind"], base=r["base"], struct=r["struct"],
                       o=r["o"] % STRIDE, w=r["w"], ctype=r["ctype"], rw=r["rw"], tie=tie,
                       note=r.get("note", ""), whole=bool(r.get("whole"))))
    dl = [dict(addr=d["addr"], file=d["file"], struct=d["struct"], o=int(d["offset"], 16), ctype=d["ctype"],
               member=d["base"]) for d in decl if d["offset"] != "?"]
    EVID.parent.mkdir(parents=True, exist_ok=True)
    EVID.write_text(json.dumps(dict(evidence=ev, decl=dl, hits=hits, traced=rows), indent=0))
    c = collections.Counter(e["tie"] for e in ev)
    print("evidence rows by tie:", dict(c), "files:", {k: len({e['addr'] for e in ev if e['tie'] == k}) for k in c})
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
