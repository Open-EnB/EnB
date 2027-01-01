"""Tests for tools/re/auxroots.py (the aux-data trees' checker since R1 retired its generator, 2026-12-03).

  CheckTest   `auxroots.py check`: the trees auxextract.py extracts from client.exe equal docs/data/client-auxdata.json
              (needs client.exe, ENB_RETAIL_INSTALL, and capstone; skipped without them)
  MembersTest `layout`'s reading of the committed headers: every class's members in ascending client offsets, Hull's
              header reached through aux_roots_send.h

    python -m unittest discover -s tools -p "test_*.py"
"""
import os
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, 're'))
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


if __name__ == '__main__':
    unittest.main()
