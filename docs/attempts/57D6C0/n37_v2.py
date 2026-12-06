HYPOTHESIS = ('N37 r2 (0x57D6C0): the client lays safe_cast<bool> 0x584FF0 after the ctype guard 0x584FC0 and numbers bool with float/int in 0x585090: '
              'its Get_Lock_States reaches Find<bool> through a template layer (no direct Find, which N36\'s form has). Forms with the layer kept, no dead read: '
              'Find_Valid not declared inline (Find is not), a condition declaration, an early return at site 2')
FILE = 'app/client/ui_cpit.cpp'
SYMBOL = 'Get_Lock_States'
ADDRESS = 0x57D6C0
DEAD = ' ((DeltaContainer *)avatar->AuxData)->Items.size();\t// device (D302)'
NODEAD = [(DEAD, '\t// (was device D302)')]
H = 'app/shared/auxdata/auxdata.h'
FVNI = [(H, 'template<class C> inline const C *Find_Valid(', 'template<class C> const C *Find_Valid(')]
O2 = ('\t\t\tconst DeltaTemplate<bool> *t = Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockOrient");')
OV = '\t\t\tif (t) *lock_orient = t->Get_Value();\n'
S2 = ('\t\t\tconst DeltaTemplate<bool> *t = Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockSpeed");')
SV = 'if (t) *lock_speed = t->Get_Value();'
FORMS = {
    'fv_noinline': NODEAD + FVNI,
    'fv_noinline_dead': FVNI,
    'cond_decl_orient': NODEAD + [(O2, '\t\t\tif (const DeltaTemplate<bool> *t = Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockOrient")) *lock_orient = t->Get_Value();'), (OV, '\n')],
    'cond_decl_both': NODEAD + [(O2, '\t\t\tif (const DeltaTemplate<bool> *t = Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockOrient")) *lock_orient = t->Get_Value();'), (OV, '\n'),
                                (S2, '\t\t\tif (const DeltaTemplate<bool> *t = Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockSpeed")) *lock_speed = t->Get_Value();'), (SV, '')],
    'ret_orient': NODEAD + [(OV, '\t\t\tif (!t) return;\n\t\t\t*lock_orient = t->Get_Value();\n'.replace('\n\t\t\t*', ' *'))],
    'braces_both': NODEAD + [(OV, '\t\t\tif (t) { *lock_orient = t->Get_Value(); }\n'), (SV, 'if (t) { *lock_speed = t->Get_Value(); }')],
}
