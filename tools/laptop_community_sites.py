#!/usr/bin/env python3
"""docs/names/community-sites.tsv: every community patch, hook and offset site mapped into GP4.exe (read-only).

L6 (community mining, session 24). The sources are cloned or downloaded OUTSIDE the repo (default
~/gp4-community); nothing of them is copied here except the derived rows: address, the source's own label and
description (as naming evidence), the source URL and its licence.

Sources (each optional; a missing one is reported and skipped):
- `gp4ma-db`: the GP4 Memory Access offset database (Carl_gpgames et al.), a `;`-separated CSV whose `address`
  column is a FILE OFFSET into GP4.exe (checked: 0x243BA8 holds "FERRARI", the database's default for car
  slot 1); mapped to its address through the section table.
- `gp4pp`, `hirespitcrew`, `folder-extender`: every `0x00XXXXXX` literal in the C++ sources (Öggo87/GP4PP,
  Öggo87/HiResPitcrew, Carlgpgames/GP4-Folder-Extender). The label is the declared variable (`DWORD name =`),
  else the statement; the description is the line's own comment, else the nearest comment above it.

Each site gets: the section; for code, the containing function per progress/functions.tsv (the current export),
its state (progress/ledger.txt), its exported name (progress/symbols.txt) and the instruction that covers the
site (linear disassembly from the function start); for data, the number of functions that refer to the exact
address in the frozen ledger's func_globals, and the nearest referred-to base at or below it within 0x100.

    python tools/laptop_community_sites.py [--root ~/gp4-community]
"""
from __future__ import annotations

import argparse
import bisect
import csv
import pathlib
import re
import sqlite3
import subprocess
import sys

import capstone
import pefile

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from gp4re.binary import Binary  # noqa: E402
from gp4re.paths import find_exe  # noqa: E402
from laptop_freshness import FROZEN, functions_now, states_now, last_commit  # noqa: E402

OUT = ROOT / "docs" / "names" / "community-sites.tsv"
SYMBOLS = ROOT / "progress" / "symbols.txt"
COLS = ["source", "site", "file_off", "section", "role", "func", "func_end", "func_state", "func_name",
        "insn", "refs", "label", "description", "author", "ref", "licence"]

GP4MA_URL = "https://www.mediafire.com/file/slxwgvz0u409duj/gp4_offset_database_241224.csv/file"
GP4MA_HOME = "https://github.com/Carlgpgames/GP4-Memory-Access-Public"
REPOS = {  # source -> (dir under --root, GitHub URL, licence)
    "gp4pp": ("GP4PP", "https://github.com/Oggo87/GP4PP", "MIT"),
    "hirespitcrew": ("HiResPitcrew", "https://github.com/Oggo87/HiResPitcrew", "MIT"),
    "folder-extender": ("GP4-Folder-Extender", "https://github.com/Carlgpgames/GP4-Folder-Extender", "none stated"),
}
ADDR = re.compile(r"\b0x(00[4-9a-bA-B][0-9A-Fa-f]{5})\b")
DECL = re.compile(r"\b(?:DWORD|int|BYTE|LPVOID|void\s*\*)\s+([A-Za-z_]\w*)(?:\[\])?\s*=")
COMMENT = re.compile(r"//\s*(.*)$")


def clean(s: str) -> str:
    return re.sub(r"\s+", " ", s.replace("\t", " ")).strip()


def git_head(path: pathlib.Path) -> str:
    r = subprocess.run(["git", "-C", str(path), "rev-parse", "--short", "HEAD"], capture_output=True, text=True)
    return r.stdout.strip() or "?"


