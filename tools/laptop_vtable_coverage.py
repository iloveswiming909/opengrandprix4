#!/usr/bin/env python3
"""The remaining-work list for L1 classes: one row per split vtable (laptop session 16, read-only).

Inputs (all read-only): build/types/classes/_vtables_split.json (the 196 split vtables: slot count,
address, the functions that store it), GP4.exe (slots, constructor allocations, through
laptop_class_scan.Scan), progress/functions.tsv and progress/ledger.txt (extents, kind, region, state,
through tools/laptop_freshness.py), the frozen ledger (call edges, `?mode=ro`), the proposed headers in
include/gp4/types/proposed/ and build/types/field-usage.tsv (tools/laptop_field_usage.py).

Per vtable:
  region   the region most of its slot functions are in (progress/functions.tsv)
  scope    game, or library when most slot functions are not `game` (crt, d3dx, compiler, lib?, ...)
  slots    the split slot count
  family   vtables joined by a constructor chain (a function that stores vtable A calls one that stores
           vtable B: A derives from B) or by a shared slot function that is specific (held by at most
           FAMILY_MAX_HOLDERS vtables and at least 16 bytes long, so `ret` stubs and _purecall don't join
           unrelated classes); a base with at most ROOT_MAX_SLOTS slots (a destructor-only root that
           unrelated classes share, e.g. 0x005f9a0c, 0x005f9c48) does not join; the family's base is the vtable no other family member derives from
           (fewest slots on a tie)
  covered  a class header was written for it: a class scan (build/types/classes/*.json) whose header
           exists in include/gp4/types/proposed/, or one of the three derived shaders that add no fields
           (MultiTexture, Null, Visor: CGP4Shader.h describes them). A mere mention does not count
  methods  distinct slot functions plus the functions that store the vtable: accepted (accepted or
           accepted-runtime) / todo (todo or deferred) / other (excluded)
  tied     accepted files among those methods that use a non-global base (a field-usage row other than
           GLOBAL / ARRAY / decl): the files a class header would make readable
  size     allocation sizes seen before a call to a storing function (`push n; call alloc`)

Writes docs/types/vtable-coverage.md (summary, ranked uncovered game families, the full table) and
docs/types/vtable-coverage.tsv.

    python tools/laptop_vtable_coverage.py     # about 1-2 min (constructor allocation scan)
"""
from __future__ import annotations

import collections
import csv
import json
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import laptop_class_scan as cs  # noqa: E402

SPLIT = ROOT / "build/types/classes/_vtables_split.json"
HDRS = ROOT / "include/gp4/types/proposed"
# scan name -> header (the same mapping as laptop_audit.py)
HDR_OF_SCAN = {"HandleTable": "SlotTable", "VoiceManager": "VoiceSlotTable", "V0x005f9a40": "CAAudioDriverDX8EAX",
               "V0x005f9eb8": "CAAudioDriverDX8EAX", "V0x005f9c80": "CAAudioDriverDX8EAX",
               "V0x005f0884": "GP4ScreenTextObject", "V0x005f08b4": "GP4ScreenPosObject",
               "V0x005f0d78": "F1AudioDataTransfer", "V0x005f05f0": "RenderTextureManager",
               "V0x005f0f4c": "GPAudio",
               "Class_005f9e88": "SampleBank"}
# derived shader classes with no fields of their own (session 8: size 0x60 = CGP4Shader's, "need none")
NEED_NONE = {0x005F058C: "CGP4Shader.h", 0x005F05A4: "CGP4Shader.h", 0x005F0710: "CGP4Shader.h",
             0x005F0D14: "Class_005f0cec.h",  # session 17: size 0x14 = Class_005f0cec's
             0x005FA094: "SlotTable.h",  # session 18: new(0x10) in 0x005b4200 = SlotTable's size
             0x005F9E7C: "Class_005fa05c.h",  # session 18: HeapAlloc(0x10) in 0x004d8840 = Class_005fa05c's size
             0x005F9C2C: "Class_005f9e9c.h",  # session 19: allocated with 0x28 = Class_005f9e9c's size
             0x005F0818: "Class_005f0758.h"}  # session 20: embedded 0x30 after a base object in 0x004798b0
OUT_MD = ROOT / "docs/types/vtable-coverage.md"
OUT_TSV = ROOT / "docs/types/vtable-coverage.tsv"
FAMILY_MAX_HOLDERS = 12
ROOT_MAX_SLOTS = 2  # bases this small (virtual destructor only, or one more slot) are roots, not families
ACC = {"accepted", "accepted-runtime"}
TODO = {"todo", "deferred"}
OP_NEW = 0x00446A40  # operator new (the allocation before most constructor calls in the class scans)


def h8(a):
    return f"0x{a:08x}"


