"""objmatch.py's crediting rules on invented cases (python -m unittest tools/re/test_objmatch.py).

A rule's test gives it a small made-up situation with one right answer, and the near misses it must refuse. Do not pin
a rule to a real function of build/app/obj: a rename, an edit or another rule crediting the function first breaks such
a test with nothing wrong (19 of them had gone stale by 2026-12-08). A rule that loses real functions shows in
verify.py's pairs (pairs_cmp.py); one that credits too much shows there only as a gain, so test the refusals here.

Two rules are still tested on real objects, NamedAway and NamedAwayAlone: match_objects holds them inline. They read
the main tree's build/ (EA's names, which no rename moves) and skip when an object is missing. With no test of their
own: the rules that read calls, unwind funclets and pushed addresses out of real code (USE_FUNCLET_CALLS / _TIES /
_NOTEXACT / _PLACED, USE_PUSHED_*, USE_CALL_TIES, USE_CK_CALLSEQ*, USE_CR1_NAMED_TARGETS, how USE_CR6_* / USE_CR7_*
locate a caller, USE_CR2_EXTERN_DATA, USE_CR2_XCU_STARTS) and USE_CONTRIB_SHORTS; verify's pairs are their check.
"""
import collections
import os
import struct
import sys
import types
import unittest
from unittest import mock

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import clientimage  # noqa: E402
import objmatch  # noqa: E402

MAIN = os.path.normpath(os.path.join(REPO, '..', '..', '..')) if os.sep + '.work' + os.sep in REPO else REPO
# retail client.exe is bring-your-own: CI does not have it
needs_client = unittest.skipUnless(os.path.exists(clientimage.DEFAULT_CLIENT), 'retail client.exe not present')


class FuncletNamed(unittest.TestCase):
    def test_reach(self):
        # ~StringClass reached at 0x431C80 and at 0x67F660, which symbols.json names FontSoundStruct's destructor:
        # the named one is dropped; a single reach stays (a linker fold is named with one of its symbols only)
        sym = '??1StringClass@@QAE@XZ'
        self.assertEqual(objmatch.funclet_reach({sym: {0x431C80, 0x67F660}}), {sym: {0x431C80}})
        self.assertEqual(objmatch.funclet_reach({sym: {0x67F660}}), {sym: {0x67F660}})
        objmatch.USE_FUNCLET_NAMED = False
        try:
            self.assertEqual(objmatch.funclet_reach({sym: {0x431C80, 0x67F660}}), {sym: {0x431C80, 0x67F660}})
        finally:
            objmatch.USE_FUNCLET_NAMED = True


class XcuSubrun(unittest.TestCase):
    """C15: soundlib's first window holds sectorsound's guard initialiser 0x43D2F0 too (5 table entries, 4
    initialisers); the one consecutive sub-run that fits is soundlib's. Synthetic fits: the guard entry fits no
    soundlib initialiser."""
    RUN = [0x43D2F0, 0x43D320, 0x43E780, 0x43E8B0, 0x441880]

    def test_subrun(self):
        fits = lambda sub: sub[0] != 0x43D2F0
        self.assertEqual(objmatch.xcu_subrun(self.RUN, 4, fits), self.RUN[1:])
        self.assertIsNone(objmatch.xcu_subrun(self.RUN, 4, lambda sub: True))     # two fit: none credited
        self.assertIsNone(objmatch.xcu_subrun(self.RUN, 6, lambda sub: True))
        objmatch.USE_XCU_SUBRUN = False
        try:
            self.assertIsNone(objmatch.xcu_subrun(self.RUN, 4, fits))
            self.assertEqual(objmatch.xcu_subrun(self.RUN[1:], 4, fits), self.RUN[1:])
        finally:
            objmatch.USE_XCU_SUBRUN = True


