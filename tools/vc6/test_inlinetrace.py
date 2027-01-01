"""Tests for inlinetrace.py: the inline rule without a compiler, and on the host VC6 (skipped without it).

    python -m unittest discover -s tools/vc6 -p "test_inlinetrace.py"
"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import inlinetrace as it  # noqa: E402


def have_vc6():
    try:
        return os.path.exists(os.path.join(it.lagmodel.vc6_root(), 'VC98', 'BIN', 'C2.DLL'))
    except Exception:
        return False


def site(depth, cost, budget, left, callee, forced=0, caller='f', caller_cost=100, limit=8):
    return it.Site(depth, limit, caller_cost, cost, budget, left, 0, 1, forced, caller, callee)


class Rule(unittest.TestCase):
    def test_a_site_gets_its_share_and_what_it_spends_is_charged(self):
        # 1000 at the top: g costs 200 and its one nested call (100) is taken from (800 / 2); h then sees 800 - 100
        rows = [site(1, 200, 1000, 2, 'g'), site(2, 100, 400, 1, 'n'), site(1, 50, 700, 1, 'h')]
        self.assertEqual([b for b, _ in it.replay(rows)], [1000, 400, 700])

    def test_forty_or_less_is_free(self):
        rows = [site(1, 40, 1000, 2, 'g'), site(1, 41, 1000, 1, 'h')]
        self.assertEqual([b for b, _ in it.replay(rows)], [1000, 1000])
        self.assertTrue(it.taken(site(1, 40, 3, 1, 'g')))
        self.assertFalse(it.taken(site(1, 41, 40, 1, 'g')))

    def test_forceinline_is_not_charged_or_refused(self):
        rows = [site(1, 500, 1000, 2, 'g', forced=1), site(1, 41, 1000, 1, 'h')]
        self.assertEqual([b for b, _ in it.replay(rows)], [1000, 1000])
        self.assertTrue(it.taken(site(1, 500, 10, 1, 'g', forced=1)))

    def test_twice_the_callers_cost(self):
        self.assertEqual(it.replay([site(1, 41, 1400, 1, 'g', caller_cost=700)])[0][0], 1400)

    def test_a_refusal_before_a_dearer_taken_call_proves_the_layer(self):
        # h's n (500) is refused on its share of 440, then k (300) is taken: at one level no budget does both
        rows = [site(1, 120, 1000, 2, 'h'), site(2, 500, 440, 1, 'n'), site(1, 300, 880, 1, 'k')]
        nodes = it.tree(rows)
        self.assertIn(1000, range(it.fits(nodes)[0][0], it.fits(nodes)[0][1] + 1))
        flat, n = it.flatten(nodes, lambda callee: callee == 'h')
        self.assertEqual(n, 1)
        self.assertEqual(it.fits(flat), [])

    def test_a_cheap_body_fits_either_way(self):
        rows = [site(1, 120, 1000, 2, 'h'), site(2, 30, 440, 1, 'n'), site(1, 200, 880, 1, 'k')]
        flat, _ = it.flatten(it.tree(rows), lambda callee: callee == 'h')
        self.assertEqual(it.fits(flat), [(it.LEAST, it.MOST)])


TEXT = '''
int Use(int);
inline int Small(int a) { return a + 1; }
inline int Large(int a) { %s return a; }
inline int Outer(int a) { return Large(a) + Small(a); }
int Top(int a) { return Outer(a) + Outer(a + 1); }
''' % ' '.join(f'if (a == {i}) a = Use({i});' for i in range(12))


@unittest.skipUnless(have_vc6(), 'no host VC6')
class Compiler(unittest.TestCase):
    def test_the_rule_gives_the_compilers_budgets(self):
        _, sites = it.trace(os.path.join(it.REPO, 'app', 'client', 'inlinetrace_test.cpp'), TEXT, 'inlinetrace_test')
        rows = [r for c, r in it.functions(sites) if c.startswith('?Top')][0]
        self.assertEqual([b for b, _ in it.replay(rows)], [s.budget for s in rows])
        self.assertIn('?Large@@YAHH@Z', [s.callee for s in rows])
        self.assertNotEqual([b for b, _ in it.replay(rows, free=0)], [s.budget for s in rows])


if __name__ == '__main__':
    unittest.main()
