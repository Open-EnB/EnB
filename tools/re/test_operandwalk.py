"""operandwalk.py on synthetic images: python -m unittest tools.re.test_operandwalk (or run this file)."""
import collections
import os
import struct
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import operandwalk as W  # noqa: E402

Section = collections.namedtuple('Section', 'name rva vsize raw rsize flags')
BASE = 0x400000
TEXT = 0x429630                        # the app region's start
DATA = 0xB6C000


class Fake:
    """Just what classify() reads: base, sections, bytes by RVA, the fixups (patched into W.relocs)."""

    def __init__(self, code, data_backed=0x800, fixups=()):
        self.base = BASE
        self.sections = [Section('.text', 0x1000, 0x6E5000, 0, 0x6E5000, 0),
                         Section('.data', DATA - BASE, 0x2000, 0, data_backed, 0)]
        self.code = code
        self.fixups = set(fixups)

    def section(self, name):
        return next(s for s in self.sections if s.name == name)

    def backed(self, s):
        return min(s.vsize, s.rsize)

    def at_rva(self, rva, n):
        off = rva + BASE - TEXT
        return bytes(self.code[off:off + n]).ljust(n, b'\0'), b'\1' * n


def decoder(code, va):
    """A tiny x86 length decoder for the instructions the tests use."""
    out, i = [], 0
    sizes = {0xA1: 5, 0xB8: 5, 0xE8: 5, 0x90: 1, 0xC3: 1}
    while i < len(code):
        n = sizes.get(code[i], 1)
        out.append((va + i, n))
        i += n
    return out


def mov_eax_mem(addr):
    return bytes([0xA1]) + struct.pack('<I', addr)


def call(at, target):
    return bytes([0xE8]) + struct.pack('<i', target - (at + 5))


class Classify(unittest.TestCase):
    def setUp(self):
        self.saved = W.relocs
        W.relocs = lambda img: img.fixups

    def tearDown(self):
        W.relocs = self.saved

    def run_case(self, a, b, afix=(), bfix=(), starts=(TEXT,)):
        c, o = Fake(a, fixups=afix), Fake(b, fixups=bfix)
        return W.classify(c, o, TEXT, TEXT + len(a), list(starts), decoder)

    def test_abs_data_and_bss(self):
        a = mov_eax_mem(DATA + 0x10) + mov_eax_mem(DATA + 0x900)
        b = mov_eax_mem(DATA + 0x20) + mov_eax_mem(DATA + 0x8F0)
        fx = {TEXT + 1, TEXT + 6}
        rows = self.run_case(a, b, fx, fx)
        self.assertEqual([(r[2], r[3], r[4]) for r in rows],
                         [('abs .data', DATA + 0x10, 0x10), ('abs .bss', DATA + 0x900, -0x10)])
        self.assertEqual([r[1] for r in rows], [1, 2])          # unequal bytes of each operand

    def test_fixup_ours_lacks_is_code(self):
        a, b = mov_eax_mem(DATA + 0x10), mov_eax_mem(DATA + 0x20)
        rows = self.run_case(a, b, {TEXT + 1}, set())
        self.assertEqual([r[2] for r in rows], ['code'])

    def test_rel32_by_region(self):
        a = call(TEXT, 0x401005) + call(TEXT + 5, 0x980100)
        b = call(TEXT, 0x401019) + call(TEXT + 5, 0x9800C0)
        rows = self.run_case(a, b)
        self.assertEqual([(r[2], r[4]) for r in rows], [('rel32 thunks', 0x14), ('rel32 lib', -0x40)])

    def test_immediate_is_code(self):
        a = bytes([0xB8, 1, 0, 0, 0, 0xC3])
        b = bytes([0xB8, 2, 0, 0, 0, 0xC3])
        rows = self.run_case(a, b)
        self.assertEqual([(r[0], r[1], r[2]) for r in rows], [(TEXT, 1, 'code')])

    def test_moved_function(self):
        a = bytes([0xB8, 1, 0, 0, 0, 0xC3])
        b = bytes([0xB8, 2, 0, 0, 0, 0xC3])
        rows = self.run_case(a, b)
        moved = W.split_moved(rows, [(TEXT, '?f@@YAXXZ'), (TEXT + 0x40, '?g@@YAXXZ')],
                              [(TEXT, '?g@@YAXXZ', 'x.obj'), (TEXT + 0x40, '?f@@YAXXZ', 'x.obj')])
        self.assertEqual([r[2] for r in moved], ['moved'])
        unknown = W.split_moved(rows, [(TEXT, '?f@@YAXXZ')], [(TEXT, '?h@@YAXXZ', 'x.obj')])
        self.assertEqual([r[2] for r in unknown], ['code'])     # ?h has no client address, ?f none of ours
        kept = W.split_moved(rows, [(TEXT, '?f@@YAXXZ')], [(TEXT, '?f@@YAXXZ', 'x.obj')])
        self.assertEqual([r[2] for r in kept], ['code'])
        shifted = W.split_moved(rows, [(TEXT, '?f@@YAXXZ')], [(TEXT - 0x10, '?f@@YAXXZ', 'x.obj')])  # same, earlier
        self.assertEqual([r[2] for r in shifted], ['moved'])


class Objects(unittest.TestCase):
    def test_out_of_order(self):
        cat = {'a': 1, 'b': 2, 'c': 3, 'd': 4}
        self.assertEqual(W.out_of_order(['a', 'd', 'b', 'c'], cat), [('d', 4)])
        self.assertEqual(W.out_of_order(['a', 'x', 'b'], cat), [])

    def test_objects(self):
        rows = [(0x10, 4, 'moved', None, None), (0x30, 2, 'moved', None, None), (0x50, 1, 'code', None, None)]
        cf = [(0x10, 'f'), (0x20, 'g'), (0x30, 'h')]
        om = [(0x10, 'g', 'x.obj'), (0x20, 'h', 'x.obj'), (0x30, 'f', 'x.obj')]
        (o, b, bad), = W.objects(rows, cf, om)
        self.assertEqual((o, b), ('x.obj', 6))
        self.assertEqual(bad, [('f', 0x10, 0x30)])


class Levels(unittest.TestCase):
    def test_runs_merge_while_the_level_stays(self):
        rows = [(1, 4, 'abs .bss', 0x100, -8), (2, 4, 'abs .bss', 0x104, -8), (3, 2, 'abs .bss', 0x200, -16),
                (4, 4, 'abs .data', 0x50, 0)]
        self.assertEqual(W.level_runs(rows, 'abs .bss'), [[0x100, 0x104, -8, 2, 8], [0x200, 0x200, -16, 1, 2]])

    def test_summary_orders_by_bytes(self):
        rows = [(1, 1, 'code', None, None), (2, 4, 'abs .bss', 0x10, -8), (3, 4, 'abs .bss', 0x14, -8)]
        s = W.summary(rows)
        self.assertEqual(s[0][0], 'abs .bss')
        self.assertEqual(s[0][1]['bytes'], 8)
        self.assertEqual(s[0][1]['levels'][-8], 8)


if __name__ == '__main__':
    unittest.main()
