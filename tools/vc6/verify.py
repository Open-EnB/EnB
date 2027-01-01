"""Compile the repository's libraries and byte-match them against client.exe; record the pairs in
the ledger (split from importer.py; same options as `importer.py verify`).

    python verify.py                          every library
                     [--lib L[,L...] ...]     only these libraries (an unknown name exits)
                     [--pool K [--holder-pid P]]  on K VMs leased from pool.py (agent importer-<pid>),
                                              released afterwards
                     [--lock-wait S] [--agent NAME]
                     [--match-jobs N]         objmatch's pattern search in up to N worker processes, shared by the
                                              libraries matching at once (default $ENB_MATCH_JOBS, else
                                              min(8, logical cores / 2); 1: in-process; the pairs are the same)

The importer lock (vc6lock.py): in a linked worktree on its own VMs (--pool, or an exported ENB_VC6_HOSTS) only the
tree's lock, else the global one (main tree; vc6_hosts.json's VMs). app's compile is split over every leased VM free
when it starts (--pool K: K chunks at once, the same objects); the others then share the VMs, and each library's
match (host CPU) overlaps the next compile. A `timing:` line gives each library's compile and match seconds.
The match: objmatch's first phase (each function's pattern search) runs in worker processes (--match-jobs), the tie
rounds in this process (TL3, 2026-11-30).
"""
import argparse
import collections
import contextlib
import json
import os
import shutil
import sys
import threading
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
sys.path.insert(1, os.path.join(REPO, 'tools', 're'))
import vc6  # noqa: E402
import vc6lock  # noqa: E402
from clientimage import ClientImage  # noqa: E402
from objmatch import default_jobs, match_objects  # noqa: E402
from libdefs import APP_LIBS, dest, flags_for, flags_of, key_of, late_sync, lib_of, tree_includes  # noqa: E402
from ledger import load_state, save_state  # noqa: E402
from vc6lock import hold_lock, pool_lease, set_agent  # noqa: E402

_img = None
# credit's objmatch jobs: main() sets --match-jobs (default objmatch.default_jobs(): $ENB_MATCH_JOBS, else min(8,
# cores / 2)); other importers of credit (residue.py, keyshift.py, trybatch.py ...) run their own matches at once, so
# for them None means $ENB_MATCH_JOBS, else 1 (in-process)
MATCH_JOBS = None
# D246 (CR6): each library's call map (the relocated calls its exact functions make to symbols it does not define),
# written by every verify; the next verify passes the other libraries' maps to objmatch (USE_EXTERN_CALLED)
CALLED = os.path.join(REPO, 'docs', 'data', 'called.json')


def load_called():
    try:
        with open(CALLED, encoding='utf-8') as f:
            return json.load(f)
    except (OSError, ValueError):
        return {}


def save_called(called):
    with open(CALLED, 'w', encoding='utf-8', newline='\n') as f:
        json.dump({lib: {k: v[k] for k in sorted(v)} for lib, v in sorted(called.items())}, f, indent=0,
                  sort_keys=False)
        f.write('\n')


def image():
    global _img
    if _img is None:
        _img = ClientImage()
    return _img



def compile_and_match(paths, tag, ambiguous=None, tiebreak=None, shared=None, extern_called=None, called_out=None):
    """Compile files from the repository; {file key: set(addresses)} plus compiler output.
    `ambiguous` (a dict, optional) receives {file key: set(first address)} of the functions found
    at several places in client.exe whose copies are all identical (objmatch `multiple` with
    `identical`; D54's "exact, ambiguous address"). They are never pairs, except those D166's caller
    tie-break resolves (objmatch caller_tiebreak): found like any exact function, and also put in
    `tiebreak` (a dict, optional) as {file key: set(address)}. `shared` (a dict, optional) receives
    {file key: set(address)} of the exact COMDATs two or more of the objects hold at one address
    under one symbol (D183: pairs of each holder, never placement evidence), and, under the key
    'shared_callers', the D166 tie-break pairs whose decision needed such a function, and under the key
    'short_known', the short functions credited at an address the run knows (D188: pairs like any exact
    result; a COMDAT one is also in the file's `shared` list)."""
    hold_lock()
    objs, text = compile_objects(paths, os.path.join(vc6lock.WORK, tag))
    found = credit(objs, paths, ambiguous, tiebreak, shared, extern_called, called_out)
    return found, text


