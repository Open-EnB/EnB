import os
import sys
sys.path.insert(0, os.path.join(os.getcwd(), '.work', 'LV1'))
from r2 import FILE, SYMBOL, ADDRESS, BASE, SET
import r2
import r4
import r7
import r8
import r9
from r4 import rep
HYPOTHESIS = "diagnostic, never landed: World_To_Grid and Get_Height kept out of line as in VIDTEST.EXE, to read the original statement forms of 0x403560 without the client's inlining"
t = open(FILE, encoding='utf-8', newline='').read()
G1 = "float HeightMapClass::Get_Height(unsigned int i, unsigned int j)\n{\n	return (float)Heights[((j & Mask) << Log2) + (i & Mask)] * Spacing.Z;\n}\n"
G2 = "void HeightMapClass::World_To_Grid(const Vector2 &pos, float *i, float *j)\n{\n	*i = HalfSize + (pos.X / Spacing.X);\n	*j = HalfSize + (pos.Y / Spacing.Y);\n}\n"
OFF = [(G1, "#pragma auto_inline(off)\n" + G1 + "#pragma auto_inline(on)\n"), (G2, "#pragma auto_inline(off)\n" + G2 + "#pragma auto_inline(on)\n")]
G = "		float x0, y0, x1, y1;\n		World_To_Grid((const Vector2 &)start, &x0, &y0);\n		World_To_Grid((const Vector2 &)end, &x1, &y1);\n"
SRC = {}
for k in ('sssL', 'vssL', 'svaL', 'vvaL', 'ssaL', 'vvsL', 'vsaL'):
    SRC['r2_' + k] = r2.FORMS[k]
for k in ('a_o', 'a_hold', 'a_end_v', 'ts_o', 'ts_hold'):
    SRC['r4_' + k] = r4.FORMS[k]
for k in ('ctor_s', 'td_s', 's', 'a_td_s'):
    import r3
    SRC['r3_' + k] = r3.FORMS[k]
for k in ('nn_vs', 'nn_ss', 'nn_vv'):
    SRC['r7_' + k] = rep(r7.FORMS[k], (SET, G))
FORMS = {k: OFF + [(BASE, v)] for k, v in SRC.items()}
