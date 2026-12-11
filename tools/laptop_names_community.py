#!/usr/bin/env python3
"""docs/names/proposed-community.tsv: names backed by community tools for this exact GP4.exe (read-only).

L2's community source (session 23). The address lists of GP4 Memory Access, CSM/TSM, GPxPatch and GP4 Tweaker are
not public (docs/OPTIMISATION-PLAN.md: ask the authors), and GP4PP is already proposed-gp4pp.tsv. The one other public
tool with code for this build is gp4nocd (github.com/Lassii-/gp4nocd, Lassi Eloranta): its patcher accepts only the
GP4.exe whose SHA1 is 592903176a7d52e0ad0deef2541a88554ed4181d, which is this build, and writes two NOP pairs at
file offsets 0x14bc0f and 0x14bc18 to skip the CD check. This tool re-derives those sites from a local clone
(default ~/ref/dl-gp4nocd/src, outside the repo; nothing of it is copied): it checks the SHA1, maps each offset to
its address, checks that a 2-byte jcc is there, and finds the call whose result that jcc tests. Each row of the
hand input docs/names/community.in.tsv (no ident column) whose address is such a tested callee gets the patch site
added to its evidence; the other rows keep their own evidence. Written through laptop_names_common.write_names.

    python tools/laptop_names_community.py [--gp4nocd DIR]
"""
from __future__ import annotations

import argparse
import csv
import hashlib
import pathlib
import re
import sys

import capstone
import pefile

from laptop_names_common import NAMES, read_input, write_names  # noqa: E402  (tools/ is sys.path[0])
from laptop_freshness import functions_now, states_now  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from gp4re.paths import find_exe  # noqa: E402

IN = NAMES / "community.in.tsv"
OUT = NAMES / "proposed-community.tsv"


def patch_sites(src: pathlib.Path, exe: pathlib.Path):
    """[(file offset, va, jcc text, tested callee, containing start)] for gp4nocd's patches of this build."""
    nim = (src / "GP4patcher.nim").read_text()
    sha = hashlib.sha1(exe.read_bytes()).hexdigest().upper()
    blk = nim.split(f'calculateSHA1() == "{sha}"', 1)
    if len(blk) < 2:
        raise SystemExit("gp4nocd does not target this GP4.exe")
    body = re.split(r"elif calculateSHA1\(\)", blk[1], 1)[0]
    offs = [int(x, 16) for x in re.findall(r"setPosition\((0x[0-9a-fA-F]+)\)", body)]
    pe = pefile.PE(str(exe), fast_load=True)
    img = pe.get_memory_mapped_image()
    base = pe.OPTIONAL_HEADER.ImageBase
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    starts = sorted(functions_now())
    out = []
    for off in offs:
        va = base + pe.get_rva_from_offset(off)
        f = max(s for s in starts if s <= va)
        insns = list(md.disasm(img[f - base:va - base + 2], f))
        jcc = next(i for i in insns if i.address == va)
        if jcc.size != 2 or not jcc.mnemonic.startswith("j"):
            raise SystemExit(f"0x{va:08x}: not a 2-byte jump ({jcc.mnemonic} {jcc.op_str})")
        out.append((off, va, f"{jcc.mnemonic} {jcc.op_str}", tested_call(insns, va), f))
    return out


def tested_call(insns, va):
    """The callee whose eax the jcc at va tests: the jcc follows `or/test eax, eax`, and every path into that test
    (fall-through, or a `jmp` to it) comes straight from `call <same target>`. None otherwise."""
    idx = {i.address: k for k, i in enumerate(insns)}
    k = idx[va] - 1
    t = insns[k]
    if t.mnemonic not in ("or", "test") or t.op_str != "eax, eax":
        return None
    preds = [k - 1] if insns[k - 1].mnemonic not in ("jmp", "ret") else []
    preds += [j for j, i in enumerate(insns) if i.mnemonic == "jmp" and i.op_str == hex(t.address)]
    targets = set()
    for j in preds:
        if insns[j].mnemonic == "jmp":
            j -= 1
        if j < 0 or insns[j].mnemonic != "call" or not insns[j].op_str.startswith("0x"):
            return None
        targets.add(int(insns[j].op_str, 16))
    return targets.pop() if len(targets) == 1 else None


SITES = NAMES / "community-sites.tsv"   # tools/laptop_community_sites.py (L6, session 24)
GENERIC = re.compile(r"\(\?\)|^(lower|upper) bound$", re.I)
PURPOSE = re.compile(r"^(disable|enable|remove|hide|force)\b", re.I)  # names the patch, not the data
PLACEHOLDER = re.compile(r"unknown|\bunk\b", re.I)  # a category, not a name: AGENTS.md rule 8 keeps DAT_


def global_ident(label: str) -> str:
    """The database's own label in identifier form: `Car Slot 01` -> `g_CarSlot01`. Parenthesised units and
    question marks are dropped; accents are folded to ASCII."""
    import unicodedata
    t = unicodedata.normalize("NFKD", re.sub(r"\([^)]*\)", " ", label)).encode("ascii", "ignore").decode()
    words = re.findall(r"[A-Za-z0-9]+", t)
    return "g_" + "".join(w[:1].upper() + w[1:] for w in words)


