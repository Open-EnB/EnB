HYPOTHESIS = ('N37 r1 (0x57D6C0): N36 lead: LockOrient as Find + Is_Valid() with no dead read; measure the $E order')
FILE = 'app/client/ui_cpit.cpp'
SYMBOL = 'Get_Lock_States'
ADDRESS = 0x57D6C0
DEAD = ' ((DeltaContainer *)avatar->AuxData)->Items.size();\t// device (D302)'
D_OLD = 'if (t) *lock_speed = t->Get_Value();' + DEAD
O_OLD = 'const DeltaTemplate<bool> *t = Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockOrient");'
O_NEW = 'const DeltaTemplate<bool> *t = Find<DeltaTemplate<bool> >(avatar->AuxData, "LockOrient");'
OV_OLD = '\t\t\tif (t) *lock_orient = t->Get_Value();\n'
OV_NEW = '\t\t\tif (t && t->Is_Valid()) *lock_orient = t->Get_Value();\n'
S_OLD = 'const DeltaTemplate<bool> *t = Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockSpeed");'
S_NEW = 'const DeltaTemplate<bool> *t = Find<DeltaTemplate<bool> >(avatar->AuxData, "LockSpeed");'
SV_OLD = 'if (t) *lock_speed = t->Get_Value();'
SV_NEW = 'if (t && t->Is_Valid()) *lock_speed = t->Get_Value();'
NODEAD = [(DEAD, '\t// (was device D302)')]
FORMS = {
    'nodead': NODEAD,
    'orient_find': NODEAD + [(O_OLD, O_NEW), (OV_OLD, OV_NEW)],
    'speed_find': NODEAD + [(S_OLD, S_NEW), (SV_OLD, SV_NEW)],
    'both_find': NODEAD + [(O_OLD, O_NEW), (OV_OLD, OV_NEW), (S_OLD, S_NEW), (SV_OLD, SV_NEW)],
}
