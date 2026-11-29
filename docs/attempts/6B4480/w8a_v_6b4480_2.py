HYPOTHESIS = "0x6B4480: the new-expression's arms each reach the function end without a join: the new inside a file-static helper inlined into the ctor (its own return), a ternary with a constant test, or the store through Get_Unknown04's reference"
FILE = 'app/client/view.cpp'
SYMBOL = 'ViewClass::ViewClass'
ADDRESS = 0x6B4480

OLD = "// 0x6B4480: the input dispatcher (0x18 bytes) to +0x04\nViewClass::ViewClass()\n{\n\tUnknown04 = new LoginUnknown0CClass;\n}\n"


def f(pre, body):
	return [(OLD, pre + "// 0x6B4480: the input dispatcher (0x18 bytes) to +0x04\nViewClass::ViewClass()\n{\n\t" + body + "\n}\n")]


FORMS = {
	'static_helper': f("static LoginUnknown0CClass *Create_Dispatcher() { return(new LoginUnknown0CClass); }\n", "Unknown04 = Create_Dispatcher();"),
	'static_helper_store': f("static void Create_Dispatcher(LoginUnknown0CClass *&dispatcher) { dispatcher = new LoginUnknown0CClass; }\n", "Create_Dispatcher(Unknown04);"),
	'force_helper': f("static __forceinline LoginUnknown0CClass *Create_Dispatcher() { return(new LoginUnknown0CClass); }\n", "Unknown04 = Create_Dispatcher();"),
	'ternary_true': f("", "Unknown04 = true ? new LoginUnknown0CClass : NULL;"),
	'ref_store': f("", "LoginUnknown0CClass *&dispatcher = Unknown04; dispatcher = new LoginUnknown0CClass;"),
	'ret_after': f("", "Unknown04 = new LoginUnknown0CClass; return;"),
}
