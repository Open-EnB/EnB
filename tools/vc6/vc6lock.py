"""The importer lock, the agent name and its scratch folder, and pool_lease (split from importer.py).

Two scopes (TL2, 2026-11-30; .work/run-2026-11-30/tl2/lock-audit.md says what each guards):
  global  .work/locks/importer.lock (D238's first-come queue, lockq.py; wt.py's landing takes the same file):
          a run in the main tree, and any run whose VMs are not its own lease (no ENB_VC6_HOSTS / ENB_VC6_HOST:
          vc6_hosts.json's VMs are everyone's);
  tree    <tree>/.work/treelock/importer.lock: a run in a linked git worktree (wt.py new) on VMs it leased (or one
          that needs no VM: report.py, ledger.save_state). It writes only that tree and its own leased VMs, so it
          waits only for another run in the same tree and for a landing into that tree (wt.land takes the tree
          lock of every worktree holding its target). ENB_LOCK_SCOPE=global forces the old behaviour.
The tree that matters is REPO (the tree this copy of the tools writes into), not the current directory.
The agent (--agent, ENB_AGENT, else the git worktree name) owns the lock and its scratch folder WORK.
"""
import os
import re
import sys
import threading
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
import lockq  # noqa: E402


def _worktree_agent():
    """The git worktree's directory name when cwd is inside a worktree other than the main tree."""
    import subprocess
    try:
        top, common = [subprocess.run(['git', 'rev-parse', a], capture_output=True, text=True, timeout=20).stdout.strip()
                       for a in ('--show-toplevel', '--git-common-dir')]
        if top and common:
            main_top = os.path.dirname(os.path.abspath(common))
            if os.path.normcase(os.path.abspath(top)) != os.path.normcase(main_top):
                return os.path.basename(os.path.abspath(top))
    except Exception:
        pass
    return None


def _scratch(agent):
    """Per-agent scratch <repo>/.work/<agent>/tmp/enb_import; without an agent, %TEMP%/enb_import."""
    if not agent:
        return os.path.join(os.environ.get('TEMP', '.'), 'enb_import')
    return os.path.join(REPO, '.work', re.sub(r'[^A-Za-z0-9._-]', '_', agent), 'tmp', 'enb_import')


def set_agent(name):
    """--agent NAME: the lock owner and scratch folder; children inherit ENB_AGENT."""
    global WORK
    os.environ['ENB_AGENT'] = name
    WORK = _scratch(name)
    os.makedirs(WORK, exist_ok=True)


_AGENT = os.environ.get('ENB_AGENT') or _worktree_agent()
if _AGENT:
    os.environ['ENB_AGENT'] = _AGENT
WORK = _scratch(_AGENT)
os.makedirs(WORK, exist_ok=True)

# One importer at a time: every run that writes WORK or the ledger (verify, and the
# tryv2/tryvariants/trydiff scripts through compile_and_match and ledger.save) holds
# .work/locks/importer.lock from its first write until the process exits. A second run waits up
# to --lock-wait seconds (ENB_LOCK_WAIT, default 600) in first-come order (D238: lockq.py's queue
# next to the lock; `python vc6lock.py status` shows holder and queue), then exits non-zero. A lock
# whose process is gone, or older than LOCK_STALE (the longest refine/assemble), is taken over.
LOCK = os.path.join(REPO, '.work', 'locks', 'importer.lock')
LOCK_STALE = 4 * 3600
LOCK_WAIT = int(os.environ.get('ENB_LOCK_WAIT', '600'))
_lock_held = None          # the lock file this process holds (global LOCK or its tree lock), else None
_lock_guard = threading.Lock()
_linked = {}


def _pid_alive(pid):
    return lockq.pid_alive(pid)


def linked_worktree(repo=REPO):
    """True when repo is a linked git worktree (wt.py new), not the main tree (cached per path)."""
    key = os.path.normcase(os.path.abspath(repo))
    if key not in _linked:
        import subprocess
        try:
            git_dir, common = [subprocess.run(['git', 'rev-parse', '--path-format=absolute', a], cwd=repo,
                                              capture_output=True, text=True, timeout=20).stdout.strip()
                               for a in ('--git-dir', '--git-common-dir')]
            _linked[key] = bool(git_dir and common) and \
                os.path.normcase(os.path.abspath(git_dir)) != os.path.normcase(os.path.abspath(common))
        except Exception:
            _linked[key] = False
    return _linked[key]


def own_vms():
    """True when this process's VMs are its own lease (pool_lease or an exported ENB_VC6_HOSTS / ENB_VC6_HOST) or
    the tools run inside a build VM; False when they would be vc6_hosts.json's, which every process shares."""
    return bool(os.environ.get('ENB_VC6_LOCAL') == '1' or os.environ.get('ENB_VC6_HOSTS', '').strip()
                or os.environ.get('ENB_VC6_HOST', '').strip())


def tree_lock(repo=REPO):
    """The tree-scoped lock file of a worktree: <tree>/.work/treelock/importer.lock (never under .work/locks,
    which wt.py junctions to the main tree's)."""
    return lockq.tree_lock(repo)


def lock_scope(vms=True, repo=REPO):
    """('tree', lock file) or ('global', LOCK): see the module's docstring. vms: the run compiles on VMs."""
    if os.environ.get('ENB_LOCK_SCOPE', '').lower() == 'global' or not linked_worktree(repo):
        return 'global', LOCK
    if vms and not own_vms():
        return 'global', LOCK
    return 'tree', tree_lock(repo)


