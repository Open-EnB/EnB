"""Tests for emitorder.py: both rules without a compiler, and on the host VC6 (skipped without it).

    python -m unittest discover -s tools/vc6 -p "test_emitorder.py"
"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import emitorder  # noqa: E402


def have_vc6():
    try:
        return os.path.exists(os.path.join(emitorder.lagmodel.vc6_root(), 'VC98', 'BIN', 'C2.DLL'))
    except Exception:
        return False


class Rules(unittest.TestCase):
    def test_inline_behind_its_first_user_or_at_its_own_body(self):
        refs = {'f0': ['early', 'late']}
        order = emitorder.emit({'early': 0, 'f0': 1, 'f1': 2, 'late': 3, 'f2': 4}, refs, ['f0', 'f1', 'f2'])
        self.assertEqual(order, ['f0', 'early', 'f1', 'late', 'f2'])

    def test_an_inline_nobody_needs_is_not_emitted(self):
        self.assertEqual(emitorder.emit({'a': 0, 'f': 1}, {}, ['f']), ['f'])

    def test_waves_then_the_work_list(self):
        members = {'A': [('a0', 'i'), ('a1', 'o')], 'B': [('b0', 'i')]}
        refs = {('A', 'a0'): [('B', 'b0')], ('A', 'a1'): [], ('B', 'b0'): [], (None, 'f'): []}
        uses = [[((None, 'f'), 'int'), (('A', 'a1'), 'int'), (('A', 'a0'), 'int')]]
        got = [k if isinstance(k, str) else k[0][1] for k in emitorder.parse_order(members, refs, uses)]
        self.assertEqual(got, ['u0', 'a0', 'b0', 'f', 'a1'])

    def test_misplaced(self):
        self.assertEqual(emitorder.misplaced('abcd', 'abcd'), 0)
        self.assertEqual(emitorder.misplaced('abcd', 'bcda'), 1)
        self.assertEqual(emitorder.misplaced('abcd', 'abc'), 1)


@unittest.skipUnless(have_vc6(), 'no host VC6')
class Compiler(unittest.TestCase):
    def test_random_programs(self):
        for rule, right, count, nulls in emitorder.check(12, 100):
            self.assertEqual(right, count, rule)
            self.assertLess(min(nulls.values()), count, rule)


if __name__ == '__main__':
    unittest.main()
