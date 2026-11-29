HYPOTHESIS = ('0x6FF7A0 (night 2026-11-28 lever 7 / 11): the name ternary inside the pick threads both jump targets (g4_q0, 0 targets) but adds a fifth AuxDataName slot '
              '(n2 no longer shares with Title / Rank, n1 / n2 swapped): vary the pick shape (case order, if/else, a result local) and the Title / Rank scopes to get the slots back')
FILE = 'app/client/co.cpp'
SYMBOL = 'ClientObjectClass::Unknown_6FF7A0'
ADDRESS = 0x6FF7A0

src = open('app/client/co.cpp', encoding='utf-8').read()
SEL_START = 'static inline DeltaString *Unknown_Name_Sel(ClientObjectClass *o) {'
i = src.index(SEL_START)
j = src.index('\t// NAME 1: neutral (D10)', i)
SEL = src[i:j]
assert src.count(SEL) == 1

R = '(DeltaContainer *)o->AuxData'
def VF(v):
    return 'Unknown_Valid_F(%s, %s)' % (R, v)
A = '{ AuxDataName n1("Name"); t = %s; if (!t) { AuxDataName o1("Owner"); t = %s; } }' % (VF('n1'), VF('o1'))
B = '{ AuxDataName o2("Owner"); t = %s; if (!t) { AuxDataName n2("Name"); t = %s; } }' % (VF('o2'), VF('n2'))

def helper(shape, ret):
    if shape == 'sd':
        pick = 'switch (o->Type) { default: %s break; case 1: %s break; }' % (A, B)
    elif shape == 'sc':
        pick = 'switch (o->Type) { case 1: %s break; default: %s break; }' % (B, A)
    elif shape == 'if':
        pick = 'if (o->Type != 1) %s else %s' % (A, B)
    else:
        pick = 'if (o->Type == 1) %s else %s' % (B, A)
    if ret == 'q':
        r = 'return(t ? t->String : "Unknown");'
    elif ret == 'r':
        r = 'const char *r = t ? t->String : "Unknown"; return(r);'
    else:
        r = 'const char *r; if (t) r = t->String; else r = "Unknown"; return(r);'
    return 'static inline const char *Unknown_Name_Sel2(ClientObjectClass *o) { DeltaString *t; %s %s }' % (pick, r)

OLD_HEAD = '\tDeltaString *t = Unknown_Name_Sel(this);\n\tconst char *name = t ? t->String : "Unknown";\n'
NEW_HEAD = '\tconst char *name = Unknown_Name_Sel2(this);\n\tDeltaString *t;\n'
TI_C = '\t\tconst char *title; { AuxDataName ti("Title"); t = Unknown_Find_Valid<DeltaString>((DeltaContainer *)AuxData, ti); title = t ? t->String : ""; }\n'
TI_O = '\t\tAuxDataName ti("Title"); t = Unknown_Find_Valid<DeltaString>((DeltaContainer *)AuxData, ti); const char *title = t ? t->String : "";\n'
RA_C = '\t\t\tconst char *rank; { AuxDataName ra("Rank"); t = Unknown_Find_Valid<DeltaString>((DeltaContainer *)AuxData, ra); rank = t ? t->String : ""; }\n'
RA_O = '\t\t\tAuxDataName ra("Rank"); t = Unknown_Find_Valid<DeltaString>((DeltaContainer *)AuxData, ra); const char *rank = t ? t->String : "";\n'
for s in (OLD_HEAD, TI_C, RA_C):
    assert src.count(s) == 1, s

FORMS = {}
for shape in ('sd', 'sc', 'if', 'ie'):
    for ret in ('q', 'r', 'v'):
        for sc in ('cc', 'oc', 'co', 'oo'):
            if sc != 'cc' and not (shape == 'sd' and ret == 'q'):
                continue
            h = [(SEL, SEL + ' ' + helper(shape, ret)), (OLD_HEAD, NEW_HEAD)]
            if sc[0] == 'o':
                h.append((TI_C, TI_O))
            if sc[1] == 'o':
                h.append((RA_C, RA_O))
            FORMS['%s_%s_%s' % (shape, ret, sc)] = h
