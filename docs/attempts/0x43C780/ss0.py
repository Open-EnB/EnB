HYPOTHESIS = 'ss0: today levers on the Load_Section register residue: class accessor / reference local / Elevations-first store / dead reads'
FILE = 'app/audio/sectorsound.cpp'
SYMBOL = 'SectorSoundClass::Load_INI'
ADDRESS = 0x43C780

LS = '\t\t\tLoad_Section(&ini, section_name, channel);\n'
FORMS = {
    'this_load_section': [(LS, '\t\t\tthis->Load_Section(&ini, section_name, channel);\n')],
    'ini_ptr_local_early': [(LS, '\t\t\tINIClass *pini = &ini;\n\t\t\tLoad_Section(pini, section_name, channel);\n')],
}