def gp4ma_rows(csv_path: pathlib.Path, b: Binary):
    """(va or None, file_off, label, description, author, ref) per database row with an address."""
    with open(csv_path, encoding="latin-1", newline="") as fh:
        rows = list(csv.DictReader(fh, delimiter=";"))
    pe = pefile.PE(str(b.path), fast_load=True)
    out = []
    for i, r in enumerate(rows, 2):  # line 1 is the header
        a = (r.get("address") or "").strip()
        if not a:
            continue
        off = int(a, 16)
        va = None
        for s in pe.sections:
            if s.PointerToRawData <= off < s.PointerToRawData + s.SizeOfRawData:
                va = pe.OPTIONAL_HEADER.ImageBase + s.VirtualAddress + (off - s.PointerToRawData)
        desc = clean(r["description"])
        meta = [f"format {r['format']}" if r["format"] else "", f"value {clean(r['valueinhex'])}" if r["valueinhex"] else "",
                f"{r['category']}/{r['subcategory']}".strip("/")]
        out.append((va, off, clean(r["name"]), "; ".join(x for x in [desc] + meta if x), clean(r["author"]),
                    f"gp4 offset database_241224.csv line {i}, {GP4MA_URL}"))
    return out


def repo_rows(src_dir: pathlib.Path, url: str, head: str):
    out = []
    for path in sorted(src_dir.rglob("*")):
        if ".git" in path.parts or path.suffix.lower() not in (".cpp", ".h", ".hpp", ".c"):
            continue
        lines = path.read_text(encoding="latin-1").splitlines()
        for ln, line in enumerate(lines, 1):
            for m in ADDR.finditer(line):
                va = int(m.group(1), 16)
                code = line.split("//")[0]
                d = DECL.search(code)
                label = d.group(1) if d else (clean(code)[:80] or "(comment)")
                c = COMMENT.search(line)
                desc = clean(c.group(1)) if c else ""
                if not desc:
                    for back in range(ln - 2, max(ln - 8, -1), -1):
                        cm = COMMENT.search(lines[back].strip())
                        if lines[back].strip().startswith("//") and cm and clean(cm.group(1).strip("/")):
                            desc = clean(cm.group(1).strip("/"))
                            break
                rel = path.relative_to(src_dir)
                out.append((va, None, label, desc, "", f"{url}/blob/{head}/{rel}#L{ln}"))
    return out


# L6 mods (session 25): patch files from mods the owner downloaded to <root>/Mods (read in place, never copied).
MOD_LICENCE = {  # top folder under Mods -> licence text for the evidence
    "GP4-2026 Mod by fongu": "none stated (Readme.txt: 'free and not for sale'; _credits.txt: 'please ask and credit the authors')",
}
GP4MA_KEYS = ("name", "description", "author", "address", "format", "valueinhex")


def off_to_va(pe, off):
    for s in pe.sections:
        if s.PointerToRawData <= off < s.PointerToRawData + s.SizeOfRawData:
            return pe.OPTIONAL_HEADER.ImageBase + s.VirtualAddress + (off - s.PointerToRawData)
    return None


def ini_sections(text: str):
    """[(section, [(key, value, comment)])] for a Windows ini; `;` starts a comment."""
    out, cur = [], None
    for line in text.splitlines():
        t = line.strip()
        if not t or t.startswith(";"):
            continue
        if t.startswith("[") and "]" in t:
            cur = (t[1:t.index("]")].strip(), [])
            out.append(cur)
            continue
        if "=" in t and cur is not None:
            k, v = t.split("=", 1)
            v, _, c = v.partition(";")
            cur[1].append((k.strip(), v.strip(), clean(c)))
    return out


def csm_ini_rows(path, pe, ref):
    """A CSM patch ini: [V1.02] sections with OffsetN (file offset, `; comment`) and CodeN (bytes). Only the
    sections for 1.02 (this build) are taken; a file without version sections is taken as 1.02."""
    secs = ini_sections(path.read_text(encoding="latin-1"))
    vers = [s for s in secs if re.fullmatch(r"V\d\.\d\d", s[0], re.I)]
    take = [s for s in vers if s[0].upper() == "V1.02"] if vers else secs
    out = []
    for name, kv in take:
        d = {k.lower(): (v, c) for k, v, c in kv}
        for k, (v, c) in d.items():
            m = re.fullmatch(r"offset(\d+)", k)
            if not m or not v:
                continue
            off = int(v, 16)
            code = d.get(f"code{m.group(1)}", ("", ""))[0]
            out.append((off_to_va(pe, off), off, c or f"Offset{m.group(1)}", f"writes {code}" if code else "-", "",
                        f"{ref} [{name}] Offset{m.group(1)}"))
    return out


