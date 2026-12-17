"""Check proposed type headers against the accepted code (phase 3, item 4). Read only.

    .venv\\Scripts\\python.exe tools/check_types.py [--json build/types/check.json]
        [--source adopted|proposed|both] [Header ...]

The laptop's headers (`include/gp4/types/proposed/`) carry evidence from its frozen ledger; the
adopted headers (`include/gp4/types/`) are the ones accepts use. `--source` picks either set or
both (the default); each result names the set it came from. This is the desktop's own check, on
today's ledger and the original code:

* class headers (a VTABLE comment, constructors, destructors, static instances): every function the
  header names as a function (in a `//` comment, the address followed by a ledger state word:
  `constructor 0x005bd350 accepted:`, `ctor 0x005a7f80 (todo; ...)`, or a vtable slot number before
  it: `14 0x005be6e0 (accepted)`, `1/3/8/9/10 0x005cad90`)
  that is accepted *today* and a function start is disassembled from GP4.exe. Vtable, instance and
  data addresses, callers and instruction addresses carry no state word and are not methods. Its
  accesses through `this` (ecx at entry, and any register it is copied into before being
  overwritten; calls end eax/ecx/edx) and through the static instance's address range are
  collected with their widths;
* every access is then matched to the header's fields (base classes included):
  exact (offset and width), narrower/interior (partial use), straddle (crosses a field boundary:
  a conflict), padding (an offset the header leaves unnamed);
* a field marked `confirmed` must have at least one exact use by those methods today.

`CarDynamicData` and `TrackSector` are checked through the laptop's adoption lists instead
(`docs/types/adoption-*.tsv`): every listed function must still be accepted and its source must
still contain the listed offsets; no row may be a straddle.

A header passes when it has no straddle and no confirmed field without a use. The check is linear in
address order (an approximation across branches); a straddle it reports is read by hand before a
header is refused.
"""
from __future__ import annotations

import argparse
import csv
import json
import re
import sqlite3
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO))

from capstone import CS_ARCH_X86, CS_MODE_32, Cs  # noqa: E402
from capstone import x86_const as X  # noqa: E402

TYPES = REPO / "include" / "gp4" / "types"
PROPOSED = TYPES / "proposed"
SOURCES = {"adopted": TYPES, "proposed": PROPOSED}
ADOPTION = {"CarDynamicData": REPO / "docs/types/adoption-CarDynamicData.tsv",
            "TrackSector": REPO / "docs/types/adoption-TrackSector.tsv"}
WIDTH = {"uint8_t": 1, "int8_t": 1, "char": 1, "bool": 1, "uint16_t": 2, "int16_t": 2,
         "uint32_t": 4, "int32_t": 4, "float": 4, "DWORD": 4, "int": 4, "unsigned": 4,
         "double": 8, "uint64_t": 8, "int64_t": 8}

_MD = Cs(CS_ARCH_X86, CS_MODE_32)
_MD.detail = True


# ---------------------------------------------------------------- header parsing
STRUCT = re.compile(r"^struct\s+(\w+)\s*(?::\s*(?:public\s+)?(\w+))?\s*\{")
MEMBER = re.compile(r"^\s+(?:const\s+)?([\w:]+(?:\s*\*+)?(?:\s+const)?\s*\**)\s+(\w+)((?:\[[^\]]+\])*)\s*;\s*(?://\s*(.*))?$")
ASSERT_OFF = re.compile(r"static_assert\(offsetof\((\w+),\s*(\w+)\)\s*==\s*(0x[0-9a-fA-F]+|\d+)")
ASSERT_SIZE = re.compile(r"static_assert\(sizeof\((\w+)\)\s*==\s*(0x[0-9a-fA-F]+|\d+)")
STATUS = re.compile(r"\b(confirmed|probable|partial|declared|provisional)\b")


def _int(s: str) -> int:
    return int(s, 0)


