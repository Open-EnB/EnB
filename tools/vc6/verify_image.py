"""The exact image of a pull request against its base's, for verify_pr.py: a report, never a verdict.

Pairs mask relocations and order, so a layout change is invisible in vc6-verify's pairs (D332). This step links the
two-stage exact image (build.py link --program client-exact) of the merge verify_pr.py verifies and of its base, and
reports the no-thunk figure (imagediff.py) and, per function, the residue that got better or worse (imageresidue.py,
residuecmp.py).

Report only. Step runs in a thread of its own, every failure in it (a refusal, a timeout, an exception) becomes one
line of the report, and verify_pr.py posts its verdict before it waits for it.

Cost. It uses the last of the VMs verify_pr.py leased, never one more (one of its own only when the verify needs none). The head's libraries build once the
verify's compiles are done (its `compiled:` lines), so beside the match, which needs no VM; the link waits for the
verify's end, since the link order is read from the ledger the verify writes. Linked images are kept in
.work/verify/image/<key>/ (the newest KEEP). The key is what the image is made from, not the commit alone: the
compiled trees, tools/vc6, the ledger and the stage-1 branch (image_key). A commit that lands as it was verified has
the key its own verify stored, so the next pull request's base is usually there already; otherwise the base is
built in a worktree of its own. Equal keys: nothing is linked, the image cannot differ.

What runs where (docs/github-plan.md 4.5.5). The build and the link run the verify worktree's tools, as verify.py does:
master's, or after the gate a maintainer's approval. The comparison runs this checkout's (master's) with its
symbols.json. The pull request's C++ reaches the VM's compiler, and now its linker; the image is read as data on the
host and never started. The stand-ins come from origin/build/2004-02-05, which is not master: stage1_ref pins one
commit of it and refuses it unless its change to tools/ is only source names added to libdefs.py, so nothing of that
branch runs here.

Stale stand-ins (a stand-in file the pull request changed) link with --allow-stale, and the report names them.
"""
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import threading
import time

HERE = os.path.dirname(os.path.abspath(__file__))
SELF = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import wt  # noqa: E402
sys.path.insert(1, os.path.join(SELF, 'tools', 're'))
import residuecmp  # noqa: E402

CACHE = os.path.join(wt.ROOT, '.work', 'verify', 'image')
KEEP = 8                        # images kept (about 20 MB each with the map)
TIMEOUT = 35 * 60               # seconds for the whole step, well inside verify_watch.py's VERIFY_TIMEOUT
STAGE1 = 'refs/remotes/origin/build/2004-02-05'
LIBDEFS = 'tools/vc6/libdefs.py'
INPUTS = ('mss32', 'authlogin', 'binkw32')      # import libraries made on this host once, in the main tree's build/
NOT_BUILT = {'docs', 'tools', 'tests', '.github', '.claude'}    # top-level folders no exact image is made from
# a line the stage-1 branch may add to libdefs.py: a comment or one source name of a tuple
DATA_LINE = re.compile(r"^\s*(#.*|'[\w./-]+\.(cpp|c)',)?\s*$", re.I)
SOURCE = re.compile(r'^(?!tools/|\.github/).*\.(cpp|c|h|hpp|inl)$', re.I)
STALE = re.compile(r'changed \d+ stand-in file\(s\) since the merge base .*?: (.*?); the stand-in on .*linked anyway')
SHOWN = 40                      # functions listed in the comment, each way


class Skip(Exception):
    """Why there is no comparison, for the report."""


def stage1_problem(files, patch):
    """Why the stage-1 branch's own changes may not be used here, or None. FILES: the paths it changes (docs/ left
    out); PATCH: its diff of tools/."""
    odd = [p for p in files if p != LIBDEFS and not SOURCE.match(p)]
    if odd:
        return 'it changes ' + ', '.join(odd[:3])
    body = False
    for l in patch.splitlines():
        if l.startswith('diff --git'):
            body = False
        elif l.startswith('@@'):
            body = True
        elif body and (l.startswith('-') or l.startswith('+') and not DATA_LINE.match(l[1:])):
            return f'its {LIBDEFS} holds more than added source names: {l[:80]}'
    return None


