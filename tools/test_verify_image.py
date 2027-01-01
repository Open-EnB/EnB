"""Tests for tools/vc6/verify_image.py: the exact image's report in vc6-verify never fails and never judges, its
cache key, and what the stage-1 branch may bring onto the host. No VMs, no network."""
import contextlib
import io
import json
import os
import sys
import tempfile
import unittest
from unittest import mock

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, 'vc6'))
import verify_image as V  # noqa: E402
import verify_pr  # noqa: E402
import vc6  # noqa: E402

PATCH = """diff --git a/tools/vc6/libdefs.py b/tools/vc6/libdefs.py
--- a/tools/vc6/libdefs.py
+++ b/tools/vc6/libdefs.py
@@ -1,2 +1,4 @@
 APP_YX_EXTRA = (
+    # main.cpp in stage 1 only
+    'app/main/main.cpp',
 )
"""
RES = {'base_equal': 100, 'head_equal': 98, 'bytes': 110, 'worse': [(0x401000, 0, 2, 'f')], 'better': [],
       'base_residue': (1, 2), 'head_residue': (2, 4), 'base_stale': [], 'head_stale': [], 'base_cached': True}


class Stage1Branch(unittest.TestCase):
    """Nothing of build/2004-02-05 may run on the host: it is not master."""

    def test_source_names_pass(self):
        self.assertIsNone(V.stage1_problem(['app/main/main.cpp', V.LIBDEFS], PATCH))

    def test_code_is_refused(self):
        for bad in ("+import os", "+    'a.cpp', __import__('os').system('x'),", "+++ x = 1", "-    'app/a.cpp',",
                    "+    'a.cpp' + f(),"):
            self.assertIn('more than added source names',
                          V.stage1_problem([V.LIBDEFS], PATCH + bad + '\n') or '', bad)

    def test_other_files_are_refused(self):
        for p in ('tools/vc6/build.py', 'tools/x.cpp', '.github/workflows/checks.yml', 'app/gen.py', '.gitattributes'):
            self.assertIn(p, V.stage1_problem([p], PATCH) or '', p)


class Key(unittest.TestCase):
    TREE = ['040000 tree a1\tapp', '040000 tree d1\tdocs', '040000 tree t1\ttools', '100644 blob r1\tREADME.md']

    def test_documents_do_not_count_and_sources_do(self):
        k = V.key_of(self.TREE, ['tools/vc6 v1', 's1'])
        docs = [l.replace('d1', 'd2').replace('r1', 'r2') for l in self.TREE]
        self.assertEqual(V.key_of(docs, ['tools/vc6 v1', 's1']), k)
        self.assertNotEqual(V.key_of([l.replace('a1', 'a2') for l in self.TREE], ['tools/vc6 v1', 's1']), k)
        self.assertNotEqual(V.key_of(self.TREE, ['tools/vc6 v2', 's1']), k)
        self.assertNotEqual(V.key_of(self.TREE, ['tools/vc6 v1', 's2']), k)


class Cache(unittest.TestCase):
    def test_store_find_prune(self):
        with tempfile.TemporaryDirectory() as d, mock.patch.object(V, 'CACHE', os.path.join(d, 'image')), \
                mock.patch.object(V, 'KEEP', 2):
            exe = os.path.join(d, 'client-exact.exe')
            for p in (exe, os.path.join(d, 'client-exact.map')):
                open(p, 'w').close()
            self.assertIsNone(V.cached('k1'))
            for i, k in enumerate(('k1', 'k2', 'k3')):
                os.utime(V.store(k, exe, {'commit': k}), (1000 + i, 1000 + i))
            self.assertIsNone(V.cached('k1'))
            self.assertTrue(V.cached('k2') and V.cached('k3'))
            self.assertEqual(sorted(os.listdir(V.CACHE)), ['k2', 'k3'])


class LinkNotes(unittest.TestCase):
    def test_stale_names_the_files(self):
        t = ('client-exact: our tree changed 2 stand-in file(s) since the merge base abc with 0123: app/a.cpp, '
             'app/b.cpp; the stand-in on build/2004-02-05 needs updating (the change carried into it) -- linked '
             'anyway (--allow-stale)\n')
        self.assertEqual(V.link_notes(t), (['app/a.cpp', 'app/b.cpp'], []))
        self.assertEqual(V.link_notes('client-exact: two-stage link, stage 2 incremental'), ([], []))

    def test_an_incomparable_link_is_said(self):
        self.assertEqual(len(V.link_notes('linked in the VM with the installed LINK.EXE (x)\nstage 2 a FULL link')[1]), 2)


