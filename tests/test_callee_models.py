"""Callee models (gp4re/calleemodel.py): inputs compared at the call, seeded outcomes, scrambled rest."""
import json
import struct
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from gp4re import calleemodel as cm
from gp4re.spec import SpecError, parse
from tests import test_emu_soundness as base

IMPL, TARGET = base.IMPL, base.TARGET
CALLEE = TARGET + 0x40
VAR = base.DATA + 0x100


def entry(**k):
    return {"evidence": "synthetic", **k}


class Contract(unittest.TestCase):
    def test_outcomes_are_seeded_and_the_rest_is_scrambled(self):
        m = cm.Model(CALLEE, entry(out={"eax": [0, 1, 2], "cf": [0, 1]}, keeps=["ebx"], last={"after": 3, "eax": 7}))
        for seed in range(20):
            a, b = m.outcome(seed, 0), m.outcome(seed, 0)
            self.assertEqual(a[:2], b[:2])
            regs, flags = a[:2]
            self.assertIn(regs["eax"], (0, 1, 2, 7))
            self.assertNotIn("ebx", regs)
            self.assertEqual({r for r in regs if regs[r] >> 20 == 0xBAD}, {"ecx", "edx", "ebp", "esi", "edi"})
            self.assertEqual(m.outcome(seed, 3)[0]["eax"], 7)           # the loop ends by the fourth call
        self.assertEqual({m.outcome(s, 0)[1]["cf"] for s in range(30)}, {0, 1})

    def test_bad_entries_are_refused(self):
        for bad in ({}, {"evidence": " "}, entry(colour=1), entry(out={"cf": [2]}), entry(out={"st1": [1]}),
                    entry(keeps=["eax"], out={"eax": [1]}), entry(last={"after": 1, "eax": 0}), entry(pop=3),
                    entry(args=["ptr"]), entry(writes=[{"type": "u8", "values": [1]}]),
                    entry(writes=[{"addr": "0x1", "type": "u8", "values": []}]),
                    entry(writes=[{"addr": "0x1", "type": "u8", "op": "neg"}]),
                    entry(outcomes=[{"eax": 0}, {"cf": 1}]), entry(out={"eax": 1}, outcomes=[{"eax": 0}])):
            with self.assertRaises(cm.ModelError, msg=bad):
                cm.Model(CALLEE, bad)

    def test_targets_override_outcomes_only(self):
        with tempfile.TemporaryDirectory() as d:
            f = Path(d) / "m.json"
            f.write_text(json.dumps({"callees": {hex(CALLEE): entry(out={"eax": [0]}, **{"in": ["eax"]})},
                                     "targets": {f"{TARGET:#010x}": {hex(CALLEE): {"out": {"eax": [5]}}}}}))
            self.assertEqual(cm.load(TARGET, [CALLEE], f)[CALLEE].out, {"eax": [5]})
            self.assertEqual(cm.load(TARGET + 1, [CALLEE], f)[CALLEE].out, {"eax": [0]})
            with self.assertRaises(cm.ModelError):
                cm.load(TARGET, [CALLEE + 1], f)
            f.write_text(json.dumps({"callees": {hex(CALLEE): entry(**{"in": ["al"]})},
                                     "targets": {f"{TARGET:#010x}": {hex(CALLEE): {"in": []}}}}))
            with self.assertRaises(cm.ModelError):                      # an input dropped without evidence
                cm.load(TARGET, [CALLEE], f)
            f.write_text(json.dumps({"callees": {hex(CALLEE): entry(**{"in": ["al"]})},
                                     "targets": {f"{TARGET:#010x}": {hex(CALLEE): {
                                         "in": [], "keeps": ["esi"], "evidence": "0x00401000 overwrites al first"}}}}))
            m = cm.load(TARGET, [CALLEE], f)[CALLEE]
            self.assertEqual((m.inputs, m.keeps), ([], ("esi",)))

    def test_narrow_arguments_and_writes_through_an_argument(self):
        stack = struct.pack("<IIII", 0x401234, 0xAABBCC05, 0x500000, 0)
        read = lambda a, n: stack[a - 0x1000: a - 0x1000 + n]
        m = cm.Model(CALLEE, entry(args=["u8", "u32"], writes=[{"base": "arg2", "off": 4, "type": "u32", "values": [7]},
                                                                {"base": "arg3", "type": "u32", "values": [9]}]))
        self.assertEqual(m.observe(read, dict.fromkeys(cm.REGS, 0), 0x1000, (0x1000, 0x2000)), (5, 0x500000))
        got = list(m.effects(read, dict.fromkeys(cm.REGS, 0), m.outcome(1, 0), 0x1000))
        self.assertEqual(got, [(0x500004, struct.pack("<I", 7))])           # the null pointer is left alone
        with self.assertRaises(cm.ModelError):
            cm.Model(CALLEE, entry(writes=[{"base": "arg0", "type": "u32", "values": [7]}]))

    def test_texts_and_output_buffers(self):
        stack = bytearray(struct.pack("<III", 0x401234, 0x100C, 0x1010) + b"ab\0xyyyy")
        read = lambda a, n: bytes(stack[a - 0x1000: a - 0x1000 + n])
        m = cm.Model(CALLEE, entry(args=["str", "out"]))
        look = lambda stack_range: m.observe(read, dict.fromkeys(cm.REGS, 0), 0x1000, stack_range)
        first = look((0x1000, 0x2000))
        self.assertEqual(first[1], "stack")                                 # where the caller keeps it is its own
        stack[15] ^= 1                                                      # behind the 0: not part of the text
        self.assertEqual(look((0x1000, 0x2000)), first)
        stack[13] ^= 1
        self.assertNotEqual(look((0x1000, 0x2000)), first)
        self.assertEqual(look((0x8000, 0x9000))[1], 0x1010)

    def test_the_carry_is_an_input(self):
        m = cm.Model(CALLEE, entry(**{"in": ["cf"]}))
        for flags in (0x246, 0x247):
            self.assertEqual(m.observe(None, dict.fromkeys(cm.REGS, 0) | {"eflags": flags}, 0x1000, (0, 0)), (flags & 1,))

    def test_a_null_pointer_argument_and_a_returned_argument(self):
        stack = struct.pack("<III", 0x401234, 0, 0x500000)
        read = lambda a, n: stack[a - 0x1000: a - 0x1000 + n] if 0x1000 <= a < 0x2000 else self.fail("read of a null pointer")
        m = cm.Model(CALLEE, entry(args=["ptr:16", "u32"], out={"eax": ["arg2"]}))
        self.assertEqual(m.observe(read, dict.fromkeys(cm.REGS, 0), 0x1000, (0x1000, 0x2000)), (0, 0x500000))
        self.assertEqual(m.outcome(1, 0, arg=[0x401234, 0, 0x500000].__getitem__)[0]["eax"], 0x500000)
        m = cm.Model(CALLEE, entry(out={"edi": ["edi+0x160"]}))
        self.assertEqual(m.outcome(1, 0, at_call={"edi": 0x8943a0})[0]["edi"], 0x894500)

    def test_outcomes_belong_together(self):
        m = cm.Model(CALLEE, entry(outcomes=[
            {"eax": 0, "cf": 0, "writes": [{"addr": "0x700000", "type": "u8", "from": "eax"}]}, {"eax": 1, "cf": 1}]))
        seen = set()
        for seed in range(30):
            o = m.outcome(seed, 0)
            seen.add((o[0]["eax"], o[1]["cf"], tuple(m.effects(None, {}, o))))
        self.assertEqual(seen, {(0, 0, ((0x700000, b"\0"),)), (1, 1, ())})

    def test_writes(self):
        m = cm.Model(CALLEE, entry(writes=[{"addr": hex(VAR), "type": "u16", "op": "dec"},
                                           {"base": "edi", "off": 4, "bytes": 3},
                                           {"addr": "0x700000", "type": "i8", "values": [-1]}]))
        mem = {VAR: b"\x05\x00"}
        got = list(m.effects(lambda a, n: mem[a], {"edi": 0x1000}, m.outcome(1, 0)))
        self.assertEqual(got[0], (VAR, b"\x04\x00"))
        self.assertEqual((got[1][0], len(got[1][1])), (0x1004, 3))
        self.assertEqual(got[2], (0x700000, b"\xff"))

    def test_a_write_from_an_undeclared_register_takes_its_value_at_the_call(self):
        m = cm.Model(CALLEE, entry(writes=[{"addr": hex(VAR), "type": "u32", "from": "esi"}]))
        for invert in (False, True):
            self.assertEqual(list(m.effects(None, {"esi": 0x81E504}, m.outcome(1, 0, invert))),
                             [(VAR, (0x81E504).to_bytes(4, "little"))])

    def test_an_output_can_be_a_register_at_the_call(self):
        m = cm.Model(CALLEE, entry(out={"eax": "ecx"}, writes=[{"base": "ecx", "off": 0, "type": "u32", "from": "eax"}]))
        o = m.outcome(1, 0, True, {"ecx": 0x20001000})
        self.assertEqual(o[0]["eax"], 0x20001000)
        self.assertEqual(list(m.effects(None, {"ecx": 0x20001000}, o)), [(0x20001000, struct.pack("<I", 0x20001000))])
        with self.assertRaises(cm.ModelError):
            cm.Model(CALLEE, entry(out={"cf": "ecx"}))

    def test_the_repository_file_is_valid(self):
        data = json.loads(cm.FILE.read_text(encoding="utf-8"))
        for a, e in data["callees"].items():
            cm.Model(int(a, 16), e)
        for t, over in data["targets"].items():
            cm.load(int(t, 16), [int(a, 16) for a in over])


