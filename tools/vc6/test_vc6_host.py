"""Tests for the workstation's local mode (D311; no VM, no compiler run): the VC6 environment cl gets, the pool lease
that leases nothing, build.py's system-library listings.

    python -m unittest discover -s tools/vc6 -p "test_vc6_host.py"
"""
import os
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import vc6  # noqa: E402
import vc6lock  # noqa: E402
import build  # noqa: E402


class VcEnv(unittest.TestCase):
    def test_vm_runs_vcvars(self):
        with mock.patch.object(vc6, 'LOCAL', False), mock.patch.object(vc6, 'VC6_ROOT', vc6.VM_VC6_ROOT), \
                mock.patch.object(vc6, 'VCVARS', vc6.VM_VC6_ROOT + r'\VC98\Bin\VCVARS32.BAT'):
            self.assertEqual(vc6.vc_env_lines(), [f'call "{vc6.VM_VC6_ROOT}\\VC98\\Bin\\VCVARS32.BAT" >nul'])

    def test_workstation_paths_have_the_vms_length(self):
        alias = r'C:\ENBDEV~1\_vc6\VS6'
        self.assertEqual(len(alias), len(vc6.VM_SHORT_ROOT))
        with mock.patch.object(vc6, 'LOCAL', True), mock.patch.object(vc6, 'VC6_ROOT', r'C:\EnBDevelopment\Tools\VC6'), \
                mock.patch.object(vc6, 'vc_root_alias', lambda: alias):
            lines = dict(l[4:].split('=', 1) for l in vc6.vc_env_lines())
        vm = vc6.VM_SHORT_ROOT
        # what VCVARS32.BAT sets on a VM's SSH session (INCLUDE and LIB empty before it), the root swapped
        self.assertEqual(lines['INCLUDE'].replace(alias, vm),
                         rf'{vm}\VC98\ATL\INCLUDE;{vm}\VC98\INCLUDE;{vm}\VC98\MFC\INCLUDE;')
        self.assertEqual(lines['LIB'].replace(alias, vm), rf'{vm}\VC98\LIB;{vm}\VC98\MFC\LIB;')
        self.assertTrue(lines['PATH'].startswith(alias + r'\Common\msdev98\BIN;' + alias + r'\VC98\BIN;'))

    def test_alias_name_fills_to_the_vms_length(self):
        with tempfile.TemporaryDirectory() as d, mock.patch.object(vc6, '_vc_root_alias', None), \
                mock.patch.object(vc6, 'WORK', d), mock.patch.object(vc6, '_short_path', lambda p: r'C:\ABCDEF~1\_W'), \
                mock.patch.object(vc6, 'VC6_ROOT', d), mock.patch.object(vc6.subprocess, 'run') as run:
            run.return_value = mock.Mock(returncode=0)
            got = vc6.vc_root_alias()
        self.assertEqual(len(got), len(vc6.VM_SHORT_ROOT))
        self.assertEqual(got, r'C:\ABCDEF~1\_W\VS6__')

    def test_alias_refuses_a_long_work(self):
        with mock.patch.object(vc6, '_vc_root_alias', None), \
                mock.patch.object(vc6, '_short_path', lambda p: r'C:\a_long_scratch_folder'), \
                mock.patch.object(vc6.os, 'makedirs'):
            with self.assertRaises(SystemExit):
                vc6.vc_root_alias()


class PoolLease(unittest.TestCase):
    def test_local_leases_nothing(self):
        with mock.patch.dict(os.environ, {'ENB_VC6_LOCAL': '1'}), mock.patch('subprocess.run') as run:
            with vc6lock.pool_lease(2) as hosts:
                self.assertEqual(hosts, 'local')
        run.assert_not_called()


class SysListings(unittest.TestCase):
    def test_error_listing_is_redone(self):
        with tempfile.TemporaryDirectory() as d:
            bad, good = os.path.join(d, 'bad.txt'), os.path.join(d, 'good.txt')
            for path, text in ((bad, 'DUMPBIN : fatal error LNK1181: cannot open input file "X.LIB"\n'),
                               (good, 'Dump of file X.LIB\n\n     123 public symbols\n')):
                with open(path, 'w') as f:
                    f.write(text)
            self.assertFalse(build._listing_ok(bad))
            self.assertTrue(build._listing_ok(good))
            self.assertFalse(build._listing_ok(os.path.join(d, 'missing.txt')))


if __name__ == '__main__':
    unittest.main()
