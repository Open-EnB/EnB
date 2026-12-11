"""imageblockers.py on synthetic contribution lists: python -m unittest tools.re.test_imageblockers (or run this file)."""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import imageblockers as B  # noqa: E402

R = B.Row


def client():
    return [R(0x1000, 0x40, 0x30, 1, 'a', ''),          # exact, same on both sides
            R(0x1040, 0x60, 0x48, 1, 'b', ''),          # not exact, ours 16 bytes longer
            R(0x10A0, 0x30, 0x20, 1, 'c', ''),          # exact, ours placed out of order
            R(0x10D0, 0x40, 0x30, 1, 'd', ''),          # exact, ours a short slot longer (excluded)
            R(0x1110, 0x20, 0x10, 0, '', 'x.cpp'),      # not exact, only the client has it
            R(0x1130, 0x80, 0x60, 1, '', 'y.cpp'),      # not exact, unnamed: ours Unknown_001130, another body
            R(0x11B0, 0x30, 0x20, 0, 'e', ''),          # not exact, same extent, ours a thunk more
            R(0x11E0, 0x30, 0x20, 1, 'f', '')]          # not exact, same extent, another body


def ours():
    return [R(0x1000, 0x40, 0x30, 1, 'a', 'a.obj'),
            R(0x1040, 0x70, 0x58, 1, 'b', 'a.obj'),
            R(0x10B0, 0x50, 0x40, 1, 'd', 'a.obj'),
            R(0x1130, 0x80, 0x68, 1, '?Unknown_001130@Y@@QAEXXZ', 'y.obj'),
            R(0x11B0, 0x30, 0x20, 1, 'e', 'y.obj'),
            R(0x11E0, 0x30, 0x28, 1, 'f', 'y.obj'),
            R(0x1210, 0x30, 0x20, 1, 'c', 'z.obj'),
            R(0x1240, 0x30, 0x20, 1, '??0Inline@@QAE@XZ', 'z.obj')]   # an inline out of line


PAIRS = {0x1000: 0x1000, 0x1040: 0x1040, 0x10A0: 0x1210, 0x10D0: 0x10B0, 0x11B0: 0x11B0, 0x11E0: 0x11E0}
EXACT = {0x1000, 0x10A0, 0x10D0}


class Blockers(unittest.TestCase):
    def run_it(self, include_exact=False):
        rows, st = B.find_blockers(client(), ours(), PAIRS, 0, EXACT, {0x1040: 'res 12'}, {0x1130: 'parked'},
                                   include_exact)
        return {('~' if r['approx'] else '') + '%X' % r['client']: r for r in rows}, st

    def test_kinds(self):
        rows, _ = self.run_it()
        self.assertEqual({k: r['kind'] for k, r in rows.items()},
                         {'1040': 'slot', '~10A0': 'extra', '1110': 'missing', '1130': 'body', '11B0': 'thunk',
                          '11E0': 'body'})
        self.assertEqual(rows['1040']['delta'], 0x10)
        self.assertEqual(rows['1040']['residue'], 'res 12')
        self.assertEqual(rows['1110']['delta'], -0x20)
        self.assertEqual(rows['1110']['unit'], 'x.cpp')
        self.assertEqual(rows['~10A0']['name'], '??0Inline@@QAE@XZ')
        self.assertEqual(rows['~10A0']['residue'], '')        # an approximate address takes no marker

    def test_named_by_address(self):
        rows, _ = self.run_it()
        self.assertEqual(rows['1130']['our_size'], 0x68)       # paired through Unknown_001130 (another body size)
        self.assertEqual(rows['1130']['parked'], 'parked')
        self.assertEqual(rows['1130']['unit'], 'y.obj')

    def test_levels(self):
        rows, _ = self.run_it()
        self.assertEqual(rows['1040']['level'], 0)
        self.assertEqual(rows['11B0']['level'], 0)
        self.assertEqual(rows['1110']['level'], -0x20)         # behind d's anchor (0x10D0 -> 0x10B0); c is out of order

    def test_reconciles(self):
        rows, st = self.run_it()
        self.assertEqual(st['region'], st['delta listed'] + st['delta exact'])
        self.assertEqual(st['delta exact'], 0x10)
        rows, _ = self.run_it(include_exact=True)
        self.assertTrue(rows['10D0']['exact'])

    def test_marker_residues(self):
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, 'ne.md')
            with open(p, 'w', encoding='utf-8') as f:
                f.write('| File:line | Function | Form | Comment |\n|---|---|---|---|\n'
                        '| `app/a.cpp:5` | `A::F` | marker | NOT EXACT 0x401000: registers only, res 46 (x) |\n'
                        '| `app/b.cpp:9` | `B::G` | marker | NOT EXACT: shape (explain.py, 21 masked rows) |\n')
            got = B.marker_residues(p, {0x402000: 'B::G'})
        self.assertEqual(got, {0x401000: 'res 46 app/a.cpp:5', 0x402000: 'res 21 app/b.cpp:9'})


