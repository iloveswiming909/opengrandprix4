#!/usr/bin/env python3
"""docs/names/proposed-wave.tsv from docs/names/wave.in.tsv (L12, owner rule 2026-12-09 (4) A3).

wave.in.tsv is the laptop's hand-kept record of the names it proposes for the accepted functions
that are still FUN_-named after an export (address, ledger-form name, kind, evidence,
confidence). The ident column is written by tools/laptop_names_common.py; the file itself is
only ever generated, never edited by hand.

    python tools/laptop_names_wave.py
"""
from __future__ import annotations

import sys

from laptop_names_common import NAMES, read_input, write_names  # noqa: E402  (tools/ is sys.path[0])

SRC = NAMES / "wave.in.tsv"
OUT = NAMES / "proposed-wave.tsv"


def main() -> int:
    n = write_names(OUT, read_input(SRC))
    print(f"docs/names/proposed-wave.tsv: {n} rows from {SRC.relative_to(NAMES.parent)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
