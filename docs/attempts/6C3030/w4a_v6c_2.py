HYPOTHESIS = 'night 2026-11-28 lever 5 (a one-line layer before dead reads): Strings.erase(it) through a file-static one-line layer, then k dead size() / empty() reads inside the layer after the erase or after its call, to cut the deepest nested ~pair (the second _M_delete_node site) and not the whole erase'
FILE = 'app/client/fontdatabase.cpp'
SYMBOL = ''
ADDRESS = 0x6C3030

PRE_OLD = "\n\n// NOT EXACT: inline-budget, one row: at the inlined erase"
ERASE = "\t\t\tStrings.erase(it);\n"
MAP = 'std::hash_map<std::string, StringInfo *>'


def layer(inner):
    return ('static inline void Erase_String(' + MAP + ' &strings, ' + MAP + '::iterator it) { strings.erase(it); ' + inner + '}')


def layer_ref(inner):
    return ('static inline void Erase_String(' + MAP + ' &strings, ' + MAP + '::iterator &it) { strings.erase(it); ' + inner + '}')


def form(lay, after=''):
    return [(PRE_OLD, "\n" + lay + "\n// NOT EXACT: inline-budget, one row: at the inlined erase"),
            (ERASE, "\t\t\tErase_String(Strings, it);" + after + "\n")]


FORMS = {'l0': form(layer('')), 'r0': form(layer_ref(''))}
for k in (1, 2, 3, 4):
    FORMS['ls%d' % k] = form(layer('strings.size(); ' * k))
    FORMS['le%d' % k] = form(layer('strings.empty(); ' * k))
    FORMS['as%d' % k] = form(layer(''), ' ' + 'Strings.size(); ' * k)
