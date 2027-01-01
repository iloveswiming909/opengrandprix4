"""Callee models (item 55): a caller checked at its call boundary.

Some GP4 callees cannot run in the emulator (the front end's menu runner, the wait for the network
partner, the main loop's sub-loops), so none of their callers could be compared. ``model=0x<callee>``
in a spec replaces such a callee, in both runs, by its contract from ``specs/callee_models.json``:

* **Inputs are compared.** Each call is an observed event, in order: the callee, the declared input
  registers and stack arguments, and a digest of all memory written so far outside the stacks. The
  original and the reconstruction must log the same events.
* **Outputs are seeded.** The declared output registers and flags take one of their listed values,
  and the declared globals are written; the choice depends on the case, the callee and the call's
  number only, so both runs see the same outcomes.
* **Everything else is scrambled.** A register that is neither an output nor listed in ``keeps``
  returns garbage, and so do the undeclared arithmetic flags. Code that relied on one of them does
  not pass by luck: the gate runs the original a second time with that garbage inverted. If memory or
  a later call changes, the contract misses an output and the case fails; a register or flag that only
  carries the garbage out of the function is not compared.
* **Rereads are compared.** A global the original body reads again after such a call must be read
  again by the reconstruction, and the other way round, because the real callee may have changed it.

This proves the caller for every outcome in the model. It does not prove the callee, and it does not
see a global that the callee changes, the caller reads again and the model leaves out:
``python tools/callee_model.py <target> <callee>`` lists those, and the entry must cover them.

Entry (``callees``; ``targets`` may override the outcomes, ``keeps`` and ``writes`` for one caller, add inputs,
and drop them if the override gives its own ``evidence``)::

    "0x0053c8af": {
      "evidence": "why the contract is right (required)",
      "in":     ["al", "esi:16"],          # register inputs (al/ax: that part); ":n" = a pointer, compare n bytes
      "args":   ["u32", "ptr:16", "u8"],   # stack dwords the callee reads, first argument first (u8/u16: that part;
                                          # str: a text up to its 0; out: a buffer the callee only writes)
      "pop":    0,                         # stack bytes its ret removes
      "out":    {"eax": [0, 1, 2], "cf": [0, 1]},   # "eax": "ecx" returns ecx's value at the call (this)
      "outcomes": [{"eax": 0, "cf": 0, "writes": [...]}, {"eax": 1, "cf": 1}],   # instead of out: results that
                                           # belong together; one is picked per call
      "last":   {"after": 4, "eax": 0},    # after 0..4 calls (seeded) these values: ends menu loops
      "keeps":  ["ebx", "ebp"],            # registers the callee provably preserves
      "writes": [{"addr": "0x007aafd8", "type": "u8", "values": [0, 1]},
                 {"base": "edi", "off": 4, "bytes": 16},          # random bytes at [edi+4]
                 {"base": "arg2", "type": "u32", "values": [5]},  # through the second stack argument, if not null
                 {"addr": "0x0081e4f8", "type": "u8", "from": "eax"},   # the value returned in eax
                                           # (from a register that is no output: its value at the call)
                 {"addr": "0x007a9476", "type": "u16", "op": "dec"}]
    }
"""
from __future__ import annotations

import hashlib
import json
import random
import re
import struct
from pathlib import Path

REGS = ("eax", "ecx", "edx", "ebx", "ebp", "esi", "edi")
FLAG_BITS = {"cf": 0x001, "pf": 0x004, "af": 0x010, "zf": 0x040, "sf": 0x080, "of": 0x800}
ARITH = 0x8D5
TYPES = {"u8": 1, "i8": 1, "u16": 2, "i16": 2, "u32": 4, "i32": 4, "f32": 4}
KEYS = {"evidence", "in", "args", "pop", "out", "outcomes", "last", "keeps", "writes"}
OVERRIDES = {"evidence", "in", "out", "outcomes", "last", "keeps", "writes"}
ARGS = {"u32": 0xFFFFFFFF, "u16": 0xFFFF, "u8": 0xFF, "ptr": 0xFFFFFFFF, "str": 0xFFFFFFFF, "out": 0xFFFFFFFF}
TEXT_MAX = 260
ARG = re.compile(r"arg([1-9]|[12]\d|3[0-2])")
PARTS = {"al": ("eax", 0xFF), "ax": ("eax", 0xFFFF), "bl": ("ebx", 0xFF), "cl": ("ecx", 0xFF), "dl": ("edx", 0xFF),
         "ah": ("eax", 0xFF00), "cf": ("eflags", 1)}        # cf: a carry the callee tests before setting it
