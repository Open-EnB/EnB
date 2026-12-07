#!/usr/bin/env python3
"""staledecl.py: the parser's rows, the decorated-name keys, C4514's lines and each suspect kind on a small header."""
import collections
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import staledecl  # noqa: E402

HEADER = '''class Gone;
class Used;
class Used;
class Idle;
typedef int OldType;
enum OldEnum { OLD_A, OLD_B };
enum LiveEnum { LIVE_A, LIVE_B };
extern int Lost;
extern int Kept;
int Free_Lost(int a);
class Box {
public:
	Box();
	virtual ~Box();
	virtual void Slot();
	void Called(Used *u);
	void Stale(); void Elsewhere();
	void Two(int a);
	void Two(float a);
	int Get() const { return(Value); }
	int Peek() const { return(Value); }
private:
	Box(const Box &that);
	int Value;
};
class Orphan { public: Orphan(); ~Orphan() {} };
'''


class StaleDecl(unittest.TestCase):
    def rows(self):
        d = staledecl.Decls('app/box.h', HEADER)
        symbols = collections.Counter(map(staledecl.mangled_key, [
            '??0Box@@QAE@XZ', '?Called@Box@@QAEXPAVUsed@@@Z', '?Two@Box@@QAEXH@Z', '?Kept@@3HA']))
        own = staledecl.uses(HEADER)
        counts = own + collections.Counter(['LIVE_A', 'Used', 'Idle', 'Kept', 'Box'])
        unref = {(20, 'Get'): ['a', 'b'], (21, 'Peek'): ['a']}
        return {(k, r['name']) for k, r in staledecl.suspects(d.out, symbols, counts, own, unref, {'a', 'b'},
                                                              {'Used', 'Idle', 'Box'}, {('Box', 'Elsewhere')})}

    def test_suspects(self):
        self.assertEqual(self.rows(), {
            ('fwdgone', 'Gone'), ('fwddup', 'Used'), ('fwdunused', 'Idle'), ('typedef', 'OldType'), ('enum', 'OldEnum'),
            ('extern', 'Lost'), ('proto', 'Free_Lost'), ('proto', 'Stale'), ('overload', 'Two'), ('inline', 'Get'),
            ('copyguard', 'Box'), ('class', 'Orphan'), ('proto', 'Orphan')})

    def test_mangled_key(self):
        self.assertEqual(staledecl.mangled_key('??4Box@@QAEAAV0@ABV0@@Z'), ('Box', '??4'))
        self.assertEqual(staledecl.mangled_key('?Free@@YAXXZ'), (None, 'Free'))
        self.assertEqual(staledecl.mangled_key('_sqrt'), (None, 'sqrt'))

    def test_warnings(self):
        unref = collections.defaultdict(set)
        staledecl.read_warnings("ui_x.cpp\n"
                                "e:\\build\\beta\\G\\app\\client\\x.h(9) : warning C4514: 'Get' : unreferenced inline\n"
                                "        e:\\build\\beta\\G\\app\\client\\..\\shared\\y.h(12) : see declaration of 'Get'\n"
                                "        C:\\VC98\\INCLUDE\\new(18) : see declaration of 'bad'\n",
                                'e:\\build\\beta\\G', unref)
        self.assertEqual(dict(unref), {'app/shared/y.h:12:Get': {'ui_x'}})

    def test_uses_skip_comments_and_strings(self):
        c = staledecl.uses('int a; // b\n/* c */ char *s = "d";\n#define E a\n')
        self.assertEqual((c['a'], c['b'], c['c'], c['d'], c['E']), (2, 0, 0, 0, 1))


if __name__ == '__main__':
    unittest.main()
