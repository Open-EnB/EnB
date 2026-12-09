import itertools
import os
import sys
sys.path.insert(0, os.path.join(os.getcwd(), '.work', 'LV1'))
from n1 import FILE, SYMBOL, ADDRESS, body, NN, CP
HYPOTHESIS = "0x464290 / VIDTEST 0x4030F0: the spacings of both edges are loaded before either height difference: the triangle's corner points (p00, p01 or p10, p11) are built first, the edges are their differences"
P00 = "Vector3 p00(0.0f, 0.0f, h00);\n"
P11 = "Vector3 p11(Spacing.X, Spacing.Y, h11);\n"
P01 = "Vector3 p01(0.0f, Spacing.Y, h01);\n"
P10 = "Vector3 p10(Spacing.X, 0.0f, h10);\n"
N = "	Vector3 n;\n"


def edges(style, p):
    if style == 'op':
        return "		Vector3 e = %s - p00;\n		Vector3 d = p11 - p00;\n" % p
    if style == 'opd':
        return "		Vector3 d = p11 - p00;\n		Vector3 e = %s - p00;\n" % p
    if style == 'sub':
        return "		Vector3 e, d;\n		Vector3::Subtract(%s, p00, &e);\n		Vector3::Subtract(p11, p00, &d);\n" % p
    if style == 'asg':
        return "		Vector3 e, d;\n		e = %s - p00;\n		d = p11 - p00;\n" % p
    if style == 'self':
        return "		%s -= p00;\n		p11 -= p00;\n" % p
    return ""


FORMS = {}
for order, style in itertools.product(('0e1', 'e10', '01e', '1top', 'alltop'), ('op', 'opd', 'sub', 'asg', 'inl', 'inlret')):
    def branch(pe, pn):
        t = ''
        for c in order if order in ('0e1', 'e10', '01e') else ('e' if order == '1top' else ''):
            t += "		" + {'0': P00, 'e': pe, '1': P11}[c]
        return t + edges(style, pn)
    top = N
    if order == '1top':
        top += "	" + P00 + "	" + P11
    if order == 'alltop':
        top += "	" + P00 + "	" + P01 + "	" + P10 + "	" + P11
    if style == 'inl':
        c1 = CP % ('p11 - p00', 'p01 - p00')
        c2 = CP % ('p10 - p00', 'p11 - p00')
    elif style == 'inlret':
        c1 = "		n = Vector3::Cross_Product(p11 - p00, p01 - p00);\n"
        c2 = "		n = Vector3::Cross_Product(p10 - p00, p11 - p00);\n"
    else:
        c1 = CP % ('d', 'e')
        c2 = CP % ('e', 'd')
    FORMS[order + '_' + style] = body(top, branch(P01, 'p01') + c1 + NN, branch(P10, 'p10') + c2 + NN)
