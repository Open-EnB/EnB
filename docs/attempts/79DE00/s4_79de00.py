HYPOTHESIS = ('IM4 0x79DE00 s4: the client compiles DataBinderClass\'s constructor after Remove_Emote_Data (0x79DE00, its '
              'callees next): a user-declared constructor whose definition the unit reaches only after Instance (after '
              'Instance, or after the last function), so Instance calls it before it is defined')
FILE = 'app/client/unknown_79d250.cpp'
SYMBOL = '??0?$DataBinderClass@PBVClientObjectClass@@@@QAE@XZ'
ADDRESS = 0x79DE00
H = 'app/shared/data_binder.h'
OLD = '\ttypedef std::hash_map<std::string, void *> TypeMapType;  // NAME 3 agree qwen+sonnet: what it holds\n'
DECL = (H, OLD, OLD + '\tDataBinderClass();\n')
INST_END = '\treturn(binder);\n}\n'
EMOTE_END = '\treturn(ClientObjectDataAccessClass<EmoteDataClass>::Remove(co));\n}\n'
DEF = 'template<class KEY>\nDataBinderClass<KEY>::DataBinderClass()\n{\n}\n'
IDEF = 'template<class KEY>\ninline DataBinderClass<KEY>::DataBinderClass()\n{\n}\n'
FORMS = {
    'def_after_instance': [DECL, (INST_END, INST_END + DEF)],
    'def_at_end': [DECL, (EMOTE_END, EMOTE_END + DEF)],
    'idef_after_instance': [DECL, (INST_END, INST_END + IDEF)],
    'idef_at_end': [DECL, (EMOTE_END, EMOTE_END + IDEF)],
}
