import itertools
import os
import sys
sys.path.insert(0, os.path.join(os.getcwd(), '.work', 'LV1'))
from r2 import FILE, SYMBOL, ADDRESS
import v3
from r4 import rep
from r10 import EX, EY, inl
HYPOTHESIS = "0x4647C0, masked 0, slots left: err_y and j swap y0's slot with the product in the arms; tmin shares tmin_y's slot (a scalar's, not a vector member's): the product per axis, the ranges each as a vector or scalars, d"
XS = "			Vector2 tx(0.0f, 1.0f);\n"
YS = "			Vector2 ty(0.0f, 1.0f);\n"


def ysc(f):
    return rep(f, (YS, "			float tmin_y = 0.0f;\n			float tmax_y = 1.0f;\n")).replace('ty.X', 'tmin_y').replace('ty.Y', 'tmax_y')


def xsc(f):
    return rep(f, (XS, "			float tmin_x = 0.0f;\n			float tmax_x = 1.0f;\n")).replace('tx.X', 'tmin_x').replace('tx.Y', 'tmax_x')


FORMS = {}
for arm, t, d in itertools.product(('', 'x', 'y', 'xy'), ('vv', 'vs', 'sv', 'ss'), 'vs'):
    if arm == '' and t in ('vv', 'ss') or arm in ('x', 'xy') and d == 's':
        continue
    f = v3.FORMS['d_s' + d + 'a']
    if 'x' in arm:
        f = rep(f, (EX, inl(EX, 'x0', 'dist_y')))
    if 'y' in arm:
        f = rep(f, (EY, inl(EY, 'y0', 'dist_x')))
    if t[1] == 's':
        f = ysc(f)
    if t[0] == 's':
        f = xsc(f)
    FORMS['arm%s_%s_d%s' % (arm, t, d)] = f
