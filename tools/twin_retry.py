"""Lead helper: try accepted twins on functions still to do, before any model is spent.

    python tools/twin_retry.py                 # dry run: list what it would try
    python tools/twin_retry.py --try           # write candidates, try them, accept passes
    python tools/twin_retry.py --try --limit 50 --addr 0x51edf9

A "twin" is a function whose code is identical to another's modulo absolute and relative
addresses (same `norm_hash` in the ledger; see gp4re/analyze.py). For each todo or deferred
function with an accepted twin, this script:

1. walks both bodies side by side and builds an address map (twin address -> this function's
   address) from call/jump targets and from every 4-byte image address that differs;
2. refuses the pair if anything other than addresses differs, or if one twin address maps to
   two different addresses (the map would be ambiguous);
3. copies the twin's accepted source, rewrites every hex literal found in the map (keeping its
   digit count and case), renames a FUN_<twin> identifier to FUN_<addr> and writes
   build/scratch/<addr>/vN.cpp, with a first line `// twin_retry: gates <fingerprint>` (the
   wave-freeze gates digest, tools/wave_freeze.py): `work try` refuses a source byte-identical to
   an earlier attempt, so the stamp lets the same copy be tried again after a gate change while a
   copy under unchanged gates stays identical (and is refused, as it should be);
4. with --try: claims the function as agent `twin`, runs `work try --accept`, and releases the
   claim if it does not pass, so a model tier can pick it up.

Evidence-backed names are NOT copied (names need evidence for this address): a named twin's
identifier becomes FUN_<addr>. Layouts in the spec are kept as they are; when a layout is keyed
to the twin's globals the emu gate will say so, and the function goes on to a model tier.

The verifier decides, as always: this script only saves a model writing a file a script can
write. Lead only (it claims functions and runs work try as agent `twin`).
"""
from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

AGENT = "twin"
HEX = re.compile(r"\b0[xX]([0-9a-fA-F]+)\b")
IMPL = re.compile(r"GP4_IMPL\(\s*0[xX]([0-9a-fA-F]+)\s*,\s*([A-Za-z_]\w*)")
BRANCH = ("call", "jmp")
STAMP = re.compile(r"^// twin_retry: gates \S*[ \t]*\r?\n", re.M)


class TwinError(Exception):
    """The pair cannot be mapped safely; the function is left for a model tier."""


def _add(amap: dict[int, int], a: int, b: int) -> None:
    if amap.get(a, b) != b:
        raise TwinError(f"ambiguous: {a:#010x} maps to both {amap[a]:#010x} and {b:#010x}")
    amap[a] = b


def address_map(binary, md, twin: int, target: int, size: int) -> dict[int, int]:
    """Map every address the twin's body refers to onto the target's equivalent.

    `binary` needs read(va, n) and in_image(va); `md` is a capstone Cs (x86, 32-bit).
    """
    raw_t, raw_g = binary.read(twin, size), binary.read(target, size)
    ins_t = list(md.disasm(raw_t, twin))
    ins_g = list(md.disasm(raw_g, target))
    if len(ins_t) != len(ins_g) or sum(i.size for i in ins_t) != size:
        raise TwinError("bodies do not decode to the same instruction stream")
    amap: dict[int, int] = {}
    _add(amap, twin, target)
    for it, ig in zip(ins_t, ins_g):
        if it.mnemonic != ig.mnemonic or it.size != ig.size:
            raise TwinError(f"instruction differs at +{it.address - twin:#x}: {it.mnemonic} vs {ig.mnemonic}")
        bt, bg = bytearray(it.bytes), bytearray(ig.bytes)
        is_branch = it.mnemonic in BRANCH or it.mnemonic.startswith("j")
        if is_branch and it.op_str.startswith("0x") and ig.op_str.startswith("0x"):
            dt, dg = int(it.op_str, 16), int(ig.op_str, 16)
            inside_t, inside_g = twin <= dt < twin + size, target <= dg < target + size
            if inside_t != inside_g or (inside_t and dt - twin != dg - target):
                raise TwinError(f"internal branch differs at +{it.address - twin:#x}")
            _add(amap, dt, dg)
            if it.size >= 5:                      # rel32 displacement: compared as targets above
                bt[-4:] = bg[-4:] = b"\0\0\0\0"
            elif bt[:-1] == bg[:-1]:              # rel8: only the displacement may differ
                bt[-1:] = bg[-1:] = b"\0"
        k = 0
        while k + 4 <= len(bt):
            vt = int.from_bytes(bt[k:k + 4], "little")
            vg = int.from_bytes(bg[k:k + 4], "little")
            if vt != vg and binary.in_image(vt) and binary.in_image(vg):
                _add(amap, vt, vg)
                bt[k:k + 4] = bg[k:k + 4] = b"\0\0\0\0"
                k += 4
            else:
                k += 1
        if bt != bg:
            raise TwinError(f"non-address bytes differ at +{it.address - twin:#x} ({it.mnemonic} {it.op_str})")
    return amap


