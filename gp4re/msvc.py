"""MSVC x86 toolchain driver.

Reconstructions are compiled with a modern MSVC targeting x86 + x87
(``/arch:IA32``) because GP4's float code is x87. Output is a no-CRT, fixed-base
DLL (``build/recon.dll``) that both the emulator oracle and (with a different
link step) the in-game hook DLL consume.

If the user supplies Visual C++ 6.0 (``GP4RE_VC6_DIR``), a matching-decomp
track becomes possible; see docs/STRATEGY.md.
"""
from __future__ import annotations

import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import time
import uuid
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from .paths import REPO, build_dir, state_dir

VSWHERE = Path(r"C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe")
DLL_BASE = 0x60000000          # above all captured game heap (build/research/heap_ranges.py), below the traps
CFLAGS = ["/nologo", "/c", "/O2", "/Oy-", "/arch:IA32", "/fp:precise", "/GS-", "/Gy-", "/GR-",
          "/EHs-c-", "/Zl", "/W3", "/std:c++17", "/Zc:threadSafeInit-", "/D_CRT_SECURE_NO_WARNINGS",
          "/DGP4_RECON=1"]
LFLAGS = ["/nologo", "/DLL", "/NOENTRY", "/NODEFAULTLIB", "/FIXED", f"/BASE:{DLL_BASE:#x}",
          "/OPT:NOREF", "/OPT:NOICF", "/SAFESEH:NO"]


class ToolchainError(RuntimeError):
    pass


IS_WINDOWS = sys.platform == "win32"
# Linux: the real MSVC under Wine, installed with https://github.com/mstorsjo/msvc-wine
# (vsdownload.py + install.sh). Its bin/x86 wrappers run cl/link through Wine and rewrite
# absolute Unix paths in arguments (/I, /Fo, /OUT:, ...) into z: paths themselves.
MSVC_WINE_DEFAULT = Path.home() / "opt" / "msvc"


def _msvc_wine_bin() -> Path:
    root = Path(os.environ.get("GP4RE_MSVC_WINE") or MSVC_WINE_DEFAULT).expanduser()
    bindir = root / "bin" / "x86"
    if not (bindir / "cl").exists() or not (bindir / "link").exists():
        raise ToolchainError(f"msvc-wine toolchain not found at {root} (install it with msvc-wine's "
                             "vsdownload.py + install.sh, or set GP4RE_MSVC_WINE to its --dest; "
                             "see docs/WORKLOAD.md section 7)")
    if not (shutil.which("wine64") or shutil.which("wine")):
        raise ToolchainError("wine not found on PATH (msvc-wine needs wine64 or wine)")
    return bindir


def toolpath(p: Path | str) -> str:
    """A path as cl/link should see it where the msvc-wine wrappers cannot rewrite it:
    inside response files and after '@'. Unix / is Wine's z: drive."""
    return str(p) if IS_WINDOWS else "z:" + Path(p).resolve().as_posix()


def toolchain_desc() -> str:
    if IS_WINDOWS:
        return "cl/link via vcvars32 " + ("ok" if msvc_env().get("INCLUDE") else "?")
    return f"cl/link via msvc-wine {msvc_env()['GP4RE_MSVC_BIN']}"


def _vcvars() -> Path:
    env = os.environ.get("GP4RE_VCVARS")
    if env:
        return Path(env)
    if VSWHERE.exists():
        out = subprocess.run([str(VSWHERE), "-latest", "-products", "*", "-requires",
                              "Microsoft.VisualStudio.Component.VC.Tools.x86.x64", "-property",
                              "installationPath"], capture_output=True, text=True).stdout.strip()
        for line in out.splitlines():
            p = Path(line) / "VC" / "Auxiliary" / "Build" / "vcvars32.bat"
            if p.exists():
                return p
    raise ToolchainError("MSVC x86 toolchain not found (install VS Build Tools with C++ x86/x64, "
                         "or set GP4RE_VCVARS to vcvars32.bat)")


