"""Tests for vc6.send_temp (no VM): the local temporary file is gone after the copy, also when the copy fails.

    python -m unittest discover -s tools/vc6 -p "test_vc6_temp.py"
"""
import os
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import vc6  # noqa: E402


class SendTemp(unittest.TestCase):
    def send(self, scp):
        with tempfile.TemporaryDirectory() as d, mock.patch.object(vc6, '_temp_dir', lambda: d), \
                mock.patch.object(vc6, 'remote', lambda p: 'vm:' + p), mock.patch.object(vc6, 'scp', scp):
            try:
                vc6.send_temp('x.tar', b'a\r\n\x00', 'dst')
            finally:
                self.assertEqual(os.listdir(d), [])

    def test_sent_then_removed(self):
        seen = []

        def scp(src, dst):
            with open(src, 'rb') as f:
                seen.append((f.read(), dst))
        self.send(scp)
        self.assertEqual(seen, [(b'a\r\n\x00', 'vm:dst')])

    def test_removed_when_the_copy_fails(self):
        def scp(src, dst):
            raise SystemExit('scp failed')
        with self.assertRaises(SystemExit):
            self.send(scp)


if __name__ == '__main__':
    unittest.main()
