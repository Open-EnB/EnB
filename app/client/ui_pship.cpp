// Earth & Beyond client (reconstruction): the face / target / orient buttons' display (PROVISIONAL name, D137)
#include <string>
#include "sclient.h"
#include "gd_uimesh.h"
#include "ui_mesh.h"
#include "..\audio\soundlib.h"
#include "ui_pship.h"
#include "..\shared\auth_product.h"
// 0xB84B90 (the three buttons, ids 6 to 8; entry 0 "na" unused: the client's .data holds it before face_button)
static const char *Unknown5DD960ButtonNames[] = {	// NAME 2: what it holds
	"na", "face_button", "target_button", "orient_button"
};



// @0x5DD960
PlayerShipInterface::PlayerShipInterface(UIViewClass *view, UIMeshClass *mesh, const LayerClass &layer) :  // NAME 5 thunk confirmed
	PlayerMFDInterface(view, mesh->Peek_Object(), layer)
{
	for (int i = 1; i < 4; i++) {
		GadgetClass *&gadget = Buttons[i]; gadget = new ButtonGadgetClass(mesh, Unknown5DD960ButtonNames[i], layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);	// NAME 2 builder [gadget 2]: the button slot
		Unknown64.Unknown_6870E0(gadget, i + 5, view, 1, 0);
	}
}

// @0x5DDAE0
PlayerShipInterface::~PlayerShipInterface()  // NAME 5 thunk confirmed
{
}

// @0x5DDB20
void PlayerShipInterface::Activate()
{
	MFDInterface::Activate();
}

// @0x5DDB40
void PlayerShipInterface::Deactivate()
{
	MFDInterface::Deactivate();
}

// @0x5DDB60
bool PlayerShipInterface::Process_Input(int key)
{
	SpaceClientClass *sclient = (SpaceClientClass *)Client;
	switch (key - 5) {
		case 1:
			SoundLibrary::Play_2D_Sound("ButtonClick01.wav", 2);
			sclient->Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "Facing not implemented.", 0);
			return(true);
		case 2:
			SoundLibrary::Play_2D_Sound("ButtonClick01.wav", 2);
			sclient->Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "Tracking not implemented.", 0);
			return(true);
		case 3:
			SoundLibrary::Play_2D_Sound("ButtonClick01.wav", 2);
			sclient->Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "Orient not implemented.", 0);
			return(true);
	}
	return(MFDInterface::Process_Input(key));
}

// @0x5DDC20
void PlayerShipInterface::Update_Render()
{
	MFDInterface::Update_Render();
}

/*
** Reconstruction notes (O28, 2026-11-14)
** - The object: 0x5DD960-0x5DDCA0, between ui_proc.cpp (which ends at 0x5DD910) and the TLI10A panel at 0x5DDCA0; no
**   __FILE__, assert or ini name of its own, so the file and class keep neutral names (D137). Its data: the button
**   names' table 0xB84B94 and the strings 0xB84BA4-0xB84C28.
** - 0x5DD960 is exact: bind the destination button slot through a reference before constructing and
**   registering the gadget, recovering the retail names-table / button-array setup order.
** - Nothing in the client constructs it (no caller of 0x5DD960 or its thunk 0x410195): a display left in, its three
**   buttons answering 'not implemented' on chat colour 0x13.
** - The code after the members: <string>'s guarded static initialiser 0x5DDC40 (guard 0xC416FC, atexit 0x42B320, as
**   every object that includes it), then the deleting destructor's thunks for the other tables (0x5DDC70 / 0x5DDC80 /
**   0x5DDC90).
** - Unknown_68's switch is on key - 5 (cases 1 to 3): the client's lea eax, [edx - 5] before the decrements; on the
**   key itself (cases 6 to 8) VC6 subtracts 6 at once.
** - Unknown_58 / 5C / 60 only call MFDInterface's (PlayerMFDInterface has none of its own); VC6 makes each a jmp.
*/
