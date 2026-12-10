"""List the proposed headers that are new or changed since the desktop's adoption (laptop session 18, read-only).

Compares include/gp4/types/proposed/*.h with include/gp4/types/*.h, ignoring what adoption itself rewrites: the
first comment line ("proposed shared type ..." vs the desktop's three-line "adopted ..." banner) and the
`GP4_TYPES_PROPOSED_` include-guard prefix. Prints one line per header: NEW, CHANGED (with the count of differing
lines) or nothing when identical. This is the list for the re-adoption line in docs/laptop/REQUESTS.md.

    python tools/laptop_readopt.py
"""
from __future__ import annotations

import difflib
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
PROP = ROOT / "include/gp4/types/proposed"
ADOP = ROOT / "include/gp4/types"


def norm(text: str, adopted: bool) -> list[str]:
    lines = text.splitlines()
    if adopted:
        while lines and lines[0].startswith("//") and ("adopted" in lines[0] or "Compiled with MSVC" in lines[0]
                                                         or "ADOPTED.md" in lines[0]):
            lines.pop(0)
    elif lines and "proposed shared type" in lines[0] or (lines and "laptop draft" in lines[0]):
        lines.pop(0)
    return [re.sub(r"GP4_TYPES_PROPOSED_", "GP4_TYPES_", ln) for ln in lines]


def main() -> int:
    new, changed = [], []
    for p in sorted(PROP.glob("*.h")):
        a = ADOP / p.name
        if not a.exists():
            new.append(p.name)
            continue
        d = [x for x in difflib.unified_diff(norm(a.read_text(), True), norm(p.read_text(), False), n=0, lineterm="")
             if x[:1] in "+-" and not x.startswith(("+++", "---"))]
        if d:
            changed.append((p.name, len(d)))
    for n in new:
        print(f"NEW {n}")
    for n, k in changed:
        print(f"CHANGED {n} ({k} lines)")
    print(f"{len(new)} new, {len(changed)} changed", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