FILE = Path(__file__).resolve().parent.parent / "specs" / "callee_models.json"


class ModelError(ValueError):
    pass


def _int(v) -> int:
    try:
        return int(v, 0) if isinstance(v, str) else int(v)
    except (TypeError, ValueError):
        raise ModelError(f"{v!r} is not a number") from None


def _pointer(item: str) -> tuple[str, int]:
    name, _, size = str(item).partition(":")
    n = int(size, 0) if size else 0
    if not 0 <= n <= 0x1000:
        raise ModelError(f"{item}: a pointer input compares 1..4096 bytes")
    return name, n


def _write(w: dict) -> dict:
    extra = set(w) - {"addr", "base", "off", "type", "values", "range", "bytes", "op", "from"}
    if extra:
        raise ModelError(f"unknown write keys {sorted(extra)}")
    if ("addr" in w) == ("base" in w):
        raise ModelError("a write needs either addr or base")
    if "base" in w and w["base"] not in REGS and not ARG.fullmatch(str(w["base"])):
        raise ModelError(f"write base {w['base']!r} is neither a register nor arg<1..32>")
    out = {"addr": _int(w["addr"]) if "addr" in w else None, "base": w.get("base"), "off": _int(w.get("off", 0))}
    if "bytes" in w:
        out["bytes"] = _int(w["bytes"])
        if not 1 <= out["bytes"] <= 0x10000 or {"type", "values", "range", "op", "from"} & set(w):
            raise ModelError("bytes=<1..65536> stands alone")
        return out
    if w.get("type") not in TYPES:
        raise ModelError(f"write type {w.get('type')!r} (one of {', '.join(TYPES)})")
    out["type"] = w["type"]
    if sum(k in w for k in ("values", "range", "op", "from")) != 1:
        raise ModelError("a typed write takes one of values, range, op and from")
    if "op" in w:
        if w["op"] not in ("dec", "inc") or w["type"] == "f32":
            raise ModelError("op is dec (stops at 0) or inc, on an integer")
        out["op"] = w["op"]
    elif "from" in w:
        if w["from"] not in REGS or w["type"] == "f32":
            raise ModelError("from names a register, stored as an integer")
        out["from"] = w["from"]
    elif "values" in w:
        if not w["values"]:
            raise ModelError("values must not be empty")
        out["values"] = [float(v) if w["type"] == "f32" else _int(v) for v in w["values"]]
    else:
        lo, hi = map(_int, w["range"])
        if lo > hi or w["type"] == "f32":
            raise ModelError("range takes [low, high] on an integer type")
        out["range"] = (lo, hi)
    return out


def _at_call(x) -> tuple[str, int] | None:
    """(register or arg<n>, offset) of an output given by its value at the call; None for a number."""
    name, _, off = str(x).partition("+")
    return (name, _int(off or 0)) if name in REGS or ARG.fullmatch(name) else None


def _outputs(d: dict, what: str) -> dict[str, list[int | str]]:
    out = {}
    for k, v in d.items():
        if k not in REGS and k not in FLAG_BITS and k != "st0":
            raise ModelError(f"{what}: {k!r} is neither a register, a flag nor st0")
        # a register's value may be the name of a register: its value at the call (a constructor returns this),
        # or arg<n>: the n-th stack argument (a function that returns its output buffer); both with an offset if
        # need be, "edi+0x160" (a function that returns the end of what it wrote)
        vals = [float(x) if k == "st0" else x if k in REGS and _at_call(x) else _int(x) for x in (v if isinstance(v, list) else [v])]
        if not vals or (k in FLAG_BITS and set(vals) - {0, 1}):
            raise ModelError(f"{what}: {k} needs at least one value (flags: 0 or 1)")
        out[k] = vals
    return out


