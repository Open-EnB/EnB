"""Tests for appfile.py match's verify-way compile and marker pick, and attempts.py check's address matching.

    python tools/test_appfile_attempts.py
"""
import os
import re
import sys
import types
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, 'vc6'))
sys.path.insert(0, os.path.join(HERE, 're'))

import appfile  # noqa: E402
import attempts  # noqa: E402

ROOT = os.path.dirname(HERE)


class FakeImg:
    def __init__(self, base, data):
        self.base, self.data = base, data

    def offset(self, va):
        o = va - self.base
        return o if 0 <= o < len(self.data) else None


def args(draft, **kw):
    a = dict(draft=draft, I=[], D=[], flags=appfile.APP_FLAGS, own_way=False)
    a.update(kw)
    return types.SimpleNamespace(**a)


class VerifyWay(unittest.TestCase):
    def test_tree_file_compiles_verify_way(self):
        self.assertTrue(appfile.verify_way(args(os.path.join(ROOT, 'app', 'client', 'co.cpp'))))
        self.assertTrue(appfile.verify_way(args(os.path.join(ROOT, 'app', 'client', 'co.cpp'), I=['auto'])))

    def test_other_cases_keep_own_way(self):
        co = os.path.join(ROOT, 'app', 'client', 'co.cpp')
        self.assertFalse(appfile.verify_way(args(os.path.join(ROOT, '.work', 'x', 'co.cpp'))))
        self.assertFalse(appfile.verify_way(args(co, I=['app'])))
        self.assertFalse(appfile.verify_way(args(co, D=['X'])))
        self.assertFalse(appfile.verify_way(args(co, flags='/c')))
        self.assertFalse(appfile.verify_way(args(co, own_way=True)))


class PickMarker(unittest.TestCase):
    def test_overloads_pick_by_bytes_not_order(self):
        img = FakeImg(0x1000, b'\xAA\xAA' + b'\x00' * 14 + b'\xBB\xBB')
        addrs = [0x1000, 0x1010]
        self.assertEqual(appfile.pick_marker(addrs, re.escape(b'\xBB\xBB'), 2, img), 0x1010)
        self.assertEqual(addrs, [0x1000])
        self.assertEqual(appfile.pick_marker(addrs, re.escape(b'\xCC\xCC'), 2, img), 0x1000)
        self.assertIsNone(appfile.pick_marker(addrs, b'', 0, img))

    def test_no_match_prefers_pattern_hit(self):
        img = FakeImg(0x1000, b'\x00' * 32)
        self.assertEqual(appfile.pick_marker([0x1000, 0x1010], re.escape(b'\xCC'), 1, img, [0x1010]), 0x1010)

    def test_object_exact(self):
        rows = [{'status': 'exact', 'addresses': ['0x401000']}, {'status': 'multiple', 'addresses': ['0x402000', '0x403000']},
                {'status': 'short', 'addresses': []}, {'status': 'nomatch', 'addresses': ['0x404000']}]
        self.assertEqual(appfile.object_exact(None, [], rows), {0x401000, 0x402000, 0x403000})


class AttemptsByAddress(unittest.TestCase):
    def row(self, addr, sym, file):
        return {'address': addr, 'symbol': sym, 'file': file}

    def test_address_matches(self):
        r = self.row('0x5A1000', 'Foo::Unknown_68', 'app/client/other.cpp')
        self.assertTrue(attempts.touches(r, 'x', {'0x5A1000'}, 'app/client/viewbttn.cpp'))

    def test_unqualified_name_of_other_file_does_not(self):
        r = self.row('0x5A1000', 'Foo::Unknown_68', 'app/client/other.cpp')
        text = 'void ViewButton::Unknown_68() {}\nFoo::Unknown_68();'
        self.assertFalse(attempts.touches(r, text, set(), 'app/client/viewbttn.cpp'))

    def test_qualified_name_in_own_file(self):
        r = self.row('0x5A1000', 'ViewButton::Unknown_68', 'app\\client\\viewbttn.cpp')
        self.assertTrue(attempts.touches(r, 'void ViewButton::Unknown_68()', set(),
                                         os.path.join(ROOT, 'app', 'client', 'viewbttn.cpp')))
        self.assertFalse(attempts.touches(r, 'void Other::Unknown_68()', set(),
                                          os.path.join(ROOT, 'app', 'client', 'viewbttn.cpp')))


if __name__ == '__main__':
    unittest.main()
