"""Token-free nightly jobs (plan C7/C8), run by the Windows scheduled task "GP4RE nightly" at 03:00
(owner approval 2026-12-10; tools/nightly.cmd is the task's command).

    .venv\\Scripts\\python.exe tools/nightly.py [--skip regress,ghidra,probe] [--full]

While it runs, build/nightly/RUNNING exists (removed at the end, also on failure); the Devin pool
launches no workers while it does (docs/DEVIN-TASKS.md, machine budget).

In order, each logging to build/nightly/<YYYYMMDD>/:
1. regress: on Sundays, or with --full, of every accepted function (tools/regress_batch.py --all,
   6 h or more); on other nights of what changed (--all --changed: the functions whose inputs changed
   since their last pass), longest unchecked first and for at most WEEKNIGHT_HOURS, so lane B gets the
   PC back; what is left comes first the next night. --jobs 4 (the safe setting on this PC) -> regress.jsonl,
   regress.log. Regress never changes ledger states.
2. Ghidra re-export of the pseudocode for the functions still to do (`gp4re ghidra export`), so
   the next packets start from the current names -> ghidra.log.
3. tools/nightly_probe.py on the next wave's functions -> probe.log (rows in build/probe/).
Then summary.json: exit code and minutes per step. A step that fails does not stop the next one.
It stops early, without starting the regress, when C: has under 5 GB free.
"""
from __future__ import annotations

import argparse
import json
import os
import shutil
import subprocess
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
PY = REPO / ".venv" / "Scripts" / "python.exe"
MIN_FREE = 5 << 30
WEEKNIGHT_HOURS = 4        # owner, 2026-12-22
RUNNING = REPO / "build" / "nightly" / "RUNNING"


def run(cmd: list[str], log: Path) -> dict:
    t = time.time()
    with log.open("w", encoding="utf-8") as fh:
        fh.write(f"$ {' '.join(cmd)}\n")
        fh.flush()
        rc = subprocess.run(cmd, cwd=REPO, stdout=fh, stderr=subprocess.STDOUT).returncode
    return {"cmd": " ".join(cmd[1:]), "rc": rc, "minutes": round((time.time() - t) / 60, 1), "log": log.name}


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--skip", default="")
    ap.add_argument("--full", action="store_true", help="regress every accepted function (default on Sundays)")
    a = ap.parse_args()
    skip = set(filter(None, a.skip.split(",")))
    out = REPO / "build" / "nightly" / time.strftime("%Y%m%d")
    out.mkdir(parents=True, exist_ok=True)
    py = str(PY if PY.exists() else Path(sys.executable))
    full = a.full or time.localtime().tm_wday == 6  # Sunday
    summary = {"started": time.strftime("%Y-%m-%d %H:%M:%S"), "steps": {},
               "regress_scope": "all" if full else "changed"}
    RUNNING.write_text(f"{os.getpid()} {summary['started']}\n")
    try:
        free = shutil.disk_usage(REPO).free
        summary["free_gb"] = round(free / 2**30, 1)
        if free < MIN_FREE:
            summary["stopped"] = "under 5 GB free on the repository's drive"
        else:
            if "regress" not in skip:
                cmd = [py, "tools/regress_batch.py", "--all", "--jobs", "4", "--maxtasks", "50",
                       "--out", str(out / "regress.jsonl")]
                if not full:
                    cmd[3:3] = ["--changed", "--oldest-first", "--max-hours", str(WEEKNIGHT_HOURS)]
                summary["steps"]["regress"] = run(cmd, out / "regress.log")
            if "ghidra" not in skip:
                summary["steps"]["ghidra"] = run([py, "-m", "gp4re", "ghidra", "export"], out / "ghidra.log")
            if "probe" not in skip:
                summary["steps"]["probe"] = run([py, "tools/nightly_probe.py", "--count", "40"], out / "probe.log")
        summary["finished"] = time.strftime("%Y-%m-%d %H:%M:%S")
        (out / "summary.json").write_text(json.dumps(summary, indent=1) + "\n")
    finally:
        RUNNING.unlink(missing_ok=True)


if __name__ == "__main__":
    main()
