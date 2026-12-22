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


if __name__ == '__main__':
    unittest.main()
