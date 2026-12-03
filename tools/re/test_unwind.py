"""unwind.py on a synthetic object and image (python -m unittest tools/re/test_unwind.py, or run it; no VM, no
client.exe): a two-state map (state 0 a destructor funclet, state 1 a NULL action, CordCon 0x84F640's kind),
written as a real COFF object for objmatch's reader, against a fake client image built the same way."""
import os
import struct
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import unwind  # noqa: E402
from objmatch import CoffObject  # noqa: E402

DIR32, REL32 = 0x06, 0x14


def coff(sections, symbols):
    """A minimal i386 COFF object. sections: [(name, flags, bytes, [(offset, symbol index, type)])];
    symbols: [(name, value, section number, type, class)] (no aux records)."""
    nsec = len(sections)
    head = 20 + 40 * nsec
    raw, rels, pos = [], [], head
    for _, _, data, relocs in sections:
        raw.append(pos)
        pos += len(data)
    for _, _, data, relocs in sections:
        rels.append(pos)
        pos += 10 * len(relocs)
    symptr = pos
    out = bytearray(struct.pack('<HHIIIHH', 0x14C, nsec, 0, symptr, len(symbols), 0, 0))
    for k, (name, flags, data, relocs) in enumerate(sections):
        out += struct.pack('<8sIIIIIIHHI', name.encode(), 0, 0, len(data), raw[k], rels[k], 0, len(relocs), 0, flags)
    for _, _, data, _ in sections:
        out += data
    for _, _, _, relocs in sections:
        for off, si, typ in relocs:
            out += struct.pack('<IIH', off, si, typ)
    strtab = bytearray(b'\0\0\0\0')
    for name, value, secnum, typ, cls in symbols:
        if len(name) <= 8:
            n = name.encode().ljust(8, b'\0')
        else:
            n = struct.pack('<II', 0, len(strtab))
            strtab += name.encode() + b'\0'
        out += n + struct.pack('<IhHBB', value, secnum, typ, cls, 0)
    struct.pack_into('<I', strtab, 0, len(strtab))
    return bytes(out + strtab)


FUNC = b'\x6A\xFF\x68\0\0\0\0\x64\xA1\0\0\0\0\xC3'          # push -1; push handler; mov eax, fs:[0]; ret
FUNCLET = b'\x8D\x4D\xF0\xE9\0\0\0\0'                         # lea ecx, [ebp-10h]; jmp ??1A


def our_object(states=((-1, True), (0, False))):
    """.text f, .text$x (funclet at 0, handler at 8), .xdata$x (FuncInfo at 0, unwind map at 20)."""
    textx = bytearray(FUNCLET + b'\xB8\0\0\0\0\xE9\0\0\0\0')
    xdata = bytearray(struct.pack('<IIIII', 0x19930520, len(states), 20, 0, 0))
    xrel = [(8, 2, DIR32)]
    for k, (to, act) in enumerate(states):
        xdata += struct.pack('<iI', to, 0)
        if act:
            xrel.append((20 + 8 * k + 4, 1, DIR32))
    # the handler's push in .text points at .text$x + 8 (the addend in place)
    sections = [('.text', 0x60500020, FUNC[:3] + struct.pack('<I', 8) + FUNC[7:], [(3, 1, DIR32)]),
                ('.text$x', 0x60501020, bytes(textx), [(4, 3, REL32), (9, 2, DIR32), (14, 4, REL32)]),
                ('.xdata$x', 0x40401040, bytes(xdata), xrel)]
    symbols = [('_f', 0, 1, 0x20, 2), ('.text$x', 0, 2, 0, 3), ('.xdata$x', 0, 3, 0, 3),
               ('??1A@@QAE@XZ', 0, 0, 0x20, 2), ('___CxxFrameHandler', 0, 0, 0x20, 2)]
    return coff(sections, symbols)


class FakeImage:
    """client_map's view of an image: data, offset(), u32(); one flat section at BASE."""
    BASE = 0x1000

    def __init__(self, states=((-1, True), (0, False)), funclet=FUNCLET, dtor=0x1300):
        d = bytearray(0x400)
        d[0:7] = b'\x6A\xFF\x68' + struct.pack('<I', 0x1108)
        f = bytearray(funclet)
        struct.pack_into('<i', f, 4, dtor - (0x1100 + 8))
        d[0x100:0x108] = f
        d[0x108:0x112] = b'\xB8' + struct.pack('<I', 0x1200) + b'\xE9\0\0\0\0'
        d[0x200:0x214] = struct.pack('<IIIII', 0x19930520, len(states), 0x1214, 0, 0)
        for k, (to, act) in enumerate(states):
            struct.pack_into('<iI', d, 0x214 + 8 * k, to, 0x1100 if act else 0)
        d[0x080:0x082] = b'\x55\xC3'                                    # a function with no frame handler
        self.data = bytes(d)

    def offset(self, va):
        return va - self.BASE if self.BASE <= va < self.BASE + len(self.data) else None

    def u32(self, va):
        return struct.unpack_from('<I', self.data, self.offset(va))[0]

    def incremental_thunks(self):
        return {}


