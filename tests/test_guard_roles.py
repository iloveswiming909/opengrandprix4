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


def run_devin(tool, project, role=None, **inp):
    args = [sys.executable, str(GUARD), "--devin"]
    ev = {"tool_name": tool, "tool_input": inp, "cwd": str(project)}
    env = dict(os.environ)
    env.pop("CLAUDE_PROJECT_DIR", None)
    env.pop("GP4_ROLE", None)
    if role:
        env["GP4_ROLE"] = role
    env["DEVIN_PROJECT_DIR"] = str(project)
    # the hook runs in the session's folder: the guard also reads its process cwd
    p = subprocess.run(args, input=json.dumps(ev), capture_output=True, text=True, env=env, cwd=str(project))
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

    def test_lane_a_from_main_checkout(self):
        """A Lane A session opened on the main checkout (DEVIN_PROJECT_DIR = main) works in
        ../wt by path: let those calls through, keep the fence on everything else."""
        def r(tool, **kw):
            return run_devin(tool, self.main, **kw)
        wt = str(self.wt)
        self.assertEqual(r("write", file_path="../wt/gp4re/emu.py"), 0)
        self.assertEqual(r("edit", file_path=wt + "/tools/hooks/guard.py"), 0)
        self.assertEqual(r("write", file_path=wt.replace("/", "\\") + "\\docs\\devin\\SESSION-x.md"), 0)
        self.assertEqual(r("exec", command="git commit -m x", workdir=wt), 0)
        self.assertEqual(r("exec", command="python -m unittest tests.test_guard_roles", workdir="../wt"), 0)
        self.assertEqual(r("exec", command=f"cd {wt} && git switch -c devin/x-01"), 0)
        self.assertEqual(r("exec", command=f'cd "{wt}"; git status'), 0)
        self.assertEqual(r("exec", command=f"git -C {wt} commit -m x"), 0)
        self.assertEqual(r("apply_patch", input=f"*** Begin Patch\n*** Update File: {wt}/gp4re/a.py\n@@\n-x\n+y\n"
                                                  "*** End Patch\n"), 0)
        # still fenced: the main checkout itself, mixed patches, and anything carrying a worker's id
        self.assertEqual(r("write", file_path="gp4re/emu.py"), 2)
        self.assertEqual(r("exec", command="git commit -m x"), 2)
        self.assertEqual(r("exec", command=f"git -C {self.main} commit -m x"), 2)
        self.assertEqual(r("exec", command=f"cd {self.main} && git commit -m x"), 2)
        self.assertEqual(r("apply_patch", input=f"*** Update File: {wt}/a.py\n*** Update File: src/b.cpp\n"), 2)
        self.assertEqual(r("apply_patch", input="no files"), 2)
        self.assertEqual(r("exec", command="GP4RE_AGENT=dv024 python -m gp4re work sweep", workdir=wt), 2)
        self.assertEqual(r("exec", command=f"cd {wt} && python -m gp4re work requeue 0x401000"), 2)

    def test_laptop_role_in_worktree(self):
        def r(tool, **kw):
            return run_devin(tool, self.wt, role="laptop", **kw)
        self.assertEqual(r("write", file_path="docs/laptop/SESSION-x.md"), 0)
        self.assertEqual(r("write", file_path="gp4re/liveness.py"), 2)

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
