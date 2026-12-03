HYPOTHESIS = '0x713670 residue 6 (x87 operand order c*tmp1 vs s*tmp2 in the inlined Rotate_Z(angle)): workflow 3.1.2 "the count of definitions orders commutative x87 products" (0x454730, 0x542A10): sweep k dead-initialised ints (diagnostic) at the top and in the else block, and live-local count forms (angle split into named sin/cos-free scalars)'
FILE = 'app/client/extrap.cpp'
SYMBOL = 'PlanetOrbitNodeClass::Unknown_1C'
ADDRESS = 0x713670

DT = '\tfloat dt = (float)(time - Time);\n'
AN = '\t\t\tfloat angle = dt * OrbitRate + OrbitAngle;\n'

FORMS = {}
for k in range(1, 9):
    top = ''.join('\tint dead%d = 0;\n' % j for j in range(k))
    FORMS['top%d' % k] = [(DT, DT + top)]
    blk = ''.join('\t\t\tint dead%d = 0;\n' % j for j in range(k))
    FORMS['blk%d' % k] = [(AN, AN + blk)]
# live forms with an extra definition of angle / dt
FORMS['an2def'] = [(AN, '\t\t\tfloat angle = dt * OrbitRate;\n\t\t\tangle += OrbitAngle;\n')]
