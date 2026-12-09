import itertools
import os
import re
import sys
sys.path.insert(0, os.path.join(os.getcwd(), '.work', 'LV1'))
HYPOTHESIS = "VIDTEST 0x403560 keeps x0 / y0 (-8, -4), x1 / y1 (-1c, -18), dx / dy (-38, -34) and each axis's tmin / tmax (-14, -10; -2c, -28) in adjacent ascending slots: Vector2s (or pairs), not scalars"
FILE = 'app/shared/heightfield.cpp'
SYMBOL = 'HeightMapClass::Cast_Ray'
ADDRESS = 0x4647C0
t = open(FILE, encoding='utf-8', newline='').read()
a = t.index('bool HeightMapClass::Cast_Ray(')
BASE = t[a:t.index('\n}\n', a) + 3]
SET = BASE[BASE.index("		float half ="):BASE.index("		if (!Wrapping)")]
INI = BASE[BASE.index("			float limit ="):BASE.index("			if (dx == 0.0f)")]


def sub(s, pairs):
    for o, n in pairs:
        s = re.sub(r'\b%s\b' % o, n, s)
    return s


P = [('x0', 'p0.X'), ('y0', 'p0.Y'), ('x1', 'p1.X'), ('y1', 'p1.Y')]
DD = [('dx', 'd.X'), ('dy', 'd.Y')]
TA = [('tmin_x', 'tx.X'), ('tmax_x', 'tx.Y'), ('tmin_y', 'ty.X'), ('tmax_y', 'ty.Y')]
TB = [('tmin_x', 'tx[0]'), ('tmax_x', 'tx[1]'), ('tmin_y', 'ty[0]'), ('tmax_y', 'ty[1]')]
L = "			float limit = (float)(Size - 1);\n"
FORMS = {}
for p, d, tt, order in itertools.product('sv', 'sv', 'sab', 'Ld'):
    f = BASE
    if p == 's':
        g = "		float x0, y0, x1, y1;\n		World_To_Grid((const Vector2 &)start, &x0, &y0);\n		World_To_Grid((const Vector2 &)end, &x1, &y1);\n"
        dx, dy, dv = 'x1 - x0', 'y1 - y0', 'Vector2 d(x1 - x0, y1 - y0)'
    else:
        g = "		Vector2 p0, p1;\n		World_To_Grid((const Vector2 &)start, &p0.X, &p0.Y);\n		World_To_Grid((const Vector2 &)end, &p1.X, &p1.Y);\n"
        dx, dy, dv = 'p1.X - p0.X', 'p1.Y - p0.Y', 'Vector2 d = p1 - p0'
    ti = {'s': "			float tmin_x = 0.0f;\n			float tmax_x = 1.0f;\n			float tmin_y = 0.0f;\n			float tmax_y = 1.0f;\n",
          'a': "			Vector2 tx(0.0f, 1.0f);\n			Vector2 ty(0.0f, 1.0f);\n",
          'b': "			float tx[2] = { 0.0f, 1.0f };\n			float ty[2] = { 0.0f, 1.0f };\n"}[tt]
    di = "			float dx = %s;\n			float dy = %s;\n" % (dx, dy) if d == 's' else "			%s;\n" % dv
    head, mid, rest = f.partition(SET)
    rest = rest.replace(INI, '@INI@')
    if p == 'v':
        rest = sub(rest, P)
    if d == 'v':
        rest = sub(rest, DD)
    if tt != 's':
        rest = sub(rest, TA if tt == 'a' else TB)
    rest = rest.replace('@INI@', (L + ti + di) if order == 'L' else (di + L + ti))
    FORMS[p + d + tt + order] = head + g + rest
