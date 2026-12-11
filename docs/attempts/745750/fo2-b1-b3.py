HYPOTHESIS = ('FO2 batch 1 on 0x745750: the +0x1394 part is a call of the later-defined Unknown_74C690 (same loop and clear, '
              'the client inlines it, its nested begin / ++ / clear cut by the caller budget as the destructor\'s)')
FILE = 'app/client/sclient.cpp'
SYMBOL = ''
ADDRESS = 0x745750

OLD = ('\tUnknown_755600();\n'
       '\tstd::hash_map<unsigned, AvatarClass *>::iterator it;	// NAME 2 builder\n'
       '\tfor (it = Unknown1394.begin(); it != Unknown1394.end(); it++) {\n'
       '\t\tAvatarClass *object = (*it).second;	// NAME 2 builder\n'
       '\t\tif (object) {\n'
       '\t\t\tobject->Remove();\n'
       '\t\t\tobject->Release_Ref();\n'
       '\t\t}\n'
       '\t}\n'
       '\tUnknown1394.clear();\n'
       '\n'
       '}\n')

FORMS = {
    'call74': [(OLD, '\tUnknown_755600();\n\tUnknown_74C690();\n' + '\n' * 9 + '}\n')],
    'call74_first': [(OLD, '\tUnknown_74C690();\n\tUnknown_755600();\n' + '\n' * 9 + '}\n')],
}
HYPOTHESIS = ('FO2 batch 2 on 0x745750 (base now 65: clear inline, was 42 with clear out of line): diagnostic dead size() '
              'to locate the budget change; the for-init iterator; prefix ++it as 0x74C690; the object loop through the '
              'Unknown_Delete_Records layer on today\'s base')
FILE = 'app/client/sclient.cpp'
SYMBOL = ''
ADDRESS = 0x745750

CLR = '\tUnknown1394.clear();\n\n}\n'
DECL = ('\tstd::hash_map<unsigned, AvatarClass *>::iterator it;	// NAME 2 builder\n'
        '\tfor (it = Unknown1394.begin(); it != Unknown1394.end(); it++) {\n')
OBJ = ('\twhile (node && node->Next()) {\n'
       '\t\tHashNodeClass<ClientObjectClass *> *next = node->Next();	// NAME 2 builder\n'
       '\t\tClientObjectClass *object = node->Get_Record();	// NAME 2 builder\n'
       '\t\tObjectList.Remove(node);\n'
       '\t\tdelete object;\n'
       '\t\tnode = next;\n'
       '\t}\n')
OBJ0 = ('\tHashNodeClass<ClientObjectClass *> *node = ObjectList.First_Valid();	// NAME 2 builder\n'
        '\tCameraManager->Unknown_79B2B0(true);\n')

FORMS = {
    'diag_size1': [(CLR, '\tUnknown1394.clear();\n\tUnknown1394.size();\n}\n')],
    'diag_size2': [(CLR, '\tUnknown1394.clear();\n\tUnknown1394.size(); Unknown1394.size();\n}\n')],
    'forinit': [(DECL, '\n\tfor (std::hash_map<unsigned, AvatarClass *>::iterator it = Unknown1394.begin(); it != Unknown1394.end(); it++) {\n')],
    'prefix': [(DECL, DECL.replace('it++', '++it'))],
    'forinit_prefix': [(DECL, '\n\tfor (std::hash_map<unsigned, AvatarClass *>::iterator it = Unknown1394.begin(); it != Unknown1394.end(); ++it) {\n')],
    'objlayer': [(OBJ0 + OBJ, '\tCameraManager->Unknown_79B2B0(true);\n\tUnknown_Delete_Records(ObjectList);\n' + '\n' * 7)],
    'objlayer_first': [(OBJ0 + OBJ, '\tUnknown_Delete_Records(ObjectList);\n\tCameraManager->Unknown_79B2B0(true);\n' + '\n' * 7)],
}
HYPOTHESIS = ('FO2 batch 3 on 0x745750: loop shapes that spend less before the objects Remove (break loops, for loops, '
              'next read once), so its nested Next_Valid keeps the budget the client gives it')
FILE = 'app/client/sclient.cpp'
SYMBOL = ''
ADDRESS = 0x745750

OBJ = ('\twhile (node && node->Next()) {\n'
       '\t\tHashNodeClass<ClientObjectClass *> *next = node->Next();	// NAME 2 builder\n'
       '\t\tClientObjectClass *object = node->Get_Record();	// NAME 2 builder\n'
       '\t\tObjectList.Remove(node);\n'
       '\t\tdelete object;\n'
       '\t\tnode = next;\n'
       '\t}\n')
EFF = ('\twhile (enode && enode->Next()) {\n'
       '\t\tHashNodeClass<EffectClass *> *next = enode->Next();	// NAME 2 builder\n'
       '\t\tEffectClass *effect = enode->Get_Record();	// NAME 2 builder\n'
       '\t\tEffectList.Remove(enode);\n'
       '\t\tUnknown_6E6A90(effect);\n'
       '\t\tenode = next;\n'
       '\t}\n')

def brk(o):
    return (o.replace('while (node && node->Next()) {', 'while (node) {')
             .replace('*next = node->Next();	// NAME 2 builder\n', '*next = node->Next();	// NAME 2 builder\n\t\tif (!next) break;')
             .replace('while (enode && enode->Next()) {', 'while (enode) {')
             .replace('*next = enode->Next();	// NAME 2 builder\n', '*next = enode->Next();	// NAME 2 builder\n\t\tif (!next) break;'))

def rec_first(o):
    # the record read before next
    lines = o.split('\n')
    lines[1], lines[2] = lines[2], lines[1]
    return '\n'.join(lines)

def forloop(o, n, t):
    return (o.replace('while (%s && %s->Next()) {' % (n, n),
                      'for (HashNodeClass<%s *> *next; %s && (next = %s->Next()) != NULL; %s = next) {' % (t, n, n, n))
             .replace('\t\tHashNodeClass<%s *> *next = %s->Next();	// NAME 2 builder\n' % (t, n), '\n')
             .replace('\t\t%s = next;\n' % n, '\n'))

FORMS = {
    'brk_obj': [(OBJ, brk(OBJ))],
    'brk_both': [(OBJ, brk(OBJ)), (EFF, brk(EFF))],
    'brk_eff': [(EFF, brk(EFF))],
    'rec_first_obj': [(OBJ, rec_first(OBJ))],
    'rec_first_both': [(OBJ, rec_first(OBJ)), (EFF, rec_first(EFF))],
    'for_obj': [(OBJ, forloop(OBJ, 'node', 'ClientObjectClass'))],
    'for_both': [(OBJ, forloop(OBJ, 'node', 'ClientObjectClass')), (EFF, forloop(EFF, 'enode', 'EffectClass'))],
}