def _release_lock():
    if _lock_held:
        lockq.release(_lock_held)


def hold_lock(wait=None, vms=True):
    """Take the importer lock for the rest of this process (re-entrant, thread-safe), first come first
    served (D238, lockq.py): a ticket in <lock>.queue while waiting. Which lock: lock_scope(vms). Re-entrant
    whatever the scope a later call would pick (no upgrade: a tree holder never waits for the global lock, so
    wt.land, which takes global then tree, cannot deadlock with it)."""
    global _lock_held
    with _lock_guard:
        if _lock_held:
            return
        import atexit
        import socket
        scope, lock = lock_scope(vms)
        me = {'agent': os.environ.get('ENB_AGENT') or f"{os.environ.get('USERNAME', '?')}@{socket.gethostname()}",
              'host': socket.gethostname(), 'pid': os.getpid(), 'cmd': ' '.join(sys.argv), 'scope': scope}
        if scope == 'tree':
            print(f'importer lock: tree scope ({lock}): a worktree on its own VMs, the global lock not taken',
                  flush=True)
        if not lockq.acquire(lock, me, LOCK_WAIT if wait is None else wait, stale=LOCK_STALE):
            raise SystemExit(f'importer lock: still held after waiting; giving up ({lock})')
        _lock_held = lock
        atexit.register(_release_lock)


def release_lock():
    """Give the lock back before the process exits (auxpad.py's per-variant lock)."""
    global _lock_held
    with _lock_guard:
        _release_lock()
        _lock_held = None


import contextlib  # noqa: E402


@contextlib.contextmanager
def pool_lease(count, holder_pid=None):
    """Lease `count` VMs from pool.py as agent importer-<pid>, point vc6.hosts() at them through
    ENB_VC6_HOSTS for the block, and release the lease afterwards (stopping idle VMs is pool.py's
    job). pool.py runs as a child process: it never takes the importer lock, so the lock this
    process holds cannot deadlock it. Local mode (ENB_VC6_LOCAL=1: the workstation, D311, or inside a VM): no lease,
    one line says so, so scripts and briefs that pass --pool K run unchanged."""
    import subprocess
    if os.environ.get('ENB_VC6_LOCAL') == '1':
        print(f'vc6: local mode (ENB_VC6_LOCAL=1): --pool {count} ignored, no VM leased; compiles on this machine '
              f'one job at a time (vc6.vm_lock local)', flush=True)
        yield 'local'
        return
    pool = [sys.executable, os.path.join(HERE, 'pool.py')]
    agent = f'importer-{os.getpid()}'
    cmd = pool + ['lease', '--agent', agent, '--count', str(count)]
    if holder_pid:
        cmd += ['--holder-pid', str(holder_pid)]
    old = os.environ.get('ENB_VC6_HOSTS')
    try:
        out = subprocess.run(cmd, stdout=subprocess.PIPE, text=True)
        line = [l for l in out.stdout.splitlines() if l.startswith('ENB_VC6_HOSTS=')]
        if out.returncode or not line:
            raise SystemExit(f'pool.py lease failed (exit {out.returncode}): {out.stdout.strip()}')
        os.environ['ENB_VC6_HOSTS'] = line[-1].split('=', 1)[1]
        print(f'verify on pool VMs ({agent}): {os.environ["ENB_VC6_HOSTS"]}', flush=True)
        yield os.environ['ENB_VC6_HOSTS']
    finally:
        if old is None:
            os.environ.pop('ENB_VC6_HOSTS', None)
        else:
            os.environ['ENB_VC6_HOSTS'] = old
        rel = subprocess.run(pool + ['release', '--agent', agent], stdout=subprocess.PIPE, text=True)
        print(f'pool: {rel.stdout.strip()}', flush=True)


def status_lines():
    """The global lock's holder and queue, then every worktree's tree lock that is held or queued for."""
    out = ['global: ' + l for l in lockq.status(LOCK)]
    import glob
    import subprocess
    common = subprocess.run(['git', 'rev-parse', '--path-format=absolute', '--git-common-dir'], cwd=REPO,
                            capture_output=True, text=True).stdout.strip()
    main = os.path.join(os.path.dirname(common) if common else REPO, '.work')    # the main tree's .work (wt/ there)
    for lk in sorted(glob.glob(os.path.join(main, 'wt', '*', '.work', 'treelock', 'importer.lock'))
                     + glob.glob(os.path.join(main, 'wt', '*', '.work', 'treelock', 'importer.lock.queue'))):
        lk = lk[:-len('.queue')] if lk.endswith('.queue') else lk
        name = os.path.basename(os.path.dirname(os.path.dirname(os.path.dirname(lk))))
        lines = lockq.status(lk)
        if lines and not lines[0].startswith('holder: none') or len(lines) > 1 and not lines[1].startswith('queue: empty'):
            line = f'tree {name}: ' + '; '.join(lines)
            if line not in out:
                out.append(line)
    return out


if __name__ == '__main__':
    if sys.argv[1:] != ['status']:
        raise SystemExit('usage: python tools/vc6/vc6lock.py status   (the importer locks: holders and queues)')
    for line in status_lines():
        print(line)
