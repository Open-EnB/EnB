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
class UIMeshBttnClass;
class FlashingGadgetEvent;
class GadgetClass;

enum AvatarCreationTab	// NAME 2 builder
{
	TAB_GENDER = 0,	// NAME 2 builder
	TAB_HEAD = 1,	// NAME 2 builder
	TAB_BODY = 2,	// NAME 2 builder
	TAB_NONE = 3,	// NAME 2 builder
};
enum AvatarMorphPullKind	// NAME 2 builder
{
	MORPH_PULL_BODY = 0,	// NAME 2 builder
	MORPH_PULL_HEAD = 1,	// NAME 2 builder
};
enum AvatarCreationButtonId	// NAME 2 builder: preserves 0x11 and 0x25 gaps
{
	AVATR_BTN_GENDER_TAB = 1,	// NAME 2 builder
	AVATR_BTN_HEAD_TAB = 2,	// NAME 2 builder
	AVATR_BTN_BODY_TAB = 3,	// NAME 2 builder
	AVATR_BTN_RANDOM = 4,	// NAME 2 builder
	AVATR_BTN_TURN = 5,	// NAME 2 builder
	AVATR_BTN_TURN_LEFT = 6,	// NAME 2 builder
	AVATR_BTN_TURN_RIGHT = 7,	// NAME 2 builder
	AVATR_BTN_ZOOM_IN = 8,	// NAME 2 builder
	AVATR_BTN_ZOOM_OUT = 9,	// NAME 2 builder
	AVATR_BTN_PAN = 0x0A,	// NAME 2 builder
	AVATR_BTN_CONFIRM = 0x0F,	// NAME 2 builder
	AVATR_BTN_EXIT = 0x10,	// NAME 2 builder
	AVATR_BTN_HAIR_LEFT = 0x12,	// NAME 2 builder
	AVATR_BTN_HAIR_RIGHT = 0x13,	// NAME 2 builder
	AVATR_BTN_BEARD_LEFT = 0x14,	// NAME 2 builder
	AVATR_BTN_BEARD_RIGHT = 0x15,	// NAME 2 builder
	AVATR_BTN_HEAD_LEFT = 0x16,	// NAME 2 builder
	AVATR_BTN_HEAD_RIGHT = 0x17,	// NAME 2 builder
	AVATR_BTN_FACE_LEFT = 0x18,	// NAME 2 builder
	AVATR_BTN_FACE_RIGHT = 0x19,	// NAME 2 builder
	AVATR_BTN_TATTOO_LEFT = 0x1A,	// NAME 2 builder
	AVATR_BTN_TATTOO_RIGHT = 0x1B,	// NAME 2 builder
	AVATR_BTN_EYE_LEFT = 0x1C,	// NAME 2 builder
	AVATR_BTN_EYE_RIGHT = 0x1D,	// NAME 2 builder
	AVATR_BTN_EAR_LEFT = 0x1E,	// NAME 2 builder
	AVATR_BTN_EAR_RIGHT = 0x1F,	// NAME 2 builder
	AVATR_BTN_HAIR_COLOR = 0x20,	// NAME 2 builder
	AVATR_BTN_EYE_COLOR = 0x21,	// NAME 2 builder
	AVATR_BTN_SKIN_COLOR = 0x22,	// NAME 2 builder
	AVATR_BTN_BODY_TYPE_LEFT = 0x26,	// NAME 2 builder
	AVATR_BTN_BODY_TYPE_RIGHT = 0x27,	// NAME 2 builder
	AVATR_BTN_PANTS_TYPE_LEFT = 0x28,	// NAME 2 builder
	AVATR_BTN_PANTS_TYPE_RIGHT = 0x29,	// NAME 2 builder
	AVATR_BTN_SHIRT_PRIMARY_COLOR = 0x2A,	// NAME 2 builder
	AVATR_BTN_SHIRT_SECONDARY_COLOR = 0x2B,	// NAME 2 builder
	AVATR_BTN_PANTS_PRIMARY_COLOR = 0x2C,	// NAME 2 builder
	AVATR_BTN_PANTS_SECONDARY_COLOR = 0x2D,	// NAME 2 builder
	AVATR_BTN_MOVE_UP = 0x2E,	// NAME 2 builder
	AVATR_BTN_MOVE_DOWN = 0x2F,	// NAME 2 builder
	AVATR_BTN_MOVE_LEFT = 0x30,	// NAME 2 builder
	AVATR_BTN_MOVE_RIGHT = 0x31,	// NAME 2 builder
	AVATR_BTN_METAL_CHROME = 0x32,	// NAME 2 builder
	AVATR_BTN_METAL_BRONZE = 0x33,	// NAME 2 builder
	AVATR_BTN_METAL_COPPER = 0x34,	// NAME 2 builder
	AVATR_BTN_OPTION = 0x3A,	// NAME 2 builder
};

