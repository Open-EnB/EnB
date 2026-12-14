"""thunknames/statesearch.py: the inverse of LINK's hash step, the state walk, and the meet-in-the-middle program on
made names (no client.exe needed; the C part only where cc exists)."""
import os
import random
import shutil
import subprocess
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, 'thunknames'))
import linklayout  # noqa: E402
import statesearch as S  # noqa: E402


class Hash(unittest.TestCase):
    def test_state_is_lhash(self):
        for name in ('?Get@?$DurationTemplateClass@$0FCGFMAA@@@QBEJXZ', '??1Foo@@UAE@XZ', '?x@@3HA'):
            self.assertEqual(S.st(0, name) % linklayout.LHASH_PRIME, linklayout.lhash(name))

    def test_finv(self):
        r = random.Random(1)
        for _ in range(5000):
            h = r.getrandbits(32)
            self.assertIn(h, S.finv((h + (h ^ (h >> 1))) & S.M32))

    def test_walk_back(self):
        # every start state the walk gives reaches the final state again; the true one is among them
        h0 = S.st(0, '?Clone')
        tail = '@?$KVTemplatePairClass@M@@UBEPAVKVPairClass@@XZ'
        final = S.st(h0, tail)
        states = [final]
        for c in reversed(tail.encode()):
            states = [p for h in states for p in S.finv((h - ((c << 18) & S.M32) - c) & S.M32)]
        self.assertIn(h0, states)
        self.assertTrue(all(S.st(h, tail) == final for h in states))


@unittest.skipUnless(shutil.which('cc'), 'needs a C compiler')
class Meet(unittest.TestCase):
    def test_finds_the_name(self):
        d = tempfile.mkdtemp()
        words = os.path.join(d, 'w.txt')
        open(words, 'w').write('\n'.join(['Pair', 'KV', 'Template', 'Class', 'Value', 'Item', 'Delta']) + '\n')
        targets = os.path.join(d, 't.txt')
        open(targets, 'w').write('%08x\n' % S.st(S.st(0, '??1?$'), 'KVTemplatePairClass'))
        exe = os.path.join(d, 'meet')
        subprocess.run(['cc', '-O2', '-o', exe, os.path.join(HERE, 'thunknames', 'statesearch_meet.c'), '-lpthread'],
                       check=True)
        out = subprocess.run([exe, '??1?$', '3', '1', words, targets], capture_output=True, text=True,
                             env=dict(os.environ, THREADS='2')).stdout.split()
        self.assertIn('KVTemplatePairClass', out)


if __name__ == '__main__':
    unittest.main()
