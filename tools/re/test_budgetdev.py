"""budgetdev.py's scan on fixtures, no VM (python -m unittest tools/re/test_budgetdev.py, or run it)."""
import json
import os
import subprocess
import sys
import tempfile
import unittest
from unittest import mock
import warnings

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import budgetdev as B  # noqa: E402

SRC = '\n'.join([
    '#include "x.h"',                                                       # 1
    'class LocalClass { public: int Get() const { return(X); } int X; };',  # 2
    '',                                                                     # 3
    '// 0x401000 (the dead size() after the call spends the inline budget; D272)',   # 4
    'void A::f(int x)',                                                     # 5
    '{',                                                                    # 6
    '\tconst char *s = "};{";\t// } in a comment',                        # 7
    '\tList.size(); G_ASSERT(x != 0);',                                    # 8
    '\tfor (int i = 0; i < List.size(); ++i) Do(i);',                      # 9
    '\tstd::char_traits<char>::length; switch (x) { case 1: Name.c_str(); break; }',   # 10
    '\tout << Name.c_str();',                                              # 11
    '\ta == b;',                                                           # 12
    '}',                                                                    # 13
    '',                                                                     # 14
    '#pragma auto_inline(off)',                                             # 15
    '// 0x401200',                                                          # 16
    'int Unknown_401200(int y)',                                            # 17
    '{',                                                                    # 18
    '\treturn(y + 1);',                                                     # 19
    '}',                                                                    # 20
    '#pragma auto_inline(on)',                                              # 21
    '',                                                                     # 22
    'static inline void Helper(int &v) { v = 0; }',                         # 23
    '',                                                                     # 24
    '// 0x401300',                                                          # 25
    'int B::g()',                                                           # 26
    '{',                                                                    # 27
    '\tint v; Helper(v); return(Unknown_401200(v));',                       # 28
    '}',                                                                    # 29
    'S &S::operator=(const S &o) { X = o.X; return(*this); }',              # 30
]) + '\n'


