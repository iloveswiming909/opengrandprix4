"""Contents for the fake file system: the spec option ``files={<glob>[!]:<content>, ...}`` (item 58).

Without it every file a function opens holds random bytes, so a parser stops at its first check. A rule
gives the files whose base name matches <glob> (case ignored) a generated image instead. Two opens of one
name in a case see the same image. With ``!`` the file always exists and opens and reads never fail;
without it the usual injected failures stay. The first matching rule counts.

    content := buf[<size>]:{<field>, ...}       # the field grammar of an inline buffer, without pointers
             | text[<lo>..<hi>]{tok|tok|...}    # that many tokens, each followed by a space, tab or newline;
                                                # `#` in a token is a small decimal number, `~` a space
             | empty
             | <name>                           # specs/files/<name>.json

A JSON image is ``{"parts": [...], "truncate": n}`` (truncate: one case in n is cut short; optional), where
a part is an object with one of these keys:

    "u8" "i8" "u16" "i16" "u32" "i32" "f32": a constant, [lo, hi], {"of": [choices]}, "<variable>" or
                      {"at": "<mark>"} (the file offset of a mark, also of a later one; "add": n shifts it);
                      "as": "<variable>" remembers the value, "n": <count> repeats the field
    "text": a string or a list of choices       "bytes": <count>, random        "zero": <count>
    "dec": like an integer field, written in decimal ("real": with a fraction)
    "cstr": <address of a string in GP4.exe>, with "stride" and "index" (a count): entry of a string table,
                      so a script names the game's own keywords without a copy of them in the repository
    "mark": "<name>", this offset               "repeat": <count>, "parts": [...], "as": the index
    "choice": [[parts], [parts], ...]           "pad": n, zeros up to a multiple of n
    "image": "tga" with "w", "h", "bpp" (counts), a top-left uncompressed TGA

A <count> is a number, [lo, hi] or a "<variable>". Numbers may be written as strings ("0x4d").
"""
from __future__ import annotations

import fnmatch
import json
import random
import re
import struct
from pathlib import Path

NUM = {"u8": "<B", "i8": "<b", "u16": "<H", "i16": "<h", "u32": "<I", "i32": "<i", "f32": "<f"}
MAX_FILE = 0x100000
SPECS = Path(__file__).resolve().parent.parent / "specs" / "files"
_PARTS = {"text", "bytes", "zero", "mark", "repeat", "choice", "pad", "image", "dec", "real",
          "cstr"} | set(NUM)


def _int(v) -> int:
    return int(v, 0) if isinstance(v, str) else int(v)


