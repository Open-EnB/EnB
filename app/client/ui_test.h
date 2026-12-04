// Earth & Beyond client (reconstruction): app\client\ui_test.h, the UI test window (the [UITEST] section of
// fontcode.ini / fontart.ini). No string names the file: ui_test.cpp and this header are provisional names (NAME 1,
// D137), from its 'UITEST' strings and its object between ui_talkt_space.cpp and ui_trade.cpp.
#ifndef UI_TEST_H  // NAME 1 [ui_test.h]: provisional header name
#define UI_TEST_H

#include "intrface.h"
#include "layer.h"
#include "..\..\wwlib\vector.h"
#include "..\..\wwlib\ini.h"

class UIViewClass;			// sclient.h (uiview.cpp's view)
class MeshInterfaceClass;	// unknown_5bb250.h (the mesh windows' interface base)

// The test window (0xE8 bytes, tables 0xAF8DF4 / 0xAF8DE8 / 0xAF8DDC): on activation it reads the ini named by
// '-UITEST_CODE' (fontcode.ini, else fontart.ini), loads the string files 'load0', 'load1', ... of the section named
// by [UITEST] Section, and shows the meshes 'mesh0', 'mesh1', ... as mesh windows over its layer. Nothing calls
// its constructor (0x64F790, through its incremental thunk only).
class TestInterfaceClass : public InterfaceMemberClass  // NAME 5 thunk confirmed; was UITestClass: 7 of 8 slots land, chance 4.2e-16 (FS 2026-12-04)
{
public:
	TestInterfaceClass(UIViewClass *view, const LayerClass &layer);	// 0x64F790 (the view and the layer's scene to 0x540A90, the layer copied)  // NAME 5 thunk confirmed [view 2, layer 2]
	virtual ~TestInterfaceClass();							// +0x00 0x64F990 (the deleting destructor 0x64F920)  // NAME 5 thunk confirmed
	virtual void One_Time();						// +0x54 0x64FB10 (nothing)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();						// +0x58 0x64FB30 (activates: the ini, the string files, the mesh windows)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();						// +0x5C 0x64FF10 (deactivates: the ini cleared, the windows and string files released)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();						// +0x60 0x650040 (every frame: each window's +0x60)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);				// +0x68 0x650080 (false)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual

	DynamicVectorClass<MeshInterfaceClass *> Windows;	// +0x84 (tables 0xAF8E98 / 0xAF8EB4: this object's instances)  // NAME 1: what it holds
	DynamicVectorClass<char *> Files;				// +0x9C (the string files' names, nstrdup'd)  // NAME 1: what it holds
	INIClass Ini;									// +0xB4  // NAME 3 agree qwen+sonnet: what it is
	LayerClass Layer;								// +0xC4 (0x24 bytes, to +0xE8; the windows are made over it)  // NAME 3 agree qwen+sonnet: what it is
};

#endif // UI_TEST_H