class ScanTest(unittest.TestCase):
    def test_functions_and_names(self):
        fs = B.functions(SRC)
        self.assertEqual([(f['name'], f['header_line'], f['end_line']) for f in fs],
                         [('LocalClass::Get' if False else 'Get', 2, 2), ('A::f', 5, 13), ('Unknown_401200', 17, 20),
                          ('Helper', 23, 23), ('B::g', 26, 29), ('S::operator=', 30, 30)])
        self.assertEqual(fs[0]['scope'], [])

    def test_dead_kind(self):
        self.assertEqual(B.dead_kind('List.size()'), 'accessor size')
        self.assertEqual(B.dead_kind('std::char_traits<char>::length'), 'char_traits length')
        self.assertEqual(B.dead_kind('Unknown_Find_Field<DeltaTemplateClass<int> >(NULL, *(NameClass *)this)'), 'find')
        self.assertEqual(B.dead_kind('a == b'), 'compare')
        self.assertEqual(B.dead_kind('(void)(Orphans.end() == Orphans.end())'), 'void cast')
        self.assertEqual(B.dead_kind('Get_Client()'), 'accessor Get_Client')
        self.assertIsNone(B.dead_kind('Get_Byte()'))                  # a stream read: not dead
        self.assertEqual(B.dead_kind('db->Num_Records()'), 'accessor Num_Records')   # C24
        self.assertEqual(B.dead_kind('robj->Num_Refs()'), 'accessor Num_Refs')
        self.assertIsNone(B.dead_kind('n = db->Num_Records()'))
        for s in ('G_ASSERT(x != 0)', 'out << Name.c_str()', 'x = List.size()',
                  'return List.size()', 'Buttons[i]->Set(i == key)', 'Find_Samples(index, lower, upper)'):
            self.assertIsNone(B.dead_kind(s), s)

    def test_scan_file_rows(self):
        td = tempfile.mkdtemp(prefix='budgetdev_')
        p = os.path.join(td, 'a.cpp')
        with open(p, 'w', newline='\n') as f:
            f.write(SRC)
        known = {0x401000, 0x401200, 0x401300}
        rows = B.scan_file(p, 'app/client/a.cpp', known, {0x401000, 0x401300}, {0x401000: 100})
        got = sorted((r['kind'], r['address'], r['lines'][0]) for r in rows)
        self.assertIn(('dead-read', '0x401000', 8), got)
        self.assertIn(('auto-inline', '0x401200', 15), got)
        self.assertIn(('inline-helper', None, 23), got)
        self.assertIn(('copy-operator', None, 30), got)
        dead = next(r for r in rows if r['kind'] == 'dead-read')
        self.assertEqual(dead['lines'], [8, 10, 12])                 # not the for header, the assert or the stream
        self.assertTrue(dead['exact'])
        self.assertEqual(dead['size'], 100)
        self.assertIn('comment', dead['found'])                      # the comment above names the device: merged
        ai = next(r for r in rows if r['kind'] == 'auto-inline')
        self.assertEqual(ai['held'], ['0x401300'])                   # its same-file caller
        helper = next(r for r in rows if r['kind'] == 'inline-helper')
        self.assertEqual(helper['held'], ['0x401300'])
        # the device removed keeps every line (no __LINE__ shift) and only the device's text goes
        text, forms = B.forms_of_text(SRC, rows)
        self.assertEqual(len(forms), 3)                              # the dead reads, the pragma pair, `all`
        self.assertIn('all', forms)
        for name, (keys, new) in forms.items():
            self.assertEqual(new.count('\n'), SRC.count('\n'), name)
        new = forms['all'][1].splitlines()
        self.assertEqual(new[7].strip(), 'G_ASSERT(x != 0);')
        self.assertEqual(new[14], '')
        self.assertIn('for (int i = 0; i < List.size(); ++i)', new[8])

    def test_after_return_is_dead_but_not_after_a_label(self):
        src = ('// 0x401000\nvoid f()\n{\n\tif (a) return; b = 1;\n\treturn; Name = x;\n}\n'
               '// 0x401100\nvoid g()\n{\n\treturn;\nrelease:\n\tc = 2;\n}\n')
        td = tempfile.mkdtemp(prefix='budgetdev_')
        p = os.path.join(td, 'b.cpp')
        with open(p, 'w', newline='\n') as f:
            f.write(src)
        rows = [r for r in B.scan_file(p, 'app/b.cpp', {0x401000, 0x401100}, set(), {}) if r['kind'] == 'dead-read']
        self.assertEqual([(r['address'], r['lines'], r['found']) for r in rows],
                         [('0x401000', [5], 'code: after return x1')])

    def test_if0_block_is_one_dead_read(self):
        # item 0b (c): any call in a never-taken block spends the budget; the whole block is the device
        src = ('// 0x401000\nvoid f()\n{\n\ta = 1; if (0) { ini.Get_Int(s, "x", 0); } if (false) { g(); h(); }\n'
               '\tif (b) { c = 2; }\n}\n')
        td = tempfile.mkdtemp(prefix='budgetdev_')
        p = os.path.join(td, 'b.cpp')
        with open(p, 'w', newline='\n') as f:
            f.write(src)
        rows = [r for r in B.scan_file(p, 'app/b.cpp', {0x401000}, set(), {}) if r['kind'] == 'dead-read']
        self.assertEqual([(r['lines'], r['found']) for r in rows], [([4], 'code: if (0) x2')])
        self.assertEqual(rows[0]['items'], ['if (0) { ini.Get_Int(s, "x", 0); }', 'if (false) { g(); h(); }'])

    def test_if0_block_with_a_label_is_live(self):
        # expr_math_parser_impl.cpp: `if (0) { null_out: return NULL; }` is a goto target, reached: not a device
        src = ('// 0x401000\nint *f(int a)\n{\n\tif (a) { goto null_out; }\n\tif (0) {\nnull_out:\n\t\treturn NULL;\n\t}\n'
               '\tif (0) { g(); }\n\tswitch (a) { case 1: if (0) { h(); } default: break; }\n\treturn &a;\n}\n')
        td = tempfile.mkdtemp(prefix='budgetdev_')
        p = os.path.join(td, 'b.cpp')
        with open(p, 'w', newline='\n') as f:
            f.write(src)
        rows = [r for r in B.scan_file(p, 'app/b.cpp', {0x401000}, set(), {}) if r['kind'] == 'dead-read']
        self.assertEqual([r['items'] for r in rows], [['if (0) { g(); }', 'if (0) { h(); }']])

    def test_near_misses_group_a_pragma_pair(self):
        rows = [{'kind': 'auto-inline', 'file': 'a.cpp', 'address': '0x401000', 'function': 'f', 'lines': [3],
                 'spans': [[10, 30], [90, 110]], 'held': ['0x402000']},
                {'kind': 'auto-inline', 'file': 'a.cpp', 'address': '0x401100', 'function': 'g', 'lines': [3],
                 'spans': [[10, 30], [90, 110]], 'held': []},
                {'kind': 'dead-read', 'file': 'a.cpp', 'address': '0x401200', 'function': 'h', 'lines': [40],
                 'spans': [[200, 210]]}]
        meas = {B.row_key(r): {'verdict': 'free'} for r in rows}
        got = B.near_misses({'rows': rows}, meas, {'a.cpp': {0x401000, 0x401100, 0x401200}})
        self.assertEqual([(f, len(rs), near) for f, _, rs, near in got], [('a.cpp', 2, ['0x402000'])])

    def test_address_prefers_the_marker_line(self):
        lines = ['// 0x402000 (also the view\'s 0x401000)', 'void Unknown_401000()', '{', '}']
        f = {'header_line': 2, 'body_line': 3, 'name': 'Unknown_401000'}
        self.assertEqual(B.address_of(f, lines, {0x401000, 0x402000})[0], 0x402000)
        lines[0] = '// what it does (0x403000 calls it)'
        self.assertEqual(B.address_of(f, lines, {0x401000, 0x403000})[0], 0x401000)


SRC2 = '\n'.join([
    '#define READ_C(x) (x = c)',                                                     # 1
    'static inline int Layer(int v) { return(v + 1); }',                              # 2
    'static int Twice(int v) { return(Layer(v) * 2); }',                              # 3
    'struct Local { static int Count() { return(1); } };',                            # 4
    '// 0x401000',                                                                     # 5
    'void A::f(int x)',                                                                # 6
    '{',                                                                               # 7
    '\tbool found = false;\t// device (D302): dead-store, holds 0x401100',             # 8
    '\tint sum = 0; int value = x; unsigned int c;',                                  # 9
    '\tstruct { int n; } s; s.n = 1;',                                                # 10
    '\tDo(x, (List.size(), x));',                                                     # 11
    '\tName.max_size(), sum += value++;',                                             # 12
    '\tif (x) found = true;',                                                         # 13
    '\tREAD_C(x); Use(sum); Call(x, List.size());',                                   # 14
    '}',                                                                               # 15
    '#pragma inline_depth(0)\t// 0x401200 out of line',                               # 16
    '// 0x401100',                                                                     # 17
    'int B::g()',                                                                      # 18
    '{',                                                                               # 19
    '\treturn(Twice(3));',                                                            # 20
    '}',                                                                               # 21
    '#pragma inline_depth()',                                                          # 22
    '// 0x401300',                                                                     # 23
    'void C::h()',                                                                     # 24
    '{',                                                                               # 25
    '\tGo();\t// device (D302): invented layer, holds 0x401300',                      # 26
    '}',                                                                               # 27
]) + '\n'
KNOWN2 = {0x401000, 0x401100, 0x401200, 0x401300}


def write(text, name='c.cpp'):
    td = tempfile.mkdtemp(prefix='budgetdev_')
    p = os.path.join(td, name)
    with open(p, 'w', newline='\n') as f:
        f.write(text)
    return p


def read_json(p):
    with open(p, encoding='utf-8') as f:
        return json.load(f)


