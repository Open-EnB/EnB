HYPOTHESIS = ('IM4 0x79DE00 s6 (s5 failed: VC6 gives the declared constructor a body at its first use; the specialization declared ahead): the constructor compiled after Remove_Emote_Data as the client has it (0x79DE00): an explicit '
              'specialization of a user-declared constructor defined at the unit\'s end (Instance, the first function, '
              'is one too)')
FILE = 'app/client/unknown_79d250.cpp'
SYMBOL = '??0?$DataBinderClass@PBVClientObjectClass@@@@QAE@XZ'
ADDRESS = 0x79DE00
H = 'app/shared/data_binder.h'
OLD = '\ttypedef std::hash_map<std::string, void *> TypeMapType;  // NAME 3 agree qwen+sonnet: what it holds\n'
DECL = (H, OLD, OLD + '\tDataBinderClass();\n')
EMOTE_END = '\treturn(ClientObjectDataAccessClass<EmoteDataClass>::Remove(co));\n}\n'
SPEC = '\ntemplate<>\nDataBinderClass<const ClientObjectClass *>::DataBinderClass()\n{\n}\n'
INST_HEAD = 'template<>\nDataBinderClass<const ClientObjectClass *> &DataBinderClass<const ClientObjectClass *>::Instance()'
SDECL = 'template<>\nDataBinderClass<const ClientObjectClass *>::DataBinderClass();\n\n'
FORMS = {
    'sdecl_spec_at_end': [DECL, (INST_HEAD, SDECL + INST_HEAD), (EMOTE_END, EMOTE_END + SPEC)],
}
