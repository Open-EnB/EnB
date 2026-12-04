"""namedrows.py: the row merge of symbols_named.json and the `replaces` check (TL, run 2026-12-04)."""
import json
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import namedrows  # noqa: E402


def row(addr, sym, ev='e', **kw):
    r = {'address': addr, 'symbol': sym, 'evidence': ev}
    r.update(kw)
    return r


BASE = [row('0x401000', 'a'), row('0x402000', 'b'), row('0x403000', 'c')]


class Merge(unittest.TestCase):
    def test_both_append(self):
        ours = BASE + [row('0x404000', 't')]
        theirs = BASE + [row('0x405000', 'm')]
        rows, bad = namedrows.merge(BASE, ours, theirs)
        self.assertEqual(bad, [])
        self.assertEqual([r['symbol'] for r in rows], ['a', 'b', 'c', 't', 'm'])

    def test_neighbouring_rows_kept(self):
        # the text merge's failure: one side changes row b, the other row c (adjacent lines)
        ours = [BASE[0], row('0x402000', 'b2'), BASE[2]]
        theirs = [BASE[0], BASE[1], row('0x403000', 'c2', replaces='c')]
        rows, bad = namedrows.merge(BASE, ours, theirs)
        self.assertEqual(bad, [])
        self.assertEqual([r['symbol'] for r in rows], ['a', 'b2', 'c2'])

    def test_branch_wins_on_evidence_only(self):
        ours = [BASE[0], row('0x402000', 'b', 'target ev'), BASE[2]]
        theirs = [BASE[0], row('0x402000', 'b', 'branch ev'), BASE[2]]
        rows, bad = namedrows.merge(BASE, ours, theirs)
        self.assertEqual(bad, [])
        self.assertEqual(rows[1]['evidence'], 'branch ev')

    def test_only_target_renamed(self):
        ours = [BASE[0], row('0x402000', 'b2', 'target ev'), BASE[2]]
        theirs = [BASE[0], row('0x402000', 'b', 'branch ev'), BASE[2]]
        rows, bad = namedrows.merge(BASE, ours, theirs)
        self.assertEqual(bad, [])
        self.assertEqual(rows[1]['symbol'], 'b2')

    def test_both_changed_differently_refused(self):
        ours = [BASE[0], row('0x402000', 'x'), BASE[2]]
        theirs = [BASE[0], row('0x402000', 'y'), BASE[2]]
        rows, bad = namedrows.merge(BASE, ours, theirs)
        self.assertIsNone(rows)
        self.assertEqual(len(bad), 1)
        self.assertIn('0x402000', bad[0])

    def test_both_added_one_address_refused(self):
        rows, bad = namedrows.merge(BASE, BASE + [row('0x406000', 'x')], BASE + [row('0x406000', 'y')])
        self.assertIsNone(rows)
        rows, bad = namedrows.merge(BASE, BASE + [row('0x406000', 'x')], BASE + [row('0x406000', 'x', 'b')])
        self.assertEqual(bad, [])
        self.assertEqual(len(rows), 4)
        self.assertEqual(rows[3]['evidence'], 'b')

    def test_removal(self):
        rows, bad = namedrows.merge(BASE, BASE[:2], BASE + [row('0x407000', 'n')])
        self.assertEqual([r['symbol'] for r in rows], ['a', 'b', 'n'])
        rows, bad = namedrows.merge(BASE, BASE[:2], [BASE[0], BASE[1], row('0x403000', 'c3')])
        self.assertIsNone(rows)

    def test_second_row_of_an_address(self):
        # a later rename appends a second row for one address on the branch only
        theirs = BASE + [row('0x401000', 'a2', replaces='a')]
        rows, bad = namedrows.merge(BASE, BASE + [row('0x408000', 't')], theirs)
        self.assertEqual(bad, [])
        self.assertEqual([r['symbol'] for r in rows], ['a', 'b', 'c', 't', 'a2'])

    def test_text_form_kept(self):
        text = json.dumps(BASE, indent=1, ensure_ascii=True) + '\n'
        out, bad = namedrows.merge_text(text, text, text)
        self.assertEqual(out, text)


def sym(addr, s, source):
    return {'address': addr, 'symbol': s, 'source': source}


class Check(unittest.TestCase):
    SYMS = [sym('0x401000', 'exact_a', 'exact'), sym('0x402000', 'str_b', 'strings'),
            sym('0x403000', 'vt_c', 'vtable')]

    def test_ok(self):
        named = [row('0x401000', 'a', replaces='exact_a'), row('0x402000', 'b'), row('0x404000', 'new')]
        self.assertEqual(namedrows.check(named, self.SYMS), [])

    def test_applied_already(self):
        syms = [sym('0x401000', 'a', 'named')]
        self.assertEqual(namedrows.check([row('0x401000', 'a', replaces='stale')], syms), [])

    def test_wrong_replaces(self):
        named = [row('0x401000', 'a', replaces='old_a'), row('0x403000', 'c')]
        bad = namedrows.check(named, self.SYMS)
        self.assertEqual(len(bad), 2)
        self.assertIn('exact_a (exact)', bad[0])

    def test_chain(self):
        # the second row replaces the first row's name: applied in order
        named = [row('0x401000', 'a', replaces='exact_a'), row('0x401000', 'a2', replaces='a')]
        self.assertEqual(namedrows.check(named, self.SYMS), [])

    def test_only(self):
        named = [row('0x401000', 'a', replaces='old_a'), row('0x403000', 'c', replaces='vt_c')]
        only = namedrows.changed_keys(named[:1], named)
        self.assertEqual(namedrows.check(named, self.SYMS, only), [])

    def test_deleting_destructor_names(self):
        syms = [sym('0x401000', '??_GX@@UAEPAXI@Z', 'exact')]
        self.assertEqual(namedrows.check([row('0x401000', '??_EX@@UAEPAXI@Z')], syms), [])


if __name__ == '__main__':
    unittest.main()
