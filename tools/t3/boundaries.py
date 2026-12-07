"""T3 groundwork: cross-check object-boundary candidates (read-only).

tools/t3/objects.py proposes boundaries from filler, alignment and string-literal order. This
tool checks them against an independent signal: vtables. A class's virtual methods are
normally compiled in one object, so the code span [lowest method, highest method] of one vtable
should not contain an object boundary. Vtables are runs of 2+ consecutive dwords in .rdata that
point at known function starts. Only methods found in exactly one vtable count (inherited and
shared methods live in other objects), and spans over 64 KB are ignored.

    python tools/t3/boundaries.py [--region R5] [--json out.json]
"""
from __future__ import annotations

import argparse
import bisect
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import objects  # noqa: E402

import pefile  # noqa: E402

MAX_SPAN = 0x10000


def vtables(exe: Path, starts: set[int]):
    pe = pefile.PE(str(exe), fast_load=True)
    rd = next(s for s in pe.sections if s.Name.rstrip(b"\0") == b".rdata")
    base = pe.OPTIONAL_HEADER.ImageBase + rd.VirtualAddress
    data = rd.get_data()
    out, run = [], []
    for off in range(0, len(data) - 3, 4):
        v = struct.unpack_from("<I", data, off)[0]
        if v in starts:
            run.append(v)
            continue
        if len(run) >= 2:
            out.append((base + off - 4 * len(run), run))
        run = []
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--region", default="R5")
    ap.add_argument("--json", type=Path)
    args = ap.parse_args(argv)

    base, data, funcs, states, whys, lit = objects.load(objects.EXE, objects.DB)
    gaps, segs, cands = objects.analyse(base, data, funcs, states, whys, lit)
    starts = {a for a, _ in funcs}
    vts = vtables(objects.EXE, starts)

    # Only a vtable's own methods (in no other vtable) locate its class's object: inherited
    # and shared methods (e.g. one default handler in many menu vtables) live in other objects.
    seen = {}
    for _, meths in vts:
        for m in set(meths):
            seen[m] = seen.get(m, 0) + 1
    spans = []
    for va, meths in vts:
        inreg = [m for m in set(meths) if objects.region_of(m) == args.region and seen[m] == 1]
        if len(inreg) < 2:
            continue
        lo, hi = min(inreg), max(inreg)
        if hi - lo <= MAX_SPAN:
            spans.append((lo, hi, va, len(meths)))

    cc = sorted(int(g["next"]) for g in gaps if g["fill"] == "cc" and g["region"] == args.region)
    reg_cands = [c for c in cands if c["region"] == args.region]
    rows = []
    for c in reg_cands:
        at = c["at"]
        inside = [s for s in spans if s[0] < at <= s[1]]
        i = bisect.bisect_left(cc, at)
        near_cc = min([abs(at - cc[j]) for j in (i - 1, i) if 0 <= j < len(cc)], default=None)
        kind = c["evidence"][0].split(" ")[0]
        rows.append({"at": hex(at), "kind": kind, "evidence": c["evidence"],
                     "inside_vtables": [hex(s[2]) for s in inside],
                     "nearest_cc": near_cc, "verdict": "contradicted" if inside else "consistent"})

    by = {}
    for r in rows:
        k = (r["kind"], r["verdict"])
        by[k] = by.get(k, 0) + 1
    summary = {"region": args.region, "vtables": len(vts), "region_vtable_spans": len(spans),
               "candidates": len(rows),
               "by_kind_verdict": {f"{k[0]}/{k[1]}": v for k, v in sorted(by.items())},
               "cc_positions": len(cc)}
    print(json.dumps(summary, indent=1))
    if args.json:
        args.json.write_text(json.dumps({"summary": summary, "candidates": rows,
                                         "spans": [[hex(a), hex(b), hex(v), n] for a, b, v, n in spans]},
                                        indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
