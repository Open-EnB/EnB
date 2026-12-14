"""The 2004-02-05 (stage 1) form of an object the 2004-03-17 incremental update recompiled, from retail's .data
(docs/binary.md 5.15; D313): the stand-in source the two-stage exact build links in stage 1 (build.py link
--program client-exact --stage1 DIR). Written for ui_registration.obj; the rule it uses is 5.15 step 1's.

    python tools/re/stage1data.py find OURS.exe OURS.map --tsv FIND.tsv [--obj ui_registration.obj] [--next ui_scan.obj]
    python tools/re/stage1data.py plan FIND.tsv --block-end ADDR --out-plan PLAN.tsv [--owned I,..] [--not-start I,..]
                                  [--short K]
    python tools/re/stage1data.py standin PLAN.tsv SRC OUT --texts FIND.tsv [--data-cut 'OLD=>NEW']
    python tools/re/stage1data.py code SRC OUT [--pad 'Class::Function=N']... [--cut 'Class::Function|LINE']...
    python tools/re/stage1data.py textcheck TODAY.obj STAGE1.obj [--slot 'DECORATED=SLOT']...
    python tools/re/stage1data.py datatail EXE MAP [--stage1 TREE]

find: each string literal (??_C@) the object owns in a one-link exact build (OURS: its map gives the object order),
with retail's address of its bytes: in the object's literal block, elsewhere (placed by the update's best fit) or
absent. plan: the old literal slots. The update gives the new object's i-th literal the old object's i-th slot when
up4(len) fits it, else the smallest free block; so the block literals at rising addresses (the longest rising run in
object order; --not-start drops one that lies in another slot's rest) sit at their old slot's start, and between two
starts the old slots k..m-1 fill the range: slot k >= up4(len k), every slot between < up4(len) (its literal missed
it). The split of a run of missed slots is the tool's (4 bytes each, the rest round robin): only the run's total is
evidenced, and the freed run merges before any literal is placed in it. --owned: today's literals a later object
also uses (the old object owned them: retail holds one copy): each goes into a missed slot of its own slot size.
A slot holds literals of more than one length (12: 8, 9 or 10); the placeholder takes the longest, but --short K gives
the first K whose slot also holds a length of another tail class (below) the shortest: the client's .bss start fixes K.
standin: today's source with each literal whose old slot differs given a placeholder of the old length (the update
zeroes or overwrites every old literal, so only the length is evidence), assert macros whose #expr is such a literal
written out (the same code), __FILE__ through a #line directive, and --data-cut for the plain .data.
code: the .text side (5.15's .text step 1: the update gives the new object's i-th function the old i-th slot when it
fits, so stage 1 needs the old function count and the old slot sizes, up16(S + S/4) of the old S with the COMDAT's
nop fill). --pad gives a function N inline-asm nops at the start of its body (filler: stage 2 recompiles every
function and frees what it does not take; the asm's frame makes the body smaller first, each nop then adds one
byte), --cut drops one line of its body (a statement the old object did not have; no literal on it). textcheck:
both objects' .text COMDATs in section order: the names only one has, whether the shared ones keep their order and
size, and each --slot function's stage-1 size with the slot it gives against the client's.

The .data tail (image builder IM3, 2026-12-13; synthetic links on the workstation's LINK 6.00): a full incremental link
gives each line object's .data contribution (plain or COMDAT) its slot up4(S + S/5) in place, packs the library
members' contributions after them (L bytes) and ends the group 256 + floor((L + sum x(S)) / 5) bytes after them,
x(S) = TAIL_X[S % 10] over the line objects' contributions (additive; library members add none; duplicate COMDATs
none). The .bss group starts at the next 8; an update keeps stage 1's group size. So the lengths of stage 1's
literals move the .bss start even where their slots are equal. datatail: that prediction for a linked exact build
(with --stage1 TREE the stand-in objects from TREE/build/app/obj, as stage 1 linked them) against its map.
"""
import argparse
import bisect
import os
import re
import sys

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
sys.path.insert(0, os.path.join(REPO, 'tools', 're'))
import clientimage  # noqa: E402

