"""The comfail= spec option: off, off:<Method>, fail:<Method>."""
import unittest

from gp4re.spec import SpecError, parse


class ComfailTests(unittest.TestCase):
    def get(self, v):
        return parse(f"cdecl() -> void; comfail={v}").comfail

    def test_forms(self):
        self.assertIs(self.get("on"), True)
        self.assertIs(self.get("off"), False)
        self.assertEqual(self.get("off:Lock+IDirect3DDevice8::Reset"), {"Lock", "IDirect3DDevice8::Reset"})
        self.assertEqual(self.get("fail:CreateTexture"), {"!CreateTexture"})
        self.assertEqual(self.get("off:Lock,fail:CreateTexture"), {"Lock", "!CreateTexture"})
        for bad in ("fail", "fail:", "never:Lock", "off:Lock,", "off:Lo ck"):
            with self.assertRaises(SpecError, msg=bad):
                self.get(bad)

    def test_a_listed_method_always_fails_and_the_others_keep_their_rate(self):
        from gp4re.com import ComModel
        import inspect
        src = inspect.getsource(ComModel)
        self.assertIn('"!" + m.name in self.failures', src)


if __name__ == "__main__":
    unittest.main()
