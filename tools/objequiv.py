"""Object equivalence for behaviour-neutral source edits (renames, phase 6 type substitutions).

Lives in tools/, not gp4re/: a new gp4re module would join the core gate hash
(verify.dep_fingerprint) and turn the next nightly into a full regress, though no gate uses it.

A source edit that only renames identifiers or adds comments leaves the compiled object the same,
apart from symbol names and the GP4_IMPL record's name string. When that holds, the accepted verdict
of the old source is a verdict about the new one too, and re-running every gate (29 min for the
step 3 pilot, most of it replaying real states) proves nothing new. `tools/equiv_accept.py` uses this
to commit such edits with one whole-set link per batch; the nightly `regress --changed` then
re-verifies every changed source as usual (their fingerprints changed), so the gates still run, at
night, with lane B paused anyway.

The comparison (after tools/laptop_phase6_verify.py, which showed it on the 143 phase 6 files):
every non-debug section must match by name, flags and raw bytes, and every relocation by offset,
type and target symbol. The only differences allowed:
- a relocation target whose symbol name differs by a listed rename (old -> new, also inside
  C++-mangled names);
- a string-literal section whose whole content is a renamed function's name (the `#fn` string of
  `GP4_IMPL`). A longer string that merely contains the name is NOT forgiven, so a debug string
  that changed with a rename falls back to the full gates.
"""
from __future__ import annotations

import hashlib
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from gp4re import msvc  # noqa: E402

_SKIP_SECTIONS = (".debug", ".drectve", ".chks64")   # .chks64: a checksum of the rest


def coff(data: bytes) -> dict:
    """Sections (name, flags, raw bytes, relocations as (offset, target symbol, type)) of a COFF object."""
    _machine, nsec, _ts, symptr, nsym, opt, _ch = struct.unpack_from("<HHIIIHH", data, 0)
    strtab = symptr + 18 * nsym

    def strz(off: int) -> str:
        return data[off:data.index(b"\0", off)].decode("latin1")

    syms, i = {}, 0
    while i < nsym:
        e = data[symptr + 18 * i:symptr + 18 * i + 18]
        if e[:4] == b"\0\0\0\0":
            syms[i] = strz(strtab + struct.unpack_from("<I", e, 4)[0])
        else:
            syms[i] = e[:8].rstrip(b"\0").decode("latin1")
        i += 1 + e[17]
    secs = []
    for k in range(nsec):
        h = data[20 + opt + 40 * k:20 + opt + 40 * (k + 1)]
        nm = h[:8].rstrip(b"\0").decode("latin1")
        if nm.startswith("/"):
            nm = strz(strtab + int(nm[1:]))
        size, rawp, relp, _ln, nrel, _nln, flags = struct.unpack_from("<IIIIHHI", h, 16)
        if nm.startswith(_SKIP_SECTIONS):
            continue
        raw = data[rawp:rawp + size] if rawp else b""
        rel = [struct.unpack_from("<IIH", data, relp + 10 * j) for j in range(nrel)]
        secs.append({"name": nm, "flags": flags, "raw": raw,
                     "rel": [(o, syms.get(s, f"#{s}"), t) for o, s, t in rel]})
    return {"secs": secs}


def _rename_sym(name: str, renames: list[tuple[str, str]]) -> str:
    for old, new in renames:
        name = name.replace(old, new)
    return name


def _lit(name: str) -> str:
    # a string literal's symbol carries a hash of its text; the text is compared with the section bytes
    return "??_C@<string>" if name.startswith("??_C@") else name


def difference(old: dict, new: dict, renames: list[tuple[str, str]],
               impl_names: list[tuple[str, str]] = ()) -> str | None:
    """None when `new` is `old` with only the allowed renames; else the first difference.

    renames: (old, new) identifier pairs allowed in relocation target names.
    impl_names: (old, new) GP4_IMPL function-name pairs whose `#fn` string section may differ.
    """
    if len(old["secs"]) != len(new["secs"]):
        return f"{len(old['secs'])} vs {len(new['secs'])} sections"
    name_strings = {o.encode("latin1") + b"\0": n.encode("latin1") + b"\0" for o, n in impl_names}
    for s, t in zip(old["secs"], new["secs"]):
        if s["name"] != t["name"] or s["flags"] != t["flags"]:
            return f"section {s['name']} vs {t['name']}"
        raw = name_strings.get(s["raw"], s["raw"])
        if raw != t["raw"]:
            return f"section {s['name']}: bytes differ ({len(s['raw'])} vs {len(t['raw'])})"
        a = [(o, _lit(_rename_sym(n, renames)), ty) for o, n, ty in s["rel"]]
        b = [(o, _lit(n), ty) for o, n, ty in t["rel"]]
        if a != b:
            return f"section {s['name']}: relocations differ"
    return None


class ObjectCache:
    """Compile through msvc's content-keyed cache (build/obj), the same keys build_recon uses, so a
    later whole-set link of the new sources finds their objects already built."""

    def __init__(self, root: Path = msvc.REPO):
        self.root = root
        self.inc = root / "include"
        self.deps = msvc._IncludeDeps(self.inc)
        self.env = None
        self.obj_dir = msvc.build_dir() / "obj"
        self.obj_dir.mkdir(parents=True, exist_ok=True)

    def key(self, src: Path) -> Path:
        data = src.read_bytes()
        key = hashlib.sha1(data + self.deps.material(src, data) + " ".join(msvc.CFLAGS).encode()).hexdigest()[:16]
        return self.obj_dir / f"{src.stem}.{key}.obj"

    def object(self, src: Path) -> tuple[Path | None, str]:
        obj = self.key(src)
        if obj.exists():
            return obj, ""
        if self.env is None:
            self.env = msvc.msvc_env()
        _src, rc, out = msvc._compile_one(src, obj, self.env, self.root, self.inc)
        return (obj if rc == 0 and obj.exists() else None), out
