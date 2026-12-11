// Earth & Beyond client (reconstruction): app\client\ui_avatar_cust.h, the starbase's avatar customisation window of
// ui_avatar_cust.cpp (this header's name is provisional, NAME 1). Notes at the end of ui_avatar_cust.cpp.
#ifndef UI_AVATAR_CUST_H  // NAME 1 [ui_avatar_cust.h]: provisional header name for ui_avatar_cust.cpp
#define UI_AVATAR_CUST_H

#include "sclient.h"
#include "matrix3d.h"
#include "vector2.h"
#include "..\shared\money.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\packets\pkrecustomize.h"

class StarbaseViewClass;
class UIViewClass;
class LayerClass;
class GadgetClass;
class UIMeshBttnClass;		// gd_uimesh.h's (Buttons[40] at +0x1CC)  // NAME 2 builder
class FlashingGadgetEvent;
class ShipPIPClass;	// ship_pip.h
class AvatarClass;	// avatar.h
class UIAvatrUnknown2ECStruct;
class UIAvatrPullClass;

enum AvatarCustMode	// NAME 2 builder
{
	CUST_MODE_HEAD = 1,	// NAME 2 builder
	CUST_MODE_BODY = 2,	// NAME 2 builder
	CUST_MODE_NONE = 3,	// NAME 2 builder
};
enum AvatarCustButtonId	// NAME 2 builder: preserves 0x0F and 0x1F gaps
{
	AVCUST_BTN_HEAD_MODE = 1,	// NAME 2 builder
	AVCUST_BTN_BODY_MODE = 2,	// NAME 2 builder
	AVCUST_BTN_TURN = 3,	// NAME 2 builder
	AVCUST_BTN_PAN = 8,	// NAME 2 builder
	AVCUST_BTN_CONFIRM = 0x0D,	// NAME 2 builder
	AVCUST_BTN_CANCEL = 0x0E,	// NAME 2 builder
	AVCUST_BTN_HAIR_LEFT = 0x10,	// NAME 2 builder
	AVCUST_BTN_HAIR_RIGHT = 0x11,	// NAME 2 builder
	AVCUST_BTN_BEARD_LEFT = 0x12,	// NAME 2 builder
	AVCUST_BTN_BEARD_RIGHT = 0x13,	// NAME 2 builder
	AVCUST_BTN_TATTOO_LEFT = 0x14,	// NAME 2 builder
	AVCUST_BTN_TATTOO_RIGHT = 0x15,	// NAME 2 builder
	AVCUST_BTN_EYE_LEFT = 0x16,	// NAME 2 builder
	AVCUST_BTN_EYE_RIGHT = 0x17,	// NAME 2 builder
	AVCUST_BTN_EAR_LEFT = 0x18,	// NAME 2 builder
	AVCUST_BTN_EAR_RIGHT = 0x19,	// NAME 2 builder
	AVCUST_BTN_HAIR_COLOR = 0x1A,	// NAME 2 builder
	AVCUST_BTN_EYE_COLOR = 0x1B,	// NAME 2 builder
	AVCUST_BTN_SKIN_COLOR = 0x1C,	// NAME 2 builder
	AVCUST_BTN_BODY_TYPE_LEFT = 0x20,	// NAME 2 builder
	AVCUST_BTN_BODY_TYPE_RIGHT = 0x21,	// NAME 2 builder
	AVCUST_BTN_PANTS_TYPE_LEFT = 0x22,	// NAME 2 builder
	AVCUST_BTN_PANTS_TYPE_RIGHT = 0x23,	// NAME 2 builder
	AVCUST_BTN_SHIRT_PRIMARY_COLOR = 0x24,	// NAME 2 builder
	AVCUST_BTN_SHIRT_SECONDARY_COLOR = 0x25,	// NAME 2 builder
	AVCUST_BTN_PANTS_PRIMARY_COLOR = 0x26,	// NAME 2 builder
	AVCUST_BTN_PANTS_SECONDARY_COLOR = 0x27,	// NAME 2 builder
	AVCUST_BTN_METAL_CHROME = 0x28,	// NAME 2 builder
	AVCUST_BTN_METAL_BRONZE = 0x29,	// NAME 2 builder
	AVCUST_BTN_METAL_COPPER = 0x2A,	// NAME 2 builder
};

