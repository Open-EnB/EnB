"""Blind naming votes for the names nothing in client.exe settles (D56 score 1 in docs/data/names-review.md).

One request per source file: the brief, the file, its paired header / source, and excerpts of the OTHER
reconstructed files that use the names asked about (callers; our source only, never Ghidra pseudocode). The worker
proposes a name for every score-1 name listed. Two different models vote blind; a name both give (after canon())
is agreed and may become NAME 2 ("describes what the code does"). A vote is never evidence of retail's spelling:
names on a thunk slot still go through tools/re/thunknames first.

The pilot's measure: `jobs --mask K` also hides K names per file that ARE known (method names of the file's own
definitions, no `Unknown` in them) behind fresh `Unknown_XXXXXX` placeholders, everywhere in the context; `report`
counts how many the model gives back (recall on masked names) next to the self-agreement of two seeds.

  python tools/re/namevote.py jobs    --tag T [--files 20] [--mask 3] [--seed 0] [--max-names 40] [--max-tokens 30000]
  python tools/re/namevote.py jobs    --tag T --since REV       only the app/ files changed since REV (every one of
                                                                them: the weekly second vote over the merged PRs)
  python tools/re/namevote.py propose --tag T [--samples 2] [--mode off] [--parallel 8] [--url U] [--model M]
  python tools/re/namevote.py batch-submit --tag T --voter sonnet --model claude-sonnet-5-5 [--effort low] [--samples 2]
  python tools/re/namevote.py batch-fetch  --tag T --voter sonnet [--wait 1]     (Anthropic Message Batches API)
  python tools/re/namevote.py report  --tag T
  python tools/re/namevote.py hash    --tag T [--perm 200]      every vote and its spellings against the thunk order
  python tools/re/namevote.py export  --tag T1,T2 [--out DIR]   the apply lists for whoever renames the source:
                                                                hits.tsv (the hash's), agree.tsv (both models give
                                                                the name), agree-same-model.tsv (one model twice)
Scratch: .work/namevote/<tag>/ (jobs.jsonl, votes.jsonl, report.md). Tokens are estimated at 2.7 characters each
when cutting contexts; `propose` records the server's own counts.
"""
import argparse
import collections
import csv
import json
import os
import random
import re
import subprocess
import sys
import threading
import time
import urllib.error
import urllib.request

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
REVIEW = os.path.join(REPO, 'docs', 'data', 'names-review.md')
TREES = ('app', 'libs')
EXT = ('.cpp', '.h', '.inl')
CPT = 2.7            # characters per token, measured on the pilot (13,373 tokens for 36.1 kB)

BRIEF = """You are helping reconstruct the C++ source of Westwood's Earth & Beyond game client (2002, Visual C++ 6).
The code below is our reconstruction. Some names in it are neutral placeholders because the original name is not
known: `Unknown_437070` (a function or global, named by its address), `Unknown_7C` (a method), `m_Unknown7C` (a
member), `Unknown458C10Class` (a class). Your job: propose the name a Westwood programmer most likely gave each
name in the list at the end, from what the code does and how it is used.

Rules:
- Follow the naming style of the named code around it: methods and functions are `Capitalized_With_Underscores`
  (`Get_Name`, `Set_Position`, `Is_Visible`, `On_Frame_Update`), classes end in `Class` (`RadarIconDataClass`),
  members are `CamelCase` or the style their class already uses, globals often start with `The` or `_`.
- Name what the code does. Do not put an address, an offset or the word Unknown in a name.
- One answer per listed name, each judged by itself. If the context does not show what the thing does, answer
  with "new": "" (an empty string). A wrong name costs more than no name.
- A listed name that already describes its use well may be returned unchanged.
- "why" is at most 15 words and names the evidence (a call, a string, a field use).

Answer with JSON only, in the form required: every listed name exactly once, with its "new" name (or ""),
"confidence" ("high", "medium" or "low") and "why"."""

ROW = {'type': 'object',
       'properties': {'new': {'type': 'string'},    # '' declines: Anthropic's API allows 16 nullable fields a schema
                      'confidence': {'type': 'string', 'enum': ['high', 'medium', 'low']},
                      'why': {'type': 'string'}},
       'required': ['new', 'confidence', 'why'], 'additionalProperties': False}


def schema_for(listed):
    """One required key per listed name: the answer cannot skip a name or add one (the p2 pilot's array form
    left up to 10 names unanswered and 6 rows for names nobody asked, per seed)."""
    return {'type': 'object', 'required': ['names'], 'additionalProperties': False,
            'properties': {'names': {'type': 'object', 'properties': {n: ROW for n in listed},
                                     'required': list(listed), 'additionalProperties': False}}}


SCHEMA_ANY = {'type': 'object', 'required': ['names'], 'additionalProperties': False,
              'properties': {'names': {'type': 'array', 'items': dict(
                  ROW, properties=dict(ROW['properties'], old={'type': 'string'}), required=['old'] + ROW['required'])}}}


def schema_rows(listed):
    """The array form, for Anthropic's API: it refuses schema_for's form above 16 names or so ("The compiled
    grammar is too large"). A row per name is then the brief's word only; `report` counts what is missing."""
    row = dict(ROW, properties=dict(ROW['properties'], old={'type': 'string', 'enum': list(listed)}),
               required=['old'] + ROW['required'])
    return {'type': 'object', 'required': ['names'], 'additionalProperties': False,
            'properties': {'names': {'type': 'array', 'items': row}}}


def work(tag, *parts):
    p = os.path.join(REPO, '.work', 'namevote', tag, *parts)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    return p


def canon(name):
    """Spelling variants of one name fold together: case, underscores, a `Class` / `Struct` suffix, `m_`."""
    if not name:
        return ''
    n = re.sub(r'\Am_', '', name)
    n = re.sub(r'(Class|Struct)\Z', '', n)
    return n.replace('_', '').lower()


def words(name):
    n = re.sub(r'(Class|Struct)$', '', re.sub(r'^m_', '', name))
    return [w.lower() for w in re.findall(r'[A-Z]+(?![a-z])|[A-Z]?[a-z]+|\d+', n)]


def near(x, y):
    """Same words up to abbreviation and order of joining (`Set_SP_Cur` ~ `Set_SP_Current`, `Set_Rel_Vel` ~
    `Set_RelVel`), or one name's words all found in the other's with at most one word extra (`Get_Resolution` ~
    `Get_Device_Resolution`). A mechanical stand-in for "means the same": it misses synonyms."""
    a, b = words(x), words(y)
    if not a or not b or a[0] != b[0] and len(a) > 1 and len(b) > 1:
        return ''.join(a) == ''.join(b)

    def same(u, v):
        return u == v or (min(len(u), len(v)) >= 3 and (u.startswith(v) or v.startswith(u)))
    short, long_ = (a, b) if len(a) <= len(b) else (b, a)
    return len(long_) - len(short) <= 1 and all(any(same(u, v) for v in long_) for u in short)


