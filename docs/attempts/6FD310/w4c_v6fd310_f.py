HYPOTHESIS = ('0x6FD310 f (on e ifn_sw: 30 rows, only the three finds: the client places the Cast-success path, the mark test and mov ebp, eax, below the loop, '
              'the assert falling straight into xor ebp, ebp): find tails with the success return first / in an else, times the caller mark-test forms')
FILE = 'app/client/co.cpp'
SYMBOL = 'ClientObjectClass::Unknown_6FD310'
ADDRESS = 0x6FD310

exec(open('docs/attempts/6FD310/w4c_v6fd310_e.py').read().split('\nFORMS = {\n')[0].split("ADDRESS = 0x6FD310", 1)[1])

TAILS.update({
    't1': 'if (t) return(t); G_ASSERT(t); return(NULL);',
    't2': 'if (!t) { G_ASSERT(t); return(NULL); } else return(t);',
    't6': 'if (t) {} else { G_ASSERT(t); return(NULL); } return(t);',
    't7': 'if (!t) G_ASSERT(t); if (!t) return(NULL); return(t);',
})
def pool2(mk):
    f = ('AuxDataName name(field); %s *t = W4c_Find<%s >((DeltaContainer *)o->AuxData, name); ' % (AT, AT)) + mk
    return ('static inline void W4c_Pool(ClientObjectClass *o, const char *field, %s *&array, bool *changed, int count) '
            '{ %sarray = t; if (t) { for (int i = 0; i < count; i++) changed[i] = t->Children[i]->Unknown70 > 1; } else { memset(changed, 0, count); } }' % (AT, f))
MK = {
    'cur': ('if (t && t->Unknown70 <= 1) t = NULL; ', '\t\tif (t && t->Unknown70 <= 1) t = NULL;\n'),
    'tern': ('t = (t && t->Unknown70 > 1) ? t : NULL; ', '\t\tt = (t && t->Unknown70 > 1) ? t : NULL;\n'),
    'or': ('if (!t || t->Unknown70 <= 1) t = NULL; ', '\t\tif (!t || t->Unknown70 <= 1) t = NULL;\n'),
}
FORMS = {}
for tk in ('t1', 't2', 't6', 't7'):
    for mk, (pm, bm) in MK.items():
        if tk != 't1' and mk != 'cur':
            continue
        FORMS[tk + '_' + mk] = [(CMT, find(tk) + pool2(pm) + '\t' + CMT), (OLD, NEW), (BF, BN.replace('\t\tif (t && t->Unknown70 <= 1) t = NULL;\n', bm)), SW]
