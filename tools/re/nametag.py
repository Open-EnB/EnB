"""The `// NAME` tag of a declaration (docs/conventions.md "Name certainty"): one parser for names.py and
declcensus.py.

    // NAME <score> <kind> [<qualifier>] [[<name> <score> [<kind>], ...]] [; was <old>] [: free text]

    void Queue_Speech(std::string text);     // NAME 5 thunk probable [text 2]; was Unknown_67C920
    void Set_Line(int line, float scale);    // NAME 3 agree qwen+sonnet [line 3 agree, scale 2]; was Unknown_498350
    float ScaleMult;                         // NAME 5 assert: starmap_pip.cpp l.1006
    int x, y;                                // NAME 2 builder [x, y]

The tag scores the line's declaration. A bracket entry WITH a score is one more name of that line, scored on its
own (a function's parameters); bracket entries WITHOUT a score are the tag's subjects in place of the line's
declaration (several declarators, or a name the code does not show). An entry without a kind takes its score's
default (1 neutral, 2 builder, 3 agree); a score 5 entry states its kind.

The form before 2026-11-29 still parses, kind unstated: `// NAME n: evidence`, `// NAME n [subject, ...]: evidence`
(its `thunk order A` evidence reads as kind `thunk`, qualifier `A`); so do several tags on one line, which the
new form does not write.

Standard library only.
"""
import re

KINDS = {5: ('thunk', 'rtti', 'assert', 'file', 'string'),
         4: (),
         3: ('agree',),
         2: ('builder', 'user', 'gen', 'net7', 'd24'),
         1: ('neutral',)}
ALL_KINDS = {k for ks in KINDS.values() for k in ks}
DEFAULT_KIND = {1: 'neutral', 2: 'builder', 3: 'agree'}

HEAD = re.compile(r'(?://|;)\s*NAME\s+([1-5])\b')
BODY = re.compile(r'''^\s*(?:(?P<kind>[a-z][a-z0-9]*)\b(?P<qual>[^\[;:]*))?
                      \s*(?:\[(?P<list>[^\]]*)\])?
                      \s*(?:;\s*was\s+(?P<was>[^:;]+?))?
                      \s*(?::\s*(?P<text>.*))?$''', re.X)
ENTRY = re.compile(r'^(?P<name>\S+)\s+(?P<score>[1-5])(?:\s+(?P<kind>[a-z][a-z0-9]*)\b\s*(?P<qual>.*))?$')
OLD_THUNK = re.compile(r'thunk order ([A-C])\b')


class Tag:
    """One parsed tag. `subjects`: names the tag is about in place of the line's declaration (may be empty).
    `extra`: [(name, score, kind, qualifier)] scored on their own. `old`: the form before 2026-11-29.
    `problem`: None, or what is wrong with a new-form tag."""
    __slots__ = ('score', 'kind', 'qual', 'subjects', 'extra', 'was', 'text', 'old', 'problem')

    def evidence(self):
        """The tag as one line of evidence for a review row."""
        if self.old:
            return self.text
        head = ' '.join(x for x in (self.kind, self.qual) if x)
        if self.was:
            head += '; was ' + self.was
        return head + (': ' + self.text if self.text else '')


def parse(line):
    """(column where the line's first tag starts, [Tag, ...]); (None, []) for a line without one."""
    c = line.find('//')
    if c < 0:
        return None, []
    heads = list(HEAD.finditer(line, c))
    tags, first = [], None
    for k, h in enumerate(heads):
        end = heads[k + 1].start() if k + 1 < len(heads) else len(line)
        m = BODY.match(line[h.end():end].rstrip())
        if not m:
            continue
        kind, text = m.group('kind'), m.group('text')
        if kind is None and text is None:
            continue                                    # `// NAME 2` alone, or prose: not a tag
        if kind is not None and kind not in ALL_KINDS:
            continue                                    # prose after NAME n (`// NAME 1 is ...`)
        t = Tag()
        t.score, t.kind, t.qual = int(h.group(1)), kind, (m.group('qual') or '').strip()
        t.was, t.text, t.old, t.problem = (m.group('was') or '').strip(), (text or '').strip(), kind is None, None
        t.subjects, t.extra = [], []
        for e in (m.group('list') or '').split(','):
            e = e.strip()
            if not e:
                continue
            em = ENTRY.match(e)
            if not em:
                t.subjects.append(e)
                continue
            s = int(em.group('score'))
            ek = em.group('kind') or DEFAULT_KIND.get(s)
            if ek not in KINDS[s]:
                t.problem = 'entry %s: score %d needs one of %s' % (em.group('name'), s, ' / '.join(KINDS[s]) or '(unused)')
            t.extra.append((em.group('name'), s, ek, (em.group('qual') or '').strip()))
        if t.old:
            om = OLD_THUNK.match(t.text)
            if om:
                t.kind, t.qual = 'thunk', om.group(1)
        elif t.kind not in KINDS[t.score]:
            t.problem = 'kind %s is not a score %d kind (%s)' % (t.kind, t.score, ' / '.join(KINDS[t.score]) or 'unused')
        if first is None:
            first = h.start()
        tags.append(t)
    return first, tags
