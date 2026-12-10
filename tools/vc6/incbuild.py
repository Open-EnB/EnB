"""The incremental library build (build.py --incremental, or ENB_VC6_INCREMENTAL=1; workstation mode only, D311).

A library built with the switch leaves a stamp, DIR/<lib>/incremental.json, beside its objects: the settings that
reach a cl command line or the object (each flag group's command, the batch setup lines, VC6's environment lines,
the install root, the listings switch, the tools' own source: build.py, vc6.py, vc6config.py, libdefs.py), each
compiled source (content hash, its cl name, its command), each header input (content hash), the /YX chunks the build
compiled, each object's size and time, and cl.log's lines per source. The next build with the switch compares:

- full build, exactly as without the switch, when the stamp is missing, unreadable or of another version, a setting
  differs, a source's command differs, any header input was added, removed or changed, or the object folder is not
  the one the stamp describes;
- otherwise only the changed and new sources are compiled into a copy of the kept objects (a source without its
  object counts as changed); a /YX chunk (one cl with one automatic .pch, build.py's chunks) is compiled whole when
  any file of it changed or its file list is not one the stamp's build compiled, since a file's object there depends
  on the files before it (tools/vc6/pchorder.py: the .pch a file creates or reuses); the objects of removed sources
  are left out; then lib, members.txt, symbols.txt, the tar and summary.json as in a full build.

Header inputs: every file of a header extension (or none: the STL's) under the compile's folders (the tree's include
list, the repository root among them, the library's folders, VC6's INCLUDE folders), and every .c / .cpp there that
some scanned file #includes by name (main.cpp includes main_client.cpp): a change to one of those rebuilds the whole
library (narrowing by dependency scanning is left for later). Hashes are of the content; an unchanged mtime and size
reuse the stamp's hash. Only `.git`, `.work` and the repository's `build` folder are skipped.

cl.log: the stamp keeps the log's state (parse_log: lines per source, and the code generator's lines per cl batch,
which cl prints after `Generating Code...` for the whole batch); an incremental build compiles each changed non-/YX
source in a cl of its own, so its code-generation lines are its own, takes them out of its old batch once
(update_log) and writes the log in the full build's order (compose_log). The warning totals then equal a full
build's, except when a recompiled or removed source no longer prints a code-generation warning it printed in a
batch (its old line stays).

The pure logic (scan, plan, the cl.log state) is here, testable without a compiler (test_incbuild.py); build.py runs
the compiles.
"""
import hashlib
import json
import os
import re

STAMP = 'incremental.json'
VERSION = 2
HEADER_EXT = ('', '.h', '.hpp', '.hxx', '.hh', '.inl', '.inc', '.tlh', '.tli')
SOURCE_EXT = ('.c', '.cpp', '.cxx', '.cc')
SKIP_DIRS = ('.git', '.work', '__pycache__')
INCLUDE_RE = re.compile(rb'^[ \t]*#[ \t]*include[ \t]*[<"]([^">\r\n]+)[">]', re.M)


def norm(path):
    return os.path.normcase(os.path.abspath(path))


def entry(path, prev=None):
    """[mtime_ns, size, sha1, included source names] of PATH; PREV reused when mtime and size are equal."""
    st = os.stat(path)
    if prev and prev[0] == st.st_mtime_ns and prev[1] == st.st_size:
        return prev
    with open(path, 'rb') as f:
        data = f.read()
    incs = set()
    for m in INCLUDE_RE.findall(data):
        name = os.path.basename(m.decode('latin1').replace('\\', '/')).lower()
        if os.path.splitext(name)[1] in SOURCE_EXT:
            incs.add(name)
    return [st.st_mtime_ns, st.st_size, hashlib.sha1(data).hexdigest(), sorted(incs)]


def roots_of(dirs):
    """DIRS without the ones under another of them (the repository root holds most), normalised, existing only."""
    ds = sorted({norm(d) for d in dirs if os.path.isdir(d)}, key=lambda d: (len(d), d))
    out = []
    for d in ds:
        if not any(d == r or d.startswith(r.rstrip(os.sep) + os.sep) for r in out):
            out.append(d)
    return out


