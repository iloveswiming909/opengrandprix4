#!/usr/bin/env python3
"""L9 (phase 6 lists), step 3: check that the substitutions in docs/types/phase6-substitutions.tsv
leave the compiled code unchanged.

For every file the TSV changes in code (comment-only files are skipped), the rows are applied to a
copy (build/phase6/patched/<path>), and the original and the copy are compiled with gp4re's own
flags (gp4re/msvc.py CFLAGS, include/ on the path, one cl at a time: laptop memory). The two COFF
objects must match section by section (name, flags, raw bytes) and relocation by relocation
(offset, type, target symbol), where the only allowed difference is the GP4_IMPL rename: the old
name replaced by the new one in symbol names and in the registry record's name string.

Writes build/phase6/verify.json; prints the files whose objects differ.

    python tools/laptop_phase6_verify.py [--only 0x0040489c,...]
"""
from __future__ import annotations

import csv
import json
import re
import struct
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO))
from gp4re import msvc  # noqa: E402

TSV = REPO / "docs" / "types" / "phase6-substitutions.tsv"
OUT = REPO / "build" / "phase6"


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


def apply(path: Path, rows: list[dict]) -> str:
    lines = path.read_text(encoding="utf-8").split("\n")
    for r in rows:
        i = int(r["line"]) - 1
        if lines[i] != unesc(r["old"]):
            raise SystemExit(f"{path}:{r['line']}: old text does not match")
        lines[i] = None if r["new"] == "" else unesc(r["new"])
    return "\n".join(x for x in lines if x is not None)


def coff(p: Path) -> dict:
    b = p.read_bytes()
    machine, nsec, _ts, symptr, nsym, opt, _ch = struct.unpack_from("<HHIIIHH", b, 0)
    strtab = symptr + 18 * nsym

    def name8(raw: bytes) -> str:
        if raw[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", raw, 4)[0]
            return b[strtab + off:b.index(b"\0", strtab + off)].decode("latin1")
        return raw.rstrip(b"\0").decode("latin1")

    syms, i = {}, 0
    while i < nsym:
        e = b[symptr + 18 * i:symptr + 18 * i + 18]
        syms[i] = name8(e[:8])
        i += 1 + e[17]
    secs = []
    for k in range(nsec):
        h = b[20 + opt + 40 * k:20 + opt + 40 * (k + 1)]
        nm = h[:8].rstrip(b"\0").decode("latin1")
        if nm.startswith("/"):
            off = int(nm[1:])
            nm = b[strtab + off:b.index(b"\0", strtab + off)].decode("latin1")
        size, rawp, relp, _ln, nrel, _nln, flags = struct.unpack_from("<IIIIHHI", h, 16)
        raw = b[rawp:rawp + size] if rawp else b""
        rel = [struct.unpack_from("<IIH", b, relp + 10 * j) for j in range(nrel)]
        if nm.startswith((".debug", ".drectve", ".chks64")):           # .chks64: a checksum of the rest
            continue
        secs.append({"name": nm, "flags": flags, "raw": raw,
                     "rel": [(o, syms.get(s, f"#{s}"), t) for o, s, t in rel]})
    return {"secs": secs}


def compile_(src: Path, obj: Path, env: dict) -> str | None:
    obj.parent.mkdir(parents=True, exist_ok=True)
    rc, out = msvc._run(["cl", *msvc.CFLAGS, f"/I{REPO / 'include'}", f"/Fo{obj}", str(src)], env, REPO)
    return None if rc == 0 and obj.exists() else out[-800:]


def same(a: dict, b: dict, ren: list[tuple[str, str]]) -> str | None:
    def fix(x):
        if isinstance(x, bytes):
            for o, n in ren:
                x = x.replace(o.encode(), n.encode())
            return x
        for o, n in ren:
            x = re.sub(rf"(?<![A-Za-z0-9]){o}(?![A-Za-z0-9])", n, x)
        return x
    if len(a["secs"]) != len(b["secs"]):
        return f"{len(a['secs'])} vs {len(b['secs'])} sections"
    for s, t in zip(a["secs"], b["secs"]):
        if s["name"] != t["name"] or s["flags"] != t["flags"]:
            return f"section {s['name']} vs {t['name']}"
        if fix(s["raw"]) != t["raw"]:
            return f"section {s['name']}: bytes differ ({len(s['raw'])} vs {len(t['raw'])})"
        if [(o, fix(n), ty) for o, n, ty in s["rel"]] != t["rel"]:
            return f"section {s['name']}: relocations differ"
    return None


def main(argv: list[str]) -> int:
    only = set()
    if "--only" in argv:
        only = {int(x, 16) for x in argv[argv.index("--only") + 1].split(",")}
    rows = defaultdict(list)
    with TSV.open(encoding="utf-8") as fh:
        for r in csv.DictReader(fh, delimiter="\t", quoting=csv.QUOTE_NONE):
            rows[r["file"]].append(r)
    env = msvc.msvc_env()
    res = {}
    for rel, rs in sorted(rows.items()):
        src = REPO / rel
        if only and int(Path(rel).stem, 16) not in only:
            continue
        patched = apply(src, rs)
        strip = lambda t: re.sub(r"//[^\n]*", "", t)                      # noqa: E731
        if strip(patched) == strip(src.read_text(encoding="utf-8")):
            res[rel] = "comment only"
            continue
        pp = OUT / "patched" / rel
        pp.parent.mkdir(parents=True, exist_ok=True)
        pp.write_text(patched, encoding="utf-8")
        ren = []
        for r in rs:                       # the struct's name is part of C++-mangled symbol names
            for m in re.finditer(r"\b(Unknown_\w+) -> (\w+);", r["evidence"]):
                if (m.group(1), m.group(2)) not in ren:
                    ren.append((m.group(1), m.group(2)))
        for r in rs:
            if "impl" in r["rule"]:
                o, n = unesc(r["old"]), unesc(r["new"])
                mo = re.search(r"GP4_IMPL\(\s*0x[0-9a-fA-F]+\s*,\s*(\w+)", o)
                mn = re.search(r"GP4_IMPL\(\s*0x[0-9a-fA-F]+\s*,\s*(\w+)", n)
                if mo and mn:
                    ren.append((mo.group(1), mn.group(1)))
        e1 = compile_(src, OUT / "obj" / "orig" / (Path(rel).stem + ".obj"), env)
        e2 = compile_(pp, OUT / "obj" / "patched" / (Path(rel).stem + ".obj"), env)
        if e1 or e2:
            res[rel] = f"build failed: {'original ' + e1 if e1 else ''}{'patched ' + e2 if e2 else ''}"
        else:
            d = same(coff(OUT / "obj" / "orig" / (Path(rel).stem + ".obj")),
                     coff(OUT / "obj" / "patched" / (Path(rel).stem + ".obj")), ren)
            res[rel] = d or "identical"
        print(f"{rel}: {res[rel][:200]}", flush=True)
    prev = json.loads((OUT / "verify.json").read_text()) if (OUT / "verify.json").exists() and only else {}
    prev.update(res)
    (OUT / "verify.json").write_text(json.dumps(prev, indent=1), encoding="utf-8")
    bad = {k: v for k, v in prev.items() if v not in ("identical", "comment only")}
    print(f"{len(prev)} files: {sum(v == 'identical' for v in prev.values())} identical objects, "
          f"{sum(v == 'comment only' for v in prev.values())} comment only, {len(bad)} differ or fail")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
