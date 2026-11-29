HYPOTHESIS = 'ss2: a minimal one-line layer around Load_Section alone (file-static by pointer / inline member / const this alias) binds this before the pushes'
FILE = 'app/audio/sectorsound.cpp'
SYMBOL = 'SectorSoundClass::Load_INI'
ADDRESS = 0x43C780

LS = '\t\t\tLoad_Section(&ini, section_name, channel);\n'
HDR = '#include "..\\..\\wwlib\\inisup.h"\n'
FORMS = {
    'static_ptr_layer': [(HDR, HDR + 'static inline void Load_Section_Of(SectorSoundClass *sound, INIClass *ini, const char *name, int channel) { sound->Load_Section(ini, name, channel); }\n'),
                         (LS, '\t\t\tLoad_Section_Of(this, &ini, section_name, channel);\n')],
    'static_ptr_layer_ini_first': [(HDR, HDR + 'static inline void Load_Section_Of(INIClass *ini, SectorSoundClass *sound, const char *name, int channel) { sound->Load_Section(ini, name, channel); }\n'),
                         (LS, '\t\t\tLoad_Section_Of(&ini, this, section_name, channel);\n')],
    'static_ref_layer': [(HDR, HDR + 'static inline void Load_Section_Of(SectorSoundClass &sound, INIClass &ini, const char *name, int channel) { sound.Load_Section(&ini, name, channel); }\n'),
                         (LS, '\t\t\tLoad_Section_Of(*this, ini, section_name, channel);\n')],
    'static_ptr_layer_force': [(HDR, HDR + 'static __forceinline void Load_Section_Of(SectorSoundClass *sound, INIClass *ini, const char *name, int channel) { sound->Load_Section(ini, name, channel); }\n'),
                         (LS, '\t\t\tLoad_Section_Of(this, &ini, section_name, channel);\n')],
    'static_two_layers': [(HDR, HDR + 'static inline void Load_Section_In(SectorSoundClass *sound, INIClass *ini, const char *name, int channel) { sound->Load_Section(ini, name, channel); }\n'
                           'static inline void Load_Section_Of(SectorSoundClass *sound, INIClass *ini, const char *name, int channel) { Load_Section_In(sound, ini, name, channel); }\n'),
                         (LS, '\t\t\tLoad_Section_Of(this, &ini, section_name, channel);\n')],
}