def write_json(p, d):
    with open(p, 'w', encoding='utf-8') as f:
        json.dump(d, f)


class NewKindsTest(unittest.TestCase):
    def setUp(self):
        self.rows = B.scan_file(write(SRC2), 'app/c.cpp', KNOWN2, {0x401000, 0x401100}, {})

    def kind(self, k):
        return [r for r in self.rows if r['kind'] == k]

    def test_comma_and_max_size_dead_reads(self):
        dead = self.kind('dead-read')
        self.assertEqual(len(dead), 1)
        self.assertEqual(dead[0]['items'], ['List.size(),', 'Name.max_size(),'])      # not Call's argument
        self.assertIn('comma accessor size', dead[0]['found'])
        text, forms = B.forms_of_text(SRC2, self.rows)
        new = forms[next(n for n in forms if 'deadread' in n)][1].splitlines()
        self.assertEqual(new[10], '\tDo(x, (x));')
        self.assertEqual(new[11], '\tsum += value++;')

    def test_dead_store(self):
        st = self.kind('dead-store')
        self.assertEqual([r['items'][0] for r in st], ['found'])   # not value++ (read), c (a macro), s.n (a member)
        self.assertEqual(st[0]['lines'], [8, 13])
        self.assertEqual(len(st[0]['spans']), 2)                   # constants, whole statements: removable
        new = B.without(SRC2, st[0]['spans']).splitlines()
        self.assertEqual((new[7].strip(), new[12]), ('// device (D302): dead-store, holds 0x401100', '\tif (x) ;'))
        self.assertEqual(st[0]['marked'], {'kind': 'dead-store', 'holds': ['0x401100'], 'lines': [8]})

    def test_inline_depth_and_helpers(self):
        idp = self.kind('inline-depth')
        self.assertEqual([(r['address'], r['lines']) for r in idp], [('0x401100', [16, 22])])
        self.assertEqual(idp[0]['held'], ['0x401100', '0x401200'])   # the wrapped function, the comment's address
        hs = {r['function']: r for r in self.kind('inline-helper')}
        self.assertEqual(sorted(hs), ['Layer', 'Twice'])              # not the local struct's static member
        self.assertIn('static in a .cpp', hs['Twice']['found'])
        self.assertEqual(hs['Layer']['held'], ['0x401100'])           # through Twice (no address)

    def test_mark_without_a_device_is_a_row(self):
        r = next(r for r in self.rows if r['found'] == 'comment: D302 mark')
        self.assertEqual((r['kind'], r['address'], r['held']), ('inline-layer', '0x401300', ['0x401300']))
        self.assertEqual(B.mark_kind('dead find'), 'dead-read')
        self.assertEqual(B.mark_kind('auto_inline(off)'), 'auto-inline')
        self.assertEqual(B.marks_of('x; // device (D302): dead-read, holds 0x63AC60 (two, swept from 0x111111)'),
                         [('dead-read', ['0x63AC60'])])          # the run of addresses only, not the note's
        self.assertEqual(B.marks_of('// device (D302): auto_inline(off), holds 0x5B2F20 and 0x5B3000; why'),
                         [('auto_inline(off)', ['0x5B2F20', '0x5B3000'])])
        # a mark's addresses name the functions held, never the definition the mark sits on
        lines = ['inline int K::Kind() { return(1); }\t// device (D302): inline-helper, holds 0x401000']
        self.assertIsNone(B.address_of({'header_line': 1, 'body_line': 1, 'name': 'K::Kind'}, lines, {0x401000})[0])

    def test_mark_outside_a_comment_warns(self):              # C34
        import contextlib
        import io
        for line, warned in (('x; /* device (D302): dead-read, holds 0x401000 */', True),
                             ('s = "device (D302): dead-read"; // why', True),
                             ('** a \'device (D302)\' mark on its line (D16)', False),   # prose, no KIND: no mark
                             ('x; // device (D302): dead-read, holds 0x401000', False)):
            err = io.StringIO()
            with contextlib.redirect_stderr(err):
                B.marks_of(line, None, 'app/a.cpp:7')
            self.assertEqual('app/a.cpp:7' in err.getvalue(), warned, line)

    def test_copy_operator_of_its_own_class_only(self):       # C36
        src = ('struct K {\n\tK &operator=(const KernelEventClass &e) { Key = e.Key; return *this; }\n'
               '\tK &operator=(const K &o) { Key = o.Key; return *this; }\n\tint Key;\n};\n'
               'template<class T> class L { public: L<T> &operator=(const L<T> &o) { return *this; } };\n'
               'S &S::operator=(const S &o) { X = o.X; return(*this); }\n'
               'S &S::operator=(const char *o) { return(*this); }\n'
               'ns::V &ns::V::operator=(const ns::W &o) { return(*this); }\n')
        rows = B.scan_text(src, 'app/a.h', set(), set(), {})
        self.assertEqual(sorted(r['lines'][0] for r in rows if r['kind'] == 'copy-operator'), [3, 6, 7])
        self.assertEqual([f.get('cls') for f in B.functions(src)][:3], ['K', 'K', 'L'])

    def test_layer_index_across_files(self):
        hdr = 'class K { public: inline int Peek_Thing() { return(1); } };\n'
        user = '// 0x402000\nint D::u()\n{\n\treturn(k.Peek_Thing());\n}\n'
        sink, rows = {}, []
        rows += B.scan_text(hdr, 'app/k.h', {0x402000}, set(), {}, sink=sink)
        rows += B.scan_text(user, 'app/d.cpp', {0x402000}, set(), {}, sink=sink)
        rows.append({'kind': 'inline-layer', 'file': 'app/k.h', 'function': 'K::Peek_Thing', 'address': None,
                     'lines': [1], 'source': 'x', 'found': 'comment'})
        B.index_layers(rows, sink)
        self.assertEqual(rows[-1]['held'], ['0x402000'])
        self.assertEqual(B.held_index(rows), {'0x402000': ['inline-layer app/k.h:1 K::Peek_Thing']})