class N4XcuZeroStretch(unittest.TestCase):
    """USE_N4_XCU_ZERO_STRETCH (N4, run 2026-12-02): the zero-bounded table stretch is the object's. Synthetic: the
    client's stretches around main.obj (entries 17-20, 21-23, 24-27) and udpconn.obj ([0x82C600, 0x82EC80]); every
    initialiser fullmatches everywhere, so only the count, the nearness, the claims and the holders decide."""
    STRETCHES = [[0x4441E0, 0x444200, 0x444220, 0x444240], [0x4442C0, 0x445260, 0x445540],
                 [0x445630, 0x445660, 0x445680, 0x4456A0], [0x82C600, 0x82EC80]]

    def setUp(self):
        self.saved = objmatch.xcu_zero_stretches, objmatch._fullmatch_at
        objmatch.xcu_zero_stretches = lambda img: self.STRETCHES
        objmatch._fullmatch_at = lambda obj, sec, s, length, text, base, a: True

    def tearDown(self):
        objmatch.xcu_zero_stretches, objmatch._fullmatch_at = self.saved

    @staticmethod
    def _defs(names):
        return {n: ({'symbol': n, 'status': 'short', 'addresses': []}, None, 1, 0, 10) for n in names}

    def test_credited(self):
        inits = ['_$E17', '_$E23', '_$E308']
        order = [((1, 0), None, None), ((2, 0), 0x445330, None), ((3, 0), 0x526DE0, None)]   # own: hooks, WinMain
        claimed, holders = collections.defaultdict(set), collections.defaultdict(set)
        got = objmatch.xcu_zero_stretch(None, inits, order, self._defs(inits), claimed, object(), b'', 0, holders)
        self.assertEqual(got, {'_$E17': 0x4442C0, '_$E23': 0x445260, '_$E308': 0x445540})
        claimed[0x445260].add('_$E99')      # another symbol holds an entry: refused
        self.assertEqual(objmatch.xcu_zero_stretch(None, inits, order, self._defs(inits), claimed, object(), b'', 0,
                                                   holders), {})

    def test_other_object_refused(self):
        # unknown_82ecb0.obj: two header initialisers, own code 0x82ECB0; udpconn.obj is exact at its own stretch
        inits = ['_$E24', '_$E26']
        order = [((1, 0), 0x82ECB0, None)]
        claimed, holders = collections.defaultdict(set), collections.defaultdict(set)
        obj = object()
        self.assertEqual(objmatch.xcu_zero_stretch(None, inits, order, self._defs(inits), claimed, obj, b'', 0,
                                                   holders), {'_$E24': 0x82C600, '_$E26': 0x82EC80})
        holders[0x82EC80].add(id(object()))     # udpconn's guard exact there (same `_$E` names: claimed misses it)
        self.assertEqual(objmatch.xcu_zero_stretch(None, inits, order, self._defs(inits), claimed, obj, b'', 0,
                                                   holders), {})


class HeldOrder(unittest.TestCase):
    """USE_HELD_ORDER (N5's proposal, N11, run 2026-12-02): a gap between exact own P 0x1000 and Q 0x1040 holds a
    template copy another object's exact function already holds (0x1010, 0x10 bytes) and one short own stub; the held
    start is skipped and the stub takes the free one, 0x1020. Synthetic: every body fullmatches everywhere, D80's
    checks keep every candidate, the text is padding, so only the starts, the claims and the counts decide."""
    BASE = 0x1000

    class _Obj:
        def __init__(self, own):
            self._own = own

        def own(self, sec):
            return self._own

    def setUp(self):
        self.saved = objmatch._verified_starts, objmatch._fullmatch_at, objmatch.break_tie, objmatch.USE_HELD_ORDER
        self.starts = [0x1000, 0x1010, 0x1020, 0x1040]
        objmatch._verified_starts = lambda img: self.starts
        objmatch._fullmatch_at = lambda obj, sec, s, length, text, base, a: True
        objmatch.break_tie = lambda obj, sec, s, length, text, base, hits, img, known=None: (list(hits), [])
        objmatch.USE_HELD_ORDER = True

    def tearDown(self):
        (objmatch._verified_starts, objmatch._fullmatch_at, objmatch.break_tie,
         objmatch.USE_HELD_ORDER) = self.saved

    def _run(self):
        own, other = self._Obj(True), self._Obj(False)
        p = ({'symbol': 'P', 'status': 'exact', 'addresses': ['0x1000']}, own, 1, 0x00, 0x10)
        stub = ({'symbol': 'stub', 'status': 'short', 'addresses': []}, own, 1, 0x10, 0x08)
        q = ({'symbol': 'Q', 'status': 'exact', 'addresses': ['0x1040']}, own, 1, 0x20, 0x10)
        held = ({'symbol': 'copy', 'status': 'exact', 'addresses': ['0x1010']}, other, 1, 0x00, 0x10)
        claimed = collections.defaultdict(set)
        for sym, a in (('P', 0x1000), ('copy', 0x1010), ('Q', 0x1040)):
            claimed[a].add(sym)
        text = b'\xCC' * 0x60
        return [(it[0]['symbol'], a) for it, a in
                objmatch.short_order(None, [p, stub, q, held], text, self.BASE, claimed, {})]

    def test_credited(self):
        self.assertEqual(self._run(), [('stub', 0x1020)])
        objmatch.USE_HELD_ORDER = False     # short_order's count test fails (two starts, one member)
        self.assertEqual(self._run(), [])

    def test_counts_disagree_refused(self):
        self.starts = [0x1000, 0x1010, 0x1020, 0x1030, 0x1040]     # two free starts for one member
        self.assertEqual(self._run(), [])


