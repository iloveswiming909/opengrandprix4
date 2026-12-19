"""tools/hooks/guard.py roles: the worker writes build/scratch/ only; the layout author also
specs/layouts/, include/gp4/types/*.h and build/, never the laptop's proposals."""
import json
import os
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

# the guard logs refusals to <checkout>/build/hooks/guard.log; these tests refuse on purpose
os.environ["GP4_GUARD_LOG"] = "off"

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
        self.assertEqual(r("exec", command="python -m gp4re work show 0x00401000", workdir=wt), 0)
        self.assertEqual(r("exec", command="python -m gp4re work probe 0x00401000 build/scratch/00401000/cand.cpp",
                                  workdir=wt), 0)
        self.assertEqual(r("exec", command="python -m gp4re work try 0x00401000 build/scratch/00401000/cand.cpp",
                                  workdir=wt), 0)
        posix = wt.replace("\\", "/")
        msys = "/" + posix[0].lower() + posix[2:] if len(posix) > 2 and posix[1] == ":" else posix
        self.assertEqual(r("exec", command=f'cd "{msys}" && python -m unittest tests.test_guard_roles'), 0)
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


class DevinHookLaunch(unittest.TestCase):
    """Devin runs the hook command from a folder it does not document, with DEVIN_PROJECT_DIR set and
    no CLAUDE_PROJECT_DIR; a script Python cannot open exits 2, which Devin reads as a block."""

    def hook(self, ev, cwd, env_extra=None, drop=("CLAUDE_PROJECT_DIR",)):
        cmd = json.loads((REPO / ".devin" / "hooks.v1.json").read_text())["PreToolUse"][0]["hooks"][0]["command"]
        env = {k: v for k, v in os.environ.items() if k not in drop}
        env.update(env_extra or {})
        p = subprocess.run(cmd, shell=True, input=json.dumps(ev).encode("utf-8"), capture_output=True,
                           cwd=str(cwd), env=env)
        return p.returncode, p.stderr.decode("utf-8", "replace")

    def test_command_has_no_shell_specific_syntax(self):
        cmd = json.loads((REPO / ".devin" / "hooks.v1.json").read_text())["PreToolUse"][0]["hooks"][0]["command"]
        inner = cmd.split('"', 1)[1].rsplit('"', 1)[0]
        for ch in '$!`%^"':   # cmd.exe, PowerShell and bash all pass this argument unchanged
            self.assertNotIn(ch, inner)

    def test_runs_from_outside_the_repo(self):
        with tempfile.TemporaryDirectory() as out:
            project = Path(out) / "main"
            (project / "tools" / "hooks").mkdir(parents=True)
            (project / ".git").mkdir()
            shutil.copy2(GUARD, project / "tools" / "hooks" / "guard.py")
            env = {"DEVIN_PROJECT_DIR": str(project)}
            ok = {"tool_name": "write", "tool_input": {"file_path": "build/scratch/00401000/cand.cpp"}}
            bad = {"tool_name": "write", "tool_input": {"file_path": "src/gp4/c/0040/00401000.cpp"}}
            self.assertEqual(self.hook(ok, out, env)[0], 0)
            code, err = self.hook(bad, out, env)
            self.assertEqual(code, 2)
            self.assertIn("workers write only", err)
            # no project variable and outside every checkout: a clear refusal, not Python's own exit 2
            code, err = self.hook(ok, out, drop=("CLAUDE_PROJECT_DIR", "DEVIN_PROJECT_DIR"))
            self.assertEqual(code, 2)
            self.assertIn("guard.py not found", err)

    def test_runs_from_a_subfolder_without_variables(self):
        ev = {"tool_name": "write", "tool_input": {"file_path": str(REPO / "build/scratch/1/cand.cpp")}}
        self.assertEqual(self.hook(ev, REPO / "tools", drop=("CLAUDE_PROJECT_DIR", "DEVIN_PROJECT_DIR"))[0], 0)

    def test_utf8_content(self):
        ev = {"tool_name": "write", "tool_input": {"file_path": "build/scratch/1/cand.cpp",
                                                   "content": "// \u00c1 \u207b\u00b9 caf\u00e9 \u2014 \u2192"}}
        self.assertEqual(self.hook(ev, REPO, {"DEVIN_PROJECT_DIR": str(REPO)})[0], 0)

    def test_claude_import_off(self):
        cfg = json.loads((REPO / ".devin" / "config.json").read_text())
        self.assertIs(cfg["read_config_from"]["claude"], False)


class GuardLog(unittest.TestCase):
    def test_refusal_logged_to_GP4_GUARD_LOG(self):
        with tempfile.TemporaryDirectory() as d:
            log = Path(d) / "g.log"
            ev = {"tool_name": "Write", "tool_input": {"file_path": "src/x.cpp"}}
            p = subprocess.run([sys.executable, str(GUARD)], input=json.dumps(ev), capture_output=True, text=True,
                               env=dict(os.environ, CLAUDE_PROJECT_DIR=str(REPO), GP4_GUARD_LOG=str(log)))
            self.assertEqual(p.returncode, 2)
            rec = json.loads(log.read_text(encoding="utf-8").splitlines()[-1])
            self.assertEqual(rec["input"]["file_path"], "src/x.cpp")


class GuardWindowsInputs(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.main = Path(self.tmp.name) / "main"
        (self.main / ".git").mkdir(parents=True)

    def test_other_path_keys_and_missing_path(self):
        self.assertEqual(run_devin("write", self.main, path="build/scratch/1/cand.cpp"), 0)
        self.assertEqual(run_devin("write", self.main, path="src/x.cpp"), 2)
        self.assertEqual(run_devin("write", self.main, content="x"), 2)

    def test_backslash_redirect_target(self):
        self.assertEqual(run_devin("exec", self.main, command="echo x > build\\scratch\\dv001-claim.txt"), 0)
        self.assertEqual(run_devin("exec", self.main, command="echo x > src\\gp4\\x.cpp"), 2)


if __name__ == "__main__":
    unittest.main()
