HYPOTHESIS = ('IM4 0x79DE00 s2: the client emits DataBinderClass\'s constructor after the unit\'s own functions, first of the '
              'template instances (0x79DE00, before the bucket vector members it calls and Get<Radar>), while the implicit '
              'destructor follows Instance\'s atexit thunk (0x79D2C0); ours emits the implicit constructor right after '
              'Instance: a user-declared constructor (a template member, instantiated with the others)')
FILE = 'app/client/unknown_79d250.cpp'
SYMBOL = '??0?$DataBinderClass@PBVClientObjectClass@@@@QAE@XZ'
ADDRESS = 0x79DE00
H = 'app/shared/data_binder.h'
OLD = '\ttypedef std::hash_map<std::string, void *> TypeMapType;  // NAME 3 agree qwen+sonnet: what it holds\n'
FORMS = {
    'ctor_inclass': [(H, OLD, OLD + '\tDataBinderClass() {}\n')],
    'ctor_init': [(H, OLD, OLD + '\tDataBinderClass() : Types() {}\n')],
    'ctor_outofclass': [(H, OLD, OLD + '\tDataBinderClass();\n'),
                        (H, '#endif //__DATA_BINDER_H', 'template<class KEY>\nDataBinderClass<KEY>::DataBinderClass()\n{\n}\n#endif //__DATA_BINDER_H')],
}