class RegisterTest(unittest.TestCase):
    def setUp(self):
        self.td = tempfile.mkdtemp(prefix='budgetdev_reg_')
        self.saved = (B.WORK, B.OUT_JSON, B.OUT_MD, B.ROOT, dict(B._CTX))
        B.WORK = os.path.join(self.td, 'work')
        B.OUT_JSON = os.path.join(self.td, 'reg.json')
        B.OUT_MD = os.path.join(self.td, 'reg.md')
        B.ROOT = self.td
        B._CTX.clear()
        B._CTX.update({'known': {0x401000, 0x401100, 0x401200, 0x401300}, 'sizes': {}, 'led': {}, 'allexact': set(),
                       'byname': {}})                     # out_of_line's symbols.json index: the fixture has none
        warnings.simplefilter('ignore', ResourceWarning)      # the tool's own one-shot json loads

    def tearDown(self):
        B.WORK, B.OUT_JSON, B.OUT_MD, B.ROOT, ctx = self.saved
        B._CTX.clear()
        B._CTX.update(ctx)

    def test_bare_scan_keeps_the_register_measures(self):
        os.makedirs(os.path.join(self.td, 'app'))
        p = os.path.join(self.td, 'app', 'a.cpp')
        with open(p, 'w', newline='\n') as f:
            f.write(SRC)
        rows = B.scan_file(p, 'app/a.cpp', B._CTX['known'], set(), {})
        dead = dict(next(r for r in rows if r['kind'] == 'dead-read'))
        dead['lines'] = [99]                                  # measured when the read sat elsewhere: the text matches
        dead['measure'] = {'verdict': 'holds', 'lost': ['0x401000'], 'lost_ledger': ['0x401000']}
        write_json(B.OUT_JSON, {'rows': [dead]})
        os.makedirs(B.WORK)
        write_json(os.path.join(B.WORK, 'scan.json'), {'rows': rows})
        B.cmd_table(None)
        got = read_json(B.OUT_JSON)
        m = [r for r in got['rows'] if r.get('measure')]
        self.assertEqual([(r['kind'], r['lines'][0], r['measure']['verdict']) for r in m], [('dead-read', 8, 'holds')])
        self.assertIn('0x401300', got['held_index'])          # the auto_inline pair's caller and the helper's
        # a device whose text changed loses its measurement
        dead['source'] = 'List.size()'
        write_json(B.OUT_JSON, {'rows': [dead]})
        B.cmd_table(None)
        self.assertFalse([r for r in read_json(B.OUT_JSON)['rows'] if r.get('measure')])

    def test_not_needed_in_a_not_exact_host_shows_its_residue(self):
        rows = [{'kind': 'dead-read', 'file': 'app/a.cpp', 'function': 'A::f', 'address': '0x401000', 'lines': [8],
                 'source': 'List.size();', 'found': 'code: accessor size x1', 'exact': False, 'size': 0,
                 'spans': [[1, 2]]},
                {'kind': 'dead-read', 'file': 'app/a.cpp', 'function': 'B::g', 'address': '0x401300', 'lines': [28],
                 'source': 'Go();', 'found': 'code: accessor x1', 'exact': True, 'size': 0, 'spans': [[3, 4]]}]
        os.makedirs(B.WORK)
        write_json(os.path.join(B.WORK, 'scan.json'), {'rows': rows})
        write_json(os.path.join(B.WORK, 'measure-x.json'), {B.row_key(r): {'verdict': 'free'} for r in rows})
        B._CTX['allexact'] = {0x401300}
        B.cmd_table(None)
        st = {r['address']: r['status'] for r in read_json(B.OUT_JSON)['rows']}
        self.assertEqual(st['0x401300'], 'both exact (device not needed)')
        self.assertIn('residue unmeasured for 0x401000', st['0x401000'])
        with mock.patch.dict(B.EVIDENCE, {('app/a.cpp', 'B::g'): ('client bytes', 'an unwind-map state')}):
            B.cmd_table(None)                                 # no pair lost, but the client shows it: kept (0x5CC9D0)
        st = {r['address']: r['status'] for r in read_json(B.OUT_JSON)['rows']}
        self.assertEqual(st['0x401300'], 'no pair lost, kept, client-evidenced: client bytes: an unwind-map state')
        write_json(os.path.join(B.WORK, 'nearmiss.json'), {'app/a.cpp|1': {'file': 'app/a.cpp', 'rows': [
            B.row_key(rows[0])], 'near': {'0x401000': 'residue 4 -> 19'}, 'identical': False}})
        B.cmd_table(None)
        got = next(r for r in read_json(B.OUT_JSON)['rows'] if r['address'] == '0x401000')
        self.assertIn('worsens near miss 0x401000', got['status'])
        self.assertEqual(got['nearmiss'], {'0x401000': 'residue 4 -> 19'})

    def test_refresh_relocates_stale_spans(self):
        os.makedirs(os.path.join(self.td, 'app'))
        p = os.path.join(self.td, 'app', 'a.cpp')
        with open(p, 'w', newline='\n') as f:
            f.write(SRC)
        scan = {'rows': B.scan_file(p, 'app/a.cpp', B._CTX['known'], set(), {})}
        with open(p, 'w', newline='\n') as f:                 # a source edit above the devices
            f.write('// a new first line, longer than before\n' + SRC)
        self.assertGreater(B.refresh(scan, ['app/a.cpp']), 0)
        with open(p) as f:
            text = f.read()
        dead = next(r for r in scan['rows'] if r['kind'] == 'dead-read')
        self.assertEqual([text[a:b] for a, b in dead['spans']][0], 'List.size();')
        self.assertEqual(B.refresh(scan, ['app/a.cpp']), 0)    # nothing moved now


