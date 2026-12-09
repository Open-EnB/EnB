import itertools
import os
import re
import sys
sys.path.insert(0, os.path.join(os.getcwd(), '.work', 'LV1'))
from r2 import FILE, SYMBOL, ADDRESS, BASE, SET
from r4 import rep
from v1 import OFF
from v2 import build
HYPOTHESIS = "0x4647C0: VIDTEST's slots say our swap is mirrored (it keeps tmax in the temporary): flipped, with World_To_Grid or the divisions, against the client (c_, d_) and VIDTEST's inlining (o_, diagnostic)"
N = {'s': ('tmin_x', 'tmax_x', 'tmin_y', 'tmax_y'), 'a': ('tx.X', 'tx.Y', 'ty.X', 'ty.Y')}


def flip(f, t):
    a, b, c, d = N[t]
    for lo, hi in ((a, b), (c, d)):
        f = rep(f, ("					float swap = %s;\n					%s = %s;\n					%s = swap;\n" % (lo, lo, hi, hi),
                    "					float swap = %s;\n					%s = %s;\n					%s = swap;\n" % (hi, hi, lo, lo)))
    return f


WG = "		float x0, y0, x1, y1;\n		World_To_Grid((const Vector2 &)start, &x0, &y0);\n		World_To_Grid((const Vector2 &)end, &x1, &y1);\n"
VG = "		Vector2 p0, p1;\n		World_To_Grid((const Vector2 &)start, &p0.X, &p0.Y);\n		World_To_Grid((const Vector2 &)end, &p1.X, &p1.Y);\n"
VS = "		float half = (float)HalfSize;\n		Vector2 p0(start.X / Spacing.X + half, start.Y / Spacing.Y + half);\n		Vector2 p1(end.X / Spacing.X + half, end.Y / Spacing.Y + half);\n"
FORMS = {}
for p, d, t in itertools.product('sv', 'sv', 'sa'):
    f = flip(build(p, d, t, 'hold'), t)
    FORMS['o_' + p + d + t] = OFF + [(BASE, f)]
    FORMS['c_' + p + d + t] = f
    FORMS['d_' + p + d + t] = rep(f, (WG, SET) if p == 's' else (VG, VS))
