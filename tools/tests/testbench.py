"""Where the shared harness is: Open-EnB/EnB-TestBench, the only home of e2e, clientrun, the baseline store, the
d3d8 and MSS32 proxies and machine.py since 2026-12-15.

    import testbench                     # puts EnB-TestBench's tools/harness on the import path (after this folder)
    testbench.script('run_reference.py') # a harness script's path, to run it

The checkout: ENB_TESTBENCH, else a folder named EnB-TestBench in this file's folder or any folder above it (a
clone beside this tree, which a worktree under .claude/worktrees also finds).
"""
import os
import sys


def root():
    v = os.environ.get('ENB_TESTBENCH')
    if v:
        return v
    d = os.path.dirname(os.path.abspath(__file__))
    while True:
        c = os.path.join(d, 'EnB-TestBench')
        if os.path.isdir(os.path.join(c, 'tools', 'harness')):
            return c
        up = os.path.dirname(d)
        if up == d:
            raise SystemExit('EnB-TestBench not found: clone Open-EnB/EnB-TestBench beside this checkout '
                             'or set ENB_TESTBENCH')
        d = up


HARNESS = os.path.join(root(), 'tools', 'harness')
if HARNESS not in sys.path:
    sys.path.append(HARNESS)


def script(name):
    return os.path.join(HARNESS, name)


if __name__ == '__main__':
    # python tools/tests/testbench.py SCRIPT [ARGS...]: runs EnB-TestBench's tools/harness/SCRIPT from this tree
    # (e2e.py, clientrun.py, baseline.py, battery.py, ...), its default client being this tree's build (machine.py's
    # enb_root, set to this checkout unless ENB_ROOT names another)
    import runpy
    if len(sys.argv) < 2:
        raise SystemExit(f'usage: python tools/tests/testbench.py SCRIPT [ARGS...]   (SCRIPT in {HARNESS})')
    os.environ.setdefault('ENB_ROOT', os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
    sys.argv = [script(sys.argv[1])] + sys.argv[2:]
    sys.path.insert(0, HARNESS)
    runpy.run_path(sys.argv[0], run_name='__main__')
