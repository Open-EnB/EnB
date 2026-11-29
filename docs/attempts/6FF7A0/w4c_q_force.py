HYPOTHESIS = ('0x6FF7A0 (night 2026-11-28 lever 5): the q form (name ternary inside the pick: both targets right, fifth slot) with the pick __forceinline, '
              'plus dead root-NULL finds (D272) and Title / Rank scope variants: does the forced inline give the inlined locals the base slot packing')
FILE = 'app/client/co.cpp'
SYMBOL = 'ClientObjectClass::Unknown_6FF7A0'
ADDRESS = 0x6FF7A0

src = open('app/client/co.cpp', encoding='utf-8').read()
SEL_START = 'static inline DeltaString *Unknown_Name_Sel(ClientObjectClass *o) {'
i = src.index(SEL_START)
j = src.index('\t// NAME 1: neutral (D10)', i)
SEL = src[i:j]
R = '(DeltaContainer *)o->AuxData'
VF = lambda v: 'Unknown_Valid_F(%s, %s)' % (R, v)
A = '{ AuxDataName n1("Name"); t = %s; if (!t) { AuxDataName o1("Owner"); t = %s; } }' % (VF('n1'), VF('o1'))
B = '{ AuxDataName o2("Owner"); t = %s; if (!t) { AuxDataName n2("Name"); t = %s; } }' % (VF('o2'), VF('n2'))
PICK = 'switch (o->Type) { default: %s break; case 1: %s break; }' % (A, B)
def H(kw, ret):
    return 'static %s const char *Unknown_Name_Sel2(ClientObjectClass *o) { DeltaString *t; %s %s }' % (kw, PICK, ret)
OLD_HEAD = '\tDeltaString *t = Unknown_Name_Sel(this);\n\tconst char *name = t ? t->String : "Unknown";\n'
NEW_HEAD = '\tconst char *name = Unknown_Name_Sel2(this);\n\tDeltaString *t;\n'
TAIL = '\t\t\t\ttext = name;\n\t\t\t}\n\t\t}\n\t}\n\n'
TI_C = '\t\tconst char *title; { AuxDataName ti("Title"); t = Unknown_Find_Valid<DeltaString>((DeltaContainer *)AuxData, ti); title = t ? t->String : ""; }\n'
TI_O = '\t\tAuxDataName ti("Title"); t = Unknown_Find_Valid<DeltaString>((DeltaContainer *)AuxData, ti); const char *title = t ? t->String : "";\n'
for s in (OLD_HEAD, TAIL, TI_C):
    assert src.count(s) == 1
D = 'Unknown_Find_Field<DeltaString>(NULL, *(AuxDataName *)this); '
Q = 'return(t ? t->String : "Unknown");'
I = 'if (t) return(t->String); return("Unknown");'
FORMS = {}
for kw in ('__forceinline',):
    for rn, r in (('q', Q), ('i', I)):
        for n in (0, 1, 2, 3):
            FORMS['f%s%d' % (rn, n)] = [(SEL, SEL + ' ' + H(kw, r)), (OLD_HEAD, NEW_HEAD), (TAIL, '\t\t\t\ttext = name;\n\t\t\t}\n\t\t}\n\t}\n\t' + D * n + '\n')]
        FORMS['f%s_to' % rn] = [(SEL, SEL + ' ' + H(kw, r)), (OLD_HEAD, NEW_HEAD), (TI_C, TI_O)]
for n in (1, 2, 3):
    FORMS['iq%d' % n] = [(SEL, SEL + ' ' + H('inline', Q)), (OLD_HEAD, NEW_HEAD), (TAIL, '\t\t\t\ttext = name;\n\t\t\t}\n\t\t}\n\t}\n\t' + D * n + '\n')]
