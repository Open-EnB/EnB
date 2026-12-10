"""Tests for lensweep.py's pure parts (no compiler): the length list, an object's retail span, the class folders.

    python -m unittest discover -s tools/vc6 -p "test_lensweep.py"
"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import lensweep  # noqa: E402


class LensweepPure(unittest.TestCase):
    def test_lens(self):
        self.assertEqual(lensweep.parse_lens('4-6,20, 33'), [4, 5, 6, 20, 33])

    def test_span_drops_a_guest(self):
        # three functions together, one an update put far below (a guest): the span is the three's, widened
        lo, hi = lensweep.own_span([0x4297A0, 0x60D750, 0x60D760, 0x60D770])
        self.assertEqual((lo, hi), (0x60D750 - lensweep.SPAN_MARGIN, 0x60D770 + lensweep.SPAN_MARGIN))
        self.assertIsNone(lensweep.own_span([]))

    def test_class_dir(self):
        self.assertTrue(lensweep.class_dir('R', '', 7).endswith('ALL_L7'))
        self.assertTrue(lensweep.class_dir('R', 'LIB,PATH', 7).endswith('LIB+PATH_L7'))

    def test_code_string(self):
        self.assertEqual(lensweep.code_string(['a', 'b', 'a', None]), '010-')


if __name__ == '__main__':
    unittest.main()