def review_rows(score=(1,)):
    """{file: [names]} of the review list's rows with these scores, in file order."""
    out = collections.defaultdict(list)
    for line in open(REVIEW, encoding='utf-8'):
        if line.startswith('## Named by the thunk order'):
            break
        m = re.match(r'\| (\d) \| `([^`]+)` \| `([^`:]+):(\d+)` \|', line)
        if m and int(m.group(1)) in score and m.group(2) not in out[m.group(3)]:
            out[m.group(3)].append(m.group(2))
    return out


def read(path):
    try:
        return open(os.path.join(REPO, path), encoding='latin1').read()
    except OSError:
        return ''


def pair_of(path):
    base, ext = os.path.splitext(path)
    p = base + ('.h' if ext == '.cpp' else '.cpp')
    return p if os.path.exists(os.path.join(REPO, p)) else None


_SOURCES = None


def sources():
    """Every reconstructed source file: [(path, lines)]."""
    global _SOURCES
    if _SOURCES is None:
        _SOURCES = []
        for tree in TREES:
            for d, _, fs in os.walk(os.path.join(REPO, tree)):
                for f in sorted(fs):
                    if f.endswith(EXT):
                        p = os.path.relpath(os.path.join(d, f), REPO).replace(os.sep, '/')
                        _SOURCES.append((p, read(p).split('\n')))
    return _SOURCES


_INDEX = None


def index():
    """identifier -> [(file number, line number)] over sources(), in source order."""
    global _INDEX
    if _INDEX is None:
        _INDEX = collections.defaultdict(list)
        for fi, (_, lines) in enumerate(sources()):
            for li, line in enumerate(lines):
                for w in set(re.findall(r'[A-Za-z_]\w*', line)):
                    _INDEX[w].append((fi, li))
    return _INDEX


def uses(name):
    """Lines of the reconstructed sources that use `name`."""
    return len(index().get(name, ()))


def callers(names, skip, per_name=3, radius=5, budget=20000):
    """Excerpts of other files that use `names`: [(path, first line number, text, [names in it])], at most
    `per_name` per name and `budget` characters in all. `skip`: the files already given whole."""
    src = sources()
    hits = collections.defaultdict(list)                # (file, line) -> names
    for n in names:
        for at in index().get(n, ()):
            hits[at].append(n)
    left = collections.Counter({n: per_name for n in names})
    out, used = [], 0
    last = (-1, -1)
    want = set(names)
    for (fi, i) in sorted(hits):
        path, lines = src[fi]
        if path in skip or not any(left.values()):
            continue
        if not any(left[n] > 0 for n in hits[fi, i]) or (fi == last[0] and i <= last[1]):
            continue
        a, b = max(0, i - radius), min(len(lines), i + radius + 1)
        text = '\n'.join(lines[a:b])
        if used + len(text) > budget:
            return out
        inside = sorted(want & set(re.findall(r'[A-Za-z_]\w*', text)))
        for n in inside:
            left[n] -= 1
        out.append((path, a + 1, text, inside))
        used += len(text)
        last = (fi, b)
    return out


def pick_masks(path, text, k, rng, taken):
    """Up to k method names this file defines (`Class::Name(`), known and specific enough to test recall."""
    cands = []
    for m in re.finditer(r'\b([A-Za-z_]\w*)::([A-Z][A-Za-z0-9]*(?:_[A-Za-z0-9]+)+)\s*\(', text):
        cls, name = m.groups()
        if 'Unknown' in name or 'Unknown' in cls or len(name) < 8 or name in taken or name in cands:
            continue
        cands.append(name)
    rng.shuffle(cands)
    out = []
    for name in cands:
        n = uses(name)
        if 2 <= n <= 40:                              # used somewhere, and not every class's Get_Name
            out.append(name)
        if len(out) == k:
            break
    return out


def build_prompt(path, names, masks, untag=False, budget=20000):
    """-> (prompt text, context stats). `masks`: {real name: placeholder}. `untag`: the `// NAME n: evidence`
    comments are removed (the builder pass: they say why the builder chose the hidden name)."""
    pair = pair_of(path)
    files = [p for p in (pair if path.endswith('.cpp') else None, path, pair if path.endswith('.h') else None) if p]
    asked = list(names) + list(masks)
    exc = callers(asked, set(files), budget=budget) if budget else []

    def hide(text):
        if untag:
            text = re.sub(r'//\s*NAME\s+[1-5][^\n]*', '', text)
        for real, ph in masks.items():
            text = re.sub(r'(?<![A-Za-z0-9_])' + re.escape(real) + r'(?![A-Za-z0-9_])', ph, text)
        return text

    parts = []
    for p in files:
        parts.append(f'===== FILE {p} =====\n{hide(read(p))}')
    if exc:
        parts.append('===== USES IN OTHER FILES (excerpts) =====')
        for p, line, text, _ in exc:
            parts.append(f'--- {p}:{line} ---\n{hide(text)}')
    listed = list(names) + list(masks.values())
    random.Random(path).shuffle(listed)
    parts.append('===== NAMES TO PROPOSE =====\n' + '\n'.join(listed))
    prompt = '\n\n'.join(parts)
    with_use = {n for _, _, _, inside in exc for n in inside}
    return prompt, dict(files=files, excerpts=len(exc), names_with_excerpt=len(with_use & set(asked)),
                        tokens=int((len(BRIEF) + len(prompt)) / CPT)), listed


def changed_since(rev):
    """app/ source files that differ between `rev` and the working tree, untracked (not ignored) ones included."""
    def git(*args):
        return subprocess.run(('git',) + args, cwd=REPO, check=True, stdout=subprocess.PIPE).stdout.decode().split('\n')
    out = git('diff', '--name-only', rev, '--', 'app') + git('ls-files', '--others', '--exclude-standard', '--', 'app')
    return sorted({f for f in out if f.endswith(EXT) and os.path.exists(os.path.join(REPO, f))})