class SameNameComdat(unittest.TestCase):
    """USE_CB_SAME_NAME (run 2026-12-03): COMDAT F is exact at 0x1010 from one object (its callers placed it) and tied
    in another (skill_data's vector<unsigned long>::insert, selector's 0x4A0880); the tied copy takes 0x1010. Refused
    when the name is exact at two addresses, and for own code; another symbol at the address does not refuse it."""
    BASE = 0x1000

    class _Obj:
        def __init__(self, own):
            self._own = own

        def own(self, sec):
            return self._own

    def setUp(self):
        self.saved = objmatch._fullmatch_at, objmatch.break_tie
        objmatch._fullmatch_at = lambda obj, sec, s, length, text, base, a: True
        objmatch.break_tie = lambda obj, sec, s, length, text, base, hits, img, known=None: (list(hits), [])

    def tearDown(self):
        objmatch._fullmatch_at, objmatch.break_tie = self.saved

    def _run(self, placed=('0x1010',), other=(), own=False):
        comdat = self._Obj(False)
        items = [({'symbol': 'F', 'status': 'exact', 'addresses': [a]}, comdat, 1, 0, 0x10) for a in placed]
        tied = ({'symbol': 'F', 'status': 'multiple', 'addresses': ['0x1000', '0x1010']}, self._Obj(own), 1, 0, 0x10)
        claimed = collections.defaultdict(set)
        for a in placed:
            claimed[int(a, 16)].add('F')
        for a in other:
            claimed[a].add('G')
        got = objmatch.same_name_comdats(None, items + [tied], set(), claimed, b'\xCC' * 0x40, self.BASE, {})
        return [(it[0]['symbol'], a) for it, a in got]

    def test_credited(self):
        self.assertEqual(self._run(), [('F', 0x1010)])

    def test_refused(self):
        self.assertEqual(self._run(placed=('0x1010', '0x1020')), [])
        self.assertEqual(self._run(other=(0x1010,)), [('F', 0x1010)])
        self.assertEqual(self._run(own=True), [])


class RelocTargetTie(unittest.TestCase):
    """USE_RELOC_TARGET_TIE (N14, run 2026-12-02): a function tied at 0x1000 / 0x1010 whose copies differ only in a
    pushed function address (`push imm32`: 0x3000, a thunk to 0x2000, and 0x2010); its target symbol T is exact at
    0x2010, so 0x1010 is credited. Synthetic, as unknown_474530.obj's ??_E 0x47CCE0 / 0x47CDA0 and their element
    destructors ??1 0x47D1B0 / 0x47D1F0."""
    BASE = 0x1000

    class _Obj:
        def reloc_targets(self, sec, s, length):
            return [(1, 4, 0x06, {'name': 'T', 'class': 2, 'type': 0x20, 'section': 1}, b'\0\0\0\0')]

        def literal(self, sym):
            return None

    def _run(self, exact):
        text = (b'\x68' + (0x3000).to_bytes(4, 'little') + b'\xC3' + b'\xCC' * 10 +
                b'\x68' + (0x2010).to_bytes(4, 'little') + b'\xC3' + b'\xCC' * 10)
        tied = {'symbol': 'F', 'status': 'multiple', 'addresses': ['0x1000', '0x1010']}
        results = [(tied, self._Obj(), 1, 0, 6)] + [
            ({'symbol': sym, 'status': 'exact', 'addresses': [f'0x{a:06X}']}, self._Obj(), 1, 0, 6) for sym, a in exact]
        pending = [(tied, self._Obj(), 1, 0, 6, [0x1000, 0x1010])]
        got = objmatch.reloc_target_ties(results, pending, set(), collections.defaultdict(set), text, self.BASE,
                                         {0x3000: 0x2000})
        return [(it[0]['symbol'], a) for it, a in got]

    def test_credited(self):
        self.assertEqual(self._run([('T', 0x2010)]), [('F', 0x1010)])
        self.assertEqual(self._run([('T', 0x2000)]), [('F', 0x1000)])     # the thunk followed

    def test_target_not_exact_refused(self):
        self.assertEqual(self._run([]), [])
        self.assertEqual(self._run([('U', 0x2010)]), [])                  # another symbol there is no evidence
        self.assertEqual(self._run([('T', 0x2010), ('T', 0x2000)]), [])   # two exact copies: no one address


