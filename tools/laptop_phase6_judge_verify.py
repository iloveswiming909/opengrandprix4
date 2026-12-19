#!/usr/bin/env python3
"""L11 verification: compile-check the proposals in docs/types/phase6-judgement.tsv.

For every file a judgement row touches, the file is patched (mechanical rows of
phase6-substitutions.tsv first, then the judgement rows, whose `old` is always the
original line) and both objects are compiled and compared like
tools/laptop_phase6_verify.py does.  Writes build/phase6/judge-verify.json.

Files whose judgement needs a header-correct row first are expected to fail the
patched compile ("blocked").

    python tools/laptop_phase6_judge_verify.py [--only 0x0040489c,...]
"""
from __future__ import annotations

import csv
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO))
sys.path.insert(0, str(REPO / "tools"))
from gp4re import msvc  # noqa: E402
import laptop_phase6_verify as V  # noqa: E402

JTSV = REPO / "docs" / "types" / "phase6-judgement.tsv"
STSV = REPO / "docs" / "types" / "phase6-substitutions.tsv"
OUT = REPO / "build" / "phase6" / "judge"


def same(a: dict, b: dict, ren: list[tuple[str, str]]) -> str | None:
    """V.same, but renames only match a whole name: `Unknown_X` inside `Unknown_X_Sub`
    is not the same type (mangled names keep it as `PAUUnknown_X_Sub@@`)."""
    def fix(x):
        for o, n in sorted(ren, key=lambda p: -len(p[0])):
            if isinstance(x, bytes):
                x = re.sub(re.escape(o.encode()) + rb"(?![\w$])", n.encode(), x)
            else:
                x = re.sub(re.escape(o) + r"(?![\w$])", n, x)
        return x
    if len(a["secs"]) != len(b["secs"]):
        return f"{len(a['secs'])} vs {len(b['secs'])} sections"
    for s, t in zip(a["secs"], b["secs"]):
        if s["name"] != t["name"] or s["flags"] != t["flags"]:
            return f"section {s['name']} vs {t['name']}"
        if fix(s["raw"]) != t["raw"]:
            return f"section {s['name']}: bytes differ ({len(s['raw'])} vs {len(t['raw'])})"
        lit = lambda n: "??_C@<string>" if n.startswith("??_C@") else n   # noqa: E731
        if [(o, lit(fix(n)), ty) for o, n, ty in s["rel"]] != [(o, lit(n), ty) for o, n, ty in t["rel"]]:
            return f"section {s['name']}: relocations differ"
    return None


def apply_rows(path: Path, rows: list[dict]) -> str:
    lines = path.read_text(encoding="utf-8").split("\n")
    for r in rows:
        i = int(r["line"]) - 1
        if lines[i] != V.unesc(r["old"]):
            raise SystemExit(f"{path}:{r['line']}: old text does not match:\n{lines[i]}\n{V.unesc(r['old'])}")
        lines[i] = None if r["new"] == "" else V.unesc(r["new"])
    return "\n".join(x for x in lines if x is not None)


def main(argv: list[str]) -> int:
    only = set()
    if "--only" in argv:
        only = {int(x, 16) for x in argv[argv.index("--only") + 1].split(",")}

    judge = defaultdict(dict)          # file -> {line: row}
    with JTSV.open(encoding="utf-8") as fh:
        for r in csv.DictReader(fh, delimiter="\t", quoting=csv.QUOTE_NONE):
            if r["file"].startswith("src/"):
                judge[r["file"]][int(r["line"])] = r
    mech = defaultdict(list)           # file -> rows of lines with no judgement row
    with STSV.open(encoding="utf-8") as fh:
        for r in csv.DictReader(fh, delimiter="\t", quoting=csv.QUOTE_NONE):
            if r["file"] in judge and int(r["line"]) not in judge[r["file"]]:
                mech[r["file"]].append(r)

    env = msvc.msvc_env()
    res = {}
    for rel in sorted(judge):
        if only and int(Path(rel).stem, 16) not in only:
            continue
        src = REPO / rel
        rs = mech[rel] + [judge[rel][k] for k in sorted(judge[rel])]
        patched = apply_rows(src, rs)
        strip = lambda t: re.sub(r"//[^\n]*", "", t)                    # noqa: E731
        if strip(patched) == strip(src.read_text(encoding="utf-8")):
            res[rel] = "comment only"
            continue
        pp = OUT / "patched" / rel
        pp.parent.mkdir(parents=True, exist_ok=True)
        pp.write_text(patched, encoding="utf-8")
        ren = []
        for r in rs:
            for m in re.finditer(r"\b(Unknown_\w+) -> (\w+);", r.get("evidence", "")):
                if (m.group(1), m.group(2)) not in ren:
                    ren.append((m.group(1), m.group(2)))
            if "impl" in r["rule"]:
                mo = re.search(r"GP4_IMPL\(\s*0x[0-9a-fA-F]+\s*,\s*(\w+)", V.unesc(r["old"]))
                mn = re.search(r"GP4_IMPL\(\s*0x[0-9a-fA-F]+\s*,\s*(\w+)", V.unesc(r["new"]))
                if mo and mn:
                    ren.append((mo.group(1), mn.group(1)))
        e1 = V.compile_(src, OUT / "obj" / "orig" / (Path(rel).stem + ".obj"), env)
        e2 = V.compile_(pp, OUT / "obj" / "patched" / (Path(rel).stem + ".obj"), env)
        if e1 or e2:
            res[rel] = f"build failed: {'original ' + e1 if e1 else ''}{'patched ' + e2 if e2 else ''}"
        else:
            d = same(V.coff(OUT / "obj" / "orig" / (Path(rel).stem + ".obj")),
                     V.coff(OUT / "obj" / "patched" / (Path(rel).stem + ".obj")), ren)
            res[rel] = d or "identical"
        print(f"{rel}: {res[rel][:160]}", flush=True)
    (OUT / "judge-verify.json").write_text(json.dumps(res, indent=1), encoding="utf-8")
    bad = {k: v for k, v in res.items() if v not in ("identical", "comment only")}
    print(f"{len(res)} files: {sum(v == 'identical' for v in res.values())} identical, "
          f"{sum(v == 'comment only' for v in res.values())} comment only, {len(bad)} differ/fail")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