def stage1_ref(rev):
    """The stage-1 branch's commit, fetched, pinned by its hash and checked against REV's tree."""
    f = wt.git('fetch', '-q', 'origin', f'+refs/heads/build/2004-02-05:{STAGE1}', check=False)
    if f.returncode:
        raise Skip('build/2004-02-05 could not be fetched')
    sha = wt.rev(STAGE1)
    base = wt.git('merge-base', rev, sha).strip()
    files = [p for p in wt.git('diff', '--name-only', '--no-renames', base, sha).splitlines() if not p.startswith('docs/')]
    why = stage1_problem(files, wt.git('diff', '--no-renames', '--no-ext-diff', base, sha, '--', 'tools'))
    if why:
        raise Skip(f'build/2004-02-05 ({sha[:9]}) is not used: {why}')
    return sha


def key_of(entries, extra):
    """The cache key: ENTRIES, a tree's `git ls-tree` lines without the folders and documents no image is made from,
    and EXTRA strings."""
    kept = []
    for l in entries:
        name = l.split('\t', 1)[1]
        if name not in NOT_BUILT and not name.lower().endswith('.md'):
            kept.append(l)
    return hashlib.sha256('\n'.join(sorted(kept) + list(extra)).encode()).hexdigest()[:20]


def image_key(tree, commit, stage1):
    """What the exact image of TREE (a tree or commit; COMMIT the one it is checked out from) is made of."""
    parts = [f'{p} {wt.git("rev-parse", f"{tree}:{p}").strip()}'
             for p in ('tools/vc6', 'tools/re/rsrc.py', 'docs/data/imports')]
    return key_of(wt.git('ls-tree', tree).splitlines(),
                  parts + [stage1, wt.git('merge-base', commit, stage1).strip()])


def worktree_tree(path):
    """The tree of worktree PATH with the ledger as it stands there (the verify rewrote it): the tree it lands as."""
    d = tempfile.mkdtemp(prefix='enb-image-')
    try:
        env = dict(os.environ, GIT_INDEX_FILE=os.path.join(d, 'index'))
        wt.git('read-tree', 'HEAD', cwd=path, env=env)
        wt.git('add', '-A', '--', 'docs/data/imports', cwd=path, env=env)
        return wt.git('write-tree', cwd=path, env=env).strip()
    finally:
        shutil.rmtree(d, ignore_errors=True)


def cached(key):
    d = os.path.join(CACHE, key)
    if not os.path.exists(os.path.join(d, 'meta.json')):
        return None
    os.utime(d)
    return d


def store(key, exe, meta):
    """Keep an image under KEY (written beside it and renamed, so a killed run leaves no half entry); prune."""
    dst = os.path.join(CACHE, key)
    os.makedirs(CACHE, exist_ok=True)
    tmp = tempfile.mkdtemp(prefix='tmp-', dir=CACHE)
    for f in (exe, os.path.splitext(exe)[0] + '.map'):
        shutil.copyfile(f, os.path.join(tmp, os.path.basename(f)))
    with open(os.path.join(tmp, 'meta.json'), 'w', encoding='utf-8', newline='\n') as f:
        json.dump(meta, f, indent=1)
    shutil.rmtree(dst, ignore_errors=True)
    os.rename(tmp, dst)
    prune(CACHE, KEEP)
    return dst


def prune(folder, keep):
    dirs = sorted((d.path for d in os.scandir(folder) if d.is_dir()), key=os.path.getmtime, reverse=True)
    for d in dirs[keep:]:
        shutil.rmtree(d, ignore_errors=True)


def link_notes(text):
    """(stale stand-in files, remarks that make the figure incomparable) of a client-exact link's output."""
    m = STALE.search(text)
    odd = []
    if 'installed LINK.EXE' in text:
        odd.append('linked with the installed LINK.EXE (its tools predate 39e258e04, or '
                   'mkenbcrt.py\'s build is missing on the host)')
    if 'a FULL link' in text:
        odd.append('stage 2 was a full link')
    return (m.group(1).split(', ') if m else []), odd


