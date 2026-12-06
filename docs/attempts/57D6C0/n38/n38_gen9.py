# N38 r7: a pass-through level over the set find WITHOUT the inline keyword (r6: with an unused bool it held all three)
import os
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'r9')
T = {'ib': 'template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool all = true) { return(Find_Valid<C>(root, name)); }', 'nreq': 'template<class C> const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool required = false) { const C *t = Find_Valid<C>(root, name); if (required) G_ASSERT(t); return(t); }', 'nreq2': 'template<class C> const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool required = false) { const C *t = Find_Valid<C>(root, name); G_ASSERT(t || !required); return(t); }', 'ndef': 'template<class C> const C *Find_Field(AuxDataClass *root, const AuxDataName &name, const C *def = NULL) { const C *t = Find_Valid<C>(root, name); if (!t) t = def; return(t); }', 'ndef2': 'template<class C> const C *Find_Field(AuxDataClass *root, const AuxDataName &name, const C *def = NULL) { const C *t = Find_Valid<C>(root, name); return(t ? t : def); }'}
def emit(name, hyp, file, sym, addr, anchor, sites):
    L = ['HYPOTHESIS = %r' % hyp, 'FILE = %r' % file, 'SYMBOL = %r' % sym, 'ADDRESS = %s' % addr, 'FORMS = {}']
    for tk, tv in T.items():
        for sk, reps in sites.items():
            L.append('FORMS[%r] = %r' % (tk + '_' + sk, [(anchor, tv + ' ' + anchor)] + reps))
    open(os.path.join(OUT, name), 'w').write('\n'.join(L) + '\n')
emit('v_5D0A50.py', 'N38 r9: pass-through level with a third (defaulted) parameter at 0x5D0A50', 'app/client/ui_pda_cargo.cpp', 'PDACargoInterface::Update_Credits', '0x5D0A50', '// 0x5D0A50',
     {'s': [('Unknown_Get_Set_Field<DeltaMoney>(aux, "Money")', 'Find_Field<DeltaMoney>(aux, "Money")')]})
emit('v_547FD0.py', 'N38 r9: pass-through level with a third (defaulted) parameter at 0x547FD0', 'app/client/ui_attrb.cpp', 'AttributesInterface::Update_XP_Debt', '0x547FD0', '// @0x547FD0',
     {'s': [('Unknown_Get_Set_Field<DeltaTemplate<int> >(aux, "XPDebt")', 'Find_Field<DeltaTemplate<int> >(aux, "XPDebt")')]})
DEAD = ' ((DeltaContainer *)avatar->AuxData)->Items.size();'
S = 'Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockSpeed")'
O = 'Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockOrient")'
emit('v_57D6C0.py', 'N38 r9: pass-through level with a third (defaulted) parameter at 0x57D6C0, dead read removed', 'app/client/ui_cpit.cpp', 'Get_Lock_States', '0x57D6C0', '// 0x57D6C0 (also',
     {'speed': [(DEAD, ''), (S, S.replace('Find_Valid', 'Find_Field'))],
      'both': [(DEAD, ''), (S, S.replace('Find_Valid', 'Find_Field')), (O, O.replace('Find_Valid', 'Find_Field'))]})
