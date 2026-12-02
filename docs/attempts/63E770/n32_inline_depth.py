HYPOTHESIS = 'file-end #pragma inline_depth(N) (N29 lever) puts hash_map find 0x643E60 and end()-conversion 0x6439B0 out of line as the client, with the Find_Entry layer or a plain find'
FILE = 'app/client/ui_starbase.cpp'
SYMBOL = 'StarbaseInterface::Unknown_63E770'
ADDRESS = 0x63E770

C = '// NOT EXACT: 0x63E770, functional (inline budget:'
LAYER = 'UIStarbaseUnknownD4Map::const_iterator found = Find_Entry(UnknownD4, entry->ID);'
PLAIN_IT = 'UIStarbaseUnknownD4Map::iterator found = UnknownD4.find(entry->ID);'
PLAIN_CIT = 'UIStarbaseUnknownD4Map::const_iterator found = UnknownD4.find(entry->ID);'

FORMS = {}
for d in (1, 2, 3, 4):
    p = [(C, '#pragma inline_depth(%d)\t' % d + C)]
    FORMS['layer_d%d' % d] = list(p)
    FORMS['it_d%d' % d] = p + [(LAYER, PLAIN_IT)]
    FORMS['cit_d%d' % d] = p + [(LAYER, PLAIN_CIT)]
