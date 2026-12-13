"""imagediff.py's pieces that need no image: python -m unittest tools.re.test_imagediff (or run this file)."""
import os
import struct
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'vc6'))
import imagediff  # noqa: E402
import imageloop  # noqa: E402
import lanes  # noqa: E402


class Fake(imagediff.Image):
    """An image of given sections [(name, rva, bytes)] at base 0x400000, no PE headers."""

    def __init__(self, sections):
        self.base, self.data, self.sections, self.overlay = 0x400000, b'', [], b''
        for name, rva, body in sections:
            self.sections.append(imagediff.Section(name, rva, len(body), len(self.data), len(body), 0))
            self.data += body


class LaneA(unittest.TestCase):
    def test_references(self):
        lo = 0x419650                              # the first byte after the table's last thunk
        c = bytearray(lo - 0x400000 + 0x40)
        at = lo - 0x400000
        c[at] = 0xE8                               # call 0x401005: a thunk slot
        struct.pack_into('<i', c, at + 1, 0x401005 - (lo + 5))
        c[at + 8] = 0xE8                           # call past the table: not a reference
        struct.pack_into('<i', c, at + 9, 0x500000 - (lo + 13))
        struct.pack_into('<I', c, at + 16, 0x40100A)       # a pointer to a thunk
        struct.pack_into('<I', c, at + 24, 0x42A000)       # a pointer past the table
        refs = lanes.thunk_refs(bytes(c), 0x400000, lo, lo + 0x40)
        self.assertEqual(sorted(refs), [at + 1, at + 2, at + 3, at + 4, at + 16, at + 17, at + 18, at + 19])

    def test_lane_holds_the_table_up_to_the_code(self):
        lane = lanes.lane_a(bytes(0x30000), 0x400000)
        self.assertEqual((min(lane), max(lane), len(lane)), (0x1000, 0x2962F, 0x28630))

    def test_lane_bytes_leave_out_the_masked_ones(self):
        client = Fake([('.text', 0x1000, b'ABCDEFGH')])
        ours = Fake([('.text', 0x1000, b'ABXDEF')])        # one byte differs, two are absent
        old = imagediff.NET7_EDITS, imagediff.stamp_ranges
        imagediff.NET7_EDITS, imagediff.stamp_ranges = [(0x401001, 1)], lambda img: []
        try:
            # rvas 0x1000-0x1003 and 0x1006, one of them masked already; 0x9000 is in no section
            got = imagediff.lane_bytes(client, ours, {0x1000, 0x1001, 0x1002, 0x1003, 0x1006, 0x9000})
        finally:
            imagediff.NET7_EDITS, imagediff.stamp_ranges = old
        self.assertEqual(got, (4, 2))


def pe(header, debug):
    """The smallest PE32 Image reads: one section holding a debug directory entry."""
    d = bytearray(0x600)
    d[:2] = b'MZ'
    struct.pack_into('<I', d, 0x3C, 0x80)
    d[0x80:0x84] = b'PE\0\0'
    struct.pack_into('<HHIIIHH', d, 0x84, 0x14C, 1, header, 0, 0, 224, 0x102)
    opt = 0x84 + 20
    struct.pack_into('<I', d, opt + 92, 16)                    # NumberOfRvaAndSizes
    struct.pack_into('<II', d, opt + 96 + 8 * 6, 0x1000, 28)   # the debug directory
    struct.pack_into('<8sIIII', d, opt + 224, b'.rdata', 0x200, 0x1000, 0x200, 0x400)
    struct.pack_into('<I', d, 0x400 + 4, debug)
    return bytes(d)


