"""Tests for vc6._alias_setup (no VM): every source under the tree is renamed under the __FILE__ alias, from the main
tree and from a git worktree alike (R0a, 2026-12-03: a worktree's compile was left unaliased, so its __FILE__
strings and the code of some functions differed from the main tree's: verify in a worktree and residue.py /
keyshift.py in the main tree disagreed on co 0x6FD310, fontdatabase 0x6C38F0, sclient 0x701D70 ...).

    python -m unittest discover -s tools/vc6 -p "test_vc6_alias.py"
"""
import os
import sys
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import vc6  # noqa: E402

BS = '\\'
ALIAS = r'e:\build\beta\G'
MAIN = r'C:\EnBDevelopment\EnB'
WORKTREE = r'C:\EnBDevelopment\EnB\.work\wt\R0a'


def srcs(tree, *names):
    out = []
    for n in names:
        p = tree + BS + n.replace('/', BS)
        out.append((vc6.vm_path(p), vc6.under_root(p)[1]))
    return out


class AliasSetup(unittest.TestCase):
    def setUp(self):
        self.old = vc6.REPO
        # the VM's batch lines (local mode, D311, would make the junction and the subst on this machine)
        self.local = mock.patch.object(vc6, 'LOCAL', False)
        self.local.start()

    def tearDown(self):
        vc6.REPO = self.old
        self.local.stop()

    def check(self, tree):
        vc6.REPO = tree
        setup, renamed = vc6._alias_setup(srcs(tree, 'app/client/co.cpp', 'app/shared/auxdata/auxdata.cpp'),
                                          tree, ALIAS)
        # co.cpp takes the client's spelling (source-paths.txt: app\Client\co.cpp); auxdata.cpp has no string
        self.assertEqual([r[0] for r in renamed],
                         [ALIAS + r'\app\Client\co.cpp', ALIAS + r'\app\shared\auxdata\auxdata.cpp'])
        # cl runs in the client project's folder, for the relative /I folders (D283)
        self.assertEqual(setup[-1], 'cd /d "%s\\%s"' % (ALIAS, vc6.ALIAS_PROJECT))
        junction = [l for l in setup if l.startswith('mklink /J')]
        self.assertEqual(len(junction), 1)
        self.assertIn('"%s"' % vc6.vm_path(tree).rstrip('.\\/'), junction[0])

    def test_main_tree(self):
        self.check(MAIN)

    def test_worktree(self):
        self.check(WORKTREE)

    def test_outside_the_aliased_folder_kept(self):
        vc6.REPO = WORKTREE
        other = MAIN + r'\app\client\co.cpp'          # the main tree's file, compiled from a worktree's run
        _, renamed = vc6._alias_setup([(vc6.vm_path(other), vc6.under_root(other)[1])], WORKTREE, ALIAS)
        self.assertEqual(renamed[0][0], vc6.vm_path(other))

    def test_subfolder_as_local_dir(self):
        vc6.REPO = WORKTREE
        sub = WORKTREE + r'\app'
        _, renamed = vc6._alias_setup(srcs(WORKTREE, 'app/client/co.cpp'), sub, ALIAS)
        self.assertEqual(renamed[0][0], ALIAS + r'\client\co.cpp')

    def test_alias_includes(self):
        # the tree: the relative folders alone; an overlay (trybatch): the tree's folders after them (D283)
        vc6.REPO = WORKTREE
        self.assertEqual(vc6.alias_includes(WORKTREE), ['.', '..'])
        overlay = WORKTREE + r'\.work\trybatch\x'
        self.assertEqual(vc6.alias_includes(overlay),
                         ['.', '..', vc6.vm_path(WORKTREE + r'\app\client'), vc6.vm_path(WORKTREE + r'\app')])

    def test_alias_front_includes(self):
        # in front of the tree's list: the project's relative wwlib; an overlay adds the tree's wwlib after it
        vc6.REPO = WORKTREE
        self.assertEqual(vc6.alias_front_includes(WORKTREE), ['.', vc6.ALIAS_PACKETS, r'..\..\wwlib'])
        self.assertEqual(vc6.alias_front_include_dirs(WORKTREE), 
                         [WORKTREE + r'\app\client', WORKTREE + r'\app\packets', WORKTREE + r'\wwlib'])
        overlay = WORKTREE + r'\.work\trybatch\x'
        self.assertEqual(vc6.alias_front_includes(overlay), 
                         ['.', vc6.ALIAS_PACKETS, r'..\..\wwlib']
                         + [vc6.vm_path(WORKTREE + d) for d in (r'\app\client', r'\app\packets', r'\wwlib')])

    def test_tree_named(self):
        # a worktree's paths reach cl through TREE_ALIAS, as long as the main tree's, and come back in its messages
        self.assertEqual(len(vc6.TREE_ALIAS), len(MAIN))
        text = '/I "%s"\r\n"%s"\r\n/Fo"C:\\x\\obj"' % (WORKTREE + r'\wwlib', WORKTREE + r'\wwlib\ini.cpp')
        vc6.REPO = WORKTREE
        named = vc6.tree_named(text)
        self.assertEqual(named, text.replace(WORKTREE, vc6.TREE_ALIAS))
        self.assertEqual(vc6.tree_real(named), text)
        self.assertEqual(vc6.tree_named(WORKTREE + r'2\wwlib'), WORKTREE + r'2\wwlib')   # another tree's
        self.assertEqual(len(vc6._tree_junction()), 2)
        vc6.REPO = MAIN
        self.assertEqual(vc6.tree_named(text), text)
        self.assertEqual(vc6._tree_junction(), [])


if __name__ == '__main__':
    unittest.main()
