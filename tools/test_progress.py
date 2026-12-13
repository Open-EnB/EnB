"""Tests for tools/progress.py, tools/re/declcensus.py and tools/docs_check.py.

    python -m unittest discover -s tools -p "test_*.py"

Standard library only; the two data tests read the committed docs/data of this checkout.
"""
import tempfile
import os
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, 're'))

import declcensus  # noqa: E402
import progress  # noqa: E402

SAMPLE = '''
// NAME 2: a tagged global
int Counter = 0;
class FooClass : public Base {
public:
	FooClass(int a, const char *name);
	int Get_Value() const { return(m_Value); }
	int m_Value;	// NAME 3: by convention
	int m_Unknown10;
	void Run(float dt);
};
void FooClass::Run(float dt)
{
	int i = 0;
	for (int j = 0; j < 3; j++) {
		unsigned long total = 0;
	}
	Helper(dt);
}
enum Mode { MODE_A, MODE_B = 2 };
'''


class CensusTests(unittest.TestCase):
    def setUp(self):
        self.c = declcensus.score_all([declcensus.Census('sample.cpp', SAMPLE)])[0]

    def names(self, kind):
        return [d.name for d in self.c.decls if d.kind == kind]

    def test_kinds(self):
        self.assertEqual(self.names('type'), ['FooClass', 'Mode'])
        self.assertIn('Counter', self.names('global'))
        self.assertEqual(sorted(self.names('param')), ['a', 'dt', 'dt', 'name'])
        self.assertEqual(sorted(self.names('local')), ['i', 'j', 'total'])
        self.assertIn('MODE_B', self.names('member'))
        self.assertEqual(sorted(n for n in self.names('function')), ['FooClass', 'Get_Value', 'Run', 'Run'])

    def test_scores(self):
        score = {d.name: d.score for d in self.c.decls if d.kind in ('global', 'member')}
        self.assertEqual(score['Counter'], 2)
        self.assertEqual(score['m_Value'], 3)
        self.assertEqual(score['m_Unknown10'], 1)         # untagged placeholder (D10)
        self.assertEqual(score['MODE_A'], 0)              # untagged: its own category 0

    def test_out_of_class_definition_takes_the_declaration_score(self):
        text = 'class A {\n int Get();	// NAME 3: x\n};\nint A::Get() { return 1; }\n'
        c = declcensus.score_all([declcensus.Census('a.cpp', text)])[0]
        self.assertEqual([d.score for d in c.decls if d.kind == 'function'], [3, 3])


