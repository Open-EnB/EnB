HYPOTHESIS = ('FO2 batch 1 on 0x70B450: the exact 0x70B790 / 0x70BC30 shapes say the static init and copy are the same; '
              'the type test\'s form decides whether the name string\'s assign (client: called) or the colours copy '
              '(client: inline) is cut: the switch written in place, the Group shape (if (test) { static; copy; return(true); } '
              'return(false);), the static and copy inside the switch\'s default')
FILE = 'app/client/co_player_relationship.cpp'
SYMBOL = ''
ADDRESS = 0x70B450

OLD = ('\tif (!Unknown_70B3D0(object)) {\n'
       '\t\treturn(false);\n'
       '\t}\n'
       '\n'
       '\tstatic GutterColorsClass neutral = Unknown_70ADF0(std::string("Neutral"));	// 0xBE6E30 (guard 0xBE7101)  // NAME 2: what it holds\n'
       '\tcolors = neutral;\n'
       '\treturn(true);\n'
       '}\n')
ST = '\tstatic GutterColorsClass neutral = Unknown_70ADF0(std::string("Neutral"));	// 0xBE6E30 (guard 0xBE7101)  // NAME 2: what it holds\n'
CASES = 'case OBJECT_TYPE_NPC: case OBJECT_TYPE_PC: case OBJECT_TYPE_CAPITAL: case OBJECT_TYPE_GATE: case OBJECT_TYPE_STARBASE: case OBJECT_TYPE_TURRET: case OBJECT_TYPE_UNKNOWN_33:'

def pad(s):
    return s.replace('}\n', '}' + '\n' * (OLD.count('\n') - s.count('\n') + 1), 1) if s.count('\n') < OLD.count('\n') else s

FORMS = {
    'switch_inplace': [(OLD, '\tswitch (object->Type) { ' + CASES + ' return(false); }\n\n\n\n' + ST + '\tcolors = neutral;\n\treturn(true);\n}\n')],
    'group_shape': [(OLD, '\tif (Unknown_70B3D0(object)) {\n\t\n\t\t\n\t\n' + ST.replace('\tstatic', '\t\tstatic') + '\t\tcolors = neutral;\n\t\treturn(true);\n\t} return(false);\n}\n')],
    'switch_default': [(OLD, '\tswitch (object->Type) { ' + CASES + ' return(false);\n\tdefault:\n\t\t{\n\t' + ST + '\t\tcolors = neutral;\n\t\treturn(true);\n\t\t} }\n}\n')],
    'switch_break': [(OLD, '\tswitch (object->Type) { ' + CASES + ' return(false); default: break; }\n\n\n\n' + ST + '\tcolors = neutral;\n\treturn(true);\n}\n')],
    'not_eq_true': [(OLD, OLD.replace('if (!Unknown_70B3D0(object))', 'if (Unknown_70B3D0(object) == false)'))],
    'if_else': [(OLD, '\tif (!Unknown_70B3D0(object)) {\n\t\treturn(false);\n\t} else {\n\n' + ST + '\tcolors = neutral;\n\treturn(true);\n\t}\n}\n')],
}
HYPOTHESIS = ('FO2 batch 2 on 0x70B450: the client inlines assign in 0x70B790 (Attacking, no test) and calls it here, so '
              'the inlined type test spends before the name string; the in-place switch gives the client\'s inline copy '
              '(batch 1); forms of the name argument and the test that move the cut from the copy to the assign')
FILE = 'app/client/co_player_relationship.cpp'
SYMBOL = ''
ADDRESS = 0x70B450

OLD = ('\tif (!Unknown_70B3D0(object)) {\n'
       '\t\treturn(false);\n'
       '\t}\n'
       '\n'
       '\tstatic GutterColorsClass neutral = Unknown_70ADF0(std::string("Neutral"));	// 0xBE6E30 (guard 0xBE7101)  // NAME 2: what it holds\n'
       '\tcolors = neutral;\n'
       '\treturn(true);\n'
       '}\n')
ST = '\tstatic GutterColorsClass neutral = Unknown_70ADF0(std::string("Neutral"));	// 0xBE6E30 (guard 0xBE7101)  // NAME 2: what it holds\n'
CASES = 'case OBJECT_TYPE_NPC: case OBJECT_TYPE_PC: case OBJECT_TYPE_CAPITAL: case OBJECT_TYPE_GATE: case OBJECT_TYPE_STARBASE: case OBJECT_TYPE_TURRET: case OBJECT_TYPE_UNKNOWN_33:'
SW = '\tswitch (object->Type) { ' + CASES + ' return(false); }\n\n\n\n'
IMPL = ST.replace('Unknown_70ADF0(std::string("Neutral"))', 'Unknown_70ADF0("Neutral")')
EXPL = ST.replace('std::string("Neutral")', 'std::string("Neutral", 7)')

