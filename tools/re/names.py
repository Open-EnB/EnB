"""Name certainty review list (docs/conventions.md "Name certainty").

Scans E&B's code under app/ (the only scored tree: libs/, stubs/, programs/ and tests/ are exempt) for

* tags, in the form tools/re/nametag.py parses:
  `// NAME <score> <kind> [<qualifier>] [[<name> <score> [<kind>], ...]] [; was <old>] [: free text]`
  (and the form before 2026-11-29, `// NAME n [subject]: evidence`). A function's tag scores its name, the
  bracket list each parameter; every name gets a row of its own;
* untagged neutral names (`Unknown...`, `m_Unknown...`; and the parameters and locals spelled
  `unknown`, `unknown0c`, `unknown_1`), which count as score 1. Only code counts: comments (`//` and
  `/* */`), string literals and `#include` lines are left out. (Every other untagged declaration is score 1
  too; tools/re/declcensus.py counts those, this list does not name them.)

and writes docs/data/names-review.md: every name scoring 3 or below, lowest first, with its
evidence. Names tagged 5 are counted by their kind of evidence; the thunk order's B and C class names and
`probable` slots are listed.

    python tools/re/names.py            # rewrite docs/data/names-review.md
    python tools/re/names.py --print    # print the list instead
    python tools/re/names.py --tree DIR # scan another worktree (output still goes to this tree)

It scans tracked and untracked-not-ignored files (git ls-files -co --exclude-standard), so a new
file needs no `git add` first, and it also regenerates docs/data/not-exact.md (notexact.py's
generator), so one command refreshes both. `--print` prints the names list only.
"""
import argparse
import collections
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import nametag  # noqa: E402

ROOT = os.path.normpath(os.path.join(os.path.dirname(__file__), '..', '..'))
OUT = os.path.join(ROOT, 'docs', 'data', 'names-review.md')
DIRS = ('app/',)        # the scored tree; everything else is exempt
EXTS = ('.cpp', '.h', '.inl', '.c')
THRESHOLD = 3       # scores at or below this are listed for review

UNKNOWN = re.compile(r'\b\w*[Uu]nknown\w*\b')  # m_Unknown7C, Unknown_18, DeltaUnknownGlobal, unknown0c (a local)
NOT_CODE = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
PROBLEMS = []       # malformed new-form tags, as path:line: what
KEYWORDS = {'const', 'virtual', 'static', 'inline', 'unsigned', 'signed', 'int', 'char', 'void', 'bool',
            'float', 'double', 'long', 'short', 'struct', 'class', 'enum', 'union', 'typedef', 'return',
            'public', 'private', 'protected', 'operator', 'template', 'typename', 'extern', 'explicit'}


def tracked_files(tree=None, dirs=DIRS):
    """Tracked plus untracked-not-ignored source files under `dirs` (default DIRS) in `tree` (default: this tree)."""
    out = subprocess.run(['git', 'ls-files', '-co', '--exclude-standard'] + list(dirs), cwd=tree or ROOT,
                         capture_output=True, text=True, check=True).stdout
    # a tracked file deleted in the working tree (not yet committed) is left out
    return [p for p in out.splitlines() if p.lower().endswith(EXTS)
            and os.path.exists(os.path.join(tree or ROOT, p))]


def subject_of(code, path):
    """The name a declaration line introduces: a class name, or the identifier before ( ; = [ {."""
    code = code.strip()
    if not code:
        return None
    if code.startswith('#'):
        return os.path.basename(path)       # a tag on the include guard is about the file itself
    m = re.match(r'(?:template\s*<[^>]*>\s*)?(?:class|struct|enum|union)\s+([A-Za-z_]\w*)', code)
    if m:
        return m.group(1)
    # a qualified name never ends in ':' (`std::vector<int> Name;` gave the subject `std:` before 2026-11-28)
    m = re.search(r'([A-Za-z_]\w*(?:::~?[A-Za-z_]\w*)*)\s*(?:\(|;|=|\[|\{|:(?!:))', code)
    if m and m.group(1) not in KEYWORDS:
        return m.group(1)
    words = [w for w in re.findall(r'[A-Za-z_][\w:]*', code) if w not in KEYWORDS]
    return words[-1] if words else None