class AvatarCreationInterface : public InterfaceMemberClass	// NAME 2 builder: the client's RTTI (0xB7B848: SignalBaseClass::MemberCallback<GadgetClass,AvatarCreationInterface,...>)
{
public:
	AvatarCreationInterface(UIViewClass *view, LayerClass &layer, bool keep);	// 0x553AF0 (charview.cpp's 0x679160, mode 4: keep 0)  // NAME 5 thunk confirmed [view, layer, keep, AvatarCreationInterface 5 rtti]: neutral: ctor takes (UIViewClass *, LayerClass &), 3 of 12 slots, chance 3.1e-8
	virtual ~AvatarCreationInterface();					// 0x554B50 (0x554B20 the deleting one)	// NAME 2 builder
	virtual void Update_Render();							// +0x60 0x554D60 (every frame)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x554E80 (the events: the gadgets' ids)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
protected:
	void Randomize_Avatar();							// 0x557290 (id 4)  // NAME 5 thunk probable; was Unknown_557290
public:
	void Apply_Part_Color(int which, bool keep, bool stored);	// 0x557950 (the constructor: 2, 1, 0 then 0 .. 6, 1, 0)  // NAME 2 builder [which 2, keep 2, stored 2]; was Unknown_557950
private:
	void Switch_Gender();								// 0x5582A0 (id 1)  // NAME 5 thunk probable; was Unknown_5582A0
public:
	void Cycle_Body_Type(int dir);						// 0x558D30 (ids 0x26 / 0x27: 1, 2)  // NAME 2 builder [dir 2]; was Unknown_558D30
	void Cycle_Pants_Type(int dir);						// 0x558EA0 (ids 0x28 / 0x29: 1, 2)  // NAME 2 builder [dir 2]; was Unknown_558EA0
	void Cycle_Hair(int dir);							// 0x559010 (ids 0x12 / 0x13: 1, 2)  // NAME 2 builder [dir 2]; was Unknown_559010
	void Cycle_Beard(int dir);							// 0x5591E0 (ids 0x14 / 0x15: 1, 2)  // NAME 2 builder [dir 2]; was Unknown_5591E0
	void Save_Description();							// 0x559350 (id 0xF, before the next step)  // NAME 2 builder; was Unknown_559350
	void Create_Choosers();								// 0x559900 (the constructor)  // NAME 2 builder; was Unknown_559900
	void Set_Metal(int metal);							// 0x55B9A0 (ids 0x32 .. 0x34: 0, 1, 2)  // NAME 2 builder [metal 2]; was Unknown_55B9A0
	void Set_Palette_Texture(int text);					// 0x555F60 (the palette's texture: 'text1' .. 'text7')  // NAME 2 builder [text 2]; was Unknown_555F60
	void Create_Color_Pull();							// 0x5560E0 (the colour pull made)  // NAME 2 builder; was Unknown_5560E0
	void Create_Morph_Pulls();							// 0x556290 (the body and head pulls made)  // NAME 2 builder; was Unknown_556290
	void Show_Tab_Gadgets(int tab, bool on);			// 0x556630 (a tab's gadgets and texts shown or hidden: 0 none, 1 head, 2 body)  // NAME 2 builder [tab 2, on 2]; was Unknown_556630
	void Select_Tab(int tab);							// 0x556B20 (the tab: 0 gender, 1 head, 2 body)  // NAME 2 builder [tab 2]; was Unknown_556B20
	void Move_Pull(int which, bool random, float dx, float dy);	// 0x55A550 (ids 0x2E .. 0x31: +-0.05 in dx or dy) (0x556B20: 1, 0, 0, 0 on the head tab, 0, 0, 0, 0 on the body tab)  // NAME 2 builder [which 2, random 2, dx 2, dy 2]; was Unknown_55A550
	void Select_Color_Part(int id);						// 0x55B110 (0x556B20: 0x20, 0x2A on the body tab)  // NAME 2 builder [id 2]; was Unknown_55B110
	void Update_Buttons();								// 0x55B650 (0x55B110, last)  // NAME 2 builder; was Unknown_55B650
	void Update_Facial_Feature();						// 0x55B2D0 (0x556B20, the head tab)  // NAME 2 builder; was Unknown_55B2D0
	void Update_Held_Buttons();							// 0x556F80  // NAME 2 builder; was Unknown_556F80
	void Randomize_Head();								// 0x558170 (a random head type and scale)  // NAME 2 builder; was Unknown_558170
	void Randomize_Body();								// 0x558060 (a random point for the blend weights, kept at +0x164)  // NAME 2 builder; was Unknown_558060
	void Update_Dialog_State();							// 0x5571D0 (0x554D60's first half: the +0x1C5 flag)  // NAME 2 builder; was Unknown_5571D0
	void Show_Shared_Gadgets();							// 0x5598A0 (the shared gadgets shown)  // NAME 2 builder; was Unknown_5598A0
	void Hide_Shared_Gadgets();							// 0x5598D0 (the shared gadgets hidden)  // NAME 2 builder; was Unknown_5598D0
	void Apply_Body_Morph(Vector2 uv); void Update_Morph_Pull(int which);	// 0x55A060 / 0x55A1F0  // NAME 2 builder [Apply_Body_Morph 2, uv 2, Update_Morph_Pull 2, which 2]; was Unknown_55A060 / Unknown_55A1F0
protected:
	void Update_Color();								// 0x55A960  // NAME 5 thunk confirmed; was Unknown_55A960
public:
	void Update_Color_Pull();							// 0x55AE50 (0x5560E0, last)  // NAME 2 builder; was Unknown_55AE50
	protected: void Update_Gender_Text(); public:								// 0x55AFD0 (the gender text)	// NAME 5 thunk probable; was Unknown_55AFD0
	void Zoom_Tattoo(int zoom);							// 0x55B540 (the head's scale: 1 smaller, 2 larger)  // NAME 2 builder [zoom 2]; was Unknown_55B540
	void Rotate_Metal_Buttons();						// 0x55BAC0  // NAME 2 builder; was Unknown_55BAC0
	void Destroy_Choosers();							// 0x559F30 (the destructor)  // NAME 2 builder; was Unknown_559F30
	void Update_Morph_Text();							// 0x55BFB0 (the height and weight texts)  // NAME 2 builder; was Unknown_55BFB0
	void On_Button_Flash(FlashingGadgetEvent *event, GadgetClass *sender);	// 0x55C280 (FAIL_IFs '!event', '!gadget': the FlashingGadgetEvent handler)  // NAME 2 builder [event 2, sender 2]; was Unknown_55C280
	void Set_Palette(const char *name);					// 0x55C350 (the texture of that name onto the model's COLOR_PALETTE: ui_avatar_cust.cpp's 0x5513E0)  // NAME 2 builder [name 2]; was Unknown_Set_Palette

