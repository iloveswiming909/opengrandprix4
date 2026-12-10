"""tools/hooks/guard.py roles: the worker writes build/scratch/ only; the layout author also
specs/layouts/, include/gp4/types/*.h and build/, never the laptop's proposals."""
import json
import os
import subprocess
import sys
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


if __name__ == "__main__":
    unittest.main()
