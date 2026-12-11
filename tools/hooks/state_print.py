#!/usr/bin/env python3
"""SessionStart(startup) hook: print docs/STATE.md (N6) so a session starts from the current
state, not from long history documents. Regenerate it with `python tools/state.py`."""
from pathlib import Path

p = Path(__file__).resolve().parents[2] / "docs" / "STATE.md"
if p.exists():
    print(p.read_text(encoding="utf-8").strip())
    print("\nHistory is in docs/archive/; read session notes one section at a time, only when a step needs one.")
