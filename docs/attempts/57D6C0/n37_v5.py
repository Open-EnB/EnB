HYPOTHESIS = ('N37 r5 (0x57D6C0): is r3\'s exact probe the level or the constant pick? auxdata.h\'s existing marked level over the set find '
              '(Unknown_Get_Set_Field, holds 0x5D0A50 0x547FD0: the same missing level) at the LockSpeed site, at both, at LockOrient')
FILE = 'app/client/ui_cpit.cpp'
SYMBOL = 'Get_Lock_States'
ADDRESS = 0x57D6C0
DEAD = ' ((DeltaContainer *)avatar->AuxData)->Items.size();\t// device (D302)'
NODEAD = [(DEAD, '\t// (was device D302)')]
O = ('Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockOrient")', 'Unknown_Get_Set_Field<DeltaTemplate<bool> >(avatar->AuxData, "LockOrient")')
S = ('Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockSpeed")', 'Unknown_Get_Set_Field<DeltaTemplate<bool> >(avatar->AuxData, "LockSpeed")')
FORMS = {
    'ugsf_speed': NODEAD + [S],
    'ugsf_orient': NODEAD + [O],
    'ugsf_both': NODEAD + [O, S],
}
