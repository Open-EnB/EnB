import itertools
import os
import sys
sys.path.insert(0, os.path.join(os.getcwd(), '.work', 'LV1'))
import b5
from b5 import FILE, SYMBOL, ADDRESS, form
HYPOTHESIS = "0x4654E0: the chained initialisers leave two stack slots swapped (raw 4): the chain the other way round, per axis, and the declaration order"
X = {'ax': "x0 = x1 = corners[0].X;", 'bx': "x1 = x0 = corners[0].X;"}
Y = {'ay': "y0 = y1 = corners[0].Y;", 'by': "y1 = y0 = corners[0].Y;"}
DECL = {'d1': "	float x0, y0, x1, y1;\n", 'd2': "	float x0, x1, y0, y1;\n"}
FORMS = {}
for (xk, x), (yk, y), (dk, d), s in itertools.product(X.items(), Y.items(), DECL.items(), (0, 1)):
    a, b = (x, y) if not s else (y, x)
    b5.I['t'] = d + "	%s\n	%s\n" % (a, b)
    FORMS[xk + yk + dk + ('s' if s else '')] = form('ijk', 'i', 'i', 'yx', 't')
for k, t in {
    'i_x': "	float x0 = corners[0].X, x1 = x0;\n	float y0 = corners[0].Y, y1 = y0;\n",
    'i_d': "	float x0, x1, y0, y1;\n	x0 = corners[0].X;\n	x1 = corners[0].X;\n	y0 = corners[0].Y;\n	y1 = corners[0].Y;\n",
    'i_e': "	float x0, y0, x1, y1;\n	x0 = corners[0].X;\n	x1 = corners[0].X;\n	y0 = corners[0].Y;\n	y1 = corners[0].Y;\n",
    'i_xy': "	float x1 = corners[0].X;\n	float x0 = corners[0].X;\n	float y1 = corners[0].Y;\n	float y0 = corners[0].Y;\n",
}.items():
    b5.I['t'] = t
    FORMS[k] = form('ijk', 'i', 'i', 'yx', 't')
