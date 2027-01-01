"""Gate runner behind ``gp4re work try/accept`` and ``gp4re verify``.

Gates, in order (all must pass):
  lint   - one ``// FUNCTION: GP4 0x...`` + one GP4_IMPL for the target; banned constructs
  build  - the runtime + the candidate compile and link (MSVC x86, x87); reconstructions call
           each other through original addresses, so the other accepted objects are not needed
           (the whole set is linked once at commit, and by regress)
  shape  - structural audit vs the original (tier A/B/T pass, C fails)
  emu    - differential emulation vs the original (bit-exact unless the spec sets tol=)

``emu=skip:<reason>`` (e.g. the function calls Win32) or an all-external run
downgrades a shape-A result to ``pass-pending-runtime``: accepted, but it must be
confirmed in-game through the hook DLL later (T2).
"""
from __future__ import annotations

import hashlib
import json
import os
import re
import shutil
from pathlib import Path

from . import db as dbm
from . import emu, msvc, shape
from .analyze import Analyzer
from .modeldeps import StubModels, import_reachability, stub_source
from .binary import Binary
from .paths import REPO, build_dir, find_exe
from .spec import SpecError, parse

_GP4 = None
_REPLAY_OVERRIDE = ""   # [capture-replay patch] set by the CLI (--replay) so work.py need not change
BANNED = [
    (re.compile(r"^\s*#\s*include\s*<(?!stdint\.h|stddef\.h|string\.h|gp4/)[^>]+>", re.M),
     "system headers other than <stdint.h>/<stddef.h>/<string.h> (no <math.h>: use gp4::x87 for bit-exact math)"),
    (re.compile(r"\b__asm\b|\b_emit\b|\bnaked\b"), "inline asm (use gp4::x87 helpers or gp4::call_regs)"),
    (re.compile(r"#\s*pragma\s+(optimize|inline_depth|auto_inline|function|intrinsic)"), "codegen pragmas"),
    (re.compile(r"\bvolatile\b"), "volatile (use gp4::x87::to_f32/to_f64 to force a store's rounding)"),
]


def gp4_binary() -> Binary:
    global _GP4
    if _GP4 is None:
        _GP4 = Binary.load(find_exe())
    return _GP4


def impl_pattern(addr: int) -> re.Pattern:
    return re.compile(rf"GP4_IMPL\(\s*0x0*{addr:x}\b", re.I)


def _strip_comments(text: str) -> str:
    return re.sub(r"//[^\n]*|/\*.*?\*/", "", text, flags=re.S)


def _match_brace(text: str, open_at: int) -> int:
    """Index just past the '}' matching text[open_at] ('{'), skipping comments and string/char literals."""
    depth, i = 0, open_at
    while i < len(text):
        c = text[i]
        if c in "\"'":
            j = i + 1
            while j < len(text) and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j + 1
            continue
        if text.startswith("//", i):
            i = text.find("\n", i)
            if i < 0:
                return len(text)
            continue
        if text.startswith("/*", i):
            i = text.find("*/", i + 2) + 2
            if i < 2:
                return len(text)
            continue
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    return len(text)


def _split_args(text: str) -> list[str]:
    """Top-level comma split of a call argument list (nested parens do not split)."""
    out, depth, cur = [], 0, ""
    for c in text:
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        if c == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += c
    if cur.strip():
        out.append(cur)
    return out


