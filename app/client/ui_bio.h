// Earth & Beyond client (reconstruction): app\client\ui_bio.h, the character info window's bio tab (interim placement,
// D137: the client's object is not known, it has no __FILE__ string; linked between ui_avsel.obj and ui_buff.obj, its
// string file 'fa_bio.ini'; header and file name provisional, NAME 1). Laid out from the constructor 0x5603E0 and the
// destructor 0x560660.
#ifndef UI_BIO_H  // NAME 1 [ui_bio.h]: provisional header name (the string file 'fa_bio.ini')
#define UI_BIO_H

#include "sclient.h"

class GadgetSlider;	// gd_slider.cpp's slider (+0xAC)

// The bio tab (0xB0 bytes, tables 0xAEFC84 / 0xAEFC78 / 0xAEFC6C; 0x5738B0 makes it, the fourth of the character info
// window's tabs): a 'TSI10A' mesh, the strings of 'fa_bio.ini', a slider (gadget 1) and a 0x674260 gadget (2)
class BioInterface : public MeshInterfaceClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	BioInterface(SpaceClientClass *client);						// 0x5603E0 (0xB0 bytes; slot 0x560630)  // NAME 3 agree qwen+sonnet [client]: what the base's 0x5BB320 takes
	virtual ~BioInterface();								// 0x560660
	virtual void One_Time();							// 0x560740 (InterfaceMemberClass's: slot +0x10)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x560760 (the font for the mesh, when not active)	// NAME 5 thunk probable: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x5607A0 (the font taken off, when active)	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// 0x5607E0 (the base's)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x560800 (keys 1 and 2)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual

	GadgetSlider *Slider;							// +0xAC (the destructor takes its model off)	// NAME 3 agree qwen+sonnet; was UnknownAC
};

#endif // UI_BIO_H
