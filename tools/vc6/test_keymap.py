"""Tests for keymap.py's text and solver side (no VM): positions, rendering, listings, windows, the solver.

    python -m unittest discover -s tools/vc6 -p "test_keymap.py"
"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import keymap  # noqa: E402
import keyshift  # noqa: E402

UNIT = '\n'.join([
    '#line 1 "e:\\\\build\\\\beta\\\\G\\\\app\\\\client\\\\x.cpp"',
    '#line 1 "e:\\\\build\\\\beta\\\\G\\\\app\\\\client\\\\a.h"',
    'struct A { int a; };',
    '#line 1 "e:\\\\build\\\\beta\\\\G\\\\app\\\\client\\\\b.h"',
    'int b;',
    '#line 3 "e:\\\\build\\\\beta\\\\G\\\\app\\\\client\\\\x.cpp"',
    'int f()',
    '{ return 1; }',
    'int g() { return 2; }',
])


def unit():
    srcmap = []
    lines, bounds, _ = keyshift.faithful(UNIT, srcmap=srcmap)
    return lines, bounds, srcmap


class TextTests(unittest.TestCase):
    def test_srcmap_rows_follow_the_lines(self):
        lines, bounds, srcmap = unit()
        self.assertEqual(len(lines), len(srcmap))
        i = lines.index('int f()')
        self.assertEqual(srcmap[i][1:], (3, True))
        self.assertTrue(srcmap[i][0].endswith('x.cpp'))
        self.assertFalse(srcmap[i + 1][2])        # `{` after `int f()`: a statement is open

    def test_positions(self):
        lines, bounds, srcmap = unit()
        self.assertEqual(keymap.resolve('0', lines, bounds, srcmap), 0)
        self.assertEqual(keymap.resolve('E', lines, bounds, srcmap), len(lines))
        self.assertEqual(lines[keymap.resolve('@3', lines, bounds, srcmap)], 'int f()')
        self.assertEqual(lines[keymap.resolve('@4', lines, bounds, srcmap)], 'int g() { return 2; }')
        self.assertEqual(lines[keymap.resolve('@b.h#1', lines, bounds, srcmap)], 'int b;')
        with self.assertRaises(SystemExit):
            keymap.resolve('i%d' % (lines.index('int f()') + 1), lines, bounds, srcmap)

    def test_render_inserts_before_the_index(self):
        out = keymap.render(['a', 'b'], [(1, 2), (2, 1)], 'v').split('\n')
        self.assertEqual(out[0], 'a')
        self.assertEqual(out[1].count('extern int KMAP_v_0_'), 2)
        self.assertEqual(out[2], 'b')
        self.assertIn('KMAP_v_1_000', out[3])

    def test_listing_and_names(self):
        asm = ['?f@@YAHXZ PROC NEAR\t\t\t; f, COMDAT', '\tpush\t-1', '; 12   : {', '?f@@YAHXZ ENDP',
               '??0A@@QAE@H@Z PROC NEAR\t\t\t; A::A, COMDAT', '\tret\t4', '??0A@@QAE@H@Z ENDP']
        self.assertEqual(keymap.listing_defs(asm, shift_lines=1), {'?f@@YAHXZ': 10})
        self.assertEqual(keymap.proc_names(asm)['??0A@@QAE@H@Z'], 'A::A')
        lines = ['struct A {', 'A(int x);', '};', 'A::A(int x)', '{ }']
        srcmap = [('x', 1, True), ('x', 2, False), ('x', 3, False), ('x', 4, True), ('x', 5, False)]
        self.assertEqual(keymap.find_by_name('A::A', lines, srcmap), 3)

    def test_targets_and_candidates(self):
        t = keymap.parse_targets('NOT EXACT without pads: 1\n  co 0x6FB1E0 exact at 21 shifts\n'
                                 'exact now (shift-sensitive, fragile): 1\n  gadget 0x65F780 49\n')
        self.assertEqual(t, [('co', '0x6FB1E0', 'target'), ('gadget', '0x65F780', 'fragile')])
        c = keymap.parse_candidates('| app/client/aux_roots.h | +3 keys | ... |\nmoney.h 2\n')
        self.assertEqual(c, [('aux_roots.h', 3), ('money.h', 2)])

    def test_header_spans(self):
        bounds = [(0, 'x.cpp', 1), (2, 'a.h', 1), (5, 'b.h', 1), (7, 'a.h', 9), (9, 'x.cpp', 3)]
        sp = keymap.header_spans(bounds, 20)
        self.assertEqual(sp['a.h'], (2, 9))
        self.assertEqual(sp['b.h'], (5, 7))


class ConfirmTests(unittest.TestCase):
    def test_variants(self):
        raw = {'x': {'n_lines': 20, 'bounds': [(0, 'x.cpp', 1), (2, 'a.h', 1), (5, 'b.h', 1), (7, 'a.h', 9),
                                               (9, 'x.cpp', 3)]},
               'y': {'n_lines': 9, 'bounds': [(0, 'y.cpp', 1), (3, 'b.h', 1), (6, 'y.cpp', 2)]}}
        v = keymap.confirm_variants('a.h=3,x.cpp=-2,b.h=65', raw)
        self.assertEqual(v, {'x': 'i7:1,i9:3,i9:62', 'y': 'i6:1'})


class DefkeysTests(unittest.TestCase):
    def test_rows_take_the_marker_cost_off(self):
        # markers cost 3 keys each; blocks of 5 and 7 keys follow the two calibration markers
        keys = {0: 100, 1: 103, 2: 106, 3: 114, 4: 124}
        rows = keymap.defkeys_rows([(0, 0, 0, 'cal'), (1, 0, 0, 'start'), (2, 10, 1, 'a'), (3, 20, 2, 'b'),
                                    (4, 30, None, 'end')], keys)
        self.assertEqual([(r[0], r[2], r[3]) for r in rows[2:]], [(10, 0, 5), (20, 5, 7), (30, 12, 0)])


class SolverTests(unittest.TestCase):
    def pairs(self):
        W = frozenset
        # file u: t1 (not exact, window 3..4, position-free), f1 (fragile, window 0..5); file v: t2 (window 3, 40)
        return [keymap.Pair('u', '0x1', 'target', 100, {0: W({3, 4}), 90: W({3, 4})}),
                keymap.Pair('u', '0x2', 'fragile', 50, {0: W(range(6)), 40: W(range(6))}),
                keymap.Pair('v', '0x3', 'target', 100, {0: W({3, 40}), 80: W({3, 40})}),
                keymap.Pair('v', '0x4', 'target', 100, {0: W({7}), 30: W({9})})]

    def units(self):
        return {'u': {'shared.h': (0, 10), 'late.h': (60, 70)}, 'v': {'shared.h': (0, 20), 'own.h': (50, 60)}}

    def test_verdicts(self):
        p = self.pairs()
        self.assertEqual(p[0].verdict([]), 'not')
        self.assertEqual(p[0].verdict([(10, 3)]), 'exact')
        self.assertEqual(p[0].verdict([(10, 1), (70, 2)]), 'exact')       # one region: the sum
        self.assertEqual(p[1].verdict([(70, 63)]), 'exact')                # after its definition: untouched
        self.assertEqual(p[3].verdict([(20, 7)]), 'unknown')               # between two different windows
        self.assertEqual(p[3].verdict([(10, 7), (40, 2)]), 'unknown')      # two regions
        self.assertEqual(p[3].verdict([(40, 9)]), 'exact')

    def test_singles_find_the_shared_header(self):
        s = keymap.solve_singles(self.pairs(), self.units())
        f, b, u, h, m = s[0]
        self.assertEqual((h, m), ('shared.h', 3))
        self.assertEqual(sorted(p.addr for p in f), ['0x1', '0x3'])
        self.assertFalse(b)

    def test_pairs_combine(self):
        pairs, units = self.pairs(), self.units()
        combos = keymap.solve_pairs(pairs, units, keymap.group_singles(keymap.solve_singles(pairs, units)))
        self.assertTrue(all(not c[1] for c in combos))

    def test_bisection(self):
        positions = [(i * 10, str(i)) for i in range(9)]
        brk = 5                                    # the window changes between positions 4 and 5

        def sig(addr, i):
            return (i >= brk,)
        intervals, breaks = [('0x1', 0, 8)], []
        while intervals:
            probes, intervals, found = keymap.bisect_plan(positions, sig, {'0x1': [3]}, intervals)
            breaks += found
            intervals = keymap.bisect_step(positions, sig, intervals)
        self.assertEqual(breaks, [('0x1', 4, 5)])
        self.assertEqual(keymap.spread(range(10), 3), [0, 4, 9])


if __name__ == '__main__':
    unittest.main()
