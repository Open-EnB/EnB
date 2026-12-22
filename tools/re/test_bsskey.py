"""Tests of bsskey.py: the closed form of VC6's .bss key against orders VC6 itself gave (2026-12-21)."""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bsskey  # noqa: E402


class Key(unittest.TestCase):
    def test_identifiers(self):
        # AAA stands with the two-character names 1024 below it: the reduction is mod 1024 of the folded hash
        self.assertEqual([bsskey.key(n) for n in ('A', 'AA', 'AAA', 'obj', 'sobj', 'st_used')],
                         [65, 329, 377, 284, 826, 82])

    def test_scoped_names(self):
        # VC6's places among a ruler of 1,024 names, one per key
        for s, k in (('?Alpha@C1@@2HA', 904), ('?Beta@C1@@2HA', 979), ('_?verts@?1??fn@@YAHH@Z@4PAHA', 497),
                     ('_?$S13@?1??fn@@YAHH@Z@4EA', 526), ('_?verts@?3??dn@@YAHH@Z@4PAHA', 739),
                     ('?obj@@3UC1@@A', 284), ('_st_used', 82)):
            self.assertEqual(bsskey.symbol_key(s), k, s)


class Fit(unittest.TestCase):
    def test_increasing(self):
        self.assertEqual(bsskey.increasing([3, 1, 2, 9, 4, 5]), [1, 2, 4, 5])
        self.assertEqual(bsskey.increasing([]), [])

    def test_windows(self):
        self.assertEqual(bsskey.windows([5, 900, 20], [0, 2]), {1: (5, 20)})
        self.assertEqual(bsskey.windows([900, 20], [1]), {0: (0, 20)})

    def test_tail_eligible(self):
        self.assertTrue(bsskey.tail_eligible('?UseCount@FactionDatabaseClass@@0HA'))
        self.assertTrue(bsskey.tail_eligible('?AudioInstance@SoundLibrary@@2PAVWWAudioClass@@A'))
        self.assertTrue(bsskey.tail_eligible('_INIUsers'))
        self.assertFalse(bsskey.tail_eligible('_$S24'))
        self.assertFalse(bsskey.tail_eligible('?_All@X@@0V?$vector@H@std@@A'))
        self.assertFalse(bsskey.tail_eligible('_?ini@?1??f@@YAXXZ@4VINIClass@@A'))

    def test_soundlib(self):
        # the client's order of soundlib.obj: five plain class statics behind the last guard are the tail
        syms = ['_TheSoundLibraryBridge', '_$S95', '?AudioInstance@SoundLibrary@@2PAVWWAudioClass@@A',
                '?_CurrentDialog@SoundLibrary@@2PAVAudibleSoundClass@@A',
                '?_NextDialogDef@SoundLibrary@@2PAVSoundDefinition@@A', '?_NextDialogName@SoundLibrary@@2PADA']
        n, keep = bsskey.fit(syms, [bsskey.symbol_key(s) for s in syms])
        self.assertEqual((n, keep), (2, [0, 1]))

    def test_step_rows(self):
        # b starts 8 late, so a is 8 longer in the client; c has no known start, and d is back at +4: b and c lost 4
        rows = bsskey.step_rows([('a', 0, 0), ('b', 16, 24), ('c', 32, None), ('d', 48, 52), ('e', 64, 68)])
        self.assertEqual(rows, [(0, ['a'], 8, 8), (24, ['b', 'c'], -4, 4)])

    def test_guard_fits(self):
        # a guard between two plain statics: every shift named must land in the window, and 0 stands for "right already"
        lo, hi = '_?a@?1??fn@@YAHH@Z@4HA', '_?b@?1??fn@@YAHH@Z@4HA'
        lo, hi = sorted((lo, hi), key=bsskey.symbol_key)
        guard = '_?$S13@?1??fn@@YAHH@Z@4EA'
        (row,), uniform = bsskey.guard_fits([lo, guard, hi], 40)
        self.assertEqual(row[:2], (1, (bsskey.symbol_key(lo), bsskey.symbol_key(hi))))
        self.assertEqual(row[2], uniform)
        for d in range(-12, 41):
            inside = row[1][0] <= bsskey.symbol_key(f'_?$S{13 + d}@?1??fn@@YAHH@Z@4EA') <= row[1][1]
            self.assertEqual(d in row[2], inside)
        self.assertIsNone(bsskey.shifted(guard, -13))

    def test_dynamic_is_never_tail(self):
        syms = ['_B', '_A']         # keys 66, 65: out of order unless _A is the tail
        keys = [bsskey.symbol_key(s) for s in syms]
        self.assertEqual(bsskey.fit(syms, keys)[0], 1)
        self.assertEqual(bsskey.fit(syms, keys, {'_A'})[0], 2)

    def test_placeholder_bounds_nothing(self):
        syms = ['_A', '_Unknown_BE8C28', '_B']
        n, keep = bsskey.fit(syms, [65, 0, 66], set(syms))
        self.assertEqual((n, keep), (3, [0, 2]))
        self.assertEqual(bsskey.windows([65, 0, 66], keep), {1: (65, 66)})

    def test_sizes_that_fit(self):
        # 512 bytes get a slot of 616; four sizes share a slot, and an alignment of 8 widens that
        lo, hi = bsskey.sizes_that_fit(0x1000, 0x1000 + 616, 4)
        self.assertTrue(lo <= 512 <= hi and hi - lo <= 4, (lo, hi))
        self.assertIsNone(bsskey.sizes_that_fit(0x1000, 0x1002, 4))

    def test_owner_function(self):
        self.assertEqual(bsskey.owner_function('_?$S13@?1??fn@@YAHH@Z@4EA'), '?fn@@YAHH@Z')
        self.assertEqual(bsskey.owner_function('_?x@?BP@??fn@C@@QAEXXZ@4HA'), '?fn@C@@QAEXXZ')
        self.assertIsNone(bsskey.owner_function('_$S13'))


if __name__ == '__main__':
    unittest.main()
