HYPOTHESIS = 'night 2026-11-28 lever 7 (a compiler closure takes the pragma state of the function that needs it): inline_depth(N) around Remove_String, or at the file end (template bodies take the end state), to stop ~pair inlining at the inlined erase second _M_delete_node site'
FILE = 'app/client/fontdatabase.cpp'
SYMBOL = ''
ADDRESS = 0x6C3030

PRE_OLD = "\n\n// NOT EXACT: inline-budget, one row: at the inlined erase"
POST_OLD = "\t\t\tStrings.erase(it);\n\t\t}\n\t}\n}\n"
END_OLD = "FontStringFilesClass *Unknown_BE67BC;"


def around(n):
    # the pragma lines replace one blank line before and sit after the closing brace (no line added above any assert
    # before the function; one line after it)
    return [(PRE_OLD, "\n#pragma inline_depth(%d)\n// NOT EXACT: inline-budget, one row: at the inlined erase" % n),
            (POST_OLD, POST_OLD + "#pragma inline_depth()\n")]


FORMS = {}
for n in (0, 1, 2, 3, 4, 5, 6):
    FORMS['around%d' % n] = around(n)
for n in (1, 2, 3, 4, 5, 6):
    FORMS['end%d' % n] = [(END_OLD, END_OLD + "\n#pragma inline_depth(%d)" % n)]
