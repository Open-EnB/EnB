"""accessorsites.py's function mode on a synthetic tree: python -m unittest tools.re.test_accessorsites (or run this file)."""
import io
import os
import shutil
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import accessorsites as A  # noqa: E402

HEADER = """class FooClass {
public:
\tint Get_Count(void) { return(Count); }
\tvirtual int Get_Size(void) { return(Size); }
\tint Count;
\tint Size;
};
"""

SOURCE = """#include "foo.h"

// 0x401000 calls 0x402000 twice (a mention, no anchor)
int Caller(FooClass *f)
{
\treturn(f->Count);
}

// 0x402000 (NOT EXACT: register)
int Callee(FooClass *f, int n)
{
\tif (f->Count > n) {
\t\treturn(f->Size);
\t}
\tf->Count = n;
\treturn(0);
}

int Third(FooClass *f) { return(f->Count + 1); }\t// 0x403000
"""

# a template stand-in whose method heads carry default arguments (`= 0`): the members after them must survive
TPL_HEADER = """template <class T> class ListClass {
public:
	bool Add_Tail(const T &v, T **out = 0) { return Add(v, Entries, out); }
	int Length() const { return Entries; }
	bool Add(const T &v, int pos, T **out = 0) { return true; }
	int Entries;
};
class Holder {
public:
	ListClass<int> Items;
};
"""

TPL_SOURCE = """#include "tpl.h"

int Count(Holder *h)	// 0x405000
{
	return(h->Items.Entries);
}
"""


class TemplateMembers(unittest.TestCase):
    def test_default_argument_head_keeps_members(self):
        root = tempfile.mkdtemp()
        try:
            os.makedirs(os.path.join(root, 'app'))
            io.open(os.path.join(root, 'app', 'tpl.h'), 'w', newline='\n').write(TPL_HEADER)
            io.open(os.path.join(root, 'app', 'tpl.cpp'), 'w', newline='\n').write(TPL_SOURCE)
            ix = A.build_index(root)
            self.assertIn('Entries', ix.classes['ListClass'][0].members)
            path, name, d = A.locate(root, '0x405000')[0]
            text = A.read(os.path.join(root, path))
            sites = A.reads(ix, path, text, A.strip(text), d[0], d[2], d[3], None)
            self.assertEqual([(x[2], x[3], [a[1] for a in x[5]]) for x in sites], [('ListClass', 'Entries', ['Length'])])
        finally:
            shutil.rmtree(root, ignore_errors=True)


ADDR_HEADER = """class DescClass {
public:
	int First;
};
class BodyClass {
public:
	int Len;
};
class AvatarLike {
public:
	DescClass *Get_Desc(void) { return(&Desc); }
	BodyClass *Peek_Body_Obj(void) { return(Body.Peek()); }
	DescClass Desc;
	RefPtr Body;
};
"""

ADDR_SOURCE = """#include "av.h"

// 0x406000
int AddrCaller(AvatarLike *a)
{
	DescClass *d = &a->Desc;
	int f = a->Desc.First;
	BodyClass *b = a->Body.Peek();
	return(f);
}
"""


class AddressAndPeekAccessors(unittest.TestCase):
    def test_kinds(self):
        root = tempfile.mkdtemp()
        try:
            os.makedirs(os.path.join(root, 'app'))
            io.open(os.path.join(root, 'app', 'av.h'), 'w', newline='\n').write(ADDR_HEADER)
            io.open(os.path.join(root, 'app', 'av.cpp'), 'w', newline='\n').write(ADDR_SOURCE)
            ix = A.build_index(root)
            path, name, d = A.locate(root, '0x406000')[0]
            text = A.read(os.path.join(root, path))
            sites = A.reads(ix, path, text, A.strip(text), d[0], d[2], d[3], None)
            self.assertEqual([(x[3], [(a[1], a[5]) for a in x[5]]) for x in sites],
                             [('Desc', [('Get_Desc', '&')]), ('Desc', [('Get_Desc', '&')]), ('Body', [('Peek_Body_Obj', 'Peek')])])
        finally:
            shutil.rmtree(root, ignore_errors=True)


class FunctionMode(unittest.TestCase):
    def setUp(self):
        self.root = tempfile.mkdtemp()
        os.makedirs(os.path.join(self.root, 'app'))
        io.open(os.path.join(self.root, 'app', 'foo.h'), 'w', newline='\n').write(HEADER)
        io.open(os.path.join(self.root, 'app', 'foo.cpp'), 'w', newline='\n').write(SOURCE)
        self.ix = A.build_index(self.root)

    def tearDown(self):
        shutil.rmtree(self.root, ignore_errors=True)

    def sites(self, target):
        found = A.locate(self.root, target)
        self.assertEqual(len(found), 1)
        path, name, d = found[0]
        text = A.read(os.path.join(self.root, path))
        s = A.strip(text)
        return name, A.reads(self.ix, path, text, s, d[0], d[2], d[3], None)

    def test_address_comment_led(self):
        # the comment led by 0x402000 anchors Callee, not Caller's mention; the virtual accessor and the store are no site
        name, sites = self.sites('0x402000')
        self.assertEqual(name, 'Callee')
        self.assertEqual([(x[3], [a[1] for a in x[5]]) for x in sites], [('Count', ['Get_Count'])])

    def test_address_on_head_line(self):
        name, sites = self.sites('403000')
        self.assertEqual(name, 'Third')
        self.assertEqual(len(sites), 1)

    def test_name(self):
        name, sites = self.sites('Caller')
        self.assertEqual(name, 'Caller')
        self.assertEqual([(x[2], x[3]) for x in sites], [('FooClass', 'Count')])

    def test_missing(self):
        self.assertEqual(A.locate(self.root, '0x404000'), [])


if __name__ == '__main__':
    unittest.main()