FORMS = {
    'implicit': [(ST, IMPL)],
    'sw_implicit': [(OLD, SW + IMPL + '\tcolors = neutral;\n\treturn(true);\n}\n')],
    'len7': [(ST, EXPL)],
    'sw_len7': [(OLD, SW + EXPL + '\tcolors = neutral;\n\treturn(true);\n}\n')],
    'helper_default': [('return(false); }\n\treturn(true);\n}', 'return(false); default: return(true); }\n\t\n}')],
}
HYPOTHESIS = ('FO2 batch 3 on 0x70B450: the inlined test 0x70B3D0 spends the budget that decides assign vs the colour copy; '
              'forms of 0x70B3D0\'s own body (a result flag, a type local, break + return) with its standalone code unchanged '
              'change its source cost')
FILE = 'app/client/co_player_relationship.cpp'
SYMBOL = ''
ADDRESS = 0x70B450

OLD = ('\tswitch (object->Type) { case OBJECT_TYPE_NPC: case OBJECT_TYPE_PC: case OBJECT_TYPE_CAPITAL: case OBJECT_TYPE_GATE: case OBJECT_TYPE_STARBASE: case OBJECT_TYPE_TURRET: case OBJECT_TYPE_UNKNOWN_33: return(false); }\n'
       '\treturn(true);\n')
CASES = 'case OBJECT_TYPE_NPC: case OBJECT_TYPE_PC: case OBJECT_TYPE_CAPITAL: case OBJECT_TYPE_GATE: case OBJECT_TYPE_STARBASE: case OBJECT_TYPE_TURRET: case OBJECT_TYPE_UNKNOWN_33:'

FORMS = {
    'result_flag': [(OLD, '\tbool result = true; switch (object->Type) { ' + CASES + ' result = false; break; }\n\treturn(result);\n')],
    'result_flag2': [(OLD, '\tbool result = true; switch (object->Type) { ' + CASES + ' result = false; }\n\treturn(result);\n')],
    'type_local': [(OLD, '\tint type = object->Type; switch (type) { ' + CASES + ' return(false); }\n\treturn(true);\n')],
    'break_ret': [(OLD, '\tswitch (object->Type) { ' + CASES + ' return(false); default: break; }\n\treturn(true);\n')],
    'ret_default_false': [(OLD, '\tswitch (object->Type) { ' + CASES + ' break; default: return(true); }\n\treturn(false);\n')],
    'result_false_flag': [(OLD, '\tbool result = false; switch (object->Type) { ' + CASES + ' break; default: result = true; }\n\treturn(result);\n')],
}
HYPOTHESIS = ('FO2 batch 4 on 0x70B450: batch 3\'s result-flag body of 0x70B3D0 makes 0x70B450 exact but loses 0x70B3D0 '
              'standalone; flag forms that keep 0x70B3D0\'s own code (flag set in both arms, early return), and the flag '
              'written in 0x70B450 itself with 0x70B3D0 unchanged')
FILE = 'app/client/co_player_relationship.cpp'
SYMBOL = ''
ADDRESS = 0x70B450

OLD = ('\tswitch (object->Type) { case OBJECT_TYPE_NPC: case OBJECT_TYPE_PC: case OBJECT_TYPE_CAPITAL: case OBJECT_TYPE_GATE: case OBJECT_TYPE_STARBASE: case OBJECT_TYPE_TURRET: case OBJECT_TYPE_UNKNOWN_33: return(false); }\n'
       '\treturn(true);\n')
CASES = 'case OBJECT_TYPE_NPC: case OBJECT_TYPE_PC: case OBJECT_TYPE_CAPITAL: case OBJECT_TYPE_GATE: case OBJECT_TYPE_STARBASE: case OBJECT_TYPE_TURRET: case OBJECT_TYPE_UNKNOWN_33:'
CALL = ('\tif (!Unknown_70B3D0(object)) {\n'
        '\t\treturn(false);\n'
        '\t}\n')

FORMS = {
    'h_both_arms': [(OLD, '\tbool result; switch (object->Type) { ' + CASES + ' result = false; break; default: result = true; break; }\n\treturn(result);\n')],
    'h_both_arms2': [(OLD, '\tbool result; switch (object->Type) { ' + CASES + ' result = false; break; default: result = true; }\n\treturn(result);\n')],
    'h_flag_default_break': [(OLD, '\tbool result = true; switch (object->Type) { ' + CASES + ' result = false; break; default: break; }\n\treturn(result);\n')],
    'h_ok_name': [(OLD, '\tbool ok = true;\n\tswitch (object->Type) { ' + CASES + ' ok = false; break; }\n\treturn(ok);\n')],
    'inplace_flag': [(CALL, '\tbool neutral = true; switch (object->Type) { ' + CASES + ' neutral = false; break; }\n'
                            '\tif (!neutral) {\n\t\treturn(false);\n\t}\n'.replace('\t}\n', '\t}', 1) if False else
                      '\tbool result = true; switch (object->Type) { ' + CASES + ' result = false; break; }\n'
                      '\tif (!result) return(false);\n'
                      '\n')],
}
