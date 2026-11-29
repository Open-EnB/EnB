HYPOTHESIS = ('W5a hn1: the client builds the edges a / b in memory (XSpacing / YSpacing copied to slots) and loads '
              'h01 before them: edge vectors through ctor-then-operator= (night 2026-11-28 lever 6), Set on '
              'uninitialised locals, copies of the edges at the call (by-value temporaries, lever 3 load order)')
FILE = 'app/shared/heightfield.cpp'
SYMBOL = '?Get_Normal@HeightMapClass@@QAEXPAVVector3@@ABVVector2@@@Z'
ADDRESS = 0x464290

A1 = '\t\tVector3 a(XSpacing, YSpacing, h11 - h00);\n\t\tVector3 b(0.0f, YSpacing, h01 - h00);\n'
A2 = '\t\tVector3 a(XSpacing, 0.0f, h10 - h00);\n\t\tVector3 b(XSpacing, YSpacing, h11 - h00);\n'
CP = '\t\tVector3::Cross_Product(a, b, &n);\n'


def assign(src):
    out = ''
    for line in src.splitlines(True):
        name = line.split('Vector3 ')[1].split('(')[0]
        args = line[line.index('(') + 1:line.rindex(')')]
        out += '\t\tVector3 %s;\n\t\t%s = Vector3(%s);\n' % (name, name, args)
    return out


def setform(src):
    out = ''
    for line in src.splitlines(True):
        name = line.split('Vector3 ')[1].split('(')[0]
        args = line[line.index('(') + 1:line.rindex(')')]
        out += '\t\tVector3 %s;\n\t\t%s.Set(%s);\n' % (name, name, args)
    return out


def copyinit(src):
    return src.replace('Vector3 a(', 'Vector3 a = Vector3(').replace('Vector3 b(', 'Vector3 b = Vector3(').replace(');\n', '));\n')


FORMS = {
    'assign': [(A1, assign(A1)), (A2, assign(A2))],
    'set': [(A1, setform(A1)), (A2, setform(A2))],
    'copyinit': [(A1, copyinit(A1)), (A2, copyinit(A2))],
    'copies_at_call': [(A1 + CP, A1 + '\t\tVector3::Cross_Product(Vector3(a), Vector3(b), &n);\n'),
                       (A2 + CP, A2 + '\t\tVector3::Cross_Product(Vector3(a), Vector3(b), &n);\n')],
    'assign_b1': [(A1, '\t\tVector3 a(XSpacing, YSpacing, h11 - h00);\n\t\tVector3 b;\n\t\tb = Vector3(0.0f, YSpacing, h01 - h00);\n')],
    'assign_a1': [(A1, '\t\tVector3 a;\n\t\ta = Vector3(XSpacing, YSpacing, h11 - h00);\n\t\tVector3 b(0.0f, YSpacing, h01 - h00);\n')],
}
