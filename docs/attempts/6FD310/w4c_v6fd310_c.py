HYPOTHESIS = ('0x6FD310 c (on f1, the pool helper: 59 rows): the client threads the Cast-failure path past the assert straight to the NULL exit (no t = 0 materialised before '
              'G_Assert_Report, no retest after), ours keeps t in a register and retests: Unknown_Find_Field returning a NULL constant after the assert '
              '(diagnostic: a co.cpp-local copy of the find, its assert pushes co.cpp, masked as REL)')
FILE = 'app/client/co.cpp'
SYMBOL = 'ClientObjectClass::Unknown_6FD310'
ADDRESS = 0x6FD310

src = open('app/client/co.cpp', encoding='utf-8').read()
AT = 'DeltaArrayClass<ProjectedDecalClass>'
CMT = '// 0x6FD310 (the damage decals: the DamageSpot / DamageLine / DamageBlotch items that changed, one decal pool each)\n'
assert src.count(CMT) == 1

TAILS = {
    'cur': 'G_ASSERT(t); return(t);',
    'ifn': 'G_ASSERT(t); if (!t) return(NULL); return(t);',
    'tern': 'G_ASSERT(t); return(t ? t : NULL);',
    'ift': 'G_ASSERT(t); if (t) return(t); return(NULL);',
    'blk': 'if (!t) { G_ASSERT(t); return(NULL); } return(t);',
}
def find(k):
    return ('template<class C> static inline C *W4c_Find(DeltaContainer *root, const AuxDataName &name) { if (!root) return(NULL); LookupClass *lookup = root->Get_Lookup(); '
            'DeltaClass *d = lookup->Find(name); if (!d) return(NULL); C *t = UnknownRTTIClass<C>::Cast(d); %s } ' % TAILS[k])
def pool():
    f = ('AuxDataName name(field); %s *t = W4c_Find<%s >((DeltaContainer *)o->AuxData, name); if (t && t->Unknown70 <= 1) t = NULL; ' % (AT, AT))
    return ('static inline void W4c_Pool(ClientObjectClass *o, const char *field, %s *&array, bool *changed, int count) '
            '{ %sarray = t; if (t) { for (int i = 0; i < count; i++) changed[i] = t->Children[i]->Unknown70 > 1; } else { memset(changed, 0, count); } }' % (AT, f))

S0 = '\t{\n\t\tAuxDataName name("DamageSpot");\n'
S2 = '\t{\n\t\tAuxDataName name("DamageBlotch");\n'
a, m = src.index(S0), src.index(S2)
OLD = src[a:m]
n = OLD.count('\n')
NEW = '\tW4c_Pool(this, "DamageSpot", arrays[0], spot_changed, 15);\n\tW4c_Pool(this, "DamageLine", arrays[1], line_changed, 10);\n'
NEW += '\n' * (n - NEW.count('\n'))
BF = '\t\tDeltaArrayClass<ProjectedDecalClass> *t = Unknown_Find_Field<DeltaArrayClass<ProjectedDecalClass> >((DeltaContainer *)AuxData, name);\n\t\tif (t && t->Unknown70 <= 1) t = NULL;\n\t\tarrays[2] = t;\n'
assert src.count(BF) == 1
BN = BF.replace('Unknown_Find_Field<', 'W4c_Find<')

FORMS = {}
for k in TAILS:
    FORMS[k] = [(CMT, find(k) + pool() + '\t' + CMT), (OLD, NEW), (BF, BN)]
