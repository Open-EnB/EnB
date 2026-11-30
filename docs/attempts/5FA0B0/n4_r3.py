HYPOTHESIS = ('RegistrationInterface::Unknown_5FA0B0 (N4): the this-pointer local lever that made 0x6AAD10 exact (a member '
              'read through self changes the commutative / call-operand order): self for the vector assignment, the +0x2CC '
              'copy, the push_back, the flags')
FILE = 'app/client/ui_registration.cpp'
SYMBOL = ''
ADDRESS = 0x5FA0B0
T1 = '\t'
T2 = '\t\t'
ASG = T1 + 'Unknown578 = Unknown1AC->Unknown_7D3570();\n'
SELF = T1 + 'RegistrationInterface *self = this; '
CPY = '\t\t\t\t\t\t\tUnknown2CC = *it;\n'
PB = '\t\t\t\t\t\tUnknown598.push_back(*type);\n'
FOUND = T2 + 'bool found = false;\n'
TRIAL = T2 + 'if ((*it).Unknown10 == ProductTrial && (!Unknown1CF || Unknown11D)) {\n'
FORMS = {
    'self_asg': [(ASG, SELF + 'self->Unknown578 = Unknown1AC->Unknown_7D3570();\n')],
    'self_asg_src': [(ASG, SELF + 'self->Unknown578 = self->Unknown1AC->Unknown_7D3570();\n')],
    'self_src': [(ASG, SELF + 'Unknown578 = self->Unknown1AC->Unknown_7D3570();\n')],
    'self_cpy': [(ASG, SELF + 'Unknown578 = Unknown1AC->Unknown_7D3570();\n'), (CPY, '\t\t\t\t\t\t\tself->Unknown2CC = *it;\n')],
    'self_asg_cpy': [(ASG, SELF + 'self->Unknown578 = Unknown1AC->Unknown_7D3570();\n'), (CPY, '\t\t\t\t\t\t\tself->Unknown2CC = *it;\n')],
    'self_pb': [(ASG, SELF + 'Unknown578 = Unknown1AC->Unknown_7D3570();\n'), (PB, '\t\t\t\t\t\tself->Unknown598.push_back(*type);\n')],
    'self_trial': [(ASG, SELF + 'Unknown578 = Unknown1AC->Unknown_7D3570();\n'), (TRIAL, T2 + 'if ((*it).Unknown10 == ProductTrial && (!self->Unknown1CF || self->Unknown11D)) {\n')],
    'self_body': [(FOUND, T2 + 'RegistrationInterface *self = this; bool found = false;\n'), (CPY, '\t\t\t\t\t\t\tself->Unknown2CC = *it;\n')],
    'self_asg_inb': [(ASG, SELF + 'self->Unknown578 = Unknown1AC->Unknown_7D3570();\n'),
                     (FOUND, T2 + 'const char *eb = ProductEB; bool found = false;\n'),
                     (T2 + 'if ((*it).Unknown10 == ProductEB) {\n', T2 + 'if ((*it).Unknown10 == eb) {\n')],
}