def scan(path, tree=None):
    text = open(os.path.join(tree or ROOT, path), 'rb').read().decode('utf-8', errors='replace')
    lines = text.splitlines()
    tags, tagged_names = [], set()
    problems = PROBLEMS
    for i, line in enumerate(lines):
        first, found = nametag.parse(line)
        for t in found:
            if t.problem:
                problems.append('%s:%d: %s' % (path, i + 1, t.problem))
            subjects = t.subjects
            if not subjects:
                code = line[:first]
                if not code.strip():            # a tag on its own line describes the next code line
                    for nxt in lines[i + 1:i + 6]:
                        s = nxt.strip()
                        if s and not s.startswith('//') and not s.startswith('/*') and not s.startswith('*'):
                            code = nxt
                            break
                subjects = [subject_of(code, path) or '?']
            for subject in subjects:
                tags.append((t.score, subject, path, i + 1, t.evidence(), t.kind, t.qual))
                tagged_names.add(subject.split('::')[-1])
            for name, score, kind, qual in t.extra:
                ev = ' '.join(x for x in (kind, qual) if x) + ': parameter of ' + subjects[0]
                tags.append((score, name, path, i + 1, ev, kind, qual))
                tagged_names.add(name)
    unknowns = {}
    # comments and literals blanked, line numbers kept
    code_lines = NOT_CODE.sub(lambda m: re.sub(r'[^\n]', ' ', m.group()), text).splitlines()
    for i, code in enumerate(code_lines):
        if code.lstrip().startswith('#include'):
            continue
        for name in UNKNOWN.findall(code):
            if name not in tagged_names and name not in unknowns:
                unknowns[name] = i + 1
    for name, ln in unknowns.items():
        tags.append((1, name, path, ln, 'untagged neutral name', None, ''))
    return tags


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--print', action='store_true', help='print instead of writing the file')
    ap.add_argument('--tree', help='scan this worktree instead of this one')
    args = ap.parse_args()
    tree = os.path.abspath(args.tree) if args.tree else None

    entries = []
    for path in tracked_files(tree):
        entries += scan(path, tree)
    # scan() lists an untagged Unknown name once per file (the same placeholder in two classes is
    # two names to settle).
    rows = sorted(entries, key=lambda e: (e[0], e[2], e[3]))
    counts = collections.Counter(e[0] for e in rows)
    review = [e for e in rows if e[0] <= THRESHOLD]

    out = ['# Names to review (generated by tools/re/names.py)', '',
           'Every tagged name of app/ on the name-certainty scale ([conventions.md](../conventions.md), "Name',
           'certainty"). 5 is settled; 3 and below are listed here until better evidence raises their tag. A tag in',
           'the form before 2026-11-29 states no kind; its 3 and 4 meant D24\'s convention and EA / Net-7 names (a 2 now).',
           'Regenerate with `python tools/re/names.py`; edit the tags in the code, not this file.', '',
           '| Score | Meaning | Names | Of them in the old form |', '|---|---|---|---|']
    old_form = collections.Counter(e[0] for e in rows if e[5] is None and not e[4].startswith('untagged'))
    meaning = {5: 'the client names it (a string, RTTI, an assert, `__FILE__`, the thunk order)',
               4: 'unused',
               3: 'two models agree, and the name follows the conventions',
               2: 'one namer\'s description of what it is or does',
               1: 'does not describe: a placeholder, a filler name (untagged declarations score 1 too: declcensus.py)'}
    for s in (5, 4, 3, 2, 1):
        out.append('| %d | %s | %d | %d |' % (s, meaning[s], counts.get(s, 0), old_form.get(s, 0)))
    out += ['', '## For review (score %d and below)' % THRESHOLD, '',
            '| Score | Name | Where | Evidence |', '|---|---|---|---|']
    for score, name, path, line, evidence, _, _ in review:
        out.append('| %d | `%s` | `%s:%d` | %s |' % (score, name, path, line, evidence.replace('|', '\\|')))
    if not review:
        out.append('| | (none) | | |')
    # score 5 by its kind of evidence; the thunk order's weaker grades are listed
    five = [e for e in rows if e[0] == 5]
    by_kind = collections.Counter(' '.join(x for x in (e[5] or 'kind not stated (old form)', e[6] if e[5] == 'thunk' else '') if x)
                                  for e in five)
    out += ['', '## Score 5 by evidence', '',
            'The thunk order: retail\'s decorated name hashes into its slot of LINK\'s thunk table',
            '([binary.md](../binary.md) §5.11). A class name carries the confidence of `docs/data/class-renames.tsv`',
            '(A: many anchors, to C: few), a slot\'s name its grade (`confirmed`, or `probable`: one slot).', '',
            '| Evidence | Names |', '|---|---|']
    out += ['| %s | %d |' % kv for kv in sorted(by_kind.items())] or ['| | 0 |']
    low = [e for e in five if e[5] == 'thunk' and e[6] not in ('A', 'confirmed')]
    if low:
        out += ['', '| Thunk order | Name | Where |', '|---|---|---|']
        out += ['| %s | `%s` | `%s:%d` |' % (e[6], e[1], e[2], e[3]) for e in sorted(low, key=lambda e: (e[6], e[1]))]
    if PROBLEMS:
        out += ['', '## Malformed tags', ''] + ['* `%s`' % x for x in PROBLEMS]
    text = '\n'.join(out) + '\n'
    if args.print:
        print(text)
    else:
        open(OUT, 'w', encoding='utf-8', newline='\n').write(text)
        print('%s: %d names, %d for review, %d malformed tags' % (os.path.relpath(OUT, ROOT), len(rows), len(review), len(PROBLEMS)))
        import notexact
        notexact.write(tree)


if __name__ == '__main__':
    main()
