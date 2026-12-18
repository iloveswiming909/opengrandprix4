"""D5 (docs/LIFT_DESIGN.md item 4): the lift bridge and dispatcher.

Compiles port/rt/bridge.c and port/rt/dispatch.c with LIFT_CFLAGS, runs the nofloat and fpu
gates over the four new sources and both objects (zero x87/MMX/SSE opcodes outside the helper
module), then builds and runs tests/native/test_lift_bridge.cpp against the objects.

    PYTHONPATH=tests python -m unittest tests/test_lift_bridge.py
"""
from __future__ import annotations

import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))


def have_msvc() -> bool:
    try:
        from gp4re.msvc import msvc_env
        return bool(msvc_env().get("INCLUDE"))
    except Exception:
        return False


@unittest.skipUnless(have_msvc(), "needs MSVC x86")
class LiftBridgeTest(unittest.TestCase):
    def test_bridge_dispatch_gates_and_native(self):
        from gp4re import msvc
        from gp4re.lift import build as lb
        from gp4re.paths import build_dir

        env = msvc.msvc_env()
        out = build_dir() / "lift" / "tests"
        out.mkdir(parents=True, exist_ok=True)
        rt = ROOT / "port" / "rt"
        rt_srcs = [rt / "bridge.h", rt / "bridge.c", rt / "dispatch.h", rt / "dispatch.c"]

        objs = []
        for src in (rt / "bridge.c", rt / "dispatch.c"):
            obj = out / (src.stem + ".obj")
            rc, log = msvc._run(["cl", *lb.LIFT_CFLAGS, f"/Fo{obj}", str(src)], env, ROOT)
            self.assertEqual(rc, 0, f"cl {src.name}\n{log[-3000:]}")
            objs.append(obj)

        results = lb.run_gates([*rt_srcs, *objs], env=env)
        self.assertTrue(lb.gates_ok(results), lb._report(results, 40))
        kinds = {r.gate for r in results}
        self.assertIn("nofloat", kinds)
        self.assertIn("fpu", kinds)

        exe = out / "test_lift_bridge.exe"
        rc, log = msvc._run(
            ["cl", "/nologo", "/O2", "/arch:IA32", "/MT", "/EHsc", "/std:c++17",
             f"/I{rt}", f"/Fe{exe}", str(ROOT / "tests/native/test_lift_bridge.cpp"),
             *(str(o) for o in objs)], env, ROOT)
        self.assertEqual(rc, 0, log[-3000:])
        r = subprocess.run([str(exe)], capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)
        self.assertIn("ALL PASS", r.stdout)


if __name__ == "__main__":
    unittest.main()