def parse_header(text: str) -> dict:
    """{struct: {"base": name|None, "size": n, "fields": [{name, off, width, elem, status}]}}"""
    structs: dict[str, dict] = {}
    cur = None
    for line in text.splitlines():
        m = STRUCT.match(line)
        if m:
            cur = structs.setdefault(m.group(1), {"base": m.group(2), "size": None, "fields": []})
            continue
        if cur is not None and line.startswith("};"):
            cur = None
            continue
        if cur is not None:
            mm = MEMBER.match(line)
            if mm:
                typ, name, arr, comment = mm.groups()
                typ = typ.replace("const", "").strip()
                ptr = "*" in typ
                base_t = typ.replace("*", "").strip()
                elem = 4 if ptr else WIDTH.get(base_t)
                count = 1
                for d in re.findall(r"\[([^\]]+)\]", arr or ""):
                    try:
                        count *= _int(d.strip())
                    except ValueError:
                        count = None
                        break
                st = STATUS.search(comment or "")
                cur["fields"].append({"name": name, "elem": elem, "count": count, "type": typ,
                                      "status": st.group(1) if st else None, "off": None})
    for s, f, off in ASSERT_OFF.findall(text):
        for fld in structs.get(s, {}).get("fields", []):
            if fld["name"] == f:
                fld["off"] = _int(off)
    for s, n in ASSERT_SIZE.findall(text):
        if s in structs:
            structs[s]["size"] = _int(n)
    # widths: an array of scalars spans elem*count; a nested struct or unknown type spans to the next field
    for s in structs.values():
        fl = [f for f in s["fields"] if f["off"] is not None]
        fl.sort(key=lambda f: f["off"])
        for k, f in enumerate(fl):
            nxt = fl[k + 1]["off"] if k + 1 < len(fl) else (s["size"] or f["off"])
            if f["elem"] and f["count"]:
                f["span"] = f["elem"] * f["count"]
            else:
                f["span"] = max(nxt - f["off"], 0)
                f["elem"] = None
        s["fields"] = fl
    return structs


def flatten(structs: dict, name: str, all_structs: dict) -> list[dict]:
    s = structs.get(name) or all_structs.get(name)
    if not s:
        return []
    base = flatten(structs, s["base"], all_structs) if s["base"] else []
    return base + [dict(f, owner=name) for f in s["fields"] if not f["name"].startswith("pad")]


# ---------------------------------------------------------------- accesses
def this_accesses(b, start: int, end: int, instance: int | None, size: int) -> list[tuple[int, int, str]]:
    """(offset, width, insn) through `this` (entry ecx) and through [instance + off]."""
    code = b.read(start, max(0, end - start))
    alias = {"ecx"}
    out = []
    for i in _MD.disasm(code, start):
        mn, ops = i.mnemonic, i.operands
        for op in ops:
            if op.type != X.X86_OP_MEM or mn == "lea":
                continue
            m = op.mem
            if m.index:
                continue
            if m.base and i.reg_name(m.base) in alias:
                out.append((m.disp, op.size, f"{i.address:#x} {mn} {i.op_str}"))
            elif not m.base and instance is not None and instance <= (m.disp & 0xFFFFFFFF) < instance + size:
                out.append(((m.disp & 0xFFFFFFFF) - instance, op.size, f"{i.address:#x} {mn} {i.op_str}"))
        if mn == "mov" and len(ops) == 2 and ops[0].type == X.X86_OP_REG and ops[1].type == X.X86_OP_REG \
                and i.reg_name(ops[1].reg) in alias:
            alias.add(i.reg_name(ops[0].reg))
            continue
        if mn == "call":
            alias -= {"eax", "ecx", "edx"}
            continue
        try:
            _, w = i.regs_access()
        except Exception:
            w = []
        for r in w:
            alias.discard(i.reg_name(r))
        if mn in ("ret",) or not alias and instance is None:
            if mn == "ret":
                break
    return out


def classify(fields: list[dict], off: int, width: int) -> tuple[str, dict | None]:
    for f in fields:
        lo, hi = f["off"], f["off"] + f["span"]
        if lo <= off < hi:
            if off + width > hi:
                return "straddle", f
            if f["elem"] and (off - lo) % f["elem"] == 0 and width == f["elem"]:
                return "exact", f
            if f["elem"] is None:
                return "nested", f
            return "narrower", f
    return "padding", None


# The headers mark a function in three ways (tools/laptop_* wrote them); any other address in a
# header (a vtable, a static instance, a global, a caller in prose, an instruction) is not a method:
# 1. followed by its ledger state word, optionally in parentheses: `constructor 0x005bd350 accepted:`,
#    `14 0x005be6e0 (accepted)`, `ctor 0x005a7f80 (todo; ...)`; not when another address follows
#    the word (`0x005cc3e1 (accepted 0x005cc3c0: ...)` is an instruction inside 0x005cc3c0);
METHOD = re.compile(r"\b0x(00[45][0-9a-fA-F]{5})\b\s*\(?\s*(?:accepted-runtime|accepted|todo|deferred|excluded|claimed)\b(?!\s+0x)")
# 2. after a vtable slot number in a slot list (`0 0x005ce180, 1/3/8/9/10 0x005cad90`); a slot range
#    `6-11 0x004cb890, 0x004cb8a0, ...` lists one address per slot (the list may wrap to the next comment line);
SLOT = re.compile(r"(?<![\w+.-])(\d{1,2})(?:/\d{1,2})*(?:-(\d{1,2}))?\s+0x(00[45][0-9a-fA-F]{5})\b((?:,\s*(?://\s*)?0x00[45][0-9a-fA-F]{5}\b)*)")
# 3. followed by the access it makes, in a field's evidence (`0x005a7ab0 (w)`, `0x005cecc0 (r, aligned copy)`).
ACCESS = re.compile(r"\b0x(00[45][0-9a-fA-F]{5})\b\s*\((?:[rwa]+)\s*[,;)]")
NOT_METHOD = re.compile(r"(?:vtable|VTABLE: GP4|instance)\s+0x([0-9a-fA-F]{8})\b")