class Tree(unittest.TestCase):
    def test_the_verify_worktrees_are_named_through_the_junction(self):
        """One commit, one image (tools/vc6/README.md): cl sees the same path length for the head's and the base's tree."""
        for name in ('pr1.vf', 'pr12345.base'):
            tree = vc6.ROOT + r'\EnB\.work\wt' + '\\' + name
            with mock.patch.object(vc6, '_tree', lambda t=tree: t):
                self.assertEqual(vc6.tree_named(f'/I "{tree}\\app" "{tree}"'),
                                 f'/I "{vc6.TREE_ALIAS}\\app" "{vc6.TREE_ALIAS}"')
        self.assertEqual(len(vc6.TREE_ALIAS), len(vc6.TREE_MAIN))


class NeverFails(unittest.TestCase):
    def step(self, run):
        s = V.Step('vf', 'base', 1)
        s._run = run
        return s

    def test_every_failure_is_a_line(self):
        def boom(e):
            def run():
                raise e
            return run
        for e in (V.Skip('no stand-ins'), RuntimeError('x'), SystemExit('wt: git failed'), KeyError('k')):
            res = self.step(boom(e)).start().result()
            self.assertIn('no comparison', V.text(res)[0])

    def test_timeout(self):
        s = V.Step('vf', 'base', 1)
        s._run = lambda: s._wait(lambda: False)
        s.end = 0
        self.assertIn('not finished', s.start().result()['skipped'])

    def test_cancel_stops_a_waiting_step(self):
        s = V.Step('vf', 'base', 1)
        s._run = lambda: s._wait(lambda: False)
        s.start().cancel()
        self.assertFalse(s.thread.is_alive())

    def test_figures_take_imagediffs_exit_1_but_not_a_crash(self):
        # imagediff.py exits 1 whenever the images differ, which is every run until the project is finished
        s = V.Step('vf', 'base', 1)
        with tempfile.TemporaryDirectory() as d:
            with open(os.path.join(d, 'meta.json'), 'w', encoding='utf-8') as f:
                json.dump({'stale': []}, f)
            fake = os.path.join(d, 'tools', 're')
            os.makedirs(fake)
            with open(os.path.join(fake, 'imageresidue.py'), 'w', encoding='utf-8') as f:
                f.write("import sys\nopen(sys.argv[4], 'w').write('residue\\taddress\\tname\\n3\\t0x401000\\tf\\n')\n")
            with mock.patch.object(V, 'SELF', d):
                for body, ok in (("import sys, os\nopen(os.path.join(sys.argv[4], 'summary.json'), 'w').write("
                                  "'{\"nothunk\": {\"equal_bytes\": 5}}')\nsys.exit(1)\n", True),
                                 ("raise ValueError('crashed')\n", False)):     # a stale summary.json lies there
                    with open(os.path.join(fake, 'imagediff.py'), 'w', encoding='utf-8') as f:
                        f.write(body)
                    if ok:
                        self.assertEqual(s._figures(d, 'head')[:2], ({'equal_bytes': 5}, {0x401000: (3, 'f')}))
                    else:
                        self.assertRaises(V.Skip, s._figures, d, 'head')

    def test_the_verdict_stays(self):
        pr = {'number': 1, 'head': 'h' * 40, 'author': 'x'}
        base = {'verdict': 'success', 'summary': '+0 pairs, 0 lost', 'merge': 'm' * 40, 'base': 'b' * 40, 'when': 'now'}
        with tempfile.TemporaryDirectory() as d, mock.patch.object(verify_pr, 'OUT', d), \
                contextlib.redirect_stdout(io.StringIO()):
            for result, gh in ((lambda: RES, lambda *a: ''),
                               (lambda: RES, mock.Mock(side_effect=SystemExit('gh is down'))),
                               (mock.Mock(side_effect=RuntimeError('x')), lambda *a: '')):
                res = dict(base)
                with mock.patch.object(verify_pr, 'gh', gh):
                    verify_pr.add_image(mock.Mock(result=result), 'o/r', pr, res, 'pr1', 7)
                self.assertEqual((res['verdict'], res['summary']), ('success', '+0 pairs, 0 lost'))
            with open(os.path.join(d, 'pr1.json'), encoding='utf-8') as f:
                self.assertEqual(json.load(f)['image']['head_equal'], 98)


class Text(unittest.TestCase):
    def test_figures(self):
        t = '\n'.join(V.text(RES))
        self.assertIn('no-thunk 100 -> 98 of 110 bytes equal (-2; 10 -> 12 left). Functions: 0 better, 1 worse;', t)
        self.assertIn('WORSE  0x401000 0 -> 2  f', t)
        self.assertNotIn('allow-stale', t)

    def test_stale_is_said(self):
        self.assertIn('Linked with `--allow-stale`: `app/a.cpp`', '\n'.join(V.text(dict(RES, head_stale=['app/a.cpp']))))
        self.assertIn('unchanged', V.text({'same': True})[0])


if __name__ == '__main__':
    unittest.main()
