HYPOTHESIS = ('N37 r3 (0x57D6C0): a probe, not a source to keep: a set / changed picker template with a constant flag (auxdata.h\'s open lead for '
              'Unknown_Get_Set_Field\'s missing level) keeps Find<bool> two template levels down and adds the cost after site 1')
FILE = 'app/client/ui_cpit.cpp'
SYMBOL = 'Get_Lock_States'
ADDRESS = 0x57D6C0
DEAD = ' ((DeltaContainer *)avatar->AuxData)->Items.size();\t// device (D302)'
NODEAD = [(DEAD, '\t// (was device D302)')]
ANCHOR = '\n\n\n\n\n// 0x57D6C0 (also the view'
PA = ('template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool all) { const C *t = Find<C>(root, name); '
      'if (t && (all ? t->Is_Valid() : t->Is_Changed())) return(t); return(NULL); }')
PB = ('template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool all) { '
      'if (all) return(Find_Valid<C>(root, name)); return(Find_Changed<C>(root, name)); }')
PC = ('template<class C> inline const C *Find_Field(AuxDataClass *root, const AuxDataName &name, bool all) { const C *t = Find<C>(root, name); '
      'if (t && t->Is_Valid()) { if (all || t->Is_Changed()) return(t); } return(NULL); }')
O = ('Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockOrient")', 'Find_Field<DeltaTemplate<bool> >(avatar->AuxData, "LockOrient", true)')
S = ('Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "LockSpeed")', 'Find_Field<DeltaTemplate<bool> >(avatar->AuxData, "LockSpeed", true)')
FORMS = {}
for p, body in (('a', PA), ('b', PB), ('c', PC)):
    tmpl = [(ANCHOR, '\n' + body + '\n\n\n\n// 0x57D6C0 (also the view')]
    FORMS['%s_orient' % p] = NODEAD + tmpl + [O]
    FORMS['%s_speed' % p] = NODEAD + tmpl + [S]
    FORMS['%s_both' % p] = NODEAD + tmpl + [O, S]
