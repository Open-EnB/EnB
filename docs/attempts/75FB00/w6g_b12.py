HYPOTHESIS = '0x75FB00 r0: the client to-site = our from-site pattern; site 2 never moves under symbol counts; factorial of per-site Compute_Point layer bodies (member, row locals, const v, assign copy, scale order YZX) x unused-Vector3 count 0/1/3 under the Extent temporary (EA ITV, r7 exact)'
FILE = 'app/client/enbscene.cpp'
SYMBOL = 'ENBSceneClass::Unknown_75FB00'
ADDRESS = 0x75FB00

exec(open('.work/W6g/b1.py', encoding='utf-8').read().split('FORMS = {}')[0])

EXT = '\t\t\t\tobj_box.Extent.X += radius;\n\t\t\t\tobj_box.Extent.Y += radius;\n\t\t\t\tobj_box.Extent.Z += radius;\n'
EXT_V = '\t\t\t\tobj_box.Extent += Vector3(radius, radius, radius);\n\n\n'
ELSE = '\t\t}\n\t}\n}\n\n/*\n** Reconstruction notes (WE5'
for x in (EXT, ELSE):
    assert src.count(x) == 1, x

ROWS0 = rrow(0, 0) + rrow(1, 0) + rrow(2, 0)
RVS = {
    'p': ALIAS + ROWS0,
    'l': ALIAS + ('float x = A[0][0] * v->X + A[0][1] * v->Y + A[0][2] * v->Z; float y = A[1][0] * v->X + A[1][1] * v->Y + A[1][2] * v->Z; '
                  'float z = A[2][0] * v->X + A[2][1] * v->Y + A[2][2] * v->Z; out->X = x; out->Y = y; out->Z = z; '),
    'c': ALIAS.replace('Vector3 * v;', 'const Vector3 * v;').replace('(Vector3 *)&in', '&in') + ROWS0,
}
CPS = {
    'p': 'Vector3 point = b.Extent; point.X *= params[0]; point.Y *= params[1]; point.Z *= params[2]; ',
    'a': 'Vector3 point; point = b.Extent; point.X *= params[0]; point.Y *= params[1]; point.Z *= params[2]; ',
    'y': 'Vector3 point = b.Extent; point.Y *= params[1]; point.Z *= params[2]; point.X *= params[0]; ',
}
BODIES = {'m': None, 'l': ('p', 'l'), 'c': ('p', 'c'), 'a': ('a', 'p'), 'y': ('y', 'p')}


def helper(tag, spec):
    cpb, rvb = spec
    return ('static __forceinline void W6g_RV%s(const Matrix3 & A, const Vector3 & in, Vector3 * out) { %s}\n' % (tag, RVS[rvb]) +
            'static inline void W6g_CP%s(const OBBoxClass & b, float params[3], Vector3 * set_point) { %s'
            'W6g_RV%s(b.Basis, point, set_point); Vector3::Add(b.Center, *set_point, set_point); }\n' % (tag, CPS[cpb], tag))


def endf(n):
    if n == 0:
        return []
    return [(ELSE, '\t\t}\n\t}\n\t' + ' '.join('Vector3 w%d;' % i for i in range(n)) + '\n}\n\n/*\n** Reconstruction notes (WE5')]


FORMS = {}
for b1n, b1 in BODIES.items():
    for b2n, b2 in BODIES.items():
        head = ''
        hs = []
        if b1:
            head += helper('1', b1)
            hs.append((CP1, '\t\t\t\tW6g_CP1(to, params, &points[count]);\n'))
        if b2:
            head += helper('2', b2)
            hs.append((CP2, '\t\t\t\tW6g_CP2(from, params, &points[count]);\n'))
        if head:
            hs.insert(0, (HD, head + HD))
        for n in (0, 1, 3):
            if b1n == 'm' and b2n == 'm' and n == 0:
                FORMS['m_m_0'] = [(EXT, EXT_V)]
                continue
            FORMS['%s_%s_%d' % (b1n, b2n, n)] = hs + [(EXT, EXT_V)] + endf(n)
