HYPOTHESIS = 'night 2026-11-28 lever 5 + day layer lever: ui_group 0x598370 form, a one-line layer with k dead root->Children.size() before Unknown_Find_Field, to send rtti Cast 0x598D80 out of line'
FILE = 'app/client/ui_groupopt.cpp'
SYMBOL = ''
ADDRESS = 0x59BC40

ANCHOR = "\n\n// NOT EXACT: inline budget (explain.py: relocation first"
PRE = "FAIL_IF(!sclient->AuxData) return;\n\tAuxDataName name(\"GroupInfo\"); "
PRE2 = "FAIL_IF(!sclient) return;\n\tAuxDataName name(\"GroupInfo\"); "
CALL_OLD = "DeltaGroupInfoClass *group = (DeltaGroupInfoClass *)Unknown_Find_Field<DeltaContainer>(sclient->AuxData, name);"
T_CALL = "DeltaGroupInfoClass *group = (DeltaGroupInfoClass *)Unknown_GroupOpt_Find<DeltaContainer>(sclient->AuxData, name);"
S_CALL = "DeltaGroupInfoClass *group = (DeltaGroupInfoClass *)Unknown_GroupOpt_Find(sclient->AuxData, name);"


def layer_t(k, after=0):
    reads = "root->Children.size(); " * k
    post = "root->Children.size(); " * after
    return ("template<class C> inline C *Unknown_GroupOpt_Find(DeltaContainer *root, const AuxDataName &name) { "
            + reads + "C *t = Unknown_Find_Field<C>(root, name); " + post + "return(t); }")


def layer_s(k):
    reads = "root->Children.size(); " * k
    return ("static inline DeltaContainer *Unknown_GroupOpt_Find(DeltaContainer *root, const AuxDataName &name) { "
            + reads + "return(Unknown_Find_Field<DeltaContainer>(root, name)); }")


def form(layer, both=False, call=T_CALL):
    h = [(ANCHOR, "\n" + layer + "\n// NOT EXACT: inline budget (explain.py: relocation first"),
         (PRE + CALL_OLD, PRE + call)]
    if both:
        h.append((PRE2 + CALL_OLD, PRE2 + call))
    return h


FORMS = {}
for k in range(0, 7):
    FORMS['t%d' % k] = form(layer_t(k))
for k in (1, 2, 3, 4):
    FORMS['s%d' % k] = form(layer_s(k), call=S_CALL)
for k in (1, 2, 3):
    FORMS['ta%d' % k] = form(layer_t(0, k))
for k in (0, 1, 2, 3, 4):
    FORMS['b%d' % k] = form(layer_t(k), both=True)