def same_object(L, j) -> bool:
    """The call at L[j] runs on the same object: the last write of ecx before it is not `lea ecx, [r + k]`
    with k != 0 (a member subobject) and not a load from memory (another object)."""
    for k in range(j - 1, max(-1, j - 8), -1):
        p = L[k]
        if p.mnemonic in ("call", "ret", "jmp"):
            return True
        if p.op_str.startswith("ecx,") and p.mnemonic in ("mov", "lea", "add", "sub"):
            src = p.operands[1]
            if p.mnemonic == "lea":
                return src.mem.disp == 0
            if p.mnemonic in ("add", "sub"):
                return False
            return src.type == 1  # X86_OP_REG
    return True


def alloc_size(L, b):
    """The size an allocation at L[b] (a call) asks for: `push n; call 0x00446a40` (operator new) or
    `push n; push 0; push heap; call [HeapAlloc]`; None otherwise."""
    p = L[b]
    if not p.operands:
        return None
    pushes = []
    for k in range(b - 1, max(-1, b - 6), -1):
        if L[k].mnemonic != "push":
            break
        pushes.append(L[k].operands[0])
    if p.operands[0].type == 2 and p.operands[0].imm == OP_NEW and pushes and pushes[0].type == 2:
        return pushes[0].imm
    if p.operands[0].type == 3 and len(pushes) >= 3 and pushes[1].type == 2 and pushes[1].imm == 0 \
            and pushes[2].type == 2:
        return pushes[2].imm
    # `push n; push 0; call [GetProcessHeap]; push eax; call [HeapAlloc]` (session 17: the 0x005f0850 factory
    # 0x0047edb0); instructions that do not touch esp may sit between the pushes (`add ebp, 4` at 0x0047f0f3)
    # The two calls may also go through registers loaded from the IAT (`call esi` ... `call edi` in 0x00509f00),
    # with a `mov edi, [HeapAlloc]` between them.
    def _quiet(q):
        return q.mnemonic not in ("call", "pop", "ret", "push") and "esp" not in q.op_str \
            and not q.mnemonic.startswith("j")
    if p.operands[0].type in (1, 3) and len(pushes) == 1 and pushes[0].type == 1:
        g = b - 2
        while g >= 0 and g > b - 5 and _quiet(L[g]):
            g -= 1
        if g < 0 or L[g].mnemonic != "call" or not L[g].operands or L[g].operands[0].type not in (1, 3):
            return None
        got = []
        for k in range(g - 1, max(-1, g - 7), -1):
            q = L[k]
            if q.mnemonic == "push":
                got.append(q.operands[0])
                if len(got) == 2:
                    break
            elif q.mnemonic in ("call", "pop", "ret") or "esp" in q.op_str or q.mnemonic.startswith("j"):
                break
        if len(got) == 2 and got[0].type == 2 and got[0].imm == 0 and got[1].type == 2:
            return got[1].imm
    return None


def alloc_via_reg(L, j):
    """Fallback when another call sits between the allocation and the constructor call L[j] (a by-value
    string argument copied by 0x00477bb0 in 0x0047edb0): the constructor's `mov ecx, R` (within 3
    instructions) traced back, at most 40 instructions, to an allocation call followed by `mov R, eax`."""
    reg = None
    for k in range(j - 1, max(-1, j - 4), -1):
        q = L[k]
        if q.mnemonic == "mov" and q.op_str.startswith("ecx, ") and len(q.operands) == 2 and q.operands[1].type == 1:
            reg = q.op_str.split(", ")[1]
            break
    if not reg or reg in ("eax", "esp"):
        return None
    for b in range(j - 1, max(0, j - 40), -1):
        q = L[b]
        if q.mnemonic == "call":
            n_ = alloc_size(L, b)
            if n_ and b + 1 < len(L) and L[b + 1].mnemonic == "mov" and L[b + 1].op_str == f"{reg}, eax":
                return n_
        elif q.op_str.startswith(f"{reg},") and q.mnemonic not in ("test", "cmp", "push"):
            if not (b - 1 >= 0 and L[b - 1].mnemonic == "call"):
                return None  # R is overwritten by something other than the allocation's result
    return None


