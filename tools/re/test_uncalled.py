"""uncalled.py's pieces: python -m unittest tools.re.test_uncalled (or run this file). No VM; the control test
needs client.exe and is skipped without it."""
import os
import struct
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import uncalled as U  # noqa: E402
import zerocaller as Z  # noqa: E402


def tokens(rows):
    return [t for t in (Z.token(*r) for r in rows) if t]


BODY = [('mov', 'eax, dword ptr [ecx + 0x40]'), ('test', 'eax, eax'), ('je', '0x401100'),
        ('mov', 'byte ptr [ecx + 0x7c], 1'), ('call', '0x402000'), ('ret', '')]
FILLER = [('mov', 'ebx, dword ptr [esi + %d]' % (0x100 + 4 * i)) for i in range(20)]


class Uncalled(unittest.TestCase):
    def test_parse_reloc(self):
        # one block: page 0x1000, a HIGHLOW at +0x10, an ABSOLUTE pad entry, a HIGHLOW at +0xFFC
        block = struct.pack('<II', 0x1000, 8 + 2 * 3) + struct.pack('<HHH', 0x3010, 0x0000, 0x3FFC)
        block2 = struct.pack('<II', 0x5000, 10) + struct.pack('<H', 0x3004)
        self.assertEqual(U.parse_reloc(block + block2 + b'\0' * 8, 0x400000), [0x401010, 0x401FFC, 0x405004])

    def test_inline_match_tolerates_registers(self):
        body = tokens(BODY)
        inlined = [(m, o.replace('ecx', 'edi').replace('eax', 'ebx')) for m, o in BODY[:-1]]
        self.assertGreaterEqual(U.match(body, tokens(FILLER + inlined + FILLER)), 0.999)
        self.assertLess(U.match(body, tokens(FILLER + FILLER)), U.STRONG)

    def test_host_of_own_length_is_not_a_host(self):
        body = tokens(BODY)
        self.assertEqual(U.match(body, list(body)), 0.0)
        self.assertGreaterEqual(U.match(body, list(body), extra=0), 0.999)

    def test_no_weighty_token_needs_contiguous(self):
        body = tokens([('xor', 'eax, eax'), ('test', 'ecx, ecx'), ('sete', 'al')])
        self.assertEqual(U.match(body, tokens(FILLER[:3] + [('xor', 'eax, eax'), ('test', 'ecx, ecx'),
                                                            ('sete', 'al')] + FILLER[:3])), 1.0)
        self.assertEqual(U.match(body, tokens([('xor', 'eax, eax')] + FILLER[:3] + [('test', 'ecx, ecx'),
                                                                                   ('sete', 'al')] + FILLER)), 0.0)

    def test_masked_and_bucket(self):
        a = tokens(BODY)
        b = tokens([(m, '0x403000' if m == 'call' else o) for m, o in BODY])
        self.assertNotEqual(a, b)
        self.assertEqual(U.masked(a), U.masked(b))
        self.assertEqual([U.bucket(h) for h in (0, 2, 3, 6)], ['h0', 'h1-2', 'h3-5', 'h6+'])

    @unittest.skipUnless(os.path.exists(__import__('clientimage').DEFAULT_CLIENT), 'client.exe not present')
    def test_control_0x63C4B0_inlined_in_its_three_callers(self):
        from clientimage import ClientImage
        img = ClientImage()
        starts, thunks = img.function_starts()
        want = sorted(U.CONTROL_HOSTS | {U.CONTROL})
        pick = sorted({s for w in want for s in starts[starts.index(w):starts.index(w) + 2]})
        dec = U.decode(img, pick, thunks)
        body = dec[U.CONTROL]['tokens']
        for h in U.CONTROL_HOSTS:
            self.assertGreaterEqual(U.match(body, dec[h]['tokens']), U.STRONG, hex(h))
        self.assertTrue(any(s in thunks.values() for s in [U.CONTROL]))


if __name__ == '__main__':
    unittest.main()