def cmd_jobs(a):
    rng = random.Random(a.seed)
    if a.since:                                         # every changed file, whatever its count of names
        a.files, a.min_names = 0, min(a.min_names, 1)
    rows = review_rows()
    brows = review_rows((2, 3))
    files = set()
    for f in set(rows) | (set(brows) if a.builder else set()):
        if not f.startswith('app/') or not f.endswith(EXT) or not os.path.exists(os.path.join(REPO, f)):
            continue
        cpp = f if f.endswith('.cpp') else pair_of(f)   # a header goes with its .cpp when it has one
        files.add(cpp or f)
    eligible = [f for f in sorted(files)
                if a.min_names <= len(rows.get(f, [])) + len(rows.get(pair_of(f) or '', []))
                or (a.min_names <= 1 and a.builder)]
    if a.file_list:
        only = set(open(a.file_list).read().split())
        eligible = [f for f in eligible if f in only]
    if a.since:
        changed = changed_since(a.since)
        only = {(f if f.endswith('.cpp') else pair_of(f)) or f for f in changed}    # a header goes with its .cpp
        eligible = [f for f in eligible if f in only]
        print(f'changed since {a.since}: {len(changed)} app/ source files, {len(only)} after pairing; '
              f'{len(eligible)} of them have a name of score 1{" - 3" if a.builder else ""} to ask about')
    rng.shuffle(eligible)
    by_method = slot_index()[1] if a.phase != 'all' else None
    n_phase = collections.Counter()
    used_ph = set()
    jobs, skipped = [], []
    for f in eligible:
        if a.files and len({j['file'] for j in jobs}) >= a.files:
            break
        file_start = len(jobs)
        names = list(rows.get(f, []))
        for h in ([pair_of(f)] if pair_of(f) else []):
            names += [n for n in rows.get(h, []) if n not in names]
        text = read(f) + read(pair_of(f) or '')
        masks = {}
        for real in pick_masks(f, text, a.mask, rng, set(names)):
            while True:
                ph = 'Unknown_%06X' % rng.randrange(0x401000, 0x9C0000, 0x10)
                if ph not in used_ph and ph not in text:
                    break
            used_ph.add(ph)
            masks[real] = ph
        chunks = [names[i:i + a.max_names] for i in range(0, len(names), a.max_names)]
        made = []
        for ci, chunk in enumerate(chunks):
            prompt, stats, listed = build_prompt(f, chunk, masks if ci == 0 else {})
            if stats['tokens'] > a.max_tokens:          # a long file goes without the other files' excerpts
                prompt, stats, listed = build_prompt(f, chunk, masks if ci == 0 else {}, budget=0)
            if stats['tokens'] > a.max_tokens:
                skipped.append((f, stats['tokens']))
                made = []
                break
            made.append(dict(id=f'{f}#{ci}', file=f, names=chunk, masks=masks if ci == 0 else {}, listed=listed,
                             prompt=prompt, **stats))
        jobs += made
        # the builder pass: this file's score 2-3 names (a builder's choice, most of them Opus's) hidden behind
        # placeholders in requests of their own, so the builder's name is one more blind vote to compare.
        # Not in the score-1 requests: hiding them there would take the context those names give.
        if a.builder and (made or not names):
            bn = []
            for p2 in [f] + ([pair_of(f)] if pair_of(f) else []):
                for n in brows.get(p2, []):
                    n = n.split('::')[-1].lstrip('~')
                    if re.fullmatch(r'[A-Za-z_]\w{4,}', n) and n not in bn and n not in masks and n not in names \
                            and 'Unknown' not in n and 1 <= len(re.findall(r'\b%s\b' % re.escape(n), text)) <= 60:
                        bn.append(n)
            for ci in range(0, len(bn), a.max_names):
                bm = {}
                for real in bn[ci:ci + a.max_names]:
                    while True:
                        ph = 'Unknown_%06X' % rng.randrange(0x401000, 0x9C0000, 0x10)
                        if ph not in used_ph and ph not in text:
                            break
                    used_ph.add(ph)
                    bm[real] = ph
                prompt, stats, listed = build_prompt(f, [], bm, untag=True)
                if stats['tokens'] > a.max_tokens:
                    prompt, stats, listed = build_prompt(f, [], bm, untag=True, budget=0)
                if stats['tokens'] <= a.max_tokens:
                    jobs.append(dict(id=f'{f}#b{ci // a.max_names}', file=f, names=[], masks={}, builder=bm,
                                     listed=listed, prompt=prompt, **stats))
        if by_method is not None:                       # --phase: the file's requests stay together
            mine = jobs[file_start:]
            testable = any(slots_of(by_method, n, j['prompt']) for j in mine
                           for n in list(j['names']) + list(j.get('builder', ())))
            n_phase['testable' if testable else 'rest'] += 1
            if testable != (a.phase == 'testable'):
                del jobs[file_start:]
    if by_method is not None:
        print(f'files with a function the hash can test: {n_phase["testable"]}, without: {n_phase["rest"]}')
    open(work(a.tag, 'skipped.txt'), 'w').write(''.join(f + '\n' for f, _ in skipped))
    with open(work(a.tag, 'jobs.jsonl'), 'w') as fo:
        for j in jobs:
            fo.write(json.dumps(j) + '\n')
    n_names = sum(len(j['names']) for j in jobs)
    n_mask = sum(len(j['masks']) for j in jobs)
    toks = [j['tokens'] for j in jobs] or [0]
    print(f'builder names hidden (score 2-3): {sum(len(j.get("builder", ())) for j in jobs)} in '
          f'{sum(1 for j in jobs if j.get("builder"))} requests of their own')
    print(f'jobs {len(jobs)} over {len({j["file"] for j in jobs})} files: {n_names} score-1 names, {n_mask} masked known '
          f'names; estimated input tokens {sum(toks)} (median {sorted(toks)[len(toks) // 2]}, max {max(toks)}); '
          f'names with a use in another file {sum(j["names_with_excerpt"] for j in jobs)} of {n_names + n_mask}; '
          f'files over the token cap skipped: {len(skipped)} {skipped[:5]}')
    print('wrote', work(a.tag, 'jobs.jsonl'))


def ask(a, job, seed, slot=None):
    body = dict(model=a.model, temperature=a.temperature, seed=seed,
                max_tokens=600 + 70 * len(job['listed']) + (0 if a.mode == 'off' else 6000),
                messages=[{'role': 'system', 'content': BRIEF}, {'role': 'user', 'content': job['prompt']}],
                response_format={'type': 'json_schema', 'json_schema': {'name': 'names', 'schema': schema_for(job['listed'])}},
                chat_template_kwargs=({'enable_thinking': False} if a.mode == 'off' else {'reasoning_effort': a.mode}))
    if slot is not None:
        body['id_slot'] = slot                        # llama-server: the same slot keeps this job's prompt
    req = urllib.request.Request(a.url, json.dumps(body).encode(), {'Content-Type': 'application/json'})
    t0 = time.time()
    for attempt in range(3):                          # 400: the request is over the slot's context (cut the job,
        try:                                          # no retry); 500: a fault, tried again twice
            r = json.load(urllib.request.urlopen(req, timeout=a.timeout))
            break
        except urllib.error.HTTPError as e:
            if e.code < 500 or attempt == 2:
                raise RuntimeError(f'HTTP {e.code}: {e.read()[:200]!r}')
            time.sleep(20 * (attempt + 1))
    msg = r['choices'][0]
    return dict(text=msg['message'].get('content') or '', finish=msg.get('finish_reason'), usage=r.get('usage', {}),
                seconds=round(time.time() - t0, 1))


def parse(text):
    """The answer's rows, or None when it is not the JSON asked for."""
    try:
        d = json.loads(text)
    except ValueError:
        m = re.search(r'\{.*\}', text, re.S)
        try:
            d = json.loads(m.group()) if m else None
        except ValueError:
            d = None
    if isinstance(d, dict) and isinstance(d.get('names'), dict):       # keyed form (schema_for)
        return [dict(r, old=k, new=r.get('new') or None) for k, r in d['names'].items() if isinstance(r, dict)]
    if not isinstance(d, dict) or not isinstance(d.get('names'), list):  # array form (pilot p2)
        return None
    return [dict(r, new=r.get('new') or None) for r in d['names'] if isinstance(r, dict) and isinstance(r.get('old'), str)]