def msvc_env() -> dict[str, str]:
    if not IS_WINDOWS:
        bindir = _msvc_wine_bin()
        env = dict(os.environ)
        env["PATH"] = f"{bindir}{os.pathsep}{env.get('PATH', '')}"
        env.setdefault("WINEDEBUG", "-all")
        env["GP4RE_MSVC_BIN"] = str(bindir)
        return env
    cache = state_dir() / "msvc_env.json"
    if cache.exists():
        return json.loads(cache.read_text())
    bat = _vcvars()
    out = subprocess.run(f'cmd /s /c ""{bat}" >nul && set"', capture_output=True, text=True, shell=True)
    env = {}
    for line in out.stdout.splitlines():
        k, sep, v = line.partition("=")
        if sep:
            env[k] = v
    if "INCLUDE" not in env:
        raise ToolchainError(f"vcvars32 failed: {out.stderr[:400]}")
    cache.write_text(json.dumps(env))
    return env


def _run(cmd: list[str], env: dict, cwd: Path) -> tuple[int, str]:
    # CreateProcess resolves the exe with the *parent's* PATH, so resolve it ourselves.
    path = env.get("PATH") or env.get("Path") or ""
    exe = shutil.which(cmd[0], path=path)
    if not exe:
        raise ToolchainError(f"{cmd[0]} not found on the toolchain PATH")
    p = subprocess.run([exe, *cmd[1:]], env=env, cwd=cwd, capture_output=True, text=True, errors="replace")
    return p.returncode, (p.stdout + p.stderr).strip()


def sources(root: Path = REPO) -> list[Path]:
    src = sorted((root / "src").rglob("*.cpp")) + sorted((root / "src").rglob("*.c"))
    return [p for p in src if "hook" not in p.parts]


def _publish_object(tmp: Path, obj: Path) -> None:
    """Atomically create a content-keyed cache entry without replacing readers.

    A concurrent linker may have the winning object open on Windows. Hard-link
    publication creates the name only if absent, avoiding replace-on-open errors.
    Both paths are in the object cache directory, hence on the same volume.
    """
    try:
        os.link(tmp, obj)
    except FileExistsError:
        pass  # Another compiler published this content key first.
    finally:
        tmp.unlink(missing_ok=True)


_INCLUDE = re.compile(r"^\s*#\s*include\s*([<\"])([^>\"]+)[>\"]")
_INCLUDE_LINE = re.compile(r"^\s*#\s*include\b")
_COMPILE_LOCK_STALE_S = 600.0
_COMPILE_LOCK_WAIT_S = 120.0


def _path_key(p: Path) -> str:
    return os.path.normcase(os.path.abspath(os.fspath(p)))


