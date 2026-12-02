HYPOTHESIS = '0x488870: the client expands Read_String at the description and alpha sites and calls it (0x488F20) at the beta site; ours expands all three. Lever (d) / workflow 3.1.2 pool: dead inline accessor reads (Get_Count() -> Entries.Num_Records(), Has_Splines()) on existing lines after the beta site (budget spent from the last site backwards), or between alpha and beta; line count kept'
FILE = 'app/shared/spln_db.cpp'
SYMBOL = 'SplineDatabaseClass::Load_Entry'
ADDRESS = 0x488870

BETA_CALL = 'if (!Read_String(cload, &beta_clr)) {'
BETA_SET = 'entry->BetaKey = Get_Key(beta_clr);'
BETA_DEL = 'delete [] beta_clr;'
ALPHA_DEL = 'delete [] alpha_clr;'
BETA_DECL = 'char *beta_clr = NULL;'

src = open(FILE, encoding='utf-8').read()
for x in (BETA_CALL, BETA_SET, BETA_DEL, ALPHA_DEL, BETA_DECL):
    assert src.count(x) == 1, x

FORMS = {}
for k in (1, 2, 3, 4):
    gc = ' Get_Count();' * k
    hs = ' Has_Splines();' * k
    FORMS['bset_gc%d' % k] = [(BETA_SET, BETA_SET + gc)]
    FORMS['bdel_gc%d' % k] = [(BETA_DEL, BETA_DEL + gc)]
    FORMS['bdecl_gc%d' % k] = [(BETA_DECL, BETA_DECL + gc)]
    FORMS['adel_gc%d' % k] = [(ALPHA_DEL, ALPHA_DEL + gc)]
FORMS['bset_hs1'] = [(BETA_SET, BETA_SET + ' Has_Splines();')]
FORMS['bdecl_hs1'] = [(BETA_DECL, BETA_DECL + ' Has_Splines();')]
