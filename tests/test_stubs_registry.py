"""Registry import model: seeded machine values and values written by the run."""
import struct
import unittest

from gp4re.stubs import REG_BINARY, REG_SZ, STUBS, ImportStubs


class FakeUc:
    def __init__(self):
        self.mem = bytearray(0x10000)

    def mem_read(self, a, n):
        return bytes(self.mem[a:a + n])

    def mem_write(self, a, data):
        self.mem[a:a + len(data)] = data


class RegistryStubTests(unittest.TestCase):
    def setUp(self):
        self.uc = FakeUc()
        self.s = ImportStubs(self.uc, lambda a, n: None, (0x8000, 0x10000))

    def put(self, a, text):
        self.uc.mem_write(a, text.encode("latin1") + b"\0")
        return a

    def open_key(self, hkey, sub, out=0x700):
        self.put(0x100, sub)
        for _ in range(32):
            eax, _ = self.s.reg_open_key_ex(hkey, 0x100, 0, 1, out)
            if eax == 0:
                return struct.unpack("<I", self.uc.mem_read(out, 4))[0]
        self.fail(f"RegOpenKeyExA never succeeded for {sub}")

    def audio_key(self):
        h = self.open_key(0x80000002, "Software")
        h = self.open_key(h, "Infogrames")
        h = self.open_key(h, "Grand Prix 4")
        return self.open_key(h, "Audio")

    def query(self, hkey, name, data=0x1000, pcb=0x1100, capacity=0x80, ptype=0x1200):
        self.put(0x180, name)
        self.uc.mem_write(pcb, struct.pack("<I", capacity))
        self.uc.mem_write(data, b"\xcc" * 0x80)
        return self.s.reg_query_value_ex(hkey, 0x180, 0, ptype, data, pcb)

    def test_registered(self):
        self.assertEqual(STUBS["advapi32.dll!RegQueryValueExA"][0], 6)

    def test_machine_values_are_seeded_both_ways(self):
        audio = "hkey_local_machine\\software\\infogrames\\grand prix 4\\audio"
        directx = "hkey_local_machine\\software\\microsoft\\directx"
        seen = {name: set() for name in ("guid", "desc", "module", "eax")}
        dx = set()
        for seed in range(80):
            self.s.reset(seed)
            for name in seen:
                seen[name].add((audio, name) in self.s.reg_machine)
            dx.add((directx, "dx8sdk samples path") in self.s.reg_machine)
        self.assertTrue(all(v == {False, True} for v in seen.values()), seen)
        self.assertEqual(dx, {False, True})

    def test_gp4_guid_query_writes_type_data_and_size(self):
        audio_path = "hkey_local_machine\\software\\infogrames\\grand prix 4\\audio"
        seed = next(k for k in range(80) if (audio_path, "guid") in self._machine(k))
        self.s.reset(seed)
        h = self.audio_key()
        eax, _ = self.query(h, "GUID", capacity=0x10)
        dwtype, raw = self.s.reg_machine[(audio_path, "guid")]
        self.assertEqual(eax, 0)
        self.assertEqual(dwtype, REG_BINARY)
        self.assertEqual(self.uc.mem_read(0x1000, len(raw)), raw)
        self.assertEqual(struct.unpack("<I", self.uc.mem_read(0x1100, 4))[0], len(raw))
        self.assertEqual(struct.unpack("<I", self.uc.mem_read(0x1200, 4))[0], REG_BINARY)

    def _machine(self, seed):
        other = ImportStubs(FakeUc(), lambda a, n: None, (0x8000, 0x10000))
        other.reset(seed)
        return other.reg_machine

    def test_missing_value_is_file_not_found_and_writes_nothing(self):
        audio_path = "hkey_local_machine\\software\\infogrames\\grand prix 4\\audio"
        seed = next(k for k in range(80) if (audio_path, "desc") not in self._machine(k))
        self.s.reset(seed)
        h = self.audio_key()
        eax, _ = self.query(h, "Desc")
        self.assertEqual(eax, 2)
        self.assertEqual(self.uc.mem_read(0x1000, 0x80), b"\xcc" * 0x80)
        self.assertEqual(struct.unpack("<I", self.uc.mem_read(0x1100, 4))[0], 0x80)

    def test_short_buffer_reports_the_required_size(self):
        audio_path = "hkey_local_machine\\software\\infogrames\\grand prix 4\\audio"
        seed = next(k for k in range(80) if (audio_path, "desc") in self._machine(k))
        self.s.reset(seed)
        h = self.audio_key()
        raw = self.s.reg_machine[(audio_path, "desc")][1]
        eax, _ = self.query(h, "Desc", capacity=max(0, len(raw) - 1))
        self.assertEqual(eax, 234)
        self.assertEqual(struct.unpack("<I", self.uc.mem_read(0x1100, 4))[0], len(raw))
        self.assertEqual(self.uc.mem_read(0x1000, 0x80), b"\xcc" * 0x80)

    def test_written_value_survives_close_and_reopen(self):
        h = self.open_key(0x80000002, "Software\\GP4-test")
        self.put(0x180, "Mode")
        self.uc.mem_write(0x2000, b"on\0")
        for _ in range(16):
            eax, _ = self.s.reg_set_value_ex(h, 0x180, 0, REG_SZ, 0x2000, 3)
            if eax == 0:
                break
        self.assertEqual(eax, 0)
        self.assertEqual(self.s.reg_close_key(h)[0], 0)
        h = self.open_key(0x80000002, "software\\gp4-TEST")
        eax, _ = self.query(h, "mode", capacity=3)
        self.assertEqual(eax, 0)
        self.assertEqual(self.uc.mem_read(0x1000, 3), b"on\0")
        self.assertEqual(struct.unpack("<I", self.uc.mem_read(0x1200, 4))[0], REG_SZ)

    def test_audio_key_is_absent_after_enumeration_finds_no_usable_device(self):
        h = self.open_key(0x80000002, "Software")
        h = self.open_key(h, "Infogrames")
        h = self.open_key(h, "Grand Prix 4")
        self.put(0x100, "Audio")
        self.s.dsound_usable = False
        for _ in range(16):
            eax, _ = self.s.reg_open_key_ex(h, 0x100, 0, 1, 0x700)
            self.assertEqual(eax, 2)

    def test_audio_key_can_open_after_a_usable_device_is_enumerated(self):
        self.s.dsound_usable = True
        h = self.audio_key()
        self.assertIn(h, self.s.reg_keys)

    def test_invalid_handle_and_missing_output_size(self):
        self.put(0x180, "GUID")
        self.assertEqual(self.s.reg_query_value_ex(0xdead, 0x180, 0, 0, 0x1000, 0x1100)[0], 6)
        h = self.open_key(0x80000002, "Software")
        self.s.reg_written[(self.s.reg_paths[h], "guid")] = (REG_BINARY, b"x")
        self.assertEqual(self.s.reg_query_value_ex(h, 0x180, 0, 0, 0x1000, 0)[0], 87)


if __name__ == "__main__":
    unittest.main()
