"""stage1data.py's slot lengths and the .data tail rule: python -m unittest tools.re.test_stage1data (or run this file)."""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import stage1data as S  # noqa: E402


class SlotLengths(unittest.TestCase):
    def test_longest_and_shortest(self):
        # slot 12 holds literals of 8, 9 and 10 bytes; 24 of 18-20; 16 of 11-14
        self.assertEqual((S.length_for_slot(12), S.length_for_slot(12, True)), (10, 8))
        self.assertEqual((S.length_for_slot(24), S.length_for_slot(24, True)), (20, 18))
        self.assertEqual((S.length_for_slot(16), S.length_for_slot(16, True)), (14, 11))
        for s in (8, 12, 16, 20, 24, 36, 172):
            self.assertEqual(S.slot_of(S.length_for_slot(s)), s)
            self.assertEqual(S.slot_of(S.length_for_slot(s, True)), s)

    def test_tail_x(self):
        # measured on LINK 6.00 (synthetic links): S mod 10 -> the bytes S adds to the tail's base
        self.assertEqual([S.tail_x(n) for n in range(10, 20)], [0, 4, 4, 4, 4, 2, 2, 2, 6, 6])
        self.assertEqual(S.tail_x(100), 0)
        self.assertEqual(S.tail_x(28), 6)


class PlanShort(unittest.TestCase):
    ROWS = [(0, 6, 0x1000, 'block'),       # today's 6-byte literal at a slot start
            (1, 6, 0x1008, 'block'),       # its slot 12 bytes, today's 6 takes 8: an old literal of another length
            (2, 6, 0x1014, 'block'),
            (3, 6, 0x101C, 'block')]

    def test_short_takes_the_shortest_length(self):
        res, conflicts, _ = S.plan(self.ROWS, 0x1028)
        self.assertEqual(conflicts, [])
        old = {r[0]: r[3] for r in res}
        self.assertEqual(old[1], 10)                         # slot 12: the longest, tail class 0
        res, _, _ = S.plan(self.ROWS, 0x1028, short=1)
        self.assertEqual({r[0]: r[3] for r in res}[1], 8)    # the shortest, tail class 6
        res, _, _ = S.plan(self.ROWS, 0x1028, short=5)       # row 3's slot of 12 is the other one
        self.assertEqual([r[3] for r in res], [6, 8, 6, 8])

    def test_same_class_untouched(self):
        rows = [(0, 6, 0x1000, 'block'), (1, 6, 0x1008, 'block'), (2, 6, 0x1018, 'block')]
        res, _, _ = S.plan(rows, 0x1020, short=3)
        self.assertEqual({r[0]: r[3] for r in res}[1], 14)   # slot 16: 11..14 all tail class 4


if __name__ == '__main__':
    unittest.main()
