import os, sys
sys.path.insert(0, os.path.join(os.getcwd(), '.work', 'LV1'))
from u1 import FILE, SYMBOL, ADDRESS, OLD
HYPOTHESIS = "0x46B3C0: half, 1 / extent, 1 / spacing in that order is a right-to-left argument evaluation (a Vector2 / Vector3 constructor's, or an inline helper's that stores them)"
H = "	float half = extent * 0.5f;\n"
SP = "1.0f / Field->Get_Spacing_Vector().X"
def cells(e): return ''.join("	int cell_%s = (int)(%s * campos.%s);\n" % (a.lower(), e, a) for a in 'XYZ')
C0 = "void LandClass::Update_Patches(CameraClass &camera, int lod)\n"
HP = "static inline void Set_Two(float *a, float *b, float x, float y) { *a = x; *b = y; } "
CL = "static inline void Set_Cell(int *x, int *y, int *z, const Vector3 &pos, float k) { *x = (int)(k * pos.X); *y = (int)(k * pos.Y); *z = (int)(k * pos.Z); } "
I = "	float inv_extent = 1.0f / extent;\n"
S = "	float inv_spacing = " + SP + ";\n"
FORMS = {
 'v2': [(OLD, "	Vector2 inv(%s, 1.0f / extent);\n	float inv_spacing = inv.X;\n" % SP + cells('inv.Y'))],
 'v2n': [(OLD, "	Vector2 inv(%s, 1.0f / extent);\n	float inv_spacing = inv.X;\n	float inv_extent = inv.Y;\n" % SP + cells('inv_extent'))],
 'v3': [(H + OLD, "	Vector3 inv(%s, 1.0f / extent, extent * 0.5f);\n	float half = inv.Z;\n	float inv_spacing = inv.X;\n" % SP + cells('inv.Y'))],
 'two': [(C0, HP + C0), (OLD, "	float inv_spacing, inv_extent;\n	Set_Two(&inv_spacing, &inv_extent, %s, 1.0f / extent);\n" % SP + cells('inv_extent'))],
 'cell': [(C0, CL + C0), (OLD, I + S + "	int cell_x, cell_y, cell_z;\n	Set_Cell(&cell_x, &cell_y, &cell_z, campos, inv_extent);\n")],
 'cell2': [(C0, CL + C0), (OLD, S + "	int cell_x, cell_y, cell_z;\n	Set_Cell(&cell_x, &cell_y, &cell_z, campos, 1.0f / extent);\n")],
 'cellv': [(C0, CL.replace('const Vector3 &pos', 'Vector3 pos') + C0), (OLD, I + S + "	int cell_x, cell_y, cell_z;\n	Set_Cell(&cell_x, &cell_y, &cell_z, campos, inv_extent);\n")],
 'divm': [(OLD, "	Vector3 cell = campos;\n	float inv_extent = 1.0f / extent;\n" + S + "	cell *= inv_extent;\n	int cell_x = (int)cell.X;\n	int cell_y = (int)cell.Y;\n	int cell_z = (int)cell.Z;\n")],
 'opm': [(OLD, I + S + "	Vector3 cell = inv_extent * campos;\n	int cell_x = (int)cell.X;\n	int cell_y = (int)cell.Y;\n	int cell_z = (int)cell.Z;\n")],
}
