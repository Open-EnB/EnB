"""Data-accounting boundary checks; synthetic objects, no retail client needed."""
import json
from pathlib import Path
import struct
import tempfile
from types import SimpleNamespace
import unittest

import datacmp_extents as tool


class Image:
    base = 0xB7DB60

    def __init__(self, data):
        self.data = data.ljust(64, b'\0')
        self.sections = {'.data': (self.base, 64, 0, 64)}

    def offset(self, address):
        return address - self.base if self.base <= address < self.base + 64 else None


def obj(data, relocations=()):
    return SimpleNamespace(
        data=data,
        sections=[{'name': '.data', 'raw': 0, 'size': len(data), 'flags': 0, 'relocs': list(relocations)}],
        symbols=[{'name': '_Unknown_B7DB60', 'value': 0, 'section': 1, 'class': 2}],
        functions=lambda: [], symbol_at=lambda index: None)


def extents(size=4):
    return {('sample.obj', 'Unknown_B7DB60'): {'size': size, 'address': Image.base,
                                            'evidence': 'synthetic four-byte int'}}


class TestAccounting(unittest.TestCase):
    def test_typed_extent_exposes_difference_hidden_by_zero_trimming(self):
        objects = {'sample.obj': obj(b'\x01\0\0\0')}
        image = Image(b'\x01\x02\0\0')
        heuristic = tool.run(image, objects, [], {})['rows'][0]
        self.assertEqual((heuristic['status'], heuristic['size']), ('inferred_match', 1))
        reviewed = tool.run(image, objects, [], extents())['rows'][0]
        self.assertEqual((reviewed['status'], reviewed['size']), ('mismatch', 4))

    def test_zero_symbol_can_be_checked_with_reviewed_extent_and_address(self):
        report = tool.run(Image(bytes(4)), {'sample.obj': obj(bytes(4))}, [], extents())
        self.assertEqual(report['rows'][0]['inferred_size'], 0)
        self.assertEqual(report['rows'][0]['status'], 'reviewed_match')
        self.assertTrue(tool.reviewed_ok(report))

    def test_unresolved_pointer_is_partial_even_if_bytes_are_masked(self):
        original = Image(struct.pack('<I', 0x5678))
        objects = {'sample.obj': obj(struct.pack('<I', 0x1234), [(0, 0, 6)])}
        report = tool.run(original, objects, [], extents())
        row = report['rows'][0]
        self.assertEqual(row['status'], 'partial')
        self.assertEqual(len(row['unresolved_relocations']), 1)
        self.assertFalse(tool.reviewed_ok(report))

    def test_extent_cannot_hide_an_overlapping_symbol(self):
        sample = obj(bytes(8))
        sample.symbols.append({'name': '_next', 'value': 4, 'section': 1, 'class': 2})
        with self.assertRaisesRegex(ValueError, 'overlaps'):
            tool.validate_extent(sample, 0, 0, 8)

    def test_out_of_bounds_reviewed_size_fails(self):
        report = tool.run(Image(bytes(4)), {'sample.obj': obj(bytes(4))}, [], extents(8))
        self.assertEqual(report['rows'][0]['status'], 'error')
        self.assertFalse(tool.reviewed_ok(report))

    def test_crossing_physical_boundary_is_not_a_complete_match(self):
        image = Image(bytes(4))
        image.sections['.data'] = (image.base, 64, 0, 2)
        report = tool.run(image, {'sample.obj': obj(bytes(4))}, [], extents())
        self.assertEqual(report['rows'][0]['status'], 'error')
        self.assertIn('initialized/BSS', report['errors'][0])

    def test_missing_reviewed_symbol_is_an_error(self):
        reviewed = {('sample.obj', 'missing'): {'size': 4, 'evidence': 'fixture'}}
        report = tool.run(Image(bytes(4)), {'sample.obj': obj(bytes(4))}, [], reviewed)
        self.assertIn('missing from object', report['errors'][0])

    def test_declared_address_must_agree_with_placement(self):
        reviewed = extents()
        reviewed['sample.obj', 'Unknown_B7DB60']['address'] += 4
        report = tool.run(Image(b'\x01\0\0\0'), {'sample.obj': obj(b'\x01\0\0\0')}, [], reviewed)
        self.assertEqual(report['rows'][0]['status'], 'error')
        self.assertIn('conflicts', report['errors'][0])

    def test_metadata_requires_evidence_and_rejects_duplicates(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'extents.json'
            row = {'object': 'sample.obj', 'name': 'sample', 'size': 4, 'evidence': 'int declaration'}
            path.write_text(json.dumps({'version': 1, 'symbols': [row, row]}))
            with self.assertRaisesRegex(ValueError, 'duplicate'):
                tool.load_extents(path)
            row['evidence'] = ''
            path.write_text(json.dumps({'version': 1, 'symbols': [row]}))
            with self.assertRaisesRegex(ValueError, 'evidence'):
                tool.load_extents(path)


if __name__ == '__main__':
    unittest.main()