@needs_client
class NbXcuStretch(unittest.TestCase):
    """D246 (NB): USE_NB_XCU_STRETCH's test, xcu_in_stretch on the client's CRT table. auxdata.obj's <string> guard
    `_$E32` took 0x4A7840 (CRT entry 60) by the range round in the full app run, where delta_money.obj's own `_$E32`
    sits by the table round, past delta.obj's entries 50-53, with auxdata's PermStringInit 0x4A3B80 at entry 49:
    entry 60 lies outside auxdata's stretch and inside delta_money's (the full run: that one credit gone, nothing
    else changed). Synthetic results, so no object is needed."""
    def test_stretch(self):
        img = objmatch.ClientImage(objmatch.DEFAULT_CLIENT)

        class Obj:
            pass
        root, delta, money = Obj(), Obj(), Obj()

        def res(obj, sym, a):
            return ({'symbol': sym, 'status': 'exact', 'addresses': [f'0x{a:06X}']}, obj, 1, 0, 16)
        results = [res(root, '_$E5', 0x4A3B80), res(root, '_$E32', 0x42B2F0), res(delta, '_$E5', 0x4A4C90),
                   res(money, '_$E5', 0x4A7000), res(money, '_$E32', 0x4A7840)]
        listed = {id(root): {'_$E5', '_$E32'}, id(delta): {'_$E5'}, id(money): {'_$E5', '_$E32'}}
        self.assertFalse(objmatch.xcu_in_stretch(img, results, root, listed, 0x4A7840))
        self.assertTrue(objmatch.xcu_in_stretch(img, results, money, listed, 0x4A7840))
        self.assertTrue(objmatch.xcu_in_stretch(img, results, root, listed, 0x4A3B80))
        self.assertTrue(objmatch.xcu_in_stretch(img, results, root, listed, 0x4A3B40))   # no table entry
        other = Obj()
        listed[id(other)] = {'_$E5'}
        self.assertTrue(objmatch.xcu_in_stretch(img, results, other, listed, 0x4A7840))  # no own entry: no bound


@needs_client
class NamedAway(unittest.TestCase):
    """WA (run 2026-11-17b, USE_NAMED_AWAY): wwaudio's inlined-loop ??_E_LOGICAL_TYPE_STRUCT matches 0x9DA8C0
    (mixfile's FileOffsetStruct copy, also soundstreamhandle.obj's ??_E_ENUM_VALUE's match); symbols.json names the
    client's copy 0x4338D0 (Resize<_LOGICAL_TYPE_STRUCT> 0x9F6A80 calls it), so the 0x9DA8C0 credit is dropped."""
    def test_named_away(self):
        objs = os.path.join(MAIN, 'build', 'wwaudio', 'obj')
        paths = [os.path.join(objs, n) for n in ('WWAudio.obj', 'soundstreamhandle.obj')]
        if not all(os.path.exists(p) for p in paths):
            self.skipTest(f'{objs} missing')
        img = objmatch.ClientImage(objmatch.DEFAULT_CLIENT)
        sym = '??_E_LOGICAL_TYPE_STRUCT@WWAudioClass@@QAEPAXI@Z'
        resize = '?Resize@?$DynamicVectorClass@U_LOGICAL_TYPE_STRUCT@WWAudioClass@@@@UAE_NHPBU_LOGICAL_TYPE_STRUCT@WWAudioClass@@@Z'
        res = {(r['object'], r['symbol']): r for r in objmatch.match_objects(img, paths)}
        self.assertEqual(res[('WWAudio.obj', sym)]['status'], 'none')
        self.assertEqual(res[('WWAudio.obj', sym)]['named_away'], '0x4338D0')
        self.assertEqual(res[('WWAudio.obj', resize)]['addresses'], ['0x9F6A80'])
        objmatch.USE_NAMED_AWAY = False
        try:
            res = {(r['object'], r['symbol']): r for r in objmatch.match_objects(img, paths)}
        finally:
            objmatch.USE_NAMED_AWAY = True
        self.assertEqual((res[('WWAudio.obj', sym)]['status'], res[('WWAudio.obj', sym)]['addresses']),
                         ('exact', ['0x9DA8C0']))


@needs_client
class NamedAwayAlone(unittest.TestCase):
    """NA (run 2026-11-17b, USE_NAMED_AWAY_ALONE): wwsaveload's inlined-loop ??_E_ENUM_VALUE matches only 0x9DA8C0
    (mixfile's FileOffsetStruct ??_E; no other symbol of the run is exact there); D88's self name is 0x433970, so the
    lone, untie-broken credit is dropped."""
    def test_named_away_alone(self):
        p = os.path.join(MAIN, 'build', 'wwsaveload', 'obj', 'twiddler.obj')
        if not os.path.exists(p):
            self.skipTest(f'{p} missing')
        img = objmatch.ClientImage(objmatch.DEFAULT_CLIENT)
        sym = '??_E_ENUM_VALUE@EnumParameterClass@@QAEPAXI@Z'
        r = {x['symbol']: x for x in objmatch.match_objects(img, [p])}[sym]
        self.assertEqual((r['status'], r['named_away'], r.get('named_away_alone')), ('none', '0x433970', True))
        objmatch.USE_NAMED_AWAY_ALONE = False
        try:
            r = {x['symbol']: x for x in objmatch.match_objects(img, [p])}[sym]
        finally:
            objmatch.USE_NAMED_AWAY_ALONE = True
        self.assertEqual((r['status'], r['addresses']), ('exact', ['0x9DA8C0']))