	LayerClass *Layer;									// +0x84 (the constructor's layer)  // NAME 2 builder; was Unknown084
	int CurrentTab;										// +0x88 (the tab, 0x556B20)  // NAME 2 builder; was Unknown088
	CharacterViewClass *CharacterView;					// +0x8C  // NAME 2 builder; was Unknown08C
	LoginTaskClass *LoginTask;							// +0x90 (the view's task)  // NAME 2 builder; was Unknown090
	ShipPIPClass *ShipPip;								// +0x94  // NAME 2 builder; was Unknown094
	UIMeshBttnClass *Buttons[50];						// +0x98 (UIAvatrParts' 50 gadgets: 0..15 shared, 16..34 head, 35..49 body)  // NAME 2 builder; was Unknown098/Unknown0D8/Unknown124
	UIAvatrPullClass *BodyPull;							// +0x160 (the body's pull)  // NAME 2 builder; was Unknown160
	Vector2 BodyMorphPoint;								// +0x164 (0x558060's point)  // NAME 2 builder; was Unknown164
	UIAvatrPullClass *HeadPull;							// +0x16C (the head's pull)  // NAME 2 builder; was Unknown16C
	Vector3 TattooOffset;								// +0x170 (0x558170: the head's point X / Y and its scale Z, 0.5 .. MaxZoom: 0x55B540; 0x67C340 / 0x67C380 take it as a Vector3)  // NAME 2 builder; was Unknown170


