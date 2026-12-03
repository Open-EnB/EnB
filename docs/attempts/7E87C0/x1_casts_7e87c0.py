HYPOTHESIS = ('X1 0x7E87C0 batch 1 (F2 lever): FX6 found the client\'s last block holds 4 more pre-schedule units before '
              'sky_color.X (4 unreferenced labels make it exact); a (float) cast on a float expression is such a unit with '
              'no code: casts on the Room fog colour products, the fog range reads and sky_color\'s arguments, by count')
FILE = 'app/client/influence.cpp'
SYMBOL = 'NebulaInfluenceClass::NebulaInfluenceClass'
ADDRESS = 0x7E87C0

RF = '\tRoomFogColor.X = red * (1.0f / 255.0f); RoomFogColor.Y = green * (1.0f / 255.0f); RoomFogColor.Z = blue * (1.0f / 255.0f);\n'
NR = '\tRoomFogNearRange = ini.Get_Float("Room", "FogNearRange", 0.0f);\n'
FR = '\tRoomFogFarRange = ini.Get_Float("Room", "FogFarRange", 1.0f);\n'
SK = '\tVector3 sky_color(red * (1.0f / 255.0f), green * (1.0f / 255.0f), blue * (1.0f / 255.0f));\n'

RFC = (RF, '\tRoomFogColor.X = (float)(red * (1.0f / 255.0f)); RoomFogColor.Y = (float)(green * (1.0f / 255.0f)); '
           'RoomFogColor.Z = (float)(blue * (1.0f / 255.0f));\n')
RFI = (RF, '\tRoomFogColor.X = (float)red * (1.0f / 255.0f); RoomFogColor.Y = (float)green * (1.0f / 255.0f); '
           'RoomFogColor.Z = (float)blue * (1.0f / 255.0f);\n')
NRC = (NR, '\tRoomFogNearRange = (float)ini.Get_Float("Room", "FogNearRange", 0.0f);\n')
FRC = (FR, '\tRoomFogFarRange = (float)ini.Get_Float("Room", "FogFarRange", 1.0f);\n')
SKC = (SK, '\tVector3 sky_color((float)(red * (1.0f / 255.0f)), (float)(green * (1.0f / 255.0f)), (float)(blue * (1.0f / 255.0f)));\n')
SKX = (SK, '\tVector3 sky_color((float)(red * (1.0f / 255.0f)), green * (1.0f / 255.0f), blue * (1.0f / 255.0f));\n')
SKI = (SK, '\tVector3 sky_color((float)red * (1.0f / 255.0f), (float)green * (1.0f / 255.0f), (float)blue * (1.0f / 255.0f));\n')

FORMS = {
    'rf': [RFC],
    'rfi': [RFI],
    'nr': [NRC],
    'nr_fr': [NRC, FRC],
    'sk': [SKC],
    'ski': [SKI],
    'rf_skx': [RFC, SKX],
    'rf_nr': [RFC, NRC],
    'rf_sk': [RFC, SKC],
    'rf_nr_fr': [RFC, NRC, FRC],
    'nr_fr_sk': [NRC, FRC, SKC],
}
HYPOTHESIS = ('X1 0x7E87C0 batch 2: the Room fog colour casts are 3 of the 4 units (8 -> 4); the fourth: one sky_color '
              'argument cast (Y or Z, evaluated before the X store), the casts on two sky arguments, and the diagnostic '
              'with one unreferenced label to confirm the count')
FILE = 'app/client/influence.cpp'
SYMBOL = 'NebulaInfluenceClass::NebulaInfluenceClass'
ADDRESS = 0x7E87C0

RF = '\tRoomFogColor.X = red * (1.0f / 255.0f); RoomFogColor.Y = green * (1.0f / 255.0f); RoomFogColor.Z = blue * (1.0f / 255.0f);\n'
SK = '\tVector3 sky_color(red * (1.0f / 255.0f), green * (1.0f / 255.0f), blue * (1.0f / 255.0f));\n'
RFC = (RF, '\tRoomFogColor.X = (float)(red * (1.0f / 255.0f)); RoomFogColor.Y = (float)(green * (1.0f / 255.0f)); '
           'RoomFogColor.Z = (float)(blue * (1.0f / 255.0f));\n')
X = 'red * (1.0f / 255.0f)'
Y = 'green * (1.0f / 255.0f)'
Z = 'blue * (1.0f / 255.0f)'


def sk(cx, cy, cz):
    f = lambda e, c: '(float)(%s)' % e if c else e
    return (SK, '\tVector3 sky_color(%s, %s, %s);\n' % (f(X, cx), f(Y, cy), f(Z, cz)))


