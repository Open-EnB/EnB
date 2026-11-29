HYPOTHESIS = ('UnknownTextGadgetClass::Unknown_6AAD10: the flag-test operand order (sites 1-2) as a declaration tie: textgadg.h '
              'declaring the whole .rdata flag set 0xB08C90-0xB08CC4 (the client has all 14 values there), lines kept')
FILE = 'app/client/textgadg.cpp'
SYMBOL = ''
ADDRESS = 0x6AAD10

H = 'app/client/textgadg.h'
CAC = 'extern const int Unknown_B08CAC;'
CB0L = 'extern const int Unknown_B08CB0;'
CC4 = 'extern const int Unknown_B08CC4;'
LOW = ' '.join('extern const int Unknown_B08C%s;' % x for x in ('90', '94', '98', '9C', 'A0', 'A4', 'A8'))
LOW_NO_A4 = ' '.join('extern const int Unknown_B08C%s;' % x for x in ('90', '94', '98', '9C', 'A0', 'A8'))
CB4 = 'extern const int Unknown_B08CB4;'

FORMS = {
    'all_addr_order': [(H, CAC, LOW + ' ' + CAC), (H, CB0L, CB0L + ' ' + CB4)],
    'all_no_a4': [(H, CAC, LOW_NO_A4 + ' ' + CAC), (H, CB0L, CB0L + ' ' + CB4)],
    'cb4_only': [(H, CB0L, CB0L + ' ' + CB4)],
    'low_only': [(H, CAC, LOW + ' ' + CAC)],
    'low_after': [(H, CC4, CC4 + ' ' + LOW + ' ' + CB4)],
}