class _Obj:
    """A stand-in object file: every section is the object's own code, or (own=False) a COMDAT."""
    def __init__(self, own=True, path='a.obj'):
        self._own, self.path = own, path

    def own(self, sec):
        return self._own


class _Synthetic(unittest.TestCase):
    """Invented addresses, text that is all padding. Every body fullmatches everywhere and D80's checks keep every
    candidate, so only the rule under test decides; `self.starts` are the client's verified starts."""
    BASE = 0x1000
    TEXT = b'\xCC' * 0x8000

    def setUp(self):
        self.starts = []
        self.patch('_verified_starts', lambda img: self.starts)
        self.patch('_fullmatch_at', lambda obj, sec, s, length, text, base, a: True)
        self.patch('break_tie', lambda obj, sec, s, length, text, base, hits, img, known=None: (list(hits), []))

    def patch(self, name, value):
        p = mock.patch.object(objmatch, name, value)
        p.start()
        self.addCleanup(p.stop)

    @staticmethod
    def item(obj, sym, start, addr=None, status=None, length=0x10):
        """A result at offset START of OBJ, exact at ADDR or (no address) of STATUS."""
        return ({'symbol': sym, 'status': status or 'exact', 'addresses': [f'0x{addr:06X}'] if addr else []},
                obj, 1, start, length)

    @staticmethod
    def claims(results, *more):
        claimed = collections.defaultdict(set)
        for r, *_ in results:
            for a in r['addresses'] if r['status'] == 'exact' else ():
                claimed[int(a, 16)].add(r['symbol'])
        for a in more:
            claimed[a].add('another')
        return claimed

    @staticmethod
    def got(pairs):
        return [(it[0]['symbol'], a) for it, a in pairs]


class OrderRules(_Synthetic):
    """The rules that place an object's own functions by object order: short_order (USE_SHORT_ORDER, USE_GAP_ORDER),
    edge_order, gap_edges and cr2_tiling. P is exact at 0x1000 and Q at 0x1040, two functions lie between them."""

    def run_rule(self, rule, members, *claimed, p=0x1000, q=0x1040, text=None):
        obj = _Obj()
        res = [self.item(obj, 'P', 0, p)]
        res += [self.item(obj, n, 0x10 * (i + 1), status=st) for i, (n, st) in enumerate(members)]
        res.append(self.item(obj, 'Q', 0x100, q))
        return self.got(rule(None, res, text or self.TEXT, self.BASE, self.claims(res, *claimed), {}))

    def test_short_order(self):
        self.patch('USE_HELD_ORDER', False)
        self.starts = [0x1000, 0x1010, 0x1020, 0x1040]
        two = [('a', 'short'), ('b', 'multiple')]
        rule = objmatch.short_order
        self.assertEqual(self.run_rule(rule, two), [('a', 0x1010), ('b', 0x1020)])
        self.assertEqual(self.run_rule(rule, two, 0x1020), [])                          # another symbol holds one
        self.assertEqual(self.run_rule(rule, [('a', 'short'), ('b', 'none')]), [])      # a member that differs
        self.assertEqual(self.run_rule(rule, two[:1]), [])                              # two starts, one member
        self.assertEqual(self.run_rule(rule, two, p=0x1040, q=0x1000), [])              # out of order
        code = bytearray(self.TEXT)
        code[0x30] = 0x55                                                               # code between b's end and Q
        self.assertEqual(self.run_rule(rule, two, text=bytes(code)), [])
        self.patch('USE_GAP_ORDER', False)
        self.assertEqual(self.run_rule(rule, two), [])                                  # b is tied, not short

    def test_edge_order(self):
        obj, other = _Obj(), _Obj()
        self.starts = [0x1000, 0x1010, 0x1020, 0x1030, 0x1040]
        first = self.item(obj, 'first', 0, status='multiple')
        p = self.item(obj, 'P', 0x10, 0x1020)
        last = self.item(obj, 'last', 0x20, status='short')

        def run(res, *claimed):
            return self.got(objmatch.edge_order(None, res, self.TEXT, self.BASE, self.claims(res, *claimed), {}))
        self.assertEqual(run([first, p, last]), [('first', 0x1010), ('last', 0x1030)])
        self.assertEqual(run([first, p, last], 0x1010), [('last', 0x1030)])
        # another object's edge function wants 0x1030 too: neither gets it
        rival = [self.item(other, 'rival', 0, status='short'), self.item(other, 'R', 0x10, 0x1040)]
        self.assertEqual(run([first, p, last] + rival), [('first', 0x1010)])

    def test_gap_edges(self):
        # the middle function differs, so short_order cannot align the gap: each side is placed from its own anchor
        self.starts = [0x1000, 0x1010, 0x1020, 0x1030, 0x1040]
        self.patch('USE_EX_GAP_PADDED', False)
        here = {'a': 0x1010, 'c': 0x1030}
        order = {0x10: 'a', 0x20: 'b', 0x30: 'c'}
        self.patch('_fullmatch_at', lambda obj, sec, s, length, text, base, a: here.get(order.get(s)) == a)
        rule, three = objmatch.gap_edges, [('a', 'short'), ('b', 'none'), ('c', 'short')]
        self.assertEqual(self.run_rule(rule, three), [('a', 0x1010), ('c', 0x1030)])
        self.assertEqual(self.run_rule(rule, three, 0x1010), [('c', 0x1030)])
        self.patch('_fullmatch_at', lambda *args: True)     # c's bytes fit at a's address as well: no one answer
        self.assertEqual(self.run_rule(rule, three), [])

    def test_tiling(self):
        text = bytearray(self.TEXT)
        text[0x10:0x30] = b'\x90\x55' * 0x10                # two bodies, no verified start needed
        text[0x10] = text[0x20] = 0x55
        two, rule = [('a', 'short'), ('b', 'short')], objmatch.cr2_tiling
        self.assertEqual(self.run_rule(rule, two, text=bytes(text)), [('a', 0x1010), ('b', 0x1020)])
        self.assertEqual(self.run_rule(rule, two, 0x1020, text=bytes(text)), [])
        self.assertEqual(self.run_rule(rule, two[:1], text=bytes(text)), [])            # bytes left over


