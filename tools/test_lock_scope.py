"""Tests for the narrowed importer lock (TL2, 2026-11-30; tools/vc6/vc6lock.py's scopes, vc6.vm_lock, verify's app
split, wt.land's tree locks):

  - a run in the main tree, or in a worktree without its own VMs, takes the global lock; a worktree on leased VMs
    (or a VM-free run there: report.py) takes only its tree's lock; ENB_LOCK_SCOPE=global forces the global one
  - hold_lock takes the lock lock_scope names and stays re-entrant
  - vc6.vm_lock excludes a second process (and a second thread) from one VM, and is re-entrant per thread
  - verify.split_paths keeps every path once, in order, in balanced chunks
  - wt.hold_tree_locks skips the main tree and takes each linked holder's tree lock

    python -m unittest tools.test_lock_scope
"""
import os
import subprocess
import sys
import tempfile
import threading
import time
import unittest
from unittest import mock

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, 'vc6'))
import lockq  # noqa: E402
import vc6  # noqa: E402
import vc6lock  # noqa: E402


class Scope(unittest.TestCase):
    def scope(self, linked, env, vms=True):
        clean = {k: v for k, v in os.environ.items()
                 if k not in ('ENB_VC6_HOSTS', 'ENB_VC6_HOST', 'ENB_VC6_LOCAL', 'ENB_LOCK_SCOPE')}
        clean.update(env)
        with mock.patch.dict(os.environ, clean, clear=True), \
                mock.patch.object(vc6lock, 'linked_worktree', lambda repo=None: linked):
            return vc6lock.lock_scope(vms, repo='X')[0]

    def test_main_tree_is_global(self):
        self.assertEqual(self.scope(False, {'ENB_VC6_HOSTS': 'u@1.2.3.4'}), 'global')
        self.assertEqual(self.scope(False, {}, vms=False), 'global')

    def test_worktree_on_own_vms_is_tree(self):
        self.assertEqual(self.scope(True, {'ENB_VC6_HOSTS': 'u@1.2.3.4'}), 'tree')
        self.assertEqual(self.scope(True, {'ENB_VC6_HOST': 'u@1.2.3.4'}), 'tree')
        self.assertEqual(self.scope(True, {'ENB_VC6_LOCAL': '1'}), 'tree')

    def test_worktree_on_shared_vms_is_global(self):
        self.assertEqual(self.scope(True, {}), 'global')
        self.assertEqual(self.scope(True, {'ENB_VC6_HOSTS': ' '}), 'global')

    def test_worktree_without_vms_is_tree(self):
        self.assertEqual(self.scope(True, {}, vms=False), 'tree')

    def test_forced_global(self):
        self.assertEqual(self.scope(True, {'ENB_VC6_HOSTS': 'u@1.2.3.4', 'ENB_LOCK_SCOPE': 'global'}), 'global')

    def test_tree_lock_outside_junctioned_locks(self):
        p = vc6lock.tree_lock(os.path.join('C:\\', 'wt', 'A'))
        self.assertEqual(p, os.path.join('C:\\', 'wt', 'A', '.work', 'treelock', 'importer.lock'))
        self.assertNotIn(os.sep + 'locks' + os.sep, p)

    def test_linked_worktree_of_this_checkout(self):
        repo = os.path.dirname(HERE)
        gd, cd = [subprocess.run(['git', 'rev-parse', '--path-format=absolute', a], cwd=repo, capture_output=True,
                                 text=True).stdout.strip() for a in ('--git-dir', '--git-common-dir')]
        self.assertEqual(vc6lock.linked_worktree(repo), os.path.normcase(gd) != os.path.normcase(cd))


class HoldLock(unittest.TestCase):
    def test_takes_the_scoped_lock_once(self):
        taken = []
        with mock.patch.object(vc6lock, 'lock_scope', lambda vms=True: ('tree', 'T.lock')), \
                mock.patch.object(vc6lock.lockq, 'acquire', lambda lock, me, wait, stale=None: taken.append(lock) or True), \
                mock.patch.object(vc6lock.lockq, 'release', lambda lock: taken.append('release ' + lock)), \
                mock.patch.object(vc6lock, '_lock_held', None), \
                mock.patch('atexit.register', lambda f: None):
            vc6lock.hold_lock(1)
            vc6lock.hold_lock(1, vms=False)         # re-entrant: no second acquire, no upgrade
            self.assertEqual(vc6lock._lock_held, 'T.lock')
            vc6lock.release_lock()
            self.assertIsNone(vc6lock._lock_held)
        self.assertEqual(taken, ['T.lock', 'release T.lock'])


