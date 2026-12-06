# N38 r3: natural re-spellings after the set find (an inline call after site 1), device removed, direct Find_Valid
import os
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'r3')
def emit(name, hyp, file, sym, addr, base, forms):
    L = ['HYPOTHESIS = %r' % hyp, 'FILE = %r' % file, 'SYMBOL = %r' % sym, 'ADDRESS = %s' % addr, 'FORMS = {}']
    for k, reps in forms.items():
        L.append('FORMS[%r] = %r' % (k, base + reps))
    open(os.path.join(OUT, name), 'w').write('\n'.join(L) + '\n')
B1 = [('Unknown_Get_Set_Field<DeltaMoney>(aux, "Money")', 'Find_Valid<DeltaMoney>(aux, "Money")')]
M = '\tif (field) money = field->Value;\n'
emit('v_5D0A50.py', 'N38 r3: 0x5D0A50 direct set find, natural re-spellings of the value read', 'app/client/ui_pda_cargo.cpp',
     'PDACargoInterface::Update_Credits', '0x5D0A50', B1, {
    'direct': [],
    'getv': [(M, '\tif (field) money = field->Get_Value();\n')],
    'tern': [(M, '\tmoney = field ? field->Get_Value() : MoneyType();\n')],
    'getv_str': [(M, '\tif (field) money = field->Get_Value();\n'), ('std::string text = "Credits: ";', 'std::string text("Credits: ");')],
    'str': [('std::string text = "Credits: ";', 'std::string text("Credits: ");')],
})
B2 = [('Unknown_Get_Set_Field<DeltaTemplate<int> >(aux, "XPDebt")', 'Find_Valid<DeltaTemplate<int> >(aux, "XPDebt")')]
V = '\tint value = debt ? debt->Get_Value() : 0;\t// NAME 2 builder: the debt\'s value (0 without the field)\n\tif (value > 0) {\n\t\t_snprintf(text, sizeof(text), "XP Debt: %d", value);\n'
emit('v_547FD0.py', 'N38 r3: 0x547FD0 direct set find, natural re-spellings of the value read', 'app/client/ui_attrb.cpp',
     'AttributesInterface::Update_XP_Debt', '0x547FD0', B2, {
    'direct': [],
    'twice': [(V, '\n\tif (debt && debt->Get_Value() > 0) {\n\t\t_snprintf(text, sizeof(text), "XP Debt: %d", debt->Get_Value());\n')],
    'local0': [(V, '\tint value = 0; if (debt) value = debt->Get_Value();\n\tif (value > 0) {\n\t\t_snprintf(text, sizeof(text), "XP Debt: %d", value);\n')],
    'member': [(V, '\tint value = debt ? debt->Value : 0;\n\tif (value > 0) {\n\t\t_snprintf(text, sizeof(text), "XP Debt: %d", value);\n')],
    'twice_m': [(V, '\n\tif (debt && debt->Value > 0) {\n\t\t_snprintf(text, sizeof(text), "XP Debt: %d", debt->Get_Value());\n')],
})
