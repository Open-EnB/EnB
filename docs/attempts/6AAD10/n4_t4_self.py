HYPOTHESIS = ('UnknownTextGadgetClass::Unknown_6AAD10: Flags read through another base symbol at sites 1-2 '
              '(an inline accessor of the class, a file-static reader, a self pointer) puts Flags first in test')
FILE = 'app/client/textgadg.cpp'
SYMBOL = ''
ADDRESS = 0x6AAD10

H = 'app/client/textgadg.h'
CPP = 'app/client/textgadg.cpp'
T1 = '\t\tif (Flags & Unknown_B08CB8) {'
T2 = '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, (Flags & Unknown_B08CAC) != 0);'
T3 = '\t\tif (Flags & Unknown_B08CC0) {'
BLANK = '\n\n// NOT EXACT: registers only'
DECL = '\tvoid Unknown_6AAD10();'
ACC = '\tunsigned int Get_Flags() const { return Flags; } void Unknown_6AAD10();'
STATIC = '\nstatic inline unsigned int Get_Flags(const UnknownTextGadgetClass *t) { return t->Flags; }\n// NOT EXACT: registers only'


def acc(sites):
    out = [(H, DECL, ACC)]
    if 1 in sites:
        out.append((CPP, T1, '\t\tif (Get_Flags() & Unknown_B08CB8) {'))
    if 2 in sites:
        out.append((CPP, T2, '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, (Get_Flags() & Unknown_B08CAC) != 0);'))
    if 3 in sites:
        out.append((CPP, T3, '\t\tif (Get_Flags() & Unknown_B08CC0) {'))
    return out


def st(sites):
    out = [(CPP, BLANK, STATIC)]
    if 1 in sites:
        out.append((CPP, T1, '\t\tif (Get_Flags(this) & Unknown_B08CB8) {'))
    if 2 in sites:
        out.append((CPP, T2, '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, (Get_Flags(this) & Unknown_B08CAC) != 0);'))
    return out


FORMS = {
    'acc_12': acc({1, 2}),
    'acc_1': acc({1}),
    'acc_2': acc({2}),
    'acc_123': acc({1, 2, 3}),
    'static_12': st({1, 2}),
    'self_12': [(CPP, '\tif (changed) {\n', '\tif (changed) { UnknownTextGadgetClass *self = this;\n'.replace('\n', '') + '\n'),
                (CPP, T1, '\t\tif (self->Flags & Unknown_B08CB8) {'),
                (CPP, T2, '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, (self->Flags & Unknown_B08CAC) != 0);')],
}