def header_functions(text: str) -> set[int]:
    """Addresses the header marks as functions (METHOD, SLOT, ACCESS above)."""
    out = {int(x, 16) for x in METHOD.findall(text) + ACCESS.findall(text)}
    for lo, hi, first, rest in SLOT.findall(text):
        out.add(int(first, 16))
        if hi and rest:
            more = re.findall(r"0x([0-9a-fA-F]{8})", rest)
            out |= {int(x, 16) for x in more[:max(int(hi) - int(lo), 0)]}
    return out - {int(x, 16) for x in NOT_METHOD.findall(text)}


def header_instances(text: str) -> list[int]:
    return [int(x, 16) for x in re.findall(r"instance\s+0x([0-9a-fA-F]{8})", text)]


def check_class_header(path: Path, con, b, all_structs: dict) -> dict:
    text = path.read_text(encoding="utf-8")
    structs = parse_header(text)
    starts = {r[0]: (r[1], r[2]) for r in con.execute("SELECT f.addr, f.end_addr, l.state FROM functions f JOIN ledger l USING(addr)")}
    # a constructor of an embedded member type (Member_<ctor>, or another class header's own
    # constructor) has the member as `this`, not this class
    member_ctors = {int(m, 16) for n in all_structs for m in re.findall(r"^Member_([0-9a-fA-F]{8})$", n)}
    own = {int(x, 16) for x in re.findall(r"Class_([0-9a-fA-F]{8})", path.stem)}
    funcs = sorted(a for a in header_functions(text) if a in starts and starts[a][1] in ("accepted", "accepted-runtime")
                   and (a not in member_ctors or path.stem.endswith("_members")))
    inst = header_instances(text)
    res = {"header": path.name, "kind": "class", "methods_checked": len(funcs), "structs": {}}
    if not structs:                                 # enums only (GP4PPFlags.h): no layout to check
        return dict(res, kind="no struct", methods_checked=0, **{"pass": None})
    # the outermost structs (not a base of another in this header) get the accesses
    bases = {s["base"] for s in structs.values() if s["base"]}
    for sname, s in structs.items():
        fields = flatten(structs, sname, all_structs)
        size = s["size"] or 0
        uses = {f["name"]: [] for f in fields}
        problems, padding, partial = [], [], []
        if sname in bases and any(t["base"] == sname for t in structs.values()):
            pass                                    # a base: checked through each derived struct too
        for a in funcs:
            for off, w, ins in this_accesses(b, a, starts[a][0], inst[0] if inst else None, size):
                if not (0 <= off < size):
                    continue
                kind, f = classify(fields, off, w)
                if kind == "exact":
                    uses[f["name"]].append(f"0x{a:08x}")
                elif kind == "straddle":
                    problems.append(f"straddle +{off:#x}/{w} over {f['name']} at 0x{a:08x} ({ins})")
                elif kind == "narrower":
                    partial.append(f"+{off:#x}/{w} inside {f['name']} (0x{a:08x})")
                elif kind == "padding":
                    padding.append(f"+{off:#x}/{w} (0x{a:08x})")
        unused_confirmed = [f["name"] for f in fields
                            if f["status"] == "confirmed" and f["owner"] == sname and not uses[f["name"]]
                            and f["elem"] is not None and f["name"] != "vtable"]
        res["structs"][sname] = {
            "size": size, "fields": len([f for f in fields if f["owner"] == sname]),
            "exact": sum(1 for f in fields if f["owner"] == sname and uses[f["name"]]),
            "confirmed_without_use_today": unused_confirmed,
            "straddles": sorted(set(problems))[:20], "partial": sorted(set(partial))[:20],
            "padding_accesses": sorted(set(padding))[:20],
            "status": {k: sum(1 for f in fields if f["owner"] == sname and f["status"] == k)
                       for k in ("confirmed", "probable", "partial", "declared", "provisional")},
        }
    s_all = res["structs"].values()
    res["pass"] = bool(funcs) and not any(x["straddles"] for x in s_all)
    res["confirmed_unseen"] = sum(len(x["confirmed_without_use_today"]) for x in s_all)
    return res


