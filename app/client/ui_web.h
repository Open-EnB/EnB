// Earth & Beyond client (reconstruction): app\client\ui_web.h, the starbase's web window over the mesh 'JWEB00'
// (the object 0x65A020-0x65A6C0 between ui_verb.cpp and uiview.cpp; it has no assert, so the client names neither the
// file nor the class: interim placement, D137, NAME 1). Laid out from the constructor 0x65A020 (NF65, 2026-11-17).
#ifndef UI_WEB_H  // NAME 2 builder [ui_web.h]; was unknown_65a020.h: by convention from its class WebInterface (thunk order) and its place in retail's object order (between ui_verb and uiview)
#define UI_WEB_H

#include "sclient_views.h"

class UIMeshBttnClass;		// gd_uimesh.h's buttons (+0xAC)

// The web window (0xB8 bytes, tables 0xAF96B0 / 0xAF96A4 / 0xAF9698; made by 0x69F8F0, sbaseview.cpp, case 9: the
// starbase view's +0x198). It opens the settings store's browser 3 (BROWSER_PIT) over its mesh's 'BROWSER' box 20
// frames after it is shown, and shuts it when it is hidden.
class WebInterface : public MeshInterfaceClass  // NAME 5 thunk confirmed; was Unknown65A020Class: 8 of 8 slots land, chance 4.6e-16 (FS 2026-12-04)
{
public:
	WebInterface(SpaceClientClass *client);				// 0x65A020 (the starbase view's 0x69F8F0, case 9)  // NAME 5 thunk confirmed [client 2]
	virtual ~WebInterface();						// 0x65A160 (slot +0x5C's body inline; deleting 0x65A130)  // NAME 5 thunk confirmed
	virtual void One_Time();							// 0x65A250 (the buttons 'exit' / 'exit_button', Escape_Text, the back 'Box01')  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x65A4A0 (the browser opened 20 frames on)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x65A4E0 (the browser shut)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x65A530 (the countdown: the browser opened over 'BROWSER')  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x65A620 (1, 2: back to the starbase view, 0x69F440)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual

	UIMeshBttnClass *Unknown0AC[2];  // NAME 1 neutral: +0x0AC slot +0x54's buttons ('exit', 'exit_button')
	int Unknown0B4;										// +0x0B4 frames until the browser opens (slot +0x58 sets 20)
};

#endif // UI_WEB_H