	float MaxZoom;										// +0x17C  // NAME 2 builder; was Unknown17C
	UIAvatrPullClass *ColorPull;						// +0x180 (the colour pull, 0x5560E0)  // NAME 2 builder; was Unknown180
	Vector2 ColorOffsets[NUM_COLOR_PARTS];				// +0x184 (0.5, 0.5 each; 0x67C200 fills them when the ship screen sent us back)  // NAME 2 builder; was Unknown184
	struct UIAvatrPartSel { int Part; int Metal; UIAvatrPartSel(int part, int metal) : Part(part), Metal(metal) {} };	// NAME 1 [Part 2 builder, Metal 2 builder, UIAvatrPartSel 2 builder, part 2 builder, metal 2 builder]: neutral (D10); the constructor's +0x1BC / +0x1C0 stores end in a scheduling barrier as an inline constructor's (0x553B94)
	UIAvatrPartSel PartSelection;						// +0x1BC (0x55B110: Part 0 .. 6 from the button, Metal at +0x1C0)  // NAME 2 builder; was Unknown1BC
	char Unknown1C4;									// +0x1C4	// NAME 1 neutral
	bool Unknown1C5;									// +0x1C5 (0x554D60)	// NAME 1 neutral
	bool Unknown1C6;									// +0x1C6	// NAME 1 neutral
	bool Unknown1C7;									// +0x1C7	// NAME 1 neutral
	bool Unknown1C8;									// +0x1C8	// NAME 1 neutral
	bool Unknown1C9;									// +0x1C9	// NAME 1 neutral
	char Unknown1CA[2];									// +0x1CA	// NAME 1 neutral
	AvatarDescriptionClass SavedOtherGenderDesc;		// +0x1CC  // NAME 2 builder; was Unknown1CC
	bool HasSavedOtherGender;							// +0x2D8  // NAME 2 builder; was Unknown2D8
	UIAvatrUnknown2ECStruct *HeadChooser;				// +0x2DC (0x559F30 deletes the seven)  // NAME 2 builder; was Unknown2DC
	UIAvatrUnknown2ECStruct *HairChooser;				// +0x2E0  // NAME 2 builder; was Unknown2E0
	UIAvatrUnknown2ECStruct *BeardChooser;				// +0x2E4  // NAME 2 builder; was Unknown2E4
	UIAvatrUnknown2ECStruct *FaceChooser;				// +0x2E8  // NAME 2 builder; was Unknown2E8
	UIAvatrUnknown2ECStruct *TattooChooser;				// +0x2EC (0x558170)  // NAME 2 builder; was Unknown2EC
	UIAvatrUnknown2ECStruct *GoggleChooser;				// +0x2F0  // NAME 2 builder; was Unknown2F0
	UIAvatrUnknown2ECStruct *EarChooser;				// +0x2F4  // NAME 2 builder; was Unknown2F4
};

#endif // UI_AVATR_H
