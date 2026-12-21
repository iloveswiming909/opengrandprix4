#!/usr/bin/env python3
"""Apply docs/types/phase6-substitutions.tsv to the accepted sources, producing one
candidate per function under build/phase6/candidates/<addr8>/cand.cpp for the lead's
re-accept batch (phase 6 type adoption with no model tokens).

Each TSV row rewrites one source line (old -> new, with \\t \\n \\' escapes); every row
must match its source line exactly or the whole file is rejected. Candidates are
lint-checked by default and a manifest.json records what was produced.

Usage:
    python tools/phase6_apply.py [--tsv TSV] [--root REPO] [--out DIR]
                                 [--only 0xADDR,...] [--rule struct,callee,...]
                                 [--dry-run] [--no-lint]
"""
from __future__ import annotations

import argparse
import csv
import json
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO))
from gp4re.verify import lint_candidate  # noqa: E402

TSV = REPO / "docs" / "types" / "phase6-substitutions.tsv"
OUT = REPO / "build" / "phase6" / "candidates"

_ESCAPES = {"t": "\t", "n": "\n", "\\": "\\"}


def unesc(s: str) -> str:
    """Decode the TSV's \\t \\n \\\\ escapes (same encoding laptop_phase6_verify.py reads)."""
    out, i = [], 0
    while i < len(s):
        if s[i] == "\\" and i + 1 < len(s):
            if s[i + 1] not in _ESCAPES:
                raise ValueError(f"unknown escape \\{s[i + 1]} in {s!r}")
            out.append(_ESCAPES[s[i + 1]])
            i += 2
        else:
            out.append(s[i])
            i += 1
    return "".join(out)


def load_rows(tsv: Path, only: set[int] | None = None,
              rules: set[str] | None = None) -> dict[tuple[int, str], list[dict]]:
    """Group TSV rows by target file. The row's `addr` names the function the substitution
    is about; a rename's `impl` rows can also patch comments in callers' files, so the row
    addr is not always the file's stem. The candidate unit is the file: `only` filters on
    the file stem (the address of the function the file implements)."""
    grouped: dict[tuple[int, str], list[dict]] = {}
    with tsv.open(newline="", encoding="utf-8") as fh:
        for r in csv.DictReader(fh, delimiter="\t", quoting=csv.QUOTE_NONE):
            int(r["addr"], 16)                      # parse-check only; see docstring
            stem = int(Path(r["file"]).stem, 16)
            if only is not None and stem not in only:
                continue
            if rules is not None and r["rule"] not in rules:
                continue
            grouped.setdefault((stem, r["file"]), []).append(r)
    return grouped


def apply_rows(text: str, rows: list[dict], path_label: str = "") -> str:
    """Apply substitution rows to a source text; raises ValueError on any mismatch."""
    lines = text.replace("\r\n", "\n").split("\n")
    seen = set()
    for r in rows:
        line = int(r["line"])
        if line in seen:
            raise ValueError(f"{path_label}:{line}: duplicate substitution for one line")
        seen.add(line)
        if not 1 <= line <= len(lines):
            raise ValueError(f"{path_label}:{line}: line out of range (file has {len(lines)})")
        if lines[line - 1] != unesc(r["old"]):
            raise ValueError(f"{path_label}:{line}: old text does not match")
        lines[line - 1] = None if r["new"] == "" else unesc(r["new"])
    return "\n".join(x for x in lines if x is not None)


def already_applied(text: str, rows: list[dict]) -> bool:
    """Every row's new text is in the source and none of their old lines is left: the file was
    re-accepted with these substitutions after the TSV was written (p8's phase 6 batch did 11)."""
    import re
    word = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
    lines = text.replace("\r\n", "\n").split("\n")
    have = {x.strip() for x in lines}
    body = "\n".join(lines)
    news = [unesc(r["new"]) for r in rows if r["new"] != ""]
    impl = re.compile(r"GP4_IMPL\(\s*(0x[0-9a-fA-F]+)\s*,\s*(\w+)")
    now = impl.search(body)

    def present(n: str) -> bool:
        m = impl.search(n)
        if m and now:       # a GP4_IMPL row: the name is phase 6's; the spec string may have moved on since
            return (m.group(1).lower(), m.group(2)) == (now.group(1).lower(), now.group(2))
        return n in body
    if not news or not all(present(n) for n in news):
        return False
    kept = set(word.findall("\n".join(news)))
    # an old line that names something the new text does not (Unknown_<addr>, a raw field) must be gone;
    # lines like "};" or an #include the new text keeps say nothing either way
    return not any(unesc(r["old"]).strip() in have for r in rows
                   if set(word.findall(unesc(r["old"]))) - kept)


