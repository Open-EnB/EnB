"""Tests for mkenbcrt.py: the patch step's refusals and its three bytes, enbcrt.def against LINK.EXE's imports, and
ENBCRT.dll's qsort against idataorder.vc6_qsort (the last ones need the host VC6; the qsort test a built WORK\\linkq).

    python -m unittest discover -s tools/vc6 -p "test_mkenbcrt.py"
"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import mkenbcrt  # noqa: E402


def installed():
    try:
        p = mkenbcrt.installed_link()
    except Exception:
        return None
    return p if os.path.exists(p) else None


class PatchTests(unittest.TestCase):
    def test_refuses_another_file(self):
        with self.assertRaises(mkenbcrt.PatchRefused):
            mkenbcrt.patch(b'MZ' + b'\0' * 1000)

    def test_def_text_forwards_all_but_qsort(self):
        t = mkenbcrt.def_text(['malloc', 'qsort', '??2@YAPAXI@Z'])
        self.assertIn('\tmalloc = msvcrt.malloc\r\n', t)
        self.assertIn('\tqsort\r\n', t)
        self.assertIn('\t??2@YAPAXI@Z = msvcrt.??2@YAPAXI@Z\r\n', t)
        self.assertTrue(t.startswith('; ') and 'LIBRARY ENBCRT\r\nEXPORTS\r\n' in t)


@unittest.skipUnless(installed(), 'needs the host VC6 (vc6config vc6_root) LINK.EXE')
class InstalledLinkTests(unittest.TestCase):
    def setUp(self):
        self.data = open(installed(), 'rb').read()

    def test_refuses_a_changed_link(self):
        changed = bytearray(self.data)
        changed[0x1000] ^= 1
        with self.assertRaises(mkenbcrt.PatchRefused):
            mkenbcrt.patch(bytes(changed))

    def test_writes_three_bytes_of_the_import_name(self):
        out = mkenbcrt.patch(self.data)
        diff = [i for i in range(len(self.data)) if self.data[i] != out[i]]
        self.assertEqual(diff, [0x68CAC, 0x68CAD, 0x68CAE])
        self.assertEqual(out[0x68CAC:0x68CAC + 11], b'ENBCRT.dll\0')
        self.assertEqual(mkenbcrt.sha256(out), mkenbcrt.PATCHED_SHA256)

    def test_def_matches_link_imports(self):
        names = mkenbcrt.msvcrt_imports(installed())
        self.assertIn('qsort', names)
        self.assertEqual(open(mkenbcrt.DEF, newline='').read().replace('\r\n', '\n'),
                         mkenbcrt.def_text(names).replace('\r\n', '\n'))


def built():
    try:
        os.environ.setdefault('ENB_VC6_LOCAL', '1')
        return installed() and mkenbcrt.check() is None
    except Exception:
        return False


@unittest.skipUnless(built(), 'needs a built WORK\\linkq (mkenbcrt.py build)')
class ShimTests(unittest.TestCase):
    def test_qsort_is_msvcrt_6(self):
        self.assertEqual(mkenbcrt.qsort_check(150, seed=7), 0)


if __name__ == '__main__':
    unittest.main()
