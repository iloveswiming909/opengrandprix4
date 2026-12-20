import tempfile
import threading
import time
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from threading import Barrier
from unittest import mock

from gp4re import msvc
from gp4re.msvc import _IncludeDeps, _publish_object


class ObjectCacheTests(unittest.TestCase):
    def test_simultaneous_publication_keeps_complete_object_and_removes_temps(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            obj = root / "cached.obj"
            payload = bytes(range(256)) * 100
            temps = [root / f"compile-{i}.obj" for i in range(8)]
            for tmp in temps:
                tmp.write_bytes(payload)
            barrier = Barrier(len(temps))

            def publish(tmp):
                barrier.wait()
                _publish_object(tmp, obj)

            with ThreadPoolExecutor(max_workers=len(temps)) as pool:
                list(pool.map(publish, temps))
            self.assertEqual(obj.read_bytes(), payload)
            self.assertFalse(any(tmp.exists() for tmp in temps))

    def test_existing_open_cache_entry_is_never_replaced(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            obj, tmp = root / "cached.obj", root / "candidate.obj"
            obj.write_bytes(b"published")
            tmp.write_bytes(b"candidate")
            with obj.open("rb") as reader:
                _publish_object(tmp, obj)
                self.assertEqual(reader.read(), b"published")
            self.assertEqual(obj.read_bytes(), b"published")
            self.assertFalse(tmp.exists())


class IncludeDependencyCacheTests(unittest.TestCase):
    def make_project(self, root: Path):
        inc = root / "include"
        (inc / "gp4").mkdir(parents=True)
        (inc / "gp4" / "a.h").write_text('#pragma once\n#include "b.h"\n#define A_VALUE 1\n')
        (inc / "gp4" / "b.h").write_text('#pragma once\n#define B_VALUE 2\n')
        (inc / "gp4" / "unused.h").write_text('#pragma once\n#define UNUSED_VALUE 3\n')
        src = root / "candidate.cpp"
        src.write_text('#include <gp4/a.h>\nint candidate() { return A_VALUE + B_VALUE; }\n')
        return inc, src

    def build_once(self, root, src, build, calls):
        def fake_run(cmd, env, cwd):
            if cmd[0] == "cl":
                calls.append(cmd[-1])
                out = next(a[3:] for a in cmd if a.startswith("/Fo"))
                Path(out).write_bytes(b"object")
            return 0, ""
        with mock.patch.object(msvc, "msvc_env", return_value={}), \
                mock.patch.object(msvc, "build_dir", return_value=build), \
                mock.patch.object(msvc, "_run", fake_run):
            result = msvc.build_recon(files=[src], root=root, out_dir=root / "out")
        self.assertEqual(result["status"], "pass", result)

    def test_only_transitively_used_headers_invalidate_the_object(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            inc, src = self.make_project(root)
            build = root / "build-cache"
            calls = []
            self.build_once(root, src, build, calls)
            self.assertEqual(len(calls), 1)
            (inc / "gp4" / "unused.h").write_text('#pragma once\n#define UNUSED_VALUE 4\n')
            self.build_once(root, src, build, calls)
            self.assertEqual(len(calls), 1)
            (inc / "gp4" / "b.h").write_text('#pragma once\n#define B_VALUE 5\n')
            self.build_once(root, src, build, calls)
            self.assertEqual(len(calls), 2)

    def test_missing_objects_compile_in_parallel(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            inc = root / "include"
            inc.mkdir()
            sources = []
            for i in range(12):
                src = root / f"f{i}.cpp"
                src.write_text(f"int f{i}() {{ return {i}; }}\n")
                sources.append(src)
            active = 0
            max_active = 0
            lock = threading.Lock()
            calls = []

            def fake_run(cmd, env, cwd):
                nonlocal active, max_active
                if cmd[0] == "cl":
                    with lock:
                        active += 1
                        max_active = max(max_active, active)
                        calls.append(cmd[-1])
                    time.sleep(0.03)
                    out = next(a[3:] for a in cmd if a.startswith("/Fo"))
                    Path(out).write_bytes(b"object")
                    with lock:
                        active -= 1
                return 0, ""

            with mock.patch.object(msvc, "msvc_env", return_value={}), \
                    mock.patch.object(msvc, "build_dir", return_value=root / "build-cache"), \
                    mock.patch.object(msvc, "_compile_jobs", return_value=4), \
                    mock.patch.object(msvc, "_run", fake_run):
                result = msvc.build_recon(files=sources, root=root, out_dir=root / "out")
            self.assertEqual(result["status"], "pass", result)
            self.assertEqual(len(calls), 12)
            self.assertGreater(max_active, 1)

    def test_concurrent_compilers_share_one_object_compile(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            src = root / "candidate.cpp"
            src.write_text("int candidate() { return 1; }\n")
            obj = root / "candidate.obj"
            calls = []

            def fake_run(cmd, env, cwd):
                calls.append(cmd[-1])
                time.sleep(0.05)
                out = next(a[3:] for a in cmd if a.startswith("/Fo"))
                Path(out).write_bytes(b"object")
                return 0, ""

            with mock.patch.object(msvc, "_run", fake_run):
                with ThreadPoolExecutor(max_workers=2) as pool:
                    def compile_once(_):
                        return msvc._compile_one(src, obj, {}, root, root / "include")

                    results = list(pool.map(compile_once, range(2)))
            self.assertEqual(len(calls), 1)
            self.assertEqual([rc for _, rc, _ in results], [0, 0])
            self.assertEqual(obj.read_bytes(), b"object")
            self.assertFalse((root / "candidate.obj.lock").exists())

    def test_include_dependency_scanner_uses_relative_quoted_includes(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            inc, src = self.make_project(root)
            before = _IncludeDeps(inc).material(src, src.read_bytes())
            (inc / "gp4" / "unused.h").write_text('#pragma once\n#define UNUSED_VALUE 9\n')
            self.assertEqual(before, _IncludeDeps(inc).material(src, src.read_bytes()))
            (inc / "gp4" / "b.h").write_text('#pragma once\n#define B_VALUE 8\n')
            self.assertNotEqual(before, _IncludeDeps(inc).material(src, src.read_bytes()))


if __name__ == "__main__":
    unittest.main()
