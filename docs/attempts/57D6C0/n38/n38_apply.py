# N38: one find-with-default level over the set find at 0x5D0A50, 0x547FD0, 0x57D6C0 (replaces Unknown_Get_Set_Field and 0x57D6C0's dead read)
import sys, io
W = sys.argv[1]
def edit(path, pairs):
    p = W + '/' + path
    s = io.open(p, encoding='latin-1', newline='').read()
    for a, b in pairs:
        assert s.count(a) == 1, (path, a[:60], s.count(a))
        s = s.replace(a, b)
    io.open(p, 'w', encoding='latin-1', newline='').write(s)
h = io.open(W + '/app/shared/auxdata/auxdata.h', encoding='latin-1', newline='').read()
nl = '\r\n' if '\r\n' in h else '\n'
i = h.index('// One more inline level over the set find, the name built by the caller')
j = h.index('#endif //__AUXDATA_H')
new = nl.join([
 '// The set field under root, else def (NULL by default): the set find one inline level up, the name built by the caller (the literal at the call).',
 '// NAME 2: client.exe shows this level only through the inline count (no out-of-line copy, so no thunk slot to test a name on: every caller of the',
 '// out-of-line Find / Find_Valid / Find_Changed copies is a plain function). At ui_pda_cargo 0x5D0A50 (Money) and ui_attrb 0x547FD0 (XPDebt), two of',
 '// the three Update_*(bool all) functions, the set find sits one level deeper than the changed find beside it (direct: res 37 / 49; the third, ui_attrb',
 '// 0x547C20, takes the set find direct), and at ui_cpit 0x57D6C0 the LockSpeed cast lies one level down (direct: res 17) while Get_Lock_States stays',
 '// out of Process_Input 0x5806E0 only with the level\'s third parameter (the level without it: 0x5806E0 lost). N38 2026-12-06 measured 30 picker forms',
 '// (set / changed by a flag, inline or not; none holds the three) and the pass-throughs: this one holds all three, with each Update\'s early return',
 '// after its if / else (0x547FD0 now as 0x5D0A50 and 0x547C20). A device (D302) until client evidence names the level: inline-helper, holds 0x5D0A50',
 '// 0x547FD0 0x57D6C0 0x5806E0; in place of Unknown_Get_Set_Field and 0x57D6C0\'s dead read.',
 'template<class C> inline const C *Find_Valid_Or_Default(AuxDataClass *root, const AuxDataName &name, const C *def = NULL)	// device (D302): inline-helper, holds 0x5D0A50 0x547FD0 0x57D6C0 0x5806E0 (N38: one level over the set find with a third parameter; client.exe shows the level only through the count)	// NAME 2 builder [root 2, name 2, def 2]: the set field or the default',
 '{',
 '	const C *t = Find_Valid<C>(root, name);	// NAME 1 neutral: a filler name',
 '	return(t ? t : def);',
 '}',
 '', ''])
h = h[:i] + new + h[j:]
h = h.replace('Unknown_Get_Set_Field at the end is a marked device (D302), not the client\'s as far as known.', 'Find_Valid_Or_Default at the end is a marked device (D302), not the client\'s as far as known.')
io.open(W + '/app/shared/auxdata/auxdata.h', 'w', encoding='latin-1', newline='').write(h)
edit('app/client/ui_pda_cargo.cpp', [('Unknown_Get_Set_Field<DeltaMoney>(aux, "Money")', 'Find_Valid_Or_Default<DeltaMoney>(aux, "Money")')])
edit('app/client/ui_attrb.cpp', [
 ('Unknown_Get_Set_Field<DeltaTemplate<int> >(aux, "XPDebt")', 'Find_Valid_Or_Default<DeltaTemplate<int> >(aux, "XPDebt")'),
 ('\t\tdebt = Find_Changed<DeltaTemplate<int> >(aux, "XPDebt");' + nl + '\t\tif (!debt) return;' + nl + '\t}' + nl,
  '\t\tdebt = Find_Changed<DeltaTemplate<int> >(aux, "XPDebt");' + nl + '\t}' + nl + '\tif (!all && !debt) return;' + nl),
 ("finds its valid field through auxdata.h's marked level over the set find (a device: Unknown_Get_Set_Field); 0x547C20 takes the set find direct, its early return after the if / else as ui_pda_cargo 0x5D0A50's",
  "finds its valid field through auxdata.h's marked level over the set find (a device: Find_Valid_Or_Default), its early return after the if / else (N38); 0x547C20 takes the set find direct, its early return after the if / else as ui_pda_cargo 0x5D0A50's"),
])
c = io.open(W + '/app/client/ui_cpit.cpp', encoding='latin-1', newline='').read()
k = c.index(' ((DeltaContainer *)avatar->AuxData)->Items.size();\t// device (D302)')
e = c.index(nl, k)
c = c[:k] + '\t// (N38 2026-12-06: both finds through auxdata.h\'s Find_Valid_Or_Default, the marked level that also holds ui_pda_cargo 0x5D0A50 and ui_attrb 0x547FD0: it replaces this line\'s dead Items.size() read; the client reaches Find<bool> through a template level (N37: safe_cast<bool> 0x584FF0 after the ctype guard, 0x585090 numbering bool with float / int), and its third parameter keeps this function out of Process_Input 0x5806E0)' + c[e:]
for nm in ('LockSpeed', 'LockOrient'):
    a = 'Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "%s")' % nm
    assert c.count(a) == 1
    c = c.replace(a, 'Find_Valid_Or_Default<DeltaTemplate<bool> >(avatar->AuxData, "%s")' % nm)
io.open(W + '/app/client/ui_cpit.cpp', 'w', encoding='latin-1', newline='').write(c)
print('ok')
