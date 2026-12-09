HYPOTHESIS = "VIDTEST 0x4030F0: World_To_Grid out of line, tx / ty named, all four heights before the branch in the order h01, h10, h00, h11 (as Get_Downhill_Direction 0x463F00), the edges built per branch"
FILE = 'app/shared/heightfield.cpp'
SYMBOL = 'HeightMapClass::Get_Normal'
ADDRESS = 0x464290
HEAD = """void HeightMapClass::Get_Normal(Vector3 *normal, const Vector2 &pos)
{
	float fx;
	float fy;
	World_To_Grid(pos, &fx, &fy);
	int i = (int)floor(fx);
	int j = (int)floor(fy);
	float tx = fx - i;
	float ty = fy - j;
	float h01 = Get_Height(i, j + 1);
	float h10 = Get_Height(i + 1, j);
	float h00 = Get_Height(i, j);
	float h11 = Get_Height(i + 1, j + 1);
"""
TAIL = "	*normal = n;\n}\n"
E = "Vector3(0.0f, Spacing.Y, h01 - h00)"
D = "Vector3(Spacing.X, Spacing.Y, h11 - h00)"
F = "Vector3(Spacing.X, 0.0f, h10 - h00)"


def body(decl, one, two, after=''):
    return HEAD + decl + "	if (tx < ty) {\n" + one + "	} else {\n" + two + "	}\n" + after + TAIL


NN = "		n.Normalize();\n"
CP = "		Vector3::Cross_Product(%s, %s, &n);\n"
FORMS = {}
FORMS['plain'] = body("	Vector3 n;\n", "		Vector3 a%s;\n		Vector3 b%s;\n" % (D[7:], E[7:]) + CP % ('a', 'b') + NN,
                      "		Vector3 a%s;\n		Vector3 b%s;\n" % (F[7:], D[7:]) + CP % ('a', 'b') + NN)
FORMS['plain_ba'] = body("	Vector3 n;\n", "		Vector3 b%s;\n		Vector3 a%s;\n" % (E[7:], D[7:]) + CP % ('a', 'b') + NN,
                         "		Vector3 a%s;\n		Vector3 b%s;\n" % (F[7:], D[7:]) + CP % ('a', 'b') + NN)
FORMS['fn_assign'] = body("	Vector3 n;\n	Vector3 a;\n	Vector3 b;\n", "		a = %s;\n		b = %s;\n" % (E, D) + CP % ('b', 'a') + NN,
                          "		a = %s;\n		b = %s;\n" % (F, D) + CP % ('a', 'b') + NN)
FORMS['fn_assign_cross_after'] = body("	Vector3 n;\n	Vector3 a;\n	Vector3 b;\n", "		a = %s;\n		b = %s;\n" % (D, E),
                                      "		a = %s;\n		b = %s;\n" % (F, D), "	Vector3::Cross_Product(a, b, &n);\n	n.Normalize();\n")
FORMS['fn_set'] = body("	Vector3 n;\n	Vector3 a;\n	Vector3 b;\n", "		a.Set%s;\n		b.Set%s;\n" % (E[7:], D[7:]) + CP % ('b', 'a') + NN,
                       "		a.Set%s;\n		b.Set%s;\n" % (F[7:], D[7:]) + CP % ('a', 'b') + NN)
FORMS['temps'] = body("	Vector3 n;\n", "		Vector3::Cross_Product(%s, %s, &n);\n" % (D, E) + NN,
                      "		Vector3::Cross_Product(%s, %s, &n);\n" % (F, D) + NN)
FORMS['temps_ret'] = body("	Vector3 n;\n", "		n = Vector3::Cross_Product(%s, %s);\n" % (D, E) + NN,
                          "		n = Vector3::Cross_Product(%s, %s);\n" % (F, D) + NN)
FORMS['named_ret'] = body("	Vector3 n;\n", "		Vector3 a%s;\n		Vector3 b%s;\n		n = Vector3::Cross_Product(a, b);\n" % (D[7:], E[7:]) + NN,
                          "		Vector3 a%s;\n		Vector3 b%s;\n		n = Vector3::Cross_Product(a, b);\n" % (F[7:], D[7:]) + NN)
FORMS['diag_top'] = body("	Vector3 n;\n	Vector3 d%s;\n" % D[7:], "		Vector3 b%s;\n" % E[7:] + CP % ('d', 'b') + NN,
                         "		Vector3 a%s;\n" % F[7:] + CP % ('a', 'd') + NN)
FORMS['old_edges'] = body("	Vector3 n;\n", "		Vector3 b;\n		b = %s;\n		Vector3 s%s;\n		Vector3 a(s.X, s.Y, s.Z);\n" % (E, D[7:]) + CP % ('a', 'b') + NN,
                          "		Vector3 a%s;\n		Vector3 s%s;\n		Vector3 b(s.X, s.Y, s.Z);\n" % (F[7:], D[7:]) + CP % ('a', 'b') + NN)
FORMS['assign_edges'] = body("	Vector3 n;\n", "		Vector3 b;\n		b = %s;\n		Vector3 a;\n		a = %s;\n" % (E, D) + CP % ('a', 'b') + NN,
                             "		Vector3 a;\n		a = %s;\n		Vector3 b;\n		b = %s;\n" % (F, D) + CP % ('a', 'b') + NN)