HOLDER = r'''
import os, sys, time
sys.path.insert(0, sys.argv[1])
import vc6
with vc6.vm_lock('u@9.9.9.9'):
    open(sys.argv[2], 'w').close()
    time.sleep(float(sys.argv[3]))
'''


class VmLock(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp()
        p = mock.patch.dict(os.environ, {'TEMP': self.tmp})
        p.start()
        self.addCleanup(p.stop)

    def try_lock(self, host='u@9.9.9.9'):
        """True when another handle (as a second process would) can lock host's VM now."""
        path = os.path.join(vc6._vm_lock_dir(), host.split('@')[-1] + '.lock')
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, 'a+b') as f:
            ok = vc6._try_lock(f, vc6.vm_lock.OFFSET)
            if ok:
                vc6._unlock(f, vc6.vm_lock.OFFSET)
            return ok

    @unittest.skipIf(vc6.LOCAL, 'local mode takes no VM lock')
    def test_excludes_another_process_and_frees_on_exit(self):
        flag = os.path.join(self.tmp, 'in')
        p = subprocess.Popen([sys.executable, '-c', HOLDER, os.path.join(HERE, 'vc6'), flag, '3'],
                             env=dict(os.environ))
        try:
            t0 = time.time()
            while not os.path.exists(flag) and time.time() - t0 < 20:
                time.sleep(0.05)
            self.assertTrue(os.path.exists(flag))
            self.assertFalse(self.try_lock())
            self.assertTrue(self.try_lock('u@9.9.9.8'))        # another VM is free
        finally:
            p.wait(30)
        self.assertTrue(self.try_lock())

    def test_freed_when_the_holder_is_killed(self):
        flag = os.path.join(self.tmp, 'in')
        p = subprocess.Popen([sys.executable, '-c', HOLDER, os.path.join(HERE, 'vc6'), flag, '60'],
                             env=dict(os.environ))
        t0 = time.time()
        while not os.path.exists(flag) and time.time() - t0 < 20:
            time.sleep(0.05)
        self.assertFalse(self.try_lock())
        p.kill()
        p.wait(30)
        self.assertTrue(self.try_lock())

    def test_reentrant_in_a_thread_exclusive_across_threads(self):
        order = []
        with vc6.vm_lock('u@9.9.9.9'):
            with vc6.vm_lock('u@9.9.9.9'):           # same thread: no wait
                order.append('inner')

            def other():
                with vc6.vm_lock('u@9.9.9.9'):
                    order.append('other')
            t = threading.Thread(target=other)
            t.start()
            time.sleep(1.0)
            order.append('outer done')
        t.join(10)
        self.assertEqual(order, ['inner', 'outer done', 'other'])
        self.assertTrue(self.try_lock())


class Split(unittest.TestCase):
    def test_every_path_once_in_order_balanced(self):
        d = tempfile.mkdtemp()
        paths = []
        for i, size in enumerate([900, 100, 500, 500, 300, 700, 50, 50]):
            p = os.path.join(d, f'f{i}.cpp')
            with open(p, 'w') as f:
                f.write('x' * size)
            paths.append(p)
        import verify
        chunks = verify.split_paths(paths, 3)
        self.assertEqual(sorted(sum(chunks, [])), sorted(paths))
        for c in chunks:
            self.assertEqual(c, [p for p in paths if p in c])
        loads = [sum(os.path.getsize(p) for p in c) for c in chunks]
        self.assertLessEqual(max(loads) - min(loads), 900)
        self.assertEqual(verify.split_paths(paths[:2], 4), [[paths[0]], [paths[1]]])


class LandTreeLocks(unittest.TestCase):
    def test_skips_main_takes_linked(self):
        import wt
        taken = []
        with mock.patch.object(wt.lockq, 'acquire', lambda lock, me, wait, log=None: taken.append(lock) or True):
            got = wt.hold_tree_locks([wt.ROOT, os.path.join(wt.WTDIR, 'A')], 1)
        self.assertEqual(got, [lockq.tree_lock(os.path.join(wt.WTDIR, 'A'))])
        self.assertEqual(taken, got)


if __name__ == '__main__':
    unittest.main()
