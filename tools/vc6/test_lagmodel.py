"""Tests for lagmodel.py: the merge rule (no compiler) and the model's rules on the host VC6 (skipped without it).

    python -m unittest discover -s tools/vc6 -p "test_lagmodel.py"
"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import lagmodel  # noqa: E402


def plain(n, uses=None, mass=1.0):
    uses = uses or {}
    return [('f%d' % k, mass, uses.get(k, [])) for k in range(n)]


class PredictTests(unittest.TestCase):
    def test_behind_first_user_when_nothing_is_ahead(self):
        out = lagmodel.predict([('m', 1)], plain(5, {2: ['m']}))
        self.assertEqual(out, ['f0', 'f1', 'f2', 'm', 'f3', 'f4'])

    def test_threshold_does_not_depend_on_an_earlier_use(self):
        pch = [('pad', 3.5), ('m', 1)]
        a = lagmodel.predict(pch, plain(8, {0: ['m']}))
        b = lagmodel.predict(pch, plain(8, {2: ['m']}))
        self.assertEqual(a, b)
        self.assertEqual(a.index('m'), a.index('f3') + 1)

    def test_a_later_use_wins(self):
        out = lagmodel.predict([('pad', 1.5), ('m', 1)], plain(8, {5: ['m']}))
        self.assertEqual(out.index('m'), out.index('f5') + 1)

    def test_members_chain_by_mass_and_unused_ones_count(self):
        pch = [('pad', 2.5), ('m1', 2), ('unused', 3), ('m2', 1)]
        out = lagmodel.predict(pch, plain(12, {0: ['m1', 'm2']}))
        self.assertEqual(out.index('m1'), out.index('f2') + 1)
        self.assertEqual(out.index('m2'), out.index('f7') + 1)
        self.assertNotIn('unused', out)

    def test_main_mass_sets_the_pace(self):
        pch = [('pad', 6.5), ('m', 1)]
        light = lagmodel.predict(pch, plain(10, {0: ['m']}, mass=1.0))
        heavy = lagmodel.predict(pch, plain(10, {0: ['m']}, mass=2.0))
        self.assertLess(heavy.index('m'), light.index('m'))

    def test_past_the_end(self):
        out = lagmodel.predict([('pad', 50), ('m', 1)], plain(4, {0: ['m']}))
        self.assertEqual(out[-1], 'm')

    def test_out_of_order(self):
        addrs = {'a': [0x100], 'b': [0x200], 'c': [0x300], 'x': [0x150], 'd': [0x400]}
        rows = [('a', True, 1), ('b', True, 1), ('c', True, 1), ('x', False, 1), ('d', True, 1)]
        self.assertEqual(lagmodel.out_of_order(rows, addrs), ['x'])

    def test_with_pads(self):
        text = '// x\n#include "a.h"\n#include "b.h"\nint f();'
        self.assertEqual(lagmodel.with_pads(text, 3, None, 'p.h').split('\n')[1], '#include "p.h"')
        self.assertEqual(lagmodel.with_pads(text, 3, '#include "b.h"', 'p.h').split('\n')[2], '#include "p.h"')
        self.assertEqual(lagmodel.with_pads(text, 0, None, 'p.h'), text)


def have_vc6():
    try:
        root = lagmodel.vc6_root()
        return bool(root) and os.path.exists(os.path.join(root, 'VC98', 'BIN', 'CL.EXE'))
    except Exception:
        return False


@unittest.skipUnless(have_vc6(), 'needs the host VC6 (vc6config vc6_root)')
class CompilerTests(unittest.TestCase):
    def test_every_rule_holds(self):
        failed = [(rule, detail) for rule, ok, detail in lagmodel.check() if not ok]
        self.assertEqual(failed, [])


if __name__ == '__main__':
    unittest.main()