class Model:
    """One callee's contract, as a target uses it."""

    def __init__(self, addr: int, entry: dict):
        if set(entry) - KEYS:
            raise ModelError(f"{addr:#010x}: unknown keys {sorted(set(entry) - KEYS)}")
        if not str(entry.get("evidence", "")).strip():
            raise ModelError(f"{addr:#010x}: a callee model needs evidence")
        self.addr = addr
        self.inputs = [_pointer(x) for x in entry.get("in", [])]
        self.args = [_pointer(x) for x in entry.get("args", [])]
        self.pop = _int(entry.get("pop", 0))
        if "out" in entry and "outcomes" in entry:
            raise ModelError(f"{addr:#010x}: give out or outcomes, not both")
        self.out = _outputs(entry.get("out", {}), "out")
        self.outcomes = [(_outputs({k: v for k, v in o.items() if k != "writes"}, "outcomes"),
                          [_write(w) for w in o.get("writes", [])]) for o in entry.get("outcomes", [])]
        declared = self.declared = set(self.out) | {k for o, _ in self.outcomes for k in o}
        if any(set(o) != declared for o, _ in self.outcomes):
            raise ModelError(f"{addr:#010x}: every outcome must set the same registers and flags")
        last = dict(entry.get("last", {}))
        self.after = _int(last.pop("after", 0)) if last else None
        self.last = _outputs(last, "last")
        self.keeps = tuple(entry.get("keeps", []))
        self.writes = [_write(w) for w in entry.get("writes", [])]
        if any(r not in REGS and (n or r not in PARTS) for r, n in self.inputs) or any(k not in ARGS for k, _ in self.args):
            raise ModelError(f"{addr:#010x}: in takes registers, args takes u32, u16, u8, str, out or ptr:<n>")
        if any(k == "ptr" and not n for k, n in self.args):
            raise ModelError(f"{addr:#010x}: a ptr argument needs its size, ptr:<n>")
        if set(self.keeps) - set(REGS) or set(self.keeps) & declared:
            raise ModelError(f"{addr:#010x}: keeps takes registers that are not outputs")
        if set(self.last) - declared:
            raise ModelError(f"{addr:#010x}: last sets something that out does not declare")
        if self.pop % 4 or not 0 <= self.pop <= 0x100:
            raise ModelError(f"{addr:#010x}: pop must be a multiple of 4 up to 256")

    # ------------------------------------------------------------ one call
    def observe(self, read, regs: dict[str, int], esp: int, stack: tuple[int, int]) -> tuple:
        """The call's declared inputs. A pointer into the stack is compared by its bytes only: the two
        builds lay their frames out differently."""
        def one(value, n, maybe_null=False):
            if not n or (not value and maybe_null):
                return value
            data = int.from_bytes(hashlib.sha1(read(value, n)).digest()[:8], "little")
            return ("stack", data) if stack[0] <= value < stack[1] else (value, data)
        seen = [regs[PARTS[r][0]] & PARTS[r][1] if r in PARTS else one(regs[r], n) for r, n in self.inputs]
        for k, (kind, n) in enumerate(self.args):
            value = struct.unpack("<I", read(esp + 4 + 4 * k, 4))[0] & ARGS[kind]
            if kind == "str":
                n = 1
                while n < TEXT_MAX and read(value + n - 1, 1) != b"\0":
                    n += 1
            elif kind == "out" and stack[0] <= value < stack[1]:
                value = "stack"
            seen.append(one(value, n, True))
        return tuple(seen)

    def outcome(self, seed: int, count: int, invert: bool = False, at_call: dict | None = None, arg=None) -> tuple[dict[str, int], dict[str, int], random.Random, list]:
        """(registers, flags, the call's rng, writes) for call number ``count`` of this callee in the case;
        ``at_call``: the registers at the call, ``arg(n)``: its n-th stack argument.
        ``invert``: the same outcome with every bit of the undeclared registers and flags inverted, to find what
        the original lets depend on them (gp4re/emu.py, contract_check)."""
        def rng(*what):
            return random.Random(hashlib.sha1("/".join(map(str, (seed, self.addr) + what)).encode()).digest())
        r = rng(count)
        out, writes = r.choice(self.outcomes) if self.outcomes else (self.out, [])
        picked = {k: r.choice(v) for k, v in out.items()}
        if self.last and count >= rng("last").randint(0, self.after):
            picked.update({k: r.choice(v) for k, v in self.last.items()})
        def value(v):
            if not isinstance(v, str):
                return v
            name, off = _at_call(v)
            return (at_call[name] if name in REGS else arg(int(name[3:]))) + off
        self.st0 = picked.get("st0")            # a float result, on the FPU stack; of the latest outcome
        regs = {k: value(v) & 0xFFFFFFFF for k, v in picked.items() if k in REGS}
        for k in REGS:
            if k not in regs and k not in self.keeps:
                regs[k] = (0xBAD00000 | r.getrandbits(20)) ^ (0xFFFFFFFF if invert else 0)
        junk = {f: r.getrandbits(1) ^ invert for f in FLAG_BITS}
        flags = {f: picked.get(f, junk[f]) for f in FLAG_BITS}
        return regs, flags, r, writes

    def effects(self, read, regs: dict[str, int], outcome, esp: int = 0):
        """(address, bytes) for each declared write; ``regs`` and ``esp`` are the registers at the call."""
        after, _, r, writes = outcome
        for w in self.writes + writes:
            base = w["base"]
            if base and base not in REGS:
                base = struct.unpack("<I", read(esp + 4 * int(base[3:]), 4))[0]
                if not base:        # an output the caller does not want
                    continue
            elif base:
                base = regs[base]
            at = ((w["addr"] if base is None else base) + w["off"]) & 0xFFFFFFFF
            if "bytes" in w:
                yield at, r.randbytes(w["bytes"])
                continue
            n = TYPES[w["type"]]
            if "op" in w:
                v = int.from_bytes(read(at, n), "little")
                v = v + 1 if w["op"] == "inc" else max(v - 1, 0)
                yield at, (v & ((1 << (8 * n)) - 1)).to_bytes(n, "little")
            elif "from" in w:
                yield at, ((after[w["from"]] if w["from"] in self.declared else regs[w["from"]]) & ((1 << (8 * n)) - 1)).to_bytes(n, "little")
            elif w["type"] == "f32":
                yield at, struct.pack("<f", r.choice(w["values"]))
            else:
                v = r.choice(w["values"]) if "values" in w else r.randint(*w["range"])
                yield at, (v & ((1 << (8 * n)) - 1)).to_bytes(n, "little")


