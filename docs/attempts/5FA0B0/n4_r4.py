HYPOTHESIS = ('RegistrationInterface::Unknown_5FA0B0 (N4): the vector assignment reached through an inline layer (size() is '
              'out of line here but inlined in 0x5FA5F0\'s identical Unknown588 assignment: one inline level deeper), '
              'which may also flip the inlined operator=\'s size() call order (r1-r8); lines kept')
FILE = 'app/client/ui_registration.cpp'
SYMBOL = ''
ADDRESS = 0x5FA0B0
T1 = '\t'
T2 = '\t\t'
V = 'std::vector<RegistrationUnknown578Struct>'
ASG = T1 + 'Unknown578 = Unknown1AC->Unknown_7D3570();\n'
GAP = '}\n\n// NOT EXACT: register (340'
FOUND = T2 + 'bool found = false;\n'
EB = T2 + 'if ((*it).Unknown10 == ProductEB) {\n'
INB = [(FOUND, T2 + 'const char *eb = ProductEB; bool found = false;\n'), (EB, T2 + 'if ((*it).Unknown10 == eb) {\n')]


def layer(defn, call):
    return [(GAP, '}\n' + defn + '\n// NOT EXACT: register (340'), (ASG, T1 + call + '\n')]


L1 = 'static inline void Assign_List(%s &to, const %s &from) { to = from; }' % (V, V)
L2 = ('static inline void Assign_List(%s &to, const %s &from) { to = from; } '
      'static inline void Set_List(%s &to, const %s &from) { Assign_List(to, from); }' % (V, V, V, V))
L1R = 'static inline %s &Assign_List(%s &to, const %s &from) { return to = from; }' % (V, V, V)
FORMS = {
    'layer1': layer(L1, 'Assign_List(Unknown578, Unknown1AC->Unknown_7D3570());'),
    'layer2': layer(L2, 'Set_List(Unknown578, Unknown1AC->Unknown_7D3570());'),
    'layer1_ret': layer(L1R, 'Assign_List(Unknown578, Unknown1AC->Unknown_7D3570());'),
    'layer1_inb': layer(L1, 'Assign_List(Unknown578, Unknown1AC->Unknown_7D3570());') + INB,
    'layer2_inb': layer(L2, 'Set_List(Unknown578, Unknown1AC->Unknown_7D3570());') + INB,
}
