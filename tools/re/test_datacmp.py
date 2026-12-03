"""Tests for datacmp.py's placement by name and its thunk-aware pointer compare (no client.exe needed)."""
import os
import struct
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import datacmp  # noqa: E402


class FakeImage:
    """A flat image: va BASE.. maps to data[0..]."""
    BASE = 0x401000

    def __init__(self, data):
        self.data = data

    def offset(self, va):
        off = va - self.BASE
        return off if 0 <= off < len(self.data) else None


class TestPlainUnknown(unittest.TestCase):
    def addr(self, name):
        m = datacmp.PLAIN_UNKNOWN.match(name)
        return int(m.group(1) or m.group(2), 16) if m else None

    def test_c_name(self):
        self.assertEqual(self.addr('_Unknown_B7DB60'), 0xB7DB60)

    def test_cpp_global(self):
        self.assertEqual(self.addr('?Unknown_B08C90@@3HB'), 0xB08C90)
        self.assertEqual(self.addr('?Unknown_BAE854@@3PAPBDA'), 0xBAE854)

    def test_not_function_statics(self):
        self.assertIsNone(self.addr('_?HORIZON_SCALE_4@?1??Unknown_470F80@LandClass@@IAEXPAE00@Z@4MB'))
        self.assertIsNone(self.addr('?Unknown_B08C90@Foo@@2HB'))   # a class static: not by this rule
        self.assertIsNone(self.addr('_Unknown_B7DB60x'))


class TestThunkTarget(unittest.TestCase):
    def test_jmp(self):
        # jmp rel32 at 0x401000 to 0x847630
        rel = 0x847630 - (0x401000 + 5)
        img = FakeImage(b'\xE9' + struct.pack('<i', rel) + b'\xCC' * 3)
        self.assertEqual(datacmp.thunk_target(img, 0x401000), 0x847630)

    def test_backward_jmp(self):
        img = FakeImage(b'\x90' * 16 + b'\xE9' + struct.pack('<i', -0x15))
        self.assertEqual(datacmp.thunk_target(img, 0x401010), 0x401000)

    def test_not_a_thunk(self):
        img = FakeImage(b'\x55\x8B\xEC\x00\x00\x00')
        self.assertIsNone(datacmp.thunk_target(img, 0x401000))
        self.assertIsNone(datacmp.thunk_target(img, 0x900000))   # outside the image
        self.assertIsNone(datacmp.thunk_target(FakeImage(b'\xE9\x00'), 0x401000))   # truncated


class TestSectionRule(unittest.TestCase):
    def test_agreeing_anchors(self):
        # Default_Speed at +4 -> 0xB04AF0 and Default_Lead at +8 -> 0xB04AF4: offset 0 is 0xB04AEC
        self.assertEqual(datacmp.section_anchor([(4, 0xB04AF0), (8, 0xB04AF4)]), 0xB04AEC)

    def test_disagreeing_anchors(self):
        self.assertIsNone(datacmp.section_anchor([(4, 0xB04AF0), (8, 0xB04AF8)]))

    def test_client_section(self):
        class Img:
            sections = {'.rdata': (0xAE7000, 0x84B41, 0, 0), '.data': (0xB6C000, 0xD7000, 0, 0)}
        self.assertEqual(datacmp.client_section(Img, 0xB04AF0), '.rdata')
        self.assertEqual(datacmp.client_section(Img, 0xB90F38), '.data')
        self.assertIsNone(datacmp.client_section(Img, 0x401000))


if __name__ == '__main__':
    unittest.main()
