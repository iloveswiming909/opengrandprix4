"""Adopt proposed type headers (phase 3, item 4): copy, record field status, generate layouts.

    .venv\\Scripts\\python.exe tools/adopt_types.py [--check build/types/check.json] Header ...

For each named header in include/gp4/types/proposed/ (the laptop's; never edited) that passed
tools/check_types.py, this writes include/gp4/types/<Header>.h: the same declarations, with the
banner saying it is adopted and the include guard renamed (GP4_TYPES_PROPOSED_X -> GP4_TYPES_X).
The field status words stay in each member's comment, as the laptop's evidence wrote them, and
include/gp4/types/ADOPTED.md records per field: offset, width, the laptop's status and the
desktop's check today (exact uses by accepted, class-tied methods). Then
`python -m gp4re.layout_gen gen` writes specs/layouts/type_<Struct>.json for every adopted struct.
Finally (item 30) the whole accepted set is rebuilt and linked, so a renamed or retyped field
fails at adoption time and not at the next accept; --skip-link-check opts out.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO))
sys.path.insert(0, str(REPO / "tools"))

import check_types  # noqa: E402

PROPOSED = REPO / "include" / "gp4" / "types" / "proposed"
TYPES = REPO / "include" / "gp4" / "types"
STAMP = "2026-12-10"


def adopt_text(text: str, name: str, stamp: str = STAMP, phase: str = "phase 3") -> str:
    lines = text.splitlines()
    head = (f"// {name}: shared type, adopted {stamp} by the desktop ({phase}) from the laptop's proposal "
            f"include/gp4/types/proposed/{name}.h.\n// Compiled with MSVC 19.44 (x86); checked against "
            f"today's accepted code by tools/check_types.py; field status per member as the proposal's "
            f"evidence recorded it\n// (include/gp4/types/ADOPTED.md adds the desktop's check per field). "
            f"Changes go through the lead (AGENTS.md rule 5).")
    if lines and "proposed shared type" in lines[0]:
        lines = lines[1:]
    out = head + "\n" + "\n".join(lines) + "\n"
    return out.replace("GP4_TYPES_PROPOSED_", "GP4_TYPES_")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("headers", nargs="+")
    ap.add_argument("--check", default=str(REPO / "build" / "types" / "check.json"))
    ap.add_argument("--stamp", default=STAMP)
    ap.add_argument("--phase", default="phase 3")
    ap.add_argument("--ruled", action="append", default=[], metavar='NAME="why"',
                    help="adopt a header check_types failed on a straddle the lead read by hand and ruled out")
    ap.add_argument("--skip-link-check", action="store_true",
                    help="do not rebuild and link the whole accepted set after adopting (item 30 check)")
    a = ap.parse_args()
    ruled = dict(x.split("=", 1) for x in a.ruled)
    checks = {r["header"]: r for r in json.loads(Path(a.check).read_text())}
    rows = []
    for h in a.headers:
        name = h[:-2] if h.endswith(".h") else h
        src = PROPOSED / f"{name}.h"
        r = checks.get(f"{name}.h")
        if not r or not (r["pass"] or name in ruled):
            print(f"refused {name}: not passed by tools/check_types.py")
            continue
        text = src.read_text(encoding="utf-8")
        (TYPES / f"{name}.h").write_text(adopt_text(text, name, a.stamp, a.phase), encoding="utf-8", newline="\n")
        if name in ruled:
            print(f"  {name}: adopted on the lead's ruling: {ruled[name]}")
        structs = check_types.parse_header(text)
        for sname, s in structs.items():
            seen = {}
            if r["kind"] == "class":
                cs = r["structs"].get(sname, {})
                unseen = set(cs.get("confirmed_without_use_today", []))
            else:
                unseen = set()
            for f in s["fields"]:
                if f["name"].startswith("pad"):
                    continue
                if r["kind"] == "class":
                    today = "not seen by the linear this-scan" if f["name"] in unseen else (
                        "exact use" if f["status"] == "confirmed" else "-")
                else:
                    today = f"adoption list: {r['rows']} rows, all accepted"
                rows.append((name, sname, f["off"], f.get("span"), f["name"], f["status"] or "-", today))
        print(f"adopted {name}")
    md = TYPES / "ADOPTED.md"
    done = {r[0] for r in rows}
    keep = []    # rows of headers not adopted in this run stay as they were
    if md.exists() and "\n## Fields\n" in md.read_text(encoding="utf-8"):
        for ln in md.read_text(encoding="utf-8").split("\n## Fields\n")[1].splitlines():
            cells = [c.strip() for c in ln.strip().strip("|").split("|")]
            if len(cells) == 7 and cells[0] not in ("header", "---") and cells[0] not in done:
                keep.append(ln)
    old = md.read_text(encoding="utf-8").split("\n## Fields\n")[0] if md.exists() else ""
    head = old or ("# Adopted shared types\n\nWritten by `tools/adopt_types.py`. Each header was copied from "
                   "`include/gp4/types/proposed/` (the laptop's drafts) after it compiled on MSVC 19.44 x86 and "
                   "`tools/check_types.py` found no straddling access by today's accepted code. Status words are "
                   "the proposal's (see `docs/types/README.md`): confirmed, probable, partial, declared, provisional. "
                   "The last column is the desktop's check today.\n")
    with md.open("w", encoding="utf-8", newline="\n") as fh:
        fh.write(head.rstrip() + "\n\n## Fields\n\n| header | struct | offset | bytes | field | status | desktop check |\n|---|---|---|---|---|---|---|\n")
        for ln in keep:
            fh.write(ln + "\n")
        for n, sname, off, span, fname, st, today in rows:
            fh.write(f"| {n} | {sname} | 0x{off:x} | {span if span is not None else ''} | `{fname}` | {st} | {today} |\n")
    if done and not a.skip_link_check:
        # Item 30 (p8 s1): a renamed or retyped field must fail here, at adoption, not at the next
        # accept - 0x005a7f80's unk_010/object_010 rename broke every commit-time full link and cost
        # lane B two passing accepts. The object cache makes this cheap: only sources whose included
        # material changed recompile.
        print("link check: rebuilding the whole accepted set so a renamed field fails at adoption time...",
              flush=True)
        from gp4re import msvc
        b = msvc.build_recon(files=None, root=REPO, out_name="adopt-link")
        if b["status"] != "pass":
            print(f"LINK CHECK FAILED ({b.get('file')}): the accepted set no longer builds after adopting "
                  f"{', '.join(sorted(done))}. Fix the source or the header before merging.\n"
                  f"{(b.get('log') or '')[-1500:]}")
            return 1
        print(f"link check: the whole accepted set builds and links ({b.get('objects', 0)} objects)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
