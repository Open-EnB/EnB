import itertools, os, sys
sys.path.insert(0, os.path.join(os.getcwd(), '.work', 'LV1'))
from u1 import FILE, SYMBOL, ADDRESS, OLD
HYPOTHESIS = "0x46B3C0: pos is three scattered slots (Z -60, X -5c, Y -58) beside the by-value campos: the camera cell comes from an inline layer or the copy's shape; the reciprocal is the first argument of a cell computed before inv_spacing"
CP = "	Vector3 campos = camera.Get_Position(); Vector3 pos = campos;\n"
A = "	float inv_extent = 1.0f / extent;\n"
S = "	float inv_spacing = 1.0f / Field->Get_Spacing_Vector().X;\n"
C = "	int cell_x = (int)(inv_extent * campos.X);\n	int cell_y = (int)(inv_extent * campos.Y);\n	int cell_z = (int)(inv_extent * campos.Z);\n"
V3 = "	Vector3 inv(1.0f / extent, 1.0f / extent, 1.0f / extent);\n"
def cells(f): return ''.join("	int cell_%s = (int)(%s);\n" % (a.lower(), f(a)) for a in 'XYZ')
FORMS = {
 'scale3': [(OLD, "	Vector3 cell = campos;\n	cell.Scale(Vector3(1.0f / extent, 1.0f / extent, 1.0f / extent));\n" + S + cells(lambda a: 'cell.' + a))],
 'pos_noncopy': [(CP, "	Vector3 pos = camera.Get_Position();\n"), (OLD, A + S + cells(lambda a: 'inv_extent * pos.' + a))],
 'pos_cells': [(OLD, A + S + cells(lambda a: 'inv_extent * pos.' + a))],
 'floats_pos': [(CP, "	Vector3 campos = camera.Get_Position(); Vector3 pos(campos.X, campos.Y, campos.Z);\n")],
 'getpos': [(CP, "	Vector3 pos = camera.Get_Position();\n	Vector3 campos = pos;\n")],
 'vec3_copy': [(OLD, "	Vector3 inv;\n	inv.X = inv.Y = inv.Z = 1.0f / extent;\n" + S + cells(lambda a: 'inv.%s * campos.%s' % (a, a)))],
 'vec3_rev': [(OLD, "	Vector3 inv;\n	inv.Z = inv.Y = inv.X = 1.0f / extent;\n" + S + cells(lambda a: 'inv.%s * campos.%s' % (a, a)))],
 'chain2': [(OLD, "	float inv_x, inv_y, inv_z;\n	inv_x = inv_y = inv_z = 1.0f / extent;\n" + S + cells(lambda a: 'inv_%s * campos.%s' % (a.lower(), a)))],
 'vec2': [(OLD, "	Vector2 inv(1.0f / extent, 1.0f / extent);\n" + S + cells(lambda a: 'inv.%s * campos.%s' % ('X' if a != 'Y' else 'Y', a)))],
 'spacing_vec': [(OLD, A + "	Vector3 spacing = Field->Get_Spacing_Vector();\n	float inv_spacing = 1.0f / spacing.X;\n" + C)],
 'late_spacing': [(OLD, A + "	int cell_x, cell_y, cell_z;\n" + S + C.replace('int cell', 'cell'))],
 'inv2': [(OLD, "	float inv_extent = 1.0f / extent, inv_spacing = 1.0f / Field->Get_Spacing_Vector().X;\n" + C)],
 'half_inv': [("	float half = extent * 0.5f;\n" + OLD, A + "	float half = extent * 0.5f;\n" + S + C)],
 'extent_dup': [(OLD, "	float inv_extent = 1.0f / extent;\n" + S + cells(lambda a: 'campos.%s * inv_extent' % a).replace('	int cell_z = (int)(campos.Z * inv_extent);', '	inv_extent *= campos.Z;\n	int cell_z = (int)inv_extent;'))],
}
