"""Tests for idataorder.py (no compiler, no image): the two msvcrt qsorts against outputs read from the real DLLs
(the VC6 media's msvcrt.dll 6.0.8797 and Windows 11's SysWOW64 msvcrt.dll 7.0.26100, through a 32-bit caller), and
the IAT rule against synthetic LINK 6.00 links made on the host (run 2026-12-13, IM4C).

    python -m unittest discover -s tools/vc6 -p "test_idataorder.py"
"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import idataorder  # noqa: E402


def perm(qsort, keys):
    return qsort(range(len(keys)), lambda x, y: (keys[x] > keys[y]) - (keys[x] < keys[y]))


class QsortTests(unittest.TestCase):
    # (keys, msvcrt.dll 6.0.8797's index order, SysWOW64 msvcrt.dll 7.0.26100's)
    MEASURED = [
        ([1, 1, 0, 0, 1], [2, 3, 1, 4, 0], [2, 3, 1, 4, 0]),
        ([1, 0, 1, 0, 1, 1, 0, 0, 1, 0, 1, 0],
         [6, 1, 7, 3, 9, 11, 2, 8, 0, 10, 5, 4], [6, 1, 9, 3, 7, 11, 4, 8, 2, 10, 0, 5]),
        ([1] * 10 + [0] * 10,
         [10, 18, 17, 19, 15, 14, 12, 11, 16, 13, 5, 8, 7, 6, 2, 4, 3, 9, 1, 0],
         [10, 18, 17, 16, 15, 14, 13, 12, 11, 19, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0]),
    ]

    def test_vc6_qsort_is_msvcrt_6(self):
        for keys, v6, _ in self.MEASURED:
            self.assertEqual(perm(idataorder.vc6_qsort, keys), v6)

    def test_msvcrt_qsort_is_windows_msvcrt_7(self):
        for keys, _, v7 in self.MEASURED:
            self.assertEqual(perm(idataorder.msvcrt_qsort, keys), v7)

    def test_both_sort(self):
        keys = [5, 3, 9, 1, 1, 7, 2, 8, 6, 0, 4, 3, 3]
        for q in idataorder.QSORTS.values():
            out = perm(q, keys)
            self.assertEqual([keys[i] for i in out], sorted(keys))


def pulls(spec):
    """'U4 K4' -> [('USER32.dll', 'U0') .. ('KERNEL32.dll', 'K3')] in that pull order (runs of one DLL)."""
    out = []
    for run in spec.split():
        d, n = run[0], int(run[1:])
        start = sum(1 for x in out if x[1][0] == d)
        out += [({'U': 'USER32.dll', 'K': 'KERNEL32.dll'}[d], '%s%d' % (d, start + i)) for i in range(n)]
    return out


class RuleTests(unittest.TestCase):
    """IATs of host links (user32.lib before kernel32.lib; LINK 6.00 with Windows 11's msvcrt.dll)."""

    def test_small_links(self):
        cases = {
            'U2 K2': 'K1 K0 U1 U0',
            'U3 K3': 'K2 K1 K0 U2 U1 U0',
            'U4 K4': 'K0 K3 K2 K1 U3 U2 U1 U0',
            'U5 K5': 'K0 K4 K3 K2 K1 U4 U3 U2 U1 U0',
            'U1 K3': 'K2 K0 K1 U0',
        }
        for spec, want in cases.items():
            got = idataorder.iat_order(pulls(spec), 'msvcrt')
            self.assertEqual(' '.join(got['KERNEL32.dll'] + got['USER32.dll']), want, spec)

    def test_null_thunk_after_the_first_run(self):
        p = pulls('K2 U2 K1 U1')
        c = idataorder.contributions(p)
        self.assertEqual([n for _, n in c],
                         ['K0', 'K1', idataorder.NULL, 'U0', 'U1', idataorder.NULL, 'K2', 'U2'])

    def test_pull_order_places_ordinal_dlls(self):
        imports = [('A.dll', 'a0', 30, 0), ('B.dll', '#5', 0, 0), ('C.dll', 'c0', 10, 0), ('A.dll', 'a1', 40, 1),
                   ('D.dll', '#1', 0, 0)]
        got = idataorder.pull_order(imports, {'D.DLL': None, 'B.DLL': 'C.DLL'})
        self.assertEqual(got, [('D.dll', '#1'), ('C.dll', 'c0'), ('B.dll', '#5'), ('A.dll', 'a0'), ('A.dll', 'a1')])


if __name__ == '__main__':
    unittest.main()