def cmd_propose(a):
    jobs = [json.loads(line) for line in open(work(a.tag, 'jobs.jsonl'))]
    out_path = work(a.tag, f'votes-{a.voter}.jsonl')
    done = set()
    if os.path.exists(out_path):
        done = {(v['id'], v['seed']) for v in map(json.loads, open(out_path)) if not v.get('error')}
    # one unit of work per job, longest first: its seeds run one after the other on the worker's own slot, so
    # the slot still holds the prompt for the second seed (measured: the whole prompt comes from the cache)
    todo = [(j, [s for s in range(a.samples) if (j['id'], s) not in done]) for j in jobs]
    todo = sorted(((j, ss) for j, ss in todo if ss), key=lambda t: -t[0]['tokens'])
    print(f'{sum(len(ss) for _, ss in todo)} requests ({len(done)} done before), voter {a.voter}, mode {a.mode}, '
          f'parallel {a.parallel}')
    t0 = time.time()
    lock = threading.Lock()
    tot = collections.Counter()
    it = iter(todo)

    def worker(slot, fo):
        while True:
            with lock:
                js = next(it, None)
            if js is None:
                return
            j, ss = js
            for s in ss:
                try:
                    v = dict(id=j['id'], seed=s, voter=a.voter, **ask(a, j, a.seed + s, slot if a.pin_slots else None))
                except Exception as e:                # noqa: BLE001  (recorded, the run goes on)
                    v = dict(id=j['id'], seed=s, voter=a.voter, error=f'{type(e).__name__}: {e}'[:300])
                with lock:
                    fo.write(json.dumps(v) + '\n')
                    fo.flush()
                    u = v.get('usage', {})
                    tot['err'] += 'error' in v
                    tot['in'] += u.get('prompt_tokens', 0)
                    tot['out'] += u.get('completion_tokens', 0)
                    tot['cached'] += (u.get('prompt_tokens_details') or {}).get('cached_tokens', 0)

    with open(out_path, 'a') as fo:
        ts = [threading.Thread(target=worker, args=(k, fo)) for k in range(a.parallel)]
        for t in ts:
            t.start()
        for t in ts:
            t.join()
    n_err, tin, tout = tot['err'], tot['in'], tot['out']
    dt = time.time() - t0
    print(f'done in {dt:.0f} s: errors {n_err}, tokens in {tin} out {tout} '
          f'({tout / dt:.0f} output tokens / s overall), prompt tokens from the cache {tot["cached"]}; wrote {out_path}')


def cmd_batch_submit(a):
    """The same jobs to Anthropic's Message Batches API (half price, answers within a day). Needs the `anthropic`
    package and ANTHROPIC_API_KEY. The requests hold the brief and the job's prompt, nothing else."""
    import anthropic
    jobs = [json.loads(line) for line in open(work(a.tag, 'jobs.jsonl'))]
    state_path = work(a.tag, f'batch-{a.voter}.json')
    votes_path = work(a.tag, f'votes-{a.voter}.jsonl')
    done = set()
    if os.path.exists(votes_path):
        done = {(v['id'], v['seed']) for v in map(json.loads, open(votes_path)) if not v.get('error')}
    answered = collections.defaultdict(set)             # (job, seed) -> names answered
    if os.path.exists(votes_path):
        for v in map(json.loads, open(votes_path)):
            if not v.get('error'):
                answered[v['id'], v['seed']] |= {r['old'] for r in parse(v['text']) or ()}
    ids, reqs, est = {}, [], 0.0
    for k, j in enumerate(jobs):
        for s in range(a.samples):
            listed, prompt, part = j['listed'], j['prompt'], 0
            if a.missing:
                listed = [n for n in j['listed'] if n not in answered[j['id'], s]]
                if (j['id'], s) not in done or not listed:
                    continue
                head = prompt[:prompt.rindex('===== NAMES TO PROPOSE =====')]
                prompt, part = head + '===== NAMES TO PROPOSE =====\n' + '\n'.join(listed), 1
            elif (j['id'], s) in done:
                continue
            cid = f'j{k:05d}-s{s}'                       # custom_id: [a-zA-Z0-9_-]{1,64}
            ids[cid] = [j['id'], s, part]
            # ONE schema for every request: the API compiles a grammar per distinct schema, 50 a minute for the
            # organisation, and a batch of per-job schemas (the names as keys or as an enum) lost 948 of 1,564
            # requests to that limit (2026-11-28). The names a voter skips are asked again (--missing 1).
            schema = SCHEMA_ANY
            reqs.append(dict(custom_id=cid, params=dict(
                model=a.model, max_tokens=8000 + 70 * len(listed), system=BRIEF,
                messages=[{'role': 'user', 'content': prompt}],
                output_config={'effort': a.effort, 'format': {'type': 'json_schema', 'schema': schema}})))
            # Sonnet counts about 1.75 tokens per token of the estimate (pilots p2, p3); batch $1 / $5 per MTok
            est += (len(BRIEF) + len(prompt)) / CPT * 1.75 / 1e6 * 1.0 + (300 + 45 * len(listed)) / 1e6 * 5.0
    print(f'{len(reqs)} requests, estimated ${est:.2f}')
    if est > a.max_usd:
        sys.exit(f'over --max-usd {a.max_usd}: nothing sent')
    if not reqs:
        return
    client = anthropic.Anthropic()
    st = json.load(open(state_path)) if os.path.exists(state_path) else dict(batches=[])
    if 'batches' not in st:
        st = dict(batches=[dict(batch=st['batch'], ids=st['ids'], fetched=True)])
    for i in range(0, len(reqs), 600):                  # a batch holds 256 MB
        part = reqs[i:i + 600]
        b = client.messages.batches.create(requests=part)
        st['batches'].append(dict(batch=b.id, model=a.model, effort=a.effort,
                                  ids={r['custom_id']: ids[r['custom_id']] for r in part}))
        json.dump(st, open(state_path, 'w'))
        print(f'submitted {len(part)} requests as {b.id} ({b.processing_status})')
    print('wrote', state_path)


