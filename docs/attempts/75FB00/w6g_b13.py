HYPOTHESIS = '0x75FB00 r0: row locals at site 1 move both corner sites (b12, 28); night lever 3 (first-definition order) inside the rotation: v components copied to locals in each of 6 declaration orders, row locals in 3 orders, per site, under the Extent temporary with 0 / 1 unused Vector3'
FILE = 'app/client/enbscene.cpp'
SYMBOL = 'ENBSceneClass::Unknown_75FB00'
ADDRESS = 0x75FB00

exec(open('.work/W6g/b1.py', encoding='utf-8').read().split('FORMS = {}')[0])
import itertools

EXT = '\t\t\t\tobj_box.Extent.X += radius;\n\t\t\t\tobj_box.Extent.Y += radius;\n\t\t\t\tobj_box.Extent.Z += radius;\n'
EXT_V = '\t\t\t\tobj_box.Extent += Vector3(radius, radius, radius);\n\n\n'
ELSE = '\t\t}\n\t}\n}\n\n/*\n** Reconstruction notes (WE5'
for x in (EXT, ELSE):
    assert src.count(x) == 1, x

ROWS0 = rrow(0, 0) + rrow(1, 0) + rrow(2, 0)
ROWEXPR = {'x': 'A[0][0] * v->X + A[0][1] * v->Y + A[0][2] * v->Z', 'y': 'A[1][0] * v->X + A[1][1] * v->Y + A[1][2] * v->Z',
           'z': 'A[2][0] * v->X + A[2][1] * v->Y + A[2][2] * v->Z'}
RVS = {}
for order in ('xyz', 'zyx', 'yxz'):
    RVS['r' + order] = ALIAS + ''.join('float %s = %s; ' % (c, ROWEXPR[c]) for c in order) + 'out->X = x; out->Y = y; out->Z = z; '
for perm in itertools.permutations('xyz'):
    o = ''.join(perm)
    decl = ''.join('float %s = v->%s; ' % (c, c.upper()) for c in o)
    RVS['v' + o] = ALIAS + decl + ('out->X = (A[0][0] * x + A[0][1] * y + A[0][2] * z); out->Y = (A[1][0] * x + A[1][1] * y + A[1][2] * z); '
                                   'out->Z = (A[2][0] * x + A[2][1] * y + A[2][2] * z); ')
CPB = 'Vector3 point = b.Extent; point.X *= params[0]; point.Y *= params[1]; point.Z *= params[2]; '


def helper(tag, rv):
    return ('static __forceinline void W6g_RV%s(const Matrix3 & A, const Vector3 & in, Vector3 * out) { %s}\n' % (tag, RVS[rv]) +
            'static inline void W6g_CP%s(const OBBoxClass & b, float params[3], Vector3 * set_point) { %s'
            'W6g_RV%s(b.Basis, point, set_point); Vector3::Add(b.Center, *set_point, set_point); }\n' % (tag, CPB, tag))


def endf(n):
    if n == 0:
        return []
    return [(ELSE, '\t\t}\n\t}\n\t' + ' '.join('Vector3 w%d;' % i for i in range(n)) + '\n}\n\n/*\n** Reconstruction notes (WE5')]


S1 = ['m'] + list(RVS)
S2 = ['m', 'rxyz', 'vxyz', 'vzyx', 'vyxz', 'rzyx']
FORMS = {}
for a in S1:
    for b in S2:
        if a == 'm' and b == 'm':
            continue
        head = ''
        hs = []
        if a != 'm':
            head += helper('1', a)
            hs.append((CP1, '\t\t\t\tW6g_CP1(to, params, &points[count]);\n'))
        if b != 'm':
            head += helper('2', b)
            hs.append((CP2, '\t\t\t\tW6g_CP2(from, params, &points[count]);\n'))
        hs.insert(0, (HD, head + HD))
        for n in (0, 1):
            FORMS['%s_%s_%d' % (a, b, n)] = hs + [(EXT, EXT_V)] + endf(n)