class _IncludeDeps:
    def __init__(self, inc: Path):
        self.inc = inc.resolve()
        self.scan_cache: dict[str, tuple[list[tuple[str, str, tuple[Path, ...]]], bool]] = {}
        self.resolve_cache: dict[tuple[str, str, tuple[str, ...]], Path | None] = {}
        self.bytes_cache: dict[str, bytes] = {}
        self.material_cache: dict[tuple, bytes] = {}
        h = hashlib.sha1(b"all-project-headers-v1")
        for p in sorted(inc.rglob("*.h")):
            h.update(p.relative_to(inc).as_posix().encode() + b"\0" + p.read_bytes() + b"\0")
        self.fallback = h.digest()

    def scan(self, path: Path, data: bytes | None = None) -> tuple[list[tuple[str, str, tuple[Path, ...]]], bool]:
        key = _path_key(path)
        if key in self.scan_cache:
            return self.scan_cache[key]
        try:
            text = (data if data is not None else path.read_bytes()).decode("utf-8", "replace")
        except OSError:
            self.scan_cache[key] = ([], True)
            return self.scan_cache[key]
        entries = []
        unparsed = False
        for line in text.splitlines():
            if not _INCLUDE_LINE.match(line):
                continue
            m = _INCLUDE.match(line)
            if not m:
                unparsed = True
                continue
            mode, name = m.groups()
            if mode == '"':
                candidates = (path.parent / name, self.inc / name)
            else:
                candidates = (self.inc / name,)
            entries.append((mode, name, candidates))
        self.scan_cache[key] = (entries, unparsed)
        return self.scan_cache[key]

    def resolve(self, path: Path, mode: str, name: str, candidates: tuple[Path, ...]) -> Path | None:
        key = (mode, name, tuple(_path_key(c) for c in candidates))
        if key in self.resolve_cache:
            return self.resolve_cache[key]
        found = None
        for candidate in candidates:
            if candidate.exists():
                found = Path(os.path.abspath(os.fspath(candidate)))
                break
        self.resolve_cache[key] = found
        return found

    def bytes(self, p: Path) -> bytes:
        key = _path_key(p)
        if key not in self.bytes_cache:
            self.bytes_cache[key] = p.read_bytes()
        return self.bytes_cache[key]

    def material(self, src: Path, src_bytes: bytes) -> bytes:
        first, first_unparsed = self.scan(src, src_bytes)
        if first_unparsed:
            return self.fallback
        token = tuple(sorted((mode, name, tuple(_path_key(c) for c in candidates))
                             for mode, name, candidates in first))
        if token in self.material_cache:
            return self.material_cache[token]
        todo = [Path(os.path.abspath(os.fspath(src)))]
        seen: set[str] = set()
        deps: dict[str, Path] = {}
        missing: set[tuple[str, ...]] = set()
        while todo:
            path = todo.pop()
            key = _path_key(path)
            if key in seen:
                continue
            seen.add(key)
            entries, unparsed = self.scan(path, src_bytes if key == _path_key(src) else None)
            if unparsed:
                return self.fallback
            for mode, name, candidates in entries:
                found = self.resolve(path, mode, name, candidates)
                if found is None:
                    missing.add(tuple(_path_key(c) for c in candidates))
                    continue
                fkey = _path_key(found)
                deps[fkey] = found
                if fkey not in seen:
                    todo.append(found)
        h = hashlib.sha1(b"include-deps-v1")
        for key in sorted(deps):
            p = deps[key]
            try:
                shown = p.relative_to(self.inc).as_posix()
            except ValueError:
                shown = str(p)
            h.update(shown.encode() + b"\0" + self.bytes(p) + b"\0")
        for item in sorted(missing):
            h.update(repr(item).encode() + b"\0")
        self.material_cache[token] = h.digest()
        return self.material_cache[token]


def _compile_lock_path(obj: Path) -> Path:
    return obj.with_name(obj.name + ".lock")


def _acquire_compile_lock(obj: Path) -> tuple[Path, str] | None:
    lock = _compile_lock_path(obj)
    try:
        fd = os.open(lock, os.O_WRONLY | os.O_CREAT | os.O_EXCL)
    except FileExistsError:
        return None
    token = uuid.uuid4().hex
    with os.fdopen(fd, "w") as fh:
        fh.write(f"{token} pid {os.getpid()} created {time.time():.0f}\n")
    return lock, token


def _release_compile_lock(lock: Path, token: str) -> None:
    try:
        if lock.read_text().split(None, 1)[0] == token:
            lock.unlink(missing_ok=True)
    except (FileNotFoundError, IndexError):
        pass


