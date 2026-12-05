// Earth & Beyond client (reconstruction): app\client\ui_avatr.h, the avatar creation window of ui_avatr.cpp
// (RTTI AvatarCreationInterface). One definition of the class, ui_avatr.cpp's; charview.cpp held a constructor-
// only view (audit 2026-11-29, item #2).
#ifndef UI_AVATR_H  // NAME 2 builder [ui_avatr.h]: named after ui_avatr.cpp, the file that defines its class
#define UI_AVATR_H

#include "intrface.h"
#include "vector2.h"
#include "vector3.h"
#include "..\shared\avatar_desc.h"
#include "unknown_585920.h"	// UIAvatrPullClass, UIAvatrUnknown2ECStruct

class UIViewClass;
class LayerClass;
class UIMeshClass;
class CharacterViewClass;
class LoginTaskClass;
class ShipPIPClass;
class ButtonGadgetClass;
class FlashingGadgetEvent;
class GadgetClass;

class AvatarCreationInterface : public InterfaceMemberClass	// NAME 2 builder: the client's RTTI (0xB7B848: SignalBaseClass::MemberCallback<GadgetClass,AvatarCreationInterface,...>)
{
public:
	AvatarCreationInterface(UIViewClass *view, LayerClass &layer, bool keep);	// 0x553AF0 (charview.cpp's 0x679160, mode 4: keep 0)  // NAME 5 thunk confirmed [view, layer, keep, AvatarCreationInterface 5 rtti]: neutral: ctor takes (UIViewClass *, LayerClass &), 3 of 12 slots, chance 3.1e-8
	virtual ~AvatarCreationInterface();					// 0x554B50 (0x554B20 the deleting one)	// NAME 2 builder
	virtual void Update_Render();							// +0x60 0x554D60 (every frame)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x554E80 (the events: the gadgets' ids)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	void Unknown_557290();								// 0x557290 (id 4)	// NAME 1 neutral
	void Unknown_557950(int a, bool b, bool c);			// 0x557950 (the constructor: 2, 1, 0 then 0 .. 6, 1, 0)  // NAME 1 [a, b, c, Unknown_557950 1 neutral]: neutral
	void Unknown_5582A0();								// 0x5582A0 (id 1)	// NAME 1 neutral
	void Unknown_558D30(int dir);						// 0x558D30 (ids 0x26 / 0x27: 1, 2)  // NAME 1 [dir, Unknown_558D30 1 neutral]: neutral
	void Unknown_558EA0(int dir);						// 0x558EA0 (ids 0x28 / 0x29: 1, 2)  // NAME 1 [dir, Unknown_558EA0 1 neutral]: neutral
	void Unknown_559010(int dir);						// 0x559010 (ids 0x12 / 0x13: 1, 2)  // NAME 1 [dir, Unknown_559010 1 neutral]: neutral
	void Unknown_5591E0(int dir);						// 0x5591E0 (ids 0x14 / 0x15: 1, 2)  // NAME 1 [dir, Unknown_5591E0 1 neutral]: neutral
	void Unknown_559350();								// 0x559350 (id 0xF, before the next step)	// NAME 1 neutral
	void Unknown_559900();								// 0x559900 (the constructor)	// NAME 1 neutral
	void Unknown_55B9A0(int arg);						// 0x55B9A0 (ids 0x32 .. 0x34: 0, 1, 2)  // NAME 1 [arg, Unknown_55B9A0 1 neutral]: neutral
	void Unknown_555F60(int text);						// 0x555F60 (the palette's texture: 'text1' .. 'text7')  // NAME 1 [text, Unknown_555F60 1 neutral]: neutral
	void Unknown_5560E0();								// 0x5560E0 (the colour pull made)	// NAME 1 neutral
	void Unknown_556290();								// 0x556290 (the body and head pulls made)	// NAME 1 neutral
	void Unknown_556630(int tab, bool on);				// 0x556630 (a tab's gadgets and texts shown or hidden: 0 none, 1 head, 2 body)  // NAME 1 [tab, on, Unknown_556630 1 neutral]: neutral
	void Unknown_556B20(int tab);						// 0x556B20 (the tab: 0 gender, 1 head, 2 body)  // NAME 1 [tab, Unknown_556B20 1 neutral]: neutral
	void Unknown_55A550(int a, bool random, float c, float d);	// 0x55A550 (ids 0x2E .. 0x31: +-0.05 in c or d) (0x556B20: 1, 0, 0, 0 on the head tab, 0, 0, 0, 0 on the body tab)  // NAME 1 [a, b, c, d, Unknown_55A550 1 neutral, random 2 builder]: neutral
	void Unknown_55B110(int arg);						// 0x55B110 (0x556B20: 0x20, 0x2A on the body tab)  // NAME 1 [arg, Unknown_55B110 1 neutral]: neutral
	void Unknown_55B650();								// 0x55B650 (0x55B110, last)	// NAME 1 neutral
	void Unknown_55B2D0();								// 0x55B2D0 (0x556B20, the head tab)	// NAME 1 neutral
	void Unknown_556F80();								// 0x556F80	// NAME 1 neutral
	void Unknown_558170();								// 0x558170 (a random head type and scale)	// NAME 1 neutral
	void Unknown_558060();								// 0x558060 (a random point for the blend weights, kept at +0x164)	// NAME 1 neutral
	void Unknown_5571D0();								// 0x5571D0 (0x554D60's first half: the +0x1C5 flag)	// NAME 1 neutral
	void Unknown_5598A0();								// 0x5598A0 (the shared gadgets shown)	// NAME 1 neutral
	void Unknown_5598D0();								// 0x5598D0 (the shared gadgets hidden)	// NAME 1 neutral
	void Unknown_55A060(Vector2 uv); void Unknown_55A1F0(int arg);	// 0x55A060 (the blend weights from a point, kept at +0x164); 0x55A1F0 (0x554D60: 0 on the body tab, 1 on the head tab)  // NAME 1 [arg, Unknown_55A060 1 neutral, uv 2 builder, Unknown_55A1F0 1 neutral]: neutral
	void Unknown_55A960();								// 0x55A960	// NAME 1 neutral
	void Unknown_55AE50();								// 0x55AE50 (0x5560E0, last)	// NAME 1 neutral
	void Update_Gender_Text();								// 0x55AFD0 (the gender text)	// NAME 5 thunk probable; was Unknown_55AFD0
	void Unknown_55B540(int zoom);						// 0x55B540 (the head's scale: 1 smaller, 2 larger)  // NAME 1 [zoom, Unknown_55B540 1 neutral]: neutral
	void Unknown_55BAC0();								// 0x55BAC0	// NAME 1 neutral
	void Unknown_559F30();								// 0x559F30 (the destructor)	// NAME 1 neutral
	void Unknown_55BFB0();								// 0x55BFB0 (the height and weight texts)	// NAME 1 neutral
	void Unknown_55C280(FlashingGadgetEvent *event, GadgetClass *sender);	// 0x55C280 (FAIL_IFs '!event', '!gadget': the FlashingGadgetEvent handler)  // NAME 1 [sender, Unknown_55C280 1 neutral, event 2 builder]: as ui_avsel.h's
	void Unknown_Set_Palette(const char *name);		// 0x55C350 (the texture of that name onto the model's COLOR_PALETTE: ui_avatar_cust.cpp's 0x5513E0)  // NAME 1: neutral (D10); NAME 1 [name]: neutral