class AccuracyTest(unittest.TestCase):
    """The 2026-12-03 night's misses and false positives (C13, C39, D9, D14, D18) and the volatile-read kind."""

    def scan(self, text, known, rel='app/c.cpp', header=None, exact=frozenset()):
        return B.scan_text(text, rel, known, set(exact), {}, header=header)

    def test_two_helpers_on_one_line_keep_no_address(self):
        src = ('static inline int *Px(S *c) { return(c->P); } static inline void Fov(C *m, float f) { m->F = f; }'
               '\t// device (D302): inline-helper x2, holds 0x401000 (S::Init 0x401000: Load / FOV through them)\n'
               '// 0x401000\nvoid S::Init()\n{\n\tPx(this); Fov(0, 1);\n}\n')
        hs = sorted((r['function'], r['address'], r['held']) for r in self.scan(src, {0x401000})
                    if r['kind'] == 'inline-helper')
        self.assertEqual(hs, [('Fov', None, ['0x401000']), ('Px', None, ['0x401000'])])

    def test_marked_helper_takes_no_address_from_its_line(self):      # N36: ui_starbase Find_Entry, pdaint
        src = ('static inline M::const_iterator Find_Entry(M &map, unsigned int id) { return map.find(id); }'
               '\t// device (D302): inline-helper, holds 0x401100\t// a layer: the find 0x401200 out of line\n'
               '// the window (0x401300) put away (inlined in each of 0x401100\'s cases)\n'
               'static inline bool Active(P *p, int i) { return(p->A(i)); }\t// the body inline  '
               '// device (D302): inline-helper, holds 0x401100\n'
               '// 0x401000\nvoid S::f()\n{\n\tFind_Entry(m, 1); Active(this, 1);\n}\n')
        hs = sorted((r['function'], r['address'], r['found'].split(' ')[0])
                    for r in self.scan(src, {0x401000, 0x401100, 0x401200, 0x401300}) if r['kind'] == 'inline-helper')
        self.assertEqual(hs, [('Active', None, 'code:'), ('Find_Entry', None, 'code:')])

    def test_mark_count_covers_n_rows_on_its_line(self):
        body = '// 0x401000\nvoid S::Init()\n{\n\tA(this); B(0); C(1);\n}\n'
        three = ('static inline int A(S *c) { return(1); } static inline int B(int v) { return(v); } '
                 'static inline int C(int v) { return(v); }')
        def marked(mark):
            return [(r['function'], bool(r.get('marked'))) for r in self.scan(three + mark + '\n' + body, {0x401000})
                    if r['kind'] == 'inline-helper']
        # x2: the first two in source order; the third (the client's own shape) stays unmarked
        self.assertEqual(marked('\t// device (D302): inline-helper x2, holds 0x401000'),
                         [('A', True), ('B', True), ('C', False)])
        # no count: every row of the mark's kind on the line; a layer mark takes the helpers
        self.assertEqual(marked('\t// device (D302): inline-layer, holds 0x401000'),
                         [('A', True), ('B', True), ('C', True)])
        r = next(r for r in self.scan(three + '\t// device (D302): inline-helper x3, holds 0x401000\n' + body,
                                      {0x401000}) if r['function'] == 'C')
        self.assertEqual(r['marked'], {'kind': 'inline-helper x3', 'holds': ['0x401000'], 'lines': [1]})

    def test_dead_call(self):
        src = ('// 0x401000\nvoid A::f(V &v)\n{\n\tSet_Max(v); Set_Level(v); Set_Level(v); Set_Level(v);'
               '\t// three dead Set_Level calls: spend the inline budget\n\tGo(v);\n\tGo(v);\n}\n')
        rows = self.scan(src, {0x401000})
        dc = [r for r in rows if r['kind'] == 'dead-call']
        self.assertEqual([(r['address'], r['lines'], r['items']) for r in dc],
                         [('0x401000', [4], ['Set_Level(v);', 'Set_Level(v);'])])   # not Go on two lines
        self.assertIn('+ comment', dc[0]['found'])
        cut = B.without(src, dc[0]['spans'])
        self.assertEqual(cut.count('Set_Level(v);'), 1)
        self.assertEqual(cut.count('\n'), src.count('\n'))                       # lines kept
        # calls that differ only in a literal are not repeats (0x622180's Queue_Speech "..302.." / "..303..", D25)
        lit = '// 0x401000\nvoid A::f()\n{\n\tQ(std::string("a.mp3")); Q(std::string("b.mp3"));\n}\n'
        self.assertEqual([r for r in self.scan(lit, {0x401000}) if r['kind'] == 'dead-call'], [])
        # found by its comment alone (no repetition, no word budget)
        only = '// 0x401000\nvoid A::f(V &v)\n{\n\tSet_Level(v);\t// a dead Set_Level call (not the client\'s)\n}\n'
        self.assertEqual([(r['kind'], r['found']) for r in self.scan(only, {0x401000})], [('dead-call', 'comment')])
        self.assertEqual(B.mark_kind('dead call x4'), 'dead-call')
        self.assertIn('dead-call', B.CHECK_FAIL)
        self.assertEqual([r['kind'] for r in self.scan('// 0x401000\nvoid A::f()\n{\n\tx.size(); x.size();\n}\n',
                                                       {0x401000})], ['dead-read'])       # a dead read, not both

    def test_evidence_names_functions_that_exist(self):
        """A function renamed in app/ must take its EVIDENCE key along (four lost theirs on 2027-01-01)."""
        root = os.path.join(os.path.dirname(os.path.abspath(B.__file__)), '..', '..')
        stale = []
        for key in B.EVIDENCE:
            path = os.path.join(root, key[0])
            text = ''
            if os.path.exists(path):
                with open(path, encoding='latin-1') as f:
                    text = f.read()
            if key[1].split('::')[-1] not in text:
                stale.append(key)
        self.assertEqual(stale, [])

    def test_evidence_rows_carry_their_kind(self):
        r = {'kind': 'inline-helper', 'file': 'app/client/starmap_pip.cpp', 'function': 'Delete_Labels'}
        self.assertTrue(B.evidence_of(r).startswith('inline rule: '))
        self.assertTrue(all(isinstance(v, tuple) and len(v) == 2 for v in B.EVIDENCE.values()))

    def test_chat_panel_evidence_covers_only_the_single_sort_call(self):
        def evidence(body):
            src = '// 0x5629E0\nvoid ChatPanelInterface::One_Time()\n{\n\t' + body + '\n}\n'
            row, = self.scan(src, {0x5629E0}, 'app/client/ui_chat_panel.cpp')
            return B.evidence_of(row)

        call = 'Buttons[i]->FontStyle->Get_Sort_Level();'
        self.assertIn('0x562B93', evidence(call))
        self.assertFalse(evidence('Buttons[i]->FontStyle->Get_Name();'))
        self.assertFalse(evidence('Unknown1F4.size();'))
        self.assertFalse(evidence(call + '\n\tUnknown1F4.size();'))
        self.assertFalse(evidence(call + '\n\t' + call))

    def test_helper_comment_naming_its_caller(self):
        src = ('static inline int Sub(const T *t) { return(t->S); }\t// inline accessor layer for 0x401000\n'
               '// 0x401000\nvoid A::f()\n{\n\tGo(Sub(Item));\n}\n')
        rows = self.scan(src, {0x401000})
        h = [r for r in rows if r['kind'] == 'inline-helper']
        self.assertEqual([(r['function'], r['address'], r['held']) for r in h], [('Sub', None, ['0x401000'])])
        self.assertIn('comment', h[0]['found'])                 # the layer comment (no 'budget') explains it (D9)
        # a lone static with its own address on its line keeps it
        own = 'static int Calc(int v) { return(v + 1); }\t// 0x401100\n'
        self.assertEqual(self.scan(own, {0x401100}), [])

    def test_layer_comment_without_budget(self):
        src = '// 0x401000\nvoid A::f()\n{\n\tGo();\t// through two inline layers: the find stays out of line\n}\n'
        rows = self.scan(src, {0x401000})
        self.assertEqual([(r['kind'], r['address'], r['found']) for r in rows], [('inline-layer', '0x401000', 'comment')])
        self.assertEqual(self.scan(src.replace('inline layers', 'layers'), {0x401000}), [])

    def test_polygon_budget_is_not_a_device(self):
        src = ('class S {\n\tint PolyBudget;\t// +0x78 (the options\' PolyBudget; Render_Space_Mode\'s budget)\n'
               '\tbool Stars();\t// 0x401000: the star field (its polygon budget, 1000)\n};\n'
               '// NAME 2: the polygon budget at +0xA0\n')
        self.assertEqual(self.scan(src, {0x401000}, rel='app/s.h'), [])
        self.assertEqual(len(self.scan('// the inline budget, not the PolyBudget\nint x;\n', set(), rel='app/s.h')), 1)

    def test_bare_member_read(self):
        src = '// 0x401000\nfloat A::d(const V &p)\n{\n\tfloat dummy; p.X; p.X; q->Y;\n\treturn(p.X);\n}\n'
        dead = [r for r in self.scan(src, {0x401000}) if r['kind'] == 'dead-read']
        self.assertEqual(dead[0]['items'], ['p.X;', 'p.X;', 'q->Y;'])
        self.assertIn('member read', dead[0]['found'])
        for s in ('x', 'p.X = 1', 'p.Go()', 'a.b.c', 'v[i].X', '(*p).X'):
            self.assertEqual(B.dead_kind(s) == 'member read', s not in ('x', 'p.X = 1', 'p.Go()'), s)

    def test_every_statement_after_return(self):
        src = ('// 0x401000\nvoid A::f()\n{\n\tif (a) {\n\t\tGo();\n\t} return; '
               'Unknown_Find_Set_Field<D<float> >(NULL, n); Unknown_Find_Set_Field<D<float> >(NULL, n); Use(x);\n}\n')
        rows = self.scan(src, {0x401000})
        dead = [r for r in rows if r['kind'] == 'dead-read'][0]
        self.assertEqual(len(dead['spans']), 3)
        _, forms = B.forms_of_text(src, rows)
        self.assertEqual(list(forms.values())[0][1].splitlines()[5], '\t} return;')     # the whole line cut (D14)
        self.assertEqual(B.dead_kind('Unknown_Find_Changed_Field_By_Name<int>(root, "x")'), 'find')

    def test_override_slot_in_the_header(self):
        hdr = ('class M { public: virtual void Release_Item() { Go(); }\t// +0x08 0x401100\n};\n'
               'class S : public M {\npublic:\n\tvirtual void Release_Item();\t\t// +0x08 0x401200\n};\n')
        src = 'inline void S::Release_Item()\n{\n\tM::Release_Item();\n}\n'
        known = {0x401100, 0x401200}
        self.assertEqual([r['kind'] for r in self.scan(src, known)], ['inline-helper'])     # without the header
        self.assertEqual(self.scan(src, known, header=hdr), [])                         # the slot names it (D18)
        p = write(src, 'g.cpp')
        with open(os.path.splitext(p)[0] + '.h', 'w', newline='\n') as f:
            f.write(hdr)
        self.assertEqual(B.scan_file(p, 'app/g.cpp', known, set(), {}), [])

    def test_overloaded_constructor_slot_in_the_header(self):
        # soundlib.cpp: two SoundDefinition constructors in the header (0x43D3E0 / 0x43DF90); the definition's
        # parameter types pick its slot, so the if (0) device in the first is in 0x43D3E0, not in "not exact"
        hdr = ('class S\n{\npublic:\n\tS(INIClass &ini, const char *section);\t// 0x401100\n'
               '\tS(const char *filename);\t// 0x401200\n};\n')
        src = ('S::S(INIClass &ini, const char *section) :\n\tX(0)\n{\n\tif (0) { ini.Get_Int(section, "x", 0); }\n}\n'
               'S::S(const char *name) :\n\tX(1)\n{\n}\n')
        known = {0x401100, 0x401200}
        rows = [r for r in self.scan(src, known, header=hdr) if r['kind'] == 'dead-read']
        self.assertEqual([(r['address'], r['lines']) for r in rows], [('0x401100', [4])])
        self.assertEqual(B.param_types('void f(const std::pair<int, char> &p, int n = 3, unsigned int, char *const v)'),
                         ['conststd::pair<int,char>&', 'int', 'unsignedint', 'char*const'])

    def test_volatile_read(self):
        src = ('// 0x401000\nvoid A::f()\n{\n\tbool b = x > now && !(*(volatile bool *)&was);\n'
               '\tV *v = *(V * volatile *)&(o->View);\tif (*(volatile unsigned *)&Mode == 0) Go();\n'
               '\tbool Get() volatile;\n}\n')
        rows = [r for r in self.scan(src, {0x401000}) if r['kind'] == 'volatile-read']
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]['items'], ['*(volatile bool *)&was', '*(V * volatile *)&(o->View',
                                            '*(volatile unsigned *)&Mode'])
        new = B.without(src, rows[0]['spans']).splitlines()
        self.assertEqual(new[3], '\tbool b = x > now && !(was);')
        self.assertEqual(new[4], '\tV *v = (o->View);\tif (Mode == 0) Go();')
        self.assertIn('volatile-read', B.CHECK_NOTE)
        self.assertEqual(B.mark_kind('volatile read'), 'volatile-read')

    def test_not_needed_in_a_near_miss_reports_its_residue(self):
        r = {'kind': 'dead-read', 'address': '0x401000', 'held': []}
        self.assertEqual(B.near_hosts(r, {0x401100}), ['0x401000'])
        self.assertEqual(B.near_hosts(r, {0x401000}), [])
        s, got = B.near_status(r, ['0x401000'], {'0x401000': 'residue 6 -> 40'})
        self.assertIn('worsens near miss 0x401000', s)
        s, _ = B.near_status(r, ['0x401000'], {'0x401000': 'residue 60 -> 80'})
        self.assertNotIn('worsens', s)
        s, got = B.near_status(r, ['0x401000'], {})
        self.assertIn('residue unmeasured for 0x401000', s)
        self.assertEqual(got, {'0x401000': 'unmeasured'})