class Moved(unittest.TestCase):
    def test_nearest_over_the_whole_list(self):
        # x1 (far, earlier in client order) and x2 (near) both lack a name pair; ours has one copy y of their size behind
        # another pair (r): the nearest client row takes it, not the first in client order (galaxy_map_render, IM5)
        c = [R(0x0F00, 0x40, 0x30, 1, 'p', ''), R(0x1000, 0x30, 0x20, 0, '', ''),
             R(0x2000, 0x20, 0x10, 1, 'q', ''), R(0x2020, 0x30, 0x20, 1, '', ''), R(0x2060, 0x20, 0x10, 1, 'r', '')]
        o = [R(0x0F00, 0x40, 0x30, 1, 'p', 'a.obj'), R(0x2000, 0x20, 0x10, 1, 'q', 'a.obj'),
             R(0x2020, 0x20, 0x10, 1, 'r', 'a.obj'), R(0x2040, 0x30, 0x20, 1, '?y', 'a.obj')]
        out, left_c, left_o = B.match(c, o, {0x0F00: 0x0F00, 0x2000: 0x2000, 0x2060: 0x2020})
        moved = [(x.start, y.start) for x, y, how in out if how == 'moved']
        self.assertEqual(moved, [(0x2020, 0x2040)])
        self.assertEqual([x.start for x in left_c], [0x1000])
        self.assertEqual(left_o, [])

    def test_run_keeps_its_order(self):
        # three same-size client rows behind one pair, ours behind another pair (so not matched in a group): nearest first alone
        # would cross them (each of ours is nearest the first client row); the run pairs them in order
        c = [R(0x1000, 0x40, 0x30, 1, 'p', ''), R(0x1040, 0x30, 0x20, 1, '', ''), R(0x1070, 0x30, 0x20, 1, '', ''),
             R(0x10A0, 0x30, 0x20, 1, '', ''), R(0x2000, 0x40, 0x30, 1, 'q', '')]
        o = [R(0x0E00, 0x40, 0x30, 1, 'p', 'a.obj'), R(0x0F40, 0x40, 0x30, 1, 'q', 'a.obj'),
             R(0x0F80, 0x30, 0x20, 1, '?x', 'a.obj'), R(0x0FB0, 0x30, 0x20, 1, '?y', 'a.obj'),
             R(0x0FE0, 0x30, 0x20, 1, '?z', 'a.obj')]
        out, _lc, _lo = B.match(c, o, {0x1000: 0x0E00, 0x2000: 0x0F40})
        moved = sorted((x.start, y.start) for x, y, how in out if how == 'moved')
        self.assertEqual(moved, [(0x1040, 0x0F80), (0x1070, 0x0FB0), (0x10A0, 0x0FE0)])


class Callers(unittest.TestCase):
    def test_call_sites(self):
        import struct
        base = 0x1000
        body = bytearray(b'\xCC' * 0x80)

        def call(at, dest):
            body[at - base] = 0xE8
            struct.pack_into('<i', body, at - base + 1, dest - (at + 5))
        call(0x1004, 0x1060)                                   # f (0x1000) calls the inline 0x1060 directly
        call(0x1024, 0x1040)                                   # g (0x1020) through its thunk 0x1040
        call(0x102A, 0x1070)                                   # g calls something else
        body[0x1040 - base] = 0xE9                             # the thunk table's jmp (not a call)
        got = B.call_sites(bytes(body), base, base, base + 0x80, [0x1000, 0x1020, 0x1040], [0x1060], [(0x1040, 0x1060)])
        self.assertEqual(dict(got), {0x1060: [0x1000, 0x1020]})

    def test_extra_takes_its_caller(self):
        rows, _ = B.find_blockers(client(), ours(), PAIRS, 0, EXACT, {0x11E0: 'res 3'}, {}, False, {0x1240: [0x11E0]})
        x = [r for r in rows if r['kind'] == 'extra'][0]
        self.assertEqual((x['client'], x['approx'], x['residue'], x['callers']), (0x11E0, True, 'res 3', 'f@11E0'))


if __name__ == '__main__':
    unittest.main()
