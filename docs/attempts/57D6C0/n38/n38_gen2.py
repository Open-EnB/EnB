# N38 round 1: candidate API levels over the set find at the three sites
import os
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'r2')
T = {'ptn': 'template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool all) { return(!all ? Find_Changed<C>(root, name) : Find_Valid<C>(root, name)); }', 'pbe': 'template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool all) { if (all) return(Find_Valid<C>(root, name)); else return(Find_Changed<C>(root, name)); }', 'pbn': 'template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool all) { if (!all) return(Find_Changed<C>(root, name)); return(Find_Valid<C>(root, name)); }', 'pc': 'template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool all) { const C *t = Find<C>(root, name); if (t && t->Is_Valid()) { if (all || t->Is_Changed()) return(t); } return(NULL); }', 'pl': 'template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool all) { const C *t; if (all) t = Find_Valid<C>(root, name); else t = Find_Changed<C>(root, name); return(t); }', 'plt': 'template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool all) { const C *t = all ? Find_Valid<C>(root, name) : Find_Changed<C>(root, name); return(t); }', 'pf': 'template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool all) { const C *t = Find<C>(root, name); if (!t) return(NULL); if (all) return(t->Is_Valid() ? t : NULL); return(t->Is_Changed() ? t : NULL); }', 'pac': 'template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool all) { const C *t = Find<C>(root, name); if (t && (all || t->Is_Changed()) && t->Is_Valid()) return(t); return(NULL); }', 'pcv': 'template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool all) { const C *t = Find_Valid<C>(root, name); if (t && (all || t->Is_Changed())) return(t); return(NULL); }'}
def emit(name, hyp, file, sym, addr, anchor, sites):
    lines = ['HYPOTHESIS = %r' % hyp, 'FILE = %r' % file, 'SYMBOL = %r' % sym, 'ADDRESS = %s' % addr, 'FORMS = {}']
    for tk, tv in T.items():
        for sk, reps in sites.items():
            r = [(anchor, tv + ' ' + anchor)] + reps
            lines.append('FORMS[%r] = %r' % (tk + '_' + sk, r))
    open(os.path.join(OUT, name), 'w').write('\n'.join(lines) + '\n')

# 0x5D0A50
OLD = 'field = Unknown_Get_Set_Field<DeltaMoney>(aux, "Money");'
IFELSE = ('\tif (all) {\n\t\tfield = Unknown_Get_Set_Field<DeltaMoney>(aux, "Money");\n\t} else {\n\t\tfield = Find_Changed<DeltaMoney>(aux, "Money");\n\t}\n')
emit('v_5D0A50.py', 'N38 r2: a picker level (set / changed by all) over the set find at 0x5D0A50, device removed',
     'app/client/ui_pda_cargo.cpp', 'PDACargoInterface::Update_Credits', '0x5D0A50', '// 0x5D0A50', {
    'true': [(OLD, 'field = Find_Field<DeltaMoney>(aux, "Money", true);')],
    #'all': [(IFELSE, '\tfield = Find_Field<DeltaMoney>(aux, "Money", all);\n\n\n\n\n')],
})
# 0x547FD0
OLD2 = 'debt = Unknown_Get_Set_Field<DeltaTemplate<int> >(aux, "XPDebt");'
IFELSE2 = ('\tif (all) {\n\t\tdebt = Unknown_Get_Set_Field<DeltaTemplate<int> >(aux, "XPDebt");\n\t} else {\n\t\tdebt = Find_Changed<DeltaTemplate<int> >(aux, "XPDebt");\n\t\tif (!debt) return;\n\t}\n')
emit('v_547FD0.py', 'N38 r2: a picker level (set / changed by all) over the set find at 0x547FD0, device removed',
     'app/client/ui_attrb.cpp', 'AttributesInterface::Update_XP_Debt', '0x547FD0', '// @0x547FD0', {
    'true': [(OLD2, 'debt = Find_Field<DeltaTemplate<int> >(aux, "XPDebt", true);')],
    #'all': [(IFELSE2, '\tdebt = Find_Field<DeltaTemplate<int> >(aux, "XPDebt", all);\n\tif (!all && !debt) return;\n\n\n\n\n\n')],
})
# 0x57D6C0
DEAD = ' ((DeltaContainer *)avatar->AuxData)->Items.size();'
S = 'Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockSpeed")'
O = 'Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockOrient")'
emit('v_57D6C0.py', 'N38 r2: a picker level (set / changed by a flag) at 0x57D6C0, dead read removed',
     'app/client/ui_cpit.cpp', 'Get_Lock_States', '0x57D6C0', '// 0x57D6C0 (also', {
    'speed': [(DEAD, ''), (S, S.replace('Find_Valid', 'Find_Field').replace('")', '", true)'))],
    'both': [(DEAD, ''), (S, S.replace('Find_Valid', 'Find_Field').replace('")', '", true)')), (O, O.replace('Find_Valid', 'Find_Field').replace('")', '", true)'))],
})
