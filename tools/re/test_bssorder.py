"""Tests of bssorder.py's pure parts (no VM, no image): python tools/re/test_bssorder.py"""
import os
import struct
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bssorder as B  # noqa: E402


def coff(sections, symbols):
    """A minimal COFF object: sections [(name, size, characteristics)], symbols [(name, value, section, class)]."""
    nsec = len(sections)
    head = struct.pack('<HHIIIHH', 0x14C, nsec, 0, 0, 0, 0, 0)
    sec = b''
    for name, size, ch in sections:
        sec += name.encode().ljust(8, b'\0') + struct.pack('<IIIIIIHHI', 0, 0, size, 0, 0, 0, 0, 0, ch)
    strtab = b''
    syms = b''
    for name, value, number, cls in symbols:
        if len(name) <= 8:
            raw = name.encode().ljust(8, b'\0')
        else:
            raw = struct.pack('<II', 0, 4 + len(strtab))
            strtab += name.encode() + b'\0'
        syms += raw + struct.pack('<IhHBB', value, number, 0, cls, 0)
    symp = 20 + 40 * nsec
    head = struct.pack('<HHIIIHH', 0x14C, nsec, 0, symp, len(symbols), 0, 0)
    return head + sec + syms + struct.pack('<I', 4 + len(strtab)) + strtab


class Identifier(unittest.TestCase):
    def test_forms(self):
        self.assertEqual(B.identifier('?TheDisplacementMapLand@@3PAVDisplacementMapLandClass@@A'), 'TheDisplacementMapLand')
        self.assertEqual(B.identifier('?Queue@KeyboardHandlerClass@@2PAVKeyQueueClass@@A'), 'Queue')
        self.assertEqual(B.identifier('_?href@?1??Click@HTMLViewer@@QAEPADHHH@Z@4PADA'), 'href')
        self.assertEqual(B.identifier('_Alpha32'), 'Alpha32')
        self.assertEqual(B.identifier('_$S216'), '$S216')


class Rules(unittest.TestCase):
    def test_slot(self):
        # binary.md 5.15's measured slots
        for s, want in ((24, 28), (32, 40), (92, 112), (428, 516), (1024, 1228), (4012, 4816)):
            self.assertEqual(B.slot(s), want)
        self.assertEqual(B.slot(0x80C), 2472)      # optdlg's, client 0xBF35AC-0xBF3F54

    def test_alignment(self):
        self.assertEqual(B.alignment(0x00400000 | 0x80 | 0xC0000000), 8)
        self.assertEqual(B.alignment(0x00300000), 4)
        self.assertEqual(B.alignment(0), 1)

    def test_order(self):
        client = {'$S216': 0xBDC0C0, 'consts': 0xBDC0C8, 'TheDisplacementMapLand': 0xBDC0D8}
        self.assertFalse(B.order_matches(['TheDisplacementMapLand', '$S216', 'consts'], client))
        self.assertTrue(B.order_matches(['$S216', 'consts', 'TheDisplacementMapLand'], client))
        # a variable no code reaches (absent from client) does not count
        self.assertTrue(B.order_matches(['$S216', 'unreached', 'consts', 'TheDisplacementMapLand'], client))
        self.assertEqual(B.client_order(client), ['$S216', 'consts', 'TheDisplacementMapLand'])


class Coff(unittest.TestCase):
    def test_bss(self):
        data = coff([('.text', 16, 0x60500020), ('.bss', 24, 0x00400000 | 0xC0000080)],
                    [('.bss', 0, 2, 3), ('?TheDisplacementMapLand@@3PAVDisplacementMapLandClass@@A', 0, 2, 2),
                     ('_$S216', 4, 2, 3), ('_?consts@?4??Render@X@@QAEXXZ@4UK@@A', 8, 2, 3), ('_f', 0, 1, 2)])
        got = B.coff_bss(data)
        self.assertEqual(len(got), 1)
        number, size, ch, syms = got[0]
        self.assertEqual((number, size, B.alignment(ch)), (2, 24, 8))
        self.assertEqual([B.identifier(n) for _, n, _ in syms], ['TheDisplacementMapLand', '$S216', 'consts'])


if __name__ == '__main__':
    unittest.main()
