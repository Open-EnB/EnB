"""libwalk.py on synthetic inputs: python -m unittest tools.re.test_libwalk (or run this file)."""
import os
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import libwalk as W  # noqa: E402


def coff(undefs, defined=()):
    """A minimal i386 COFF object whose symbol table holds DEFINED (section 1) and UNDEFS (section 0), long names in
    the string table."""
    syms, strtab = b'', b''
    for name, sec in [(n, 1) for n in defined] + [(n, 0) for n in undefs]:
        raw = name.encode()
        if len(raw) <= 8:
            field = raw.ljust(8, b'\0')
        else:
            field = struct.pack('<II', 0, 4 + len(strtab))
            strtab += raw + b'\0'
        syms += field + struct.pack('<IhHBB', 0, sec, 0x20, 2, 0)
    n = len(syms) // 18
    hdr = struct.pack('<HHIIIHH', 0x14C, 0, 0, 20, n, 0, 0)
    return hdr + syms + struct.pack('<I', 4 + len(strtab)) + strtab


class Members(unittest.TestCase):
    def test_off_order(self):
        order = ['L:a.obj', 'L:b.obj', 'L:c.obj', 'L:d.obj']
        caddr = {'L:a.obj': 0x10, 'L:b.obj': 0x40, 'L:c.obj': 0x20, 'L:d.obj': 0x30}
        known, corder, off = W.off_order(order, caddr)
        self.assertEqual(corder, ['L:a.obj', 'L:c.obj', 'L:d.obj', 'L:b.obj'])
        self.assertEqual(off, ['L:b.obj'])

    def test_oldnames(self):
        self.assertEqual(W.oldnames(['__strlwr', '_strlwr']), {'_strlwr'})
        self.assertEqual(W.oldnames(['_remove', '_unlink', '__unlink']), {'_unlink'})
        self.assertEqual(W.oldnames(['_atof']), set())

    def test_members_and_object_order(self):
        rows = [(0x100, '_f', 'a.obj'), (0x200, '_g', 'b.obj'), (0x300, '__strlwr', 'L:strlwr.obj'),
                (0x300, '_strlwr', 'L:strlwr.obj'), (0x380, '_atof', 'L:atof.obj'), (0x150, '_h', 'a.obj')]
        order, names = W.members_of(rows, 'L')
        self.assertEqual(order, ['L:strlwr.obj', 'L:atof.obj'])
        self.assertEqual(names['L:strlwr.obj'], ['__strlwr', '_strlwr'])
        self.assertEqual(W.object_order(rows), ['a.obj', 'b.obj', 'L:strlwr.obj', 'L:atof.obj'])


class Why(unittest.TestCase):
    def setUp(self):
        # objects in link order and their undefined externals
        self.und = {'o0': ['_ceil'], 'o1': ['__strlwr', '_atof'], 'o2': ['_clock'], 'o3': ['__strlwr'],
                    'o4': ['_sscanf', '_strlwr']}
        owner = {'_ceil': 'ceil', '__strlwr': 'strlwr', '_strlwr': 'strlwr', '_atof': 'atof', '_clock': 'clock',
                 '_sscanf': 'sscanf'}
        self.old = {'strlwr': {'_strlwr'}}
        self.refs = W.references(['o0', 'o1', 'o2', 'o3', 'o4'], lambda o: self.und[o], owner)
        self.first = W.first_direct(self.refs, self.old)

    def test_first_direct(self):
        self.assertEqual(self.first['strlwr'][:2], (1, 0))
        self.assertEqual(self.first['sscanf'][:2], (4, 0))

    def test_window(self):
        # the client: ceil, atof, clock, strlwr, sscanf: o1's _strlwr() is strlwr() in the client, o3's is the first
        corder = ['ceil', 'atof', 'clock', 'strlwr', 'sscanf']
        w = W.why('strlwr', corder, self.first, self.refs, self.old)
        self.assertEqual(w['window'], ((2, 0), (4, 0)))
        self.assertEqual([r[2] for r in w['oldname']], ['o1'])
        self.assertEqual([r[2] for r in w['candidates']], ['o3'])
        self.assertFalse(w['late'])

    def test_late(self):
        corder = ['ceil', 'atof', 'clock', 'sscanf', 'strlwr']
        self.assertTrue(W.why('strlwr', corder, self.first, self.refs, self.old)['late'])


class Coff(unittest.TestCase):
    def test_undefs(self):
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, 'x.obj')
            open(p, 'wb').write(coff(['__strlwr', '?Long_Function_Name@@YAXXZ', '_atof'], defined=['_main']))
            self.assertEqual(W.coff_undefs(p), ['__strlwr', '?Long_Function_Name@@YAXXZ', '_atof'])


class Levels(unittest.TestCase):
    def test_steps(self):
        rows = [(0x100, 0x100, 0, 'a'), (0x140, 0x140, 0, 'b'), (0x180, 0x170, -16, 'c'), (0x1C0, 0x1B0, -16, 'd'),
                (0x200, 0x200, 0, 'e')]
        st = W.steps(rows)
        self.assertEqual([(s[0], s[1], s[2], s[4], s[5]) for s in st], [(0x180, -16, -16, 0x40, 0x30),
                                                                           (0x200, 0, 16, 0x40, 0x50)])

    def test_layout_rows(self):
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, 'layout.tsv')
            open(p, 'w').write('client_va\tour_va\tdisplacement\tsection\tname\n'
                               '0x980010\t0x980000\t-16\t.text\tf\n0x400000\t0x400000\t0\t.text\tg\n'
                               '0xB00000\t0xB00000\t0\t.rdata\th\n')
            self.assertEqual(W.layout_rows(p, 0x980000, 0xAE7000), [(0x980010, 0x980000, -16, 'f')])


if __name__ == '__main__':
    unittest.main()
