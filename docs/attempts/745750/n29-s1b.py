HYPOTHESIS = ('N29 batch 1 (rest, anchors fixed) on 0x745750: the hash_map iterator declared in the for-init (lever i), '
              'it->second, a cached end compare with prefix ++')
FILE = 'app/client/sclient.cpp'
SYMBOL = ''
ADDRESS = 0x745750

PRE = '\tUnknown_755600();\n'
FOR = (PRE + '\tstd::hash_map<unsigned, AvatarClass *>::iterator it;\n'
       '\tfor (it = Unknown1394.begin(); it != Unknown1394.end(); it++) {\n'
       '\t\tAvatarClass *object = (*it).second;\n')

FORMS = {
    'for_init': [(FOR, PRE + '\n\tfor (std::hash_map<unsigned, AvatarClass *>::iterator it = Unknown1394.begin(); it != Unknown1394.end(); it++) {\n'
                       '\t\tAvatarClass *object = (*it).second;\n')],
    'arrow': [(FOR, FOR.replace('(*it).second', 'it->second'))],
    'for_init_arrow': [(FOR, PRE + '\n\tfor (std::hash_map<unsigned, AvatarClass *>::iterator it = Unknown1394.begin(); it != Unknown1394.end(); it++) {\n'
                             '\t\tAvatarClass *object = it->second;\n')],
    'not_eq': [(FOR, FOR.replace('it != Unknown1394.end()', '!(it == Unknown1394.end())'))],
}