	UIMeshClass *Unknown084;							// +0x84 (the window's mesh)	// NAME 1 neutral
	int Unknown088;										// +0x88 (the tab, 0x556B20)	// NAME 1 neutral
	CharacterViewClass *Unknown08C;					// +0x8C	// NAME 1 neutral
	LoginTaskClass *Unknown090;					// +0x90 (the view's task)	// NAME 1 neutral
	ShipPIPClass *Unknown094;					// +0x94	// NAME 1 neutral
	ButtonGadgetClass *Unknown098[16]; ButtonGadgetClass *Unknown0D8[19]; ButtonGadgetClass *Unknown124[15];	// +0x98 / +0xD8 / +0x124 (UIAvatrParts' gadgets, by tab)	// NAME 1 neutral [Unknown0D8 1 neutral, Unknown124 1 neutral]
	UIAvatrPullClass *Unknown160;						// +0x160 (the body's pull)	// NAME 1 neutral
	Vector2 Unknown164;									// +0x164 (0x558060's point)	// NAME 1 neutral
	UIAvatrPullClass *Unknown16C;						// +0x16C (the head's pull)	// NAME 1 neutral
	Vector3 Unknown170;									// +0x170 (0x558170: the head's point X / Y and its scale Z, 0.5 .. +0x17C: 0x55B540; 0x67C340 / 0x67C380 take it as a Vector3, the constructor and 0x5582A0 set 0.5, 0.5, 1.0)	// NAME 1 neutral


