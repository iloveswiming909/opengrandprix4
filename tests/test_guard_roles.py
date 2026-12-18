"""tools/hooks/guard.py roles: the worker writes build/scratch/ only; the layout author also
specs/layouts/, include/gp4/types/*.h and build/, never the laptop's proposals."""
import json
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
GUARD = REPO / "tools" / "hooks" / "guard.py"


def run(role, tool, **inp):
    args = [sys.executable, str(GUARD)] + (["--role", role] if role else [])
    ev = {"tool_name": tool, "tool_input": inp, "cwd": str(REPO)}
    env = dict(os.environ, CLAUDE_PROJECT_DIR=str(REPO))
    p = subprocess.run(args, input=json.dumps(ev), capture_output=True, text=True, env=env)
    return p.returncode


def run_devin(tool, project, **inp):
    args = [sys.executable, str(GUARD), "--devin"]
    ev = {"tool_name": tool, "tool_input": inp, "cwd": str(project)}
    env = dict(os.environ)
    env.pop("CLAUDE_PROJECT_DIR", None)
    env["DEVIN_PROJECT_DIR"] = str(project)
    p = subprocess.run(args, input=json.dumps(ev), capture_output=True, text=True, env=env)
    return p.returncode


class GuardRoles(unittest.TestCase):
    def test_worker(self):
        self.assertEqual(run(None, "Write", file_path="build/scratch/00401000/cand.cpp"), 0)
        self.assertEqual(run(None, "Write", file_path="specs/layouts/x.json"), 2)
        self.assertEqual(run(None, "Write", file_path="include/gp4/types/X.h"), 2)

    def test_layout(self):
        self.assertEqual(run("layout", "Write", file_path="specs/layouts/x.json"), 0)
        self.assertEqual(run("layout", "Edit", file_path="include/gp4/types/SlotTable.h"), 0)
        self.assertEqual(run("layout", "Write", file_path="build/layouts/retry.json"), 0)
        self.assertEqual(run("layout", "Write", file_path="include/gp4/types/proposed/SlotTable.h"), 2)
        self.assertEqual(run("layout", "Write", file_path="include/gp4/gp4.h"), 2)
        self.assertEqual(run("layout", "Write", file_path="src/gp4/c/0040/00401000.cpp"), 2)
        self.assertEqual(run("layout", "Bash", command="cp a.json specs/layouts/a.json"), 0)
        self.assertEqual(run("layout", "Bash", command="cp a.cpp src/gp4/c/x.cpp"), 2)
        self.assertEqual(run("layout", "Bash", command="git commit -m x"), 2)

    def test_unknown_role_fails_closed(self):
        self.assertEqual(run("lead", "Write", file_path="build/scratch/x/cand.cpp"), 2)


class GuardDevin(unittest.TestCase):
    """--devin mode (.devin/hooks.v1.json): enforced in the main checkout (a .git directory),
    bypassed in linked worktrees (a .git file) where Lane A edits tracked files."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.main = Path(self.tmp.name) / "main"
        (self.main / ".git").mkdir(parents=True)
        self.wt = Path(self.tmp.name) / "wt"
        self.wt.mkdir()
        (self.wt / ".git").write_text("gitdir: /path/to/main/.git/worktrees/ogp4-devin")

    def test_main_writes(self):
        def r(tool, **kw):
            return run_devin(tool, self.main, **kw)
        self.assertEqual(r("write", file_path="build/scratch/00401000/cand.cpp"), 0)
        self.assertEqual(r("edit", file_path="build/scratch/00401000/cand.cpp"), 0)
        self.assertEqual(r("write", file_path="build/scratch/00401000/v1.cpp"), 2)
        self.assertEqual(r("write", file_path="src/gp4/c/0040/00401000.cpp"), 2)
        self.assertEqual(r("write", file_path="specs/layouts/x.json"), 2)
        self.assertEqual(r("write", file_path="include/gp4/gp4.h"), 2)
        self.assertEqual(r("write", file_path="../ogp4-devin/foo.py"), 2)
        self.assertEqual(r("edit", file_path="gp4re/work.py"), 2)
        self.assertEqual(r("notebook_edit", notebook_path="foo.ipynb"), 2)
        self.assertEqual(r("apply_patch"), 2)

    def test_main_exec(self):
        def r(**kw):
            return run_devin("exec", self.main, **kw)
        self.assertEqual(r(command="GP4RE_AGENT=dv001 .venv/Scripts/python.exe -m gp4re work claim"
                                  " --count 1 --min-size 513"), 0)
        self.assertEqual(r(command="GP4RE_AGENT=dv001 .venv/Scripts/python.exe -m gp4re work try"
                                  " 0x00401000 build/scratch/00401000/cand.cpp --accept"), 0)
        self.assertEqual(r(command="git status"), 0)
        self.assertEqual(r(command="git commit -m x"), 2)
        self.assertEqual(r(command=".venv/Scripts/python.exe -m gp4re work requeue 0x00401000"), 2)
        self.assertEqual(r(command=".venv/Scripts/python.exe -m gp4re regress"), 2)
        self.assertEqual(r(command=".venv/Scripts/python.exe -m gp4re capture derive c1e"), 2)
        self.assertEqual(r(command="python tools/state.py"), 2)
        self.assertEqual(r(command="echo x > src/foo.cpp"), 2)
        self.assertEqual(r(command="echo x > build/scratch/dv001-claim.txt"), 0)
        self.assertEqual(r(command="echo x", workdir=str(self.main.parent)), 2)
        self.assertEqual(r(command="echo x > a.cpp", workdir="src"), 2)

    def test_worktree_bypass(self):
        def r(tool, **kw):
            return run_devin(tool, self.wt, **kw)
        self.assertEqual(r("write", file_path="gp4re/emu.py"), 0)
        self.assertEqual(r("exec", command="git commit -m x"), 0)
        self.assertEqual(r("exec", command="GP4RE_EXE=C:/Users/x/Grand-Prix-4/GP4.exe python -m unittest"), 0)

    def test_hooks_file(self):
        cfg = json.loads((REPO / ".devin" / "hooks.v1.json").read_text())
        self.assertIn("PreToolUse", cfg)
        matcher = cfg["PreToolUse"][0]["matcher"]
        for t in ("exec", "write", "edit", "notebook_edit", "apply_patch"):
            self.assertRegex(t, matcher)
        for t in ("read", "grep"):
            self.assertNotRegex(t, matcher)


if __name__ == "__main__":
    unittest.main()
