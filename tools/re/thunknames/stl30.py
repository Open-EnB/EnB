"""SGI STL 3.0's decorated names for the hash containers' thunk slots (2026-11-30).

Retail's hash_map / hash_set / hashtable are spelled as SGI STL 3.0 (`select1st`, `__hashtable_node`,
`__hashtable_iterator`, `new_node`, `bkt_num_key`, ...), not as the 3.3 that libs/sgistl imports (D87): the hashtable
members of every instantiation whose value type is already retail's hash onto their slots in 3.0's spelling and
none in 3.3's (docs/binary.md 5.11). This tool writes those names by compiling, not by editing strings (a type
changed inside a decorated name renumbers its back-references):

  1. the hash-container names of the state (off the order, and on it: an instantiation named only by an
     anchor still has off slots) are demangled on the VC6 VM (UnDecorateSymbolName, stl30/undname.c);
  2. one translation unit explicitly instantiates every hashtable / hash_map / hash_set / iterator they
     mention, over dummy types of the names' class / struct kinds; it is compiled against our libs/sgistl
     (the control: it must give our own names back) and against SGI 3.0's headers (roots.SGI_STL30, adapted
     here by exact edits) once per bucket-allocator form (BUCKET_ALLOC, stl30/shim30.h);
  3. each off-order name is paired with the compiled 3.0 name of the same function (the demangled forms,
     3.3's spellings mapped to 3.0's and the bucket allocator masked) -> guesses_<form>.tsv for gapguess.

  python tools/re/thunknames/stl30.py build [--state F] [--forms D,F]
  python tools/re/thunknames/stl30.py respell --form D --state IN --out OUT
  python tools/re/thunknames/stl30.py selftest

`respell` replaces the off-order hash-container names of a state by their 3.0 spelling (off names bound no
window; propagate.py rewrites them too), so a class round scores a value type on every slot of its containers.
Forms: D = std::_Bucket_allocator (D87's), F = ::FastSTLAllocator (Renegade's wwlib), SC / SS / GC / GS =
placeholder QqBucketAlloc<kind> in std or the global namespace as a class or struct, NC / NS nested in the
hashtable (not a template) (for a name search).
Scratch: .work/names/stl30/; on the VM: <vc6.WORK>\\stl30.
"""
import argparse
import collections
import csv
import io
import os
import re
import sys
import tarfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', '..', 'vc6'))
import paths  # noqa: E402  (also puts tools/re on sys.path)
import roots  # noqa: E402

FAMILY = re.compile(r'hashtable@|_Hashtable_|__hashtable_|hash_map@|hash_set@')
FORMS = {'D': '_Bucket_allocator<node*>', 'F': '::FastSTLAllocator<node*>',
         'SC': 'QqBucketAllocSC<node*>', 'SS': 'QqBucketAllocSS<node*>',
         'GC': '::QqBucketAllocGC<node*>', 'GS': '::QqBucketAllocGS<node*>',
         'NC': 'QqBucketAllocNC', 'NS': 'QqBucketAllocNS'}   # N*: a class / struct nested in the hashtable
# 3.3's spellings -> 3.0's (identifiers and members)
TO30 = [('_Hashtable_const_iterator', '__hashtable_const_iterator'), ('_Hashtable_iterator', '__hashtable_iterator'),
        ('_Hashtable_node', '__hashtable_node'), ('_Select1st', 'select1st'), ('_Identity', 'identity')]
M30 = {'_M_new_node': 'new_node', '_M_delete_node': 'delete_node', '_M_initialize_buckets': 'initialize_buckets',
       '_M_bkt_num_key': 'bkt_num_key', '_M_bkt_num': 'bkt_num', '_M_copy_from': 'copy_from',
       '_M_next_size': 'next_size', '_M_erase_bucket': 'erase_bucket'}
# SGI 3.0's headers for VC6: (old, new, count) exact edits
EDITS30 = {
    'stl_hashtable.h': [('  vector<node*,Alloc> buckets;',
                         '  class QqBucketAllocNC : public allocator<node*> {};\n'
                         '  struct QqBucketAllocNS : public allocator<node*> {};\n'
                         '  vector<node*, BUCKET_ALLOC > buckets;', 1),
                        ('vector<node*, A> tmp', 'vector<node*, BUCKET_ALLOC > tmp', 1),
                        ('typename hashtable<', 'hashtable<', None)],
    'stl_hash_set.h': [('pair<typename ht::iterator, bool>', 'pair<ht::iterator, bool>', None)],
    'stl_hash_map.h': [], 'stl_hash_fun.h': []}