def cmd_batch_fetch(a):
    """Every batch of the voter not fetched yet, appended to its votes (a failed request stays for batch-submit
    to send again; an answer to the missing names is one more row of the same job and sample)."""
    import anthropic
    state_path = work(a.tag, f'batch-{a.voter}.json')
    st = json.load(open(state_path))
    client = anthropic.Anthropic()
    votes_path = work(a.tag, f'votes-{a.voter}.jsonl')
    n = collections.Counter()
    for bt in st['batches']:
        if bt.get('fetched'):
            continue
        while True:
            b = client.messages.batches.retrieve(bt['batch'])
            c = b.request_counts
            print(f'{bt["batch"]} {b.processing_status}: processing {c.processing}, succeeded {c.succeeded}, '
                  f'errored {c.errored}, expired {c.expired}, canceled {c.canceled}', flush=True)
            if b.processing_status == 'ended' or not a.wait:
                break
            time.sleep(120)
        if b.processing_status != 'ended':
            continue
        with open(votes_path, 'a') as fo:
            for r in client.messages.batches.results(bt['batch']):
                jid, s = bt['ids'][r.custom_id][:2]
                v = dict(id=jid, seed=s, voter=a.voter, seconds=0)
                if r.result.type == 'succeeded':
                    m = r.result.message
                    u = m.usage
                    v.update(text=''.join(x.text for x in m.content if x.type == 'text'),
                             finish='length' if m.stop_reason == 'max_tokens' else m.stop_reason,
                             usage=dict(prompt_tokens=u.input_tokens + (u.cache_read_input_tokens or 0)
                                        + (u.cache_creation_input_tokens or 0), completion_tokens=u.output_tokens))
                    n['in'] += v['usage']['prompt_tokens']
                    n['out'] += u.output_tokens
                else:
                    v['error'] = f'{r.result.type}: {getattr(r.result, "error", "")}'[:300]
                n[r.result.type] += 1
                fo.write(json.dumps(v) + '\n')
        bt['fetched'] = True
        json.dump(st, open(state_path, 'w'))
    print(f'results {dict(n)}, about ${n["in"] / 1e6 + n["out"] * 5 / 1e6:.2f}; wrote {votes_path}')


DECOR = re.compile(r'^\?(?P<m>[A-Za-z_]\w*?)@(?:(?P<c>[A-Za-z_]\w*)@)?@(?P<rest>.*)$')


def slot_index():
    """(state, {source method name: [(slot index, class or None)]}) of the functions the hash can test: a slot
    between two confirmed anchors whose decorated name we hold, free or of a class with a confirmed anchor."""
    sys.path.insert(0, os.path.join(REPO, 'tools', 're', 'thunknames'))
    from gapguess import State, class_of
    st = State()
    known = collections.Counter(class_of(st.names[i]) for i in st.ai)
    by_method = collections.defaultdict(list)
    for i, n in enumerate(st.names):
        m = n and i not in st.onset and st.window(i) and DECOR.match(n)
        if m and (not m.group('c') or (known[m.group('c')] and 'Unknown' not in m.group('c'))):
            by_method[m.group('m')].append((i, m.group('c')))
    return st, by_method


def slots_of(by_method, old, prompt):
    return [i for i, c in by_method.get(old.split('::')[-1], ()) if c is None or c in prompt]


def cmd_hash(a):
    """Every vote of every voter against LINK's thunk order (docs/binary.md §5.11), with its other spellings
    (thunknames/abbrev.py: abbreviations, case styles). Only a name with ONE unknown can be tested: a function
    with a thunk slot between two confirmed anchors whose decorated name we hold (so its signature), free or a
    method of a class with a confirmed anchor. Members, locals, globals and inlined functions have no slot.
    A slot's near part is about 3e-4 of the buckets, so every candidate tried counts: the report gives each hit
    its chance (candidates x forms x near part) and the salted null's expected false hits, for the votes alone
    and for votes + spellings. Writes .work/namevote/<tag>/hash.tsv; changes nothing in docs/data."""
    import numpy as np
    st, by_method = slot_index()
    import permnull
    import tier2_eval
    from abbrev import spellings
    from gapguess import bk, prob
    tier2_eval.CONST = True
    jobs = {j['id']: j for j in map(json.loads, open(work(a.tag, 'jobs.jsonl')))}
    cands = collections.defaultdict(dict)              # slot index -> {candidate: {voter/seed}}
    asked = mapped = 0
    for fn in sorted(os.listdir(work(a.tag, ''))):
        if not fn.startswith('votes-'):
            continue
        for v in map(json.loads, open(work(a.tag, fn))):
            rows = None if 'error' in v else parse(v['text'])
            j = jobs[v['id']]
            hidden = {ph: real for real, ph in list(j['masks'].items()) + list(j.get('builder', {}).items())}
            for r in rows or ():
                old = hidden.get(r['old'], r['old']).split('::')[-1]
                if r['old'] not in j['listed'] or not r['new'] or not re.fullmatch(r'[A-Za-z_]\w*', r['new']):
                    continue
                asked += 1
                slots = slots_of(by_method, old, j['prompt'])
                mapped += bool(slots)
                for i in slots:
                    cands[i].setdefault(r['new'], set()).add(f'{v["voter"]}/{v["seed"]}')
    salt = permnull.salts(a.perm, a.seed)

    def renamed(name, m):
        return '?' + m + name[DECOR.match(name).end('m'):]

    out, null = [], collections.Counter()
    n_try = collections.Counter()
    for i, votes in sorted(cands.items()):
        nm = st.names[i]
        lo, hi, nlo, nhi = st.window(i)
        forms = len(tier2_eval.variants(nm))
        tiers = {'vote': [m for m in votes if m != DECOR.match(nm).group('m')]}
        tiers['spelling'] = [s for m in tiers['vote'] for s in spellings(m)[1:]
                             if s not in tiers['vote'] and s != DECOR.match(nm).group('m')]
        tiers['spelling'] = list(dict.fromkeys(tiers['spelling']))
        tried = 0
        for tier in ('vote', 'spelling'):
            tried += len(tiers[tier])
            n_try[tier] += len(tiers[tier])
            for m in tiers[tier]:
                h = np.zeros(len(salt), dtype=bool)
                for vname in tier2_eval.variants(renamed(nm, m + permnull.MARK)):
                    b = permnull.buckets(vname, salt)
                    h |= (b >= nlo) & (b <= nhi)
                null[tier] += float(h.mean())
                hit = next((x for x in tier2_eval.variants(renamed(nm, m)) if nlo <= bk(x) <= nhi), None)
                if hit:
                    src = next((k for k in tiers['vote'] if m in spellings(k)), m)
                    out.append([f'0x{st.table[i][0]:X}', nm, hit, tier, m, src, ' '.join(sorted(votes.get(src, ()))),
                                f'{tried * forms * prob(nlo, nhi):.2g}'])
    with open(work(a.tag, 'hash.tsv'), 'w', newline='') as fo:
        w = csv.writer(fo, delimiter='\t', lineterminator='\n')
        w.writerow(['slot', 'ours', 'near name', 'tier', 'candidate', 'from vote', 'voters', 'chance'])
        w.writerows(out)
    print(f'votes with a name {asked}, for a function with a testable slot {mapped}; slots tested {len(cands)}')
    for tier in ('vote', 'spelling'):
        k = sum(r[3] == tier for r in out)
        print(f'{tier}: candidates {n_try[tier]}, near hits {k}, the salted null expects {null[tier]:.2f} false')
    for r in out[:a.show]:
        print(f'  {r[3]:8} {r[1]} -> {r[4]} (vote {r[5]}; {r[6]}; chance {r[7]})')
    print('wrote', work(a.tag, 'hash.tsv'))


