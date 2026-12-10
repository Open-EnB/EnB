"""Tests for the two-stage exact link's object choice (build.py stage1_objects; no compiler, no VM) and the stand-in
tool's slot rule (tools/re/stage1data.py; binary.md 5.15).

    python -m unittest discover -s tools/vc6 -p "test_stage1.py"
"""
import os
import sys
import tempfile
import unittest

os.environ.pop('ENB_VC6_LOCAL', None)
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 're'))

import build  # noqa: E402
import stage1data  # noqa: E402


def obj(path, stamp, body):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'wb').write(b'\x4c\x01\x02\x00' + stamp.to_bytes(4, 'little') + body)


class Stage1Objects(unittest.TestCase):
    def test_choice(self):
        with tempfile.TemporaryDirectory() as d:
            out, s1 = os.path.join(d, 'out'), os.path.join(d, 's1')
            ours = [os.path.join(out, 'app', 'obj', n + '.obj') for n in ('a', 'b', 'c')]
            for p in ours:
                obj(p, 1, b'same')
            obj(os.path.join(s1, 'app', 'obj', 'a.obj'), 2, b'same')       # the time stamp only: not a stand-in
            obj(os.path.join(s1, 'app', 'obj', 'b.obj'), 1, b'other')      # another form: stage 1 links it
            real = build.exact_objects
            build.exact_objects = lambda o: ours
            try:
                pairs = build.stage1_objects(out, s1)
                self.assertEqual([(os.path.basename(a), b) for a, b in pairs], [('b.obj', ours[1])])
                obj(os.path.join(s1, 'app', 'obj', 'b.obj'), 1, b'same')
                with self.assertRaises(SystemExit):
                    build.stage1_objects(out, s1)
            finally:
                build.exact_objects = real


class Stage1BySource(unittest.TestCase):
    def test_tree(self):
        with tempfile.TemporaryDirectory() as d:
            repo, tree = os.path.join(d, 'repo'), os.path.join(d, 'tree')
            out = os.path.join(repo, 'build')
            for root, text in ((repo, 'x'), (tree, 'x')):
                for n in ('a.cpp', 'b.cpp', 'c.cpp'):
                    os.makedirs(os.path.join(root, 'app', 'client'), exist_ok=True)
                    open(os.path.join(root, 'app', 'client', n), 'w').write(text)
                os.makedirs(os.path.join(root, 'tools', 'vc6'), exist_ok=True)
                open(os.path.join(root, 'tools', 'vc6', 'build.py'), 'w').write('')
            open(os.path.join(tree, 'app', 'client', 'b.cpp'), 'w').write('old')     # the stand-in's source
            ours = [os.path.join(out, 'app', 'obj', n + '.obj') for n in ('a', 'b', 'c')]
            for p in ours:
                obj(p, 1, b'same')
            for n in ('a', 'b', 'c'):                                  # a tree elsewhere: every object differs
                obj(os.path.join(tree, 'build', 'app', 'obj', n + '.obj'), 3, b'path-' + n.encode())
            saved = build.exact_objects, build.REPO, build.I.dest
            build.exact_objects = lambda o: ours
            build.REPO = repo
            build.I.dest = lambda lib: os.path.join(repo, lib)
            try:
                pairs = build.stage1_objects(out, tree)
                self.assertEqual([(os.path.basename(a), b) for a, b in pairs], [('b.obj', ours[1])])
                open(os.path.join(tree, 'app', 'client', 'x.h'), 'w').write('h')
                open(os.path.join(repo, 'app', 'client', 'x.h'), 'w').write('H')
                with self.assertRaises(SystemExit):                    # a header differs: refused
                    build.stage1_objects(out, tree)
            finally:
                build.exact_objects, build.REPO, build.I.dest = saved


class SlotRule(unittest.TestCase):
    def test_slot_of(self):
        # LINK 6.00's full incremental link, measured (binary.md 5.15 step 1): literal and plain .data slots
        for size, slot in ((4, 4), (9, 12), (12, 16), (13, 16), (19, 24), (20, 24), (31, 40), (33, 40), (39, 48),
                           (24, 28), (92, 112), (428, 516), (1024, 1228), (4012, 4816), (306, 368)):
            self.assertEqual(stage1data.slot_of(size), slot, size)

    def test_plan(self):
        # slots 0 and 2 at their starts; literal 1 (20 bytes) missed its slot: 0's 12 bytes, 1's at most 16
        rows = [(0, 9, 0x1000, 'block'), (1, 20, 0x2000, 'elsewhere'), (2, 5, 0x1020, 'block')]
        res, conflicts, chain = stage1data.plan(rows, 0x1028)
        self.assertEqual(conflicts, [])
        self.assertEqual([r[2] for r in res], [16, 16, 8])
        self.assertEqual([r[3] for r in res], [14, 14, 5])     # the longest literal of each slot


if __name__ == '__main__':
    unittest.main()