class Link(unittest.TestCase):
    FULL = 'LINK : LNK6004: t.exe not found or not built by the last incremental link; performing full link'
    BAD = 'LINK : warning LNK4076: invalid incremental status file "t.ilk"; linking nonincrementally'

    def state(self, exe=None, first=None, **logs):
        with tempfile.TemporaryDirectory() as d:
            for name, text in logs.items():
                with open(os.path.join(d, name + '.log'), 'w') as f:
                    f.write(text)
            for name, stamps in (('client-exact.exe', exe), ('stage1.exe', first)):
                if stamps:
                    with open(os.path.join(d, name), 'wb') as f:
                        f.write(pe(*stamps))
            got = imagediff.link_state(os.path.join(d, 'client-exact.exe'))
        return got and (got['stage2'], got['why'])

    def test_stamps(self):
        logs = {'link1': '', 'link': ''}
        self.assertEqual(self.state(exe=(20, 10), first=(10, 10), **logs), ('incremental', None))
        stage2, why = self.state(exe=(20, 20), first=(10, 10), **logs)
        self.assertEqual((stage2, 'stamp was rewritten' in why), ('full', True))
        self.assertEqual(self.state(exe=(10, 10), first=(10, 10), **logs)[0], 'unknown')    # one second
        self.assertEqual(self.state(**logs)[0], 'unknown')                                  # no stage1.exe

    def test_log_words(self):
        self.assertIsNone(self.state(link=self.FULL))          # one link: nothing to say
        for line in (self.FULL, self.BAD):
            self.assertEqual(self.state(exe=(20, 10), first=(10, 10), link1='', link=line + '\n'), ('full', line))

    def test_figure_lines(self):
        fig = {'equal_bytes': 5, 'client_bytes': 10, 'percent': 50.0}
        s = dict(fig, masked=fig, nothunk=fig, link={'stage2': 'incremental', 'why': None})
        old = dict(fig, equal_bytes=3, masked=dict(fig, equal_bytes=4))     # a summary before the no-thunk figure
        lines = imageloop.figure_lines(s, old)
        self.assertEqual(lines, ['raw      5 of 10 equal (50.0000 %) (+2)', 'masked   5 of 10 equal (50.0000 %) (+1)',
                                 'no-thunk 5 of 10 equal (50.0000 %)', 'link     two-stage, stage 2 incremental'])
        s['link'] = {'stage2': 'full', 'why': self.BAD}
        lines = imageloop.figure_lines(s, None)
        self.assertTrue(all(x.endswith('[stage 2 a FULL link]') for x in lines[:3]))
        self.assertIn(self.BAD, lines[3])


class Ranges(unittest.TestCase):
    def test_equal(self):
        self.assertEqual(imagediff.diff_ranges(b'abcdef', b'abcdef'), [])

    def test_runs(self):
        self.assertEqual(imagediff.diff_ranges(b'abcdef', b'aXXdeY'), [(1, 3), (5, 6)])

    def test_absent_counts_as_different(self):
        # our image holds no byte at offsets 2 and 3, though the padding there happens to be equal
        self.assertEqual(imagediff.diff_ranges(b'ab\0\0ef', b'ab\0\0ef', bytes([1, 1, 0, 0, 1, 1])), [(2, 4)])

    def test_merged(self):
        self.assertEqual(imagediff.merged([(0, 4), (10, 12), (40, 41)], 16), [[0, 12], [40, 41]])
        self.assertEqual(imagediff.merged([(0, 4), (10, 12)], 1), [[0, 4], [10, 12]])


class Map(unittest.TestCase):
    def test_rows(self):
        text = (' 0001:00000000       _WinMainCRTStartup         00401000 f   LIBCMT:wincrt0.obj\n'
                ' 0001:002a5b40       _$E20                      006a6b40 f i app:damtype.obj\n'
                ' 0000:00000000       __except_list              00000000     <absolute>\n'
                ' 0003:00000010       ?x@@3HA                    00847010     app:x.obj\n')
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, 'c.map')
            with open(p, 'w') as f:
                f.write(text)
            rows = imagediff.read_map(p)
        self.assertEqual(rows, [(0x401000, '_WinMainCRTStartup', 'LIBCMT:wincrt0.obj'),
                                (0x6A6B40, '_$E20', 'app:damtype.obj'),
                                (0x847010, '?x@@3HA', 'app:x.obj')])

    def test_names(self):
        n = imagediff.Names([(0x1000, 'a'), (0x1010, 'b')], reach=0x20)
        self.assertEqual((n.at(0x1000), n.at(0x1014), n.at(0x0FFF), n.at(0x2000)), ('a', 'b+0x4', '', ''))


if __name__ == '__main__':
    unittest.main()
