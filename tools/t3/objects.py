"""T3 groundwork: an object-boundary map of GP4.exe's .text (read-only).

The VC6 linker lays out each object's code contiguously. Inside one object the compiler pads
between functions with its own alignment filler (0x90 or multi-byte nops); between section
contributions the linker pads with its own filler. Changes in that filler, in function
alignment, and data islands inside .text therefore mark where one compiled object (or COMDAT)
ends and the next begins.

This tool only reads GP4.exe and the ledger (opened read-only). It writes a JSON report.

    python tools/t3/objects.py                     # summary to stdout
    python tools/t3/objects.py --json out.json     # full report (gaps, segments, candidates)
"""
from __future__ import annotations

import argparse
import collections
import json
import sqlite3
import sys
from pathlib import Path

import pefile

ROOT = Path(__file__).resolve().parents[2]
EXE = ROOT / "Grand-Prix-4" / "Grand Prix 4" / "GP4.exe"
DB = ROOT / "state" / "gp4re.sqlite"

REGIONS = [
    (0x401000, "R1"), (0x446160, "R2"), (0x510000, "R3"), (0x560000, "R4"),
    (0x5A4000, "R5"), (0x5DA800, "R6"), (0x5F0000, None),
]

# Multi-byte nop families. "msvc" are the fillers Microsoft's compilers emit (npad macro in
# listing files); "gnu" are the fillers of GNU as and Intel's compiler (lea esi,[esi+0] with a
# redundant SIB byte, lea edi,[edi*1+0]). One gap mixing families is reported as such.
NOPS = {
    "msvc": [
        bytes.fromhex("8da42400000000"),  # lea esp,[esp+0]      (npad 7)
        bytes.fromhex("8d9b00000000"),    # lea ebx,[ebx+0]      (npad 6)
        bytes.fromhex("8d642400"),        # lea esp,[esp+0]      (npad 4)
        bytes.fromhex("8d4900"),          # lea ecx,[ecx+0]      (npad 3)
        bytes.fromhex("8bff"),            # mov edi,edi          (npad 2)
        bytes.fromhex("8bc0"),            # mov eax,eax
        bytes.fromhex("8bc9"),            # mov ecx,ecx
    ],
    "gnu": [
        bytes.fromhex("8dbc2700000000"),  # lea edi,[edi*1+0]
        bytes.fromhex("8db42600000000"),  # lea esi,[esi*1+0]
        bytes.fromhex("8db600000000"),    # lea esi,[esi+0]
        bytes.fromhex("8dbf00000000"),    # lea edi,[edi+0]
        bytes.fromhex("8d742600"),        # lea esi,[esi*1+0]
        bytes.fromhex("8d7600"),          # lea esi,[esi+0]
        bytes.fromhex("8d7f00"),          # lea edi,[edi+0]
        bytes.fromhex("89f6"),            # mov esi,esi
        bytes.fromhex("89ff"),            # mov edi,edi (GNU encoding)
    ],
}


def region_of(addr: int) -> str | None:
    for (lo, name), (hi, _) in zip(REGIONS, REGIONS[1:]):
        if lo <= addr < hi:
            return name
    return None


def classify_gap(gap: bytes) -> str:
    """Name the filler of one inter-function gap."""
    if not gap:
        return "none"
    if len(gap) > 32:
        return "island"          # data, a string pool, or code no function covers
    s = set(gap)
    if s == {0xCC}:
        return "cc"
    if s == {0x00}:
        return "zero"
    if s == {0x90}:
        return "nop90"
    families: set[str] = set()
    i = 0
    while i < len(gap):
        if gap[i] == 0x90:
            i += 1
            continue
        for fam, toks in NOPS.items():
            tok = next((t for t in toks if gap.startswith(t, i)), None)
            if tok:
                families.add(fam)
                i += len(tok)
                break
        else:
            return "code"        # not filler: an uncovered tail (often after a no-return call)
    return "+".join(sorted(families)) + "-nops" if families else "nop90"


def load(exe: Path, db: Path):
    pe = pefile.PE(str(exe), fast_load=True)
    text = next(s for s in pe.sections if s.Name.rstrip(b"\0") == b".text")
    base = pe.OPTIONAL_HEADER.ImageBase + text.VirtualAddress
    data = text.get_data()[: text.Misc_VirtualSize]
    con = sqlite3.connect(f"file:{db}?mode=ro", uri=True)
    funcs = sorted(con.execute("select addr, end_addr from functions"))
    states = dict(con.execute("select addr, state from ledger"))
    whys = dict(con.execute("select addr, why from ledger"))
    # Lowest string literal each function references. Literals are object-local (they sit in the
    # object's own data contribution), and the linker lays out data contributions in the same
    # object order as code, so within one object this address climbs with the code address.
    lits = set(r[0] for r in con.execute("select gaddr from strings"))
    lit = {}
    for a, g in con.execute("select addr, gaddr from func_globals"):
        if g in lits:
            lit[a] = min(g, lit.get(a, g))
    return base, data, funcs, states, whys, lit