class ContributionRules(_Synthetic):
    """The rules that place a tied COMDAT F by the code around it: A's own functions are exact at 0x2000 / 0x2100,
    B's at 0x4000 / 0x4100."""

    def run_rule(self, rule, hits, holders, *claimed, own=False):
        objs = {'A': _Obj(), 'B': _Obj()}
        res = [self.item(objs[o], o + str(i), 0x10 * i, a)
               for o, at in (('A', (0x2000, 0x2100)), ('B', (0x4000, 0x4100))) for i, a in enumerate(at)]
        for o in objs.values():
            o.own = lambda sec: sec == 1 or own             # section 2: the COMDATs
        tied = [({'symbol': 'F', 'status': 'multiple', 'addresses': []}, objs[o], 2, 0, 0x10) for o in holders]
        pending = [t + (hits,) for t in tied[:1]]
        return self.got(rule(res + tied, pending, set(), self.claims(res, *claimed), self.TEXT, self.BASE, None, {}))

    def test_contribution(self):
        self.patch('USE_CONTRIB_SHORTS', False)
        rule = objmatch.contribution_ties
        self.assertEqual(self.run_rule(rule, [0x2080, 0x4080], 'A'), [('F', 0x2080)])
        self.assertEqual(self.run_rule(rule, [0x2080, 0x4080], 'AB'), [('F', 0x2080)])  # the linker keeps the first
        self.assertEqual(self.run_rule(rule, [0x4080, 0x4090], 'A'), [])                # only in another's code
        self.assertEqual(self.run_rule(rule, [0x2080, 0x2090], 'A'), [])                # two copies in A's code
        self.assertEqual(self.run_rule(rule, [0x2080, 0x4080], 'A', 0x2080), [])        # another symbol holds it
        self.assertEqual(self.run_rule(rule, [0x2080, 0x4080], 'A', own=True), [])      # own code, not a COMDAT

    def test_gap_holder(self):
        self.patch('RANGE_GAP', 0x2000)
        rule = objmatch.cr3_gap_holder
        self.assertEqual(self.run_rule(rule, [0x3000, 0x7000], 'B'), [('F', 0x3000)])
        self.assertEqual(self.run_rule(rule, [0x3000, 0x7000], 'AB'), [])               # both neighbours hold F
        self.assertEqual(self.run_rule(rule, [0x3000, 0x3010], 'B'), [])                # two copies in the gap
        self.assertEqual(self.run_rule(rule, [0x3000, 0x7000], 'B', 0x3000), [])


