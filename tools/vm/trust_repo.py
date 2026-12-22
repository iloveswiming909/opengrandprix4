"""Mark this repository as trusted for Claude Code on the rented machine (docs/VM.md).

Claude Code loads a project's hooks only from a trusted folder; without this the workers' fence (tools/hooks/guard.py)
does not run and the driver's fence check refuses to launch them. The owner trusts this repository on the PC already.
"""
import json
from pathlib import Path

f = Path.home() / ".claude.json"
d = json.loads(f.read_text(encoding="utf-8")) if f.exists() else {}
root = Path(__file__).resolve().parents[2].as_posix()
d.setdefault("projects", {}).setdefault(root, {})["hasTrustDialogAccepted"] = True
f.write_text(json.dumps(d, indent=2), encoding="utf-8")
print("trusted:", root)
