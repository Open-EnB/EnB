HYPOTHESIS = '0x75FB00 r0 diagnostic: where an empty inline expansion (an unused Vector3) moves which corner site, and whether the frame follows: positions top / loop head / between the sites / after site 2 / after the loop / end, counts 1-3, with the Extent temporary form (r7 exact under EA ITV)'
FILE = 'app/client/enbscene.cpp'
SYMBOL = 'ENBSceneClass::Unknown_75FB00'
ADDRESS = 0x75FB00

exec(open('.work/W6g/b1.py', encoding='utf-8').read().split('FORMS = {}')[0])

EXT = '\t\t\t\tobj_box.Extent.X += radius;\n\t\t\t\tobj_box.Extent.Y += radius;\n\t\t\t\tobj_box.Extent.Z += radius;\n'
EXT_V = '\t\t\t\tobj_box.Extent += Vector3(radius, radius, radius);\n\n\n'
S_HEAD = '\tVector3 points[16];\n\tint count = 0;\n'
PAR = '\t\t\t\tfloat params[3];\n'
C1 = '\t\t\t\tto.Compute_Point(params, &points[count]);\n\t\t\t\tcount++;\n'
C2 = '\t\t\t\tfrom.Compute_Point(params, &points[count]);\n\t\t\t\tcount++;\n'
BOX = '\tAABoxClass box(points, 16);\n'
ELSE = '\t\t}\n\t}\n}\n\n/*\n** Reconstruction notes (WE5'
for x in (EXT, S_HEAD, PAR, C1, C2, BOX, ELSE):
    assert src.count(x) == 1, x


def d(n, ind):
    return ind + ' '.join('Vector3 w%d;' % i for i in range(n)) + '\n'


FORMS = {}
for n in (1, 2, 3):
    pos = {
        'top': (S_HEAD, d(n, '\t') + S_HEAD),
        'head': (PAR, d(n, '\t\t\t\t') + PAR),
        'mid': (C1, C1 + d(n, '\t\t\t\t')),
        'aft': (C2, C2 + d(n, '\t\t\t\t')),
        'loop': (BOX, d(n, '\t') + BOX),
        'end': (ELSE, '\t\t}\n\t}\n' + d(n, '\t') + '}\n\n/*\n** Reconstruction notes (WE5'),
    }
    for pn, h in pos.items():
        FORMS['%s%d' % (pn, n)] = [h, (EXT, EXT_V)]
FORMS['ext'] = [(EXT, EXT_V)]
