HYPOTHESIS = ('RegistrationInterface::Unknown_5FA0B0 (N4): the inlined vector operator= evaluates x.size() first in the client '
              '(r1-r8): the returned vector bound to a reference / named, an explicit operator= call; on top of D14 inbody1')
FILE = 'app/client/ui_registration.cpp'
SYMBOL = ''
ADDRESS = 0x5FA0B0
T1 = '\t'
T2 = '\t\t'
FOUND = T2 + 'bool found = false;\n'
EB = T2 + 'if ((*it).Unknown10 == ProductEB) {\n'
ASG = T1 + 'Unknown578 = Unknown1AC->Unknown_7D3570();\n'
INB = [(FOUND, T2 + 'const char *eb = ProductEB; bool found = false;\n'), (EB, T2 + 'if ((*it).Unknown10 == eb) {\n')]
CREF = T1 + 'const std::vector<RegistrationUnknown578Struct> &list = Unknown1AC->Unknown_7D3570(); Unknown578 = list;\n'
FORMS = {
    'inbody1': INB,
    'cref': [(ASG, CREF)],
    'cref_inb': [(ASG, CREF)] + INB,
    'opcall': [(ASG, T1 + 'Unknown578.operator=(Unknown1AC->Unknown_7D3570());\n')],
    'thisarrow': [(ASG, T1 + 'this->Unknown578 = Unknown1AC->Unknown_7D3570();\n')],
    'selfref': [(ASG, T1 + 'std::vector<RegistrationUnknown578Struct> &list = Unknown578; list = Unknown1AC->Unknown_7D3570();\n')],
}