def cap_rows(path, pe, ref):
    """A CSM binary patch (.cap, magic CBIN): u32 count at 0xc, then count records of 0x90 bytes from 0x10:
    u16 game version (100 = 1.00, 102 = 1.02), u16 ?, the target name (`%GP4EXE`) in 0x80 bytes, u32 file
    offset, u32 data position, u32 length; the patch bytes follow the records. Only version 102 is taken."""
    d = path.read_bytes()
    if d[:4] != b"CBIN":
        return []
    n = int.from_bytes(d[12:16], "little")
    out = []
    for k in range(n):
        r = 0x10 + k * 0x90
        ver = int.from_bytes(d[r:r + 2], "little")
        tgt = d[r + 4:r + 0x84].split(b"\0")[0].decode("latin-1")
        off, pos, ln = (int.from_bytes(d[r + 0x84 + 4 * j:r + 0x88 + 4 * j], "little") for j in range(3))
        if ver != 102 or tgt != "%GP4EXE":
            continue
        out.append((off_to_va(pe, off), off, f"record {k}", f"writes {d[pos:pos + ln].hex(' ')}", "",
                    f"{ref} record {k} (version {ver}, {tgt})"))
    return out


def gp4ma_ini_rows(path, pe, ref):
    """A GP4 Memory Access target ini: [offsetN] sections with the database's keys; address is a file offset."""
    out = []
    for name, kv in ini_sections(path.read_text(encoding="latin-1")):
        d = {k.lower(): v for k, v, _ in kv}
        if not d.get("address"):
            continue
        off = int(d["address"], 16)
        meta = [f"format {d['format']}" if d.get("format") else "",
                f"value {clean(d['valueinhex'])}" if d.get("valueinhex") else ""]
        out.append((off_to_va(pe, off), off, clean(d.get("name", name)),
                    "; ".join(x for x in [clean(d.get("description", ""))] + meta if x) or "-",
                    clean(d.get("author", "")), f"{ref} [{name}]"))
    return out