# our libs/sgistl for the control: D87 dropped the hashtable's allocator argument, not hash_map's
EDITS33 = {'stl_hash_map.h': [('_M_ht(__n, __hf, __eql, __a)', '_M_ht(__n, __hf, __eql)', None)],
           'stl_hash_set.h': [('_M_ht(__n, __hf, __eql, __a)', '_M_ht(__n, __hf, __eql)', None)]}
FN = ('public: template<class A> size_t operator()(const A&) const { return 0; } '
      'template<class A, class B> bool operator()(const A&, const B&) const { return true; }')
CL = 'cl /nologo /c /MT /O2 /Zm800'


def targs(s, i):
    """s[i] == '<': (top-level template arguments, index of the matching '>')."""
    depth, cur, out = 0, '', []
    for j in range(i, len(s)):
        ch = s[j]
        if ch == '<':
            depth += 1
            if depth == 1:
                continue
        elif ch == '>':
            depth -= 1
            if depth == 0:
                out.append(cur.strip())
                return out, j
        elif ch == ',' and depth == 1:
            out.append(cur.strip())
            cur = ''
            continue
        cur += ch
    raise ValueError(s)


def to30(d):
    for a, b in TO30:
        d = re.sub(r'\b' + a + r'\b', b, d)
    for a, b in M30.items():
        d = re.sub(r'::' + a + r'\(', '::' + b + '(', d)
    return d


def to33(d):
    for a, b in TO30:
        d = re.sub(r'\b' + b + r'\b', a, d)
    return d


def bucket_mask(d):
    """Every vector<hashtable node *, X> with X replaced by BUCKET."""
    out, i = '', 0
    while True:
        j = d.find('std::vector<', i)
        if j < 0:
            return out + d[i:]
        lt = j + len('std::vector')
        a, k = targs(d, lt)
        if len(a) == 2 and 'hashtable_node' in a[0] and a[0].endswith('*'):
            out += d[i:lt] + '<' + a[0] + ',BUCKET>'
        else:
            out += d[i:k + 1]
        i = k + 1


def edited(src_dir, name, edits):
    text = open(os.path.join(src_dir, name), 'rb').read().decode('latin-1').replace('\r\n', '\n')
    text = re.sub(r'#include <stl_\w+\.h>\n', '', text) if src_dir == roots.SGI_STL30 else text
    for old, new, n in edits.get(name, []):
        c = text.count(old)
        if c == 0 or (n is not None and c != n):
            raise SystemExit(f'{name}: {old!r} occurs {c} times')
        text = text.replace(old, new)
    return text


def translation_unit(dems, shim):
    """The explicit instantiations of every container the demangled names mention, with dummy types."""
    ids = set()     # (kind, the instantiation in 3.0's spelling): the state holds both spellings
    for d in dems:
        d = to30(d)
        for m in re.finditer(r'std::(hashtable|hash_map|hash_set|__hashtable_iterator|__hashtable_const_iterator)<', d):
            _, j = targs(d, m.end() - 1)
            ids.add((m.group(1), d[m.start():j + 1]))
    plain, tmpl, nested, keys = {}, {}, collections.defaultdict(dict), set()
    for kind, t in ids:
        for m in re.finditer(r'\b(class|struct) ((?!std::)[A-Za-z_]\w*(?:::\w+)*)(<?)', t):
            k, name, lt = m.groups()
            if lt:
                tmpl[name] = k
            elif '::' in name:
                outer, inner = name.split('::', 1)
                nested[outer][inner] = k
            else:
                plain[name] = k
        if kind == 'hashtable':
            keys.add(targs(t, t.index('<'))[0][1])
    out = [f'#include "{shim}.h"']
    out += [f'{k} {n} {{ {FN} }};' for n, k in sorted(plain.items()) if n not in nested]
    out += [f'{plain.get(n, "class")} {n} {{ public: ' + ' '.join(f'{k} {i} {{ {FN} }};' for i, k in inner.items())
            + ' };' for n, inner in sorted(nested.items())]
    out += [f'template<class T> {k} {n} {{}};' for n, k in sorted(tmpl.items())]
    out.append('namespace std {')
    out += [f'template<> struct hash<{key}> {{ size_t operator()({key} p) const {{ return (size_t)p; }} }};'
            for key in sorted(keys) if key.endswith('*') and 'char' not in key]
    out.append('}')
    order = {'hashtable': 0, '__hashtable_iterator': 1, '__hashtable_const_iterator': 1, 'hash_map': 2, 'hash_set': 2}
    uses = 0
    for kind, t in sorted(ids, key=lambda x: (order[x[0]], x[1])):
        t2 = re.sub(r'\b(class|struct) ', '', t)   # VC6 reads `struct X<..>` as a specialisation
        out.append(f'template {"class" if order[kind] != 1 else "struct"} {t2};')
        if order[kind] == 2:          # the implicit destructor is emitted only by a use
            out.append(f'void use_{uses}() {{ {t2} x; }}')
            uses += 1
    return '\n'.join(out) + '\n', len(ids)


