HYPOTHESIS = ('N29 batch 1 on 0x7AD090 (inline-budget: the client inlines name\'s ~RefCountPtr, the last site): the name '
              'copied through an inline getter returning RefCountPtr by value (lever i: one more layer, its own budget), '
              'by const reference, and B34\'s "one statement with several pure inline reads" (net spend below a step)')
FILE = 'app/client/galaxy_map_render.cpp'
SYMBOL = ''
ADDRESS = 0x7AD090

H = 'app/client/galaxy_map_render.h'
MEM = '\tRefCountPtr<FontSys> Name;\t'
GETV = '\tRefCountPtr<FontSys> Get_Name() { return(Name); } RefCountPtr<FontSys> Name;\t'
GETR = '\tconst RefCountPtr<FontSys> &Get_Name() { return(Name); } RefCountPtr<FontSys> Name;\t'
USE = ('\tRefCountPtr<FontSys> name = To->Name;\n', '\tRefCountPtr<FontSys> name = To->Get_Name();\n')
PEEK = ('\tPeek_RObj(); GalaxyMapLineRObj *line = (GalaxyMapLineRObj *)Line.Peek();\n',)
RET = ('\t\tname->Unknown_6CE7D0(2);\n\t}\n\treturn(angle);\n',)

FORMS = {
    'getv': [(H, MEM, GETV), (FILE, USE[0], USE[1])],
    'getr': [(H, MEM, GETR), (FILE, USE[0], USE[1])],
    'ctor_paren': [(FILE, USE[0], '\tRefCountPtr<FontSys> name(To->Name);\n')],
    'peek2': [(FILE, PEEK[0], '\tPeek_RObj(); GalaxyMapLineRObj *line = (GalaxyMapLineRObj *)Line.Peek(); (void)(Line.Peek() && From.Peek());\n')],
    'endpeek': [(FILE, RET[0], '\t\tname->Unknown_6CE7D0(2);\n\t}\n\t(void)(name.Peek() && Line.Peek()); return(angle);\n')],
    'endpeek1': [(FILE, RET[0], '\t\tname->Unknown_6CE7D0(2);\n\t}\n\tname.Peek(); return(angle);\n')],
}
