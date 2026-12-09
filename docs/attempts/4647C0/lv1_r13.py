import os
import re
import sys
sys.path.insert(0, os.path.join(os.getcwd(), '.work', 'LV1'))
from r2 import FILE, SYMBOL, ADDRESS, SET
import r11
from r4 import rep
HYPOTHESIS = "0x4647C0, masked 0, raw 112: which source feature moves the slots (the end held in a Vector2, the ranges' / d's order, tmin / tmax as clamps, declaration scopes, the counter)"
B = r11.FORMS['armxy_vv_dv']
HOLD = "			float ex = tmax * d.X + x0;\n			float ey = tmax * d.Y + y0;\n			x0 = tmin * d.X + x0;\n			y0 = tmin * d.Y + y0;\n			x1 = ex;\n			y1 = ey;\n"
L = "			float limit = (float)(Size - 1);\n"
TX = "			Vector2 tx(0.0f, 1.0f);\n"
TY = "			Vector2 ty(0.0f, 1.0f);\n"
DV = "			Vector2 d(x1 - x0, y1 - y0);\n"
TOP = "	bool hit = false;\n	Vector3 start = raytest.Ray.Get_P0();\n	Vector3 end = raytest.Ray.Get_P1();\n"
CNT = B[B.index("		int count = "):B.index("			Vector3 verts[4];")]
DECL = "		float dist_x;\n		float dist_y;\n		int step_x;\n		int step_y;\n"
IJ = B[B.index("		int i = "):B.index("		int count = ")]
MM = "			float tmin = WWMath::Max(tx.X, ty.X);\n			float tmax = WWMath::Min(tx.Y, ty.Y);\n"
XS = B.replace('limit', 'lim')
FORMS = {
    'end_v': rep(B, (HOLD, "			Vector2 e(tmax * d.X + x0, tmax * d.Y + y0);\n			x0 = tmin * d.X + x0;\n			y0 = tmin * d.Y + y0;\n			x1 = e.X;\n			y1 = e.Y;\n")),
    'end_early': rep(B, (HOLD, "			float ex = tmax * d.X + x0;\n			float ey = tmax * d.Y + y0;\n			x1 = ex;\n			y1 = ey;\n			x0 = tmin * d.X + x0;\n			y0 = tmin * d.Y + y0;\n")),
    'end_pe': rep(B, (HOLD, HOLD.replace('x0 = tmin * d.X + x0', 'x0 += tmin * d.X').replace('y0 = tmin * d.Y + y0', 'y0 += tmin * d.Y'))),
    'start_h': rep(B, (HOLD, "			float sx = tmin * d.X + x0;\n			float sy = tmin * d.Y + y0;\n			x1 = tmax * d.X + x0;\n			y1 = tmax * d.Y + y0;\n			x0 = sx;\n			y0 = sy;\n")),
    'ytx': rep(B, (L + TX + TY + DV, L + TY + TX + DV)),
    'txtyL': rep(B, (L + TX + TY + DV, TX + TY + L + DV)),
    'txLty': rep(B, (L + TX + TY + DV, TX + L + TY + DV)),
    'dL': rep(B, (L + TX + TY + DV, L + DV + TX + TY)),
    'dsep': rep(B, (DV, "			Vector2 d;\n			d.X = x1 - x0;\n			d.Y = y1 - y0;\n")),
    'dset': rep(B, (DV, "			Vector2 d;\n			d.Set(x1 - x0, y1 - y0);\n")),
    'dvec': rep(B, (DV, "			Vector2 d = Vector2(x1, y1) - Vector2(x0, y0);\n")),
    'arrt': B.replace(TX + TY, "			float tx[2] = { 0.0f, 1.0f };\n			float ty[2] = { 0.0f, 1.0f };\n").replace('tx.X', 'tx[0]').replace('tx.Y', 'tx[1]').replace('ty.X', 'ty[0]').replace('ty.Y', 'ty[1]'),
    'arrd': B.replace(DV, "			float d[2];\n			d[0] = x1 - x0;\n			d[1] = y1 - y0;\n").replace('d.X', 'd[0]').replace('d.Y', 'd[1]'),
    'hitlast': rep(B, (TOP, TOP.replace("	bool hit = false;\n", "") + "	bool hit = false;\n")),
    'decltop': rep(B, (DECL, ''), (SET, DECL + SET)),
    'ijtop': rep(B, (IJ, IJ.replace('int i', 'i').replace('int j', 'j')), (SET, "		int i, j;\n" + SET)),
    'for_count': rep(B, (CNT, CNT.replace("for (int n = count; n > 0; n--)", "for (; count > 0; count--)"))),
    'while_n': rep(B, (CNT, CNT.replace("for (int n = count; n > 0; n--)", "int n = count;\n		for (; n > 0; n--)"))),
    'verts_out': rep(B, ("			Vector3 verts[4];\n			Vector3 normal;\n			TriClass tri;\n", ""), (CNT, CNT[:CNT.index("		for (")] + "		Vector3 verts[4];\n		Vector3 normal;\n		TriClass tri;\n" + CNT[CNT.index("		for ("):])),
    'distinit': rep(B, (DECL, "		float dist_x = 0.0f;\n		float dist_y = 0.0f;\n		int step_x = 0;\n		int step_y = 0;\n")),
    'swapouter': B.replace("					float swap", "					swap").replace(L, L + "			float swap;\n"),
}