// The avatar customisation window (ui_avatar_cust.cpp's __FILE__), as far as this file's functions so far use it
class StarbaseAvatarCreationInterface : public MeshInterfaceClass	// NAME 2 builder: the client's RTTI (0xB7AC88: SignalBaseClass::MemberCallback<GadgetClass,StarbaseAvatarCreationInterface,...>, the FlashingGadgetEvent handler 0x551320's)
{
public:
	StarbaseAvatarCreationInterface(UIViewClass *view, LayerClass &layer);	// 0x54B7B0 (0x3D0 bytes; the starbase view's 0x69F8F0 passes itself and its +0x7C)  // NAME 5 thunk probable [view 1, layer 1]: what 0x69F8F0 passes
	~StarbaseAvatarCreationInterface();					// 0x54BAB0 (table 0xAEF6AC; the deleting one 0x54BA80)
	void On_Button_Flash(FlashingGadgetEvent *event, GadgetClass *sender);	// 0x551320 (FAIL_IFs '!event', '!gadget': the FlashingGadgetEvent handler)  // NAME 2 builder [event 2, sender 2]; was Unknown_551320
	virtual void One_Time();							// +0x54 0x54BD30 (InterfaceMemberClass's: Init calls it after construction)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Update_Render();							// +0x60 0x54CAE0 (every frame)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x54CBC0 (the events: the gadgets' ids)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	void Set_Tattoo_Point(float u, float v) { TattooOffset.X = u; TattooOffset.Y = v; }	// NAME 2 builder [u 2, v 2]; was Set_Unknown30C
	void Update_Head_Pull(int arg);						// 0x54F390 (0x54CAE0 in mode 1: 1; the head pull dragged: its point +0x30C)  // NAME 3 agree qwen+sonnet [arg 1 neutral]; was Unknown_54F390: neutral
protected:
	void Update_Color();								// 0x54FAA0 (0x54CAE0: the colour pull dragged, the part's colour from the palette)  // NAME 5 thunk confirmed; was Unknown_54FAA0
public:
	void Set_Palette_Texture(int text);					// 0x54D720 (the palette's texture: 'text1' .. 'text7', as ui_avatr.cpp's 0x555F60)  // NAME 2 builder [text 2]; was Unknown_54D720
	void Create_Color_Pull();							// 0x54D8A0 (the colour pull made, +0x31C; as ui_avatr.cpp's 0x5560E0)  // NAME 2 builder; was Unknown_54D8A0
	void Create_Head_Pull();							// 0x54DA50 (the head pull made, +0x308; as ui_avatr.cpp's 0x556290)  // NAME 2 builder; was Unknown_54DA50
	void Select_Mode(int mode);							// 0x54DFE0 (the mode +0xB0: 1 the head, 2 the clothes; the palette helper 0x5513E0 inlined)  // NAME 2 builder [mode 3 agree]; was Unknown_54DFE0
	void Update_Held_Buttons();							// 0x54E3C0  // NAME 2 builder; was Unknown_54E3C0
	void Update_Dialog_State();							// 0x54E610 (0x54E3C0, then the gadgets hidden while the view's +0x34 is active)  // NAME 2 builder; was Unknown_54E610
	void Destroy_Choosers();							// 0x54F2B0 (+0x368..+0x378 deleted)  // NAME 2 builder; was Unknown_54F2B0
	void Create_Choosers();								// 0x54EEC0 (+0x368..+0x378 made: hair, beard, tattoo, goggle, ear)  // NAME 2 builder; was Unknown_54EEC0
	void Move_Head_Pull(int unused, bool random, float du, float dv);	// 0x54F6F0 (the head pull's point +0x30C moved by du, dv in 0..1, or a random one; the avatar's tattoo offset from it; 0x550550: 1, 0, 0, 0)  // NAME 2 builder [unused 1 neutral, random 2, du 2, dv 2]; was Unknown_54F6F0
	void Update_Facial_Feature();						// 0x5502F0 (the tattoo's FacialFeature: the head pull shown when it moves, the zoom's largest +0x318)  // NAME 2 builder; was Unknown_5502F0
	void Zoom_Tattoo(int dir);							// 0x550550 (the zoom +0x314 a thirtieth out (1) or in (2), between 0.5 and +0x318; the zoom buttons +0x238 / +0x23C)  // NAME 2 builder [dir 2]; was Unknown_550550
	void Cycle_Body_Type(int dir);						// 0x54E690 (the body type one on (2) or back (1), of three)  // NAME 2 builder [dir 2]; was Unknown_54E690
	void Cycle_Pants_Type(int dir);						// 0x54E7F0 (the pants type one on (2) or back (1), of three)  // NAME 2 builder [dir 2]; was Unknown_54E7F0
	void Cycle_Beard(int dir);							// 0x54EAD0 (+0x36C one on (1) or back, its value onto the avatar)  // NAME 2 builder [dir 2]; was Unknown_54EAD0
	void Update_Color_Pull();							// 0x54FFC0  // NAME 2 builder; was Unknown_54FFC0
	void Select_Color_Part(int id);						// 0x550140 (the part buttons 0x1A-0x1C, 0x24-0x27: the part +0x358, a metal's +0x35C)  // NAME 2 builder [id 2]; was Unknown_550140
	void Cycle_Hair(int dir);							// 0x54E950 (+0x368 one on (1) or back, skipping 0 for Gender 1, its value onto the avatar)  // NAME 2 builder [dir 2]; was Unknown_54E950
	void Show_Mode_Gadgets(int mode, bool on);			// 0x54DC20 (0x54EE40 / 0x54EE80: the mode +0xB0, shown or not)  // NAME 2 builder [mode 3 agree, on 2]; was Unknown_54DC20
	void Show_Active_Mode();							// 0x54EE40 (no direct caller: a table's; 0x54DC20 with the mode, on, and +0xB8 shown)  // NAME 2 builder; was Unknown_54EE40
	void Hide_Active_Mode();							// 0x54EE80 (as 0x54EE40, off)  // NAME 2 builder; was Unknown_54EE80
	void Update_Buttons();								// 0x550670 (the mode and part buttons' state)  // NAME 2 builder; was Unknown_550670
	void Set_Metal(int value);							// 0x550970  // NAME 2 builder [value 2]; was Unknown_550970
	void Update_Recustomization_Cost();					// 0x551BF0 (the cost of the changes: recustomization_cost.cpp's 0x8493F0)  // NAME 2 builder; was Unknown_551BF0
	void Rotate_Metal_Buttons();						// 0x550A10 (the three metal models turn, the mesh's bones follow)  // NAME 2 builder; was Unknown_550A10
	void Apply_Recustomization();						// 0x54EC30 (0x551A80, on the confirmation's first button)  // NAME 2 builder; was Unknown_54EC30
	void Set_Palette(const char *name);					// 0x5513E0 (the texture of that name onto the mesh's COLOR_PALETTE)  // NAME 2 builder [name 2]; was Unknown_5513E0
	void Update_Cost_Text(bool any);					// 0x551520 (the credits and cost texts)  // NAME 2 builder [any 2]; was Unknown_551520
protected:
	void Display_Confirmation();						// 0x551900 (the confirmation box)  // NAME 5 thunk probable; was Unknown_551900
public:
	void Update_Confirmation();							// 0x551A80 (the boxes' answers)  // NAME 2 builder; was Unknown_551A80
	void Show_All_Gadgets(bool on);						// 0x551B20 (every gadget shown or hidden)  // NAME 2 builder [on 2]; was Unknown_551B20
	void Set_Recustomization_Cost(const RecustomizationCostClass &cost);	// 0x551C40 (the costs kept, +0x3CC set)  // NAME 2 builder [cost 3 agree]; was Unknown_551C40
	void Request_Recustomization_Cost();				// 0x551C80 (STARBASE_REQUEST, action 10)  // NAME 2 builder; was Unknown_551C80
	void Unknown_551300();								// 0x551300 (an empty body, `ret`; no caller)  // NAME 1: neutral