class Unwind(unittest.TestCase):
    def setUp(self):
        fd, self.path = tempfile.mkstemp(suffix='.obj')
        os.write(fd, our_object())
        os.close(fd)
        self.obj = CoffObject(self.path)
        _, self.sec, self.s, self.e = next(f for f in self.obj.functions() if f[0] == '_f')

    def tearDown(self):
        os.remove(self.path)

    def ours(self):
        return unwind.obj_map(self.obj, self.sec, self.s, self.e)

    def test_reads_both_sides(self):
        o, c = self.ours(), unwind.client_map(FakeImage(), 0x1000)
        self.assertEqual([(t, bool(a)) for t, a in o['states']], [(-1, True), (0, False)])
        self.assertEqual(c['states'], [(-1, 0x1100), (0, 0)])
        self.assertEqual(o['funclets'][(1, 0)], (0, 8))

    def test_same_map(self):
        img = FakeImage()
        self.assertEqual(unwind.compare(self.ours(), unwind.client_map(img, 0x1000), img), [])

    def test_extra_null_state(self):
        # the client's third state, a NULL action under state 0 (a folded branch's object): bytes alone miss it
        img = FakeImage(states=((-1, True), (0, False), (0, False)))
        self.assertEqual(unwind.compare(self.ours(), unwind.client_map(img, 0x1000), img), ['states 2/3'])

    def test_parent_and_action(self):
        img = FakeImage(states=((-1, True), (-1, True)))
        self.assertEqual(unwind.compare(self.ours(), unwind.client_map(img, 0x1000), img),
                         ['state 1 parent 0/-1', 'state 1 action NULL/funclet'])

    def test_funclet_code_and_target(self):
        img = FakeImage(funclet=b'\x8D\x4D\xEC\xE9\0\0\0\0')
        self.assertEqual(unwind.compare(self.ours(), unwind.client_map(img, 0x1000), img),
                         ['state 0 funclet code differs at +2'])
        img = FakeImage()
        known = {'??1A@@QAE@XZ': {0x1300}}
        self.assertEqual(unwind.compare(self.ours(), unwind.client_map(img, 0x1000), img, known), [])
        known = {'??1A@@QAE@XZ': {0x1340}}
        self.assertEqual(unwind.compare(self.ours(), unwind.client_map(img, 0x1000), img, known),
                         ['state 0 funclet calls 0x1300, ours ??1A@@QAE@XZ'])

    def test_no_handler(self):
        img = FakeImage()
        self.assertIsNone(unwind.client_map(img, 0x1080))
        self.assertEqual(unwind.compare(None, None), [])
        self.assertEqual(unwind.compare(self.ours(), None), ['ours has 2 states, client no frame handler'])
        self.assertEqual(trybatch_flag(['states 5/6']), ' UNWIND 1 (states 5/6)')

    def test_kinds_and_table(self):
        d = ['not exact', 'states 7/6', 'state 1 funclet code differs at +2', 'state 4 funclet code differs at +2']
        self.assertEqual(unwind.kinds(d), ['states', 'funclet code'])
        self.assertEqual(unwind.kinds(['client has 2 states, ours no frame handler']), ['handler'])
        self.assertEqual(unwind.kinds(['state 7 funclet calls 0x4A0810, ours x']), ['callee'])
        rows = [('b/app/obj/x.obj', 's', 1, d), ('b/app/obj/y.obj', 't', 2, ['tries [] / [(0, 1, 2, 1)]'])]
        self.assertEqual(unwind.tally(rows), {'states': 1, 'funclet code': 1, 'tries': 1})
        table = unwind.by_lib(['b/app/obj/x.obj', 'b/wlib/obj/z.obj'], rows,
                              {'b/app/obj/x.obj': 3, 'b/wlib/obj/z.obj': 4})
        self.assertEqual(table[1].split()[:5], ['app', '3', '2', '1', '1'])
        self.assertEqual(table[2].split()[:3], ['wlib', '4', '0'])


def trybatch_flag(diffs):
    return unwind.summary_line(diffs)


if __name__ == '__main__':
    unittest.main()