def scan(dirs, skip=(), prev=None):
    """{normalised path: entry} of every header- or source-extension file under DIRS (recursively), SKIP's folders and
    SKIP_DIRS left out."""
    prev = prev or {}
    skip = {norm(s) for s in skip}
    out = {}
    for root in roots_of(dirs):
        for d, sub, files in os.walk(root):
            sub[:] = [x for x in sub if x.lower() not in SKIP_DIRS and norm(os.path.join(d, x)) not in skip]
            for f in files:
                if os.path.splitext(f)[1].lower() in HEADER_EXT + SOURCE_EXT:
                    p = norm(os.path.join(d, f))
                    try:
                        out[p] = entry(p, prev.get(p))
                    except OSError:
                        pass
    return out


def header_inputs(scanned):
    """{path: sha1} of the files a change of which rebuilds the library: header extensions, and any source file
    (the library's own compiled sources included) that a scanned file #includes by base name."""
    included = set()
    for e in scanned.values():
        included.update(e[3])
    out = {}
    for p, e in scanned.items():
        ext = os.path.splitext(p)[1].lower()
        if ext in HEADER_EXT or os.path.basename(p).lower() in included:
            out[p] = e[2]
    return out


def obj_name(rel):
    return os.path.splitext(os.path.basename(rel))[0].lower() + '.obj'


def objects_of(folder):
    """{object file name (lower case): [size, mtime_ns]} of FOLDER's .obj files."""
    out = {}
    if os.path.isdir(folder):
        for f in os.listdir(folder):
            if f.lower().endswith('.obj'):
                st = os.stat(os.path.join(folder, f))
                out[f.lower()] = [st.st_size, st.st_mtime_ns]
    return out


def load(path):
    try:
        with open(path, encoding='utf-8') as f:
            s = json.load(f)
        return s if isinstance(s, dict) and s.get('version') == VERSION else None
    except (OSError, ValueError):
        return None


def plan(prev, settings, sources, inputs, chunks, objects):
    """What an incremental build must do.

    PREV: the stamp (load()) or None; SETTINGS: a JSON-able dict; SOURCES: {rel: [sha1, cmd, cl name]} of the
    library's compiled sources now; INPUTS: header_inputs(); CHUNKS: the full build's chunks as [(is_yx, [rel...])];
    OBJECTS: objects_of() the kept object folder. Returns ('full', reason) or ('inc', set of rels to compile,
    list of rels removed)."""
    if prev is None:
        return 'full', 'no stamp'
    if prev.get('settings') != json.loads(json.dumps(settings)):
        diff = sorted(k for k in set(settings) | set(prev.get('settings', {}))
                      if json.loads(json.dumps(settings.get(k))) != prev.get('settings', {}).get(k))
        return 'full', 'settings changed: ' + ', '.join(diff)
    old_in = prev.get('inputs', {})
    if old_in != inputs:
        changed = sorted(p for p in set(old_in) | set(inputs) if old_in.get(p) != inputs.get(p))
        return 'full', f'{len(changed)} header input(s) added, removed or changed: ' + ', '.join(
            os.path.basename(p) for p in changed[:5])
    if prev.get('objects') != objects:
        return 'full', 'the object folder is not the one the stamp describes'
    old = prev.get('sources', {})
    for rel, (h, cmd, name) in sources.items():
        if rel in old and old[rel][1] != cmd:
            return 'full', f'{rel}: its compile command changed'
    todo = set()
    for rel, (h, cmd, name) in sources.items():
        o = old.get(rel)
        if o is None or o[0] != h or o[2] != name or obj_name(rel) not in objects:
            todo.add(rel)
    removed = sorted(set(old) - set(sources))
    old_yx = {tuple(c) for c in prev.get('yx_chunks', [])}
    for yx, rels in chunks:
        if yx and (tuple(rels) not in old_yx or todo.intersection(rels)):
            todo.update(rels)
    # two sources of one object name (a removed file's object reused by an added one of the same base name)
    names = {}
    for rel in sources:
        names.setdefault(obj_name(rel), []).append(rel)
    for rel in removed:
        todo.update(names.get(obj_name(rel), []))
    return 'inc', todo, removed


