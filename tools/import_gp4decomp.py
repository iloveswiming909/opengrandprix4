"""Import names and behaviour notes from deoka31/gp4-decomp (MIT) as provisional names.

    git clone https://github.com/deoka31/gp4-decomp ../gp4-decomp-ext      # outside this repo, never committed
    python tools/import_gp4decomp.py --src ../gp4-decomp-ext               # writes the files below
    python tools/name_batch.py apply docs/naming/gp4decomp-functions.tsv   # desktop, with the ledger
    python tools/name_batch.py apply docs/naming/gp4decomp-globals.tsv

gp4-decomp is an annotated, byte-identical disassembly of the same GP4.exe (sha256 2046f390...4a926b12) with
a Ghidra name export. Its NOTICE puts its names, notes and headers under the MIT License (copyright the
GP4-decomp contributors) and leaves the game's code to its owners. We take only names, types and comments,
never its assembly. Task and rules: docs/tasks/GP4DECOMP-IMPORT.md.

Writes (stdlib only, runs anywhere; reads our committed progress/ export, not the ledger):
- docs/naming/gp4decomp-functions.tsv, docs/naming/gp4decomp-globals.tsv: name_batch rows with a `kind`
  column. approve=y where we have no real name, the name passes our style check and the address is one of
  our game functions (or a global); approve=n with a note otherwise (clash, style, library, not a start,
  confidence under 60 %). Step 2's rule for a clash: a confirmed name of ours stays; a provisional one is
  replaced (approve=y, note "replaces our provisional ...") when ours is a placeholder or their note has 70 %
  or more, else ours stays. `name_batch apply --replace-provisional` writes approved rows as provisional names; a clash with a
  newer ledger name becomes a names_proposed row for the lead, as for any worker name.
- analysis/gp4decomp/notes.jsonl (ignored by git, like all of analysis/): one line per annotated function,
  {addr, name, conf, file, text}, for the work packets (task step 4).
- a JSON summary on stdout.
"""
from __future__ import annotations

import argparse
import csv
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FUNC_RE = re.compile(r"^[A-Z][A-Za-z0-9]*(_[A-Za-z0-9]+)*$")      # tools/name_batch.py NAME_RE
GLOBAL_RE = re.compile(r"^[A-Za-z][A-Za-z0-9_]*$")
GENERIC_RE = re.compile(r"^(FUN|DAT|LAB|sub|SUB|thunk_FUN|PTR|Unknown)_?[0-9A-Fa-f]*$")
COLS = ["addr", "name", "kind", "evidence", "agent", "state", "current", "approve", "note"]
HEAD_RE = re.compile(r"^; FUNCTION: GP4 (0x[0-9a-fA-F]{8})\s*$")
TITLE_RE = re.compile(r"^;\s+([A-Za-z_][A-Za-z0-9_@]*)\s*(?:\[(\d+)\s*%\])?\s*$")
SOURCE = "gp4-decomp by deoka31 and the GP4-decomp contributors (MIT, github.com/deoka31/gp4-decomp)"
MIN_CONF = 60
TAKE_CONF = 70      # step 2 rule: their note at 70 % or more replaces our provisional name
PLACEHOLDER_RE = re.compile(r"^(Class_[0-9a-fA-F]+_|Unk|Record[0-9a-fA-F]{6}|asm_)")
REPLACE = "replaces our provisional "   # note prefix that name_batch apply --replace-provisional acts on


def clash_rule(nm, cur, conf):
    """(approve, note) for a name we already have that is not generic (task step 2)."""
    if cur[0] == nm:
        return "n", "same name already"
    if cur[2] == "confirmed":
        return "n", "clash: we already name it (confirmed: keep ours; theirs only by the lead's --force)"
    if PLACEHOLDER_RE.match(cur[0]):
        return "y", f"{REPLACE}{cur[0]}: ours is a placeholder"
    if conf is not None and conf >= TAKE_CONF:
        return "y", f"{REPLACE}{cur[0]}: their note [{conf} %] names the purpose"
    return "n", f"clash: we already name it (provisional; their name has no note of {TAKE_CONF} % or more: keep ours)"


def load_ours(root: Path):
    funcs, names, state = {}, {}, {}
    for line in (root / "progress" / "functions.tsv").read_text(encoding="utf-8").splitlines()[1:]:
        p = line.split("\t")
        if len(p) >= 5:
            funcs[int(p[0], 16)] = {"size": int(p[2]), "kind": p[3], "region": p[4]}
    for line in (root / "progress" / "symbols.txt").read_text(encoding="utf-8").splitlines():
        p = line.split()
        if len(p) >= 4 and p[0].startswith("0x"):
            names[int(p[0], 16)] = (p[1], p[2], p[3])
    for line in (root / "progress" / "ledger.txt").read_text(encoding="utf-8").splitlines():
        p = line.split()
        if len(p) >= 2 and p[0].startswith("0x"):
            state[int(p[0], 16)] = p[1]
    return funcs, names, state


