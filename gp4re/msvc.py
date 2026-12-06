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
import shutil
import subprocess
import sys
import uuid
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
    hdr_hash = hashlib.sha1(b"".join(p.read_bytes() for p in sorted(inc.rglob("*.h")))).hexdigest()[:10]
    files = files if files is not None else sources(root)
    objs, log = [], []
    for src in files:
        key = hashlib.sha1(src.read_bytes() + hdr_hash.encode() + " ".join(CFLAGS).encode()).hexdigest()[:16]
        obj = obj_dir / f"{src.stem}.{key}.obj"
        if not obj.exists():
            tmp = obj_dir / f"{src.stem}.{key}.{uuid.uuid4().hex}.tmp.obj"
            rc, out = _run(["cl", *CFLAGS, f"/I{inc}", f"/Fo{tmp}", str(src)], env, root)
            if rc != 0:
                tmp.unlink(missing_ok=True)
                return {"gate": "build", "status": "fail", "file": _rel(src, root), "log": _trim(out)}
            _publish_object(tmp, obj)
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
