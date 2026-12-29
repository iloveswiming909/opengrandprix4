"""IDirectInputDevice8A::GetDeviceState: a DIJOYSTATE is random bytes or what a driver would report."""
import random
import struct
import unittest

import gp4re.com  # noqa: F401  (com_dx is imported from there)
from gp4re.com_dx import device_state


class Model:
    def __init__(self, seed):
        self.rng, self.out = random.Random(seed), {}

    def put(self, a, data):
        self.out[a] = data


class DeviceStateTests(unittest.TestCase):
    def test_joystick(self):
        plausible = 0
        angles = {0xFFFFFFFF, *range(0, 36000, 4500)}
        for seed in range(200):
            m = Model(seed)
            self.assertIsNone(device_state(m, 0, (0x50, 0x1000), True))
            data = m.out[0x1000]
            self.assertEqual(len(data), 0x50)
            if set(struct.unpack_from("<4I", data, 0x20)) <= angles and set(data[0x30:]) <= {0, 0x80}:
                plausible += 1
        self.assertTrue(60 < plausible < 140, plausible)

    def test_other_sizes_and_failure(self):
        m = Model(1)
        device_state(m, 0, (256, 0x1000), True)
        self.assertEqual(m.out[0x1000], random.Random(1).randbytes(256))
        m = Model(1)
        device_state(m, 0, (0x50, 0x1000), False)
        self.assertEqual(m.out, {})


if __name__ == "__main__":
    unittest.main()