class VM:
    """The VC6 VM's scratch directory <vc6.WORK>\\stl30 (vc6.py's ssh / scp, the first host)."""
    def __init__(self):
        import vc6
        self.vc6 = vc6
        self.dir = vc6.WORK + r'\stl30'
        vc6.ensure_work()
        vc6.ssh(f'cmd /c if not exist "{self.dir}" mkdir "{self.dir}"', check=False)

    def put_tar(self, files):
        """files: {path in the VM dir (/ separated): bytes}."""
        buf = io.BytesIO()
        with tarfile.open(fileobj=buf, mode='w') as tar:
            for name, data in files.items():
                info = tarfile.TarInfo(name)
                info.size = len(data)
                tar.addfile(info, io.BytesIO(data))
        local = paths.work('stl30', 'put.tar')
        open(local, 'wb').write(buf.getvalue())
        self.vc6.scp(local, self.vc6.remote(self.dir + r'\put.tar'))
        self.bat('tar -xf put.tar', 'del put.tar')

    def get(self, name):
        local = paths.work('stl30', name)
        self.vc6.scp(self.vc6.remote(self.dir + '\\' + name), local)
        return local

    def bat(self, *lines):
        p = self.vc6.run_bat([f'cd /d "{self.dir}"'] + list(lines))
        return p.stdout + p.stderr

    def undname(self, names, tag):
        """{decorated: undecorated} for the names, through stl30/undname.c built in the VM."""
        src = open(os.path.join(HERE, 'stl30', 'undname.c'), 'rb').read()
        self.put_tar({'undname.c': src, f'{tag}.txt': ('\n'.join(names) + '\n').encode()})
        self.bat('if not exist undname.exe cl /nologo undname.c imagehlp.lib >nul', f'undname < {tag}.txt > {tag}_dem.txt')
        out = {}
        for line in open(self.get(f'{tag}_dem.txt'), errors='replace'):
            if '\t' in line:
                m, d = line.rstrip('\r\n').split('\t', 1)
                out[m] = d
        return out


def defined_functions(sym_path):
    out = set()
    for line in open(sym_path, errors='replace'):
        m = re.search(r'SECT\w+\s+notype \(\)\s+External\s+\|\s+(\S+)', line)
        if m:
            out.add(m.group(1))
    return out


def load_state(path):
    return list(csv.DictReader(open(path), delimiter='\t'))


