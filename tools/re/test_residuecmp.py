"""Tests for tools/re/residuecmp.py (two imageresidue.py --tsv files compared). No image, no VM."""
import contextlib
import io
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import residuecmp  # noqa: E402

HEAD = 'residue\tsize\taddress\taddress_operand_bytes\tname\n'


class ResidueCmp(unittest.TestCase):
    def setUp(self):
        self.dir = tempfile.TemporaryDirectory()
        self.addCleanup(self.dir.cleanup)

    def tsv(self, name, *rows):
        p = os.path.join(self.dir.name, name)
        with open(p, 'w', encoding='utf-8', newline='\n') as f:
            f.write(HEAD + ''.join('\t'.join(map(str, r)) + '\n' for r in rows))
        return p

    def test_both_ways_and_equal_left_out(self):
        a = residuecmp.read(self.tsv('a', (10, 50, '0x401000', 0, 'same'), (9, 50, '0x402000', 0, 'fixed'),
                                     (3, 50, '0x403000', 0, 'grew')))
        b = residuecmp.read(self.tsv('b', (10, 50, '0x401000', 4, 'same'), (5, 50, '0x403000', 0, 'grew'),
                                     (40, 50, '0x404000', 0, 'new "quoted')))
        worse, better = residuecmp.compare(a, b)
        self.assertEqual(worse, [(0x404000, 0, 40, 'new "quoted'), (0x403000, 3, 5, 'grew')])   # largest first
        self.assertEqual(better, [(0x402000, 9, 0, 'fixed')])
        self.assertEqual(residuecmp.total(a), (3, 22))
        self.assertEqual(residuecmp.line('WORSE', worse[1]), 'WORSE  0x403000 3 -> 5  grew')

    def test_command_reports_and_never_fails(self):
        a = self.tsv('a', (1, 50, '0x401000', 0, 'x'))
        b = self.tsv('b', (2, 50, '0x401000', 0, 'x'), (1, 9, '0x402000', 0, 'y'))
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(residuecmp.main([a, b, '--top', '1']), 0)
        self.assertEqual(out.getvalue().splitlines(), [
            'WORSE  0x401000 1 -> 2  x', 'WORSE  ... 1 more',
            '2 worse, 0 better; residue 1 bytes in 1 functions -> 3 in 2'])


if __name__ == '__main__':
    unittest.main()