def filler_suffix(chunk: bytes) -> int:
    """Length of the longest filler run that ends `chunk` (the bytes before the next start).

    Function ends from the analysis are unreliable (an absorbed far tail inflates end_addr), so
    the gap is measured backwards from the next start instead: the longest suffix of at most 32
    bytes that is pure filler. A zero run counts only from two bytes up."""
    best = 0
    for k in range(1, min(32, len(chunk)) + 1):
        tail = chunk[-k:]
        f = classify_gap(tail)
        if f in ("cc", "nop90") or f.endswith("-nops"):
            best = k
        elif f == "zero" and k >= 2:   # a lone 00 is usually a ret n / imm32 high byte
            best = k
    return best


def analyse(base, data, funcs, states, whys, lit):
    gaps = []
    starts = [a for a, _ in funcs if base <= a < base + len(data)]
    for a, n in zip(starts, starts[1:]):
        chunk = data[a - base:n - base]
        k = filler_suffix(chunk)
        g = chunk[len(chunk) - k:] if k else b""
        gaps.append({
            "after": a, "start": n - k, "next": n, "len": k,
            "fill": classify_gap(g), "next_align": n % 16, "region": region_of(n),
            "next_excluded": states.get(n) == "excluded",
            "next_why": whys.get(n) if states.get(n) == "excluded" else None,
        })

    # Segments: maximal runs where the alignment regime (aligned16 vs not) holds. A run of
    # 16-aligned starts with compiler filler is "one or more C++ objects"; an unaligned,
    # unpadded run is MASM, or C built without function alignment.
    segs = []
    cur = None
    for g in gaps:
        regime = "a16" if g["next_align"] == 0 else "u"
        if cur and cur["regime"] == regime:
            cur["end"] = g["next"]
            cur["n"] += 1
            cur["fills"][g["fill"]] += 1
        else:
            if cur:
                segs.append(cur)
            cur = {"regime": regime, "start": g["next"], "end": g["next"], "n": 1,
                   "fills": collections.Counter([g["fill"]])}
    if cur:
        segs.append(cur)
    # Short unaligned runs inside aligned code are just functions that happen to follow a
    # function ending on a 16-byte boundary minus nothing; merge runs shorter than 3.
    merged = []
    for s in segs:
        if merged and s["n"] < 3:
            m = merged[-1]
            m["end"], m["n"] = s["end"], m["n"] + s["n"]
            m["fills"].update(s["fills"])
        else:
            merged.append(s)

    # Boundary candidates, strongest evidence first.
    cands = []
    prev_fam = None
    for g in gaps:
        why = []
        if g["fill"] == "cc":
            why.append("linker 0xCC filler")
        if g["fill"] == "zero":
            why.append("zero filler")
        if g["fill"] == "island":
            why.append(f"island of {g['len']} bytes")
        fam = g["fill"] if g["fill"].endswith("-nops") else None
        if fam and prev_fam and fam != prev_fam:
            why.append(f"nop family {prev_fam} -> {fam}")
        if fam:
            prev_fam = fam
        if why:
            cands.append({"at": g["next"], "region": g["region"], "evidence": why,
                          "next_excluded": g["next_excluded"], "next_why": g["next_why"]})
    # Literal order: a function whose lowest literal lies below the previous literal-using
    # function's (in the same data section) starts a new object, or references another object's
    # literal (weaker evidence than filler; noisy for shared pools).
    prev = None
    for a in sorted(lit):
        g = lit[a]
        if prev and g < prev[1] and (g >> 20) == (prev[1] >> 20):
            cands.append({"at": a, "region": region_of(a),
                          "evidence": [f"literal order drops {prev[1]:#x} -> {g:#x} after {prev[0]:#x}"],
                          "next_excluded": states.get(a) == "excluded", "next_why": None})
        prev = (a, g)
    cands.sort(key=lambda c: c["at"])
    return gaps, merged, cands


def summarise(gaps, segs, cands):
    by_region = collections.defaultdict(collections.Counter)
    align = collections.defaultdict(collections.Counter)
    for g in gaps:
        by_region[g["region"]][g["fill"]] += 1
        align[g["region"]]["a16" if g["next_align"] == 0 else "a4" if g["next_align"] % 4 == 0
                           else "odd"] += 1
    out = {"fills": {r: dict(c) for r, c in sorted(by_region.items(), key=lambda x: str(x[0]))},
           "start_alignment": {r: dict(c) for r, c in sorted(align.items(), key=lambda x: str(x[0]))},
           "segments": len(segs),
           "candidates": collections.Counter(e.split(" ")[0] for c in cands for e in c["evidence"])}
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--exe", type=Path, default=EXE)
    ap.add_argument("--db", type=Path, default=DB)
    ap.add_argument("--json", type=Path, help="write the full report here")
    args = ap.parse_args(argv)
    base, data, funcs, states, whys, lit = load(args.exe, args.db)
    gaps, segs, cands = analyse(base, data, funcs, states, whys, lit)
    summary = summarise(gaps, segs, cands)
    print(json.dumps(summary, indent=1, default=dict))
    if args.json:
        def h(x):
            return {k: (hex(v) if k in ("after", "start", "next", "at", "end") and isinstance(v, int)
                        else dict(v) if isinstance(v, collections.Counter) else v)
                    for k, v in x.items()}
        args.json.write_text(json.dumps({
            "summary": summary,
            "segments": [h(s) for s in segs],
            "candidates": [h(c) for c in cands],
            "gaps": [h(g) for g in gaps if g["fill"] != "none"],
        }, indent=1, default=dict))
    return 0


if __name__ == "__main__":
    sys.exit(main())
