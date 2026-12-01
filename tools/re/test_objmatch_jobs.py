"""objmatch's speed-ups give the same results as the plain run (TL3, 2026-11-30;
python -m unittest tools/re/test_objmatch_jobs.py).

match_objects(jobs=3) searches in worker processes and caches break_tie's verdicts and initialiser_targets' hit maps;
_match_objects (no cache) with jobs=1 is the plain serial run. Both must give the same results, call map included.
The objects are not tracked: the first OBJMATCH_JOBS_COUNT (default 80) of build/app/obj in the main tree (or
OBJMATCH_OBJS); none there skips the case.
"""
import os
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import objmatch  # noqa: E402

MAIN = os.path.normpath(os.path.join(REPO, '..', '..', '..')) if os.sep + '.work' + os.sep in REPO else REPO
OBJS = os.environ.get('OBJMATCH_OBJS', os.path.join(MAIN, 'build', 'app', 'obj'))
COUNT = int(os.environ.get('OBJMATCH_JOBS_COUNT', '80'))
APP_REGION = (0x401000, 0x8C1B50)


class KnownReads(unittest.TestCase):
    def test_records_reads(self):
        v = objmatch._KnownReads({'a': {1, 2}})
        self.assertTrue('a' in v)
        self.assertFalse('b' in v)
        self.assertEqual(v.get('c', set()), set())
        self.assertEqual(v['a'], {1, 2})
        self.assertEqual(v.seen, {'a': frozenset({1, 2}), 'b': None, 'c': None})


class SameResults(unittest.TestCase):
    def test_jobs_and_caches(self):
        if not os.path.isdir(OBJS):
            self.skipTest(f'no objects in {OBJS}')
        objs = sorted(os.path.join(OBJS, f) for f in os.listdir(OBJS) if f.lower().endswith('.obj'))[:COUNT]
        if len(objs) < 2 * objmatch.OBJECTS_PER_WORKER:
            self.skipTest('too few objects for two workers')
        img = objmatch.ClientImage(objmatch.DEFAULT_CLIENT)
        plain_called, fast_called = {}, {}
        plain = objmatch._match_objects(img, objs, APP_REGION, callers=True, called_out=plain_called)
        fast = objmatch.match_objects(img, objs, APP_REGION, callers=True, called_out=fast_called, jobs=3)
        self.assertEqual(len(plain), len(fast))
        for a, b in zip(plain, fast):
            self.assertEqual(a, b)
        self.assertEqual(plain_called, fast_called)


if __name__ == '__main__':
    unittest.main()