def data_of(path):
    import pefile  # here, not at the top: the Checks runner has no pefile (requirements.txt)
    pe = pefile.PE(path, fast_load=True)
    for s in pe.sections:
        if s.Name.rstrip(b'\0') == b'.data':
            return pe.OPTIONAL_HEADER.ImageBase + s.VirtualAddress, s.get_data()


def map_syms(path):
    rows = []
    for line in open(path, errors='replace'):
        m = re.match(r'\s*0003:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)\s*$', line)
        if m:
            rows.append((int(m.group(2), 16), m.group(1), m.group(3)))
    return sorted(rows)


def up4(n):
    return (n + 3) & ~3


def main_find(argv):
    ap = argparse.ArgumentParser(prog='stage1data.py find')
    ap.add_argument('exe')
    ap.add_argument('map')
    ap.add_argument('--obj', default='ui_registration.obj')
    ap.add_argument('--next', default='ui_scan.obj')
    ap.add_argument('--level-next', type=int, default=76, help='ours - retail at the next object (strwalk)')
    ap.add_argument('--tsv')
    a = ap.parse_args(argv)
    ob, od = data_of(a.exe)
    rb, rd = data_of(clientimage.IMAGE_CLIENT)
    syms = map_syms(a.map)
    mine = [r for r in syms if r[2].lower() == a.obj.lower()]
    lits = [r for r in mine if r[1].startswith('??_C@')]
    nxt = min(r[0] for r in syms if r[2].lower() == a.next.lower())
    block = (lits[0][0] - 8, nxt - a.level_next)          # retail: the first literal at ours - 8 (strwalk)
    print(f'ours: {a.obj} {len(lits)} literals from {lits[0][0]:#x}; {a.next} {nxt:#x}')
    print(f'retail block taken as {block[0]:#x}..{block[1]:#x} (the literals there count as "block")')
    out = []
    for i, (va, name, _) in enumerate(lits):
        off = va - ob
        end = od.index(b'\0', off)
        text = od[off:end + 1]
        hits, j = [], 0
        while True:
            j = rd.find(text, j)
            if j < 0:
                break
            if (rb + j) % 4 == 0:
                hits.append(rb + j)
            j += 1
        nul = [h for h in hits if rd[h - rb - 1] == 0]      # a copy after a NUL first; else one right after other data
        hits = nul or hits
        inb = [h for h in hits if block[0] <= h < block[1]]
        where = 'block' if inb else ('elsewhere' if hits else 'absent')
        out.append((i, va, len(text), up4(len(text)), hits, inb, where, name, text))
    if a.tsv:
        with open(a.tsv, 'w') as f:
            f.write('i\tours\tlen\tretail\twhere\tname\ttext\n')
            for i, va, n, n4, hits, inb, where, name, text in out:
                f.write(f'{i}\t{va:#x}\t{n}\t{" ".join(hex(h) for h in (inb or hits))}\t{where}\t{name}\t{text.hex()}\n')
    cnt = {}
    for r in out:
        cnt[r[6]] = cnt.get(r[6], 0) + 1
    print('literals: ' + ', '.join(f'{k} {v}' for k, v in sorted(cnt.items())))
    amb = [r for r in out if len(r[5]) > 1 or (not r[5] and len(r[4]) > 1)]
    print(f'ambiguous (several retail copies): {len(amb)}')
    # block literals in object order: retail address must rise with i (the rule's prediction)
    seq = [(r[0], r[5][0]) for r in out if len(r[5]) == 1]
    falls = sum(1 for x, y in zip(seq, seq[1:]) if y[1] <= x[1])
    print(f'block literals with one copy: {len(seq)}; address falls in object order: {falls}')