class Gate(unittest.TestCase):
    """Through the emulator gate: `mov eax, <n>; call callee; <tail>; ret` on both sides."""

    run_pair = base.OracleSoundnessTests.run_pair

    def pair(self, original, ours, spec="cdecl() -> u32", **model):
        def code(entry_, body):
            pre, tail = body
            out = bytearray(pre)
            out += b"\xE8" + struct.pack("<i", CALLEE - (entry_ + len(out) + 5)) + tail + b"\xC3"
            if entry_ == TARGET:
                out += b"\x90" * (CALLEE - TARGET - len(out)) + bytes.fromhex("a100000000c3")   # faults if it runs
            return bytes(out)
        models = {CALLEE: cm.Model(CALLEE, entry(**model))}
        with patch.object(cm, "load", return_value=models):
            return self.run_pair(code(TARGET, original), code(IMPL, ours), spec + f"; model={CALLEE:#x}")

    MOV5, MOV6 = bytes.fromhex("b805000000"), bytes.fromhex("b806000000")

    def test_same_call_passes_and_a_wrong_input_fails(self):
        contract = {"in": ["eax"], "out": {"eax": [0, 1]}, "keeps": ["ebx", "esi", "edi", "ebp"]}
        r = self.pair((self.MOV5, b""), (self.MOV5, b""), **contract)
        self.assertEqual(r["status"], "pass", r)
        self.assertTrue(any("these callees are not run" in w for w in r["warnings"]), r)
        self.assertEqual(self.pair((self.MOV5, b""), (self.MOV6, b""), **contract)["status"], "fail")

    def test_a_float_result_is_on_the_fpu_stack(self):
        store = b"\xD9\x1D" + struct.pack("<I", VAR)                         # fstp dword [VAR]
        other = b"\xDD\xD8\xD9\xEE" + store                                 # fstp st0; fldz; fstp dword [VAR]
        contract = {"out": {"eax": [0], "st0": [1.5, -2.25]}, "keeps": ["ebx", "esi", "edi", "ebp"]}
        self.assertEqual(self.pair((b"", store), (b"", store), **contract)["status"], "pass")
        self.assertEqual(self.pair((b"", store), (b"", other), **contract)["status"], "fail")

    def test_memory_at_the_call_is_an_input(self):
        # the store before the call against the same store after it: equal in the end, not at the call
        store = b"\x66\xC7\x05" + struct.pack("<I", VAR) + b"\x05\x00"
        contract = {"out": {"eax": [0, 1]}, "keeps": ["ebx", "esi", "edi", "ebp"]}
        self.assertEqual(self.pair((store, b""), (store, b""), **contract)["status"], "pass")
        self.assertEqual(self.pair((store, b""), (b"", store), **contract)["status"], "fail")

    def test_an_undeclared_output_that_matters_fails_the_contract(self):
        # the original stores edx, which the contract does not give
        store = b"\x89\x15" + struct.pack("<I", VAR)
        contract = {"out": {"eax": [7]}, "keeps": ["ebx", "esi", "edi", "ebp"]}
        r = self.pair((b"", store), (b"", store), **contract)
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("misses an output", r["mismatch"], r)

    def test_garbage_that_only_leaves_the_function_is_not_compared(self):
        # original: eax as the callee left it (undeclared); ours: 0. With eax declared this must fail.
        zero = b"\x31\xC0"
        keeps = {"keeps": ["ebx", "esi", "edi", "ebp"]}
        self.assertEqual(self.pair((b"", b""), (b"", b""), "cdecl() -> void", **keeps)["status"], "pass")
        self.assertEqual(self.pair((b"", b""), (b"", zero), "cdecl() -> u32", out={"eax": [7]}, **keeps)["status"], "fail")

    def test_a_value_kept_across_the_call_fails_even_if_the_model_does_not_change_it(self):
        load_ = b"\x0F\xB7\x05" + struct.pack("<I", VAR)
        early = b"\x53\x0F\xB7\x1D" + struct.pack("<I", VAR), b"\x89\xD8\x5B"
        contract = {"keeps": ["ebx", "esi", "edi", "ebp"]}
        r = self.pair((b"", load_), early, **contract)
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("after modelled call 1", r["mismatch"], r)
        self.assertEqual(self.pair(early, (b"", load_), **contract)["status"], "fail")
        self.assertEqual(self.pair(early, early, **contract)["status"], "pass")

    def test_a_string_copy_after_the_call_counts_as_reads(self):
        # rep movsb of 6 bytes (the emulator's fast path) against plain loads and stores
        at = lambda x: struct.pack("<I", x)
        copy = b"\x56\x57\xBE" + at(VAR) + b"\xBF" + at(VAR + 0x20) + b"\xB9\x06\0\0\0\xF3\xA4\x5F\x5E"
        plain = (b"\xA1" + at(VAR) + b"\xA3" + at(VAR + 0x20) + b"\x66\xA1" + at(VAR + 4) + b"\x66\xA3" + at(VAR + 0x24))
        contract = {"keeps": ["ebx", "esi", "edi", "ebp"]}
        for ours, want in ((copy, "pass"), (plain, "pass"), (b"", "fail")):
            r = self.pair((b"", copy), (b"", ours), "cdecl() -> void", **contract)
            self.assertEqual(r["status"], want, r)

    def test_a_global_the_callee_changes_must_be_read_again(self):
        # movzx eax, word [VAR] after the call against before it (kept in ebx)
        load_ = b"\x0F\xB7\x05" + struct.pack("<I", VAR)
        early = b"\x53\x0F\xB7\x1D" + struct.pack("<I", VAR), b"\x89\xD8\x5B"
        contract = {"keeps": ["ebx", "esi", "edi", "ebp"],
                    "writes": [{"addr": hex(VAR), "type": "u16", "values": [1, 2, 3]}]}
        self.assertEqual(self.pair((b"", load_), (b"", load_), **contract)["status"], "pass")
        self.assertEqual(self.pair((b"", load_), early, **contract)["status"], "fail")


    SEH_ON = bytes.fromhex("64a1000000005064892500000000")            # push fs:[0]; mov fs:[0], esp
    SEH_OFF = bytes.fromhex("59" "64890d00000000" "31c0")               # pop ecx; mov fs:[0], ecx; xor eax, eax

    def test_an_seh_head_at_the_call_is_not_an_input(self):
        contract = {"keeps": ["ebx", "esi", "edi", "ebp"]}
        out = self.pair((self.SEH_ON, self.SEH_OFF), (b"", bytes.fromhex("31c0")), **contract)
        self.assertEqual(out["status"], "pass", out)

    def test_a_body_that_never_returns_is_compared_up_to_its_nth_call(self):
        # mov [0x401800], n; call; jmp back to the store: only the value of the store differs
        store = lambda n: bytes.fromhex("c70500184000") + struct.pack("<I", n)
        back = bytes.fromhex("ebef")                                     # jmp -17: to the start of the store
        spec = "cdecl() -> void; stop=3"
        contract = {"keeps": ["ebx", "esi", "edi", "ebp"]}
        self.assertEqual(self.pair((store(5), back), (store(5), back), spec, **contract)["status"], "pass")
        self.assertEqual(self.pair((store(5), back), (store(6), back), spec, **contract)["status"], "fail")
        # one that returns after the same calls with the same memory is not the same body; the original's tail
        # counts its rounds down in ebx, so that it returns in the cases that start with a small one
        regs = "regs(ebx:u32[1..6]) -> (ebx); stop=3"
        again, never = bytes.fromhex("4b75ee"), bytes.fromhex("4bebee")   # dec ebx; jnz / jmp back to the store
        def ours(tail):     # push ebx; mov eax,[esp+8]; mov ebx,[eax+4]; push eax; <body>; pushfd; pop edx; pop eax; mov [eax+4],ebx; mov [eax+1c],edx; pop ebx
            return (bytes.fromhex("538b4424088b580450") + store(5), tail + bytes.fromhex("9c5a5889580489501c5b"))
        contract["keeps"] = ["eax", *contract["keeps"]]
        self.assertEqual(self.pair((store(5), again), ours(again), regs, **contract)["status"], "pass", self.pair((store(5), again), ours(again), regs, **contract))
        self.assertEqual(self.pair((store(5), again), ours(never), regs, **contract)["status"], "fail")


class SpecOption(unittest.TestCase):
    def test_stop_needs_a_model(self):
        self.assertEqual(parse("cdecl() -> void; model=0x53c8af; stop=4").stop, 4)
        for bad in ("cdecl() -> void; stop=4", "cdecl() -> void; model=0x53c8af; stop=0"):
            with self.assertRaises(SpecError):
                parse(bad)

    def test_parse(self):
        self.assertEqual(parse("cdecl() -> void; model=0x53c8af+0x53c8c8").models, (0x53C8AF, 0x53C8C8))
        for bad in ("5", "0x53c8af+0x53c8af", "0x20"):
            with self.assertRaises(SpecError):
                parse(f"cdecl() -> void; model={bad}")


class MismatchText(unittest.TestCase):
    def test_a_pointer_argument_is_printed(self):
        from gp4re.stubs import first_difference
        a, b = ("model 0x1", 5, ("ptr", b"ab")), ("model 0x1", 6, ("ptr", b"ab"))
        text = first_difference([a], [b])
        self.assertIn("0x5", text)
        self.assertIn("0x6", text)
        self.assertIn("ptr", text)


if __name__ == "__main__":
    unittest.main()
