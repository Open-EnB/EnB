HYPOTHESIS = ('N37 r4 (0x57D6C0): the picker probe (r3) is exact only at site 1: the missing cost sits at the LockSpeed site. Real forms that add a '
              'conditional there: the bool value normalised (? true : false, != false, == true, !!), a value local, Get_Value() != 0')
FILE = 'app/client/ui_cpit.cpp'
SYMBOL = 'Get_Lock_States'
ADDRESS = 0x57D6C0
DEAD = ' ((DeltaContainer *)avatar->AuxData)->Items.size();\t// device (D302)'
NODEAD = [(DEAD, '\t// (was device D302)')]
SV = 'if (t) *lock_speed = t->Get_Value();'
OV = 'if (t) *lock_orient = t->Get_Value();'
ALT = {
    'tern': 'if (t) *lock_speed = t->Get_Value() ? true : false;',
    'nefalse': 'if (t) *lock_speed = (t->Get_Value() != false);',
    'eqtrue': 'if (t) *lock_speed = (t->Get_Value() == true);',
    'notnot': 'if (t) *lock_speed = !!t->Get_Value();',
    'ne0': 'if (t) *lock_speed = (t->Get_Value() != 0);',
    'ifelse': 'if (t) { if (t->Get_Value()) *lock_speed = true; else *lock_speed = false; }',
    'local': 'if (t) { bool value = t->Get_Value(); *lock_speed = value; }',
}
FORMS = {}
for k, v in ALT.items():
    FORMS['s_' + k] = NODEAD + [(SV, v)]
    FORMS['b_' + k] = NODEAD + [(SV, v), (OV, v.replace('lock_speed', 'lock_orient'))]
