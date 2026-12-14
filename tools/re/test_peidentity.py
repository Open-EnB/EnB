"""Tests of peidentity.py's comparison (no image needed): python tools/re/test_peidentity.py"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import peidentity as P  # noqa: E402


def image(sections=('.text', '.rdata', '.data', '.idata', '.rsrc', '.reloc'), imports=None, resources=None):
    if imports is None:
        imports = [('KERNEL32.DLL', [('A', 0x100), ('B', 0x104)]), ('USER32.DLL', [('C', 0x10C)])]
    if resources is None:
        resources = [(5, 101, 1033, 0x9000, 'aa'), (16, 1, 1033, 0x9100, 'bb')]
    return {'sections': [(s, 0x40000040, 0x1000 * i, 0x100) for i, s in enumerate(sections)],
            'imports': imports, 'resources': resources}


def statuses(rows):
    return sorted((s, part) for s, part, _ in rows)


class Exact(unittest.TestCase):
    def test_equal(self):
        self.assertEqual(P.compare(image(), image(), {}), [])

    def test_iat_and_order(self):
        ours = image(imports=[('KERNEL32.DLL', [('B', 0x100), ('A', 0x104)]), ('USER32.DLL', [('C', 0x10C)])])
        rows = P.compare(image(), ours, {})
        self.assertIn(('unlisted', 'imports', 'KERNEL32.DLL name order differs'), rows)
        self.assertIn(('unlisted', 'imports', '2 IAT RVAs differ'), rows)

    def test_dll_order(self):
        ours = image(imports=[('USER32.DLL', [('C', 0x10C)]), ('KERNEL32.DLL', [('A', 0x100), ('B', 0x104)])])
        self.assertEqual(P.compare(image(), ours, {}), [('unlisted', 'imports', 'DLL order differs')])

    def test_resource_bytes_and_rva(self):
        ours = image(resources=[(5, 101, 1033, 0x9000, 'xx'), (16, 1, 1033, 0x9200, 'bb')])
        rows = P.compare(image(), ours, {})
        self.assertEqual([r[2] for r in rows], ['DIALOG 101 lang 1033 bytes differ',
                                                'VERSION 1 lang 1033 data RVA 0x9100 -> 0x9200'])

    def test_section_extra_and_characteristics(self):
        ours = image(sections=('.text', '.rdata', '.data', '.idata', '.rsrc', '.reloc', '.tls'))
        ours['sections'][0] = ('.text', 0x60000020, 0, 0x100)
        self.assertEqual(statuses(P.compare(image(), ours, {})), [('unlisted', 'sections')] * 2)


class Client(unittest.TestCase):
    INTENDED = {'sections_missing': ['.idata', '.rsrc', '.reloc'], 'resources_absent': True,
                'import_order_and_iat': True, 'imports_missing': {'KERNEL32.DLL': ['B']}}

    def ours(self, **kw):
        kw.setdefault('sections', ('.text', '.rdata', '.data'))
        kw.setdefault('imports', [('USER32.DLL', [('C', 0x200)]), ('KERNEL32.DLL', [('A', 0x204)])])
        kw.setdefault('resources', [])
        return image(**kw)

    def test_listed_only(self):
        rows = P.compare(image(), self.ours(), self.INTENDED)
        self.assertTrue(rows)
        self.assertEqual({r[0] for r in rows}, {'listed'})

    def test_unlisted_missing_import(self):
        rows = P.compare(image(), self.ours(imports=[('KERNEL32.DLL', [('A', 0x204)])]), self.INTENDED)
        self.assertIn(('unlisted', 'imports', 'USER32.DLL C missing'), rows)

    def test_extra_import(self):
        imports = [('USER32.DLL', [('C', 0x200), ('D', 0x204)]), ('KERNEL32.DLL', [('A', 0x208)])]
        rows = P.compare(image(), self.ours(imports=imports), self.INTENDED)
        self.assertIn(('unlisted', 'imports', 'USER32.DLL D extra'), rows)

    def test_stale(self):
        imports = [('KERNEL32.DLL', [('A', 0x204), ('B', 0x208)]), ('USER32.DLL', [('C', 0x200)])]
        rows = P.compare(image(), self.ours(imports=imports, sections=('.text', '.rdata', '.data', '.rsrc')),
                         self.INTENDED)
        self.assertIn(('stale', 'imports', 'KERNEL32.DLL B listed missing, present'), rows)
        self.assertIn(('stale', 'sections', '.rsrc listed missing, present'), rows)


class Profile(unittest.TestCase):
    def test_from_name(self):
        self.assertEqual(P.profile_for('build/programs/client-exact/client-exact.exe'), 'exact')
        self.assertEqual(P.profile_for('build/programs/client/client.exe'), 'client')
        self.assertEqual(P.profile_for('x/client.exe', 'exact'), 'exact')

    def test_client_list_counts(self):
        n = sum(len(v) for v in P.CLIENT_INTENDED['imports_missing'].values())
        self.assertEqual(n, 423 - 348)


if __name__ == '__main__':
    unittest.main()