def tag_votes(tag):
    """(jobs by id, {job id: {listed name: {voter/seed: row}}}) of a tag; a later answer of the same sample (a
    retry, batch-submit --missing) replaces the earlier one, as in `report`."""
    jobs = {j['id']: j for j in map(json.loads, open(work(tag, 'jobs.jsonl')))}
    got = collections.defaultdict(lambda: collections.defaultdict(dict))
    for fn in sorted(os.listdir(work(tag, ''))):
        if not fn.startswith('votes-'):
            continue
        for v in map(json.loads, open(work(tag, fn))):
            rows = None if 'error' in v else parse(v['text'])
            j = jobs.get(v['id'])
            for r in (rows or ()) if j else ():
                if r['old'] in j['listed']:
                    got[v['id']][r['old']][f'{v["voter"]}/{v["seed"]}'] = r
    return jobs, got


def classes_declaring(name, files):
    """Classes of `files` that declare or define `name` (a line scan: the last `class X` / `struct X` opened above
    a header line that has the name, and every `X::name` qualifier). More than one: the listed name stands for
    several declarations."""
    out = set()
    word = re.compile(r'(?<![A-Za-z0-9_])' + re.escape(name) + r'(?![A-Za-z0-9_])')
    for p in files:
        cur = None
        for line in read(p).split('\n'):
            m = re.match(r'\s*(?:class|struct)\s+([A-Za-z_]\w*)[^;]*$', line)
            if m:
                cur = m.group(1)
            if not word.search(line.split('//')[0]):
                continue
            q = re.findall(r'([A-Za-z_]\w*)::~?' + re.escape(name) + r'(?![A-Za-z0-9_])', line)
            out.update(q)
            if not q and p.endswith(('.h', '.inl')) and cur:
                out.add(cur)
    return out


def best_spelling(old, raws):
    """The most common raw spelling; ties go to Westwood's style for the old name's shape, else the first seen."""
    n = collections.Counter(raws)
    top = [r for r in dict.fromkeys(raws) if n[r] == max(n.values())]
    o = re.sub(r'\Am_', '', old.split('::')[-1])
    if o[:1].islower():
        style = r'[a-z]\w*'
    elif '_' in o:
        style = r'[A-Z][A-Za-z0-9]*(?:_[A-Z0-9][A-Za-z0-9]*)+'
    else:
        style = r'(?:m_)?[A-Z][A-Za-z0-9]*'
    return next((r for r in top if re.fullmatch(style, r)), top[0])


def cmd_export(a):
    """The apply lists of one or more tags, for the coordinator who renames the source. hits.tsv: the names the
    thunk order takes (hash.tsv's `vote` rows, one row a slot and near name). agree.tsv: a name at least one sample
    of each model gives (after canon()) for a listed name or a hidden builder's name. agree-same-model.tsv: a name
    two samples of one model give and no sample of the other. Masked known names are left out (recall probes).
    Changes nothing in docs/data."""
    out_dir = a.out or os.path.join(REPO, '.work', 'namevote', 'apply')
    os.makedirs(out_dir, exist_ok=True)
    st, by_method = slot_index()
    ident = re.compile(r'[A-Za-z_]\w*\Z')
    hits = collections.OrderedDict()                   # (slot, near name) -> row parts
    hit_names = collections.defaultdict(set)           # (job file, old method) -> canon of the names that hit
    rows = {'agree.tsv': [], 'agree-same-model.tsv': []}
    n_skip = collections.Counter()
    for tag in a.tag.split(','):
        hp = work(tag, 'hash.tsv')
        newest = max(os.path.getmtime(work(tag, f)) for f in os.listdir(work(tag, '')) if f.startswith('votes-'))
        if not os.path.exists(hp) or os.path.getmtime(hp) < newest:
            log = os.path.join(REPO, '.work', 'log', f'namevote-{tag}-hash.log')
            print(f'{tag}: hash.tsv is older than the votes, running hash again (log {log})')
            with open(log, 'w') as fo:
                subprocess.run([sys.executable, os.path.abspath(__file__), 'hash', '--tag', tag, '--perm', str(a.perm)],
                               cwd=REPO, check=True, stdout=fo, stderr=subprocess.STDOUT)
        jobs, got = tag_votes(tag)
        slot_at = {f'0x{st.table[i][0]:X}': i for i in range(len(st.table))}
        src = collections.defaultdict(set)             # (slot index, canon of the name) -> job files
        for jid, per in got.items():
            j = jobs[jid]
            hidden = {ph: real for real, ph in list(j['masks'].items()) + list(j.get('builder', {}).items())}
            for listed, by in per.items():
                old = hidden.get(listed, listed).split('::')[-1]
                for r in by.values():
                    if r['new'] and ident.match(r['new']):
                        for i in slots_of(by_method, old, j['prompt']):
                            src[i, canon(r['new'])].add(j['file'])
        for r in csv.DictReader(open(hp), delimiter='\t'):
            if r['tier'] != 'vote':
                continue
            mo, mn = DECOR.match(r['ours']), DECOR.match(r['near name'])
            h = hits.setdefault((r['slot'], r['near name']), dict(
                slot=r['slot'], cls=mo.group('c') or '', old=mo.group('m'), new=mn.group('m'), dec=r['near name'],
                kind='new' if 'Unknown' in mo.group('m') else 'correction', voters=set(), chance=r['chance'],
                tags=[], files=set()))
            h['voters'].update(r['voters'].split())
            h['tags'] += [tag] if tag not in h['tags'] else []
            h['files'] |= src.get((slot_at[r['slot']], canon(r['from vote'])), set())
            for f in h['files']:
                hit_names[f, mo.group('m')].add(canon(mn.group('m')))
        for jid, j in jobs.items():
            files = j['files']
            for listed in j['listed']:
                real = next((k for k, ph in j['masks'].items() if ph == listed), None)
                if real:
                    continue                            # a masked known name
                breal = next((k for k, ph in j.get('builder', {}).items() if ph == listed), None)
                old, kind = (breal, 'builder') if breal else (listed, 'score1')
                votes = got.get(jid, {}).get(listed, {})
                ans = {k: r['new'] for k, r in votes.items() if r['new'] and ident.match(r['new'])}
                groups = collections.defaultdict(list)
                for k in sorted(ans):
                    groups[canon(ans[k])].append(k)
                cross = [g for g, ks in groups.items() if len({k.split('/')[0] for k in ks}) > 1]
                same = [g for g, ks in groups.items() if len(ks) > 1 and g not in cross]
                pick, name = (cross, 'agree.tsv') if cross else (same, 'agree-same-model.tsv')
                if not pick:
                    continue
                g = max(pick, key=lambda x: len(groups[x]))
                ks = groups[g]
                new = best_spelling(old, [ans[k] for k in ks])
                last = old.split('::')[-1]
                hit = hit_names.get((j['file'], last), set())
                multi = bool(re.search(r'[,\s]', listed))
                ncls = 0 if multi else len(classes_declaring(last.lstrip('~'), files))
                amb = 'several names in one key' if multi else f'{ncls} classes' if ncls > 1 else ''
                if hit and (g in hit or not amb):
                    n_skip[name] += 1                   # hits.tsv has it
                    continue
                testable = bool(slots_of(by_method, old, j['prompt'])) and not multi
                rows[name].append([
                    j['file'], old, kind, new, 'keep' if g == canon(last) else 'rename',
                    'all' if len(ks) == len(ans) else 'cross' if cross else 'same', ' '.join(ks),
                    '; '.join(f'{ans[k]} ({k})' for k in sorted(ans) if k not in ks) +
                    ''.join(f'; - ({k})' for k in sorted(votes) if k not in ans),
                    ' '.join(f'{k}:{votes[k].get("confidence", "?")}' for k in ks),
                    'hit for another class' if hit else 'miss' if testable else 'untestable', amb, tag])
    slots = collections.Counter(k[0] for k in hits)
    with open(os.path.join(out_dir, 'hits.tsv'), 'w', newline='') as fo:
        w = csv.writer(fo, delimiter='\t', lineterminator='\n')
        w.writerow(['slot', 'class', 'old', 'new', 'new decorated', 'kind', 'voters', 'chance', 'tag', 'files', 'conflict'])
        for (slot, _), h in hits.items():
            w.writerow([slot, h['cls'], h['old'], h['new'], h['dec'], h['kind'], ' '.join(sorted(h['voters'])), h['chance'],
                        ','.join(h['tags']), ' '.join(sorted(h['files'])), 'conflict' if slots[slot] > 1 else ''])
    hk = collections.Counter(h['kind'] for h in hits.values())
    print(f'hits.tsv: {len(hits)} rows over {len(slots)} slots ({dict(hk)}), slots with two near names '
          f'{sum(n > 1 for n in slots.values())}, source files {len(set().union(*[h["files"] for h in hits.values()]) if hits else ())}')
    touched = set().union(*[h['files'] for h in hits.values()]) if hits else set()
    for name, rr in rows.items():
        with open(os.path.join(out_dir, name), 'w', newline='') as fo:
            w = csv.writer(fo, delimiter='\t', lineterminator='\n')
            w.writerow(['file', 'old', 'kind', 'new', 'action', 'strength', 'agreeing', 'others', 'confidence', 'hash',
                        'ambiguous', 'tag'])
            w.writerows(rr)
        c = collections.Counter((r[2], r[4], r[5]) for r in rr)
        print(f'{name}: {len(rr)} rows over {len({r[0] for r in rr})} files; left out as hits.tsv has them {n_skip[name]}')
        for k in sorted(c):
            print(f'  {k[0]:8} {k[1]:6} {k[2]:5} {c[k]}')
        print(f'  hash: {dict(collections.Counter(r[9] for r in rr))}; ambiguous: '
              f'{dict(collections.Counter(r[10].split(" ", 1)[-1] if r[10] else "no" for r in rr))}')
        if name == 'agree.tsv':
            touched |= {r[0] for r in rr}
    print(f'distinct source files touched by hits.tsv + agree.tsv: {len(touched)}; wrote {out_dir}')


