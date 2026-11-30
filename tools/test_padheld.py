"""Tests for D279 (2026-11-21): pairs_cmp.py's pad-held class.

  A lost pair that docs/data/pad-held.json lists (exact only inside a window of its file's VC6 symbol pad) is
  reported under `pad_held`, not under `lost` / `lost_outright`: no landing sweeps or sets a pad, the handoff does.
  Any other lost pair of the same file is still a loss. The committed list parses (since D279's revision
  it is tools/vc6/residue.py's measurement); pairs_cmp prints its measuring commit and warns when it is stale.

    python -m unittest discover -s tools -p "test_*.py"

Standard library only.
"""
import os
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, 'vc6'))
import pairs_cmp  # noqa: E402


def led(files):
    return {'app': {'files': {f: {'in_tree': list(a)} for f, a in files.items()}}}


class PadHeld(unittest.TestCase):
    HELD = {('app', 'sclient', 0x758210), ('app', 'co', 0x6FB1E0)}

    def cmp(self, before, after):
        return pairs_cmp.compare(led(before), led(after), corrections=[], pad_held=self.HELD)

    def test_listed_pair_is_no_loss(self):
        r = self.cmp({'sclient': ['0x758210', '0x7405E0']}, {'sclient': ['0x7405E0']})
        self.assertEqual(r['pad_held'], [('app', 'sclient', '0x758210')])
        self.assertEqual(r['lost'], [])
        self.assertEqual(r['lost_outright'], [])

    def test_other_pair_of_the_file_is_still_lost(self):
        r = self.cmp({'sclient': ['0x758210', '0x7405E0']}, {'sclient': []})
        self.assertEqual(r['pad_held'], [('app', 'sclient', '0x758210')])
        self.assertEqual(r['lost_outright'], ['0x7405E0'])

    def test_same_address_in_an_unlisted_file_is_lost(self):
        r = self.cmp({'other': ['0x758210']}, {'other': []})
        self.assertEqual(r['pad_held'], [])
        self.assertEqual(r['lost_outright'], ['0x758210'])

    def test_extension_is_ignored(self):
        held, rest = pairs_cmp.split_pad_held([('app', 'co.cpp', '0x6FB1E0'), ('app', 'co.cpp', '0x6F5F60')], self.HELD)
        self.assertEqual((held, rest), ([('app', 'co.cpp', '0x6FB1E0')], [('app', 'co.cpp', '0x6F5F60')]))

    def test_committed_list(self):
        # the list parses; since D279's revision it is residue.py's measurement: each pair exact at some of the
        # 64 key shifts and not at all of them (an older hand list has no `measured` record)
        import json
        ph = pairs_cmp.load_pad_held()
        self.assertTrue(ph)
        data = json.load(open(pairs_cmp.PAD_HELD, encoding='utf-8'))
        if data.get('measured'):
            for e in data['pairs']:
                if 'exact_shifts' in e:
                    self.assertTrue(0 < len(e['exact_shifts']) < 64, e)

    def test_status_line(self):
        # pairs_cmp prints the measuring commit, warns when stale or not an ancestor, never fails
        import json
        import subprocess
        import tempfile
        root = pairs_cmp.ROOT
        head = subprocess.run(['git', 'rev-parse', 'HEAD'], cwd=root, capture_output=True, text=True).stdout.strip()
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, 'pad-held.json')
            json.dump({'note': '', 'pairs': []}, open(p, 'w'))
            self.assertIn('hand-maintained', pairs_cmp.pad_held_status(p))
            json.dump({'note': '', 'measured': {'commit': head, 'paths': ['app'], 'date': 'd'}, 'pairs': []}, open(p, 'w'))
            line = pairs_cmp.pad_held_status(p)
            self.assertTrue(line.startswith('pad-held.json measured at ' + head[:10]), line)
            self.assertIn(' 0 commits', line)
            json.dump({'note': '', 'measured': {'commit': '0' * 40, 'paths': ['app']}, 'pairs': []}, open(p, 'w'))
            self.assertTrue(pairs_cmp.pad_held_status(p).startswith('WARNING'))
            parent = subprocess.run(['git', 'rev-list', '-n', '1', 'HEAD~30', '--', 'app'], cwd=root,
                                    capture_output=True, text=True).stdout.strip()
            if parent:
                json.dump({'note': '', 'measured': {'commit': parent, 'paths': ['app']}, 'pairs': []}, open(p, 'w'))
                self.assertTrue(pairs_cmp.pad_held_status(p, stale=0).startswith('WARNING'))
            self.assertIn('missing', pairs_cmp.pad_held_status(os.path.join(d, 'none.json')))


if __name__ == '__main__':
    unittest.main()
