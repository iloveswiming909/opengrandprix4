"""[determinism] pin_seed (M3): the ini default, the --pin-seed/--free-seed flags, preflight's mode
line and FAIL/WARN, verify's reading of gp4hook.log, and the patch constants in hook/src/gp4hook.cpp
against GP4.exe (Session_Start's original bytes, the generators' state addresses)."""
import re
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from gp4re import preflight as pf  # noqa: E402
from gp4re import runtime  # noqa: E402

BASE = """[hooks]
0x00401000=0 ; FUN_00401000 [accepted]

[coverage]
enabled=0

[telemetry]
entry=0x4362cd

[watch]
; M3 (tools/m3_telemetry.py watch): sim clocks
clock=i32@0x66d814
step=i32@0x63b830
c00_ccSpeed=u16@0x66ffc8

[snapshot]
enabled=0

[runtime]
no_sound=1
"""
DEFAULT_DET = "\n[determinism]\n" + "\n".join(runtime.KEPT_SECTIONS["determinism"]) + "\n"

LOG_HEAD = ("0 hooks installed, 1 listed off (1 reconstructions compiled in), 0 keep ecx/edx\n"
            "no_sound: 3 dsound import(s) stubbed\n"
            "telemetry: entry 004362cd -> stub, calls 016e0000 (trampoline to the original), 3 watches\n")
INSTALLED = ("determinism: pin_seed on at 004084e4 -> stub, calls 016f0000 (trampoline to the original); "
             "rng A 0066d8be B 0062d1b2 <- 3b 17 84 89 3c da (seed=game)\n")
APPLIED = "determinism: seed pinned #1 at 004084e4 tid=7 tick=0\n"
TAIL = "detach ticks=3 marks=0 faults=0 ms=1\n"


def make_rt(tmp: Path, extra: str = "") -> Path:
    (tmp / "GP4.exe").write_bytes(b"MZ")
    (tmp / "dinput8.dll").write_bytes(b"dll " + pf.PIN_MARK)
    (tmp / "gp4hook.ini").write_text(BASE + extra)
    (tmp / "telemetry.csv").write_text("tick,step\n1,1\n2,2\n3,3\n")
    return tmp


def fails(r):
    return [m for k, m in r.lines if k == "FAIL"]


def warns(r):
    return [m for k, m in r.lines if k == "WARN"]


def case_default_section_has_no_live_pin(tmp):
    ini = make_rt(tmp, DEFAULT_DET) / "gp4hook.ini"
    pin, seed = pf.pin_state(pf.sections(ini.read_text()))
    assert pin is None and seed == "game", (pin, seed)
    r, mode = pf.preflight("m3-off", tmp)
    assert any("seed: not pinned" in m for m in fails(r)) and "seed free" in mode


def case_flags_set_the_ini(tmp):
    ini = make_rt(tmp) / "gp4hook.ini"                 # no [determinism] section at all
    runtime.set_pin(ini, None)
    assert "[determinism]" not in ini.read_text()
    runtime.set_pin(ini, True)
    assert pf.pin_state(pf.sections(ini.read_text()))[0] == "1"
    r, mode = pf.preflight("m3-on", tmp)
    assert not any("seed" in m for m in fails(r)) and "seed PINNED (game)" in mode, (r.lines, mode)
    (tmp / "dinput8.dll").write_bytes(b"an old dll")
    r, _ = pf.preflight("m3-on", tmp)
    assert any("predates the pin" in m for m in fails(r))
    (tmp / "dinput8.dll").write_bytes(b"dll " + pf.PIN_MARK)
    runtime.set_pin(ini, False)
    assert pf.pin_state(pf.sections(ini.read_text()))[0] == "0"
    r, mode = pf.preflight("m3-off", tmp)
    assert not any("seed" in m for m in fails(r)) and any("seed: free" in m for m in warns(r)) and "seed free" in mode
    # the default section's comments survive set_pin
    ini.write_text(BASE + DEFAULT_DET)
    runtime.set_pin(ini, True)
    text = ini.read_text()
    assert "; pin_seed=1: every Session_Start" in text and re.search(r"^pin_seed=1$", text, re.M)


def case_seed_values(tmp):
    make_rt(tmp, "\n[determinism]\npin_seed=1\nseed=0x12345678 ; fixed\n")
    r, mode = pf.preflight("m3-off", tmp)
    assert not r.failed and "seed PINNED (0x12345678)" in mode, (r.lines, mode)
    make_rt(tmp, "\n[determinism]\npin_seed=1\nseed=banana\n")
    r, _ = pf.preflight("m3-off", tmp)
    assert any("seed='banana'" in m for m in fails(r))
    make_rt(tmp, "\n[determinism]\npin_seed=2\n")
    r, _ = pf.preflight("m3-off", tmp)
    assert any("pin_seed='2'" in m for m in fails(r))


