HYPOTHESIS = '0x7EDCB0 frame 0x53C vs 0x534 (every array slot 8 off): the client has entry_section at [esp+0x4C] and entry at [esp+0x144], 0xF8 apart, so one array is 248 bytes, not 256 (frame lever: array size)'
FILE = 'app/client/mv3dsnd.cpp'
SYMBOL = 'Movie3DSoundClass::Movie3DSoundClass'
ADDRESS = 0x7EDCB0

ES = '\t\tchar entry_section[256];\n'
BO = '\t\tchar bone[256];\n'
AN = '\t\tchar anims[256];\n'
KE = '\t\t\tchar key[256];\n'
EN = '\t\tchar entry[256];\n'

FORMS = {
    'es248': [(ES, '\t\tchar entry_section[248];\n')],
    'es250': [(ES, '\t\tchar entry_section[250];\n')],
    'es244': [(ES, '\t\tchar entry_section[244];\n')],
    'bo248': [(BO, '\t\tchar bone[248];\n')],
    'an248': [(AN, '\t\tchar anims[248];\n')],
    'ke248': [(KE, '\t\t\tchar key[248];\n')],
    'en248': [(EN, '\t\tchar entry[248];\n')],
}
