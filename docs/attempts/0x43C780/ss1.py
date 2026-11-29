HYPOTHESIS = 'ss1: the client reloads this into ecx at the if-body start: a second (dead) use of this in the block, a T *const & self slot reference, an argument local at its first site'
FILE = 'app/audio/sectorsound.cpp'
SYMBOL = 'SectorSoundClass::Load_INI'
ADDRESS = 0x43C780

LS = '\t\t\tLoad_Section(&ini, section_name, channel);\n'
FORMS = {
    'dead_size_before': [(LS, '\t\t\tElevations.size();\n' + LS)],
    'dead_sector_before': [(LS, '\t\t\t(void)Sector;\n' + LS)],
    'dead_curelev_before': [(LS, '\t\t\t(void)(CurrentElevation + 1);\n' + LS)],
    'self_cref': [(LS, '\t\t\tSectorSoundClass *const &self = this;\n\t\t\tself->Load_Section(&ini, section_name, channel);\n')],
    'self_cref_top': [('\tCurrentElevation = -1;\n', '\tSectorSoundClass *const &self = this;\n\tCurrentElevation = -1;\n'),
                      (LS, '\t\t\tself->Load_Section(&ini, section_name, channel);\n')],
    'ch_local': [(LS, '\t\t\tint ch = channel;\n\t\t\tLoad_Section(&ini, section_name, ch);\n')],
    'dead_size_after': [(LS, LS + '\t\t\tElevations.size();\n')],
    'dead_maxsize_before': [(LS, '\t\t\tElevations.max_size();\n' + LS)],
}