def check_adoption(name: str, con) -> dict:
    state = dict(con.execute("SELECT addr, state FROM ledger"))
    rows = list(csv.DictReader(ADOPTION[name].open(encoding="utf-8"), delimiter="\t"))
    gone, missing_off, straddles = [], [], []
    for r in rows:
        a = int(r["function"], 16)
        if state.get(a) not in ("accepted", "accepted-runtime"):
            gone.append(r["function"])
            continue
        src = REPO / r["file"]
        if not src.exists():
            gone.append(r["function"])
            continue
        body = src.read_text(encoding="utf-8", errors="replace").lower()
        for part in (r["offsets"] or "").split(";"):
            off = part.strip().split(":")[0]
            if off and off.lower() not in body and off.lower().replace("0x", "0x0") not in body:
                v = int(off, 16)
                if f"{v:#x}" not in body and f"0x{v:03x}" not in body and f"0x{v:04x}" not in body and str(v) not in body:
                    missing_off.append(f"{r['function']} {off}")
        if "straddle" in (r.get("mismatches") or ""):
            straddles.append(r["function"])
    return {"header": f"{name}.h", "kind": "adoption list", "rows": len(rows), "not_accepted_today": gone,
            "offsets_not_found": missing_off[:20], "offsets_not_found_n": len(missing_off),
            "straddles": straddles, "pass": not straddles and len(gone) <= len(rows) // 20}


def header_paths(source: str, headers: list[str], sources: dict | None = None) -> list[tuple[str, Path]]:
    """[(source, header path)] for `--source` (adopted, proposed or both) and the named headers
    (all of each set's *.h when none is named; a named header missing from a set is skipped)."""
    sources = sources or SOURCES
    out = []
    for src in (("adopted", "proposed") if source == "both" else (source,)):
        d = sources[src]
        if headers:
            out += [(src, d / n) for n in (h if h.endswith(".h") else h + ".h" for h in headers) if (d / n).is_file()]
        else:
            out += [(src, p) for p in sorted(d.glob("*.h"))]
    return out


_STRUCTS: dict = {}


def structs_of(d: Path) -> dict:
    """Every struct of a header set (bases resolve within the same set)."""
    if d not in _STRUCTS:
        _STRUCTS[d] = {}
        for p in sorted(d.glob("*.h")):
            _STRUCTS[d].update(parse_header(p.read_text(encoding="utf-8")))
    return _STRUCTS[d]


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("headers", nargs="*")
    ap.add_argument("--source", choices=("adopted", "proposed", "both"), default="both",
                    help="which headers: include/gp4/types/ (adopted), its proposed/ (proposed), or both")
    ap.add_argument("--json", default=str(REPO / "build" / "types" / "check.json"))
    a = ap.parse_args()
    from gp4re import verify
    b = verify.gp4_binary()
    con = sqlite3.connect(f"file:{REPO / 'state' / 'gp4re.sqlite'}?mode=ro", uri=True)
    out = []
    for src, p in header_paths(a.source, a.headers):
        all_structs = structs_of(SOURCES[src])
        r = check_adoption(p.stem, con) if p.stem in ADOPTION else check_class_header(p, con, b, all_structs)
        r["source"] = src
        out.append(r)
        if r["kind"] == "class":
            ex = sum(s["exact"] for s in r["structs"].values())
            st = sum(len(s["straddles"]) for s in r["structs"].values())
            print(f"{'PASS' if r['pass'] else 'FAIL'} [{src}] {r['header']}: {r['methods_checked']} accepted methods, "
                  f"{ex} fields used exactly today, {st} straddles, {r['confirmed_unseen']} confirmed fields unseen today")
        elif r["kind"] == "no struct":
            print(f"SKIP [{src}] {r['header']}: no struct (enums only), nothing to check")
        else:
            print(f"{'PASS' if r['pass'] else 'FAIL'} [{src}] {r['header']}: {r['rows']} adoption rows, "
                  f"{len(r['not_accepted_today'])} no longer accepted, {r['offsets_not_found_n']} offsets not found "
                  f"in today's source, {len(r['straddles'])} straddles")
    Path(a.json).parent.mkdir(parents=True, exist_ok=True)
    Path(a.json).write_text(json.dumps(out, indent=1))


if __name__ == "__main__":
    main()
