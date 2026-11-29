HYPOTHESIS = 'night 2026-11-28 lever 5 + 0x7C2760 precedent: a layer / explicit Unknown_Find_Set_Field<DeltaContainer> specialization with k=4..8 dead root->Children.size() AFTER its Find_Field site, to send Cast 0x598D80 out of line'
FILE = 'app/client/ui_groupopt.cpp'
SYMBOL = ''
ADDRESS = 0x59BC40

ANCHOR = "\n\n// NOT EXACT: inline budget (explain.py: relocation first"
PRE = "FAIL_IF(!sclient->AuxData) return;\n\tAuxDataName name(\"GroupInfo\"); "
PRE2 = "FAIL_IF(!sclient) return;\n\tAuxDataName name(\"GroupInfo\"); "
CALL_OLD = "DeltaGroupInfoClass *group = (DeltaGroupInfoClass *)Unknown_Find_Field<DeltaContainer>(sclient->AuxData, name);"
T_CALL = "DeltaGroupInfoClass *group = (DeltaGroupInfoClass *)Unknown_GroupOpt_Find<DeltaContainer>(sclient->AuxData, name);"
SET_CALL = "DeltaGroupInfoClass *group = (DeltaGroupInfoClass *)Unknown_Find_Set_Field<DeltaContainer>(sclient->AuxData, name);"
IF_OLD = "if (group && group->Unknown70) {\n\t\tUnknown0A0"
IF_SET = "if (group) {\n\t\tUnknown0A0"


def layer_t(after):
    post = "root->Children.size(); " * after
    return ("template<class C> inline C *Unknown_GroupOpt_Find(DeltaContainer *root, const AuxDataName &name) { "
            "C *t = Unknown_Find_Field<C>(root, name); " + post + "return(t); }")


def spec(after):
    post = "root->Children.size(); " * after
    return ("template<> inline DeltaContainer *Unknown_Find_Set_Field<DeltaContainer>(DeltaContainer *root, const AuxDataName &name) { "
            "DeltaContainer *t = Unknown_Find_Field<DeltaContainer>(root, name); " + post
            + "if (t) { if (t->Unknown70) { return(t); } } return(NULL); }")


def form(layer, call, both=False, setif=False):
    h = [(ANCHOR, "\n" + layer + "\n// NOT EXACT: inline budget (explain.py: relocation first"),
         (PRE + CALL_OLD, PRE + call)]
    if setif:
        h.append((IF_OLD, IF_SET))
    if both:
        h.append((PRE2 + CALL_OLD, PRE2 + call))
    return h


FORMS = {}
for k in range(4, 9):
    FORMS['ta%d' % k] = form(layer_t(k), T_CALL)
for k in range(0, 9):
    FORMS['sp%d' % k] = form(spec(k), SET_CALL, setif=True)
