#!/usr/bin/env python3
"""Re-run tools/laptop_class_scan.py for every class JSON in build/types/classes/ (session 19).

Each JSON records its name, --instance and --vtable; the extra methods given by hand are the
methods whose `why` includes "given". One Scan() is shared by all runs (it is read-only), so the
whole set takes about one scan's start-up time plus a few seconds per class instead of ~30 s each.

    python tools/laptop_class_rescan.py            # rescan all (then run laptop_class_status.py)
    python tools/laptop_class_rescan.py V0x005fa05c FontManager
"""
from __future__ import annotations

import json
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import laptop_class_scan as cs  # noqa: E402

CLS = ROOT / "build" / "types" / "classes"


def argv_of(d: dict) -> list[str]:
    a = [d["name"]]
    if d.get("instance"):
        a += ["--instance", d["instance"]]
    if d.get("vtable"):
        a += ["--vtable", d["vtable"]]
    for m, info in d.get("methods", {}).items():
        why = info.get("why") or []
        if any(w == "given" for w in why):
            a += ["--method", m]
    return a


def main() -> int:
    want = set(sys.argv[1:])
    shared = cs.Scan()
    cs.Scan = lambda: shared  # one read-only scan for every run
    for p in sorted(CLS.glob("*.json")):
        if p.name.startswith("_") or (want and p.stem not in want):
            continue
        sys.argv = ["laptop_class_scan.py"] + argv_of(json.loads(p.read_text()))
        cs.main()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