	float Unknown17C;									// +0x17C	// NAME 1 neutral
	UIAvatrPullClass *Unknown180;						// +0x180 (the colour pull, 0x5560E0)	// NAME 1 neutral
	Vector2 Unknown184[7];								// +0x184 (0.5, 0.5 each; 0x67C200 fills them when the ship screen sent us back)	// NAME 1 neutral
	struct UIAvatrPartSel { int Part; int Metal; UIAvatrPartSel(int part, int metal) : Part(part), Metal(metal) {} };	// NAME 1 [Part 2 builder, Metal 2 builder, UIAvatrPartSel 2 builder, part 2 builder, metal 2 builder]: neutral (D10); the constructor's +0x1BC / +0x1C0 stores end in a scheduling barrier as an inline constructor's (0x553B94)
	UIAvatrPartSel Unknown1BC;							// +0x1BC (0x55B110: Part 0 .. 6 from the button, Metal at +0x1C0 the +0x194 object's value for it)  // NAME 1: Part / Metal by 0x55B110
	char Unknown1C4;									// +0x1C4	// NAME 1 neutral
	bool Unknown1C5;									// +0x1C5 (0x554D60)	// NAME 1 neutral
	bool Unknown1C6;									// +0x1C6	// NAME 1 neutral
	bool Unknown1C7;									// +0x1C7	// NAME 1 neutral
	bool Unknown1C8;									// +0x1C8	// NAME 1 neutral
	bool Unknown1C9;									// +0x1C9	// NAME 1 neutral
	char Unknown1CA[2];									// +0x1CA	// NAME 1 neutral
	AvatarDescriptionClass Unknown1CC;							// +0x1CC	// NAME 1 neutral
	bool Unknown2D8;									// +0x2D8	// NAME 1 neutral
	UIAvatrUnknown2ECStruct *Unknown2DC;				// +0x2DC (0x559F30 deletes the seven)	// NAME 1 neutral
	UIAvatrUnknown2ECStruct *Unknown2E0;				// +0x2E0	// NAME 1 neutral
	UIAvatrUnknown2ECStruct *Unknown2E4;				// +0x2E4	// NAME 1 neutral
	UIAvatrUnknown2ECStruct *Unknown2E8;				// +0x2E8	// NAME 1 neutral
	UIAvatrUnknown2ECStruct *Unknown2EC;				// +0x2EC (0x558170)	// NAME 1 neutral
	UIAvatrUnknown2ECStruct *Unknown2F0;				// +0x2F0	// NAME 1 neutral
	UIAvatrUnknown2ECStruct *Unknown2F4;				// +0x2F4	// NAME 1 neutral
};

#endif // UI_AVATR_H