def parse_notes(asm_dir: Path) -> dict[int, dict]:
    """Header blocks: '; FUNCTION: GP4 0x...', a title line 'Name [nn %]', text up to the next '; ----'."""
    notes = {}
    for f in sorted(asm_dir.glob("*.asm")):
        lines = f.read_text(encoding="utf-8", errors="replace").splitlines()
        i = 0
        while i < len(lines):
            m = HEAD_RE.match(lines[i])
            if not m:
                i += 1
                continue
            addr = int(m.group(1), 16)
            j = i + 1
            name, conf, text = None, None, []
            while j < len(lines) and not lines[j].startswith("; ----"):
                body = lines[j][1:].rstrip() if lines[j].startswith(";") else lines[j].rstrip()
                t = TITLE_RE.match(lines[j]) if name is None else None
                if t and body.strip():
                    name, conf = t.group(1), int(t.group(2)) if t.group(2) else None
                elif name is not None:
                    text.append(body.strip())
                j += 1
            notes[addr] = {"addr": f"0x{addr:08x}", "name": name, "conf": conf, "file": f"src/asm/{f.name}",
                           "text": "\n".join(text).strip()}
            i = j
    return notes


def func_rows(src: Path, funcs, names, state, notes):
    rows = []
    for r in csv.DictReader(open(src / "symbols" / "functions.csv", encoding="utf-8")):
        addr = int(r["address"], 16)
        nm = r["name"].strip()
        note = notes.get(addr) or {}
        conf = note.get("conf")
        cur = names.get(addr)
        ours = funcs.get(addr)
        ev = f"{SOURCE} symbols/functions.csv"
        if note:
            ev += f"; note{f' [{conf} %]' if conf is not None else ''} in {note['file']}"
        why, approve = "", None
        game_region = ours is not None and ours["region"].split("-")[0] in ("R1", "R2", "R3", "R5")
        if ours is None:
            why = "not a function start here"
        elif (ours["kind"] != "game" or state.get(addr) == "excluded") and game_region and not nm.startswith("_"):
            why = "excluded here: lead to recheck the exclusion (game region, game-style name there)"
        elif ours["kind"] != "game" or state.get(addr) == "excluded":
            why = f"library or excluded here ({ours['kind']}, {ours['region']})"
        elif not FUNC_RE.match(nm) or GENERIC_RE.match(nm):
            why = "name style"
        elif cur and not GENERIC_RE.match(cur[0]):
            approve, why = clash_rule(nm, cur, conf)
        elif conf is not None and conf < MIN_CONF:
            why = f"confidence {conf} % under {MIN_CONF} %"
        rows.append({"addr": f"0x{addr:08x}", "name": nm, "kind": "func", "evidence": ev, "agent": "gp4-decomp",
                     "state": state.get(addr, "todo" if ours else "?"),
                     "current": f"{cur[0]} ({cur[2]})" if cur else "",
                     "approve": approve or ("n" if why else "y"), "note": why})
    return rows


def global_rows(src: Path, names):
    rows = []
    for r in csv.DictReader(open(src / "symbols" / "globals.csv", encoding="utf-8")):
        addr = int(r["address"], 16)
        nm = r["name"].strip()
        cur = names.get(addr)
        why, approve = "", None
        if not GLOBAL_RE.match(nm) or GENERIC_RE.match(nm):
            why = "name style"
        elif cur and not GENERIC_RE.match(cur[0]):
            approve, why = clash_rule(nm, cur, None)
        rows.append({"addr": f"0x{addr:08x}", "name": nm, "kind": "global",
                     "evidence": f"{SOURCE} symbols/globals.csv, Ghidra type {r.get('ghidra_type', '')}",
                     "agent": "gp4-decomp", "state": "", "current": f"{cur[0]} ({cur[2]})" if cur else "",
                     "approve": approve or ("n" if why else "y"), "note": why})
    return rows


def write_tsv(path: Path, rows):
    path.parent.mkdir(parents=True, exist_ok=True)
    with open(path, "w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, COLS, delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(sorted(rows, key=lambda r: r["addr"]))


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--src", required=True, help="a local clone of deoka31/gp4-decomp")
    ap.add_argument("--root", default=str(ROOT))
    ap.add_argument("--no-notes", action="store_true")
    a = ap.parse_args(argv)
    src, root = Path(a.src), Path(a.root)
    if not (src / "symbols" / "functions.csv").exists():
        print(f"{src}: no symbols/functions.csv (clone deoka31/gp4-decomp there)", file=sys.stderr)
        return 2
    funcs, names, state = load_ours(root)
    notes = parse_notes(src / "src" / "asm")
    fr, gr = func_rows(src, funcs, names, state, notes), global_rows(src, names)
    write_tsv(root / "docs" / "naming" / "gp4decomp-functions.tsv", fr)
    write_tsv(root / "docs" / "naming" / "gp4decomp-globals.tsv", gr)
    if not a.no_notes:
        out = root / "analysis" / "gp4decomp" / "notes.jsonl"
        out.parent.mkdir(parents=True, exist_ok=True)
        with open(out, "w", encoding="utf-8", newline="\n") as fh:
            for k in sorted(notes):
                fh.write(json.dumps(notes[k]) + "\n")
    count = lambda rows, pred: sum(1 for r in rows if pred(r))  # noqa: E731
    notes_by_reason = {}
    for r in fr + gr:
        if r["note"]:
            key = r["note"].split(":")[0] if not r["note"].startswith(REPLACE) else "replace provisional"
            notes_by_reason[key] = notes_by_reason.get(key, 0) + 1
    print(json.dumps({
        "functions": len(fr), "functions_approved": count(fr, lambda r: r["approve"] == "y"),
        "globals": len(gr), "globals_approved": count(gr, lambda r: r["approve"] == "y"),
        "notes": len(notes), "not_approved_by_reason": notes_by_reason,
        "recheck_exclusions": [r["addr"] for r in fr if r["note"].startswith("excluded here")],
    }, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