def _compile_one(src: Path, obj: Path, env: dict, root: Path, inc: Path) -> tuple[Path, int, str]:
    while not obj.exists():
        owned = _acquire_compile_lock(obj)
        if owned is None:
            lock = _compile_lock_path(obj)
            try:
                age = time.time() - lock.stat().st_mtime
            except FileNotFoundError:
                continue
            if age > _COMPILE_LOCK_STALE_S:
                lock.unlink(missing_ok=True)
                continue
            deadline = time.monotonic() + _COMPILE_LOCK_WAIT_S
            while time.monotonic() < deadline and lock.exists() and not obj.exists():
                time.sleep(0.05)
            if obj.exists():
                break
            if not lock.exists():
                continue
        try:
            if obj.exists():
                continue
            tmp = obj_dir_tmp(obj)
            rc, out = _run(["cl", *CFLAGS, f"/I{inc}", f"/Fo{tmp}", str(src)], env, root)
            if rc != 0:
                tmp.unlink(missing_ok=True)
                return src, rc, out
            _publish_object(tmp, obj)
            return src, 0, out
        finally:
            if owned is not None:
                _release_compile_lock(*owned)
    return src, 0, ""


def obj_dir_tmp(obj: Path) -> Path:
    return obj.with_name(f"{obj.name}.{uuid.uuid4().hex}.tmp.obj")


def _compile_jobs(count: int) -> int:
    if count < 8:
        return 1
    return max(1, min(4, count, max(2, (os.cpu_count() or 2) // 2)))


def build_recon(files: list[Path] | None = None, root: Path = REPO, out_dir: Path | None = None,
                out_name: str = "recon") -> dict:
    """Compile reconstructions + runtime into <out_dir>/<out_name>.dll.

    Objects are cached by content hash in build/obj (shared by every worker, written
    atomically), so a try only recompiles the candidate and relinks.
    """
    env = msvc_env()
    bdir = out_dir or (build_dir() / out_name)
    bdir.mkdir(parents=True, exist_ok=True)
    obj_dir = build_dir() / "obj"
    obj_dir.mkdir(parents=True, exist_ok=True)
    inc = root / "include"
    include_deps = _IncludeDeps(inc)
    files = files if files is not None else sources(root)
    entries = []
    for src in files:
        data = src.read_bytes()
        key = hashlib.sha1(data + include_deps.material(src, data)
                           + " ".join(CFLAGS).encode()).hexdigest()[:16]
        entries.append((src, obj_dir / f"{src.stem}.{key}.obj"))
    missing = [(src, obj) for src, obj in entries if not obj.exists()]
    jobs = _compile_jobs(len(missing))
    if jobs == 1:
        compiled = [_compile_one(src, obj, env, root, inc) for src, obj in missing]
    else:
        with ThreadPoolExecutor(max_workers=jobs) as pool:
            compiled = list(pool.map(lambda e: _compile_one(e[0], e[1], env, root, inc), missing))
    results = dict((src, (rc, out)) for src, rc, out in compiled)
    objs, log = [], []
    for src, obj in entries:
        rc, out = results.get(src, (0, ""))
        if rc != 0:
            return {"gate": "build", "status": "fail", "file": _rel(src, root), "log": _trim(out)}
        if "warning" in out:
            log.append(_trim(out, 1500))
        objs.append(obj)
    dll = bdir / f"{out_name}.dll"
    # Objects go through a response file: hundreds of paths exceed the 32,767-character
    # Windows command line (WinError 206). Unique name: concurrent links share bdir.
    rsp = bdir / f"{out_name}.{uuid.uuid4().hex}.rsp"
    rsp.write_text("\n".join(f'"{toolpath(o)}"' for o in objs) + "\n", encoding="utf-8")
    try:
        rc, out = _run(["link", *LFLAGS, f"/OUT:{dll}", f"/MAP:{bdir / (out_name + '.map')}",
                        f"@{toolpath(rsp)}"], env, root)
    finally:
        rsp.unlink(missing_ok=True)
    if rc != 0:
        return {"gate": "build", "status": "fail", "file": "<link>", "log": _trim(out)}
    return {"gate": "build", "status": "pass", "dll": str(dll), "objects": len(objs),
            "warnings": log[:5]}


def _rel(p: Path, root: Path) -> str:
    try:
        return p.resolve().relative_to(root.resolve()).as_posix()
    except ValueError:
        return str(p)


def _trim(s: str, n: int = 4000) -> str:
    return s if len(s) <= n else s[:n] + "\n...[truncated]"