def mod_rows(mods: pathlib.Path, b):
    """(source, licence, rows) per patch file under `mods`: CSM patch inis, .cap files and GP4 Memory Access
    target inis. The CSM version of a mod packed as .cuh (UHarc) is not readable here and is skipped."""
    pe = pefile.PE(str(b.path), fast_load=True)
    out = []
    for path in sorted(mods.rglob("*")):
        if not path.is_file() or path.suffix.lower() not in (".ini", ".cap"):
            continue
        rel = path.relative_to(mods)
        top = rel.parts[0]
        lic = MOD_LICENCE.get(top, "none stated")
        ref = f"Mods/{rel.as_posix()} (owner's download, not committed)"
        if path.suffix.lower() == ".cap":
            rows = cap_rows(path, pe, ref)
            kind = "csm-cap"
        else:
            text = path.read_text(encoding="latin-1")
            if re.search(r"^\s*Offset\d+\s*=", text, re.M | re.I):
                rows, kind = csm_ini_rows(path, pe, ref), "csm-ini"
            elif re.search(r"^\s*address\s*=\s*0x", text, re.M | re.I):
                rows, kind = gp4ma_ini_rows(path, pe, ref), "gp4ma-ini"
            else:
                continue
        if rows:
            out.append((f"mod-{kind}", lic, rows))
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--root", type=pathlib.Path, default=pathlib.Path.home() / "gp4-community")
    ap.add_argument("--mods", type=pathlib.Path, default=None,
                    help="the owner's mod downloads (default <root>/Mods), read in place")
    ap.add_argument("--gp4ma-csv", type=pathlib.Path, default=None,
                    help="the offset database CSV (default <root>/dl-offsetdb/offsetdb.csv)")
    a = ap.parse_args()
    b = Binary.load(find_exe())
    fn = functions_now()
    starts = sorted(fn)
    state = states_now()
    names = {}
    for ln in SYMBOLS.read_text().splitlines():
        p = ln.split()
        if len(p) >= 2 and p[0].startswith("0x"):
            names[int(p[0], 16)] = p[1]
    db = sqlite3.connect(f"file:{FROZEN}?immutable=1", uri=True)
    grefs: dict[int, set[int]] = {}
    for f, g in db.execute("select addr, gaddr from func_globals"):
        grefs.setdefault(g, set()).add(f)
    gkeys = sorted(grefs)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)

    def containing(va):
        i = bisect.bisect_right(starts, va) - 1
        if i >= 0 and va < fn[starts[i]][0]:
            return starts[i]
        return None

    def insn_at(f, va):
        end = fn[f][0]
        for ins in md.disasm(b.read(f, end - f), f):
            if ins.address <= va < ins.address + ins.size:
                tag = "" if ins.address == va else f" (byte +{va - ins.address} of the instruction at 0x{ins.address:08x})"
                return f"{ins.mnemonic} {ins.op_str}".strip() + tag
        return "not on the linear decode"

    sources = []
    csv_path = a.gp4ma_csv or a.root / "dl-offsetdb" / "offsetdb.csv"
    if csv_path.exists():
        sources.append(("gp4ma-db", "none stated (public download)", gp4ma_rows(csv_path, b)))
    else:
        print(f"skip gp4ma-db: {csv_path} missing")
    for name, (d, url, lic) in REPOS.items():
        p = a.root / d
        if p.exists():
            sources.append((name, lic, repo_rows(p, url, git_head(p))))
        else:
            print(f"skip {name}: {p} missing")

    mods = a.mods or a.root / "Mods"
    if mods.exists():
        sources += mod_rows(mods, b)
    else:
        print(f"skip mods: {mods} missing")

    out, seen = [], set()
    for src, lic, rows in sources:
        for va, off, label, desc, author, ref in rows:
            key = (src, va, off, label, ref.split("#")[0] if src in REPOS else ref)
            if key in seen:
                continue
            seen.add(key)
            sec = b.section_of(va) if va is not None else None
            row = dict(source=src, site=f"0x{va:08x}" if va is not None else "-",
                       file_off=f"0x{off:06x}" if off is not None else "-",
                       section=sec.name if sec else ("pe-header" if off is not None and off < 0x1000 else "-"),
                       role="-", func="-", func_end="-", func_state="-", func_name="-", insn="-", refs="-",
                       label=label, description=desc or "-", author=author or "-", ref=ref, licence=lic)
            if sec is not None and sec.executable:
                row["role"] = "code"
                f = containing(va)
                if f is not None:
                    row.update(func=f"0x{f:08x}", func_end=f"0x{fn[f][0]:08x}", func_state=state.get(f, "todo"),
                               func_name=names.get(f, "-"), insn=insn_at(f, va))
                    if f == va:
                        row["role"] = "code-start"
                else:
                    row["insn"] = "no containing extent in functions.tsv"
            elif sec is not None:
                row["role"] = "data"
                exact = grefs.get(va, set())
                i = bisect.bisect_right(gkeys, va) - 1
                near = ""
                if not exact and i >= 0 and va - gkeys[i] < 0x100:
                    near = f"; nearest referred base 0x{gkeys[i]:08x} (+0x{va - gkeys[i]:x}, {len(grefs[gkeys[i]])} functions)"
                row["refs"] = f"{len(exact)} functions" + near
                row["func_name"] = names.get(va, "-")
            out.append(row)
    out.sort(key=lambda r: (r["source"], r["site"], r["label"]))
    OUT.parent.mkdir(parents=True, exist_ok=True)
    with open(OUT, "w", newline="") as fh:
        w = csv.DictWriter(fh, COLS, delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(out)
    from collections import Counter
    c = Counter((r["source"], r["role"]) for r in out)
    funcs = {r["func"] for r in out if r["func"] != "-"}
    print(f"{OUT.relative_to(ROOT)}: {len(out)} sites, {len(funcs)} containing functions "
          f"(functions.tsv @ {last_commit(ROOT / 'progress' / 'functions.tsv')}); " +
          ", ".join(f"{s}/{r} {n}" for (s, r), n in sorted(c.items())))
    return 0


if __name__ == "__main__":
    sys.exit(main())
