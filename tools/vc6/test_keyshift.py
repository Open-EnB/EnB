"""Tests for keyshift.py's text side (no VM): the faithful rewrite, the pad line, variants, windows, the profile.

    python -m unittest discover -s tools/vc6 -p "test_keyshift.py"
"""
import json
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import keyshift  # noqa: E402

UNIT = '\n'.join([
    '#line 1 "e:\\\\build\\\\beta\\\\G\\\\app\\\\client\\\\x.cpp"',
    '#line 1 "e:\\\\build\\\\beta\\\\G\\\\app\\\\client\\\\a.h"',
    'struct A { int a; };',
    '#line 1 "e:\\\\build\\\\beta\\\\G\\\\app\\\\client\\\\b.h"',
    'enum AuxRootsSendSymbolPadType { AUX_ROOTS_SEND_PAD_00, AUX_ROOTS_SEND_PAD_01 };',
    '#line 3 "e:\\\\build\\\\beta\\\\G\\\\app\\\\client\\\\a.h"',
    'struct B {',
    '#line 1 "e:\\\\build\\\\beta\\\\G\\\\app\\\\client\\\\inner.h"',
    'int inner;',
    '#line 5 "e:\\\\build\\\\beta\\\\G\\\\app\\\\client\\\\a.h"',
    '};',
    '#line 2 "e:\\\\build\\\\beta\\\\G\\\\app\\\\client\\\\x.cpp"',
    'int f() { return 1; }',
    'enum CoSymbolPadType { CO_PAD_00, CO_PAD_01, CO_PAD_02 };',
])


class FaithfulTests(unittest.TestCase):
    def test_line_directives_go_and_files_get_one_key(self):
        lines, bounds, stats = keyshift.faithful(UNIT)
        self.assertFalse([l for l in lines if l.startswith('#line')])
        dummies = [l for l in lines if 'PADFILE_' in l]
        # a.h's key is the text's own file key (the first include); b.h, inner.h (in a class: typedef) and the
        # return to x.cpp each get one declaration
        self.assertEqual(len(dummies), 3)
        self.assertTrue(any(l.startswith('typedef int PADFILE_') for l in dummies))
        self.assertEqual(stats['files'], 4)
        self.assertEqual(stats.get('class'), 1)
        # boundaries only at brace depth 0: x.cpp, a.h, b.h, a.h, x.cpp (inner.h and a.h's return inside B are not)
        self.assertEqual([b[1].split('\\')[-1] for b in bounds], ['x.cpp', 'a.h', 'b.h', 'a.h', 'x.cpp'])

    def test_pads_blanked_or_kept(self):
        kept, _, _ = keyshift.faithful(UNIT, keep_pads=True)
        gone, _, _ = keyshift.faithful(UNIT, keep_pads=False)
        self.assertTrue(any('CO_PAD_00' in l for l in kept))
        self.assertFalse(any('CO_PAD_' in l or 'AUX_ROOTS_SEND_PAD_' in l for l in gone))


class PadTests(unittest.TestCase):
    def test_pad_value_and_rewrite(self):
        lines, _, _ = keyshift.faithful(UNIT)
        at = keyshift.find_pad(lines, 'CoSymbolPadType')
        self.assertEqual(keyshift.pad_value(lines[at], 'CO_PAD_'), 3)
        five = keyshift.with_pad_line(lines[at], 'CoSymbolPadType', 'CO_PAD_', 5)
        self.assertEqual(five, 'enum CoSymbolPadType { CO_PAD_00, CO_PAD_01, CO_PAD_02, CO_PAD_03, CO_PAD_04 };')
        self.assertEqual(keyshift.with_pad_line(lines[at], 'CoSymbolPadType', 'CO_PAD_', 0), 'enum CoSymbolPadType { };')
        at = keyshift.find_pad(lines, 'AuxRootsSendSymbolPadType')
        self.assertEqual(keyshift.pad_value(lines[at], 'AUX_ROOTS_SEND_PAD_'), 2)

    def test_find_pad_wants_one_line(self):
        with self.assertRaises(SystemExit):
            keyshift.find_pad(['int x;'], 'CoSymbolPadType')

    def test_sendpad_and_auxpad_write_the_same_form(self):
        import sendpad
        line = 'enum AuxRootsSendSymbolPadType { AUX_ROOTS_SEND_PAD_00 };'
        for n in (0, 1, 7):
            self.assertEqual(keyshift.with_pad_line(line, 'AuxRootsSendSymbolPadType', 'AUX_ROOTS_SEND_PAD_', n),
                             sendpad.with_pad(line, n))


