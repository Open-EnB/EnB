# N38 r10: the find-with-default level (t ? t : def, def = NULL) at 0x547FD0 with call-site spellings
import os
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'r10')
T = {
 'ndef2': 'template<class C> const C *Find_Field(AuxDataClass *root, const AuxDataName &name, const C *def = NULL) { const C *t = Find_Valid<C>(root, name); return(t ? t : def); }',
 'idef2': 'template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, const C *def = NULL) { const C *t = Find_Valid<C>(root, name); return(t ? t : def); }',
 'ndef3': 'template<class C> const C *Find_Field(AuxDataClass *root, const AuxDataName &name, const C *def = NULL) { if (const C *t = Find_Valid<C>(root, name)) return(t); return(def); }',
}
S = [('Unknown_Get_Set_Field<DeltaTemplate<int> >(aux, "XPDebt")', 'Find_Field<DeltaTemplate<int> >(aux, "XPDebt")')]
V = '\tint value = debt ? debt->Get_Value() : 0;\t// NAME 2 builder: the debt\'s value (0 without the field)\n\tif (value > 0) {\n\t\t_snprintf(text, sizeof(text), "XP Debt: %d", value);\n'
IFELSE2 = ('\t\tdebt = Find_Changed<DeltaTemplate<int> >(aux, "XPDebt");\n\t\tif (!debt) return;\n\t}\n')
F = {
 'plain': S,
 'twice': S + [(V, '\n\tif (debt && debt->Get_Value() > 0) {\n\t\t_snprintf(text, sizeof(text), "XP Debt: %d", debt->Get_Value());\n')],
 'local0': S + [(V, '\tint value = 0; if (debt) value = debt->Get_Value();\n\tif (value > 0) {\n\t\t_snprintf(text, sizeof(text), "XP Debt: %d", value);\n')],
 'member': S + [(V, '\tint value = debt ? debt->Value : 0;\n\tif (value > 0) {\n\t\t_snprintf(text, sizeof(text), "XP Debt: %d", value);\n')],
 'retafter': S + [(IFELSE2, '\t\tdebt = Find_Changed<DeltaTemplate<int> >(aux, "XPDebt");\n\t}\n\tif (!all && !debt) return;\n')],
}
L = ['HYPOTHESIS = %r' % 'N38 r10: find-with-default level at 0x547FD0 with call-site spellings', 'FILE = %r' % 'app/client/ui_attrb.cpp',
     'SYMBOL = %r' % 'AttributesInterface::Update_XP_Debt', 'ADDRESS = 0x547FD0', 'FORMS = {}']
for tk, tv in T.items():
    for k, reps in F.items():
        L.append('FORMS[%r] = %r' % (tk + '_' + k, [('// @0x547FD0', tv + ' // @0x547FD0')] + reps))
open(os.path.join(OUT, 'v_547FD0.py'), 'w').write('\n'.join(L) + '\n')
