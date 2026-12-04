// Earth & Beyond client (reconstruction): app\client\ui_ping.h, the ping window (the client's ui_ping.cpp per its
// asserts; this header's name is provisional, NAME 1). Laid out from the constructor 0x5D7630 and the destructor
// 0x5D7A00 (PG1, 2026-11-06).
#ifndef UI_PING_H  // NAME 1 [ui_ping.h]: provisional header name for ui_ping.cpp
#define UI_PING_H

#include "intrface.h"
#include "..\..\wwlib\ref_ptr.h"

class SpaceClientClass; class RenderObjClass;		// ww3d2's
class FontSys;				// fontmanager.h's
class DynamicWindowClass;	// dynamic_window_class.h's
class Unknown51C800Class;	// unknown_51c800.h's
class ButtonGadgetClass;	// gd_uimesh.h's

// ui_ping.cpp's ping window (0xC0 bytes; the cockpit's 0x693230 makes it, tables 0xAF5768 / 0xAF575C / 0xAF5750):
// the 'TSI05C' mesh with its 'color' button lit by the round trip time, the efficiency text, and a dialog box of
// three rows (latency, data volume, efficiency) shown by key 1
class PingInterface : public InterfaceMemberClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	PingInterface(SpaceClientClass *client);		// 0x5D7630 (0xC0 bytes)  // NAME 5 thunk confirmed builder [client 3 agree qwen+sonnet]: InterfaceMemberClass's: ctor takes SpaceClientClass *, family 3 of 17 (sigpass) / 4 of 27 (S2) slots, chance 7.2e-11
	virtual ~PingInterface();								// 0x5D7A00 (deleting 0x5D79D0)
	virtual void One_Time();							// +0x54 0x5D7D60 (the mesh, its gadgets, the texts)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5D83D0 (activated: the texts updated)	// NAME 5 thunk probable: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5D8460 (deactivated: the dialog box taken off)	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// +0x60 0x5D84A0 (every frame: the texts once a second)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x5D8510 (key 1: the dialog box on / off)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	void Unknown_5D85B0();								// 0x5D85B0 (the connection's stats: FAIL_IF '!client' line 256, 'NET_STATS' lines 265-271)

	RefCountPtr<RenderObjClass> Mesh;					// +0x84 ('TSI05C')  // NAME 3 agree qwen+sonnet: neutral
	RefCountPtr<FontSys> Efficiency;					// +0x88 ('PING_EFFICIENCY' on the mesh's bone 'value')  // NAME 3 agree qwen+sonnet: its style's
	RefCountPtr<DynamicWindowClass> Window;				// +0x8C ('DIALOG_BOX_WINDOW', level 3)  // NAME 3 agree qwen+sonnet: as unknown_msgbox.cpp's
	RefCountPtr<DynamicWindowClass> Info;				// +0x90 ('DIALOG_BOX_INFO', 1: the header's row)  // NAME 3 agree qwen+sonnet: as unknown_msgbox.cpp's
	RefCountPtr<Unknown51C800Class> Header;				// +0x94 ('HEADER_INFO')  // NAME 1: its style's
	RefCountPtr<DynamicWindowClass> Unknown098;			// +0x98 ('DIALOG_BOX_INFO', 4: the rows)
	RefCountPtr<Unknown51C800Class> Rows[3];			// +0x9C ('PING_INFO_0': latency, data volume, efficiency)  // NAME 3 agree qwen+sonnet: neutral
	ButtonGadgetClass *Button;							// +0xA8 (the mesh's 'color', gadget 1)  // NAME 3 agree qwen+sonnet: neutral
	int Unknown0AC;										// +0xAC
	int Unknown0B0;										// +0xB0
	int Unknown0B4;										// +0xB4
	float Timer;										// +0xB8 (seconds since the texts were updated)  // NAME 3 agree qwen+sonnet: neutral
	bool Shown;											// +0xBC (the dialog box is in the scene)  // NAME 3 agree qwen+sonnet: neutral
};

#endif // UI_PING_H
