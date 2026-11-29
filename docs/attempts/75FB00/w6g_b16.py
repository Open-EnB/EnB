HYPOTHESIS = '0x75FB00 final factorial over the tie-break knobs found tonight: Extent temporary (r7 under EA), one iterator per branch, params initialised at its declaration, row locals at site 1, unused Vector3 count 0-3, EA ITV or the indexed layer'
FILE = 'app/client/enbscene.cpp'
SYMBOL = 'ENBSceneClass::Unknown_75FB00'
ADDRESS = 0x75FB00

exec(open('.work/W6g/b1.py', encoding='utf-8').read().split('FORMS = {}')[0])

EXT = '\t\t\t\tobj_box.Extent.X += radius;\n\t\t\t\tobj_box.Extent.Y += radius;\n\t\t\t\tobj_box.Extent.Z += radius;\n'
EXT_V = '\t\t\t\tobj_box.Extent += Vector3(radius, radius, radius);\n\n\n'
ELSE = '\t\t}\n\t}\n}\n\n/*\n** Reconstruction notes (WE5'
IT = '\tRefMultiListIterator<RenderObjClass> it(&UnknownDC);\n\tif (ship) {\n\t\tfor (it.First(); !it.Is_Done(); it.Next()) {\n'
IT2 = '\t} else {\n\t\tfor (it.First(); !it.Is_Done(); it.Next()) {\n'
IT_PB = '\n\tif (ship) {\n\t\tRefMultiListIterator<RenderObjClass> it(&UnknownDC);\n\t\tfor (it.First(); !it.Is_Done(); it.Next()) {\n'
IT2_PB = '\t} else {\n\t\tRefMultiListIterator<RenderObjClass> it(&UnknownDC);\n\t\tfor (it.First(); !it.Is_Done(); it.Next()) {\n'
PAR = '\t\t\t\tfloat params[3];\n\t\t\t\tparams[0] = (float)i;\n\t\t\t\tparams[1] = (float)j;\n\t\t\t\tparams[2] = (float)k;\n'
PAR_I = '\t\t\t\tfloat params[3] = { (float)i, (float)j, (float)k };\n\n\n\n'
for x in (EXT, ELSE, IT, IT2, PAR):
    assert src.count(x) == 1, x

RV = ('static __forceinline void W6g_RV1(const Matrix3 & A, const Vector3 & in, Vector3 * out) { ' + ALIAS +
      'float x = A[0][0] * v->X + A[0][1] * v->Y + A[0][2] * v->Z; float y = A[1][0] * v->X + A[1][1] * v->Y + A[1][2] * v->Z; '
      'float z = A[2][0] * v->X + A[2][1] * v->Y + A[2][2] * v->Z; out->X = x; out->Y = y; out->Z = z; }\n'
      'static inline void W6g_CP1(const OBBoxClass & b, float params[3], Vector3 * set_point) { Vector3 point = b.Extent; '
      'point.X *= params[0]; point.Y *= params[1]; point.Z *= params[2]; W6g_RV1(b.Basis, point, set_point); '
      'Vector3::Add(b.Center, *set_point, set_point); }\n')


def endf(n):
    if n == 0:
        return []
    return [(ELSE, '\t\t}\n\t}\n\t' + ' '.join('Vector3 w%d;' % i for i in range(n)) + '\n}\n\n/*\n** Reconstruction notes (WE5')]


FORMS = {}
for itn in (0, 1):
    for pn in (0, 1):
        for sn in (0, 1):
            for cn in ('ea', 'ix'):
                head = ''
                hs = [(EXT, EXT_V)]
                if itn:
                    hs += [(IT, IT_PB), (IT2, IT2_PB)]
                if pn:
                    hs.append((PAR, PAR_I))
                if sn:
                    head += RV
                    hs.append((CP1, '\t\t\t\tW6g_CP1(to, params, &points[count]);\n'))
                if cn == 'ix':
                    head += itv(7, 7, 7)
                    hs.append((ITVCALL, ITVCALL.replace('Matrix3D::Inverse_Transform_Vector', 'W6g_ITV')))
                if head:
                    hs.insert(0, (HD, head + HD))
                for n in range(4):
                    FORMS['i%dp%ds%d%s_%d' % (itn, pn, sn, cn, n)] = hs + endf(n)
