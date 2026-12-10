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

The pure logic (scan, plan, the cl.log blocks) is here, testable without a compiler (test_incbuild.py); build.py runs
the compiles.
"""
import hashlib
import json
import os
import re

STAMP = 'incremental.json'
VERSION = 1
HEADER_EXT = ('', '.h', '.hpp', '.hxx', '.hh', '.inl', '.inc', '.tlh', '.tli')
SOURCE_EXT = ('.c', '.cpp', '.cxx', '.cc')
SKIP_DIRS = ('.git', '.work', '__pycache__')
INCLUDE_RE = re.compile(rb'^[ \t]*#[ \t]*include[ \t]*[<"]([^">\r\n]+)[">]', re.M)
BATCH_NOISE = ('Compiling...', 'Generating Code...')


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


def log_blocks(text, names):
    """cl.log TEXT as (lines before the first source name, {source base name (lower): its lines}): a source's lines
    are those after its name line up to the next one (build.summarize's attribution), cl's batch lines dropped."""
    pre, blocks, cur = [], {}, None
    for line in text.splitlines():
        s = line.strip()
        if s.lower() in names:
            cur = s.lower()
            blocks[cur] = [s]
            continue
        if s in BATCH_NOISE or not s:
            continue
        (blocks[cur] if cur else pre).append(line.rstrip('\r\n'))
    return pre, blocks


def compose_log(pre, blocks, order):
    """The cl.log of an incremental build: PRE, then each source's block in ORDER (base names, lower case)."""
    lines = list(pre)
    for n in order:
        lines += blocks.get(n, [])
    return ''.join(l + '\r\n' for l in lines)


def tool_hash(paths):
    h = hashlib.sha1()
    for p in paths:
        with open(p, 'rb') as f:
            h.update(f.read())
    return h.hexdigest()