class Step:
    """verify_pr.py's handle: start(), then verified() when the verify worktree's ledger is written, then result();
    cancel() when there is nothing to report on. None of them raises."""

    def __init__(self, vf, base, pr, verify_log=None, libs=()):
        self.vf, self.base, self.pr = vf, base, pr
        self.verify_log, self.libs = verify_log, len(libs)
        self.end = time.time() + TIMEOUT
        self.ready, self.stop = threading.Event(), threading.Event()
        self.proc, self.out, self.t0, self.lease = None, {}, time.time(), []
        self.thread = threading.Thread(target=self._guarded, daemon=True)

    def start(self):
        self.thread.start()
        return self

    def verified(self):
        self.ready.set()

    def cancel(self):
        self.stop.set()
        self._kill()
        self.thread.join(60)

    def result(self):
        self.thread.join(max(0, self.end - time.time()) + 60)
        if self.thread.is_alive():
            self.cancel()
            return {'skipped': f'not finished after {TIMEOUT // 60} minutes'}
        return self.out

    # the thread
    def _guarded(self):
        try:
            self.out = self._run()
        except Skip as e:
            self.out = {'skipped': str(e)}
        except BaseException as e:      # noqa: BLE001 (report only: SystemExit of wt.git included)
            self.out = {'skipped': f'{type(e).__name__}: {str(e)[:300]}'}
        self.out['seconds'] = round(time.time() - self.t0)

    def _kill(self):
        p = self.proc
        if p and p.poll() is None:
            subprocess.run(['taskkill', '/PID', str(p.pid), '/T', '/F'], capture_output=True)

    def _wait(self, done):
        while not done():
            if self.stop.is_set():
                raise Skip('stopped')
            if time.time() > self.end:
                raise Skip(f'not finished after {TIMEOUT // 60} minutes')
            time.sleep(1)

    def _call(self, args, cwd, log, env, what, good=(0,)):
        """Run a tool to LOG; its output, or Skip when its exit status is not in GOOD."""
        if self.stop.is_set():
            raise Skip('stopped')
        with open(log, 'w', encoding='utf-8', newline='\n') as f:
            self.proc = subprocess.Popen([sys.executable, *args], cwd=cwd, stdin=subprocess.DEVNULL, stdout=f,
                                         stderr=subprocess.STDOUT, env=env)
        try:
            self._wait(lambda: self.proc.poll() is not None)
        finally:
            self._kill()
        with open(log, encoding='utf-8', errors='replace') as f:
            text = f.read()
        if self.proc.returncode not in good:
            raise Skip(f'{what} failed ({self.proc.returncode}): ' + ' / '.join(text.splitlines()[-2:])[:300])
        return text

    def _env(self, stage1):
        hosts = [h for h in os.environ.get('ENB_VC6_HOSTS', '').split(',') if h.strip()]
        env = dict(os.environ, ENB_STAGE1_REF=stage1)
        if hosts:
            env['ENB_VC6_HOSTS'] = hosts[-1]
        else:       # no library to verify, so verify_pr.py leased none: each command its own
            self.lease = ['--pool', '1', '--holder-pid', str(os.getpid())]
        return env

    def _build(self, tree, env, what):
        for d in INPUTS:
            shutil.copytree(os.path.join(wt.ROOT, 'build', d), os.path.join(tree, 'build', d), dirs_exist_ok=True)
        self._call(['tools/vc6/build.py', 'build', '--no-unresolved', *self.lease], tree, tree + '.image-build.log', env,
                   f'the {what}\'s build')

    def _link(self, tree, env, commit, key, what):
        text = self._call(['tools/vc6/build.py', 'link', '--program', 'client-exact', '--allow-stale', *self.lease], tree,
                          tree + '.image-link.log', env, f'the {what}\'s exact link')
        stale, odd = link_notes(text)
        if odd:
            raise Skip(f'the {what}\'s image is not comparable: ' + '; '.join(odd))
        exe = os.path.join(tree, 'build', 'programs', 'client-exact', 'client-exact.exe')
        return store(key, exe, {'commit': commit, 'stale': stale, 'stage1': env['ENB_STAGE1_REF']})

    def _figures(self, d, what):
        """(no-thunk summary, residue per function, meta) of a kept image, by this checkout's tools."""
        exe, tsv = os.path.join(d, 'client-exact.exe'), os.path.join(d, 'residue.tsv')
        env, summary = dict(os.environ), os.path.join(d, 'summary.json')
        for old in (summary, tsv):
            if os.path.exists(old):
                os.remove(old)          # only this run's figures are read
        # imagediff.py exits 1 for images that differ, and also when it crashes: then it wrote no summary
        self._call([os.path.join(SELF, 'tools', 're', 'imagediff.py'), '--ours', exe, '--out', d], SELF,
                   os.path.join(d, 'imagediff.log'), env, f'the {what}\'s imagediff.py', good=(0, 1))
        if not os.path.exists(summary):
            raise Skip(f'the {what}\'s imagediff.py wrote no summary')
        self._call([os.path.join(SELF, 'tools', 're', 'imageresidue.py'), '--ours', exe, '--tsv', tsv], SELF,
                   os.path.join(d, 'imageresidue.log'), env, f'the {what}\'s imageresidue.py')
        with open(summary, encoding='utf-8') as f:
            figure = json.load(f)['nothunk']
        with open(os.path.join(d, 'meta.json'), encoding='utf-8') as f:
            return figure, residuecmp.read(tsv), json.load(f)

    def _run(self):
        head = wt.rev('HEAD', cwd=self.vf)
        stage1 = stage1_ref(head)
        base_key = image_key(self.base, self.base, stage1)
        early = image_key(head, head, stage1)       # with the ledger the PR committed: the verify may write another
        if not self.libs and early == base_key:
            return {'same': True}
        env = self._env(stage1)
        if self.libs:
            self._wait(lambda: self.ready.is_set() or self._compiled() >= self.libs)
        built = not cached(early)
        if built:
            self._build(self.vf, env, 'head')
        self._wait(self.ready.is_set)
        key = image_key(worktree_tree(self.vf), head, stage1)
        if key == base_key:
            return {'same': True}
        new = cached(key)
        if not new:
            if not built:
                self._build(self.vf, env, 'head')
            new = self._link(self.vf, env, head, key, 'head')
        old = cached(base_key)
        was_cached = old is not None
        if not old:
            tree = wt.wt_path(f'pr{self.pr}') + '.base'
            if os.path.isdir(tree):
                wt.drop_worktree(tree)
            wt.git('worktree', 'add', '--detach', tree, self.base)
            try:
                wt.furnish(tree, libs=False, pseudo=False)
                self._build(tree, env, 'base')
                old = self._link(tree, env, self.base, base_key, 'base')
            finally:
                wt.drop_worktree(tree)
        fig0, res0, meta0 = self._figures(old, 'base')
        fig1, res1, meta1 = self._figures(new, 'head')
        worse, better = residuecmp.compare(res0, res1)
        return {'base_equal': fig0['equal_bytes'], 'head_equal': fig1['equal_bytes'], 'bytes': fig1['client_bytes'],
                'base_residue': residuecmp.total(res0), 'head_residue': residuecmp.total(res1),
                'worse': worse, 'better': better, 'base_stale': meta0['stale'], 'head_stale': meta1['stale'],
                'base_cached': was_cached}

    def _compiled(self):
        try:
            with open(self.verify_log, encoding='utf-8', errors='replace') as f:
                return sum(1 for l in f if l.startswith('compiled: '))
        except OSError:
            return 0


