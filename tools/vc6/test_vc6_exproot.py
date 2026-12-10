"""Tests for vc6.py's experiment override of the install root's length (EV1, 2026-12-09; no compiler, no junction):
off by default, every entry of the default's environment kept, only the root's spelling changed where asked.

    python -m unittest discover -s tools/vc6 -p "test_vc6_exproot.py"
"""
import os
import sys
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import vc6  # noqa: E402

DEFAULT = r'C:\ENBDEV~1\_vc6\VS6'


def env_lines(environ, exp=None):
    clean = {k: v for k, v in os.environ.items() if not k.startswith('ENB_VC6_')}
    clean.update(environ)
    with mock.patch.dict(os.environ, clean, clear=True), mock.patch.object(vc6, 'LOCAL', True), \
            mock.patch.object(vc6, 'VC6_ROOT', r'C:\EnBDevelopment\Tools\VC6'), \
            mock.patch.object(vc6, 'vc_root_alias', lambda: DEFAULT), \
            mock.patch.object(vc6, 'exp_root_alias', lambda n: exp(n)):
        return dict(l[4:].split('=', 1) for l in vc6.vc_env_lines())


class ExpRoot(unittest.TestCase):
    def test_off_by_default(self):
        got = env_lines({}, exp=lambda n: self.fail('the override ran without ENB_VC6_EXP_ROOT_LEN'))
        self.assertTrue(all(DEFAULT in v for v in got.values()))
        self.assertEqual(got['INCLUDE'], rf'{DEFAULT}\VC98\ATL\INCLUDE;{DEFAULT}\VC98\INCLUDE;{DEFAULT}\VC98\MFC\INCLUDE;')

    def test_only_the_root_changes(self):
        x = r'C:\ENBDEV~1\_vc6\xr_____'
        base = env_lines({})
        got = env_lines({'ENB_VC6_EXP_ROOT_LEN': str(len(x))}, exp=lambda n: x)
        self.assertEqual(set(got), set(base))
        for k in base:
            self.assertEqual(got[k], base[k].replace(DEFAULT, x), k)

    def test_vars_select_the_entries(self):
        x = r'R:\xr'
        got = env_lines({'ENB_VC6_EXP_ROOT_LEN': '5', 'ENB_VC6_EXP_ROOT_VARS': 'include'}, exp=lambda n: x)
        self.assertEqual(got['INCLUDE'], rf'{x}\VC98\ATL\INCLUDE;{x}\VC98\INCLUDE;{x}\VC98\MFC\INCLUDE;')
        for k in ('LIB', 'PATH', 'MSDevDir', 'MSVCDir'):
            self.assertNotIn(x + '\\', got[k])
            self.assertIn(DEFAULT, got[k])

    def test_unknown_var_refused(self):
        with self.assertRaises(SystemExit):
            env_lines({'ENB_VC6_EXP_ROOT_LEN': '30', 'ENB_VC6_EXP_ROOT_VARS': 'INCLUDES'}, exp=lambda n: 'x' * n)

    def test_plan_lengths(self):
        work = r'C:\ENBDEV~1\_vc6'
        for n in list(range(4, 18)) + list(range(18, 120)):
            spelling, sub, name = vc6.exp_root_plan(n, work, 'R')
            self.assertEqual(len(spelling), n)
            self.assertTrue(name.startswith('x'))
            self.assertNotEqual(name, 'VS6')
            self.assertEqual(sub is None, n >= len(work) + 2)
        with self.assertRaises(SystemExit):
            vc6.exp_root_plan(3, work, 'R')


if __name__ == '__main__':
    unittest.main()
