"""gp4re.preflight: the At-the-PC readiness check and the after-run verify."""
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))

from gp4re import preflight as pf

INI = """[hooks]
0x00401000={h} ; FUN_00401000 [accepted]
0x00401100={h} ; FUN_00401100 [accepted]
; 0x00401200 skipped: inside an instruction

[coverage]
enabled=0

[telemetry]
entry=0x4362cd

[watch]
{watch}

[snapshot]
enabled={snap}
session=new1

[runtime]
affinity=0
{sound}

{pin}
"""
M3 = "; M3 (tools/m3_telemetry.py watch): sim clocks\nclock=i32@0x66d814\nstep=i32@0x63b830\nc00_posX=i32@0x66fef0"
OLD = "clock=i32@0x66d814\nstep=i32@0x63b830\ncar0x=i32@0x66fef0"


PINNED = "[determinism]\npin_seed=1\nseed=game"


def rt(tmp: Path, h=0, watch=M3, snap=0, sound="no_sound=1", pin=PINNED) -> Path:
    (tmp / "GP4.exe").write_bytes(b"MZ")
    (tmp / "dinput8.dll").write_bytes(b"dll " + pf.PIN_MARK)
    (tmp / "gp4hook.ini").write_text(INI.format(h=h, watch=watch, snap=snap, sound=sound, pin=pin))
    return tmp


def fails(r):
    return [m for k, m in r.lines if k == "FAIL"]


def case_m3_off_ready(tmp_path):
    r, mode = pf.preflight("3", rt(tmp_path))
    assert not r.failed, r.lines
    assert "hooks OFF (0/2)" in mode and "sound off" in mode and "(M3 set)" in mode and "seed PINNED (game)" in mode


def case_the_17_dec_run_is_caught(tmp_path):
    # hooks off, but the default 10-field [watch] and no --no-sound: both FAIL
    r, mode = pf.preflight("m3-off", rt(tmp_path, watch=OLD, sound="", pin=""))
    f = " | ".join(fails(r))
    assert "sound: ON" in f and "not the M3 set" in f and "SOUND ON" in mode
    assert "seed: not pinned" in f and "seed free" in mode


def case_m3_on_needs_every_hook(tmp_path):
    r, _ = pf.preflight("m3-on", rt(tmp_path, h=0))
    assert any("needs all on" in m for m in fails(r))
    r, mode = pf.preflight("m3-on", rt(tmp_path, h=1))
    assert not r.failed and "hooks ON (2/2)" in mode


def case_capture_needs_snapshots_and_others_refuse_them(tmp_path):
    r, _ = pf.preflight("capture", rt(tmp_path, snap=0))
    assert any("enabled=0" in m for m in fails(r))
    r, _ = pf.preflight("capture", rt(tmp_path, snap=1))
    assert not r.failed, r.lines
    r, _ = pf.preflight("m3-off", rt(tmp_path, snap=1))
    assert any("only the capture step" in m for m in fails(r))


def case_verify_rewound_steps(tmp_path):
    (tmp_path / "gp4hook.log").write_text(
        "0 hooks installed, 2 listed off (2 reconstructions compiled in), 0 keep ecx/edx\n"
        "no_sound: 3 dsound import(s) stubbed\n"
        "determinism: pin_seed on at 004084e4 -> stub, calls 016f0000 (trampoline to the original); rng A 0066d8be "
        "B 0062d1b2 <- 3b 17 84 89 3c da (seed=game)\n"
        "determinism: seed pinned #1 at 004084e4 tid=1 tick=0\n"
        "telemetry: entry 004362cd -> stub, calls 016e0000 (trampoline to the original), 3 watches\n"
        "detach ticks=6 marks=0 faults=0 ms=1\n")
    (tmp_path / "telemetry.csv").write_text("tick,step\n1,1\n2,2\n3,3\n4,2\n5,3\n6,4\n")
    r, _ = pf.verify("m3-off", tmp_path)
    assert [m for m in fails(r)] and "went back 1x" in fails(r)[0]
    (tmp_path / "telemetry.csv").write_text("tick,step\n1,1\n2,2\n3,3\n")
    r, _ = pf.verify("m3-off", tmp_path)
    assert not r.failed, r.lines


class PreflightTest(unittest.TestCase):
    pass


for _n, _f in list(globals().items()):
    if _n.startswith("case_") and callable(_f):
        def _wrap(self, f=_f):
            with tempfile.TemporaryDirectory() as d:
                f(Path(d))
        setattr(PreflightTest, "test_" + _n[5:], _wrap)

if __name__ == "__main__":
    unittest.main()
