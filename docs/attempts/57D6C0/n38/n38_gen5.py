# N38 r5: one picker body with call-site spellings: pbr at 0x5D0A50, pt at 0x57D6C0
import os
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'r5')
V = 'Find_Valid<C>(root, name)'; Cc = 'Find_Changed<C>(root, name)'
H = 'template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool all) { '
PBR = H + 'if (all) return(%s); return(%s); }' % (V, Cc)
PT = H + 'return(all ? %s : %s); }' % (V, Cc)
def emit(name, hyp, file, sym, addr, anchor, bodies, forms):
    L = ['HYPOTHESIS = %r' % hyp, 'FILE = %r' % file, 'SYMBOL = %r' % sym, 'ADDRESS = %s' % addr, 'FORMS = {}']
    for bk, bv in bodies.items():
        for k, reps in forms.items():
            L.append('FORMS[%r] = %r' % (bk + '_' + k, [(anchor, bv + ' ' + anchor)] + reps))
    open(os.path.join(OUT, name), 'w').write('\n'.join(L) + '\n')
S0 = [('Unknown_Get_Set_Field<DeltaMoney>(aux, "Money")', 'Find_Field<DeltaMoney>(aux, "Money", true)')]
M = '\tif (field) money = field->Value;\n'
emit('v_5D0A50.py', 'N38 r5: picker bodies with call-site spellings at 0x5D0A50', 'app/client/ui_pda_cargo.cpp',
     'PDACargoInterface::Update_Credits', '0x5D0A50', '// 0x5D0A50', {'pbr': PBR, 'pa': H + 'const C *t = Find<C>(root, name); if (t && (all ? t->Is_Valid() : t->Is_Changed())) return(t); return(NULL); }'}, {
    'getv': S0 + [(M, '\tif (field) money = field->Get_Value();\n')],
    'ret_else': S0 + [('\t\tfield = Find_Changed<DeltaMoney>(aux, "Money");\n\t}\n\tif (!all && !field) return;\n', '\t\tfield = Find_Changed<DeltaMoney>(aux, "Money");\n\t\tif (!field) return;\n\t}\n')],
    'getv_ret': S0 + [(M, '\tif (field) money = field->Get_Value();\n'), ('\t\tfield = Find_Changed<DeltaMoney>(aux, "Money");\n\t}\n\tif (!all && !field) return;\n', '\t\tfield = Find_Changed<DeltaMoney>(aux, "Money");\n\t\tif (!field) return;\n\t}\n')],
    'chg_too': [('Unknown_Get_Set_Field<DeltaMoney>(aux, "Money")', 'Find_Field<DeltaMoney>(aux, "Money", true)'), ('Find_Changed<DeltaMoney>(aux, "Money")', 'Find_Field<DeltaMoney>(aux, "Money", false)')],
})
DEAD = ' ((DeltaContainer *)avatar->AuxData)->Items.size();'
S = 'Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockSpeed")'
SN = S.replace('Find_Valid', 'Find_Field').replace('")', '", true)')
SV = 'if (t) *lock_speed = t->Get_Value();'
ALT = {
    'plain': SV,
    'tern': 'if (t) *lock_speed = t->Get_Value() ? true : false;',
    'ne0': 'if (t) *lock_speed = (t->Get_Value() != 0);',
    'brace': 'if (t) { *lock_speed = t->Get_Value(); }',
    'notnull': 'if (t != NULL) *lock_speed = t->Get_Value();',
    'member': 'if (t) *lock_speed = t->Value;',
}
F = {}
for k, v in ALT.items():
    F[k] = [(DEAD, ''), (S, SN), (SV, v)]
F['cond'] = [(DEAD, ''), ('const DeltaTemplate<bool> *t = ' + S + ';', 'if (const DeltaTemplate<bool> *t = ' + SN + ')'), (SV, '*lock_speed = t->Get_Value();')]
emit('v_57D6C0.py', 'N38 r5: the ternary picker at LockSpeed with call-site spellings at 0x57D6C0', 'app/client/ui_cpit.cpp',
     'Get_Lock_States', '0x57D6C0', '// 0x57D6C0 (also', {'pt': PT}, F)