def site_rows(hand: set[int], hand_rows: list):
    """L6: (1) every hand row gets the count and sources of its community sites as extra evidence (in place);
    (2) one `global` row per GP4 Memory Access database address in a data section that is not a table element
    (an element is an address no function refers to that lies within 0x100 above one that is referred to, or whose
    label is one of a numbered series, such as `Torque/Power Curve Value 30`: it waits for a layout, not a name). Medium when the frozen ledger has functions referring to the exact address
    and the label is not hedged with '(?)', else low. Placeholder labels
    ('Other unknown 3') are not names (AGENTS.md rule 8), and patch-purpose labels ('Disable hi_ prefix (Code 4)')
    name the patch, not the data: both are left out (they stay in community-sites.tsv as evidence). Addresses already named (hand rows, proposed-gp4pp.tsv, the export's
    symbols) are left to those."""
    if not SITES.exists():
        return []
    with open(SITES, newline="") as fh:
        sites = list(csv.DictReader(fh, delimiter="\t"))
    by_func: dict[int, list] = {}
    for r in sites:
        for k in (r["func"], r["site"]):
            if k.startswith("0x"):
                by_func.setdefault(int(k, 16), []).append(r)
    for i, (a, nm, kind, ev, conf) in enumerate(hand_rows):
        rs = by_func.get(int(a, 16), [])
        if rs:
            srcs = sorted({r["source"] for r in rs})
            hand_rows[i] = (a, nm, kind, ev + f"; community-sites.tsv: {len({r['site'] for r in rs})} site(s) "
                            f"({', '.join(srcs)})", conf)
    with open(NAMES / "proposed-gp4pp.tsv", newline="") as fh:
        gp4pp = {int(r["address"], 16): r["name"] for r in csv.DictReader(fh, delimiter="\t")}
    named = {}
    for ln in (ROOT / "progress" / "symbols.txt").read_text().splitlines():
        p = ln.split()
        if len(p) >= 2 and p[0].startswith("0x") and not p[1].startswith(("DAT_", "FUN_")):
            named[int(p[0], 16)] = p[1]
    out, used, skipped = [], {}, {"element": 0, "named": 0, "placeholder": 0, "purpose": 0}
    from collections import Counter

    def stem(label: str) -> str:
        return re.sub(r"[\s_]*\d+$", "", label.strip())
    stems = Counter(stem(r["label"]) for r in sites if r["source"] == "gp4ma-db")
    for r in sites:
        if r["source"] != "gp4ma-db" or r["role"] != "data":
            continue
        va = int(r["site"], 16)
        nfun = int(r["refs"].split()[0])
        if nfun == 0 and ("nearest referred base" in r["refs"] or stems[stem(r["label"])] > 1):
            skipped["element"] += 1
            continue
        if PLACEHOLDER.search(r["label"]):
            skipped["placeholder"] += 1
            continue
        if PURPOSE.search(r["label"]):
            skipped["purpose"] += 1
            continue
        if va in hand or va in gp4pp or va in named:
            skipped["named"] += 1
            continue
        nm = global_ident(r["label"])
        if nm in used.values() or va in used:
            if va in used:
                continue
            nm = f"{nm}_{va:08x}"
        used[va] = nm
        conf = "medium" if nfun and not GENERIC.search(r["label"]) else "low"
        ev = (f"GP4 Memory Access offset database ({r['author']}; no licence stated, {r['ref']}): "
              f"'{r['label']}' at file offset {r['file_off']}: {r['description']}; {r['section']} data, "
              f"referred to by {nfun} function(s) in the frozen ledger")
        out.append((r["site"], nm, "global", ev, conf))
    print(f"gp4ma-db globals: {len(out)} rows; skipped {skipped['element']} table elements, "
          f"{skipped['named']} already named, {skipped['placeholder']} placeholder labels ('Unknown ...'), "
          f"{skipped['purpose']} patch-purpose labels ('Disable ...')")
    return sorted(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--gp4nocd", type=pathlib.Path, default=pathlib.Path.home() / "ref/dl-gp4nocd/src")
    a = ap.parse_args()
    sites = patch_sites(a.gp4nocd, find_exe())
    state = states_now({})
    rows = []
    for addr, nm, kind, ev, conf in read_input(IN):
        x = int(addr, 16)
        for off, va, jcc, tested, f in sites:
            if tested == x:
                ev += (f"; gp4nocd (this build's SHA1) NOPs `{jcc}` at 0x{va:08x} (file 0x{off:x}, in 0x{f:08x}), "
                       f"which tests this call's result (the patcher's purpose: skip the CD check)")
        if kind == "function":
            ev += f"; ledger {state.get(x) or 'not queued'}"
        rows.append((f"0x{x:08x}", nm, kind, ev, conf))
    rows += site_rows({int(r[0], 16) for r in rows}, rows)
    n = write_names(OUT, rows)
    for off, va, jcc, tested, f in sites:
        print(f"patch 0x{off:x} -> 0x{va:08x} {jcc} in 0x{f:08x}; tests " + (f"0x{tested:08x}" if tested else "-"))
    print(f"{OUT.relative_to(ROOT)}: {n} rows from {IN.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