def load(target: int, callees, path: Path | None = None) -> dict[int, Model]:
    """The models a target's spec names; ModelError if one is missing or malformed."""
    try:
        data = json.loads((path or FILE).read_text(encoding="utf-8"))
    except (OSError, ValueError) as e:
        raise ModelError(f"specs/callee_models.json: {e}") from None
    known = {int(k, 16): v for k, v in data.get("callees", {}).items()}
    special = {int(k, 16): v for k, v in data.get("targets", {}).get(f"{target:#010x}", {}).items()}
    out = {}
    for a in callees:
        if a not in known:
            raise ModelError(f"no callee model for {a:#010x} in specs/callee_models.json (lead evidence needed)")
        entry = dict(known[a])
        over = special.get(a, {})
        if set(over) - OVERRIDES:
            raise ModelError(f"{target:#010x}/{a:#010x}: a target may override only {sorted(OVERRIDES)}")
        if set(entry.get("in", [])) - set(over.get("in", entry.get("in", []))) and not str(over.get("evidence", "")).strip():
            raise ModelError(f"{target:#010x}/{a:#010x}: a target may drop an input only with its own evidence")
        if "out" in over:
            entry.pop("outcomes", None)
        elif "outcomes" in over:
            entry.pop("out", None)
        entry.update(over)
        out[a] = Model(a, entry)
    return out