class _Image:
    """One rendering of a JSON image."""

    def __init__(self, rng: random.Random, cstr=None):
        self.rng, self.out, self.vars, self.marks, self.later = rng, bytearray(), {}, {}, []
        self.cstr = cstr                             # address -> string of the loaded image

    def count(self, v) -> int:
        if isinstance(v, list):
            return self.rng.randint(_int(v[0]), _int(v[1]))
        if isinstance(v, str) and v in self.vars:
            return max(0, int(self.vars[v]))
        return _int(v)

    def number(self, v, real: bool):
        if isinstance(v, dict):
            return self.rng.choice(v["of"]) if real else _int(self.rng.choice(v["of"]))
        if isinstance(v, list):
            return self.rng.uniform(float(v[0]), float(v[1])) if real else self.rng.randint(_int(v[0]), _int(v[1]))
        if isinstance(v, str) and v in self.vars:
            return self.vars[v]
        return float(v) if real else _int(v)

    def parts(self, parts: list) -> None:
        for p in parts:
            self.part(p)
            if len(self.out) > MAX_FILE:
                raise ValueError(f"file image over {MAX_FILE:#x} bytes")

    def part(self, p: dict) -> None:
        keys = _PARTS & set(p)
        if len(keys) != 1:
            raise ValueError(f"file part needs exactly one of {sorted(_PARTS)}: {p}")
        k, r = keys.pop(), self.rng
        v = p[k]
        if k in NUM:
            for _ in range(self.count(p.get("n", 1))):
                if isinstance(v, dict) and "at" in v:
                    self.later.append((len(self.out), k, v["at"], _int(v.get("add", 0))))
                    x = 0
                else:
                    x = self.number(v, k == "f32")
                if "as" in p:
                    self.vars[p["as"]] = x
                self.out += _pack(k, x)
        elif k == "text":
            self.out += (r.choice(v) if isinstance(v, list) else v).encode("latin1")
        elif k == "bytes":
            self.out += r.randbytes(self.count(v))
        elif k == "zero":
            self.out += bytes(self.count(v))
        elif k == "mark":
            self.marks[v] = len(self.out)
        elif k == "pad":
            self.out += bytes(-len(self.out) % _int(v))
        elif k == "repeat":
            for i in range(self.count(v)):
                if "as" in p:
                    self.vars[p["as"]] = i
                self.parts(p["parts"])
        elif k in ("dec", "real"):
            x = self.number(v, k == "real")
            if "as" in p:
                self.vars[p["as"]] = x
            self.out += (f"{x:.4f}" if k == "real" else str(int(x))).encode()
        elif k == "cstr":
            self.out += self.cstr(_int(v) + _int(p.get("stride", 0)) * self.count(p.get("index", 0))).encode("latin1")
        elif k == "choice":
            self.parts(r.choice(v))
        else:
            if v != "tga":
                raise ValueError(f"unknown image {v!r}")
            w, h, bpp = (self.count(p[x]) for x in ("w", "h", "bpp"))
            self.out += struct.pack("<BBBHHBHHHHBB", 0, 0, 2, 0, 0, 0, 0, 0, w, h, bpp, 0x20 | (8 if bpp == 32 else 0))
            self.out += r.randbytes(w * h * (bpp // 8))

    def finish(self) -> bytes:
        for off, k, mark, add in self.later:
            if mark not in self.marks:
                raise ValueError(f"file image has no mark {mark!r}")
            struct.pack_into(NUM[k], self.out, off, self.marks[mark] + add)
        return bytes(self.out)


def _pack(kind: str, x) -> bytes:
    if kind == "f32":
        return struct.pack("<f", x)
    size = struct.calcsize(NUM[kind])
    return (int(x) & ((1 << 8 * size) - 1)).to_bytes(size, "little")


def render_json(d: dict, rng: random.Random, cstr=None) -> bytes:
    im = _Image(rng, cstr)
    im.parts(d["parts"])
    out = im.finish()
    if (n := _int(d.get("truncate", 0))) and rng.randrange(n) == 0:
        out = out[:rng.randrange(len(out) + 1)]
    return out


def _text(lo: int, hi: int, toks: list[str], rng: random.Random) -> bytes:
    out = []
    for _ in range(rng.randint(lo, hi)):
        t = re.sub("#", lambda _m: str(rng.choice((0, 1, rng.randrange(10), rng.randrange(100)))), rng.choice(toks))
        out.append(t.replace("~", " ") + rng.choice((" ", " ", "\t", "\r\n", "\n")))
    return "".join(out).encode("latin1")


def parse(text: str) -> list[tuple]:
    """[(glob, sure, content)] of a files={...} value; content is ("buf", size, fill), ("text", lo, hi,
    tokens), ("empty",) or ("json", name). Raises spec.SpecError."""
    from .spec import SpecError, _split_args, _type, struct_fill
    if not (text.startswith("{") and text.endswith("}")):
        raise SpecError("files={<glob>[!]:<content>, ...} needs braces")
    rules = []
    for item in (s.strip() for s in _split_args(text[1:-1])):
        glob, sep, content = item.partition(":")
        glob, content = glob.strip().lower(), content.strip()
        sure = glob.endswith("!")
        glob = glob.rstrip("!")
        if not sep or not re.fullmatch(r"[a-z0-9_.*?~$-]+", glob):
            raise SpecError(f"bad files= rule {item!r}")
        if m := re.fullmatch(r"buf(\[[^\]]+\]):(\{.*\})", content):
            t = _type("ptr" + m[1] + ":" + m[2])
            if any(f[3].kind == "ptr" for f in struct_fill(t.fill)[1]):
                raise SpecError("a file image holds no pointers")
            rules.append((glob, sure, ("buf", t.size, t.fill)))
        elif m := re.fullmatch(r"text\[(\d+)\.\.(\d+)\]\{(.+)\}", content):
            lo, hi, toks = int(m[1]), int(m[2]), [t.strip() for t in m[3].split("|")]
            if not lo <= hi <= 10000 or not all(toks):
                raise SpecError("text[<lo>..<hi>]{tok|tok|...} needs lo <= hi <= 10000 and no empty token")
            rules.append((glob, sure, ("text", lo, hi, toks)))
        elif content == "empty":
            rules.append((glob, sure, ("empty",)))
        elif re.fullmatch(r"[A-Za-z0-9_-]+", content):
            path = SPECS / f"{content}.json"
            if not path.is_file():
                raise SpecError(f"files=: no specs/files/{content}.json")
            rules.append((glob, sure, ("json", content)))
        else:
            raise SpecError(f"bad files= content {content!r}")
    return rules


class FileRules:
    """The parsed rules of a spec, as ImportStubs asks for them."""

    def __init__(self, rules: list[tuple]):
        self.rules = rules
        self.json = {c[1]: json.loads((SPECS / f"{c[1]}.json").read_text("utf-8"))
                     for _g, _s, c in rules if c[0] == "json"}

    def match(self, name: str) -> "tuple[int, bool] | None":
        base = name.replace("/", "\\").rsplit("\\", 1)[-1].lower()
        for i, (glob, sure, _c) in enumerate(self.rules):
            if fnmatch.fnmatchcase(base, glob):
                return i, sure
        return None

    def render(self, i: int, name: str, seed: int, cstr=None) -> bytes:
        """The image of `name` under rule i: a stream of its own, so no other draw of the case moves."""
        rng = random.Random(f"{seed}|{i}|{name.lower()}")
        c = self.rules[i][2]
        if c[0] == "json":
            return render_json(self.json[c[1]], rng, cstr)
        if c[0] == "text":
            return _text(c[1], c[2], c[3], rng)
        if c[0] == "buf":
            from .emu import CaseGen
            g = CaseGen(None, rng.getrandbits(48))
            return bytes(g.fill(c[1], c[2]))
        return b""