class EaxScanTest(unittest.TestCase):
    """eaxscan's pattern (TL2): `mov R,[B+off]` .. `mov ecx,R`, R not ecx, no frame slot, nothing touching R between."""

    def test_hits(self):
        ins = [
            (0x10, 'mov', 'eax, dword ptr [eax + 0x14]'),     # the accessor form: hit
            (0x13, 'mov', 'edx, dword ptr [ecx]'),
            (0x15, 'mov', 'ecx, eax'),
            (0x17, 'call', 'dword ptr [edx + 8]'),
            (0x1A, 'mov', 'ecx, dword ptr [esi + 0x14]'),     # the direct form: ecx straight, no hit
            (0x1D, 'mov', 'eax, dword ptr [ebp - 8]'),        # a frame slot: no hit
            (0x20, 'mov', 'ecx, eax'),
            (0x22, 'mov', 'ebx, dword ptr [esi]'),            # offset 0: hit
            (0x24, 'mov', 'ecx, ebx'),
            (0x26, 'mov', 'edi, dword ptr [esi + 0x40]'),     # R rewritten before `mov ecx,R`: no hit
            (0x29, 'add', 'edi, 4'),
            (0x2C, 'mov', 'ecx, edi'),
        ]
        hits = B.eax_hits(ins)
        self.assertEqual([(h[0], h[1], h[2], h[3]) for h in hits], [(0x10, 'eax', 'eax', 0x14), (0x22, 'ebx', 'esi', 0)])
        self.assertEqual(hits[0][4], 'dword ptr [edx + 8]')

    def test_offset_names(self):
        self.assertTrue(B.offset_names(0x14).match('Unknown14'))
        self.assertTrue(B.offset_names(0x14).match('Unknown_014'))
        self.assertFalse(B.offset_names(0x14).match('Unknown140'))
        self.assertFalse(B.offset_names(0x14).match('Count'))