class VariantTests(unittest.TestCase):
    def test_render(self):
        lines = ['a', 'b', 'c']
        text = keyshift.render(lines, [0, 2], '0:1,2:2,E:1', 'v')
        self.assertEqual(text.split('\n'), ['extern int PADX_v_0_000;', 'a', 'b',
                                            'extern int PADX_v_2_000; extern int PADX_v_2_001;', 'c',
                                            'extern int PADX_v_E_000;'])
        self.assertEqual(keyshift.render(lines, [0], '0:0', 'v'), 'a\nb\nc')

    def test_parse_variant(self):
        self.assertEqual(keyshift.parse_variant('E:3,12:1'), [('E', 3), ('12', 1)])
        with self.assertRaises(ValueError):
            keyshift.parse_variant('X:3')


class WindowTests(unittest.TestCase):
    def test_windows_and_pick(self):
        runs = keyshift.windows([30, 31, 32, 33, 34, 5, 6, 40])
        self.assertEqual(runs, [(5, 6), (30, 34), (40, 40)])
        self.assertEqual(keyshift.pick(runs), 32)
        self.assertEqual(keyshift.pick([(2, 3), (10, 11)]), 2)       # a tie: the lowest, its lower middle
        self.assertIsNone(keyshift.pick([]))
        self.assertEqual(keyshift.fmt_runs(runs), '5..6, 30..34, 40')


class ProfileTests(unittest.TestCase):
    def test_marks_and_rows(self):
        lines = ['x', 'y', 'z']
        bounds = [(0, 'x.cpp', 1), (2, 'a.h', 1)]
        text, marks = keyshift.mark(lines, bounds)
        out = text.split('\n')
        self.assertEqual(out[0], keyshift.MARK % 0)
        self.assertEqual(out[1], keyshift.MARK % 1)
        self.assertEqual(out[-1], keyshift.MARK % 3)
        self.assertEqual([m[0] for m in marks], [0, 1, 2, 3])
        asm = ['?PADMARK_%05d@@YAHH@Z PROC NEAR' % k + '\n$L%d:\n' % key for k, key in ((0, 100), (1, 104), (2, 120),
                                                                                           (3, 130))]
        keys = keyshift.marker_keys('\n'.join(asm).split('\n'))
        self.assertEqual(keys, {0: 100, 1: 104, 2: 120, 3: 130})
        rows = keyshift.profile_rows(keys, marks)
        # marker cost 4: cumulative = key - 100 - 4 * index
        self.assertEqual([r[1] for r in rows], [0, 0, 12, 18])
        self.assertEqual([r[2] for r in rows], [0, 12, 6, 0])


class CacheKeyTests(unittest.TestCase):
    def test_key_follows_text_and_flags_not_the_checkout(self):
        a, b = 'C:' + chr(92) + 'r' + chr(92) + 'K1', 'C:' + chr(92) + 'r' + chr(92) + 'K2'
        line = '#line 1 "%s' + chr(92) * 2 + 'x.h"'
        ka, kb = [keyshift.text_key([line % r.replace(chr(92), chr(92) * 2), 'int a;'], '/O2', r) for r in (a, b)]
        self.assertEqual(ka, kb)
        self.assertNotEqual(keyshift.text_key(['int a;'], '/O2'), keyshift.text_key(['int b;'], '/O2'))
        self.assertNotEqual(keyshift.text_key(['int a;'], '/O2'), keyshift.text_key(['int a;'], '/O1'))

    def test_results_of_another_text_are_dropped(self):
        with tempfile.TemporaryDirectory(dir=keyshift.REPO) as d:
            path = os.path.join(d, 'shift.json')

            def save():
                with open(path, 'w') as f:
                    json.dump({'0:0': ['0x401000']}, f)
            save()      # results from before the keys: no .key file
            self.assertEqual(keyshift.keyed_results(path, 'k1'), {})
            save()
            self.assertEqual(keyshift.keyed_results(path, 'k1'), {'0:0': ['0x401000']})
            self.assertEqual(keyshift.keyed_results(path, 'k2'), {})      # an edit or a rebase
            self.assertFalse(os.path.exists(path))
            save()
            self.assertEqual(keyshift.keyed_results(path, 'k2', fresh=True), {})


if __name__ == '__main__':
    unittest.main()