def cmd_report(a):
    jobs = {j['id']: j for j in map(json.loads, open(work(a.tag, 'jobs.jsonl')))}
    votes = collections.defaultdict(dict)             # (voter, seed) -> {job id: {old: row}}
    bad = collections.Counter()
    usage = collections.Counter()
    for fn in sorted(os.listdir(work(a.tag, ''))):
        if not fn.startswith('votes-'):
            continue
        for v in map(json.loads, open(work(a.tag, fn))):
            key = (v['voter'], v['seed'])
            if 'error' in v:
                bad[key, 'request failed'] += 1
                continue
            rows = parse(v['text'])
            if rows is None:
                bad[key, 'not JSON' + (' (cut at max_tokens)' if v.get('finish') == 'length' else '')] += 1
                continue
            j = jobs[v['id']]
            got = {r['old']: r for r in rows if r['old'] in j['listed']}
            bad[key, 'rows for names not asked'] += len(rows) - len(got)
            votes[key].setdefault(v['id'], {}).update(got)
            usage[key, 'in'] += v['usage'].get('prompt_tokens', 0)
            usage[key, 'out'] += v['usage'].get('completion_tokens', 0)
            usage[key, 's'] += v['seconds']
    lines = [f'# namevote pilot `{a.tag}`', '',
             f'{len(jobs)} requests over {len({j["file"] for j in jobs.values()})} files; '
             f'{sum(len(j["names"]) for j in jobs.values())} score-1 names, '
             f'{sum(len(j["masks"]) for j in jobs.values())} masked known names.', '']
    for key in sorted(votes):
        got = votes[key]
        n_ask = n_new = n_same = n_null = 0
        conf = collections.Counter()
        m_all = m_exact = m_near = m_null = 0
        mrows = []
        for jid, j in jobs.items():
            ans = got.get(jid, {})
            for n in j['names']:
                n_ask += 1
                r = ans.get(n)
                if not r:
                    continue
                if r['new'] is None:
                    n_null += 1
                elif canon(r['new']) == canon(n):
                    n_same += 1
                else:
                    n_new += 1
                    conf[r.get('confidence')] += 1
            for real, ph in j['masks'].items():
                m_all += 1
                r = ans.get(ph)
                new = r and r['new']
                if r and not new:
                    m_null += 1
                hit = bool(new) and canon(new) == canon(real)
                m_exact += hit
                nr = bool(new) and not hit and near(new, real)
                m_near += nr
                mrows.append((j['file'], real, new or '-', (r or {}).get('confidence', '-'),
                              'yes' if hit else 'near' if nr else ''))
        bad[key, 'names not answered'] = sum(len(set(j['listed']) - set(got.get(jid, {}))) for jid, j in jobs.items()
                                             if jid in got)
        lines += [f'## voter {key[0]}, seed {key[1]}', '',
                  f'- score-1 names: {n_ask} asked, {n_new} renamed ({dict(conf)}), {n_same} kept, {n_null} declined '
                  f'(null), {n_ask - n_new - n_same - n_null} unanswered',
                  f'- masked known names: {m_exact} of {m_all} given back exactly (after canon), {m_near} more near (abbreviation / one word), {m_null} declined',
                  f'- tokens in {usage[key, "in"]}, out {usage[key, "out"]}, request seconds summed {usage[key, "s"]:.0f}',
                  '- problems: ' + (', '.join(f'{k[1]} {n}' for k, n in sorted(bad.items()) if k[0] == key and n) or 'none'),
                  '', '| file | real name | proposed | confidence | exact |', '|---|---|---|---|---|']
        lines += [f'| `{f}` | `{real}` | `{new}` | {c} | {h} |' for f, real, new, c, h in mrows]
        lines.append('')
    nb = sum(len(j.get('builder', ())) for j in jobs.values())
    if nb:
        lines += ['## the builders\' names (score 2-3) as one more vote', '',
                  f'{nb} names hidden in requests of their own. Per voter: the builder\'s name given back.', '',
                  '| voter | answered | exact | near | another name | declined |', '|---|---|---|---|---|---|']
        for key in sorted(votes):
            c = collections.Counter()
            for jid, j in jobs.items():
                for real, ph in j.get('builder', {}).items():
                    r = votes[key].get(jid, {}).get(ph)
                    if not r:
                        continue
                    c['answered'] += 1
                    new = r['new']
                    c['declined' if not new else 'exact' if canon(new) == canon(real) else
                      'near' if near(new, real) else 'other'] += 1
            lines.append(f'| {key[0]} {key[1]} | {c["answered"]} | {c["exact"]} | {c["near"]} | {c["other"]} | {c["declined"]} |')
        # the voters against the builder: every voter agrees on a name that is not the builder's
        tot = collections.Counter()
        ex = []
        for jid, j in jobs.items():
            for real, ph in j.get('builder', {}).items():
                got = [(votes[k].get(jid, {}).get(ph) or {}).get('new') for k in sorted(votes)]
                if len(got) < 2 or not all(got):
                    continue
                tot['all answered'] += 1
                same = len({canon(g) for g in got}) == 1
                if same and canon(got[0]) == canon(real):
                    tot['all give the builder\'s name'] += 1
                elif same:
                    tot['all agree on another name'] += 1
                    if len(ex) < 25:
                        ex.append(f'`{real}` -> `{got[0]}`')
                elif any(canon(g) == canon(real) for g in got):
                    tot['some give the builder\'s name'] += 1
                else:
                    tot['none gives it, no agreement'] += 1
        lines += ['', 'Names every voter and sample answered: ' + ', '.join(f'{k} {n}' for k, n in tot.items()) + '.',
                  'All agree on another name: ' + ', '.join(ex), '']
    keys = sorted(votes)
    for i in range(len(keys)):
        for k in range(i + 1, len(keys)):
            both = agree = 0
            ex = []
            mk = collections.Counter()
            for jid, j in jobs.items():
                x, y = votes[keys[i]].get(jid, {}), votes[keys[k]].get(jid, {})
                for real, ph in j['masks'].items():
                    p, q = (x.get(ph) or {}).get('new'), (y.get(ph) or {}).get('new')
                    g = 'agree' if p and q and canon(p) == canon(q) else 'differ'
                    mk[g] += 1
                    mk[g, 'exact'] += any(z and canon(z) == canon(real) for z in (p, q))
                    mk[g, 'near'] += any(z and (canon(z) == canon(real) or near(z, real)) for z in (p, q))
                for n in j['names']:
                    p, q = (x.get(n) or {}).get('new'), (y.get(n) or {}).get('new')
                    if p and q and canon(p) != canon(n) and canon(q) != canon(n):
                        both += 1
                        if canon(p) == canon(q):
                            agree += 1
                            if len(ex) < 12:
                                ex.append(f'`{n}` -> `{p}`')
            lines += [f'## agreement {keys[i]} vs {keys[k]}', '',
                      f'{agree} of {both} names both renamed got the same name (after canon). Examples: ' + ', '.join(ex), '',
                      f'Masked known names: the two agree on {mk["agree"]}, of which {mk["agree", "exact"]} exact and '
                      f'{mk["agree", "near"]} exact or near; they differ on {mk["differ"]}, of which either is exact '
                      f'for {mk["differ", "exact"]} and exact or near for {mk["differ", "near"]}.', '']
    open(work(a.tag, 'report.md'), 'w').write('\n'.join(lines) + '\n')
    print('\n'.join(x for x in lines if x.startswith(('- ', '## ', '| ', 'Names every')) and '| `' not in x or ' of ' in x))
    print('wrote', work(a.tag, 'report.md'))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=('jobs', 'propose', 'report', 'hash', 'batch-submit', 'batch-fetch', 'export'))
    ap.add_argument('--tag', required=True, help='the run; export takes several, comma-separated')
    ap.add_argument('--since', help='jobs: only the app/ files changed since this revision (implies --files 0)')
    ap.add_argument('--out', help='export: the directory written (default .work/namevote/apply)')
    ap.add_argument('--files', type=int, default=20, help='jobs: files drawn (0: every file)')
    ap.add_argument('--min-names', type=int, default=3, help='jobs: score-1 names a file needs (1 with --files 0)')
    ap.add_argument('--phase', choices=('all', 'testable', 'rest'), default='all',
                    help='jobs: only the files with (testable) or without (rest) a function the hash can test')
    ap.add_argument('--file-list', help='jobs: only the files this text file names (a tag\'s skipped.txt)')
    ap.add_argument('--missing', type=int, default=0,
                    help='batch-submit: 1 asks again only for the names the voter left unanswered')
    ap.add_argument('--max-usd', type=float, default=5.0, help='batch-submit: refuse above this estimate')
    ap.add_argument('--mask', type=int, default=3)
    ap.add_argument('--seed', type=int, default=0)
    ap.add_argument('--max-names', type=int, default=40)
    ap.add_argument('--max-tokens', type=int, default=30000,
                    help='estimated input tokens per request (jobs); the real count runs 3-24%% over the estimate '
                         'and the local server gives 40,960 tokens per request, prompt + answer')
    ap.add_argument('--builder', type=int, default=1, help='jobs: 1 adds the builder pass (score 2-3 names hidden)')
    ap.add_argument('--samples', type=int, default=2)
    ap.add_argument('--mode', default='off', help='off: no thinking; else the reasoning effort')
    ap.add_argument('--temperature', type=float, default=0.3)
    ap.add_argument('--parallel', type=int, default=8, help='the local server has 8 slots: not above 8')
    ap.add_argument('--pin-slots', type=int, default=1, help='1: worker k sends id_slot k (llama-server); 0 for other servers')
    ap.add_argument('--timeout', type=int, default=1800)
    ap.add_argument('--voter', default='qwen')
    ap.add_argument('--url', default='http://127.0.0.1:8080/v1/chat/completions')
    ap.add_argument('--model', default='qwen3.8-27b')
    ap.add_argument('--effort', default='low', help='batch-submit: output_config.effort')
    ap.add_argument('--wait', type=int, default=1, help='batch-fetch: 1 polls every minute until the batch ends')
    ap.add_argument('--perm', type=int, default=200, help='hash: salts of the null')
    ap.add_argument('--show', type=int, default=30)
    a = ap.parse_args()
    {'jobs': cmd_jobs, 'propose': cmd_propose, 'report': cmd_report, 'batch-submit': cmd_batch_submit,
     'batch-fetch': cmd_batch_fetch, 'hash': cmd_hash, 'export': cmd_export}[a.cmd](a)


if __name__ == '__main__':
    main()
