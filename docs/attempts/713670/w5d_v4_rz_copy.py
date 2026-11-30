HYPOTHESIS = '0x713670 residue 6, diagnostic: on 0x70E850 an extra operator[] expansion inside a copy of the inlined matrix function flips its x87 schedule; the same on Rotate_Z(angle): a file-static copy of EA Rotate_Z with m[i][j] / m[i].X / Row-style access, only at the first Rotate_Z site (the second stays EA, out of line as the client)'
FILE = 'app/client/extrap.cpp'
SYMBOL = 'Unknown713520Class::Unknown_1C'
ADDRESS = 0x713670

HD = '// NOT EXACT: 0x713670 register'
RZ = '\t\t\ttransform.Rotate_Z(angle);\n'
src = open(FILE, encoding='utf-8').read()
assert src.count(HD) == 1
a = src.index('void Unknown713520Class::Unknown_1C(')
b = src.index('\n}\n', a)
assert src[a:b].count(RZ) == 1

def body(acc):
    rows = []
    for r in range(3):
        rows.append('tmp1 = %s; tmp2 = %s; %s = (float)( c*tmp1 + s*tmp2); %s = (float)(-s*tmp1 + c*tmp2);' % (acc(r, 0), acc(r, 1), acc(r, 0), acc(r, 1)))
    return ' '.join(rows)

def helper(acc, kw='static __forceinline'):
    return ('%s void W5d_RZ(Matrix3D & m, float theta) { float tmp1, tmp2; float c, s; c = cosf(theta); s = sinf(theta); ' % kw
            + body(acc) + ' }\n')

ACC = {
    'mij': lambda r, k: 'm[%d][%d]' % (r, k),
    'mrx': lambda r, k: 'm[%d].%s' % (r, 'XY'[k]),
    'mix': lambda r, k: ('m[%d][%d]' % (r, k)) if k == 0 else ('m[%d].%s' % (r, 'XY'[k])),
}
FORMS = {}
for name, acc in ACC.items():
    for kwn, kw in (('f', 'static __forceinline'), ('i', 'static inline')):
        FORMS['%s_%s' % (name, kwn)] = [(src[src.index(HD):src.index('\n', src.index(HD)) + 1], helper(acc, kw).rstrip('\n') + ' ' + src[src.index(HD):src.index('\n', src.index(HD)) + 1]),
                                       (RZ, '\t\t\tW5d_RZ(transform, angle);\n')]