class ProgressTests(unittest.TestCase):
    def test_image_history_appends_and_replaces(self):
        with tempfile.TemporaryDirectory() as d:
            path = os.path.join(d, 'image.csv')
            progress.append_image(progress.image_row('2026-12-12 20:30', '', 'two-stage', 100), path)
            progress.append_image(progress.image_row('2026-12-12 20:30', '', 'two-stage', 200), path)
            progress.append_image(progress.image_row('2026-12-13', 'abc', 'two-stage', 300), path)
            progress.append_image(progress.image_row('2026-12-13', 'abc', 'two-stage', 400), path)
            progress.append_image(progress.image_row('2026-12-13', '', 'one-link', percent=22.6), path)
            rows = progress.read_image_history(path)
            self.assertEqual([x['masked'] for x in rows], ['100', '200', '400', ''])
            svg = progress.render_image(rows)
            self.assertIn('byte count not recorded', svg)
            self.assertIn('not measured', svg)

    def test_dense_span_ignores_strays(self):
        addrs = [0x100] + [0x900000 + 0x40 * k for k in range(20)] + [0xF00000]
        self.assertEqual(progress.dense_span(addrs), (0x900000, 0x900000 + 0x40 * 19))
        self.assertIsNone(progress.dense_span([1, 2, 3]))

    def test_function_size_uses_next_start_and_alignment(self):
        tab = progress.Tables.__new__(progress.Tables)
        tab.starts, tab.lengths, tab.text_end, tab.estimated_sizes = [0x1000, 0x1100, 0x2000], {0x1000: 0x30}, 0x3000, 0
        self.assertEqual(tab.size(0x1000), 0x30)            # length 0x30, aligned end 0x1030
        self.assertEqual(tab.size(0x1100), 0x800 if 0x2000 - 0x1100 > 0x800 else 0x2000 - 0x1100)
        self.assertEqual(tab.size(0x2000, 0x20), 0x20)

    def test_app_function_without_length_runs_to_next_start(self):
        tab = progress.Tables.__new__(progress.Tables)
        tab.starts, tab.lengths, tab.text_end, tab.estimated_sizes = [0x500000, 0x504000], {}, 0x900000, 0
        self.assertEqual(tab.size(0x500000), 0x4000)        # app region: no 2 KB cap
        tab.starts = [0x8E0000, 0x8E4000]
        self.assertEqual(tab.size(0x8E0000), 0x800)         # a library: still capped

    def test_not_exact_entry_names_its_own_address(self):
        row = '| `a.cpp:1` | `%s` | marker | %s |'
        self.assertEqual(progress.own_address('C::Unknown_5F3770', row % ('x', 'NOT EXACT: calls 0x604280')), 0x5F3770)
        self.assertEqual(progress.own_address('C::Get', row % ('C::Get', 'NOT EXACT: 0x522860 (0.62)')), 0x522860)
        self.assertEqual(progress.own_address('C::Get', row % ('C::Get', 'NOT EXACT (D64): 0x7CB8F0 x')), 0x7CB8F0)
        self.assertIsNone(progress.own_address('C::Get', row % ('C::Get', 'NOT EXACT: shape (calls 0x604280)')))
        self.assertIsNone(progress.own_address('Unknown_7CA2D0Class::Get', row % ('x', 'NOT EXACT: shape')))
        # the row's own address outranks a guessed function's Unknown_ name (a note in a file's notes block)
        self.assertEqual(progress.own_address('C::Unknown_5F3770', row % ('x', 'NOT EXACT 0x7767A0: shape')), 0x7767A0)

    def test_not_exact_entry_takes_the_source_address_comment(self):
        lines = ['}', '', '// @0x795C80', '// NOT EXACT: register-only (calls 0x604280)', 'void C::Place_Camera(bool phase)',
                 '{', '\t// NOT EXACT inside a body', '}', '',
                 '// NOT EXACT: functional', '// 0x6A4020', 'void G::Update()', '',
                 '// 0x6FEF70 is the caller', '// @0x6FF7A0', '// NOT EXACT: branch', 'void O::Get_Display_Name()', '',
                 '// NOT EXACT: no address here', 'void H::Run()', '',
                 '// @0x006974F0', '// NOT EXACT: eight digits', 'void P::Run()']
        self.assertEqual(progress.source_address(lines, 4), 0x795C80)       # the marker's own comment block
        self.assertEqual(progress.source_address(lines, 10), 0x6A4020)      # a bare address line, below the marker
        self.assertEqual(progress.source_address(lines, 16), 0x6FF7A0)      # the @ form outranks a bare address
        self.assertIsNone(progress.source_address(lines, 7))                # a body's comment: no address in its block
        self.assertIsNone(progress.source_address(lines, 19))
        self.assertEqual(progress.source_address(lines, 23), 0x6974F0)      # the 8-digit form
        self.assertIsNone(progress.source_address(lines, 5))                # not a comment line
        self.assertIsNone(progress.source_address(lines, 99))

    def test_renamed_not_exact_entry_stays_placed_and_never_on_a_pad_held_function(self):
        class FakeSrc:
            def read(self, path):
                return b'// @0x500040\n// NOT EXACT: order\nvoid C::Renamed()\n{\n}\n'
        tab = progress.Tables.__new__(progress.Tables)
        tab.app_funcs = {0x500000: {}, 0x500040: {}, 0x500080: {}}
        tab.names = {}                                                      # symbols.json does not know the new name
        sets = progress.Sets.__new__(progress.Sets)
        sets.src, sets.exact, sets.file_exact = FakeSrc(), {0x500000}, {}
        sets.notexact = [('app/c.cpp', 2, 'C::Renamed', '| `app/c.cpp:2` | `C::Renamed` | marker | NOT EXACT: order |')]
        sets.padheld = set()
        sets.proven = sets.exact | sets.padheld
        self.assertEqual(progress.locate_notexact(tab, sets), ({0x500040}, 0))
        sets.padheld = {0x500040}                                           # proven at another shift: not NOT EXACT
        sets.proven = sets.exact | sets.padheld
        self.assertEqual(progress.locate_notexact(tab, sets), (set(), 1))

    def test_anchor_fallback_skips_a_function_attempts_csv_calls_exact(self):
        tab = progress.Tables.__new__(progress.Tables)
        tab.app_funcs = {0x500000: {}, 0x500040: {}, 0x500080: {}, 0x5000C0: {}}
        sets = progress.Sets.__new__(progress.Sets)
        sets.proven, sets.attempt_exact = set(), {0x500040}
        anchors = [(1, 0x500000), (50, 0x5000C0)]
        self.assertEqual(progress.place_by_anchor(tab, sets, anchors, 10, set()), 0x500080)
        sets.attempt_exact = set()
        self.assertEqual(progress.place_by_anchor(tab, sets, anchors, 10, set()), 0x500040)

    def test_pad_held_counts_as_proven(self):
        self.assertEqual(progress.proven({'exact': 10, 'padheld': 3, 'notexact': 5}), 13)
        self.assertEqual(progress.proven({'bytes_exact': '10', 'bytes_notexact': '5'}), 10)     # a row before the column
        self.assertEqual(progress.proven({'bytes_exact': '10', 'bytes_padheld': '4'}), 14)
        self.assertIn('padheld', progress.REBUILT)
        self.assertGreater(progress.PRIO['exact'], progress.PRIO['padheld'])                    # exact paints over it
        self.assertGreater(progress.PRIO['padheld'], progress.PRIO['notexact'])

    def test_fill_is_charged_to_the_function_before(self):
        tab = progress.Tables.__new__(progress.Tables)
        tab.text_va, tab.text_end, tab.estimated_sizes = 0x1000, 0x1100, 0
        tab.thunks = tab.padding1 = (0, 0)
        tab.starts, tab.lengths = [0x1000, 0x1040, 0x1080, 0x10C0], {0x1000: 0x10, 0x1040: 0x20, 0x1080: 0x20}
        # 0x1010-0x1040 int3 fill; 0x1060-0x1080 zeros with a relocation target; no entry for 0x10C0
        tab.fill = {0x1040: (0x30, 0, 0), 0x1080: (0x20, 0x20, 0x8)}
        tab.fill_keys = sorted(tab.fill)
        buf = bytearray(0x100)
        exact = progress.CODE['exact']
        buf[0:0x10] = bytes([exact]) * 0x10
        buf[0x40:0x60] = bytes([exact]) * 0x20
        st = progress.charge_fill(buf, tab)
        self.assertEqual(buf[0x10:0x40], bytes([exact]) * 0x30)
        self.assertEqual(buf[0x60:0x80], bytes(0x20))           # zero run holding a relocation target: rejected
        self.assertEqual(st['by_state']['exact'], 0x30)
        self.assertEqual(st['zero_rejected'], [1, 0x20])

    def test_not_exact_row(self):
        m = progress.NOT_EXACT_ROW.match('| `app/common/connect.cpp:800` | `ConnectionManagerClass::Remove_Dead` | marker | x |')
        self.assertEqual(m.groups(), ('app/common/connect.cpp', '800', 'ConnectionManagerClass::Remove_Dead'))

    def test_states_add_up_on_the_committed_data(self):
        src = progress.Src(None)
        tab = progress.Tables(src)
        r = progress.measure(src, tab)
        self.assertEqual(sum(r.counts.values()), r.total)
        self.assertTrue(all(v >= 0 for v in r.counts.values()))
        self.assertGreater(r.counts['exact'], 0)
        rows = progress.region_table(r)
        self.assertEqual(sum(row['size'] for row in rows), r.total)


if __name__ == '__main__':
    unittest.main()
