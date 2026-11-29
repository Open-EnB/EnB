HYPOTHESIS = '0x75FB00 residue 44: W5d indexed-term lever ((*v)[i] for v->X) applied per site in enbscene.cpp: a file-static __forceinline Inverse_Transform_Vector copy at the centre site, a file-static Compute_Point / Rotate_Vector copy at the corner sites, rows swept; the matrix3d.h header form as the reference'
FILE = 'app/client/enbscene.cpp'
SYMBOL = 'ENBSceneClass::Unknown_75FB00'
ADDRESS = 0x75FB00

src = open(FILE, encoding='utf-8').read()
HD = '// @0x75FB00\n'
ITVCALL = '\t\t\t\tMatrix3D::Inverse_Transform_Vector(obj->Get_Transform(), from.Center, &center);\n'
CP1 = '\t\t\t\tto.Compute_Point(params, &points[count]);\n'
CP2 = '\t\t\t\tfrom.Compute_Point(params, &points[count]);\n'
for x in (HD, ITVCALL, CP1, CP2):
    assert src.count(x) == 1, x

ALIAS = 'Vector3 tmp; Vector3 * v; if (out == &in) { tmp = in; v = &tmp; } else { v = (Vector3 *)&in; } '


def term(mask, i):
    return '(*v)[%d]' % i if mask & (1 << i) else 'v->' + 'XYZ'[i]


def irow(r, mask):
    # inverse (transpose) rotation row r: A[0][r]*x + A[1][r]*y + A[2][r]*z
    return 'out->%s = (A[0][%d] * %s + A[1][%d] * %s + A[2][%d] * %s); ' % ('XYZ'[r], r, term(mask, 0), r, term(mask, 1), r, term(mask, 2))


def rrow(r, mask):
    # forward rotation row r: A[r][0]*x + A[r][1]*y + A[r][2]*z
    return 'out->%s = (A[%d][0] * %s + A[%d][1] * %s + A[%d][2] * %s); ' % ('XYZ'[r], r, term(mask, 0), r, term(mask, 1), r, term(mask, 2))


def itv(m0, m1, m2):
    irv = ('static __forceinline void W6g_IRV(const Matrix3D & A, const Vector3 & in, Vector3 * out) { ' + ALIAS +
           irow(0, m0) + irow(1, m1) + irow(2, m2) + '}\n')
    return irv + ('static __forceinline void W6g_ITV(const Matrix3D & A, const Vector3 & in, Vector3 * out) { ' + ALIAS +
                  'Vector3 diff(v->X - A[0][3], v->Y - A[1][3], v->Z - A[2][3]); W6g_IRV(A, diff, out); }\n')


def cp(m0, m1, m2):
    rv = ('static __forceinline void W6g_RV(const Matrix3 & A, const Vector3 & in, Vector3 * out) { ' + ALIAS +
          rrow(0, m0) + rrow(1, m1) + rrow(2, m2) + '}\n')
    return rv + ('static __forceinline void W6g_CP(const OBBoxClass & b, float params[3], Vector3 * set_point) { '
                 'Vector3 point = b.Extent; point.X *= params[0]; point.Y *= params[1]; point.Z *= params[2]; '
                 'W6g_RV(b.Basis, point, set_point); Vector3::Add(b.Center, *set_point, set_point); }\n')


def itv_hunks(m):
    return [(HD, itv(*m) + HD), (ITVCALL, ITVCALL.replace('Matrix3D::Inverse_Transform_Vector', 'W6g_ITV'))]


def cp_hunks(m, with_itv=None):
    head = cp(*m)
    if with_itv is not None:
        head = itv(*with_itv) + head
    hs = [(HD, head + HD),
          (CP1, '\t\t\t\tW6g_CP(to, params, &points[count]);\n'),
          (CP2, '\t\t\t\tW6g_CP(from, params, &points[count]);\n')]
    if with_itv is not None:
        hs.append((ITVCALL, ITVCALL.replace('Matrix3D::Inverse_Transform_Vector', 'W6g_ITV')))
    return hs


H = 'wwmath/matrix3d.h'
_h = open(H, encoding='utf-8').read()
_L = ['\tout->X = (A[0][0] * v->X + A[1][0] * v->Y + A[2][0] * v->Z);',
      '\tout->Y = (A[0][1] * v->X + A[1][1] * v->Y + A[2][1] * v->Z);',
      '\tout->Z = (A[0][2] * v->X + A[1][2] * v->Y + A[2][2] * v->Z);']
HOLD = '\n'.join(_L) + '\n'
assert _h.count(HOLD) == 1
HNEW = '\n'.join(l.replace('v->X', '(*v)[0]').replace('v->Y', '(*v)[1]').replace('v->Z', '(*v)[2]') for l in _L) + '\n'

FORMS = {}
FORMS['hdr_all'] = [(H, HOLD, HNEW)]
FORMS['itv_000'] = itv_hunks((0, 0, 0))
FORMS['itv_777'] = itv_hunks((7, 7, 7))
for mx in range(8):
    FORMS['itv_x%d_77' % mx] = itv_hunks((mx, 7, 7))
for myz in (1, 2, 3, 4):
    FORMS['itv_7_yz%d' % myz] = itv_hunks((7, myz, myz))
FORMS['cp_000'] = cp_hunks((0, 0, 0))
for rows in range(1, 8):
    m = tuple(7 if rows & (1 << r) else 0 for r in range(3))
    FORMS['cp_r%d' % rows] = cp_hunks(m)
    FORMS['cpi_r%d' % rows] = cp_hunks(m, with_itv=(7, 7, 7))
