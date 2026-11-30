HYPOTHESIS = 'night 2026-11-28 lever 7 (a compiler-made body takes the pragma state where it is made): an explicit instantiation of Unknown_Find_Field<DeltaContainer> (or of UnknownRTTIClass<DeltaContainer>) inside #pragma inline_depth(N) / auto_inline(off), so the find body keeps Cast 0x598D80 out of line without the file-end inline_depth(1) that breaks 0x59AD10 / 0x59AEE0'
FILE = 'app/client/ui_groupopt.cpp'
SYMBOL = ''
ADDRESS = 0x59BC40

ANCHOR = "\n\n\n\n\n// NOT EXACT: inline budget (explain.py: relocation first"
INST_F = 'template DeltaContainer *Unknown_Find_Field<DeltaContainer>(DeltaContainer *root, const AuxDataName &name);'
INST_C = 'template class UnknownRTTIClass<DeltaContainer>;'
END_OLD = "\t}\n}\n\n\n/*\n** Reconstruction notes (O7"


def wrapped(inst, on, off):
    return [(ANCHOR, "\n" + on + "\n" + inst + "\n" + off + "\n\n// NOT EXACT: inline budget (explain.py: relocation first")]


FORMS = {
    'f_d0': wrapped(INST_F, '#pragma inline_depth(0)', '#pragma inline_depth()'),
    'f_d1': wrapped(INST_F, '#pragma inline_depth(1)', '#pragma inline_depth()'),
    'f_ai': wrapped(INST_F, '#pragma auto_inline(off)', '#pragma auto_inline(on)'),
    'f_plain': wrapped(INST_F, '', ''),
    'c_d0': wrapped(INST_C, '#pragma inline_depth(0)', '#pragma inline_depth()'),
    'c_ai': wrapped(INST_C, '#pragma auto_inline(off)', '#pragma auto_inline(on)'),
    'end1': [(END_OLD, "\t}\n}\n#pragma inline_depth(1)\n\n/*\n** Reconstruction notes (O7")],
}
