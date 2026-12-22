#!/usr/bin/env python3
"""Merge reviewed rows of docs/types/phase6-judgement.tsv into phase6-substitutions.tsv.

The judgement TSV carries the phase-6 substitutions that were not mechanical enough for the
first pass, plus a risk column. Once the desktop has verified a set of files object-identical,
this tool promotes their source rows into the substitution TSV the lead's no-model batch reads:

- rows for include/ headers stay in the judgement TSV (phase6_apply patches candidates, not headers);
- a judgement row supersedes a substitution row for the same source file and line;
- the risk text is appended to evidence, so the merged TSV remains self-contained;
- merging is idempotent.

Default is a dry run. Use --write to update the substitutions TSV (or --out for another path).
"""
from __future__ import annotations

import argparse
import csv
import sys
from collections import defaultdict
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
SUBS = REPO / "docs" / "types" / "phase6-substitutions.tsv"
JUDGE = REPO / "docs" / "types" / "phase6-judgement.tsv"
FIELDS = ("addr", "file", "line", "old", "new", "rule", "evidence")


def read_tsv(path: Path) -> list[dict]:
    with path.open(newline="", encoding="utf-8") as fh:
        return list(csv.DictReader(fh, delimiter="\t", quoting=csv.QUOTE_NONE))


def write_tsv(path: Path, rows: list[dict]) -> None:
    with path.open("w", newline="", encoding="utf-8") as fh:
        fh.write("\t".join(FIELDS) + "\n")
        for r in rows:
            fh.write("\t".join(str(r[k]) for k in FIELDS) + "\n")


def key(row: dict) -> tuple[str, int]:
    return row["file"], int(row["line"])


def merged_row(row: dict) -> dict:
    out = {k: row[k] for k in FIELDS}
    risk = row.get("risk", "")
    if risk and risk not in out["evidence"]:
        out["evidence"] += f"; phase6-judgement risk: {risk}"
    return out


def merge_rows(base: list[dict], judgement: list[dict], only: set[int] | None = None) -> tuple[list[dict], dict]:
    """Merge selected judgement source rows into substitution rows.

    Rows are grouped by address so every output group stays contiguous and sorted by line. A
    judgement row replaces a different substitution row at the same file/line; an identical row
    is counted as already merged and kept once.
    """
    selected = []
    header_rows = 0
    seen = set()
    for r in judgement:
        if only is not None and int(r["addr"], 16) not in only:
            continue
        if not r["file"].startswith("src/"):
            header_rows += 1
            continue
        k = key(r)
        if k in seen:
            raise ValueError(f"duplicate judgement row for {r['file']}:{r['line']}")
        seen.add(k)
        selected.append(r)

    base_groups: dict[int, list[dict]] = defaultdict(list)
    addr_order = []
    for r in base:
        a = int(r["addr"], 16)
        if a not in base_groups:
            addr_order.append(a)
        base_groups[a].append(r)
    judge_groups: dict[int, list[dict]] = defaultdict(list)
    judge_order = []
    for r in selected:
        a = int(r["addr"], 16)
        if a not in judge_groups:
            judge_order.append(a)
        judge_groups[a].append(r)

    superseded = already = added = 0
    out = []
    for addr in addr_order + [a for a in judge_order if a not in base_groups]:
        base_rows = base_groups.get(addr, [])
        judge_rows = judge_groups.get(addr, [])
        by_key = defaultdict(list)
        for r in base_rows:
            by_key[key(r)].append(r)
        group = []
        judged = set()
        for jr in judge_rows:
            mr = merged_row(jr)
            k = key(mr)
            matches = by_key.get(k, [])
            exact = [r for r in matches if (r["old"], r["new"], r["rule"], r["evidence"]) ==
                     (mr["old"], mr["new"], mr["rule"], mr["evidence"])]
            if exact:
                already += 1
                group.append(exact[0])
            else:
                if matches:
                    superseded += 1
                else:
                    added += 1
                group.append(mr)
            judged.add(k)
        for br in base_rows:
            if key(br) not in judged:
                group.append(br)
        group.sort(key=lambda r: (r["file"], int(r["line"])))
        out.extend(group)

    stats = {"judgement_rows": len(selected), "header_rows_skipped": header_rows,
             "superseded": superseded, "already_merged": already, "added": added, "rows": len(out)}
    return out, stats


def addr_set(text: str) -> set[int]:
    return {int(x.strip(), 16) for x in text.split(",") if x.strip()}


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--substitutions", type=Path, default=SUBS)
    ap.add_argument("--judgement", type=Path, default=JUDGE)
    ap.add_argument("--only", type=addr_set, default=None,
                    help="comma-separated hex addresses whose judgement rows are merged (default: all)")
    ap.add_argument("--out", type=Path, default=None,
                    help="output TSV (default: the substitutions path when --write is used)")
    ap.add_argument("--write", action="store_true", help="write the merged TSV; without this flag only report")
    args = ap.parse_args(argv)
    rows, stats = merge_rows(read_tsv(args.substitutions), read_tsv(args.judgement), args.only)
    print(f"judgement rows {stats['judgement_rows']}, superseded {stats['superseded']}, "
          f"already merged {stats['already_merged']}, header rows skipped {stats['header_rows_skipped']}, "
          f"output rows {stats['rows']}")
    if args.write:
        out = args.out or args.substitutions
        write_tsv(out, rows)
        print(f"wrote {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
