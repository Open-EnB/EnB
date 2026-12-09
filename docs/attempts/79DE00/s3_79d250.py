HYPOTHESIS = ('IM4 0x79D250 s3: the client emits Instance first, its static\'s destructor right after the atexit thunk, and '
              'the constructor only after Remove_Emote_Data (0x79DE00, with its callees, before Get<Radar>); ours emits the '
              'constructor right after Instance (an explicit specialization). Forms of Instance\'s definition: the generic '
              'template member defined in the .cpp with an explicit instantiation (of the class or of Instance), or none')
FILE = 'app/client/unknown_79d250.cpp'
SYMBOL = '?Instance@?$DataBinderClass@PBVClientObjectClass@@@@SAAAV1@XZ'
ADDRESS = 0x79D250
OLD = ('template<>\nDataBinderClass<const ClientObjectClass *> &DataBinderClass<const ClientObjectClass *>::Instance()  // NAME 2 builder\n'
       '{\n\tstatic DataBinderClass<const ClientObjectClass *> binder;  // NAME 2 builder\n\treturn(binder);\n}\n')
GEN = ('template<class KEY>\nDataBinderClass<KEY> &DataBinderClass<KEY>::Instance()\n'
       '{\n\tstatic DataBinderClass<KEY> binder;\n\treturn(binder);\n}\n')
FORMS = {
    'gen_class': [(OLD, GEN + 'template class DataBinderClass<const ClientObjectClass *>;\n')],
    'gen_inst': [(OLD, GEN + 'template DataBinderClass<const ClientObjectClass *> &DataBinderClass<const ClientObjectClass *>::Instance();\n')],
    'gen_none': [(OLD, GEN)],
}
