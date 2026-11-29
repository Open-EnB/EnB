HYPOTHESIS = 'UnknownTextGadgetClass::Unknown_6AAD10: Flags as the test first operand at sites 1-2 from a conversion node (mask cast to unsigned, Flags to int) or a file-static flag test layer'
FILE = 'app/client/textgadg.cpp'
SYMBOL = ''
ADDRESS = 0x6AAD10

T1 = '\t\tif (Flags & Unknown_B08CB8) {'
T2 = '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, (Flags & Unknown_B08CAC) != 0);'
FN = 'void UnknownTextGadgetClass::Unknown_6AAD10()\n'
HELPER = 'static inline bool Has_Flag(unsigned int flags, int mask) { return (flags & mask) != 0; }\n'

FORMS = {
    'ucast_mask': [(T1, '\t\tif (Flags & (unsigned int)Unknown_B08CB8) {'), (T2, '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, (Flags & (unsigned int)Unknown_B08CAC) != 0);')],
    'icast_flags': [(T1, '\t\tif ((int)Flags & Unknown_B08CB8) {'), (T2, '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, ((int)Flags & Unknown_B08CAC) != 0);')],
    'helper': [(FN, HELPER + FN), (T1, '\t\tif (Has_Flag(Flags, Unknown_B08CB8)) {'), (T2, '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, Has_Flag(Flags, Unknown_B08CAC));')],
    'helper_t1': [(FN, HELPER + FN), (T1, '\t\tif (Has_Flag(Flags, Unknown_B08CB8)) {')],
    'helper_t2': [(FN, HELPER + FN), (T2, '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, Has_Flag(Flags, Unknown_B08CAC));')],
    'helper_mask_first': [(FN, 'static inline bool Has_Flag(int mask, unsigned int flags) { return (flags & mask) != 0; }\n' + FN), (T1, '\t\tif (Has_Flag(Unknown_B08CB8, Flags)) {'), (T2, '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, Has_Flag(Unknown_B08CAC, Flags));')],
    'flags_ref': [(T1, '\t\tconst unsigned int &flags = Flags; if (flags & Unknown_B08CB8) {'), (T2, '\t\tCursor->Unknown_685AB0(Text, cursorpos, insert, (flags & Unknown_B08CAC) != 0);')],
    'mask_ref': [(T1, '\t\tconst int &mask = Unknown_B08CB8; if (Flags & mask) {')],
}
