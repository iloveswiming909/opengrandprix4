"""DirectPlay sessions and DirectInput effect information: the models answer at their real vtable slots."""
import unittest

from gp4re import com  # noqa: F401  (first: it imports the other two at its end)
from gp4re import com_dp, com_dx


class Slots(unittest.TestCase):
    def test_directplay(self):
        slot = lambda off: com_dp.DIRECTPLAY4A[off // 4]
        for off, name, n in ((0x18, "CreatePlayer", 6), (0x38, "GetCaps", 2), (0x60, "Open", 2),
                             (0x8C, "EnumConnections", 4), (0x98, "InitializeConnection", 2)):
            self.assertEqual((slot(off).name, slot(off).n, slot(off).unsupported), (name, n, None))
        self.assertIn(0x8877015E, slot(0x60).fails)          # 0x00506eff repeats the call for it

    def test_effect_info(self):
        m = com_dx.DIDEVICE8[0x50 // 4]
        self.assertEqual((m.name, m.n, m.unsupported), ("GetEffectInfo", 2, None))


if __name__ == "__main__":
    unittest.main()
