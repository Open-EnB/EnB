"""fnorder.py's order survey: python -m unittest tools.re.test_fnorder (or run this file)."""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fnorder as F  # noqa: E402


class FnOrder(unittest.TestCase):
    def test_in_order(self):
        self.assertEqual(F.in_order([]), set())
        self.assertEqual(F.in_order([1, 2, 3]), {0, 1, 2})
        self.assertEqual(F.in_order([1, 9, 2, 3]), {0, 2, 3})

    def test_survey(self):
        units = {'a': [('?A1', True), ('?Inl', False), ('_$E4', True), ('?A2', True)],
                 'b': [('?B1', True), ('?Inl', False), ('_$E4', True)]}
        addresses = {'?A1': [0x10], '?A2': [0x20], '?Inl': [0x30], '?B1': [0x40], '_$E4': [0x1]}
        rows = {r[0]: r for r in F.survey(units, addresses)}
        self.assertEqual(rows['a'][1:3], (0x10, 3))             # _$E4 is every unit's: it places nothing
        self.assertEqual(rows['a'][3], [(0x30, '?Inl')])
        self.assertEqual(rows['b'][1:], (0x40, 1, [], []))      # ?Inl's address lies in a's window

    def test_ambiguous(self):
        # ?Dup has two client addresses (an identical-code instance named twice): out of place it is ambiguous,
        # and it does not push a one-address symbol out of the run
        units = {'a': [('?A1', True), ('?A2', True), ('?Dup', False), ('?A3', True)]}
        addresses = {'?A1': [0x10], '?A2': [0x20], '?A3': [0x30], '?Dup': [0x18, 0x5]}
        name, lo, placed, out, ambiguous = F.survey(units, addresses)[0]
        self.assertEqual((placed, out, ambiguous), (4, [], [(0x18, '?Dup')]))
        addresses['?Dup'] = [0x28, 0x5]                       # fits between its neighbours: neither
        self.assertEqual(F.survey(units, addresses)[0][3:], ([], []))

    def test_cause(self):
        self.assertEqual(F.cause('??_GRenderObjClass@@UAEPAXI@Z'), 'special member')
        self.assertEqual(F.cause('??_ERenderObjClass@@W7AEPAXI@Z'), 'adjustor thunk')
        self.assertEqual(F.cause('?Class_ID@RenderObjClass@@UBEHXZ'), 'virtual')


if __name__ == '__main__':
    unittest.main()
