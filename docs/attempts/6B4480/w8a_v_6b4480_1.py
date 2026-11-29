HYPOTHESIS = "0x6B4480: a test of the new member after the new-expression (`if (!x) return;`, the 0x732880 lever) threads new's null arm through the join, duplicating the store and epilogue into both arms as the client"
FILE = 'app/client/view.cpp'
SYMBOL = 'ViewClass::ViewClass'
ADDRESS = 0x6B4480

OLD = "ViewClass::ViewClass()\n{\n\tUnknown04 = new LoginUnknown0CClass;\n}\n"


def f(after):
	return [(OLD, "ViewClass::ViewClass()\n{\n\tUnknown04 = new LoginUnknown0CClass;" + after + "\n}\n")]


FORMS = {
	'if_not_return': f(" if (!Unknown04) return;"),
	'if_null_return': f(" if (Unknown04 == NULL) return;"),
	'if_empty': f(" if (Unknown04 != NULL) {}"),
	'if_not_return_nl': [(OLD, "ViewClass::ViewClass()\n{\n\tUnknown04 = new LoginUnknown0CClass;\n\tif (!Unknown04) return;\n}\n")],
	'local_test': [(OLD, "ViewClass::ViewClass()\n{\n\tLoginUnknown0CClass *dispatcher = new LoginUnknown0CClass; Unknown04 = dispatcher; if (!dispatcher) return;\n}\n")],
	'ret_both': f(" if (Unknown04) return; return;"),
}