class DataAgree(_Synthetic):
    """USE_CR2_DATA_AGREE: F and G have the same bytes at 0x1010 and 0x1020 but read different fields of one global,
    so only one assignment gives the global one address."""

    def run_rule(self, implied):
        obj = _Obj()
        self.patch('_data_implied', lambda o, sec, s, length, text, base, h: {'Info': implied[s, h]})
        res = [self.item(obj, 'F', 0x10, status='multiple'), self.item(obj, 'G', 0x20, status='multiple')]
        pending = [it + ([0x1010, 0x1020],) for it in res]
        return sorted(self.got(objmatch.cr2_data_agree(None, res, pending, set(), self.claims(res), self.TEXT,
                                                       self.BASE, {})))

    def test_agree(self):
        self.assertEqual(self.run_rule({(0x10, 0x1010): 0x9000, (0x10, 0x1020): 0x9004,
                                        (0x20, 0x1010): 0x8FFC, (0x20, 0x1020): 0x9000}),
                         [('F', 0x1010), ('G', 0x1020)])

    def test_both_ways_fit_refused(self):
        self.assertEqual(self.run_rule({(0x10, 0x1010): 0x9000, (0x10, 0x1020): 0x9004,
                                        (0x20, 0x1010): 0x9004, (0x20, 0x1020): 0x9000}), [])


class CallAlignment(unittest.TestCase):
    """What CR6 / CR7 place tied callees with: a located caller's calls, ours against the client's, in order."""

    def test_align(self):
        cset = {'F': {1, 2}, 'G': {1, 2}}
        self.assertEqual(objmatch._cr6_align(['F', 'G', 'F'], [1, 2, 1], cset), {'F': 1, 'G': 2})
        self.assertEqual(objmatch._cr6_align(['F', 'F'], [2], cset), {'F': 2})          # one symbol, one copy
        self.assertIsNone(objmatch._cr6_align(['F', 'G', 'F'], [1, 2, 2], cset))        # F at two addresses
        self.assertIsNone(objmatch._cr6_align(['F', 'G'], [1, 1], cset))                # two symbols at one
        self.assertIsNone(objmatch._cr6_align(['F', 'G'], [1], cset))                   # the counts differ
        self.assertIsNone(objmatch._cr6_align(['F'], [3], cset))                        # not one of F's candidates

    def test_pools(self):
        pools = objmatch._cr7_pools({'F': {1, 2}, 'G': {2, 3}, 'H': {4}})
        self.assertEqual(sorted(map(sorted, pools)), [['F', 'G'], ['H']])


class FuncletFolded(unittest.TestCase):
    """USE_FUNCLET_FOLDED: two COMDATs proposed at one address are a linker fold only when their bodies are equal."""

    def run_rule(self, sigs, own=False, claimed=()):
        held = collections.defaultdict(set, {0x1000: set(claimed)})
        props = [(({'symbol': n}, _Obj(own), 1, i, 0x10, []), 0x1000) for i, n in enumerate('FG')]
        with mock.patch.object(objmatch, 'body_sig', lambda obj, sec, s, length: sigs[s]):
            return objmatch.funclet_folded(props, held)

    def test_folded(self):
        self.assertEqual(self.run_rule('xx'), {0x1000: {'F', 'G'}})
        self.assertEqual(self.run_rule('xy'), {})
        self.assertEqual(self.run_rule('xx', own=True), {})
        self.assertEqual(self.run_rule('xx', claimed=['H']), {})


class XcuSparse(_Synthetic):
    """USE_CR4_XCU_SPARSE: each initialiser at the one entry of its window it fits, in the table's order."""

    def run_rule(self, wins, *claimed):
        inits, run, obj = ['_$E1', '_$E2'], [0x1010, 0x1020, 0x1030], _Obj()
        defs = {n: self.item(obj, n, 0, status='short') for n in inits}
        return objmatch.xcu_sparse(inits, wins, run, {a: i for i, a in enumerate(run)}, defs,
                                   self.claims([], *claimed), obj, self.TEXT, self.BASE)

    def test_sparse(self):
        a, c = (0x1010, 0x1010), (0x1030, 0x1030)
        self.assertEqual(self.run_rule([a, c]), {'_$E1': 0x1010, '_$E2': 0x1030})
        self.assertEqual(self.run_rule([c, a]), {})                                     # against the table's order
        self.assertEqual(self.run_rule([a, a]), {})                                     # one entry for two
        self.assertEqual(self.run_rule([(0x1010, 0x1020), c]), {})                      # two entries fit
        self.assertEqual(self.run_rule([a, c], 0x1030), {'_$E1': 0x1010})


class XcuOnePerEntry(_Synthetic):
    """USE_OB_XCU_ONE_PER_ENTRY (a refusal): two identical initialisers of one object found at one CRT table entry;
    the first keeps it, the second takes a later free entry it fits or is left uncredited."""

    def run_rule(self, table):
        obj = _Obj()
        self.patch('xcu_table', lambda img: table)
        self.patch('xcu_initialisers', lambda o: ['_$E1', '_$E2'])
        res = [self.item(obj, '_$E1', 0, 0x1010), self.item(obj, '_$E2', 0x10, 0x1010)]
        objmatch.xcu_one_per_entry(None, res, self.TEXT, self.BASE)
        return [(r['status'], r['addresses']) for r, *_ in res]

    def test_one(self):
        self.assertEqual(self.run_rule([0x1010]), [('exact', ['0x001010']), ('none', [])])
        self.assertEqual(self.run_rule([0x1010, 0x1020]), [('exact', ['0x001010']), ('exact', ['0x001020'])])


