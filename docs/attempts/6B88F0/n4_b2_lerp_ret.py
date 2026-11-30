HYPOTHESIS = 'Bar3DClass::Render on y_split: the Lerp form (return by value, global, explicit components) changes the IR order of bottom_right loads in Move_Vertex(4)'
FILE = 'app/client/bar3d.cpp'
SYMBOL = ''
ADDRESS = 0x6B88F0

OLD = '\tfloat off = Offset; float y = WWMath::Max(off, scale * OffsetScale) + sphere.Radius;'
YS = '\tscale *= OffsetScale; float y = Offset; if (y <= scale) y = scale; y += sphere.Radius;'
MID = '\tVector3 mid;\n\tVector3::Lerp(bottom_left, bottom_right, Percent.Get_Current(), &mid);'


def f(*extra):
    return [(OLD, YS)] + list(extra)


FORMS = {
    'lerp_ret': f((MID, '\tVector3 mid = Lerp(bottom_left, bottom_right, Percent.Get_Current());')),
    'lerp_glob': f((MID, '\tVector3 mid;\n\tLerp(bottom_left, bottom_right, Percent.Get_Current(), &mid);')),
    'lerp_assign': f((MID, '\tVector3 mid;\n\tmid = Lerp(bottom_left, bottom_right, Percent.Get_Current());')),
    'lerp_pct_local': f((MID, '\tVector3 mid;\n\tfloat pct = Percent.Get_Current();\n\tVector3::Lerp(bottom_left, bottom_right, pct, &mid);')),
    'lerp_x_only': f((MID, '\tVector3 mid;\n\tfloat pct = Percent.Get_Current();\n\tmid.X = bottom_left.X + (bottom_right.X - bottom_left.X) * pct;\n\tmid.Y = bottom_left.Y + (bottom_right.Y - bottom_left.Y) * pct;\n\tmid.Z = bottom_left.Z + (bottom_right.Z - bottom_left.Z) * pct;')),
}
