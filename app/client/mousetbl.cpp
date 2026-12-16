// Earth & Beyond client (reconstruction): app\Client\mousetbl.cpp (__FILE__ 0xB94DD0). Notes at the end of the file.
#include "..\shared\g_assert.h"
#include "..\shared\enbassetmgr.h"
#include "texture.h"
#include "rendobj.h"
#include "matinfo.h"
// (no permstr.h: 0x7231C0 follows this object's code and opens the next object)
#include "mousetbl.h"
// MCURSOR_MAX, MouseCursorEntry and the table's declaration are in mousetbl.h (shared with smouse.cpp).
//
// The blank lines below keep the asserts on the client's lines 33 and 72 (G_ASSERT's __LINE__).













MouseCursorEntry *MouseCursors[MCURSOR_MAX];			// 0xBE7C70: the table, by cursor number  // NAME 2 builder: order-fit (bssorder, 2 variables), the cursors by number; was Unknown_BE7C70
static int Cursor_Users;									// 0xBE7CD4: how many loads are open  // NAME 2 builder: order-fit (bssorder, 2 variables), the users of the cursor table (the first load makes it, the last release deletes it); was Unknown_BE7CD4

// 0x722770
MouseCursorEntry::MouseCursorEntry(int idx, const char *name, float hot_x, float hot_y)
{


	G_ASSERT(idx < MCURSOR_MAX);
	ENBAssetManager *mgr = AssetManager;
	Texture = mgr->Get_Texture(name, MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true);
	HotX = hot_x;
	HotY = hot_y;
	MouseCursors[idx] = this;
}




























// 0x7227F0
MouseCursorEntry::MouseCursorEntry(int idx, RenderObjClass *robj, float hot_x, float hot_y)
{

	G_ASSERT(idx < MCURSOR_MAX);
	MaterialInfoClass *info = robj->Get_Material_Info();
	Texture = info->Get_Texture(0);
	info->Release_Ref();
	HotX = hot_x;
	HotY = hot_y;
	MouseCursors[idx] = this;
}

// 0x722890
MouseCursorEntry::~MouseCursorEntry()
{
	if (Texture != NULL) {
		Texture->Release_Ref();
	}
}

// 0x7228C0
void Unknown_7228C0()
{
	if (Cursor_Users == 0) {
		new MouseCursorEntry(0, "arrow_blank.tga", 0, 0);
		new MouseCursorEntry(1, "arrow.tga", 0, 0);
		new MouseCursorEntry(2, "cursor_w.tga", 0, 0);
		new MouseCursorEntry(3, "cursor_y.tga", 32, 32);
		new MouseCursorEntry(4, "csr0000.tga", 64, 50);
		new MouseCursorEntry(5, "c_talk.tga", 3, 15);
		new MouseCursorEntry(6, "c_terminal.tga", 10, 0);
		new MouseCursorEntry(7, "c_exit.tga", 10, 0);
		new MouseCursorEntry(22, "c_zoomin.tga", 0, 0);
		new MouseCursorEntry(23, "c_zoomout.tga", 0, 0);
		new MouseCursorEntry(24, "c_handgrab.tga", 0, 0);
		new MouseCursorEntry(8, "arr_bl3.tga", 0, 32);
		new MouseCursorEntry(9, "arr_l3.tga", 0, 16);
		new MouseCursorEntry(10, "arr_tl3.tga", 0, 16);
		new MouseCursorEntry(11, "arr_t3.tga", 0, 16);
		new MouseCursorEntry(12, "arr_tr3.tga", 0, 16);
		new MouseCursorEntry(13, "arr_r3.tga", 0, 16);
		new MouseCursorEntry(14, "arr_br3.tga", 0, 32);
		new MouseCursorEntry(15, "arr_bl4.tga", 0, 32);
		new MouseCursorEntry(16, "arr_l4.tga", 0, 16);
		new MouseCursorEntry(17, "arr_tl4.tga", 0, 16);
		new MouseCursorEntry(18, "arr_t4.tga", 0, 16);
		new MouseCursorEntry(19, "arr_tr4.tga", 0, 16);
		new MouseCursorEntry(20, "arr_r4.tga", 0, 16);
		new MouseCursorEntry(21, "arr_br4.tga", 0, 32);
	}
	Cursor_Users++;
}

// 0x723150
void Unknown_723150()
{
	if (--Cursor_Users == 0) {
		for (int i = 0; i < MCURSOR_MAX; i++) {
			if (MouseCursors[i] != NULL) {
				delete MouseCursors[i];
				MouseCursors[i] = NULL;
			}
		}
	}
}


/*
**	Reconstruction notes (2026-11-02, builder KRN): every function above is byte-exact with appfile.py match
**	(0x722770, 0x7227F0, 0x722890, 0x7228C0, 0x723150), the header's _PermStringInit initialiser and its
**	atexit destructor (0x7231C0, 0x7231F0, the static at 0xBE7CEC) with them.
**
**	* The asserts ('idx < MCURSOR_MAX', the client's lines 33 and 72) name the index and the bound; the rest
**	  is neutral (D10). smouse.cpp declares the same struct and the table for its software mouse.
**	* The loader inlines the name constructor 23 times (/Ob2) and calls it for the last two cursors
**	  (0x722770); the asset manager in a local (`mgr`) is what makes VC6 stop at 23: written in one
**	  expression it inlines 24 and the registers differ. The hot spots go in as floats (ftol).
**	* 0x7227F0 (a cursor from a render object's material texture) and 0x722890 (the destructor out of
**	  line) have no reference in the client; the unloader inlines the destructor.
**	* The loader / unloader are reference counted (0xBE7CD4): LoginTaskClass's constructor / destructor
**	  and SpaceClientClass::Load_INIs / Unload_INIs each call them.
**	* The object's start: 0x722720 / 0x722740 before it are a singly linked list's Is_Empty / Count
**	  (template code, placed by the linker), 0x722660 a list insert; not this file's.
**	* mousetbl.h (PROVISIONAL name, D137) holds the struct, the enum and the table for this file and smouse.cpp (KRN2).
**	MouseCursorEntry's constructor (0x722770, inlined in 0x7228C0) reads E&B's AssetManager (0xBDADC0:
**	0x722791), not WW3DAssetManager::TheInstance (0xBFAEE0, the address assetmgr.obj's own functions read) (relocaudit.py, run 2026-11-21 PRESET).
*/
