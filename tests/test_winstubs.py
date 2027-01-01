"""Models of the window, message, timer, joystick and process calls (gp4re/winstubs.py). No game files needed."""
import struct
import unittest

from unicorn import x86_const as X

from gp4re.spec import SpecError, parse
from gp4re.stubs import STUBS, ImportStubs, Unsupported
from gp4re.winstubs import WINDOW_STUBS, WM_QUIT, RunEnds

from test_enum_callbacks import FakeUc


def stubs(env="", seed=1):
    uc = FakeUc()
    s = ImportStubs(uc, lambda a, n: None, (0x8000, 0x10000))
    s.env_pin = env
    s.reset(seed)
    return uc, s


class WindowStubTests(unittest.TestCase):
    def test_all_registered(self):
        self.assertTrue(set(WINDOW_STUBS) <= set(STUBS))

    def test_the_models_move_no_other_random_draw(self):
        _, a = stubs(seed=7)
        _, b = stubs("messages", seed=7)
        b.joy_num_devs(), b.time_kill_event(1), b.co_initialize_ex(0, 0)
        self.assertEqual([a.rng.random(), a.gdi_rng.random(), a.key_rng.random()],
                         [b.rng.random(), b.gdi_rng.random(), b.key_rng.random()])

    def test_equal_seeds_give_equal_results(self):
        runs = []
        for _ in range(2):
            uc, s = stubs(seed=11)
            runs.append([s.time_get_dev_caps(0x300, 8), uc.mem_read(0x300, 8), s.get_cursor_pos(0x310),
                         uc.mem_read(0x310, 8), s.palette_entries(1, 0, 256, 0x400), uc.mem_read(0x400, 1024)])
        self.assertEqual(*runs)

    def test_the_queue_is_empty_unless_asked_for(self):
        for seed in range(40):
            uc, s = stubs(seed=seed)
            uc.mem_write(0x300, b"\xcc" * 28)
            self.assertEqual(s.peek_message(0x300, 0, 0, 0, 0)[0], 0)
            self.assertEqual(uc.mem_read(0x300, 28), b"\xcc" * 28)
            with self.assertRaises(Unsupported):
                s.get_message(0x300, 0, 0, 0)

    def test_a_message_loop_ends_and_sees_what_it_peeked(self):
        seen = quits = errors = 0
        for seed in range(200):
            uc, s = stubs("messages", seed)
            for _ in range(100):
                if not s.peek_message(0x300, 0, 0, 0, 0)[0]:
                    break
                head = uc.mem_read(0x300, 28)
                got, _args = s.get_message(0x340, 0, 0, 0)
                if got == 0xFFFFFFFF:
                    errors += 1
                    continue
                self.assertEqual(uc.mem_read(0x340, 28), head)
                seen += 1
                if got == 0:
                    self.assertEqual(struct.unpack("<7I", head)[1], WM_QUIT)
                    quits += 1
            else:
                self.fail("the queue never empties")
        self.assertTrue(seen > 100 and quits and errors)

    def test_removing_peek_takes_the_message(self):
        uc, s = next(x for x in (stubs("messages", n) for n in range(50)) if len(x[1].messages) == 2)
        self.assertEqual([s.peek_message(0x300, 0, 0, 0, 1)[0] for _ in range(3)], [1, 1, 0])

    def test_exceptions_need_the_pin_and_are_logged(self):
        uc, s = stubs()
        with self.assertRaises(Unsupported):
            s.raise_exception(0xE06D7363, 1, 0, 0)
        uc, s = stubs("throw")
        uc.mem_write(0x300, struct.pack("<3I", 0x19930520, 0x9000, 0x5F0000))
        with self.assertRaises(RunEnds):
            s.raise_exception(0xE06D7363, 1, 3, 0x300)
        self.assertEqual(s.log, [("RaiseException", 0xE06D7363, 1, 3, 0x19930520, s._norm(0x9000), 0x5F0000)])

    def test_pins_are_known_to_the_specification(self):
        self.assertEqual(parse("cdecl() -> void; env=messages+throw").env, "messages+throw")
        with self.assertRaises(SpecError):
            parse("cdecl() -> void; env=message")

    def test_points_and_rectangles(self):
        uc, s = stubs()
        uc.mem_write(0x300, struct.pack("<4i", 0, 0, 640, 480))
        inside = [s.pt_in_rect(0x300, x & 0xFFFFFFFF, y)[0] for x, y in ((0, 0), (639, 479), (640, 0), (-1, 0), (0, 480))]
        self.assertEqual(inside, [1, 1, 0, 0, 0])
        uc.mem_write(0x320, struct.pack("<2i", 500, 400))
        s.screen_to_client(1, 0x320)
        x, y = struct.unpack("<2i", uc.mem_read(0x320, 8))
        self.assertEqual((500 - x, 400 - y), s.win_origin)

    def test_case_conversion_in_code_page_1252(self):
        uc, s = stubs()
        pairs = {ord("a"): ord("A"), ord("Z"): ord("Z"), 0xE9: 0xC9, 0xFF: 0x9F, 0xDF: 0xDF, 0xB5: 0xB5, 0x81: 0x81, 0: 0}
        for c, up in pairs.items():
            self.assertEqual(s.char_upper(c)[0], up, hex(c))
        uc.mem_write(0x12340, b"B\xe4r\0")
        self.assertEqual(s.char_upper(0x12340)[0], 0x12340)
        self.assertEqual(uc.mem_read(0x12340, 4), b"B\xc4R\0")
        s.char_lower(0x12340)
        self.assertEqual(uc.mem_read(0x12340, 4), b"b\xe4r\0")

    def test_loaded_images_can_be_examined_and_deleted(self):
        sizes = set()
        for seed in range(30):
            uc, s = stubs(seed=seed)
            uc.mem_write(0x12340, b"clouds.bmp\0")
            h, logged = s.load_image(0, 0x12340, 0, 0, 0, 0x2010)
            self.assertEqual(logged[1], "clouds.bmp")
            if h:
                sizes.add(s.dibs[h][1:])
                s.delete_gdi(h)
                self.assertNotIn(h, s.dibs)
            else:
                sizes.add(0)
        self.assertEqual(sizes, {0, (512, 512, 8), (256, 256, 8), (64, 64, 24)})

    def test_joystick_structures_keep_their_size_fields(self):
        for seed in range(30):
            uc, s = stubs(seed=seed)
            uc.mem_write(0x300, struct.pack("<2I", 52, 0xFF) + b"\xcc" * 48)
            code, _ = s.joy_get_pos_ex(0, 0x300)
            self.assertEqual(uc.mem_read(0x300, 8), struct.pack("<2I", 52, 0xFF))
            self.assertEqual(uc.mem_read(0x334, 4), b"\xcc" * 4)
            self.assertEqual(uc.mem_read(0x308, 44) == b"\xcc" * 44, code != 0)

    def test_file_times(self):
        uc, s = stubs()
        ticks = 125911584000000000 + 10_000_000 * (((31 + 28 + 9) * 86400) + 13 * 3600 + 47 * 60 + 33)   # 2000-01-01 ...
        uc.mem_write(0x300, struct.pack("<Q", ticks))
        uc.mem_write(0x310, b"\xcc" * 8)
        self.assertEqual(s.file_time_to_dos_date_time(0x300, 0x310, 0x314)[0], 1)
        date, guard, time, _ = struct.unpack("<4H", uc.mem_read(0x310, 8))
        self.assertEqual((date >> 9, date >> 5 & 15, date & 31), (20, 3, 9))          # 2000 was a leap year
        self.assertEqual((time >> 11, time >> 5 & 63, time & 31, guard), (13, 47, 16, 0xCCCC))
        uc.mem_write(0x300, bytes(8))                                                 # 1601
        self.assertEqual(s.file_time_to_dos_date_time(0x300, 0x310, 0x314)[0], 0)
        seen = set()
        for seed in range(40):
            uc, s = stubs(seed=seed)
            uc.mem_write(0x320, b"\xcc" * 8)
            ok = s.get_file_time(0x3000, 0, 0, 0x320)[0]
            self.assertEqual(uc.mem_read(0x320, 8) == b"\xcc" * 8, not ok)
            seen.add(ok)
        self.assertEqual(seen, {0, 1})

    def test_dispatch_pops_the_arguments(self):
        uc, s = stubs()
        uc.mem_write(0x8000, struct.pack("<13I", 0x1234, *([0] * 12)))
        uc.reg_write(X.UC_X86_REG_ESP, 0x8000)
        s.call("user32.dll!CreateWindowExA")
        self.assertEqual((uc.regs[X.UC_X86_REG_ESP], uc.regs[X.UC_X86_REG_EIP]), (0x8034, 0x1234))


if __name__ == "__main__":
    unittest.main()