def rewrite_source(src: str, amap: dict[int, int], twin: int, target: int) -> tuple[str, list[str]]:
    """Rewrite a twin's accepted source for the target. Returns (source, warnings)."""
    warnings: list[str] = []

    def sub(m: re.Match) -> str:
        digits = m.group(1)
        v = int(digits, 16)
        if v not in amap or amap[v] == v:
            return m.group(0)
        new = f"{amap[v]:0{len(digits)}x}"
        if digits.isupper():
            new = new.upper()
        return m.group(0)[:2] + new

    out = HEX.sub(sub, src)
    m = IMPL.search(out)
    if not m or int(m.group(1), 16) != target:
        raise TwinError("GP4_IMPL address was not rewritten to the target")
    name = m.group(2)
    if name != f"FUN_{target:08x}":
        if not name.startswith("FUN_"):
            warnings.append(f"named twin ({name}): renamed to FUN_{target:08x}, names need evidence")
        out = re.sub(rf"\b{re.escape(name)}\b", f"FUN_{target:08x}", out)
    if re.search(r"layout=", out):
        warnings.append("spec uses a layout made for the twin; the emu gate decides if it fits")
    return out, warnings


def stamp_gates(src: str, gates: str) -> str:
    """Put `// twin_retry: gates <gates>` on the first line, dropping any stamp the twin's own
    source carried (a twin accepted from a twin copy) so stamps never pile up."""
    return f"// twin_retry: gates {gates}\n" + STAMP.sub("", src)


def gates_fingerprint() -> str:
    """The gates digest tools/wave_freeze.py prints (`gates 055ecfae6631`)."""
    import importlib.util
    spec = importlib.util.spec_from_file_location("wave_freeze", ROOT / "tools" / "wave_freeze.py")
    wf = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(wf)
    return wf.gates_fingerprint()


def gp4re(*args: str) -> str:
    env = dict(os.environ, GP4RE_AGENT=AGENT)
    r = subprocess.run([sys.executable, "-m", "gp4re", *args], capture_output=True, text=True,
                       env=env, cwd=ROOT, timeout=4000)
    return r.stdout + r.stderr


def parse_verdict(text: str) -> str:
    """One line for a failed `work try` (brief output): the first failing gate with its reason, e.g.
    "emu: FAIL at case 0 inputs={} | mem 0x20000140: original 01 vs reconstruction 8e".
    Falls back to REFUSED/ERROR/BUILD FAILED lines, the VERDICT line, then the last output line."""
    lines = [l.rstrip() for l in text.splitlines() if l.strip()]
    for i, l in enumerate(lines):
        m = re.match(r"^(shape|emu|lint|build|\w+)\s+(FAIL|ERROR|SKIPPED|REFUSED)\b\s*(.*)$", l)
        if m and not l.startswith(("VERDICT", "ATTEMPT")):
            detail = m.group(3)
            nxt = lines[i + 1].strip() if i + 1 < len(lines) and lines[i + 1].startswith("      ") else ""
            out = f"{m.group(1)}: {m.group(2)} {detail}" + (f" | {nxt}" if nxt else "")
            return out.strip()[:240]
    for l in lines:
        if re.match(r"^(REFUSED|ERROR|BUILD FAILED|NOT ACCEPTED)", l):
            return l.strip()[:240]
    v = next((l for l in lines if l.startswith("VERDICT")), None)
    if v:
        return v.strip()[:240]
    return ("no verdict; last line: " + lines[-1].strip()[:160]) if lines else "no output"


def existing_source(addr: int, root: Path = ROOT) -> Path | None:
    """An accepted-style source already in src/ for this address (either track), if any.

    Such a file can exist while the ledger says todo (a source upstream added after its last
    ledger export); the twin's copy must never replace it.
    """
    name = f"{addr:08x}.cpp"
    for track in ("asm", "c"):
        p = root / "src" / "gp4" / track / name[:4] / name
        if p.exists():
            return p
    return None


def claimed(out: str, addr: int) -> bool:
    """True when `work claim --addr` printed a JSON line that claims exactly this address."""
    for line in out.splitlines():
        try:
            j = json.loads(line)
        except ValueError:
            continue
        if isinstance(j, dict) and not j.get("empty", True):
            return any(int(c["addr"], 16) == addr for c in j.get("claimed", []))
    return False