def text(res):
    """The report's lines for Step.result()."""
    if res.get('skipped'):
        return [f'Exact image (report only): no comparison, {res["skipped"]}.']
    if res.get('same'):
        return ['Exact image (report only): unchanged, nothing it is made from differs from the base.']
    delta = res['head_equal'] - res['base_equal']
    left0, left1 = (res['bytes'] - res[k] for k in ('base_equal', 'head_equal'))
    lines = [f'Exact image (report only, D332; no part of the verdict): no-thunk {res["base_equal"]:,} -> '
             f'{res["head_equal"]:,} of {res["bytes"]:,} bytes equal ({delta:+,}; {left0:,} -> {left1:,} left). '
             f'Functions: {len(res["better"])} better, {len(res["worse"])} worse'
             + ('; the figure also counts data, imports and relocations.' if delta else '.')]
    if res['head_stale']:
        lines += ['', 'Linked with `--allow-stale`: ' + ', '.join(f'`{p}`' for p in res['head_stale'])
                  + ' changed and the stage-1 stand-in on build/2004-02-05 does not carry it yet (the coordinator '
                  'does that), so figures near these files are provisional.']
    elif res['base_stale']:
        lines += ['', 'The base was linked with `--allow-stale`: ' + ', '.join(f'`{p}`' for p in res['base_stale']) + '.']
    for title, word, rows in (('Worse', 'WORSE', res['worse']), ('Better', 'better', res['better'])):
        if rows:
            lines += ['', f'<details><summary>{title} (unequal bytes outside thunk references, base -> head): '
                          f'{len(rows)}</summary>', '', '```']
            lines += [residuecmp.line(word, r)[:120] for r in rows[:SHOWN]]
            lines += [f'... {len(rows) - SHOWN} more'] if len(rows) > SHOWN else []
            lines += ['```', '</details>']
    return lines
