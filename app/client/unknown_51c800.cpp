// Earth & Beyond client (reconstruction): a dynamic window element over a text (client 0x51C800-0x51C91B).
// File PROVISIONAL (D137): no string; between dynamic_window_multi_line_text.cpp (to 0x51C780) and
// dynamic_window_render_object.cpp (0x51C930), so a dynamic_window_*.cpp named between them alphabetically.
#include "unknown_51c800.h"
#include "fontsys.h"
#include "..\shared\ro_funcs.h"	// the render-object helpers


// 0x51C800 (the deleting destructor 0x51C8C0, the destructor 0x51C8F0 and slot +0x58 0x51C910 follow)
Unknown51C800Class::Unknown51C800Class(FontSys *text, unsigned int flags) :
	DynamicWindowRenderObjectClass(flags)
{
	Set_Render_Object(Create_Peek(text));
}

// +0x58 0x51C910
void Unknown51C800Class::Set_Render_Object(const RefCountPtr<RenderObjClass> &robj)  // NAME 3 agree qwen+sonnet [Set_Render_Object, robj]: cpp order
{
	DynamicWindowRenderObjectClass::Set_Render_Object(robj);
}