def generate(tsv: Path, root: Path, out_dir: Path, *, only: set[int] | None = None,
             rules: set[str] | None = None, dry_run: bool = False,
             check_lint: bool = True) -> dict:
    grouped = load_rows(tsv, only=only, rules=rules)
    entries, errors, applied = [], [], []
    files = rows = written = failed = 0
    tmp = tempfile.TemporaryDirectory() if dry_run and check_lint else None
    try:
        for (addr, rel) in sorted(grouped):       # addr = file stem: the function the file implements
            frows = grouped[(addr, rel)]
            files += 1
            rows += len(frows)
            try:
                src = (root / rel).read_text(encoding="utf-8")
                text = apply_rows(src, frows, path_label=rel)
            except (ValueError, OSError) as e:
                if isinstance(e, ValueError) and already_applied(src, frows):
                    applied.append(rel)          # re-accepted since the TSV was written: nothing to do
                    continue
                errors.append(f"{rel}: {e}")
                failed += 1
                continue
            cand_path = out_dir / f"{addr:08x}" / "cand.cpp"
            if dry_run:
                if check_lint:
                    cand_path = Path(tmp.name) / f"{addr:08x}" / "cand.cpp"
                    cand_path.parent.mkdir(parents=True, exist_ok=True)
                    cand_path.write_text(text, encoding="utf-8")
            else:
                cand_path.parent.mkdir(parents=True, exist_ok=True)
                cand_path.write_text(text, encoding="utf-8", newline="\n")
                written += 1
            if check_lint:
                probs = lint_candidate(addr, cand_path)
                if probs:
                    failed += 1
                    errors.append(f"{rel}: lint: {'; '.join(probs)}")
                    continue
            entries.append({"addr": f"0x{addr:08x}", "src": rel,
                            "candidate": str(cand_path), "rows": len(frows),
                            "rules": sorted({r["rule"] for r in frows})})
    finally:
        if tmp is not None:
            tmp.cleanup()
    if not dry_run:
        out_dir.mkdir(parents=True, exist_ok=True)
        (out_dir / "manifest.json").write_text(
            json.dumps({"tsv": str(tsv), "files": files, "rows": rows,
                        "entries": entries}, indent=2) + "\n", encoding="utf-8")
    return {"files": files, "rows": rows, "written": written, "failed": failed,
            "entries": entries, "errors": errors, "already_applied": applied}


def _addr_set(s: str) -> set[int]:
    return {int(x.strip(), 16) for x in s.split(",") if x.strip()}


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--tsv", type=Path, default=TSV)
    ap.add_argument("--root", type=Path, default=REPO)
    ap.add_argument("--out", type=Path, default=OUT)
    ap.add_argument("--only", type=_addr_set, default=None,
                    help="comma-separated hex addresses of candidate files, e.g. 0x00405e45,0x00409793")
    ap.add_argument("--rule", type=lambda s: {x.strip() for x in s.split(",") if x.strip()},
                    default=None, help="comma-separated rule filter, e.g. struct,callee")
    ap.add_argument("--dry-run", action="store_true",
                    help="validate rows against sources and lint without writing output files")
    ap.add_argument("--no-lint", action="store_true", help="skip the gp4re lint check")
    a = ap.parse_args(argv)
    res = generate(a.tsv, a.root, a.out, only=a.only, rules=a.rule,
                   dry_run=a.dry_run, check_lint=not a.no_lint)
    for e in res["errors"]:
        print(f"FAIL {e}", file=sys.stderr)
    mode = "dry-run" if a.dry_run else "wrote"
    print(f"{mode}: {res['files']} files, {res['rows']} rows, "
          f"{res['written']} candidates, {res['failed']} failed, {len(res['already_applied'])} already applied")
    return 0 if res["failed"] == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
