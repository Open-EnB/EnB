"""Tests for tools/vc6/wt.py's bring-over preflight (TL1, run 2026-11-30): the refusals decidable without compiling,
found before the importer lock or a VM lease, one line per branch naming who acts next.

    python -m unittest tools.test_wt_preflight

Standard library and git only (temporary repositories, as test_wt_git.py); no VMs, no verify.
"""
import argparse
import io
import os
import sys
import unittest
from contextlib import redirect_stdout

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, 'vc6'))

import wt  # noqa: E402
from test_wt_git import GitRepo, commit, run, write  # noqa: E402

# a stand-in for tools/re/declcensus.py: exit 1 when a changed line holds UNTAGGED (the real rule is declcensus's)
CENSUS = '''import subprocess, sys
d = subprocess.run(['git', 'diff', '-U0', sys.argv[2]], capture_output=True, text=True).stdout
n = sum(1 for l in d.splitlines() if l.startswith('+') and 'UNTAGGED' in l)
print('%d untagged declarations on changed lines of 1 files (since %s)' % (n, sys.argv[2]))
sys.exit(1 if n else 0)
'''


def args(*names, **kw):
    d = dict(names=list(names), batch_name=None, target='run/x', lib=[], pool=1, trailer=None, dry=False,
             picks_only=False, resume=False, keep=False, lock_wait=1, preflight_only=True, skip_naming=[], skip_budget=[])
    d.update(kw)
    return argparse.Namespace(**d)