FORMS = {
    'rf_y': [RFC, sk(0, 1, 0)],
    'rf_z': [RFC, sk(0, 0, 1)],
    'rf_yz': [RFC, sk(0, 1, 1)],
    'rf_xy': [RFC, sk(1, 1, 0)],
    'rf_lab1': [RFC, (SK, '\tlab_x1: ' + SK.lstrip('\t'))],
    'sky_only_xyz_y': [sk(1, 1, 1)],
}
HYPOTHESIS = ('X1 0x7E87C0 batch 3: on the Room fog colour casts (3 of 4 units; one label makes it exact), the fourth unit '
              'from a real form between the join and sky_color: hsv as an inlined Vector3 (one expansion), hsv stored '
              'element by element, the SkyBox model cast, the fog ranges cast as products')
FILE = 'app/client/influence.cpp'
SYMBOL = 'NebulaInfluenceClass::NebulaInfluenceClass'
ADDRESS = 0x7E87C0

RF = '\tRoomFogColor.X = red * (1.0f / 255.0f); RoomFogColor.Y = green * (1.0f / 255.0f); RoomFogColor.Z = blue * (1.0f / 255.0f);\n'
RFC = (RF, '\tRoomFogColor.X = (float)(red * (1.0f / 255.0f)); RoomFogColor.Y = (float)(green * (1.0f / 255.0f)); '
           'RoomFogColor.Z = (float)(blue * (1.0f / 255.0f));\n')
HS = ('\t{ float hsv[3] = { 0.0f, 0.0f, 0.0f };\n'
      '\tSkyBox = ClientObjectClass::Unknown_6F5140(0x137, client, 1.0f, hsv); }\n')


def hs(decl, arg, pre='', cast=''):
    return (HS, '\t{ %s\n\tSkyBox = %sClientObjectClass::Unknown_6F5140(0x137, client, 1.0f, %s); }\n' % (decl, cast, arg))


FORMS = {
    'v3': [RFC, hs('Vector3 hsv(0.0f, 0.0f, 0.0f);', '&hsv.X')],
    'v3p': [RFC, hs('Vector3 hsv(0.0f, 0.0f, 0.0f);', '(float *)&hsv')],
    'v3i': [RFC, hs('Vector3 hsv(0.0f, 0.0f, 0.0f);', '&hsv[0]')],
    'el': [RFC, hs('float hsv[3]; hsv[0] = 0.0f; hsv[1] = 0.0f; hsv[2] = 0.0f;', 'hsv')],
    'cast': [RFC, hs('float hsv[3] = { 0.0f, 0.0f, 0.0f };', 'hsv', cast='(RenderObjClass *)')],
    'v3_only': [hs('Vector3 hsv(0.0f, 0.0f, 0.0f);', '&hsv.X')],
}
HYPOTHESIS = ('X1 0x7E87C0 batch 4: on the Room fog colour casts (3 of 4 units), the fourth: casts on the Get_Int reads, '
              'on the folded constant 1.0f / 255.0f, a second cast layer on the first product, the fog range reads as '
              'casts on the calls after the colour')
FILE = 'app/client/influence.cpp'
SYMBOL = 'NebulaInfluenceClass::NebulaInfluenceClass'
ADDRESS = 0x7E87C0

RF = '\tRoomFogColor.X = red * (1.0f / 255.0f); RoomFogColor.Y = green * (1.0f / 255.0f); RoomFogColor.Z = blue * (1.0f / 255.0f);\n'


def rf(x='(float)(red * (1.0f / 255.0f))', y='(float)(green * (1.0f / 255.0f))', z='(float)(blue * (1.0f / 255.0f))'):
    return (RF, '\tRoomFogColor.X = %s; RoomFogColor.Y = %s; RoomFogColor.Z = %s;\n' % (x, y, z))


RFC = rf()
GR = '\tint red = ini.Get_Int("Room", "FogColorR", 0);\n'
GB = '\tint blue = ini.Get_Int("Room", "FogColorB", 0);\n'

FORMS = {
    'int_r': [RFC, (GR, '\tint red = (int)ini.Get_Int("Room", "FogColorR", 0);\n')],
    'int_b': [RFC, (GB, '\tint blue = (int)ini.Get_Int("Room", "FogColorB", 0);\n')],
    'kconst': [rf('(float)(red * (float)(1.0f / 255.0f))')],
    'kconst3': [rf('(float)(red * (float)(1.0f / 255.0f))', '(float)(green * (float)(1.0f / 255.0f))',
                   '(float)(blue * (float)(1.0f / 255.0f))')],
    'fl_r': [rf('(float)((float)red * (1.0f / 255.0f))')],
    'dbl': [rf('(float)(red * (1.0 / 255.0))', '(float)(green * (1.0 / 255.0))', '(float)(blue * (1.0 / 255.0))')],
}
