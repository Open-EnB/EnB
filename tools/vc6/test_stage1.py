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


class Recompiled(unittest.TestCase):
    def test_older_stamp(self):
        with tempfile.TemporaryDirectory() as out:
            f = os.path.join(out, *build.EXACT_RECOMPILED[0].split('/'))
            self.assertEqual(build.recompiled_objects(out, []), [])             # not built: nothing to link twice
            obj(f, 7, b'body')
            [(older, ours)] = build.recompiled_objects(out, [])
            self.assertEqual(ours, f)
            self.assertEqual(open(older, 'rb').read(), b'\x4c\x01\x02\x00' + (6).to_bytes(4, 'little') + b'body')
            self.assertEqual(build.recompiled_objects(out, [('s1', f)]), [])    # a stand-in already replaces it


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


class AutoStage1(unittest.TestCase):
    """The automatic stage-1 tree's plan, contents, staleness and sync (a scratch repository; no compiler)."""
    def git(self, d, *args):
        import subprocess
        subprocess.run(['git', '-C', d, '-c', 'user.name=t', '-c', 'user.email=t@t', '-c', 'core.autocrlf=false']
                       + list(args), check=True, capture_output=True)

    def write(self, d, rel, text):
        p = os.path.join(d, rel)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'w', newline='\n').write(text)

    def test_plan_stale_sync(self):
        with tempfile.TemporaryDirectory() as d:
            repo, tree = os.path.join(d, 'r'), os.path.join(d, 's1')
            os.makedirs(repo)
            self.git(repo, 'init', '-q', '-b', 'main')
            self.git(repo, 'config', 'core.autocrlf', 'false')
            libdefs = ''.join(f'line {i}\n' for i in range(20))
            for rel, text in (('app/a.cpp', 'a\n'), ('app/b.cpp', 'b\n'), ('app/c.h', 'c\n'), ('tools/libdefs.py', libdefs)):
                self.write(repo, rel, text)
            self.git(repo, 'add', '.')
            self.git(repo, 'commit', '-q', '-m', 'base')
            self.git(repo, 'checkout', '-q', '-b', 'standins')
            self.write(repo, 'app/a.cpp', 'a stand-in\n')
            self.write(repo, 'tools/libdefs.py', libdefs.replace('line 10\n', 'line 10\nstage-1 line\n'))
            self.write(repo, 'docs/data/attempts.csv', 'a row\n')              # docs/: never part of the plan
            self.git(repo, 'add', '.')
            self.git(repo, 'commit', '-q', '-am', 'stand-ins')
            self.git(repo, 'checkout', '-q', 'main')
            self.write(repo, 'app/c.h', 'c changed\n')                       # a header change: ours, never stale
            self.write(repo, 'tools/libdefs.py', libdefs.replace('line 1\n', 'line one\n'))   # far from the hunk
            self.git(repo, 'commit', '-q', '-am', 'master moves')
            saved = build.REPO, build.STAGE1_REF
            build.REPO, build.STAGE1_REF = repo, 'standins'
            try:
                base, plan = build.stage1_plan()
                self.assertEqual(plan, [('app/a.cpp', 'file'), ('tools/libdefs.py', 'patch')])
                own, stale = build.stage1_contents(base, plan)
                self.assertEqual(stale, [])
                self.assertEqual(own['app/a.cpp'], b'a stand-in\n')
                self.assertIn(b'line one\n', own['tools/libdefs.py'])
                self.assertIn(b'line 10\nstage-1 line\n', own['tools/libdefs.py'])
                self.write(repo, 'app/b.cpp', 'b uncommitted\n')
                self.write(tree, 'app/gone.cpp', 'x\n')
                self.write(tree, 'build/app/obj/kept.obj', 'o')
                build.stage1_sync(tree, own)
                self.assertEqual(open(os.path.join(tree, 'app', 'a.cpp')).read(), 'a stand-in\n')
                self.assertEqual(open(os.path.join(tree, 'app', 'b.cpp')).read(), 'b uncommitted\n')
                self.assertEqual(open(os.path.join(tree, 'app', 'c.h')).read(), 'c changed\n')
                self.assertFalse(os.path.exists(os.path.join(tree, 'app', 'gone.cpp')))
                self.assertTrue(os.path.exists(os.path.join(tree, 'build', 'app', 'obj', 'kept.obj')))
                self.assertEqual(build.stage1_sync(tree, own), 0)               # nothing to write the second time
                # our tree edits a stand-in file, and the lines the patch touches: both stale
                self.write(repo, 'app/a.cpp', 'a edited\n')
                self.write(repo, 'tools/libdefs.py', libdefs.replace('line 11\n', 'line eleven\n'))
                self.assertEqual(build.stage1_contents(base, plan)[1], ['app/a.cpp', 'tools/libdefs.py'])
            finally:
                build.REPO, build.STAGE1_REF = saved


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


class CodeSizes(unittest.TestCase):
    SRC = ('// Only its .data sizes are the old object\'s (read from client.exe); its code is today\'s.\r\n'
           'int A::f() const;\r\n'
           'void A::g()\r\n{\r\n\tf();\r\n\th();\r\n}\r\n'
           'int A::f(int x)\r\n{\r\n\th();\r\n\treturn x;\r\n}\r\n')

    def test_pad_and_cut(self):
        with tempfile.TemporaryDirectory() as d:
            src, out = os.path.join(d, 'a.cpp'), os.path.join(d, 'b.cpp')
            open(src, 'w', newline='').write(self.SRC)
            stage1data.main_code([src, out, '--pad', 'A::f=3', '--cut', 'A::g|h();'])
            got = open(out, newline='').read()
            lines = got.split('\r\n')
            self.assertNotIn('\n', got.replace('\r\n', ''))             # CRLF kept
            self.assertEqual(len(lines), len(self.SRC.split('\r\n')) + 1)  # only the note line added
            self.assertIn('A::f=3', lines[1])
            body_g = lines[lines.index('void A::g()') + 2:lines.index('void A::g()') + 4]
            self.assertEqual(body_g, ['\tf();', ''])                   # cut to an empty line: no line moves
            self.assertEqual(lines[lines.index('int A::f(int x)') + 1], '{ __asm nop __asm nop __asm nop')

    def test_one_definition(self):
        with self.assertRaises(SystemExit):
            stage1data.function_body('void A::g()\n{\n}\nvoid A::g()\n{\n}\n', 'A::g')


if __name__ == '__main__':
    unittest.main()