def build(a):
    rows = [r for r in load_state(a.state) if FAMILY.search(r['name']) and 'Unknown' not in r['name']]
    off = {r['name']: r['slot'] for r in rows if r['on_order'] == 'off'}
    vm = VM()
    dem = vm.undname(sorted({r['name'] for r in rows}), 'state')
    print(f'state names: {len(rows)} ({len(off)} off the order), demangled {len(dem)}')
    tu33, n = translation_unit(dem.values(), 'shim33')   # libs/sgistl spells 3.0's identifiers too (ID30)
    tu30, _ = translation_unit(dem.values(), 'shim30')
    files = {'tu33.cpp': tu33.encode(), 'tu30.cpp': tu30.encode(),
             'shim30.h': open(os.path.join(HERE, 'stl30', 'shim30.h'), 'rb').read(),
             'shim33.h': b'#include <list>\n#include <memory>\n#include "sgi33/hash_map.h"\n#include "sgi33/hash_set.h"\n'
                         b'namespace std {\ntemplate<class I, class N> inline void distance(I f, I l, N& n) '
                         b'{ for (; f != l; ++f) ++n; }\n}\n'}
    sgi33 = os.path.join(paths.REPO, 'libs', 'sgistl')
    for f in os.listdir(sgi33):
        if f.endswith('.h'):
            files['sgi33/' + f] = edited(sgi33, f, EDITS33).encode()
    for f in EDITS30:
        files['sgi30/' + f] = edited(roots.SGI_STL30, f, EDITS30).encode()
    vm.put_tar(files)
    print(f'translation units: {n} instantiations')
    forms = a.forms.split(',')
    lines = ['del *.obj *.sym 2>nul', f'{CL} /Fotu33.obj tu33.cpp > tu33.log 2>&1', 'dumpbin /symbols tu33.obj > tu33.sym']
    for f in forms:
        lines += [f'{CL} "/DBUCKET_ALLOC={FORMS[f]}" /Fotu30{f}.obj tu30.cpp > tu30{f}.log 2>&1',
                  f'dumpbin /symbols tu30{f}.obj > tu30{f}.sym']
    vm.bat(*lines)
    compiled = {}
    for v in ['33'] + forms:
        tag = v if v == '33' else '30' + v
        compiled[v] = defined_functions(vm.get(f'tu{tag}.sym'))
        if not compiled[v]:
            raise SystemExit(f'tu{tag}: no symbols (see {vm.dir}\\tu{tag}.log)')
    back = sum(1 for m in off if m in compiled['33'])
    print(f'control (libs/sgistl as it is): {len(compiled["33"])} functions; {back} of {len(off)} off names given back')
    cdem = vm.undname(sorted(set().union(*[compiled[f] for f in forms])), 'compiled')
    for f in forms:
        table = {bucket_mask(cdem[m]): m for m in compiled[f] if m in cdem}
        c = collections.Counter()
        with open(paths.work('stl30', f'guesses_{f}.tsv'), 'w', newline='') as fh:
            w = csv.writer(fh, delimiter='\t', lineterminator='\n')
            w.writerow(['slot', 'name', 'tier', 'note'])
            for m33, slot in sorted(off.items(), key=lambda x: x[1]):
                g = table.get(bucket_mask(to30(dem[m33]))) if m33 in dem else None
                c['paired' if g else 'unpaired'] += 1
                if g and g != m33:
                    w.writerow([slot, g, 'stl30', f'SGI STL 3.0, bucket form {f}'])
                    c['differs'] += 1
        print(f'form {f}: {len(compiled[f])} functions; paired {c["paired"]} (differs {c["differs"]}), '
              f'unpaired {c["unpaired"]} -> {paths.work("stl30", f"guesses_{f}.tsv")}')


def respell(a):
    from gapguess import State
    st = State(path=a.state)
    old = {}
    for r in csv.DictReader(open(paths.work('stl30', f'guesses_{a.form}.tsv')), delimiter='\t'):
        i = st.index[int(r['slot'], 16)]
        if i in st.onset or st.names[i] == r['name']:
            continue
        old[i] = (st.names[i], st.how[i])
        st.names[i] = r['name']
        st.how[i] = (st.how[i] + '; ' if st.how[i] else '') + 'stl30 respell'
    # a respelled name never becomes an anchor here (gapguess.py test decides that): one that lands on the run
    # gets its old name back, until none does
    while True:
        st.recompute()
        back = [i for i in old if i in st.onset]
        if not back:
            break
        for i in back:
            st.names[i], st.how[i] = old.pop(i)
    st.write(a.out)
    print(f'respelled {len(old)} off names -> {a.out}; {st.summary()}')


def _selftest():
    d33 = ('public: void __thiscall std::hashtable<struct std::pair<int const ,int>,int,struct std::hash<int>,'
           'struct std::_Select1st<struct std::pair<int const ,int> >,struct std::equal_to<int>,class std::allocator<int> >'
           '::_M_delete_node(struct std::_Hashtable_node<struct std::pair<int const ,int> > *)')
    d30 = to30(d33)
    assert 'std::select1st<' in d30 and '::delete_node(' in d30 and 'std::__hashtable_node<' in d30, d30
    assert to33(d30).replace('::delete_node(', '::_M_delete_node(') == d33
    v = ('std::vector<struct std::__hashtable_node<int> *,class std::_Bucket_allocator<struct std::__hashtable_node<int> *> >'
         '::size(void)const ')
    assert bucket_mask(v) == 'std::vector<struct std::__hashtable_node<int> *,BUCKET>::size(void)const ', bucket_mask(v)
    assert bucket_mask('std::vector<int,class std::allocator<int> >') == 'std::vector<int,class std::allocator<int> >'
    assert targs('a<b<c,d>,e>', 1) == (['b<c,d>', 'e'], 10)
    print('stl30 self-test passed')


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('cmd', choices=('build', 'respell', 'selftest'))
    ap.add_argument('--state', default=paths.STATE)
    ap.add_argument('--forms', default='D,F')
    ap.add_argument('--form', default='D')
    ap.add_argument('--out')
    a = ap.parse_args()
    {'build': build, 'respell': respell, 'selftest': lambda a: _selftest()}[a.cmd](a)


if __name__ == '__main__':
    main()