class _Image:
    """A client image holding dwords: {address: value}, from 0x1000."""
    def __init__(self, dwords):
        self.data = bytearray(0x4000)
        for a, v in dwords.items():
            struct.pack_into('<I', self.data, a - 0x1000, v)

    def offset(self, va):
        return va - 0x1000 if 0x1000 <= va < 0x5000 else None


class SameCopies(unittest.TestCase):
    """USE_VX_SAME_TARGETS (a refusal): two copies are one function only if their masked fields agree too. Each copy
    is `push imm32`; 0x2000 and 0x2100 hold the same text, as two tables with the same first bytes would."""

    def run_rule(self, first, second, strings):
        img = _Image({0x2000: 0x00434241, 0x2100: 0x00434241})
        text = b'\x68' + struct.pack('<I', first) + b'\x68' + struct.pack('<I', second)
        return objmatch.same_copies(text, 0x1000, [0x1000, 0x1005], [(1, 4, 0x06)], img, strings)

    def test_targets(self):
        self.assertTrue(self.run_rule(0x2000, 0x2000, set()))
        self.assertFalse(self.run_rule(0x2000, 0x2100, set()))      # not a literal: the address counts
        self.assertTrue(self.run_rule(0x2000, 0x2100, {1}))         # a literal: its text counts

    def test_calls(self):
        def call(at, target):
            return b'\xE8' + struct.pack('<i', target - (at + 5))
        for second, same in ((0x3000, True), (0x3010, False)):
            text = call(0x1000, 0x3000) + call(0x1005, second)
            self.assertEqual(objmatch.same_copies(text, 0x1000, [0x1000, 0x1005], [(1, 4, 0x14)]), same)


class VtableContradicted(unittest.TestCase):
    """USE_VX_VTBL_CONTRA and USE_VX_SLOT_CONTRA (refusals). The object's vtable of class A has one slot, A::Run, known
    at 0x1100; the client's table at 0x2000 holds another function there."""
    VTABLE, RUN = '??_7A@@6B@', '?Run@A@@UAEXXZ'

    def foreign(self, have, named):
        syms = [{'name': self.RUN, 'class': 2}]
        obj = types.SimpleNamespace(sections=[{'relocs': [(0, 0, 0x06)]}], symbol_at=lambda i: syms[i])
        with mock.patch.object(objmatch, '_vx_names', lambda: named), \
                mock.patch.object(objmatch, 'thunks_of', lambda img: {0x1F00: 0x1100}):
            return objmatch.vx_table_foreign(obj, {'name': self.VTABLE, 'section': 1, 'value': 0}, 0x2000,
                                             {self.RUN: {0x1100}}, _Image({0x2000: have}))

    def test_table(self):
        self.assertTrue(self.foreign(0x1200, {0x1200: {'B'}}))      # B's member: B's table, not ours
        self.assertFalse(self.foreign(0x1100, {}))
        self.assertFalse(self.foreign(0x1F00, {}))                  # through a thunk
        self.assertFalse(self.foreign(0x1200, {0x1200: {'A'}}))     # an override of A's own that we lack
        self.assertFalse(self.foreign(0x1200, {}))                  # no name there: no contradiction

    def test_slot(self):
        obj = types.SimpleNamespace(symbols=[{'name': self.VTABLE, 'section': 1}])

        def run(addr, *others, slot=0x1200):
            res = [({'symbol': n, 'status': 'exact', 'addresses': [f'0x{a:06X}']}, obj, 1, 0, 16)
                   for n, a in ((self.RUN, addr),) + others]
            with mock.patch.object(objmatch, 'vtable_slots', lambda o: [(self.VTABLE, [(0, self.RUN)])]), \
                    mock.patch.object(objmatch, 'vx_table_foreign', lambda *args: False):
                bad = objmatch.vx_slot_contradicted(_Image({0x2000: slot}), res, {self.VTABLE: {0x2000}}, {})
            return [r['symbol'] for r, *_ in res if id(r) in bad]
        self.assertEqual(run(0x1100, ('other', 0x1100)), [self.RUN])    # the slot says 0x1200, 0x1100 is shared
        self.assertEqual(run(0x1200, ('other', 0x1200)), [])            # the slot agrees
        self.assertEqual(run(0x1100), [])                               # nobody else claims 0x1100


if __name__ == '__main__':
    unittest.main()
