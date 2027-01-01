"""Capture replay: the same epilogue-flag rule as the emu gate (gp4re.emu.flags_not_compared). Flags
whose last writer on every exit path is the epilogue's `add esp, imm` are not compared, and the
replay result carries the gate's warning; flags from data are still compared. Synthetic images and
fake machines only; no game files needed.
"""
import sys
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from gp4re import capture, emu  # noqa: E402
from gp4re.liveness import Compared  # noqa: E402
from test_shape_negated_imm import GP4_BASE, binary  # noqa: E402

F = GP4_BASE + 0x1000
SUB_ESP_5C, ADD_ESP_5C, MOV_EAX_ESP = b"\x83\xec\x5c", b"\x83\xc4\x5c", b"\x8b\x04\x24"
TEST_EAX, RET = b"\x85\xc0", b"\xc3"
EPILOGUE = SUB_ESP_5C + MOV_EAX_ESP + ADD_ESP_5C + RET      # flags from `add esp, 0x5c`
DATA_FLAGS = SUB_ESP_5C + ADD_ESP_5C + TEST_EAX + RET       # flags from `test eax, eax`

ZF, CF = emu.FLAG_BITS["zf"], emu.FLAG_BITS["cf"]
CMP_SET = Compared(regs={}, flags=frozenset({"zf", "cf"}), restore=frozenset())
SPEC = SimpleNamespace(conv="cdecl", ret="void", st_outputs=[], tol=0, pop=0, fpucw=None,
                       comfail=0, allocfail=0, allocfail_at=0, files=None, stackfill=None, args=[])
REC = SimpleNamespace(addr=F)


def run_result(flags: int):
    regs = {r: 0 for r in ("eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi")}
    return SimpleNamespace(regs=regs, flags=flags, stopped=False, st_depth=0, fpucw=0x37F, stack_delta=0,
                           caller_stack=b"", dirty={}, stub_log=[])


def fake_machine(*_a, **_k):
    return SimpleNamespace(drop_data_input_tracking=lambda: None, stub_returns={}, coverage=None,
                           stubs=SimpleNamespace(com=SimpleNamespace(failures=0), alloc_fail=0,
                                                 alloc_fail_pin=0),
                           run_init=lambda calls: [])


class CaptureEpilogueFlags(unittest.TestCase):
    def setUp(self):
        p = mock.patch.object(emu, "_ignored_flags", lambda addr: set())   # no specs/flag_exempt.json entry
        p.start()
        self.addCleanup(p.stop)

    def compare(self, code: bytes) -> list[str]:
        """One replay case whose original and reconstruction differ only in zf, compared the way
        replay_differential does (flags_not_compared, then capture._compare)."""
        ignored, _ = emu.flags_not_compared(binary(GP4_BASE, code), F, CMP_SET.flags, {F})
        return capture._compare(SPEC, run_result(1 << ZF), run_result(0), None, None, ignored,
                                False, 0, lambda p: bytes(0x1000), [], CMP_SET)

    def test_epilogue_flags_not_compared(self):
        self.assertEqual(self.compare(EPILOGUE), [])

    def test_data_flags_still_compared(self):
        problems = self.compare(DATA_FLAGS)
        self.assertEqual(len(problems), 1)
        self.assertTrue(problems[0].startswith("zf (read by a caller)"), problems)

    def replay(self, code: bytes) -> dict:
        """replay_differential with no sessions: the machine is a fake, the binary synthetic."""
        with mock.patch.object(emu, "Machine", fake_machine), \
                mock.patch("gp4re.liveness.gate_set", lambda gp4, addr, spec: CMP_SET):
            return capture.replay_differential(binary(GP4_BASE, code), None, REC, SPEC, [],
                                               fpucw=0x37F, function_starts={F})

    def test_replay_carries_the_gate_warning(self):
        _, gate_warning = emu.flags_not_compared(binary(GP4_BASE, EPILOGUE), F, CMP_SET.flags, {F})
        rep = self.replay(EPILOGUE)
        self.assertEqual(rep.get("warnings"), [gate_warning])
        self.assertIn("flags not compared (cf, zf)", gate_warning)

    def test_replay_without_epilogue_rule_has_no_warning(self):
        self.assertNotIn("warnings", self.replay(DATA_FLAGS))

    def test_gates_surface_the_warning(self):
        rep = {"replay_cases": 3, "replay_passed": 3, "replay_invalid": 0, "replay_reasons": {},
               "status": "inconclusive", "warnings": ["W"]}
        with mock.patch.object(capture, "replay_differential", lambda *a, **k: rep):
            only = capture.replay_only_gate(None, None, REC, SPEC, [], fpucw=0x37F, function_starts=set())
            folded = capture.fold_into_gate({"gate": "emu", "status": "pass", "warnings": ["G"]}, None, None,
                                            REC, SPEC, [], fpucw=0x37F, function_starts=set())
        self.assertEqual(only["warnings"], ["W"])
        self.assertEqual(folded["warnings"], ["G", "W"])


if __name__ == "__main__":
    unittest.main()