def split_paths(paths, n):
    """PATHS in N chunks of about equal source size (largest first onto the lightest chunk), each in PATHS' order."""
    sized = sorted(paths, key=lambda p: -(os.path.getsize(p) if os.path.exists(p) else 0))
    chunks, load = [[] for _ in range(n)], [0] * n
    for p in sized:
        i = load.index(min(load))
        chunks[i].append(p)
        load[i] += os.path.getsize(p) if os.path.exists(p) else 0
    order = {p: k for k, p in enumerate(paths)}
    return [sorted(c, key=order.get) for c in chunks if c]


def _compile_grouped(paths, out, extra_flags='', **kw):
    """Compile paths grouped by compile flags into out."""
    groups = collections.defaultdict(list)
    for p in paths:
        groups[flags_of(p)].append(p)
    rc, text = 0, ''
    for fl, ps in groups.items():
        r, t = vc6.compile_sources(ps, tree_includes(), out=out, flags=fl + extra_flags, **kw)
        rc, text = rc or r, text + t
    return rc, text


def compile_objects(paths, out, extra_flags='', hosts=None):
    """compile_and_match's compile: (object paths, compiler output), the objects in the folder `out` (emptied
    first). extra_flags: appended to every cl line (residue.py's /FI of a key-shift header). hosts: an app library's
    sources are split over these VMs (one chunk each, compiled at once, objects gathered into `out`: the same
    objects as one VM gives; TL2, 2026-11-30), else the thread's VM (vc6.use_host)."""
    if os.path.isdir(out):
        shutil.rmtree(out)
    app = APP_LIBS.get(lib_of(paths[0])) if paths else None
    if app:
        root = dest(lib_of(paths[0]))
        kw = dict(defines=app['defines'],
                  extra_sync=[d for d, _, _ in os.walk(root)] + late_sync(), source_alias=(REPO, app['file_root']))
        chunks = split_paths(paths, len(hosts)) if hosts and len(hosts) > 1 and len(paths) > 1 else [paths]
        if len(chunks) == 1:
            rc, text = _compile_grouped(paths, out, extra_flags, **kw)
        else:
            results = [None] * len(chunks)

            def part(i):
                try:
                    vc6.use_host(hosts[i])
                    results[i] = _compile_grouped(chunks[i], f'{out}.part{i}', extra_flags, **kw)
                except BaseException as e:      # SystemExit included: re-raised below, in the caller's thread
                    results[i] = e
            for d in (f'{out}.part{i}' for i in range(len(chunks))):
                if os.path.isdir(d):
                    shutil.rmtree(d)
            threads = [threading.Thread(target=part, args=(i,)) for i in range(len(chunks))]
            for t in threads:
                t.start()
            for t in threads:
                t.join()
            for r in results:
                if isinstance(r, BaseException):
                    raise r
            os.makedirs(out, exist_ok=True)
            for i in range(len(chunks)):
                d = f'{out}.part{i}'
                for f in os.listdir(d) if os.path.isdir(d) else ():
                    os.replace(os.path.join(d, f), os.path.join(out, f))
                shutil.rmtree(d, ignore_errors=True)
            rc = next((r[0] for r in results if r[0]), 0)
            text = ''.join(r[1] for r in results)
    else:
        rc, text = _compile_grouped(paths, out, extra_flags, extra_sync=late_sync())
    objs = [os.path.join(out, f) for f in os.listdir(out)] if os.path.isdir(out) else []
    return objs, text


