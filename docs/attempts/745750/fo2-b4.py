HYPOTHESIS = ('FO2 batch 4 on 0x745750 (0x70B450\'s lever: a helper\'s own body form changes its inline cost without '
              'changing its code): forms of the Unknown_Delete_Records layer\'s body and of the +0x1394 loop body')
FILE = 'app/client/sclient.cpp'
SYMBOL = ''
ADDRESS = 0x745750

LAYER = ('\tHashNodeClass<T, U> *node = list.First_Valid();	// NAME 2 builder\n'
         '\twhile (node && node->Next()) {\n'
         '\t\tHashNodeClass<T, U> *next = node->Next();	// NAME 2 builder\n'
         '\t\tT record = node->Get_Record();	// NAME 2 builder\n'
         '\t\tlist.Remove(node);\n'
         '\t\tdelete record;\n'
         '\t\tnode = next;\n'
         '\t}\n')
HM = ('\t\tAvatarClass *object = (*it).second;	// NAME 2 builder\n'
      '\t\tif (object) {\n'
      '\t\t\tobject->Remove();\n'
      '\t\t\tobject->Release_Ref();\n'
      '\t\t}\n')
HM2 = ('\t\tif ((*it).second) {\n'
       '\t\t\t(*it).second->Remove();\n'
       '\t\t\t(*it).second->Release_Ref();\n'
       '\t\t}\n\n')
HM3 = ('\t\tif ((*it).second != NULL) {\n'
       '\t\t\tAvatarClass *object = (*it).second;	// NAME 2 builder\n'
       '\t\t\tobject->Remove();\n'
       '\t\t\tobject->Release_Ref();\n'
       '\t\t}\n')
LFOR = ('\tHashNodeClass<T, U> *next;	// NAME 2 builder\n'
        '\tfor (HashNodeClass<T, U> *node = list.First_Valid(); node && (next = node->Next()) != NULL; node = next) {\n'
        '\t\tT record = node->Get_Record();	// NAME 2 builder\n'
        '\t\tlist.Remove(node);\n'
        '\t\tdelete record;\n'
        '\n\n'
        '\t}\n')
LREC = ('\tHashNodeClass<T, U> *node = list.First_Valid();	// NAME 2 builder\n'
        '\twhile (node && node->Next()) {\n'
        '\t\tHashNodeClass<T, U> *next = node->Next();	// NAME 2 builder\n'
        '\t\tlist.Remove(node);\n'
        '\t\tdelete node->Get_Record();\n'
        '\n'
        '\t\tnode = next;\n'
        '\t}\n')
LFLAG = ('\tHashNodeClass<T, U> *node = list.First_Valid();	// NAME 2 builder\n'
         '\twhile (node) {\n'
         '\t\tHashNodeClass<T, U> *next = node->Next();	// NAME 2 builder\n'
         '\t\tif (next == NULL) break; T record = node->Get_Record();	// NAME 2 builder\n'
         '\t\tlist.Remove(node);\n'
         '\t\tdelete record;\n'
         '\t\tnode = next;\n'
         '\t}\n')

FORMS = {
    'hm_direct': [(HM, HM2)],
    'hm_inner_local': [(HM, HM3)],
    'layer_for': [(LAYER, LFOR)],
    'layer_break': [(LAYER, LFLAG)],
    'layer_for_hm_direct': [(LAYER, LFOR), (HM, HM2)],
    'layer_break_hm_direct': [(LAYER, LFLAG), (HM, HM2)],
}