	LayerClass *Layer;									// +0xAC (the constructor's layer)  // NAME 2 builder; was Unknown0AC
	int CurrentMode;									// +0xB0 (the mode: 1, 2)  // NAME 2 builder; was Unknown0B0
	StarbaseViewClass *StarbaseView;							// +0xB4 (its Client's EnvironmentMapManager; 0x551A80 calls 0x69F440)	// NAME 3 agree qwen+sonnet; was Unknown0B4
	ShipPIPClass *ShipPip;					// +0xB8 (ship_pip.cpp's gadget)	// NAME 3 agree qwen+sonnet; was Unknown0B8
	RefCountPtr<AvatarClass> Avatar;	// +0xBC (a RefCountPtr: the destructor 0x54BAB0 releases it twice, by hand and as a member)	// NAME 3 agree qwen+sonnet; was Unknown0BC
	AvatarDescriptionClass OriginalDesc;				// +0xC0 (the old look: 0x551BF0)  // NAME 2 builder; was Unknown0C0
	UIMeshBttnClass *Buttons[40];						// +0x1CC (UIAvatarCustParts' 40 gadgets: 0..13 shared, 14..28 head, 29..39 body)  // NAME 2 builder; was Unknown1CC/Unknown204/Unknown240
	Matrix3D MetalTransforms[3];						// +0x26C (the models' turning frames; the constructor's loop)  // NAME 2 builder; was Unknown26C
	UIAvatrPullClass *Unknown2FC;			// +0x2FC
	Vector2 Unknown300;									// +0x300 (0.5, 0.5)
	UIAvatrPullClass *HeadPull;			// +0x308	// NAME 3 agree qwen+sonnet; was Unknown308
	Vector3 TattooOffset;								// +0x30C (the tattoo offset u, v and the zoom +0x314 (0x550550): 0x54BD30 copies the avatar's Tattoo_Offset in)  // NAME 2 builder; was Unknown30C
	float MaxZoom;									// +0x318 (the zoom's largest)	// NAME 3 agree qwen+sonnet; was Unknown318

