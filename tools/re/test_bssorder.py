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


class Keys(unittest.TestCase):
    RENDER = '_?verts@?6??render_box@BoxRenderObjClass@@IAEXAAVRenderInfoClass@@ABVVector3@@1@Z@4PAV4@A'
    VIS = '_?verts@?3??vis_render_box@BoxRenderObjClass@@IAEXAAVSpecialRenderInfoClass@@ABVVector3@@1@Z@4PAV4@A'
    GUARD = '_?$S219@?6??render_box@BoxRenderObjClass@@IAEXAAVRenderInfoClass@@ABVVector3@@1@Z@4EA'
    POOL_A = '?Allocator@?$AutoPoolClass@VAABTreeLinkClass@@$0BAA@@@0V?$ObjectPoolClass@VAABTreeLinkClass@@$0BAA@@@A'
    POOL_B = '?Allocator@?$AutoPoolClass@VAABTreeNodeClass@@$0BAA@@@0V?$ObjectPoolClass@VAABTreeNodeClass@@$0BAA@@@A'

    def test_repeated_identifiers_stay_apart(self):
        # two functions' `verts` and two templates' `Allocator` (boxrobj, aabtreecull, 2026-12-16)
        ks = B.keys([self.RENDER, self.VIS, self.POOL_A, self.POOL_B, '?IsInitted@BoxRenderObjClass@@1_NA'])
        self.assertEqual(len(set(ks)), 5)
        self.assertEqual(B.label(ks[4]), 'IsInitted')
        self.assertEqual(B.label(ks[0]), 'verts@render_box')
        self.assertEqual(B.label(ks[2]), 'Allocator')

    def test_guards(self):
        # a function's guard keys without its number (the counter moves it); unscoped ones by rank
        self.assertEqual(B.key(self.GUARD), B.key(self.GUARD.replace('$S219', '$S223')))
        self.assertNotEqual(B.key('?Queue@KeyboardHandlerClass@@2PAVKeyQueueClass@@A'),
                            B.key('?Queue@MouseHandlerClass@@2PAVKeyQueueClass@@A'))
        self.assertEqual(B.label(B.key(self.GUARD)), '$S@render_box')
        self.assertEqual(B.keys(['_$S227', '_$S221', '_$S233', '_Pixel_Shader']), ['$S#1', '$S#0', '$S#2', 'Pixel_Shader'])

    def test_renames_undone(self):
        # check's renames hit every token of the text: the keys come back to the old names
        back = {'pts': 'verts', 'Map': 'Table'}
        self.assertEqual(B.keys([self.RENDER.replace('verts', 'pts'), '?Map@@3HA'], back),
                         B.keys([self.RENDER, '?Table@@3HA']))


class FitBase(unittest.TestCase):
    def test_static_only_object(self):
        # linegrp's offsets (0, 0x40, 0x50, 0x60, 0x6C, 0x6D) land on code-reached addresses at one base only once
        # the bases overlapping objects placed by their publics are excluded
        offs = [0, 0x40, 0x50, 0x60, 0x6C, 0x6D]
        pr = {0x1000 + o: 1 for o in offs}
        pr.update({0x5000 + o: 1 for o in offs})          # a second fit, inside a placed object
        self.assertEqual(B.fit_base(offs, 0x6E, pr, [(0x4F00, 0x5100)]), 0x1000)
        self.assertIsNone(B.fit_base(offs, 0x6E, pr, []))  # two equal fits: none chosen
        self.assertIsNone(B.fit_base(offs, 0x6E, {0x1000: 1}, []))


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