def tail_call_hints(addr: int, txt: str) -> list[str]:
    """Non-fatal lint hint (item 31): a GP4_IMPL entry whose whole body is one `return Helper(params...)`
    forwarding exactly its own parameters, with stack arguments, is a tail-call candidate - MSVC compiles
    it to a jmp, the helper then runs in the entry frame, and its locals/spills can land in the original
    caller-owned incoming arg slots (entry esp+4, ...), which the original never writes. 0x00446240's
    v10.cpp failed exactly so. Forwarding through computed extra arguments cannot reuse the incoming
    slots that way, and GP4_IAT/GP4_GLOBAL or gp4::cdecl_<addr> bodies are intentional thunks: neither
    is flagged."""
    m = re.search(rf"//\s*FUNCTION:\s*GP4\s+0x0*{addr:x}\b", txt, re.I)
    if not m:
        return []
    sig = re.search(r"[A-Za-z_][\w:<>,\*&\s]*?\b(__cdecl|__stdcall|__fastcall)\s+([A-Za-z_]\w*)\s*"
                    r"\(([^()]*(?:\([^()]*\)[^()]*)*)\)\s*\{", txt[m.end():])
    if not sig:
        return []
    conv, fname, params_txt = sig.groups()
    decls = [p.strip() for p in _split_args(_strip_comments(params_txt)) if p.strip() and p.strip() != "void"]
    names = []
    for d in decls:
        word = re.search(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*$", d.split("=")[0])
        names.append(word.group(1) if word else "")
    n_stack = len(decls) - (2 if conv == "__fastcall" else 0)    # ecx/edx never occupy arg slots
    if n_stack < 1:
        return []
    open_at = m.end() + sig.end() - 1
    body = _strip_comments(txt[open_at + 1:_match_brace(txt, open_at) - 1])
    call = re.fullmatch(r"\s*return\s+([A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)\s*\((.*)\)\s*;\s*", body, re.S)
    if not call or call.group(1).startswith("gp4::") or call.group(1).isupper():
        return []                    # gp4::cdecl_<addr> forwarders and macro bodies are intentional thunks
    args = [a.strip() for a in _split_args(call.group(2))]
    if not args or not all(a in names and a for a in args):
        return []                    # literals or computed arguments: the incoming slots cannot be reused
    return [f"the entry {fname} is a single 'return {call.group(1)}(...)' delegation with {n_stack} stack "
            f"argument(s): MSVC can compile that to a tail-call jmp, so the callee's frame writes land in the "
            f"original caller-owned incoming arg slots (entry esp+4, ...) - the 0x00446240 v10 failure. Write "
            f"the entry as __cdecl(gp4::Regs*) copying inputs through GP4_REGS_ARG and forwarding to the "
            f"noinline body (include/gp4/gp4.h), or make the call non-tail"]


def lint_candidate(addr: int, cand: Path) -> list[str]:
    txt = cand.read_text(errors="replace")
    probs = []
    impls = re.findall(r"GP4_IMPL\(\s*(0x[0-9a-fA-F]+)", txt)
    if [int(x, 16) for x in impls] != [addr]:
        probs.append(f"exactly one GP4_IMPL, for 0x{addr:08x}, is required (found {impls or 'none'})")
    if not re.search(rf"//\s*FUNCTION:\s*GP4\s+0x0*{addr:x}\b", txt, re.I):
        probs.append(f"missing '// FUNCTION: GP4 0x{addr:08x}' line above the definition")
    n_annot = len(re.findall(r"//\s*FUNCTION:\s*GP4\s+0x[0-9a-fA-F]+", txt, re.I))
    if n_annot > 1:
        probs.append(f"{n_annot} '// FUNCTION:' lines: exactly one per file")
    code = re.sub(r"//[^\n]*|/\*.*?\*/", "", txt, flags=re.S)
    for pat, why in BANNED:
        if pat.search(code):
            probs.append(f"not allowed: {why}")
    return probs


def lint_coverage_waivers() -> list[str]:
    """The lead-owned waiver table is a lint input too: schema mistakes fail closed, before emulation."""
    try:
        emu.validate_coverage_waivers()
    except ValueError as e:
        return [str(e)]
    return []


def accepted_sources(root: Path, exclude_addr: int | None) -> list[Path]:
    """Every source under src/ except exclude_addr's. work accept stores one function per file,
    named <addr>.cpp, so the name identifies it (no content scan of thousands of files)."""
    stem = f"{exclude_addr:08x}" if exclude_addr is not None else None
    return [p for p in msvc.sources(root) if p.stem != stem]


def accepted_source(root: Path, addr: int) -> list[Path]:
    h = f"{addr:08x}"
    return sorted((root / "src" / "gp4").glob(f"*/{h[:4]}/{h}.cpp"))


def runtime_sources(root: Path = REPO) -> list[Path]:
    return sorted((root / "src" / "gp4" / "runtime").glob("*.cpp"))


_VERDICT_INPUTS = ("gp4re/*.py", "include/**/*.h", "src/gp4/runtime/*.cpp", "specs/**/*", "config/*.toml")


def effective_replay(*names: str) -> str:
    """The replay sessions a verdict uses: the union, in order and without repeats, of the ones named
    on the command line and in the spec (a CLI --replay adds to the spec's replay=, never replaces)."""
    out = []
    for group in names:
        for n in (group or "").split("+"):
            n = n.strip()
            if n and n not in out:
                out.append(n)
    return "+".join(out)


def _spec_replay(text: str) -> str:
    m = re.search(r"GP4_IMPL\([^;]*?;[^\"]*?\breplay=([A-Za-z0-9_.+-]+)", text)
    return m.group(1) if m else ""


def auto_replay(addr: int, root: Path = REPO) -> str:
    """Sessions with real entry states of `addr` (C1): a candidate's try or probe folds them into
    the emu gate (T1r union coverage) without --replay. Regress and accepted verdicts keep exactly
    the sessions they were accepted with. config [oracle] auto_replay = false turns it off."""
    from .config import oracle
    try:
        if not oracle("auto_replay"):
            return ""
    except KeyError:
        pass
    from . import capture as _cap
    return _cap.auto_replay(addr, root)


def fingerprint(cand: Path, root: Path = REPO, replay: str = "") -> str:
    """Everything a verdict depends on besides GP4.exe: the candidate, the gates (gp4re), headers,
    runtime, specs (layouts, exemptions), the oracle config and the replay sessions it ran on (their
    session.json and file list). work accept reuses a passing try whose fingerprint still matches
    instead of verifying the same thing twice."""
    data = cand.read_bytes()
    h = hashlib.sha1(data)
    for pat in _VERDICT_INPUTS:
        for p in sorted(root.glob(pat)):
            if p.is_file():
                h.update(p.relative_to(root).as_posix().encode() + b"\0" + p.read_bytes())
    h.update(str(dbm.meta_get(dbm.connect(), "fpucw")).encode())
    m = re.search(r"GP4_IMPL\(\s*0x([0-9a-fA-F]+)", data.decode("utf-8", "replace"))
    if m:
        from . import liveness
        h.update(b"liveness\0" + liveness.entry_key(int(m.group(1), 16)).encode())
    sessions = effective_replay(replay, _spec_replay(data.decode("utf-8", "replace")))
    for name in sessions.split("+") if sessions else []:
        d = root / "build" / "captures" / name
        h.update(b"\0replay\0" + name.encode())
        if (d / "session.json").exists():
            h.update((d / "session.json").read_bytes())
            for p in sorted(d.glob("*.cap")) + sorted(d.glob("*.bin")):
                h.update(f"{p.name}:{p.stat().st_size}".encode())
            if (d / "derived.json").exists():
                h.update((d / "derived.json").read_bytes())
    return h.hexdigest()[:16]


# gp4re modules that never influence a verdict (CLI, ledger loop, hook install, Ghidra, analysis
# classification, the hook's ecx/edx proof): editing them does not make every function "changed"
_NON_GATE = {"cli.py", "work.py", "runtime.py", "ghidra.py", "preserve.py", "classify.py", "__main__.py",
             # caller liveness: each function's own entry (and the module's VERSION) is hashed in
             # dep_fingerprint instead, so a liveness change re-verifies only the functions it moves
             "liveness.py",
             # new-accept checks and tools only: no regress verdict depends on them (phase 3)
             "readability.py", "clusters.py", "layout_gen.py"}
# spec files keyed by function address: a function depends only on its own entry
_PER_ADDR_SPECS = ("coverage_exempt.json", "coverage_obligations.json", "flag_exempt.json", "heavy.json",
                   "shape_exempt.json")
_INCLUDE = re.compile(r'#\s*include\s*[<"](gp4/[^>"]+)[>"]')
_WORD = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
_CALLEE_MODELS = re.compile(r"\bmodel=(0x[0-9a-fA-F]+(?:\+0x[0-9a-fA-F]+)*)")
_COM_FILL = re.compile(r"\bcom=([A-Za-z0-9_]+)")
_MODEL_FILES = {"stubs.py", "winstubs.py", "com.py", "com_dx.py", "com_dp.py"}


def _model_file(name: str) -> bool:
    return name in _MODEL_FILES or bool(re.fullmatch(r"com.*\.py", name))


def _waiver_rows(root: Path) -> dict:
    """specs/coverage_waivers.tsv as {"0x<addr>": [rows]} for dep_fingerprint."""
    f, out = root / "specs" / "coverage_waivers.tsv", {}
    for line in (f.read_text(encoding="utf-8").splitlines() if f.exists() else []):
        cols = line.split("\t")
        if line.strip() and not line.startswith("#") and cols[0].strip().lower().startswith("0x"):
            out.setdefault(f"0x{int(cols[0], 16):08x}", []).append(cols)
    return out


def _gate_version(root: Path) -> str:
    h = hashlib.sha1()
    for p in sorted((root / "gp4re").glob("*.py")) + sorted((root / "config").glob("*.toml")) \
            + runtime_sources(root):
        if p.name not in _NON_GATE and not _model_file(p.name):
            h.update(p.relative_to(root).as_posix().encode() + b"\0" + p.read_bytes())
    for name in ("constants.json", "memory_exempt.json"):   # address ranges: shared by every function
        f = root / "specs" / name
        if f.exists():
            h.update(name.encode() + b"\0" + f.read_bytes())
    return h.hexdigest()


def _model_cache(root: Path, read) -> dict:
    names = set(_MODEL_FILES)
    names.update(p.name for p in (root / "gp4re").glob("com*.py"))
    versions = {}
    for name in sorted(names):
        versions[name] = hashlib.sha1(read(root / "gp4re" / name)).hexdigest()
    stubs_text = stub_source(lambda name: read(root / "gp4re" / name).decode("utf-8", "replace"))
    return {"files": versions, "stubs": StubModels(stubs_text)}


def _import_reach(con, cache: dict) -> dict[int, frozenset]:
    if "import_reach" not in cache:
        adjacency: dict[int, set[int]] = {}
        for src, dst in con.execute("SELECT src, dst FROM edges"):
            adjacency.setdefault(src, set()).add(dst)
        direct: dict[int, set[str]] = {}
        for src, imp in con.execute("SELECT addr, import FROM func_imports"):
            direct.setdefault(src, set()).add(imp)
        cache["import_reach"] = import_reachability(adjacency, direct)
    return cache["import_reach"]


def _all_com_modules(files: dict) -> set[str]:
    return {n for n in files if n == "com.py" or n.startswith("com_")}


def _com_modules_for_iface(iface: str, files: dict) -> set[str]:
    if iface.startswith(("IDirect3D", "ID3DX")):
        return {"com.py"}
    if iface.startswith(("IDirectInput", "IDirectSound", "IKsPropertySet")):
        return {"com.py", "com_dx.py"}
    if iface.startswith("IDirectPlay"):
        return {"com.py", "com_dp.py"}
    return _all_com_modules(files)


def _com_modules_for_import(imp: str) -> set[str]:
    if imp == "d3d8.dll!Direct3DCreate8":
        return {"com.py"}
    if imp in ("dinput8.dll!DirectInput8Create", "dsound.dll!#11"):
        return {"com.py", "com_dx.py"}
    if imp == "ole32.dll!CoCreateInstance":
        return {"com.py", "com_dp.py"}
    return set()


def dep_fingerprint(con, addr: int, src: Path, root: Path = REPO, _cache: dict | None = None) -> str:
    """What one accepted function's regress verdict depends on (phase 0, C7): its source; the
    headers it includes, transitively; the core gate version (gp4re gate modules, config, runtime,
    shared spec ranges); the source slices of the import/COM models reachable through its import
    graph or com= inputs; the layouts its spec names, transitively; its own entries in the
    per-address spec files; its analysis rows (extent, edges, imports, globals, jump tables, region,
    and the starts inside its extent with their kind); the oracle's x87 control word; the replay
    sessions of its accepted verdict. Callees are not inputs: reconstructions call each other
    through original addresses. `regress --changed` re-verifies only functions whose fingerprint
    differs from the one recorded at their last regress."""
    c = _cache if _cache is not None else {}
    if "gate" not in c:
        c["gate"] = _gate_version(root)
        c["layouts"] = {p.stem: p for p in (root / "specs" / "layouts").glob("*.json")}
        c["specs"] = {}
        for name in _PER_ADDR_SPECS:
            f = root / "specs" / name
            c["specs"][name] = json.loads(f.read_text(encoding="utf-8")) if f.exists() else {}
        c["specs"]["coverage_waivers.tsv"] = _waiver_rows(root)   # per-address rows, like the JSON specs
        f = root / "specs" / "callee_models.json"
        c["callee_models"] = json.loads(f.read_text(encoding="utf-8")) if f.exists() else {}
        c["files"] = {}
    def read(p: Path) -> bytes:
        if p not in c["files"]:
            c["files"][p] = p.read_bytes() if p.exists() else b""
        return c["files"][p]
    data = src.read_bytes()
    h = hashlib.sha1(b"src\0" + data)
    h.update(b"gate\0" + c["gate"].encode())
    if "models" not in c:
        c["models"] = _model_cache(root, read)
    seen, todo = set(), _INCLUDE.findall(data.decode("utf-8", "replace"))
    while todo:                                       # headers, transitively
        inc = todo.pop()
        if inc in seen:
            continue
        seen.add(inc)
        body = read(root / "include" / inc)
        h.update(inc.encode() + b"\0" + body)
        todo += _INCLUDE.findall(body.decode("utf-8", "replace"))
    lay, todo = set(), [data]
    com_texts = [data.decode("utf-8", "replace")]
    while todo:                                       # layouts named by the spec, transitively
        text = todo.pop().decode("utf-8", "replace")
        words = set(_WORD.findall(text))
        for w in sorted(words & c["layouts"].keys() - lay):
            lay.add(w)
            body = read(c["layouts"][w])
            h.update(b"layout\0" + w.encode() + b"\0" + body)
            com_texts.append(body.decode("utf-8", "replace"))
            todo.append(body)
    reachable_imports = _import_reach(con, c).get(addr, frozenset())
    models = c["models"]
    stub_models = models["stubs"]
    for imp in sorted(reachable_imports):
        unit = stub_models.unit_for(imp)
        if unit is not None:
            h.update(b"model\0stub\0" + imp.encode() + b"\0" + unit.encode())
    com_ifaces = set(_COM_FILL.findall("\n".join(com_texts)))
    com_modules = set()
    for iface in sorted(com_ifaces):
        com_modules |= _com_modules_for_iface(iface, models["files"])
    for imp in reachable_imports:
        com_modules |= _com_modules_for_import(imp)
    if com_modules:
        h.update(b"model\0com-interfaces\0" + repr(sorted(com_ifaces)).encode())
        for name in sorted(com_modules):
            h.update(b"model\0com\0" + name.encode() + b"\0" + models["files"].get(name, "").encode())
        if stub_models.com_support:
            h.update(b"model\0com-stubs\0" + stub_models.com_support.encode())
    key = f"0x{addr:08x}"
    for name, d in c["specs"].items():
        if key in d:
            h.update(name.encode() + b"\0" + json.dumps(d[key], sort_keys=True).encode())
    named = _CALLEE_MODELS.search(data.decode("utf-8", "replace"))
    if named:                                         # the callee contracts its spec names, and its own overrides
        cm = c["callee_models"]
        used = {f"0x{int(x, 16):08x}": cm.get("callees", {}).get(f"0x{int(x, 16):08x}") for x in named[1].split("+")}
        h.update(b"callee-models\0" + json.dumps([used, cm.get("targets", {}).get(key)], sort_keys=True).encode())
    for sql in ("SELECT end_addr, size, kind, region, style, regs_in, flags_in, fpu_in, ret_pop, n_insn, invalid, "
                "indirect_calls, indirect_jumps FROM functions WHERE addr=?",
                # the starts inside its extent (phase 1): a start added, excluded or absorbed there
                # changes where the body stops even before tools/reextent.py rewrites the extent
                "SELECT s.addr, s.kind FROM functions s, functions f WHERE f.addr=? AND s.addr > f.addr "
                "AND s.addr < f.end_addr ORDER BY s.addr",
                "SELECT dst, kind FROM edges WHERE src=? ORDER BY dst, kind",
                "SELECT import FROM func_imports WHERE addr=? ORDER BY import",
                "SELECT gaddr FROM func_globals WHERE addr=? ORDER BY gaddr",
                "SELECT table_addr, n FROM jtables WHERE addr=? ORDER BY table_addr"):
        h.update(repr([tuple(r) for r in con.execute(sql, (addr,))]).encode())
    if "fpucw" not in c:
        c["fpucw"] = str(dbm.meta_get(con, "fpucw"))
    h.update(b"fpucw\0" + c["fpucw"].encode())
    from . import liveness
    h.update(b"liveness\0" + liveness.entry_key(addr).encode())
    for name in (accepted_replay(con, addr) or "").split("+"):
        if name:
            d = root / "build" / "captures" / name
            h.update(b"replay\0" + name.encode() + read(d / "session.json"))
    return h.hexdigest()[:16]


def regress_changed(con, addrs: list[int], root: Path = REPO) -> tuple[list[int], dict[int, str]]:
    """Of `addrs` (accepted functions), the ones to re-verify: no recorded regress, a recorded
    verdict that did not pass, or a dependency fingerprint that changed. Returns them and every
    function's current fingerprint."""
    cache, fps, out = {}, {}, []
    rec = {r[0]: (r[1], r[2]) for r in con.execute("SELECT addr, fp, overall FROM regress_fp")}
    for a in addrs:
        hits = accepted_source(root, a)
        fps[a] = dep_fingerprint(con, a, hits[0], root, cache) if len(hits) == 1 else ""
        old = rec.get(a)
        if not fps[a] or old is None or old[0] != fps[a] or old[1] not in ("pass", "pass-pending-runtime"):
            out.append(a)
    return out, fps


def record_regress(con, addr: int, fp: str, overall: str) -> None:
    """Remember the fingerprint a regress verdict was reached on (not ledger state)."""
    with dbm.tx(con):
        con.execute("INSERT OR REPLACE INTO regress_fp(addr, fp, overall, ts) VALUES(?,?,?,?)",
                    (addr, fp, overall, __import__("time").time()))


def code_sha(dll: Binary, impl: int) -> str:
    a = Analyzer(dll, log=lambda *x: None)
    f = a.explore(impl)
    h = hashlib.sha1()
    for va in sorted(f.insns):
        h.update(dll.read(va, f.insns[va].size))
    return h.hexdigest()[:16]


def skip_problems(con, addr: int, reason: str | None) -> list[str]:
    """A runtime-only exception needs an evidenced external API dependency."""
    if reason is None:
        return []
    api_name = r"(?:[A-Za-z_][A-Za-z0-9_@?$]*|#\d+)"
    match = re.fullmatch(rf"win32\s+({api_name}(?:\+{api_name})*)", reason)
    if not match:
        return ["emu skip requires 'win32 <Api>[+<Api>...]' and an evidenced import dependency for each"]
    missing = {a.lower(): a for a in match.group(1).split("+")}
    seen, pending = set(), [addr]
    while pending and missing:
        current = pending.pop()
        if current in seen:
            continue
        seen.add(current)
        for name in (r[0] for r in con.execute("SELECT import FROM func_imports WHERE addr=?", (current,))):
            missing.pop(name.rsplit("!", 1)[-1].lower(), None)
        pending.extend(r[0] for r in con.execute("SELECT dst FROM edges WHERE src=?", (current,)))
    return [f"emu skip names {a}, but the original's call graph has no matching import" for a in missing.values()]


def run(addr: int, candidate: Path | None = None, root: Path = REPO, agent: str = "lead",
        cases: int | None = None, original_only: bool = False, replay: str = "") -> dict:   # [capture-replay patch]
    """original_only (gp4re work probe): build the candidate for its spec, then run only the
    original - no shape audit, no reconstruction run."""
    con = dbm.connect()
    gates: list[dict] = []
    if candidate is not None:
        probs = lint_candidate(addr, candidate) + lint_coverage_waivers()
        if not original_only:                        # readability: new accepts only (AGENTS.md rule 3)
            from . import readability
            probs += readability.check(con, addr, candidate.read_text(errors="replace"))
        source = candidate
        replay = effective_replay(replay, auto_replay(addr, root))   # captured/derived states count
    else:
        hits = accepted_source(root, addr)
        probs = [] if len(hits) == 1 else [f"expected one source src/gp4/<track>/{addr:08x}.cpp, found {len(hits)}"]
        if len(hits) == 1:
            probs += lint_candidate(addr, hits[0])
        probs += lint_coverage_waivers()
        source = hits[0] if hits else None
        replay = effective_replay(replay, accepted_replay(con, addr))   # the accepted verdict's sessions too
    lint_gate = {"gate": "lint", "status": "fail" if probs else "pass", "problems": probs}
    if source is not None:
        hints = tail_call_hints(addr, source.read_text(errors="replace"))
        if hints:
            lint_gate["warnings"] = hints
    gates.append(lint_gate)
    if probs:
        return _summary(addr, gates)
    out_dir = build_dir() / "try" / re.sub(r"[^\w.-]", "_", agent) / f"{addr:08x}.{os.getpid()}"
    try:
        b = msvc.build_recon(files=runtime_sources(root) + [source], root=root, out_dir=out_dir)
        if b["status"] != "pass" and b.get("file") == "<link>":
            # the source names another reconstruction's symbol: link the whole set (slow path)
            b = msvc.build_recon(files=accepted_sources(root, addr) + [source], root=root, out_dir=out_dir)
        gates.append(b)
        if b["status"] != "pass":
            return _summary(addr, gates)
        dll = Binary.load(b["dll"])                 # read into memory: the files can go
    finally:
        shutil.rmtree(out_dir, ignore_errors=True)
    return check(con, addr, dll, gates, source, root=root, cases=cases, original_only=original_only,
                 replay=replay)   # [capture-replay patch]


def full_link(root: Path, addr: int, source: Path, agent: str) -> dict:
    """The whole set links with this source in it (tries link only the runtime and the candidate)."""
    out_dir = build_dir() / "try" / re.sub(r"[^\w.-]", "_", agent) / f"{addr:08x}.{os.getpid()}.full"
    try:
        return msvc.build_recon(files=accepted_sources(root, addr) + [source], root=root, out_dir=out_dir)
    finally:
        shutil.rmtree(out_dir, ignore_errors=True)


def check(con, addr: int, dll: Binary, gates: list[dict], source: Path, root: Path = REPO,
          cases: int | None = None, original_only: bool = False, registry=None,
          function_starts: set[int] | None = None, replay: str = "") -> dict:   # [capture-replay patch]
    """The gates after the build, on a built DLL (one candidate's, or regress's whole set)."""
    from .config import oracle
    fpucw = dbm.meta_get(con, "fpucw") or oracle("fpu_cw")   # explicit override, else config
    src_file = msvc._rel(source, root)
    registry = registry if registry is not None else emu.read_registry(dll)
    rec = next((r for r in registry if r.addr == addr), None)
    if rec is None:
        gates.append({"gate": "registry", "status": "fail",
                      "problems": ["GP4_IMPL record not found in the built DLL"]})
        return _summary(addr, gates)
    try:
        spec = parse(rec.spec)
    except SpecError as e:
        gates.append({"gate": "spec", "status": "fail", "problems": [f"spec {rec.spec!r}: {e}"]})
        return _summary(addr, gates)
    gp4 = gp4_binary()
    probs = skip_problems(con, addr, spec.emu_skip)
    if probs:
        gates.append({"gate": "spec", "status": "fail", "problems": probs})
        return _summary(addr, gates)
    if not original_only:
        gates.append(shape.audit(con, gp4, dll, rec, registry))
    globals_info = [r[0] for r in con.execute("SELECT gaddr FROM func_globals WHERE addr=?", (addr,))]
    if function_starts is None:
        function_starts = {r[0] for r in con.execute("SELECT addr FROM functions WHERE kind!='data'")}
    replay_spec = effective_replay(replay, _REPLAY_OVERRIDE, spec.replay)   # [capture-replay patch]
    if replay_spec and cases == 0 and not original_only:
        from . import capture as _cap
        _sessions = _cap.resolve_sessions(replay_spec, root)
        gates.append(_cap.replay_only_gate(gp4, dll, rec, spec, _sessions, fpucw=fpucw,
                                           function_starts=function_starts))
    elif replay_spec and cases == 0:                 # work probe --cases 0 --replay S: the real states only
        from . import capture as _cap
        _sessions = _cap.resolve_sessions(replay_spec, root)
        _rep = _cap.replay_differential(gp4, dll, rec, spec, _sessions, fpucw=fpucw,
                                        function_starts=function_starts, probe=True)
        gates.append({"gate": "emu", "status": "probe", "cases": 0, "passed": 0, "invalid": 0,
                      **{k: _rep.get(k) for k in ("replay_cases", "replay_passed", "replay_invalid", "replay_reasons",
                                                  "replay_real", "replay_extra")},
                      "replay_coverage": _rep.get("coverage")})
    else:
        _emu_gate = emu.differential(
            gp4, dll, rec, spec, fpucw=fpucw, globals_info=globals_info,
            cases=cases if cases is not None else max(spec.cases, oracle("cases")),
            function_starts=function_starts, original_only=original_only,
        )
        if replay_spec:
            from . import capture as _cap
            _sessions = _cap.resolve_sessions(replay_spec, root)
            if original_only:
                _rep = _cap.replay_differential(gp4, dll, rec, spec, _sessions, fpucw=fpucw,
                                                function_starts=function_starts, probe=True)
                for _k in ("replay_cases", "replay_passed", "replay_invalid", "replay_reasons"):
                    _emu_gate[_k] = _rep[_k]
                _emu_gate["replay_coverage"] = _rep.get("coverage")
            elif _emu_gate.get("status") != "fail":
                _emu_gate = _cap.fold_into_gate(_emu_gate, gp4, dll, rec, spec, _sessions,
                                                fpucw=fpucw, function_starts=function_starts)
        gates.append(_emu_gate)
    ob = emu.obligation_entry(addr)
    if ob:
        for g in gates:
            if g["gate"] == "emu":
                g["obligations"] = {"label": ob.get("label", "mode"), "blocks": len(ob.get("blocks", [])),
                                    "branches": len(ob.get("branches", []))}
    waivers = emu.coverage_waivers(addr)
    if waivers:
        for g in gates:
            if g["gate"] == "emu":
                g["waivers"] = [f"{emu.waiver_label(w)} ({w['kind']}, evidence at {w['faulting_address']:#x}; "
                                f"{w['by']} {w['date']})" for w in waivers]
    out = _summary(addr, gates)
    if replay_spec:
        out["replay"] = replay_spec
    out.update(name=rec.name, spec=rec.spec, source_file=src_file, code_sha=code_sha(dll, rec.impl),
               field_macros=len(re.findall(r"GP4_FIELD\(", source.read_text())))
    return out


# ---------------------------------------------------------------- regress: one build, many processes
_R: dict = {}


def accepted_replay(con, addr: int) -> str:
    """The replay sessions an accepted function's verdict ran on (ledger best), so regress and a
    re-verify of the accepted source repeat the same gates."""
    r = con.execute("SELECT best FROM ledger WHERE addr=?", (addr,)).fetchone()
    try:
        return (json.loads(r[0] or "{}") or {}).get("replay", "") if r else ""
    except ValueError:
        return ""


def _regress_init(dll_path: str, cases: int | None) -> None:
    dll = Binary.load(dll_path)
    con = dbm.connect()
    _R.update(con=con, dll=dll, registry=emu.read_registry(dll), cases=cases,
              starts={r[0] for r in con.execute("SELECT addr FROM functions WHERE kind!='data'")})


def _regress_one(addr: int) -> tuple[int, dict]:
    try:
        hits = accepted_source(REPO, addr)
        if len(hits) != 1:
            return addr, _summary(addr, [{"gate": "lint", "status": "fail",
                                          "problems": [f"expected one source, found {len(hits)}"]}])
        probs = lint_candidate(addr, hits[0]) + lint_coverage_waivers()
        gates = [{"gate": "lint", "status": "fail" if probs else "pass", "problems": probs}]
        if probs:
            return addr, _summary(addr, gates)
        gates.append({"gate": "build", "status": "pass", "shared": True})
        return addr, check(_R["con"], addr, _R["dll"], gates, hits[0], cases=_R["cases"],
                           registry=_R["registry"], function_starts=_R["starts"], replay=accepted_replay(_R["con"], addr))
    except Exception as e:   # one broken function must not stop the sweep
        return addr, {"addr": f"0x{addr:08x}", "overall": "error", "failed": ["error"], "gates": [],
                      "why": f"{type(e).__name__}: {e}"}
    finally:
        # emu.Machine and its Unicorn instance reference each other (bound-method hooks), so each
        # function's machine - every mapped region plus its pristine copies - is freed only by the
        # cyclic collector. Without this a worker grew ~60 MB per function to 1.3 GB between
        # collections (docs/HANDOFF.md, "Regress memory").
        import gc
        gc.collect()


def regress(addrs: list[int], cases: int | None, jobs: int, maxtasks: int | None = None,
            chunksize: int = 4):
    """Yield (addr, result) for each accepted function: the whole set is built and linked once,
    then the gates run in a process pool. `maxtasks`: replace each worker process after that many
    functions (multiprocessing's maxtasksperchild), which returns whatever it has accumulated.
    Each run links into its own build/regress/<pid>-<time>/ (removed when the run completes), so
    concurrent regress runs (nightly, a lead `regress --changed`) never overwrite each other's DLL."""
    import multiprocessing
    import os
    import shutil
    import time
    from . import liveness
    liveness.ensure()      # once, here: the pool's workers only read analysis/liveness.json
    run_dir = build_dir() / "regress" / f"{os.getpid()}-{int(time.time())}"
    b = msvc.build_recon(files=msvc.sources(REPO), out_dir=run_dir)
    if b["status"] != "pass":
        raise RuntimeError(f"whole-set build failed: {b.get('file')}: {b.get('log', '')[-1500:]}")
    with multiprocessing.get_context("spawn").Pool(jobs, initializer=_regress_init,
                                                   initargs=(b["dll"], cases),
                                                   maxtasksperchild=maxtasks) as pool:
        yield from pool.imap_unordered(_regress_one, addrs, chunksize=chunksize)
    shutil.rmtree(run_dir, ignore_errors=True)   # only on a completed run; a failed one is kept


def _summary(addr: int, gates: list[dict]) -> dict:
    by = {g["gate"]: g for g in gates}
    failed = [g["gate"] for g in gates if g["status"] == "fail"]
    if by.get("emu", {}).get("status") == "probe" and not failed:
        overall = "probe"
    elif failed:
        overall = "fail"
    else:
        e, sh = by.get("emu", {}), by.get("shape", {})
        if e.get("status") == "pass":
            overall = "pass"
        elif e.get("status") in ("skipped", "inconclusive") and sh.get("tier") in ("A", "T") \
                and (e.get("status") == "skipped" or _all_external(e)):
            overall = "pass-pending-runtime"
        else:
            overall = "fail"
            failed.append("emu-inconclusive")
    return {"addr": f"0x{addr:08x}", "overall": overall, "failed": failed, "gates": gates}


PENDING_MIN_BLOCKS = 0.5        # of the target's blocks, for a pending verdict without an explicit emu=skip


def _all_external(e: dict) -> bool:
    reasons = e.get("invalid_reasons", {})
    if not reasons or not all(k.startswith("external") for k in reasons):
        return False
    from .stubs import STUBS as _STUB_TABLE
    modelled = {s.lower() for s in _STUB_TABLE}
    for k in reasons:
        sym = k.split("external:", 1)[-1].strip().split(" (", 1)[0].strip()
        if sym.lower() in modelled:
            return False          # external at a modelled import means the model itself broke a case
    cov = e.get("coverage") or {}
    if e.get("reason") == "insufficient target-body coverage" and not e.get("replay_passed") \
            and cov.get("blocks_hit", 0) < PENDING_MIN_BLOCKS * max(1, cov.get("blocks_total", 0)):
        return False              # little of the body ran: pending-runtime would attest to next to nothing
    return True