def credit(objs, paths, ambiguous=None, tiebreak=None, shared=None, extern_called=None, called_out=None):
    """compile_and_match's match: {file key: set(addresses)} of the objects OBJS compiled from PATHS (the other
    arguments as compile_and_match's)."""
    app = APP_LIBS.get(lib_of(paths[0])) if paths else None
    found = collections.defaultdict(set)
    own = {}
    res = match_objects(image(), objs, app and app['region'], callers=True, extern_called=extern_called,
                        called_out=own, jobs=MATCH_JOBS or int(os.environ.get('ENB_MATCH_JOBS') or 1)) if objs else []
    if called_out is not None:
        defined = {r['symbol'] for r in res}
        called_out.update({k: [f'0x{a:06X}' for a in sorted(v)] for k, v in own.items() if k not in defined})
    for r in res:
        if r['status'] == 'exact':
            found[key_of(r['object'])].add(r['addresses'][0])
            if r.get('caller_tiebreak') and tiebreak is not None:
                tiebreak.setdefault(key_of(r['object']), set()).add(r['addresses'][0])
            if r.get('shared') and shared is not None:
                shared.setdefault(key_of(r['object']), set()).add(r['addresses'][0])
            if r.get('shared_callers') and shared is not None:
                shared.setdefault(('shared_callers', key_of(r['object'])), set()).add(r['addresses'][0])
            if r.get('short_known') and shared is not None:
                shared.setdefault(('short_known', key_of(r['object'])), set()).add(r['addresses'][0])
        elif r['status'] == 'multiple' and r.get('identical') and ambiguous is not None:
            ambiguous.setdefault(key_of(r['object']), set()).add(r['addresses'][0])
    for p in paths:
        found.setdefault(key_of(p), set())
    return found


# verify runs each library's credit in a worker process of its own (credit_proc): objmatch's tie rounds are pure
# Python, so in threads of one process the libraries' matches took turns on the GIL. $ENB_CREDIT_INPROC=1: in-process
# as before (the pairs are the same).
CREDIT_PROCS = os.environ.get('ENB_CREDIT_INPROC') != '1'
_credit_slots = None
_credit_slots_lock = threading.Lock()


