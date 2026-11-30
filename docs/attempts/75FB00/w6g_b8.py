HYPOTHESIS = '0x75FB00: unused Vector3 locals at the function end move the corner sums with the frame kept (b7: x1 38, x2/x3 34, x4 = ref 30, x5 52), so the x87 tie-break counts class-type symbols; sweep that count 0-9 with EA Inverse_Transform_Vector and with the indexed layer, and legit temp-count forms at the radius site (Extent += Vector3(r, r, r))'
FILE = 'app/client/enbscene.cpp'
SYMBOL = 'ENBSceneClass::Unknown_75FB00'
ADDRESS = 0x75FB00

exec(open('.work/W6g/b1.py', encoding='utf-8').read().split('FORMS = {}')[0])

ITVH = [(HD, itv(7, 7, 7) + HD), (ITVCALL, ITVCALL.replace('Matrix3D::Inverse_Transform_Vector', 'W6g_ITV'))]
ELSE = '\t\t}\n\t}\n}\n\n/*\n** Reconstruction notes (WE5'
EXT = '\t\t\t\tobj_box.Extent.X += radius;\n\t\t\t\tobj_box.Extent.Y += radius;\n\t\t\t\tobj_box.Extent.Z += radius;\n'
for x in (ELSE, EXT):
    assert src.count(x) == 1, x


def endf(n):
    if n == 0:
        return []
    return [(ELSE, '\t\t}\n\t}\n\t' + ' '.join('Vector3 w%d;' % i for i in range(n)) + '\n}\n\n/*\n** Reconstruction notes (WE5')]


EXT_V = '\t\t\t\tobj_box.Extent += Vector3(radius, radius, radius);\n\n\n'

FORMS = {}
for n in range(0, 10):
    FORMS['ea_n%d' % n] = endf(n)
    if n:
        FORMS['ix_n%d' % n] = endf(n) + ITVH
    FORMS['eaext_n%d' % n] = endf(n) + [(EXT, EXT_V)]
    FORMS['ixext_n%d' % n] = endf(n) + [(EXT, EXT_V)] + ITVH