def parse_log(text, names):
    """cl.log TEXT as {'pre': lines before the first source name, 'blocks': {source base name (lower): its name line
    and the lines after it}, 'batches': [{'members': [names], 'c2': [lines]}]}: cl compiles a batch of files, prints
    `Generating Code...` and then the code generator's diagnostics (C4700 ...) of the whole batch, which belong to no
    one file; batches without such lines are left out. A file name after them starts a new batch (another cl's log)."""
    pre, blocks, batches = [], {}, []
    cur, members, c2 = None, [], None

    def close():
        if c2:
            batches.append({'members': list(members), 'c2': list(c2)})
    for line in text.splitlines():
        s = line.strip()
        if s.lower() in names:
            if c2 is not None:
                close()
                members, c2 = [], None
            cur = s.lower()
            blocks[cur] = [s]
            members.append(cur)
        elif s == 'Generating Code...':
            c2 = []
        elif s == 'Compiling...':
            close()
            members, c2 = [], None
        elif s:
            (c2 if c2 is not None else blocks[cur] if cur else pre).append(line.rstrip('\r\n'))
    close()
    return {'pre': pre, 'blocks': blocks, 'batches': batches}


def update_log(old, new, compiled, removed):
    """The incremental build's log state: OLD's (parse_log) with the COMPILED sources' blocks replaced by NEW's (the
    parsed logs of this build's cl runs, merged) and the REMOVED sources' dropped. An old batch all of whose files were
    compiled again or removed is dropped; from another one, each line a file compiled again printed now (alone in its
    cl, so its own code-generation lines are in its block) is taken out once: the same warning, printed again by its
    own file. A warning that file no longer prints stays (the build cannot tell whose it was)."""
    compiled, removed = set(compiled), set(removed)
    blocks = {k: v for k, v in old['blocks'].items() if k not in compiled | removed}
    blocks.update(new['blocks'])
    batches = []
    for b in old['batches']:
        keep = [m for m in b['members'] if m not in compiled | removed]
        if not keep:
            continue
        c2 = list(b['c2'])
        for m in b['members']:
            if m in compiled:
                own = new['blocks'].get(m, [])[1:] + [l for nb in new['batches'] if nb['members'] == [m] for l in nb['c2']]
                for line in own:
                    if line in c2:
                        c2.remove(line)
        if c2:
            batches.append({'members': keep, 'c2': c2})
    pre = list(old['pre']) + [l for l in new['pre'] if l not in old['pre']]
    return {'pre': pre, 'blocks': blocks, 'batches': batches + list(new['batches'])}


def merge_logs(parsed):
    """One log state of several cl runs' parse_log results."""
    out = {'pre': [], 'blocks': {}, 'batches': []}
    for p in parsed:
        out['pre'] += [l for l in p['pre'] if l not in out['pre']]
        out['blocks'].update(p['blocks'])
        out['batches'] += p['batches']
    return out


def compose_log(state, order):
    """The cl.log text of a log state: the lines before any source, then each source's block in ORDER (base names,
    lower case), a batch's code-generation lines after its last member in ORDER (where build.summarize counts them),
    as cl prints them (`Generating Code...`, the lines, `Compiling...`); a batch with no member left goes."""
    pos = {n: i for i, n in enumerate(order)}
    after = {}
    for b in state['batches']:
        there = [m for m in b['members'] if m in pos]
        if there:
            after.setdefault(max(there, key=pos.get), []).append(b['c2'])
    lines = list(state['pre'])
    for n in order:
        lines += state['blocks'].get(n, [])
        for c2 in after.get(n, []):
            lines += ['Generating Code...'] + c2 + ['Compiling...']
    return ''.join(l + '\r\n' for l in lines)


def tool_hash(paths):
    h = hashlib.sha1()
    for p in paths:
        with open(p, 'rb') as f:
            h.update(f.read())
    return h.hexdigest()
