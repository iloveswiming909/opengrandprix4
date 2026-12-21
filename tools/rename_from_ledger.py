#!/usr/bin/env python3
"""gp4decomp-import step 3: substitution rows that give the accepted sources the ledger's names.

`name_batch apply` changes the ledger, not src/. This writes rows in the phase 6 format
(docs/types/phase6-substitutions.tsv: addr, file, line, old, new, rule, evidence; `\\t`, `\\n`, `\\\\`
escapes) for tools/phase6_apply.py, which turns them into candidates for the lead's re-accept batch:

- rule `impl`  : the file's own GP4_IMPL name (and every other use of it in the file) becomes the
                 ledger's name, when the ledger has a real name that differs;
- rule `callee`: each `FUN_<addr>` token (comments, #defines) becomes that function's ledger name;
- rule `global`: each `DAT_<addr>` token becomes that global's ledger name;
- rule `credit`: a function whose name came from gp4-decomp gets, once, directly above its
                 `// FUNCTION:` line,
                     // Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
                 and a file that takes gp4-decomp global names gets one line listing them
                 (docs/tasks/GP4DECOMP-IMPORT.md, "Credit to the author").

A rename is skipped (and reported) when the new name is not an identifier, already appears as a token
in the file, is a name the gp4 headers declare, or two tokens of one file would get the same name.
Names never change behaviour, but each candidate still goes through `work try --accept`.

    python tools/rename_from_ledger.py [--out docs/types/rename-substitutions.tsv] [--only 0x...,...]
    python tools/phase6_apply.py --tsv docs/types/rename-substitutions.tsv --dry-run
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
OUT = REPO / "docs" / "types" / "rename-substitutions.tsv"
CREDIT = "// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp)."
GCREDIT = "// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): "
SOURCE_MARK = "gp4-decomp"
IDENT = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
GENERIC = re.compile(r"^(FUN|DAT|LAB|sub|thunk_FUN|PTR|Unknown)_?[0-9A-Fa-f]*$")
IMPL_RE = re.compile(r"GP4_IMPL\(\s*(0x[0-9a-fA-F]+)\s*,\s*([A-Za-z_][A-Za-z0-9_]*)")
ANNOT_RE = re.compile(r"^\s*//\s*FUNCTION:\s*GP4\s+0x[0-9a-fA-F]+", re.I)
TOKEN_RE = re.compile(r"\b(FUN|DAT)_([0-9a-fA-F]{8})\b")
WORD_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")


def esc(s: str) -> str:
    return s.replace("\\", "\\\\").replace("\t", "\\t").replace("\n", "\\n")


def load_names(db_path: Path | None = None) -> dict[int, dict]:
    import sqlite3
    if db_path is None:
        sys.path.insert(0, str(REPO))
        from gp4re import db as dbm
        con = dbm.connect(readonly=True)
    else:
        con = sqlite3.connect(db_path)
    out = {}
    for addr, name, kind, conf, ev in con.execute("SELECT addr, name, kind, conf, evidence FROM names"):
        if name and not GENERIC.match(name):
            out[int(addr)] = {"name": name, "kind": kind, "conf": conf, "imported": SOURCE_MARK in (ev or "")}
    return out


def header_words(root: Path) -> set[str]:
    words: set[str] = set()
    for h in (root / "include").rglob("*.h"):
        words.update(WORD_RE.findall(h.read_text(encoding="utf-8", errors="replace")))
    return words


def plan_file(rel: str, text: str, names: dict[int, dict], reserved: set[str]) -> tuple[list[dict], list[str]]:
    """Rows for one source, and the reasons for skipped renames."""
    lines = text.replace("\r\n", "\n").split("\n")
    m = IMPL_RE.search(text)
    if not m:
        return [], [f"{rel}: no GP4_IMPL"]
    addr, own_old = int(m.group(1), 16), m.group(2)
    words = set(WORD_RE.findall(text))
    subst: dict[str, tuple[str, str, str]] = {}      # old token -> (new, rule, evidence)
    skipped = []
    own = names.get(addr)
    if own and own["name"] != own_old:
        subst[own_old] = (own["name"], "impl", f"ledger: {own['name']} ({own['conf']})")
    for kind, hexa in sorted(set(TOKEN_RE.findall(text))):
        tok, a = f"{kind}_{hexa}", int(hexa, 16)
        n = names.get(a)
        if tok in subst or not n:
            continue
        subst[tok] = (n["name"], "callee" if kind == "FUN" else "global", f"ledger: {n['name']} ({n['conf']})")
    targets: dict[str, list[str]] = {}
    for old, (new, _, _) in subst.items():
        targets.setdefault(new, []).append(old)
    for old, (new, rule, _) in list(subst.items()):
        why = None
        if not IDENT.match(new):
            why = "not an identifier"
        elif new in words:
            why = "already a token in the file"
        elif new in reserved:
            why = "declared in include/"
        elif len(targets[new]) > 1:
            why = f"two tokens would share it ({', '.join(sorted(targets[new]))})"
        if why:
            skipped.append(f"{rel}: {old} -> {new}: {why}")
            del subst[old]
    if not subst and not (own and own["imported"]):
        return [], skipped
    pat = re.compile(r"\b(" + "|".join(map(re.escape, sorted(subst, key=len, reverse=True))) + r")\b") \
        if subst else None
    new_lines = [pat.sub(lambda x: subst[x.group(1)][0], s) if pat else s for s in lines]
    rules = {i: set() for i in range(len(lines))}
    for i, (a_, b_) in enumerate(zip(lines, new_lines)):
        if a_ != b_:
            rules[i].update(subst[t][1] for t in pat.findall(a_))
    # credit lines, once, directly above the // FUNCTION: line
    ann = next((i for i, s in enumerate(lines) if ANNOT_RE.match(s)), None)
    credit = []
    if own and own["imported"] and own["name"] == subst.get(own_old, (own_old,))[0] and CREDIT not in text:
        credit.append(CREDIT)
    gnames = sorted({subst[t][0] for t in subst if subst[t][1] == "global"
                     and names.get(int(t[4:], 16), {}).get("imported")})
    if gnames and GCREDIT not in text:
        credit.append(GCREDIT + ", ".join(gnames) + ".")
    if credit and ann is not None:
        new_lines[ann] = "\n".join(credit + [new_lines[ann]])
        rules[ann].add("credit")
    rows = []
    for i, (a_, b_) in enumerate(zip(lines, new_lines)):
        if a_ != b_:
            ev = "; ".join(sorted({subst[t][2] for t in (pat.findall(a_) if pat else [])})) or \
                "gp4-decomp by deoka31 (MIT): credit for imported names"
            rows.append({"addr": f"0x{addr:08x}", "file": rel, "line": i + 1, "old": esc(a_), "new": esc(b_),
                         "rule": "+".join(sorted(rules[i])), "evidence": ev})
    return rows, skipped


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--root", type=Path, default=REPO)
    ap.add_argument("--db", type=Path, default=None, help="a ledger copy (default: the shared ledger, read-only)")
    ap.add_argument("--out", type=Path, default=OUT)
    ap.add_argument("--only", default=None, help="comma-separated hex addresses")
    a = ap.parse_args(argv)
    only = {int(x, 16) for x in a.only.split(",")} if a.only else None
    names, reserved = load_names(a.db), header_words(a.root)
    rows, skipped, files = [], [], 0
    for f in sorted((a.root / "src" / "gp4").glob("*/*/*.cpp")):
        if f.parent.parent.name not in ("asm", "c"):
            continue
        try:
            stem = int(f.stem, 16)
        except ValueError:
            continue
        if only is not None and stem not in only:
            continue
        r, s = plan_file(f.relative_to(a.root).as_posix(), f.read_text(encoding="utf-8"), names, reserved)
        files += bool(r)
        rows += r
        skipped += s
    a.out.parent.mkdir(parents=True, exist_ok=True)
    cols = ["addr", "file", "line", "old", "new", "rule", "evidence"]
    with open(a.out, "w", newline="", encoding="utf-8") as fh:      # read back with csv QUOTE_NONE
        fh.write("\t".join(cols) + "\n")
        for r in rows:
            fh.write("\t".join(str(r[c]).replace("\t", " ") if c == "evidence" else str(r[c]) for c in cols) + "\n")
    by_rule: dict[str, int] = {}
    for r in rows:
        for x in r["rule"].split("+"):
            by_rule[x] = by_rule.get(x, 0) + 1
    print(json.dumps({"files": files, "rows": len(rows), "by_rule": by_rule, "skipped": len(skipped),
                      "skipped_sample": skipped[:15], "out": str(a.out)}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
