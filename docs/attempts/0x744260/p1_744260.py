HYPOTHESIS = ('N25 p1 (0x744260): the client repeats one test, node && node->Next(), in all three list walks (objects, effects, '
              'third list). Lever 4 (0x7B63C0: a thrice-repeated test as one by-value inline helper turned a callee-saved '
              'choice): the test as one inline helper taking the node by value, with the effect loop in the shape form '
              '(the client\'s back edge; this / &EffectList swapped without a lever). Lever 2 (0x7BCA70): the test in a bool local.')
FILE = 'app/client/sclient.cpp'
SYMBOL = 'SpaceClientClass::Process_AI'
ADDRESS = 0x744260
ANCH = '// 0x744260 (after 0x744240, the client\'s order: no assert line moves; no asserts of its own)\n'
H_TMPL = ('template<class T, class U> inline bool Unknown_Has_Next(HashNodeClass<T, U> *node) { return(node && node->Next()); }\n')
H_TMPL_NE = ('template<class T, class U> inline bool Unknown_Has_Next(HashNodeClass<T, U> *node) { return(node != NULL && node->Next() != NULL); }\n')
H_GEN = ('static inline bool Unknown_Has_Next(GenericNode *node) { return(node && node->Next()); }\n')
OBJ = '\twhile (node && node->Next()) {\n'
RLOOP = '\twhile (rnode && rnode->Next()) {\n'
EOLD = ('\tif (enode) {\n'
        '\t\twhile ((next = enode->Next()) != NULL) {\n'
        '\t\t\tEffectClass *effect = enode->Get_Record();\t// NAME 2 builder\n'
        '\t\t\tif (!effect->Unknown_6E6AD0()) {\n'
        '\t\t\t\tEffectList.Remove(enode);\n'
        '\t\t\t\tUnknown_6E6A90(effect);\n'
        '\t\t\t}\n'
        '\t\t\tenode = next;\n'
        '\t\t}\n'
        '\t}\n')
def shape(test):
    return ('\t{\n'
            '\t\twhile (' + test + ') {\n'
            '\t\t\tnext = enode->Next();\n'
            '\t\t\tEffectClass *effect = enode->Get_Record();\t// NAME 2 builder\n'
            '\t\t\tif (!effect->Unknown_6E6AD0()) {\n'
            '\t\t\t\tEffectList.Remove(enode);\n'
            '\t\t\t\tUnknown_6E6A90(effect);\n'
            '\t\t\t}\n'
            '\t\t\tenode = next;\n'
            '\t\t}\n'
            '\t}\n')
HT = 'Unknown_Has_Next(enode)'
def all3(h, eff=True, obj=True, third=True):
    f = [(ANCH, ANCH + h)]
    if obj:
        f.append((OBJ, '\twhile (Unknown_Has_Next(node)) {\n'))
    if third:
        f.append((RLOOP, '\twhile (Unknown_Has_Next(rnode)) {\n'))
    f.append((EOLD, shape(HT) if eff else EOLD))
    return f
BOOLF = ('\tfor (;;) {\n'
         '\t\tbool live = enode && enode->Next();\t// NAME 2 builder\n'
         '\t\tif (!live) break;\n'
         '\t\tnext = enode->Next();\n'
         '\t\tEffectClass *effect = enode->Get_Record();\t// NAME 2 builder\n'
         '\t\tif (!effect->Unknown_6E6AD0()) {\n'
         '\t\t\tEffectList.Remove(enode);\n'
         '\t\t\tUnknown_6E6A90(effect);\n'
         '\t\t}\n'
         '\t\tenode = next;\n'
         '\t}\n')
FORMS = {
    'shape_ctl': [(EOLD, shape('enode && enode->Next()'))],
    'h_all3': all3(H_TMPL),
    'h_all3_ne': all3(H_TMPL_NE),
    'h_gen_all3': all3(H_GEN),
    'h_eff_only': all3(H_TMPL, obj=False, third=False),
    'h_eff_third': all3(H_TMPL, obj=False),
    'h_obj_third_keep_eff': [(ANCH, ANCH + H_TMPL), (OBJ, '\twhile (Unknown_Has_Next(node)) {\n'), (RLOOP, '\twhile (Unknown_Has_Next(rnode)) {\n')],
    'h_all3_nodead': all3(H_TMPL) + [('WWPROFILE("SClient::Process_AI"); InfluenceList.First_Valid();', 'WWPROFILE("SClient::Process_AI");')],
    'bool_live': [(EOLD, BOOLF)],
}
