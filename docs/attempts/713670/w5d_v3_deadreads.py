HYPOTHESIS = '0x713670 residue 6 (x87 order in the inlined Rotate_Z(angle)): on 0x70E850 tonight a single extra Vector3::operator[] expansion inside the inlined matrix code flips the x87 schedule of its sums; dead Matrix3D / Vector3 accessor reads (D272) around the Rotate_Z(angle) site, counts swept'
FILE = 'app/client/extrap.cpp'
SYMBOL = 'Unknown713520Class::Unknown_1C'
ADDRESS = 0x713670

TR = '\t\t\ttransform.Translate(center);\n'
RZ = '\t\t\ttransform.Rotate_Z(angle);\n'
AN = '\t\t\tfloat angle = dt * OrbitRate + OrbitAngle;\n'
GT = '\t\t\tpoint = transform.Get_Translation();\n'
src = open(FILE, encoding='utf-8').read()
a = src.index('void Unknown713520Class::Unknown_1C(')
b = src.index('\n}\n', a)
FN = src[a:b]
for x in (TR, RZ, AN, GT):
    assert FN.count(x) == 1, x

READS = {'m': 'transform[0];', 'mm': 'transform[0][0];', 'c': 'center[0];'}
FORMS = {}
for k, r in READS.items():
    for n in (1, 2, 3, 5):
        reads = ' '.join([r] * n)
        FORMS['an_%s%d' % (k, n)] = [(AN, AN.rstrip('\n') + ' ' + reads + '\n')]
        FORMS['tr_%s%d' % (k, n)] = [(TR, TR.rstrip('\n') + ' ' + reads + '\n')]
        FORMS['rz_%s%d' % (k, n)] = [(RZ, RZ.rstrip('\n') + ' ' + reads + '\n')]
        FORMS['gt_%s%d' % (k, n)] = [(GT, GT.rstrip('\n') + ' ' + reads + '\n')]