def next_scratch(addr: int) -> Path:
    d = ROOT / "build" / "scratch" / f"{addr:08x}"
    d.mkdir(parents=True, exist_ok=True)
    nums = [int(m.group(1)) for p in d.glob("v*.cpp") if (m := re.match(r"v(\d+)\.cpp$", p.name))]
    return d / f"v{max(nums, default=0) + 1}.cpp"


def candidates(con, only: int | None):
    """(target, twin, size, twin_src) for every todo/deferred function with an accepted twin."""
    q = """
        SELECT g.addr AS target, t.addr AS twin, g.size AS size, lt.src AS src
        FROM functions g
        JOIN ledger lg ON lg.addr = g.addr AND lg.state IN ('todo', 'deferred')
        JOIN functions t ON t.norm_hash = g.norm_hash AND t.addr != g.addr AND t.size = g.size
        JOIN ledger lt ON lt.addr = t.addr AND lt.state = 'accepted' AND lt.src IS NOT NULL
        WHERE g.norm_hash IS NOT NULL
    """
    args: tuple = ()
    if only is not None:
        q += " AND g.addr = ?"
        args = (only,)
    seen: set[int] = set()
    for r in con.execute(q + " ORDER BY g.addr, t.addr", args):
        if r["target"] in seen:           # one twin per target: the lowest-addressed accepted one
            continue
        seen.add(r["target"])
        yield r["target"], r["twin"], r["size"], r["src"]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--try", dest="do_try", action="store_true", help="write, try and accept (default: dry run)")
    ap.add_argument("--limit", type=int, help="stop after this many candidates")
    ap.add_argument("--addr", help="only this function")
    ap.add_argument("--cap", type=int, default=99)
    a = ap.parse_args()

    from capstone import CS_ARCH_X86, CS_MODE_32, Cs
    from gp4re import db
    from gp4re.verify import gp4_binary

    binary, md, con = gp4_binary(), Cs(CS_ARCH_X86, CS_MODE_32), db.connect()
    summary = {"agent": AGENT, "accepted": [], "not_passed": [], "skipped": [], "warnings": {}}
    only = int(a.addr, 16) if a.addr else None
    gates = gates_fingerprint()
    summary["gates"] = gates
    for n, (target, twin, size, src_rel) in enumerate(candidates(con, only)):
        if a.limit is not None and n >= a.limit:
            break
        tag = f"{target:#010x} <- twin {twin:#010x}"
        have = existing_source(target)
        if have is not None:
            why = f"already has a source ({have.relative_to(ROOT)}); verify that instead"
            print(f"{tag}: SKIP {why}", flush=True)
            summary["skipped"].append({"addr": f"{target:#010x}", "why": why})
            continue
        try:
            amap = address_map(binary, md, twin, target, size)
            src, warns = rewrite_source((ROOT / src_rel).read_text(), amap, twin, target)
        except (TwinError, OSError) as e:
            print(f"{tag}: SKIP {e}", flush=True)
            summary["skipped"].append({"addr": f"{target:#010x}", "why": str(e)})
            continue
        if warns:
            summary["warnings"][f"{target:#010x}"] = warns
        if not a.do_try:
            print(f"{tag}: would try ({len(amap)} addresses mapped){'; ' + '; '.join(warns) if warns else ''}")
            continue
        out = next_scratch(target)
        out.write_text(stamp_gates(src, gates))
        rel = str(out.relative_to(ROOT))
        if not claimed(gp4re("work", "claim", "--addr", f"{target:#x}"), target):
            print(f"{tag}: SKIP could not claim (another agent holds it?)", flush=True)
            summary["skipped"].append({"addr": f"{target:#010x}", "why": "claim failed"})
            continue
        t = gp4re("work", "try", f"{target:#x}", rel, "--cap", str(a.cap), "--accept")
        acc = re.search(r"^ACCEPTED \S+ -> \S+ \(([\w-]+)\)", t, re.M)
        if acc:
            state = "ACCEPTED-RUNTIME" if acc.group(1) == "accepted-runtime" else "ACCEPTED"
            print(f"{tag}: {state}", flush=True)
            summary["accepted"].append(f"{target:#010x}")
        else:
            verdict = parse_verdict(t)
            gp4re("work", "release", f"{target:#x}", "--note", f"twin {twin:#x} did not pass: {verdict}")
            print(f"{tag}: not passed ({verdict})", flush=True)
            summary["not_passed"].append({"addr": f"{target:#010x}", "why": verdict})
    print(json.dumps(summary))
    return 0


if __name__ == "__main__":
    sys.exit(main())