	UIAvatrPullClass *ColorPull;			// +0x31C	// NAME 3 agree qwen+sonnet; was Unknown31C
	Vector2 ColorOffsets[NUM_COLOR_PARTS];					// +0x320 (0.5, 0.5 each: the constructor's loop)  // NAME 2 builder; was UIAvatarCustPairStruct
	int CurrentPart;										// +0x358 (the part, 0-6)	// NAME 3 agree qwen+sonnet; was Unknown358
	int MetalIndex;										// +0x35C	// NAME 3 agree qwen+sonnet; was Unknown35C
	bool Unknown360;									// +0x360
	bool GadgetsHidden;									// +0x361 (0x54E610: set while the gadgets are hidden)	// NAME 3 agree qwen+sonnet; was Unknown361
	bool Unknown362;									// +0x362
	bool Unknown363;									// +0x363
	bool Unknown364;									// +0x364
	bool Unknown365;									// +0x365
	char Unknown366[0x368 - 0x366];						// +0x366
	UIAvatrUnknown2ECStruct *HairChooser;			// +0x368	// NAME 3 agree qwen+sonnet; was Unknown368
	UIAvatrUnknown2ECStruct *BeardChooser;			// +0x36C	// NAME 3 agree qwen+sonnet; was Unknown36C
	UIAvatrUnknown2ECStruct *TattooChooser;			// +0x370	// NAME 3 agree qwen+sonnet; was Unknown370
	UIAvatrUnknown2ECStruct *GoggleChooser;			// +0x374	// NAME 3 agree qwen+sonnet; was Unknown374
	UIAvatrUnknown2ECStruct *EarChooser;			// +0x378	// NAME 3 agree qwen+sonnet; was Unknown378
	char Unknown37C[0x380 - 0x37C];						// +0x37C
	MoneyType Credits;								// +0x380 (the credits: the AuxData's Money)	// NAME 3 agree qwen+sonnet; was Unknown380
	MoneyType TotalCost;								// +0x388 (the changes' cost)  // NAME 2 builder; was Unknown388
	RecustomizationCostClass CostTable;					// +0x390 (the costs per slot: 0x551C40)  // NAME 2 builder; was Unknown390
	bool CostsLoaded;									// +0x3CC (set once the costs are in)  // NAME 2 builder; was Unknown3CC
};

#endif // UI_AVATAR_CUST_H
