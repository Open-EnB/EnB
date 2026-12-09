HYPOTHESIS = ('IM4 0x7E87C0 s1: the client inlines the base ctor\'s SphereClass(Vector3, float) and calls Init (depth 3); '
              'ours calls the ctor out of line: an inline-budget unit too many. Do the end dead reads (4 Length2) spend it? '
              'And forms of the Sphere initialiser.')
FILE = 'app/client/influence.cpp'
SYMBOL = 'NebulaInfluenceClass::NebulaInfluenceClass'
ADDRESS = 0x7E87C0
END = '\tmesh->Release_Ref(); RoomFogColor.Length2(); RoomFogColor.Length2(); RoomFogColor.Length2(); RoomFogColor.Length2();\t// device (D302): dead-read, holds 0x7E9910\n'
def ends(n):
    return (END, '\tmesh->Release_Ref();' + ' RoomFogColor.Length2();' * n + '\n')
SPH = '\tSphere(Vector3(0.0f, 0.0f, 0.0f), 0.0f),\n'
FORMS = {
    'd0': [ends(0)],
    'd1': [ends(1)],
    'd2': [ends(2)],
    'd3': [ends(3)],
    'sph_int': [(SPH, '\tSphere(Vector3(0, 0, 0), 0),\n')],
    'sph_int_d0': [(SPH, '\tSphere(Vector3(0, 0, 0), 0),\n'), ends(0)],
}