def slot_of(n):
    return up4(n + n // 5)


def length_for_slot(s, shortest=False):
    """The longest (shortest) literal length (NUL included) whose full-link slot is s."""
    fits = [n for n in range(1, s + 1) if slot_of(n) == s]
    return (min(fits) if shortest else max(fits)) if fits else None


# LINK 6.00's .data tail: what a line object's contribution of S bytes adds to the base of floor(/5) (module doc)
TAIL_X = (0, 4, 4, 4, 4, 2, 2, 2, 6, 6)


def tail_x(n):
    return TAIL_X[n % 10]


def lis(seq):
    """Indices of a longest strictly rising subsequence of seq (values)."""
    tails, tidx, prev = [], [], [-1] * len(seq)
    for i, v in enumerate(seq):
        k = bisect.bisect_left(tails, v)
        if k == len(tails):
            tails.append(v); tidx.append(i)
        else:
            tails[k] = v; tidx[k] = i
        prev[i] = tidx[k - 1] if k else -1
    out, i = [], tidx[-1] if tidx else -1
    while i >= 0:
        out.append(i); i = prev[i]
    return out[::-1]


def plan(rows, block_end, owned=(), not_start=(), short=0):
    """rows: [(i, len, retail, where)]; returns [(i, len, slot, old_len, note)] and conflicts. short: the first so
    many placeholders whose slot also holds a length of another tail class take the shortest (module doc)."""
    blk = [r for r in rows if r[3] == 'block' and r[0] not in not_start]
    chain_pos = lis([r[2] for r in blk])
    chain = [blk[p] for p in chain_pos]
    starts = {r[0]: r[2] for r in chain}
    lens = {r[0]: r[1] for r in rows}
    n = len(rows)
    idx = [r[0] for r in rows]
    assert idx == list(range(n))
    keys = sorted(starts) + [n]
    starts[n] = block_end
    slots, conflicts, carry = {}, [], {}
    todo = list(owned)          # today's literals a later object also uses: the old object owned them (5.15 step 2)
    if keys[0] != 0:
        conflicts.append('literal 0 is not at a slot start')
    for k, m in zip(keys, keys[1:]):
        total = starts[m] - starts[k]
        inner = list(range(k + 1, m))
        own = slot_of(lens[k]) if k < n else 0
        mx = {j: up4(lens[j]) - 4 for j in inner}
        bad = [j for j in inner if mx[j] < 4]
        if bad:
            conflicts.append(f'slots {k}..{m - 1}: literal(s) {bad} of up4 4 cannot have missed a slot')
            for j in bad:
                mx[j] = 4
        rest = total - own
        lo, hi = 4 * len(inner), sum(mx.values())
        if rest < lo:
            if total - up4(lens[k]) >= lo:      # literal k in a slot under its own full-link size: k's old text shorter
                own = total - lo
                rest = lo
            else:
                conflicts.append(f'slots {k}..{m - 1}: {total} bytes, literal {k} needs {up4(lens[k])}, '
                                 f'{len(inner)} missed slots need {lo}')
                own, rest = total - lo, lo
        if rest > hi:
            own += rest - hi
            rest = hi
        slots[k] = own
        # the missed slots: 4 each, then the rest spread round robin up to each one's maximum
        sz = {j: 4 for j in inner}
        fixed = set()
        for t in list(todo):
            st_ = slot_of(lens[t])
            for j in inner:
                if j not in fixed and j != t and mx[j] >= st_ and rest - sum(sz[x] for x in inner if x != j) >= st_:
                    sz[j] = st_; fixed.add(j); carry[j] = t; todo.remove(t)
                    break
        left = rest - sum(sz.values())
        while left > 0 and inner:
            moved = False
            for j in inner:
                if left > 0 and j not in fixed and sz[j] + 4 <= mx[j]:
                    sz[j] += 4; left -= 4; moved = True
            if not moved:
                break
        slots[k] += max(0, left) if k in slots else 0
        slots.update(sz)
    out = []
    for i in range(n):
        s = slots.get(i)
        ol = (lens[i] if s and slot_of(lens[i]) == s else length_for_slot(s)) if s else None
        if s and ol != lens[i] and i not in carry and short > 0 and tail_x(length_for_slot(s, True)) != tail_x(ol):
            ol = length_for_slot(s, True)
            short -= 1
        if i in carry:
            ol = f'={carry[i]}'
        note = 'start' if i in starts else ('missed' if rows[i][3] != 'block' else 'missed (best fit in block)')
        if s and not (i in starts) and up4(lens[i]) <= s:
            conflicts.append(f'slot {i}: {s} bytes would hold its literal ({lens[i]})')
        out.append((i, lens[i], s, ol, note, starts.get(i)))
    for t in todo:
        conflicts.append(f'literal {t} (used by a later object) found no missed slot of {slot_of(lens[t])} bytes')
    return out, conflicts, chain


def main_plan(argv):
    ap = argparse.ArgumentParser(prog='stage1data.py plan')
    ap.add_argument('tsv')
    ap.add_argument('--block-end', type=lambda x: int(x, 0), default=0xB88924)
    ap.add_argument('--out-plan')
    ap.add_argument('--not-start', default='', help='comma list of block literals placed by best fit, not at their slot')
    ap.add_argument('--owned', default='', help='comma list of literal indices a later object also uses')
    ap.add_argument('--short', type=int, default=0, help='placeholders given their slot\'s shortest length (module doc)')
    a = ap.parse_args(argv)
    rows = []
    for line in list(open(a.tsv))[1:]:
        f = line.rstrip('\n').split('\t')
        rows.append((int(f[0]), int(f[2]), int(f[3].split()[0], 16) if f[3] else 0, f[4], f[5]))
    res, conflicts, chain = plan([r[:4] for r in rows], a.block_end, [int(x) for x in a.owned.split(',') if x],
                                   [int(x) for x in a.not_start.split(',') if x], a.short)
    same = sum(1 for r in res if r[3] == r[1])
    print(f'{len(rows)} literals; slot starts {len(chain)}; old literal length = today\'s for {same}, '
          f'differs for {len(res) - same}; conflicts {len(conflicts)}')
    for c in conflicts[:20]:
        print('  conflict: ' + c)
    if a.out_plan:
        with open(a.out_plan, 'w') as f:
            f.write('i\tlen\tslot\told_len\tstart\tnote\tname\n')
            for (i, n, s, ol, note, st), r in zip(res, rows):
                f.write(f'{i}\t{n}\t{s}\t{ol}\t{hex(st) if st else ""}\t{note}\t{r[4]}\n')


ESC = {'n': 10, 't': 9, 'r': 13, '\\': 92, '"': 34, "'": 39, 'a': 7, 'b': 8, 'f': 12, 'v': 11, '?': 63, '0': 0}


def c_bytes(body):
    out, i = bytearray(), 0
    while i < len(body):
        c = body[i]
        if c != '\\':
            out += c.encode('latin-1'); i += 1; continue
        n = body[i + 1]
        if n == 'x':
            m = re.match(r'[0-9a-fA-F]+', body[i + 2:])
            out.append(int(m.group(0), 16) & 0xFF); i += 2 + len(m.group(0))
        elif n in '01234567':
            m = re.match(r'[0-7]{1,3}', body[i + 1:])
            out.append(int(m.group(0), 8) & 0xFF); i += 1 + len(m.group(0))
        else:
            out.append(ESC[n]); i += 2
    return bytes(out)


def literals(src):
    """[(start, end, bytes)] of the string literal sequences (adjacent literals joined), comments and chars skipped."""
    toks, i, n = [], 0, len(src)
    while i < n:
        c = src[i]
        if src.startswith('//', i):
            i = src.find('\n', i); i = n if i < 0 else i
        elif src.startswith('/*', i):
            i = src.index('*/', i) + 2
        elif c == "'":
            j = i + 1
            while src[j] != "'":
                j += 2 if src[j] == '\\' else 1
            i = j + 1
        elif c == '"':
            j = i + 1
            while src[j] != '"':
                j += 2 if src[j] == '\\' else 1
            toks.append((i, j + 1, src[i + 1:j]))
            i = j + 1
        elif c == '#' and src[max(0, src.rfind('\n', 0, i) + 1):i].strip() == '' and src.startswith('#include', i):
            i = src.find('\n', i)
        else:
            i += 1
    seqs = []
    for s, e, body in toks:
        if seqs and re.fullmatch(r'\s*', src[seqs[-1][1]:s]):
            seqs[-1] = (seqs[-1][0], e, seqs[-1][2] + body)
        else:
            seqs.append((s, e, body))
    return [(s, e, c_bytes(b)) for s, e, b in seqs]


ALPHA = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz'


def code(i):
    return ALPHA[i // 62] + ALPHA[i % 62]


def close_paren(src, i):
    depth = 0
    while True:
        c = src[i]
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
            if depth == 0:
                return i
        elif c in '"\'':
            j = i + 1
            while src[j] != c:
                j += 2 if src[j] == '\\' else 1
            i = j
        i += 1


MACROS = {'G_ASSERT': '((%s) ? (void)0 : G_Assert_Report("%s", __FILE__, __LINE__))',
          'FAIL_IF': 'if ((%s) && (Fail_If_Report("%s", __FILE__, __LINE__), 1))'}


def expand_asserts(src, wanted):
    """The assert macros whose #expr is one of wanted, written out (the same code; the literal then replaceable)."""
    n = 0
    for mac, form in MACROS.items():
        i = 0
        while True:
            i = src.find(mac + '(', i)
            if i < 0:
                break
            if i and (src[i - 1].isalnum() or src[i - 1] == '_'):
                i += 1
                continue
            j = close_paren(src, i + len(mac))
            expr = src[i + len(mac) + 1:j]
            text = ' '.join(expr.split())
            if text.encode('latin-1') in wanted:
                lit = text.replace('\\', '\\\\').replace('"', '\\"')
                rep = form % (expr, lit)
                src = src[:i] + rep + src[j + 1:]
                n += 1
                i += len(rep)
            else:
                i = j
    return src, n


def main_standin(argv):
    ap = argparse.ArgumentParser(prog='stage1data.py standin')
    ap.add_argument('plan')
    ap.add_argument('src')
    ap.add_argument('out')
    ap.add_argument('--texts', required=True, help='oldreg TSV with ours addresses + the exe to read texts')
    ap.add_argument('--data-cut', default='', help='SRC_TEXT=>NEW_TEXT replacement for the plain .data (once)')
    a = ap.parse_args(argv)
    text_of = {}
    for line in list(open(a.texts))[1:]:
        f = line.rstrip('\n').split('\t')
        text_of[int(f[0])] = bytes.fromhex(f[6])[:-1]
    plan = [l.rstrip('\n').split('\t') for l in list(open(a.plan))[1:]]
    src = open(a.src, encoding='latin-1').read()
    wanted = {text_of[int(f[0])] for f in plan if f[3] not in ('', 'None') and (f[3].startswith('=') or int(f[3]) != int(f[1]))}
    src, nexp = expand_asserts(src, wanted)
    filelit = next((t for t in wanted if t.lower().endswith(b'.cpp') and b'\\' in t), None)
    seqs = literals(src)
    by_text = {}
    for s, e, b in seqs:
        by_text.setdefault(b, []).append((s, e))
    edits, missing, done, head = [], [], 0, ''
    for f in plan:
        i, n, old = int(f[0]), int(f[1]), f[3]
        if old.startswith('='):            # the old object's literal here: today's literal number old[1:], unchanged
            t, c = text_of[i], text_of[int(old[1:])]
            s0, e0 = by_text[c][0]
            for s, e in by_text[t]:
                edits.append((s, e, src[s0:e0]))
            done += 1
            continue
        if old in ('', 'None') or int(old) == n:
            continue
        old = int(old)
        t = text_of[i]
        if t == filelit:
            ph = ('`' + code(i) + 'Z' * 600)[:old - 1]
            head = f'#line 1 "{ph}"\n'
            done += 1
            continue
        if t not in by_text:
            missing.append((i, t[:40]))
            continue
        ph = ('`' + code(i) + 'Z' * 600)[:old - 1]
        if len(ph) < 3:
            missing.append((i, f'placeholder too short for old length {old}'))
            continue
        for s, e in by_text[t]:
            edits.append((s, e, '"' + ph + '"'))
        done += 1
    for s, e, r in sorted(edits, reverse=True):
        src = src[:s] + r + src[e:]
    note = ('// Stage-1 stand-in (the 2004-02-05 link) of ' + os.path.basename(a.src) + ' for the two-stage exact build\n'
            '// (docs/binary.md 5.15, D313): written by tools/re/stage1data.py standin from the 2004-03-17 source.\n'
            '// Only its .data sizes are the old object\'s (read from client.exe); its code is today\'s.\n')
    src = note + head + src
    if a.data_cut:
        old, new = a.data_cut.split('=>')
        if src.count(old) != 1:
            raise SystemExit(f'--data-cut: {src.count(old)} matches')
        src = src.replace(old, new)
    open(a.out, 'w', encoding='latin-1', newline='').write(src)
    print(f'asserts written out: {nexp}; __FILE__ by #line: {bool(head)}')
    print(f'{done} literals given their old length ({len(edits)} places); not in the source: {len(missing)}')
    for m in missing:
        print('  not replaced:', m)


def function_body(src, name):
    """(index after the body's '{', index of its closing '}' line) of the definition of NAME (Class::Function): the
    one line that starts a definition of it followed by a line '{', closed by the first line '}' at column 0."""
    hits = [m for m in re.finditer(r'^[^\n;/]*\b' + re.escape(name) + r'\([^\n;]*\)\s*(?:const\s*)?\n\{', src, re.M)]
    if len(hits) != 1:
        raise SystemExit(f'{name}: {len(hits)} definitions')
    start = hits[0].end()
    end = src.index('\n}\n', start) + 1
    return start, end


def main_code(argv):
    ap = argparse.ArgumentParser(prog='stage1data.py code')
    ap.add_argument('src')
    ap.add_argument('out')
    ap.add_argument('--pad', action='append', default=[], help='Class::Function=N: N inline-asm nops at the body start')
    ap.add_argument('--cut', action='append', default=[], help='Class::Function|LINE: drop the body line LINE (stripped)')
    a = ap.parse_args(argv)
    src = open(a.src, encoding='latin-1', newline='').read()
    nl = '\r\n' if '\r\n' in src else '\n'
    src = src.replace('\r\n', '\n')
    for c in a.cut:
        name, line = c.split('|', 1)
        s0, e0 = function_body(src, name)
        body = src[s0:e0].split('\n')
        hit = [i for i, l in enumerate(body) if l.strip() == line.strip()]
        if len(hit) != 1:
            raise SystemExit(f'--cut {c}: {len(hit)} lines')
        body[hit[0]] = ''                 # an empty line: the later lines keep their numbers (__LINE__)
        src = src[:s0] + '\n'.join(body) + src[e0:]
    for p_ in a.pad:
        name, n = p_.rsplit('=', 1)
        s0, _e = function_body(src, name)
        src = src[:s0] + ' ' + ' '.join(['__asm nop'] * int(n)) + src[s0:]   # on the '{' line: no line moves
    note = ("// Its code is today's except the stage-1 .text sizes (tools/re/stage1data.py code: " +
            ', '.join(a.pad + ['cut ' + c for c in a.cut]) + '): filler that stage 2 replaces.\n')
    old = "// Only its .data sizes are the old object's (read from client.exe); its code is today's.\n"
    if old in src:
        src = src.replace(old, "// Its .data sizes are the old object's (read from client.exe).\n" + note, 1)
    else:
        src = note + src
    open(a.out, 'w', encoding='latin-1', newline='').write(src.replace('\n', nl))
    print(f'{len(a.pad)} functions padded, {len(a.cut)} lines cut')


def text_comdats(path):
    """[(size, name, body)] of an object's .text COMDAT sections in section order (name: the section's first
    external function symbol)."""
    import struct
    d = open(path, 'rb').read()
    nsec, opt = struct.unpack_from('<H', d, 2)[0], struct.unpack_from('<H', d, 16)[0]
    symoff, nsym = struct.unpack_from('<II', d, 8)
    strtab = symoff + nsym * 18
    names, i = {}, 0
    while i < nsym:
        name, value, sec, typ, cls, naux = struct.unpack_from('<8sIhHBB', d, symoff + i * 18)
        if name[:4] == b'\0\0\0\0':
            o = strtab + struct.unpack_from('<I', name, 4)[0]
            name = d[o:d.index(b'\0', o)]
        else:
            name = name.rstrip(b'\0')
        if sec > 0 and value == 0 and cls in (2, 3) and typ == 0x20 and sec not in names:
            names[sec] = name.decode('latin-1')
        i += 1 + naux
    out = []
    for n in range(1, nsec + 1):
        o = 20 + opt + 40 * (n - 1)
        size, raw = struct.unpack_from('<II', d, o + 16)
        if d[o:o + 8].rstrip(b'\0') == b'.text' and struct.unpack_from('<I', d, o + 36)[0] & 0x1000:
            out.append((size, names.get(n, '?'), d[raw:raw + size]))
    return out


def main_textcheck(argv):
    ap = argparse.ArgumentParser(prog='stage1data.py textcheck')
    ap.add_argument('today')
    ap.add_argument('stage1')
    ap.add_argument('--slot', action='append', default=[], help='DECORATED=SLOT: the client slot it must give')
    a = ap.parse_args(argv)
    t, s = text_comdats(a.today), text_comdats(a.stage1)
    tn, sn = [x[1] for x in t], [x[1] for x in s]
    print(f'.text COMDATs: today {len(tn)}, stage 1 {len(sn)}; only today: {sorted(set(tn) - set(sn))}; '
          f'only stage 1: {sorted(set(sn) - set(tn))}')
    common = set(tn) & set(sn)
    print('shared ones in the same order:', [n for n in tn if n in common] == [n for n in sn if n in common])
    ts, ss = {x[1]: x[0] for x in t}, {x[1]: x for x in s}
    slots = dict(x.rsplit('=', 1) for x in a.slot)
    diff = [n for n in tn if n in common and ts[n] != ss[n][0] and n not in slots]
    print(f'other sizes changed: {len(diff)}', diff[:8])
    for n, want in slots.items():
        size, _n, body = ss[n]
        slot = (size + size // 4 + 15) & ~15
        code = len(body.rstrip(bytes([0x90])))
        fits = [x for x in range(16, int(want) + 16, 16) if (x + x // 4 + 15) & ~15 == int(want)]
        hint = ''
        if slot != int(want):
            hint = (f'; code window ({fits[-1] - 16}, {fits[-1]}]: {fits[-1] - code:+d} bytes (one nop each once the '
                    f'pad is there)' if fits else '; no COMDAT size gives that slot')
        print(f'  {n[:60]:60s} today {ts.get(n)} stage 1 {size} (code {code}) '
              f'slot {slot} client {want} {"ok" if slot == int(want) else "MISS"}{hint}')


def coff_data(path):
    """An object's .data contributions: [(size, alignment, COMDAT symbol name or None)]."""
    import struct
    o = open(path, 'rb').read()
    if struct.unpack_from('<HH', o, 0) == (0, 0xFFFF):
        return []
    _, n, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', o, 0)
    secs = []
    for i in range(n):
        b = 20 + opt + 40 * i
        secs.append((o[b:b + 8].rstrip(b'\0').decode('latin-1'), struct.unpack_from('<I', o, b + 16)[0],
                     struct.unpack_from('<I', o, b + 36)[0]))
    strt, names, i = symp + 18 * nsym, {}, 0
    while i < nsym:
        e = o[symp + 18 * i:symp + 18 * i + 18]
        nm = e[:8]
        if nm[:4] == b'\0\0\0\0':
            p = struct.unpack_from('<I', nm, 4)[0]
            nm = o[strt + p:o.index(b'\0', strt + p)]
        else:
            nm = nm.rstrip(b'\0')
        sec, _, cls, naux = struct.unpack_from('<hHBB', e, 12)
        if sec > 0 and cls in (2, 3) and nm.decode('latin-1') != secs[sec - 1][0]:
            names.setdefault(sec, nm.decode('latin-1'))
        i += 1 + naux
    out = []
    for k, (nm, sz, ch) in enumerate(secs, 1):
        if nm == '.data' and not ch & 0x80:
            out.append((sz, 1 << (((ch >> 20) & 0xF) - 1) if (ch >> 20) & 0xF else 16,
                        names.get(k) if ch & 0x1000 else None))
    return out


STAND_INS = ('ui_registration.obj', 'main.obj', 'pkdirlock.obj', 'pkglobalplayerstatus.obj', 'fp_tt.obj')


def main_datatail(argv):
    ap = argparse.ArgumentParser(prog='stage1data.py datatail')
    ap.add_argument('exe')
    ap.add_argument('map')
    ap.add_argument('--stage1', help='the stage-1 tree: its build/app/obj gives the stand-in objects')
    ap.add_argument('--build', default=os.path.join(REPO, 'build'))
    a = ap.parse_args(argv)
    m = open(a.map, encoding='latin-1').read()
    grp = {g.group(3): (int(g.group(1), 16), int(g.group(2), 16))
           for g in re.finditer(r'^ 0003:([0-9a-f]{8}) ([0-9a-f]{8})H (\.data|\.bss)\s', m, re.M)}
    d0, dl = grp['.data']
    syms = [(int(g.group(1), 16), g.group(2), g.group(3)) for g in
            re.finditer(r'^ 0003:([0-9a-f]{8})\s+(\S+)\s+[0-9a-f]{8}(?: [f ] [i ]|\s+)\s*(\S+)\s*$', m, re.M)]
    syms = [r for r in syms if d0 <= r[0] < d0 + dl]
    placed = {}
    for _, nm, o in syms:
        placed.setdefault(o, set()).add(nm)
    last_line = max(x for x, _, o in syms if ':' not in o)
    lib0 = min(x for x, _, o in syms if ':' in o and x > last_line)
    import pefile
    pe = pefile.PE(a.exe, fast_load=True)
    sec = next(s for s in pe.sections if s.Name.rstrip(b'\0') == b'.data')
    raw = sec.get_data()
    end = max(i for i in range(min(len(raw), d0 + dl)) if raw[i]) + 1
    end = (end + 3) & ~3
    sx, n = 0, 0
    others = {nm for o, names in placed.items() if o not in STAND_INS for nm in names}
    for lib in ('app', 'wlib', 'wnet'):
        d = os.path.join(a.build, lib, 'obj')
        for o in sorted(os.listdir(d)):
            if not o.endswith('.obj'):
                continue
            p = os.path.join(a.stage1, 'build', 'app', 'obj', o) if a.stage1 and lib == 'app' and o in STAND_INS \
                else os.path.join(d, o)
            for sz, _, comdat in coff_data(p):
                standin = a.stage1 and lib == 'app' and o in STAND_INS
                if comdat is None or comdat in placed.get(o, ()) or o not in placed or (standin and comdat not in others):
                    sx += tail_x(sz)
                    n += 1
    for nm, sz, _ in [(c[2], c[0], 0) for c in coff_data(os.path.join(a.build, 'wwlib', 'obj', 'rawfile.obj'))]:
        sx += tail_x(sz)
        n += 1
    L = end - lib0
    want = end + 256 + (L + sx) // 5
    print(f'.data group 0003:{d0:08x} + {dl:#x}, end {d0 + dl:#x}; library contributions {lib0:#x}-{end:#x} ({L} bytes)')
    print(f'line objects: {n} .data contributions, sum x {sx}; predicted end {want:#x} '
          f'(.bss {(want + 7) & ~7:#x}), map {d0 + dl:#x} (.bss {grp[".bss"][0]:#x}): {d0 + dl - want:+d}')


def main():
    cmds = {'find': main_find, 'plan': main_plan, 'standin': main_standin, 'code': main_code,
            'textcheck': main_textcheck, 'datatail': main_datatail}
    if len(sys.argv) < 2 or sys.argv[1] not in cmds:
        raise SystemExit(__doc__)
    cmds[sys.argv[1]](sys.argv[2:])


if __name__ == '__main__':
    main()
