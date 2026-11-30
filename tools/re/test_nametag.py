"""Tests for tools/re/nametag.py and the tools that read tags through it (names.py, declcensus.py).

    python -m unittest discover -s tools/re -p "test_nametag.py"
"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import declcensus  # noqa: E402
import nametag  # noqa: E402


def one(line):
    first, tags = nametag.parse(line)
    assert len(tags) == 1, tags
    return tags[0]


class ParseTests(unittest.TestCase):
    def test_new_form(self):
        t = one('void Queue_Speech(std::string text);\t// NAME 5 thunk probable [text 2]; was Unknown_67C920')
        self.assertEqual((t.score, t.kind, t.qual, t.was, t.old), (5, 'thunk', 'probable', 'Unknown_67C920', False))
        self.assertEqual(t.extra, [('text', 2, 'builder', '')])
        self.assertEqual(t.subjects, [])
        self.assertIsNone(t.problem)

    def test_parameters_each_scored(self):
        t = one('void Set_Line(int line, float scale); // NAME 3 agree qwen+sonnet [line 3 agree, scale 2]; was Unknown_498350')
        self.assertEqual((t.kind, t.qual), ('agree', 'qwen+sonnet'))
        self.assertEqual([e[:3] for e in t.extra], [('line', 3, 'agree'), ('scale', 2, 'builder')])

    def test_free_text_and_bare_kind(self):
        t = one('float ScaleMult;  // NAME 5 assert: starmap_pip.cpp l.1006')
        self.assertEqual((t.kind, t.text, t.evidence()), ('assert', 'starmap_pip.cpp l.1006', 'assert: starmap_pip.cpp l.1006'))
        self.assertEqual(one('int count = 0;  // NAME 2 builder').kind, 'builder')

    def test_subjects_replace_the_declaration(self):
        t = one('int x, y;  // NAME 2 builder [x, y]')
        self.assertEqual((t.subjects, t.extra), (['x', 'y'], []))

    def test_old_form(self):
        t = one('int m_Value;\t// NAME 3: by convention')
        self.assertEqual((t.score, t.kind, t.old, t.evidence()), (3, None, True, 'by convention'))
        t = one('class Foo  // NAME 5: thunk order B, binary.md 5.11')
        self.assertEqual((t.kind, t.qual), ('thunk', 'B'))
        t = one('#ifndef X_H  // NAME 2 [encode.h]: header name assumed')
        self.assertEqual(t.subjects, ['encode.h'])

    def test_two_old_tags_on_a_line(self):
        first, tags = nametag.parse("F(A *robj, B *bar);\t// 0x676000  // NAME 1 [robj, layer]: the base's; NAME 2 [bar]: ui_cpit.cpp's")
        self.assertEqual([(t.score, t.subjects, t.text) for t in tags],
                         [(1, ['robj', 'layer'], "the base's"), (2, ['bar'], "ui_cpit.cpp's")])
        self.assertEqual(first, 33)

    def test_not_a_tag(self):
        self.assertEqual(nametag.parse('int a;  // NAME 2')[1], [])
        self.assertEqual(nametag.parse('int a;  // NAME 1 is the neutral score')[1], [])
        self.assertEqual(nametag.parse('int NAME = 5;')[1], [])

    def test_problems(self):
        self.assertIn('not a score 5 kind', one('int a;  // NAME 5 builder').problem)
        self.assertIn('entry p', one('void F(int p);  // NAME 2 builder [p 5]').problem)


SAMPLE = '''
class A {
	void Queue_Speech(int text, int unknown);	// NAME 5 thunk probable [text 2]; was Unknown_67C920
	void Set(int line,
	         float scale);	// NAME 3 agree qwen+sonnet [line 3 agree, scale 1]
	int x, y;	// NAME 2 builder [x, y]
	int z;
};
void A::Queue_Speech(int text, int unknown)
{
	int count = 0;	// NAME 2 builder
	int other = 0;
}
'''


class CensusTests(unittest.TestCase):
    def setUp(self):
        c = declcensus.score_all([declcensus.Census('sample.cpp', SAMPLE)])[0]
        self.d = {}
        for d in c.decls:
            self.d.setdefault((d.kind, d.name), []).append(d.score)

    def test_function_and_parameters(self):
        self.assertEqual(self.d[('function', 'Queue_Speech')], [5, 5])   # the definition takes the declaration's
        self.assertEqual(self.d[('param', 'text')], [2, 2])              # and so do its parameters
        self.assertEqual(self.d[('param', 'unknown')], [1, 1])           # a placeholder without a tag
        self.assertEqual(self.d[('function', 'Set')], [3])
        self.assertEqual((self.d[('param', 'line')], self.d[('param', 'scale')]), ([3], [1]))

    def test_declarators_and_locals(self):
        self.assertEqual((self.d[('member', 'x')], self.d[('member', 'y')], self.d[('member', 'z')]), ([2], [2], [0]))
        self.assertEqual((self.d[('local', 'count')], self.d[('local', 'other')]), ([2], [0]))


if __name__ == '__main__':
    unittest.main()
