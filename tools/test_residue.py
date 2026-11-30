"""Tests for tools/vc6/residue.py (D1's proposal b, D279 as revised): the shift arithmetic, the window analysis and
pad-held.json's writing, on made-up results (no VM).

    python -m unittest discover -s tools -p "test_*.py"

Standard library only.
"""
import json
import os
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, 'vc6'))
import pairs_cmp  # noqa: E402
import residue  # noqa: E402


def result(n, found, fp=None):
    return {'n': n, 'found': found, 'fp': fp or {f: {'f1': ['h']} for f in found}}


class Shifts(unittest.TestCase):
    def test_n_for_and_back(self):
        # the header costs n + 2 keys: shift 0 is n = 62 (the plain build), shift 2 uses 64 (never an empty enum)
        self.assertEqual(residue.n_for(0), 62)
        self.assertEqual(residue.n_for(2), 64)
        for s in range(64):
            self.assertEqual(residue.shift_of(residue.n_for(s)), s)
            self.assertEqual(residue.shift_of(residue.n_for(s) + 64), s)
            self.assertTrue(1 <= residue.n_for(s) <= 64)

    def test_parse_shifts(self):
        self.assertEqual(residue.parse_shifts('0-3,7,2'), [0, 1, 2, 3, 7])
        self.assertEqual(residue.parse_shifts(''), [])


class Analyse(unittest.TestCase):
    def setUp(self):
        self.res = {62: result(62, {'co': ['0x1', '0x2'], 'b': ['0x9']}),          # shift 0
                    63: result(63, {'co': ['0x1'], 'b': ['0x9']}),                 # shift 1
                    64: result(64, {'co': ['0x1', '0x3'], 'b': ['0x9']},          # shift 2
                               {'co': {'f1': ['x']}, 'b': {'f1': ['h']}}),
                    126: result(126, {'co': ['0x1', '0x2'], 'b': ['0x9']})}       # shift 0 again (twin)

    def test_windows_and_twins(self):
        runs, twins, windows, varying = residue.analyse(self.res)
        self.assertEqual(sorted(runs), [0, 1, 2])
        self.assertEqual(twins, [(0, 62, 126, True)])
        self.assertEqual(windows[('co', '0x2')], {0})
        sens = residue.sensitive(windows, sorted(runs))
        # 0x1 / 0x9 exact everywhere: stable; 0x2 held (exact at 0 only), 0x3 away (exact at 2 only)
        self.assertEqual(sens, {('co', '0x2'): [0], ('co', '0x3'): [2]})
        self.assertEqual(dict(varying), {'co': {'f1'}})

    def test_twin_difference_is_seen(self):
        self.res[126] = result(126, {'co': ['0x1'], 'b': ['0x9']})
        _, twins, _, _ = residue.analyse(self.res)
        self.assertEqual(twins, [(0, 62, 126, False)])


class Write(unittest.TestCase):
    def test_build_and_round_trip(self):
        old = {'note': 'hand', 'pairs': [
            {'lib': 'app', 'file': 'co', 'address': '0x2'},                        # confirmed: kept
            {'lib': 'app', 'file': 'sclient', 'address': '0x5', '_why': 'exact at every shift (not residue-sensitive)'},
            {'lib': 'wlib', 'file': 'x', 'address': '0x7'}]}                       # library not measured
        sens = {('co', '0x2'): [0, 1], ('co', '0x10'): [5]}
        data, changes = residue.build_pad_held(old, {'app': ('c' * 40, list(range(64)), sens)})
        kinds = {(k, f, x) for k, _, f, x, _ in changes}
        self.assertIn(('kept', 'co', '0x2'), kinds)
        self.assertIn(('dropped', 'sclient', '0x5'), kinds)
        self.assertIn(('added', 'co', '0x10'), kinds)
        self.assertIn(('kept unmeasured', 'x', '0x7'), kinds)
        self.assertEqual(data['measured']['commit'], 'c' * 40)
        self.assertEqual([(p['file'], p['address']) for p in data['pairs']], [('co', '0x2'), ('co', '0x10'), ('x', '0x7')])
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, 'pad-held.json')
            with open(p, 'w', encoding='utf-8') as f:
                f.write(residue.dumps_pad_held(data))
            with open(p, encoding='utf-8') as f:
                self.assertEqual(json.load(f)['pairs'][0]['exact_shifts'], [0, 1])
            # pairs_cmp, wt.py and verify_pr.py read it as before
            self.assertEqual(pairs_cmp.load_pad_held(p), {('app', 'co', 2), ('app', 'co', 16), ('wlib', 'x', 7)})


if __name__ == '__main__':
    unittest.main()
