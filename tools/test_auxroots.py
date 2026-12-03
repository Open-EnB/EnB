"""Tests for tools/re/auxroots.py (the aux-data trees' checker since R1 retired its generator, 2026-12-03) and
tools/vc6/auxpad.py's pad writer, which took over the generator's co.cpp pad block.

  CheckTest   `auxroots.py check`: the trees auxextract.py extracts from client.exe equal docs/data/client-auxdata.json
              (needs client.exe, ENB_RETAIL_INSTALL, and capstone; skipped without them)
  MembersTest `layout`'s reading of the committed headers: every class's members in ascending client offsets, Hull's
              header reached through aux_roots_send.h
  PadTest     auxpad.with_pad: co.cpp's block dropped at 0 and written back (appended) at N

    python -m unittest discover -s tools -p "test_*.py"
"""
import os
import re
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, 're'))
sys.path.insert(0, os.path.join(HERE, 'vc6'))
import auxroots  # noqa: E402

try:
    import capstone  # noqa: F401
    HAVE_CAPSTONE = True
except ImportError:
    HAVE_CAPSTONE = False


@unittest.skipUnless(os.path.exists(auxroots.CLIENT) and HAVE_CAPSTONE, 'needs client.exe and capstone')
class CheckTest(unittest.TestCase):
    def test_extracted_trees_equal_schema(self):
        import contextlib
        import io
        import json
        with contextlib.redirect_stdout(io.StringIO()):
            doc = auxroots.extract(auxroots.CLIENT)
        with open(auxroots.SCHEMA) as f:
            ref = json.load(f)
        self.assertEqual(auxroots.strip(doc['roots']), ref['roots'])
        self.assertEqual(doc['createTypes'], ref['createTypes'])


class MembersTest(unittest.TestCase):
    def test_members_in_offset_order(self):
        self.assertIn('aux_roots.h', auxroots.headers())
        self.assertIn('aux_roots_hull.h', auxroots.headers())
        rows = auxroots.members()
        self.assertGreater(len(rows), 200)
        last = {}
        for cls, m, off in rows:
            self.assertGreater(off, last.get(cls, -1), f'{cls}.{m}')
            last[cls] = off
        self.assertIn('HullPreviewAuxDataClass', last)


class PadTest(unittest.TestCase):
    def test_block_round_trip(self):
        import auxpad
        with open(auxpad.CPP, 'rb') as f:
            text = f.read().decode('latin-1')
        n = len(re.findall(r'CO_PAD_\d+', text))
        bare = auxpad.with_pad(text, 0)
        self.assertNotIn('CoSymbolPadType', bare)
        self.assertEqual(auxpad.with_pad(bare, 0), bare)
        self.assertEqual(auxpad.with_pad(bare, n), text)
        three = auxpad.with_pad(bare, 3)
        self.assertIn('enum CoSymbolPadType { CO_PAD_00, CO_PAD_01, CO_PAD_02 };', three)
        self.assertEqual(auxpad.with_pad(three, n), text)


if __name__ == '__main__':
    unittest.main()