class CheckTest(unittest.TestCase):
    OLD = '// 0x401000\nvoid A::f()\n{\n\tList.size(); Go();\n}\n'

    def items(self, text):
        return B.scan_text(text, 'app/a.cpp', {0x401000}, set(), {})

    def test_added_moved_recounted(self):
        old = self.items(self.OLD)
        self.assertEqual(B.added_devices(old, self.items(self.OLD.replace('Go();', 'Go();\n')), B.CHECK_FAIL), [])
        self.assertEqual(B.added_devices(old, self.items(self.OLD.replace('\tList.size(); Go();', '\tGo();')),
                                         B.CHECK_FAIL), [])                                   # removed: fine
        self.assertEqual(B.added_devices(old, self.items(self.OLD.replace('Go();', 'Go(); List.size();')),
                                         B.CHECK_FAIL)[0][:5], ('dead-read', 'app/a.cpp', '0x401000', 'List.size();', 1))
        new = self.items(self.OLD.replace('Go();', 'Go(); bool b = false; b = true;\n#pragma auto_inline(off)'))
        self.assertEqual(sorted(d[0] for d in B.added_devices(old, new, B.CHECK_FAIL)), ['auto-inline', 'dead-store'])

    def test_check_on_a_git_repo(self):
        td = tempfile.mkdtemp(prefix='budgetdev_git_')
        run = lambda *a: subprocess.run(['git', '-C', td] + list(a), check=True, capture_output=True)  # noqa: E731
        run('init', '-q')
        run('config', 'user.email', 't@example.invalid')
        run('config', 'user.name', 't')
        os.makedirs(os.path.join(td, 'app'))
        p = os.path.join(td, 'app', 'a.cpp')
        with open(p, 'w', newline='\n') as f:
            f.write(self.OLD)
        run('add', 'app/a.cpp')
        run('commit', '-qm', 'a')
        saved = dict(B._CTX)
        B._CTX.update({'known': {0x401000}, 'sizes': {}, 'led': {}, 'allexact': set()})
        try:
            with open(p, 'w', newline='\n') as f:
                f.write(self.OLD.replace('Go();', 'Go(); Name.c_str();'))
            self.assertEqual(B.main(['check', '--since', 'HEAD', '--repo', td]), 1)
            with open(p, 'w', newline='\n') as f:
                f.write(self.OLD.replace('List.size(); ', ''))
            self.assertEqual(B.main(['check', '--since', 'HEAD', '--repo', td]), 0)
            # a class renamed by a keep row of class-renames.tsv: the device whose text names it is not new (C32a)
            old = '// 0x401000\nvoid A::f()\n{\n\tUnknown_Find_Field<OldName>(NULL, *(NameClass *)this); Go();\n}\n'
            with open(p, 'w', newline='\n') as f:
                f.write(old)
            run('commit', '-qam', 'b')
            with open(p, 'w', newline='\n') as f:
                f.write(old.replace('OldName', 'NewName'))
            self.assertEqual(B.main(['check', '--since', 'HEAD', '--repo', td]), 1)    # no row: a new text
            os.makedirs(os.path.join(td, 'docs', 'data'))
            with open(os.path.join(td, 'docs', 'data', 'class-renames.tsv'), 'w', newline='\n') as f:
                f.write('ours\tretail\tverdict\nOldName\tNewName\tkeep\nWeak\tOther\tweak\n')
            self.assertEqual(B.class_renames(td), {'OldName': 'NewName'})
            self.assertEqual(B.main(['check', '--since', 'HEAD', '--repo', td]), 0)
            # a member renamed across the tree (MEMBER_RENAMES): the dead read that names it is not new
            old = '// 0x401000\nvoid A::f()\n{\n\tGo(); root->Children.size();\n}\n'
            with open(p, 'w', newline='\n') as f:
                f.write(old)
            run('commit', '-qam', 'm')
            with open(p, 'w', newline='\n') as f:
                f.write(old.replace('Children', 'Items'))
            self.assertEqual(B.main(['check', '--since', 'HEAD', '--repo', td]), 0)
            # a member renamed in the file (G3: ui_chat_panel's Unknown34 -> FontStyle): its dead read is not new
            old = ('struct P { int Unknown34; };\nstruct Q { int Unknown34; };\n// 0x401000\nvoid A::f(P *p, Q *q)\n{\n'
                   '\tGo(); p->Unknown34; q->Unknown34;\n\tp->Unknown34 = 1;\n}\n')
            with open(p, 'w', newline='\n') as f:
                f.write(old)
            run('commit', '-qam', 'r')
            with open(p, 'w', newline='\n') as f:
                f.write(old.replace('p->Unknown34', 'p->FontStyle').replace('struct P { int Unknown34', 'struct P { int FontStyle'))
            self.assertEqual(B.main(['check', '--since', 'HEAD', '--repo', td]), 0)   # Q's Unknown34 stays
            with open(p, 'w', newline='\n') as f:       # renamed, and one read more of it: added
                f.write(old.replace('p->Unknown34', 'p->FontStyle').replace('Go();', 'Go(); p->FontStyle;'))
            self.assertEqual(B.main(['check', '--since', 'HEAD', '--repo', td]), 1)
            with open(p, 'w', newline='\n') as f:       # a read of another member, the old one still there: added
                f.write(old.replace('Go(); p->Unknown34;', 'Go(); p->Unknown34; p->Other;'))
            self.assertEqual(B.main(['check', '--since', 'HEAD', '--repo', td]), 1)
            # a placeholder whose new name makes an old call read as a dead read (Unknown_69CBE0, 2027-01-01)
            old = '// 0x401000\nvoid A::f()\n{\n\tUnknownB0->Unknown_69CBE0();\n\tGo();\n}\n'
            named = old.replace('UnknownB0', 'View').replace('Unknown_69CBE0', 'Is_Active')
            with open(p, 'w', newline='\n') as f:
                f.write(old)
            run('commit', '-qam', 'u')
            for text, want in ((named, 0), (named.replace('Go();', 'Go(); View->Is_Active();'), 1),
                               (old.replace('Go();', 'View->Is_Active();'), 1)):
                with open(p, 'w', newline='\n') as f:
                    f.write(text)
                self.assertEqual(B.main(['check', '--since', 'HEAD', '--repo', td]), want, text)
            self.assertEqual(B.member_diff('p->Unknown34;', 'p->FontStyle;'), {'Unknown34': 'FontStyle'})
            self.assertIsNone(B.member_diff('Old::f();', 'New::f();'))     # not a member: no rename
            # a function with no address renamed in place keeps its device (C29: LookupClass::Is_Set -> DeltaLookup::Is_Valid)
            old = 'bool OldClass::Is_Set(int i)\n{\n\tGo(); List.size();\n\treturn(true);\n}\n'
            with open(p, 'w', newline='\n') as f:
                f.write(old)
            run('commit', '-qam', 'c')
            with open(p, 'w', newline='\n') as f:
                f.write(old.replace('OldClass::Is_Set', 'NewClass::Is_Valid'))
            self.assertEqual(B.main(['check', '--since', 'HEAD', '--repo', td]), 0)
            with open(p, 'w', newline='\n') as f:       # renamed and one read more: added
                f.write(old.replace('OldClass::Is_Set', 'NewClass::Is_Valid').replace('List.size();', 'List.size(); List.size();'))
            self.assertEqual(B.main(['check', '--since', 'HEAD', '--repo', td]), 1)
            with open(p, 'w', newline='\n') as f:       # a dead find under auxdata.h's client names is a dead read
                f.write(old.replace('Go();', 'Go(); Find_Valid<DeltaTemplate<int> >(root, "Name");'))
            self.assertEqual(B.main(['check', '--since', 'HEAD', '--repo', td]), 1)
        finally:
            B._CTX.clear()
            B._CTX.update(saved)


if __name__ == '__main__':
    unittest.main()