class Preflight(GitRepo):
    def setUp(self):
        super().setUp()
        write(self.root, 'tools/re/declcensus.py', CENSUS)
        run(self.root, 'add', '-A')
        run(self.root, 'commit', '-q', '-m', 'census')
        self.base = run(self.root, 'rev-parse', 'HEAD')
        old = wt.ledger.load
        wt.ledger.load = lambda *a, **k: {}
        self.addCleanup(setattr, wt.ledger, 'load', old)

    def go(self, *names, **kw):
        """(stdout, the exit message or None)."""
        with redirect_stdout(io.StringIO()) as out:
            try:
                wt.cmd_bring_over(args(*names, **kw))
                why = None
            except SystemExit as e:
                why = str(e.code)
        return out.getvalue(), why

    def test_clean_branch_passes_and_target_untouched(self):
        p = self.worktree('A')
        commit(p, 'a', **{'a_dot_txt': 'a\n'})
        out, why = self.go('A')
        self.assertIsNone(why)
        self.assertIn('preflight A: ok (1 commit(s) pick cleanly onto run/x)', out)
        self.assertEqual(run(self.root, 'rev-parse', 'run/x'), self.base)
        self.assertNotIn('.pf', run(self.root, 'worktree', 'list'))             # the scratch is gone

    def test_naming_refused_builder_acts(self):
        p = self.worktree('A')
        commit(p, 'a', **{'a_dot_txt': 'int UNTAGGED;\n'})
        out, why = self.go('A')
        self.assertIn('preflight A: REFUSED, builder acts: naming: 1 untagged', why)
        self.assertIn('no lock taken', why)
        out, why = self.go('A', skip_naming=['A'])
        self.assertIsNone(why)

    def test_budget_device_gate(self):
        """D302: a dead read added (or re-counted up) refuses the branch; a mark, a NAME tag, moved lines and a cut
        pass; --skip-budget waives it. The real budgetdev.py check (the lander's copy) on the temporary repo."""
        src = 'void A::f()\n{\n\tGo(); List.size(); List.size();\n}\n'
        self.base = commit(self.root, 'app', **{'app__a_dot_cpp': src})
        p = self.worktree('A')
        commit(p, 'a', **{'app__a_dot_cpp': src.replace('Go();', 'Go(); Name.c_str();')})
        out, why = self.go('A')
        self.assertIn('preflight A: REFUSED, builder acts: budget devices (D302): check', why)
        self.assertIn('1 dead-code devices added', why)
        out, why = self.go('A', skip_budget=['A'])
        self.assertIsNone(why)
        self.assertIn('budget-device check skipped', out)
        p = self.worktree('B')
        commit(p, 'b', **{'app__a_dot_cpp': '// a new comment line\n\n' + src.replace(
            'List.size(); List.size();', 'List.size();\t// device (D302): dead-read, holds 0x401000  // NAME 1 x')})
        out, why = self.go('B')
        self.assertIsNone(why, out)

    def test_conflict_with_target_builder_acts(self):
        p = self.worktree('A')
        commit(p, 'a', **{'src_dot_txt': 's1\nmine\ns3\n'})
        commit(self.root, 'run', **{'src_dot_txt': 's1\ntheirs\ns3\n'})
        out, why = self.go('A')
        self.assertIn('preflight A: REFUSED, builder acts: cherry-pick of', why)
        self.assertIn('conflicts in src.txt', why)
        self.assertIn('wt.py rebase A --onto run/x', why)

    def test_generated_conflict_is_no_refusal(self):
        p = self.worktree('A')
        commit(p, 'a', **{'docs/imports_dot_md': 'B\n'})
        commit(self.root, 'run', **{'docs/imports_dot_md': 'C\n'})
        out, why = self.go('A')
        self.assertIsNone(why)

    def test_batch_conflict_between_branches_coordinator_acts(self):
        a = self.worktree('A')
        commit(a, 'a', **{'src_dot_txt': 's1\nA\ns3\n'})
        b = self.worktree('B')
        commit(b, 'b', **{'src_dot_txt': 's1\nB\ns3\n'})
        c = self.worktree('C')
        commit(c, 'c', **{'c_dot_txt': 'c\n'})
        out, why = self.go('A', 'B', 'C')
        self.assertIn('preflight A: ok', out)
        self.assertIn('preflight C: ok', out)
        self.assertIn('preflight B: REFUSED, coordinator acts: conflicts with an earlier branch of this batch', why)
        self.assertNotIn('preflight A: REFUSED', why)

    def test_merge_commit_refused(self):
        p = self.worktree('A')
        commit(p, 'a', **{'a_dot_txt': 'a\n'})
        run(p, 'checkout', '-q', '-b', 'side', self.base)
        commit(p, 'side', **{'s_dot_txt': 's\n'})
        run(p, 'checkout', '-q', 'wt/A')
        run(p, 'merge', '-q', '--no-edit', 'side')
        out, why = self.go('A')
        self.assertIn('preflight A: REFUSED, builder acts:', why)
        self.assertIn('merge commits', why)

    def test_dirty_builder_worktree_refused(self):
        p = self.worktree('A')
        commit(p, 'a', **{'a_dot_txt': 'a\n'})
        write(p, 'src.txt', 'dirty\n')
        out, why = self.go('A')
        self.assertIn('preflight A: REFUSED, builder acts:', why)
        self.assertIn('uncommitted changes', why)

    def test_main_tree_hunk_conflict_coordinator_acts(self):
        p = self.worktree('A')
        commit(p, 'a', **{'src_dot_txt': 's1\nmine\ns3\n'})
        write(self.root, 'src.txt', 's1\nuncommitted\ns3\n')               # the target's checked-out copy
        out, why = self.go('A')
        self.assertIn('preflight run/x: REFUSED, coordinator acts: src.txt', why)
        out, why = self.go('A', batch_name='N')                             # batch: a dirty target
        self.assertIn('run/x is dirty', why)

    def test_record_loss_coordinator_acts(self):
        p = self.worktree('A')
        tip = commit(p, 'a', **{'a_dot_txt': 'a\n'})
        led = {self.base: 'held', tip: 'lost'}
        wt.ledger.load = lambda src=None, repo=None: {'state': led.get(src, 'lost')}
        real = wt.pairs_cmp.compare
        wt.pairs_cmp.compare = lambda b, a, c: dict(lost_outright=['0x401000'] if a['state'] == 'lost' else [])
        self.addCleanup(setattr, wt.pairs_cmp, 'compare', real)
        real_gate = wt.standin_gate
        wt.standin_gate = lambda *a: None
        self.addCleanup(setattr, wt, 'standin_gate', real_gate)
        out, why = self.go('A')
        self.assertIn('preflight A: REFUSED, coordinator acts: its committed ledger record loses 1', why)
        self.assertIn('0x401000', why)


if __name__ == '__main__':
    unittest.main()
