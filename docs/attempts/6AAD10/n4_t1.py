HYPOTHESIS = 'UnknownTextGadgetClass::Unknown_6AAD10: test operand order of the first two flag tests (client test Flags, mask) from the flags read through an inline layer'
FILE = 'app/client/textgadg.cpp'
SYMBOL = ''
ADDRESS = 0x6AAD10

T1 = '\t\tif (Flags & Unknown_B08CB8) {'
T2 = '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, (Flags & Unknown_B08CAC) != 0);'

FORMS = {
    'mask_first': [(T1, '\t\tif (Unknown_B08CB8 & Flags) {'), (T2, '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, (Unknown_B08CAC & Flags) != 0);')],
    'this_flags': [(T1, '\t\tif (this->Flags & Unknown_B08CB8) {'), (T2, '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, (this->Flags & Unknown_B08CAC) != 0);')],
    'neg_neg': [(T1, '\t\tif ((Flags & Unknown_B08CB8) != 0) {'), (T2, '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, !!(Flags & Unknown_B08CAC));')],
    'bool_t2': [(T2, '\t\tbool b = (Flags & Unknown_B08CAC) != 0; Cursor->Unknown_685AB0(Text, cursorpos, insert, b);')],
}