def credit_proc(objs, paths, ambiguous, tiebreak, shared, extern_called, called_out):
    """credit() in a worker process (`python verify.py --credit-worker`, pickle on stdin and stdout), the same
    answer. The workers share MATCH_JOBS slots: a library takes at least one (waiting for it) and up to one per
    objmatch.OBJECTS_PER_WORKER objects of what is free, and passes that many to objmatch's search as its jobs."""
    import pickle
    import subprocess
    import objmatch
    global _credit_slots
    jobs = MATCH_JOBS or default_jobs()
    with _credit_slots_lock:
        if _credit_slots is None:
            _credit_slots = threading.BoundedSemaphore(jobs)
    want = min(jobs, max(1, len(objs) // objmatch.OBJECTS_PER_WORKER))
    _credit_slots.acquire()
    got = 1
    while got < want and _credit_slots.acquire(blocking=False):
        got += 1
    try:
        p = subprocess.Popen([sys.executable, os.path.abspath(__file__), '--credit-worker'],
                             stdin=subprocess.PIPE, stdout=subprocess.PIPE)
        job = {'data': image().data, 'objs': objs, 'paths': paths, 'extern_called': extern_called, 'jobs': got}
        out, _ = p.communicate(pickle.dumps(job, protocol=pickle.HIGHEST_PROTOCOL))
        if p.returncode or not out:
            raise SystemExit(f'verify: a credit worker failed (exit {p.returncode})')
    finally:
        for _ in range(got):
            _credit_slots.release()
    found, amb, tie, sha, own = pickle.loads(out)
    for mine, theirs in ((ambiguous, amb), (tiebreak, tie), (shared, sha), (called_out, own)):
        if mine is not None:
            mine.update(theirs)
    return found


def _credit_worker():
    """credit_proc's worker: reads {data, objs, paths, extern_called, jobs}, writes (found, ambiguous, tiebreak,
    shared, called_out). The client image comes from the parent, so both match the same bytes."""
    import pickle
    global _img, MATCH_JOBS
    job = pickle.load(sys.stdin.buffer)
    _img = ClientImage.__new__(ClientImage)
    _img.from_bytes(job['data'])
    MATCH_JOBS = job['jobs']
    amb, tie, sha, own = {}, {}, {}, {}
    out, sys.stdout = sys.stdout, sys.stderr          # a stray print must not corrupt the answer
    found = credit(job['objs'], job['paths'], amb, tie, sha, job['extern_called'], own)
    sys.stdout = out
    sys.stdout.buffer.write(pickle.dumps((dict(found), amb, tie, sha, own), protocol=pickle.HIGHEST_PROTOCOL))
    sys.stdout.buffer.flush()


def verify(state, libs=None):
    """Compile and byte-match the libraries; the libraries are spread over the build VMs."""
    import concurrent.futures as cf
    import queue
    libs = [l for l in (libs or list(state)) if l in state]
    image()                                  # load the client once, before the threads
    free = queue.Queue()
    for h in vc6.local_hosts():     # the leased VMs, or this machine's compile slots in local mode (D311)
        free.put(h)
    prev = load_called()
    called = {lib: v for lib, v in prev.items() if lib in state}

    times = {}
    # app first takes every VM (its compile split over them, TL2); the other libraries wait for that, then share
    # the VMs as before. Each library gives its VM(s) back as soon as its compile is done: the match (host CPU)
    # overlaps the next compile.
    app_has_vms = threading.Event()
    if not any(l in APP_LIBS for l in libs):
        app_has_vms.set()

    def one(lib):
        if lib not in APP_LIBS:
            app_has_vms.wait()
        mine = [free.get()]
        if lib in APP_LIBS:
            while True:
                try:
                    mine.append(free.get_nowait())
                except queue.Empty:
                    break
            app_has_vms.set()
        t0 = time.time()
        try:
            vc6.use_host(mine[0])
            s = state[lib]
            paths = [os.path.join(dest(lib), f['name']) for f in s['files'].values()]
            amb, tie, sha = {}, {}, {}
            ext = collections.defaultdict(set)
            for other, m in prev.items():
                if other != lib:
                    for k, v in m.items():
                        ext[k] |= {int(a, 16) for a in v}
            out = {}
            hold_lock()     # compile_and_match's, already held by main()
            objs, text = compile_objects(paths, os.path.join(vc6lock.WORK, f'verify-{lib}'),
                                         hosts=mine if len(mine) > 1 else None)
        finally:
            for h in mine:
                free.put(h)
        print(f'compiled: {lib}', flush=True)       # verify_image.py waits for these lines
        t1 = time.time()
        if CREDIT_PROCS:
            found = credit_proc(objs, paths, amb, tie, sha, ext, out)
        else:
            found = credit(objs, paths, amb, tie, sha, ext, out)
        called[lib] = out
        times[lib] = (t1 - t0, time.time() - t1, len(mine))
        return lib, found, text, (amb, tie, sha)

    # biggest first, so the long WW3D2 compile overlaps with the rest
    order = sorted(libs, key=lambda l: -len(state[l]['files']))
    with cf.ThreadPoolExecutor(max(1, len(order))) as ex:
        results = {lib: (found, text, amb) for lib, found, text, amb in ex.map(one, order)}
    save_called(called)
    print('timing: ' + ', '.join(f'{lib} compile {c:.0f} s on {k} {"local slot(s)" if vc6.LOCAL else "VM(s)"} + match {m:.0f} s'
                                 for lib, (c, m, k) in sorted(times.items(), key=lambda x: -sum(x[1][:2]))),
          flush=True)
    for lib in libs:
        s = state[lib]
        found, text, (amb, tie, sha) = results[lib]
        errors = [l for l in text.splitlines() if ' error ' in l]
        total = set()
        ambiguous = set()
        tied = 0
        shared = set()
        shortk = set()
        short = 0
        for k, f in s['files'].items():
            f['in_tree'] = sorted(found.get(k, set()))
            total |= found.get(k, set())
            # D54: exact, ambiguous address (identical copies); not pairs
            f['ambiguous'] = sorted(amb.get(k, set()))
            ambiguous |= amb.get(k, set())
            # D166: pairs found by their callers (also in in_tree); the key exists only when there are some
            f.pop('tiebreak', None)
            if tie.get(k):
                f['tiebreak'] = sorted(tie[k])
                tied += len(tie[k])
            # D183: pairs at an address other files of the library hold under the same symbol (also in
            # in_tree; in_tree_total counts the address once); the key exists only when there are some
            f.pop('shared', None)
            if sha.get(k):
                f['shared'] = sorted(sha[k])
                shared |= sha[k]
            # D183: D166 tie-break pairs (in `tiebreak`) whose callers include a shared function: labelled
            f.pop('shared_callers', None)
            if sha.get(('shared_callers', k)):
                f['shared_callers'] = sorted(sha[('shared_callers', k)])
            # D188: short functions credited at an address the run knows (also in in_tree)
            f.pop('short_known', None)
            if sha.get(('short_known', k)):
                f['short_known'] = sorted(sha[('short_known', k)])
                shortk |= sha[('short_known', k)]
            if len(f['in_tree']) < f['expected'].get(f['copy'], 0):
                short += 1
        s['in_tree_total'] = len(total)
        s['ambiguous_total'] = len(ambiguous)
        s['compile_errors'] = errors[:50]
        print(f'{lib:11s} in tree: {len(total)} client functions (best copy alone: '
              f'{max(s["totals"].values(), default=0)}), {len(ambiguous)} exact with an ambiguous address, {tied} tie-break by callers, '
              f'{len(shared)} shared addresses, {len(shortk)} short at known addresses; '
              f'{short} files below their copy; {len(errors)} errors')
    return state


def lib_names(values, known):
    """--lib's values as library names: repeated and comma-separated forms both; None when none was given.
    A name the ledger does not hold exits (a typo, or `a,b` before the comma form existed, verified nothing)."""
    names = []
    for v in values or ():
        names += [n.strip() for n in v.split(',') if n.strip() and n.strip() not in names]
    bad = [n for n in names if n not in known]
    if bad:
        raise SystemExit(f'verify: no such library: {", ".join(bad)} (the ledger has: {", ".join(sorted(known))})')
    if values and not names:
        raise SystemExit('verify: --lib names no library')
    return names or None


def main(argv=None):
    ap = argparse.ArgumentParser(description='Compile and byte-match the libraries; record the pairs.')
    ap.add_argument('--lib', action='append', metavar='NAME[,NAME...]',
                    help='limit verify to these libraries (repeatable; commas split; an unknown name exits)')
    ap.add_argument('--lock-wait', type=int, default=vc6lock.LOCK_WAIT,
                    help='seconds to wait for another importer run to finish (default %(default)s)')
    ap.add_argument('--pool', type=int, metavar='K',
                    help='lease K VMs from pool.py for this run (sets ENB_VC6_HOSTS), release after (also on failure)')
    ap.add_argument('--holder-pid', type=int,
                    help="--pool: the lease's long-lived holder pid (default pool.py's: $ENB_HOLDER_PID, $CLAUDE_PID)")
    ap.add_argument('--agent', metavar='NAME',
                    help='agent name: lock owner, ENB_AGENT for children, scratch under .work/NAME/tmp '
                         '(default: the git worktree name, else USERNAME@host)')
    ap.add_argument('--match-jobs', type=int, metavar='N',
                    help="objmatch's search worker processes, shared by the libraries (default $ENB_MATCH_JOBS, else "
                         'min(8, logical cores / 2); 1: in-process)')
    a = ap.parse_args(argv)
    global MATCH_JOBS
    MATCH_JOBS = max(1, a.match_jobs) if a.match_jobs else default_jobs()
    if a.agent:
        set_agent(a.agent)
    # one lease covers the whole run, released on success, failure and interrupt. Lease before taking the
    # importer lock (D234): a lease waiting in pool.py's queue must not hold the lock other verifies need
    # to finish and free their VMs.
    with (pool_lease(a.pool, a.holder_pid) if a.pool else contextlib.nullcontext()):
        hold_lock(a.lock_wait)
        state = load_state()
        libs = lib_names(a.lib, state)
        save_state(verify(state, libs))


if __name__ == '__main__':
    if sys.argv[1:] == ['--credit-worker']:
        _credit_worker()
    else:
        main()