def main() -> int:
    split = json.loads(SPLIT.read_text())
    s = cs.Scan()
    kind, region = {}, {}
    with open(ROOT / "progress/functions.tsv", newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            a = int(r["addr"], 16)
            kind[a], region[a] = r["kind"], r["region"]
    vts = {}
    for _acc, n, va, storers in split:
        v = int(va, 16)
        slots = []
        for k in range(n):
            slots.append(s.bin.u32(v + 4 * k))
        vts[v] = dict(slots=slots, storers=[int(x, 16) for x in storers])

    holders = collections.defaultdict(set)
    for v, d in vts.items():
        for f in set(d["slots"]):
            holders[f].add(v)
    storer_of = collections.defaultdict(set)
    for v, d in vts.items():
        for f in d["storers"]:
            storer_of[f].add(v)

    # constructor chains: a storer of v calls a storer of w on the same object -> v derives from w. The
    # primary base is the first such w (in the storers' call order) with more than ROOT_MAX_SLOTS slots.
    derives = collections.defaultdict(list)
    for v, d in vts.items():
        for f in sorted(d["storers"]):
            L = s.insns(f)
            for j, ins in enumerate(L):
                if ins.mnemonic == "call" and ins.operands and ins.operands[0].type == 2:  # X86_OP_IMM
                    if not same_object(L, j):
                        continue  # a member object's constructor or destructor (ecx = this + k), not a base
                    for w in sorted(storer_of.get(ins.operands[0].imm, ())):
                        if w != v and w not in derives[v]:
                            derives[v].append(w)
    primary = {}
    for v, ws in derives.items():
        # a primary base's vtable is a prefix of the derived one, so it can't have more slots
        big = [w for w in ws if ROOT_MAX_SLOTS < len(vts[w]["slots"]) <= len(vts[v]["slots"])]
        if big:
            primary[v] = big[0]

    def root_of(v):
        seen = set()
        while v in primary and v not in seen:
            seen.add(v)
            v = primary[v]
        return v

    parent = {v: root_of(v) for v in vts}

    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    # vtables with no substantive base and no derived class join through a specific shared slot function
    # (held by 2..FAMILY_MAX_HOLDERS vtables, at least 16 bytes): two tables of one class or of twins
    lone = {v for v in vts if v not in primary and not any(p == v for p in primary.values())}
    for f, hs in holders.items():
        size = s.ext.get(f, f) - f
        hs = sorted(h for h in hs if h in lone)
        if 2 <= len(holders[f]) <= FAMILY_MAX_HOLDERS and size >= 16 and len(hs) >= 2:
            for w in hs[1:]:
                ra, rb = find(hs[0]), find(w)
                if ra != rb:
                    parent[max(ra, rb)] = min(ra, rb)
    fam = collections.defaultdict(list)
    for v in vts:
        fam[find(v)].append(v)
    fam_base = {v: find(v) for v in vts}

    # coverage: a class header written for the vtable's class (a scan in build/types/classes/ whose header
    # exists), or a derived class that adds no fields and is described by its base's header
    covered = collections.defaultdict(list)
    for jf in sorted((ROOT / "build/types/classes").glob("*.json")):
        d = json.loads(jf.read_text())
        if not isinstance(d, dict) or not d.get("vtable"):
            continue
        v = int(d["vtable"], 16)
        for name in (HDR_OF_SCAN.get(d["name"], d["name"]), f"Class_{v:08x}"):
            if (HDRS / f"{name}.h").exists() and f"{name}.h" not in covered[v]:
                covered[v].append(f"{name}.h")
    for v, h in NEED_NONE.items():
        covered[v].append(h + " (no own fields)")
    covered = {v: hs for v, hs in covered.items() if hs}

    # field-usage: accepted files with a non-global base
    uses = collections.Counter()
    with open(cs.fu.OUT, newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            if r["rw"] != "decl" and r["base"] not in ("GLOBAL", "ARRAY"):
                uses[int(r["addr"], 16)] += 1

    rows = []
    for v, d in sorted(vts.items()):
        meth = sorted(set(d["slots"]) | set(d["storers"]))
        st = collections.Counter()
        for f in meth:
            x = s.state.get(f, "todo")
            st["acc" if x in ACC else "todo" if x in TODO else "other"] += 1
        regs = collections.Counter(region.get(f, "?") for f in d["slots"])
        kinds = collections.Counter(kind.get(f, "?") for f in d["slots"])
        scope = "game" if kinds["game"] * 2 > sum(kinds.values()) else "library"
        tied = sorted(f for f in meth if s.state.get(f) in ACC and uses[f])
        sizes = set()
        for f in d["storers"]:
            for c in sorted(s.callers.get(f, ())):
                L = s.insns(c)
                for j, n in enumerate(L):
                    if n.mnemonic == "call" and n.operands and n.operands[0].type == 2 and n.operands[0].imm == f:
                        n_ = None
                        for b in range(j - 1, max(0, j - 14), -1):
                            if L[b].mnemonic == "call":
                                n_ = alloc_size(L, b)
                                break
                        if not n_:
                            n_ = alloc_via_reg(L, j)
                        if n_:
                            sizes.add(n_)
        rows.append(dict(vtable=h8(v), region=regs.most_common(1)[0][0], scope=scope, slots=len(d["slots"]),
                         family=h8(fam_base[v]), family_size=len(fam[find(v)]),
                         covered=",".join(covered.get(v, [])), accepted=st["acc"], todo=st["todo"], other=st["other"],
                         tied=len(tied), sizes=",".join(f"0x{x:x}" for x in sorted(sizes)),
                         storers=",".join(h8(f) for f in d["storers"])))

    with open(OUT_TSV, "w", newline="") as fh:
        w = csv.DictWriter(fh, fieldnames=list(rows[0]), delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(rows)

    # families
    by_fam = collections.defaultdict(list)
    for r in rows:
        by_fam[r["family"]].append(r)
    fams = []
    for base, rs in by_fam.items():
        cov = [r for r in rs if r["covered"]]
        unc = [r for r in rs if not r["covered"]]  # the work left: counts are over uncovered members only
        scope = "game" if sum(r["scope"] == "game" for r in rs) * 2 > len(rs) else "library"
        fams.append(dict(base=base, n=len(rs), scope=scope, covered=len(cov), region=collections.Counter(
            r["region"] for r in rs).most_common(1)[0][0], tied=sum(r["tied"] for r in unc),
            accepted=sum(r["accepted"] for r in unc), todo=sum(r["todo"] for r in unc),
            sizes=sorted({x for r in unc for x in r["sizes"].split(",") if x}, key=lambda x: int(x, 16)),
            slots=next(r["slots"] for r in rs if r["vtable"] == base)))
    unc_game = sorted((f for f in fams if f["scope"] == "game" and f["covered"] < f["n"]),
                      key=lambda f: (-f["tied"], -f["accepted"], f["base"]))
    n_cov = sum(1 for r in rows if r["covered"])
    n_ug = sum(1 for r in rows if not r["covered"] and r["scope"] == "game")
    n_ul = sum(1 for r in rows if not r["covered"] and r["scope"] == "library")

    L = ["# Vtable coverage (laptop L1 work list)", "",
         "Generated by `tools/laptop_vtable_coverage.py` (session 16; read-only). One row per split vtable",
         "(`build/types/classes/_vtables_split.json`). Function states per progress/ledger.txt, extents, kind and",
         "region per progress/functions.tsv, call edges from the frozen ledger (2026-12-08). Column meanings are in",
         "the tool's docstring; the full table is `vtable-coverage.tsv`.", "",
         "## Summary", "",
         f"- **{len(rows)} split vtables** in {len(fams)} families: **{n_cov} covered** by a proposed class header, "
         f"**{n_ug} uncovered game**, **{n_ul} uncovered library** (most slot functions are not `game`).",
         f"- Uncovered game families: {len(unc_game)} (a family counts while any member is uncovered).",
         "- Ranked by tied files (accepted methods that use a non-global base), then accepted methods, both "
         "counted over the family's uncovered vtables only. Sizes are allocations (`push n; call 0x00446a40`, "
         "or `HeapAlloc(heap, 0, n)`) seen before a call to a function that stores an uncovered vtable.",
         "- Methods: distinct slot functions plus the functions that store the vtable (constructors, destructors); "
         "a function shared by several vtables counts once per vtable.", "",
         "### Top 10 uncovered game families", "",
         "| rank | base vtable | region | vtables (covered) | base slots | tied files | methods accepted / todo | size evidence |",
         "|---|---|---|---|---|---|---|---|"]
    for i, f in enumerate(unc_game[:10], 1):
        L.append(f"| {i} | {f['base']} | {f['region']} | {f['n']} ({f['covered']}) | {f['slots']} | {f['tied']} | "
                 f"{f['accepted']} / {f['todo']} | {', '.join(f['sizes']) or '-'} |")
    L += ["", "## All uncovered game families (the L1 order)", "",
          "| rank | base vtable | region | vtables (covered) | tied files | accepted / todo | sizes |", "|---|---|---|---|---|---|---|"]
    for i, f in enumerate(unc_game, 1):
        L.append(f"| {i} | {f['base']} | {f['region']} | {f['n']} ({f['covered']}) | {f['tied']} | {f['accepted']} / {f['todo']} | "
                 f"{', '.join(f['sizes']) or '-'} |")
    L += ["", "## Every vtable", "",
          "| vtable | region | scope | slots | family (base, size) | covered by | accepted / todo / excluded | tied files | sizes |",
          "|---|---|---|---|---|---|---|---|---|"]
    for r in rows:
        L.append(f"| {r['vtable']} | {r['region']} | {r['scope']} | {r['slots']} | {r['family']} ({r['family_size']}) | "
                 f"{r['covered'] or '-'} | {r['accepted']} / {r['todo']} / {r['other']} | {r['tied']} | {r['sizes'] or '-'} |")
    OUT_MD.write_text("\n".join(L) + "\n")
    print(f"{OUT_MD.relative_to(ROOT)}: {len(rows)} vtables, {len(fams)} families; covered {n_cov}, "
          f"uncovered game {n_ug}, uncovered library {n_ul}; uncovered game families {len(unc_game)}")
    for f in unc_game[:12]:
        print(" ", f)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
