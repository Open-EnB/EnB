"""Tests of thunknames/bounty.py: the scoring, and the published board against a proven name."""
import os
import sys
import unittest

sys.path[:0] = [os.path.join(os.path.dirname(os.path.abspath(__file__)), 'thunknames')]
import bounty  # noqa: E402


class Score(unittest.TestCase):
    def test_tail(self):
        self.assertAlmostEqual(bounty.tail([0.5, 0.5], 1), 0.75)
        self.assertAlmostEqual(bounty.tail([0.1, 0.2, 0.3], 0), 1.0)

    def test_a_group_counts_once(self):
        tests = [{'t': ['a{}'], 'w': [5, 5], 'p': 0.01, 'g': 0, 's': 1}, {'t': ['a{}b'], 'w': [5, 5], 'p': 0.01, 'g': 0, 's': 1}]
        hits, solo, groups, chance = bounty.score(tests, 'X', lambda n: 5)
        self.assertEqual((hits, solo, groups), (2, 2, 1))
        self.assertAlmostEqual(chance, 0.0199)
        self.assertEqual(bounty.verdict(1e-9, 1, 1), 'LEAD')     # one group never proves a name

    def test_names(self):
        self.assertEqual(bounty.cxx('Node@ExprLexerMatchList'), 'ExprLexerMatchList::Node')
        self.assertIn('Sector', bounty.stems('GalaxyMapSectorClass'))
        self.assertNotIn('Class', bounty.stems('GalaxyMapSectorClass'))


class Board(unittest.TestCase):
    def test_the_published_board_tests_offline(self):
        d = bounty.load()
        r = max(d['names'], key=lambda r: r['groups'])
        self.assertEqual(bounty.score(r['tests'], 'QxzNotAName', bounty.bucket_fn(d))[2], 0)


if __name__ == '__main__':
    unittest.main()
