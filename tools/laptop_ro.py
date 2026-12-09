#!/usr/bin/env python3
"""Run a read-only gp4re query on the laptop without ever opening state/gp4re.sqlite.

Every gp4re command runs schema DDL when it opens the ledger (see SESSION-2026-12-09-3.md), so
the laptop never points gp4re at the live file. This wrapper:

1. copies the frozen backup state/backups/gp4re.20261208-laptop-frozen.sqlite to a throwaway
   ~/.cache/gp4re-ro/state/gp4re.sqlite, fresh on every run (the old copy and any -wal/-shm
   files are deleted first);
2. symlinks the repo's analysis/ into that home (never copied);
3. runs `python -m gp4re <args>` with GP4RE_HOME=~/.cache/gp4re-ro and GP4RE_EXE set to the
   GP4.exe that config/project.toml names (under Grand-Prix-4/).

Only the subcommands asm, xref, find and status are allowed.

    python tools/laptop_ro.py asm 0x00401d80
"""
from __future__ import annotations

import os
import shutil
import subprocess
import sys
import tomllib
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
FROZEN = REPO / "state" / "backups" / "gp4re.20261208-laptop-frozen.sqlite"
HOME = Path.home() / ".cache" / "gp4re-ro"
ALLOWED = {"asm", "xref", "find", "status"}


def exe_path() -> Path:
    """GP4.exe as config/project.toml names it (under Grand-Prix-4/)."""
    with open(REPO / "config" / "project.toml", "rb") as f:
        exe = REPO / tomllib.load(f)["game"]["exe"]
    if not exe.exists():
        raise SystemExit(f"GP4.exe not found at {exe}")
    return exe


def prepare() -> None:
    state = HOME / "state"
    state.mkdir(parents=True, exist_ok=True)
    db = state / "gp4re.sqlite"
    for suffix in ("", "-wal", "-shm", "-journal"):
        p = Path(str(db) + suffix)
        if p.exists() or p.is_symlink():
            p.unlink()
    shutil.copyfile(FROZEN, db)  # copyfile: contents only, so the copy is writable
    link = HOME / "analysis"
    target = REPO / "analysis"
    if link.is_symlink() and Path(os.readlink(link)) != target:
        link.unlink()
    if not link.exists() and not link.is_symlink():
        link.symlink_to(target, target_is_directory=True)
    elif not link.is_symlink():
        raise SystemExit(f"{link} exists and is not a symlink; remove it by hand")


def main(argv: list[str]) -> int:
    if not argv or argv[0] not in ALLOWED:
        print(f"laptop_ro: only {', '.join(sorted(ALLOWED))} are allowed", file=sys.stderr)
        return 2
    if not FROZEN.exists():
        raise SystemExit(f"frozen backup missing: {FROZEN}")
    prepare()
    env = dict(os.environ)
    env["GP4RE_HOME"] = str(HOME)
    env["GP4RE_EXE"] = str(exe_path())
    return subprocess.call([sys.executable, "-m", "gp4re", *argv], cwd=REPO, env=env)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