def case_other_steps_do_not_need_the_pin(tmp):
    make_rt(tmp)
    r, mode = pf.preflight("smoke", tmp)
    assert not any("seed" in m for m in fails(r) + warns(r)) and "seed free" in mode


def case_cli_flags():
    from gp4re import cli
    p = cli.build_parser() if hasattr(cli, "build_parser") else None
    if p is None:
        return
    assert p.parse_args(["runtime", "preflight", "m3-off", "--no-sound", "--pin-seed"]).pin is True
    assert p.parse_args(["runtime", "launch", "--no-sound", "--step", "m3-off", "--free-seed"]).pin is False
    assert p.parse_args(["runtime", "preflight", "m3-off"]).pin is None


def case_verify_reads_the_log(tmp):
    make_rt(tmp, "\n[determinism]\npin_seed=1\n")
    log = tmp / "gp4hook.log"
    log.write_text(LOG_HEAD + INSTALLED + APPLIED + TAIL)
    r, _ = pf.verify("m3-off", tmp)
    assert not r.failed, r.lines
    assert any("seed pinned 1x at Session_Start 004084e4" in m and "3b 17 84 89 3c da" in m for k, m in r.lines)
    log.write_text(LOG_HEAD + INSTALLED + TAIL)                                  # never ran
    r, _ = pf.verify("m3-off", tmp)
    assert any("never ran" in m for m in fails(r))
    log.write_text(LOG_HEAD + "determinism: pin_seed refused at 004084e4: bytes at 004084e4 are e9 00 00 00 00 "
                   "c6 05 7f, not the expected original; game left unpatched\n" + TAIL)
    r, _ = pf.verify("m3-on", tmp)
    assert any("seed pin refused at 004084e4" in m for m in fails(r))
    log.write_text(LOG_HEAD + INSTALLED.replace("004084e4", "00401000") + APPLIED + TAIL)
    r, _ = pf.verify("m3-off", tmp)
    assert any("expected Session_Start 004084e4" in m for m in fails(r))
    log.write_text(LOG_HEAD + TAIL)                                              # an old dll: no line at all
    r, _ = pf.verify("m3-off", tmp)
    assert any("not pinned" in m for m in fails(r))
    make_rt(tmp, "\n[determinism]\npin_seed=0\n")
    r, _ = pf.verify("m3-off", tmp)
    assert not any("pin" in m for m in fails(r)) and any("not pinned" in m for m in warns(r))
    r, _ = pf.verify("capture", tmp)
    assert not any("pin" in m for m in fails(r) + warns(r))


def case_patch_constants_match_gp4_exe():
    """The bytes the hook expects at Session_Start and the state the generators read, from GP4.exe."""
    src = (ROOT / "hook" / "src" / "gp4hook.cpp").read_text()
    m = re.search(r"kPinExpect\[8\] = \{([^}]*)\}", src)
    expect = bytes(int(x, 16) for x in m.group(1).split(","))
    consts = dict(re.findall(r"(kPinEntry|kRngA|kRngB|kSeedWords) = (0x[0-9a-f]+)", src))
    assert int(consts["kPinEntry"], 16) == pf.PIN_ENTRY == runtime.PIN_ENTRY
    try:
        from gp4re.verify import gp4_binary
        b = gp4_binary()
    except Exception as e:   # no install on this machine: the source-only checks above still ran
        print(f"skip GP4.exe checks: {e}")
        return
    assert b.read(pf.PIN_ENTRY, 8) == expect, b.read(pf.PIN_ENTRY, 8).hex()
    a, bb, seed = (int(consts[k], 16) for k in ("kRngA", "kRngB", "kSeedWords"))
    le = lambda v: v.to_bytes(4, "little")  # noqa: E731
    # generator A 0x401462: mov ax,[A+2] ... mov dl,[A+1]; generator B 0x4014ba the same on B
    assert b.read(0x401463, 6) == b"\x66\xa1" + le(a + 2)
    assert b.read(0x401482, 6) == b"\x8a\x15" + le(a + 1)
    assert b.read(0x4014BB, 6) == b"\x66\xa1" + le(bb + 2)
    assert b.read(0x4014DA, 6) == b"\x8a\x15" + le(bb + 1)
    # the track-load seeding 0x408478 copies the seed words into A
    assert b.read(0x408479, 7) == b"\x66\xff\x35" + le(seed)
    assert b.read(seed, 6) == bytes.fromhex("3b178489 3cda".replace(" ", ""))


class PinSeedTest(unittest.TestCase):
    pass


for _n, _f in list(globals().items()):
    if _n.startswith("case_") and callable(_f):
        if _f.__code__.co_argcount:
            def _wrap(self, f=_f):
                with tempfile.TemporaryDirectory() as d:
                    f(Path(d))
        else:
            def _wrap(self, f=_f):
                f()
        setattr(PinSeedTest, "test_" + _n[5:], _wrap)

if __name__ == "__main__":
    unittest.main()
