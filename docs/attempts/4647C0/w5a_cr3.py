HYPOTHESIS = ('W5a cr3 (on cr2 wwmath, 66): the client stores tri.N after (i - HalfSize)\'s int temporary: '
              'tri.N = &normal moved later in the loop body')
FILE = 'app/shared/heightfield.cpp'
SYMBOL = '?Cast_Ray@HeightMapClass@@QAE_NAAVRayCollisionTestClass@@@Z'
ADDRESS = 0x4647C0

EX = ('\t\t\terr_x = (float)(ceil(x0) - x0);\n\t\t} else {\n\t\t\terr_x = (float)(x0 - floor(x0));\n')
EY = ('\t\t\terr_y = (float)(ceil(y0) - y0);\n\t\t} else {\n\t\t\terr_y = (float)(y0 - floor(y0));\n')
WW = [(EX, '\t\t\terr_x = WWMath::Ceil(x0) - x0;\n\t\t} else {\n\t\t\terr_x = x0 - WWMath::Floor(x0);\n'),
      (EY, '\t\t\terr_y = WWMath::Ceil(y0) - y0;\n\t\t} else {\n\t\t\terr_y = y0 - WWMath::Floor(y0);\n')]
HEAD = '\t\tfor (; count > 0; count--) {\n\t\t\tVector3 verts[4];\n\t\t\tVector3 normal;\n\t\t\tTriClass tri;\n'
TN = '\t\t\ttri.N = &normal;\n'
L = ['\t\t\tverts[0].X = (float)(int)(i - HalfSize) * XSpacing;\n',
     '\t\t\tverts[0].Y = (float)(int)(j - HalfSize) * YSpacing;\n',
     '\t\t\tverts[0].Z = Get_Height(i, j);\n']


def after(k):
    old = HEAD + TN + ''.join(L)
    new = HEAD + ''.join(L[:k]) + TN + ''.join(L[k:])
    return WW + [(old, new)]


FORMS = {
    'ww_tn1': after(1),
    'ww_tn2': after(2),
    'ww_tn3': after(3),
    'ww_tn_decl': WW + [(HEAD + TN, '\t\tfor (; count > 0; count--) {\n\t\t\tVector3 verts[4];\n\t\t\tTriClass tri;\n'
                                    '\t\t\tVector3 normal;\n' + TN)],
}
