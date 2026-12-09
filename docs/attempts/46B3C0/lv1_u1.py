import itertools
HYPOTHESIS = "0x46B3C0 / VIDTEST 0x4078F0 (the same code): the reciprocal is computed before 1 / spacing and consumed by the third product, as a temporary's value is: the camera cell is a Vector3 scaled by it before inv_spacing, its components forwarded into the casts"
FILE = 'app/shared/land.cpp'
SYMBOL = 'LandClass::Update_Patches'
ADDRESS = 0x46B3C0
OLD = """	float inv_extent = 1.0f / extent;
	float inv_spacing = 1.0f / Field->Get_Spacing_Vector().X;
	int cell_x = (int)(inv_extent * campos.X);
	int cell_y = (int)(inv_extent * campos.Y);
	int cell_z = (int)(inv_extent * campos.Z);
"""
S = "	float inv_spacing = 1.0f / Field->Get_Spacing_Vector().X;\n"
C = "	int cell_x = (int)cell.X;\n	int cell_y = (int)cell.Y;\n	int cell_z = (int)cell.Z;\n"
V = {
    'div': "	Vector3 cell = campos / extent;\n",
    'diveq': "	Vector3 cell = campos;\n	cell /= extent;\n",
    'mulr': "	Vector3 cell = campos * (1.0f / extent);\n",
    'mull': "	Vector3 cell = (1.0f / extent) * campos;\n",
    'muleq': "	Vector3 cell = campos;\n	cell *= 1.0f / extent;\n",
    'ctor': "	float inv_extent = 1.0f / extent;\n	Vector3 cell(inv_extent * campos.X, inv_extent * campos.Y, inv_extent * campos.Z);\n",
    'ctorswap': "	float inv_extent = 1.0f / extent;\n	Vector3 cell(campos.X * inv_extent, campos.Y * inv_extent, campos.Z * inv_extent);\n",
    'named': "	float inv_extent = 1.0f / extent;\n	Vector3 cell = inv_extent * campos;\n",
    'floats': "	float inv_extent = 1.0f / extent;\n	float fx = inv_extent * campos.X;\n	float fy = inv_extent * campos.Y;\n	float fz = inv_extent * campos.Z;\n",
    'asg': "	Vector3 cell;\n	cell = campos / extent;\n",
}
CP = "Vector3 campos = camera.Get_Position(); Vector3 pos = campos;"
FORMS = {}
for k, v in V.items():
    c = C if k != 'floats' else C.replace('cell.X', 'fx').replace('cell.Y', 'fy').replace('cell.Z', 'fz')
    FORMS[k] = [(OLD, v + S + c)]
# the reciprocal pair as one vector, and the camera's copy taken for the cells
FORMS['div_pos'] = [(OLD, V['div'].replace('campos', 'pos') + S + C)]
FORMS['self'] = [(OLD, "	campos /= extent;\n" + S + C.replace('cell.', 'campos.'))]
FORMS['selfmul'] = [(OLD, "	campos *= 1.0f / extent;\n" + S + C.replace('cell.', 'campos.'))]
FORMS['scale'] = [(OLD, "	float inv_extent = 1.0f / extent;\n	campos.Scale(Vector3(inv_extent, inv_extent, inv_extent));\n" + S + C.replace('cell.', 'campos.'))]
