"""zerocaller.py's token matching: python -m unittest tools.re.test_zerocaller (or run this file)."""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import zerocaller as Z  # noqa: E402


def tokens(rows):
    return [t for t in (Z.token(*r) for r in rows) if t]


class ZeroCaller(unittest.TestCase):
    def test_token(self):
        self.assertIsNone(Z.token('ret', ''))
        self.assertIsNone(Z.token('push', 'esi'))
        self.assertIsNone(Z.token('sub', 'esp, 0x10'))
        self.assertEqual(Z.token('mov', 'eax, dword ptr [ecx + 0xc8]'), Z.token('mov', 'edx, dword ptr [ebx + 0xc8]'))
        self.assertNotEqual(Z.token('mov', 'eax, dword ptr [ecx + 0xc8]'), Z.token('mov', 'eax, dword ptr [ecx + 0xcc]'))
        self.assertEqual(Z.token('call', '0x401005', lambda a: 0x5C5330), ('call 0x5C5330', Z.HEAVY))

    def test_inlined_body_found(self):
        body = [('mov', 'eax, dword ptr [ecx + 0x40]'), ('test', 'eax, eax'), ('je', '0x401100'),
                ('mov', 'byte ptr [ecx + 0x7c], 1'), ('call', '0x402000'), ('ret', '')]
        other = [('mov', 'ebx, dword ptr [esi + %d]' % (0x100 + 4 * i)) for i in range(30)]
        inlined = [(m, o.replace('ecx', 'edi').replace('eax', 'ebx')) for m, o in body[:-1]]
        b = tokens(body)
        total = sum(w for _, w in b)
        self.assertEqual(Z.best_window(b, tokens(other + inlined + other))[0], total)
        self.assertLess(Z.best_window(b, tokens(other + other))[0], total)

    def test_names(self):
        self.assertEqual(Z.class_of('?Unknown_5C68C0@MissionInterface@@QAEX_N@Z'), 'MissionInterface')
        self.assertEqual(Z.class_of('MissionInterface::Update_Render'), 'MissionInterface')
        self.assertEqual(Z.member_of('?Unknown_5C68C0@MissionInterface@@QAEX_N@Z'), 'Unknown_5C68C0')


if __name__ == '__main__':
    unittest.main()
