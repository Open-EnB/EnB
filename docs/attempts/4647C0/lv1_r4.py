import os
import sys
sys.path.insert(0, os.path.join(os.getcwd(), '.work', 'LV1'))
import r2
from r2 import FILE, SYMBOL, ADDRESS, BASE, SET
from r3 import rep, CN
HYPOTHESIS = "0x4647C0's own slots: dx / dy (-28, -24) and each axis's tmin / tmax adjacent, x0 / y0 / y1 (-4, -c, -2c) not: the points are scalars, d and the two ranges aggregates; the clipped end held apart until the start is clipped"
S = [("			dist_x = x1 - x0;\n			step_x = 1;\n", "			step_x = 1;\n			dist_x = x1 - x0;\n"), ("			dist_x = x0 - x1;\n			step_x = -1;\n", "			step_x = -1;\n			dist_x = x0 - x1;\n")]
S += [(a.replace('x', 'y'), b.replace('x', 'y')) for a, b in S]
OLD = "			x1 = tmax * d.X + x0;\n			y1 = tmax * d.Y + y0;\n			x0 = tmin * d.X + x0;\n			y0 = tmin * d.Y + y0;\n"
U = {
    'o': OLD,
    'hold': "			float ex = tmax * d.X + x0;\n			float ey = tmax * d.Y + y0;\n			x0 = tmin * d.X + x0;\n			y0 = tmin * d.Y + y0;\n			x1 = ex;\n			y1 = ey;\n",
    'end_v': "			Vector2 e(tmax * d.X + x0, tmax * d.Y + y0);\n			x0 = tmin * d.X + x0;\n			y0 = tmin * d.Y + y0;\n			x1 = e.X;\n			y1 = e.Y;\n",
    'end_v2': "			Vector2 e(tmax * d.X + x0, tmax * d.Y + y0);\n			x1 = e.X;\n			y1 = e.Y;\n			x0 = tmin * d.X + x0;\n			y0 = tmin * d.Y + y0;\n",
    'both_v': "			Vector2 e(tmax * d.X + x0, tmax * d.Y + y0);\n			Vector2 s(tmin * d.X + x0, tmin * d.Y + y0);\n			x0 = s.X;\n			y0 = s.Y;\n			x1 = e.X;\n			y1 = e.Y;\n",
    'start_h': "			float sx = tmin * d.X + x0;\n			float sy = tmin * d.Y + y0;\n			x1 = tmax * d.X + x0;\n			y1 = tmax * d.Y + y0;\n			x0 = sx;\n			y0 = sy;\n",
    'pe': "			x1 = x0 + tmax * d.X;\n			y1 = y0 + tmax * d.Y;\n			x0 += tmin * d.X;\n			y0 += tmin * d.Y;\n",
    'perp': "			x1 = tmax * d.X + x0;\n			x0 = tmin * d.X + x0;\n			y1 = tmax * d.Y + y0;\n			y0 = tmin * d.Y + y0;\n",
}
FORMS = {}
for k, v in U.items():
    FORMS['a_' + k] = rep(r2.FORMS['svaL'], (OLD, v), *S)
WR = "		float x0, y0, x1, y1;\n		World_To_Grid((const Vector2 &)start, &x0, &y0);\n		World_To_Grid((const Vector2 &)end, &x1, &y1);\n"
for k in ('o', 'hold', 'both_v'):
    FORMS['divs_' + k] = rep(r2.FORMS['svaL'], (WR, SET), (OLD, U[k]), *S)
    FORMS['ts_' + k] = rep(r2.FORMS['svsL'], (OLD, U[k]), *S)
