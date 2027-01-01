// Earth & Beyond client (reconstruction): app\client\ui_ship_cust.h, the starbase's buy-ship window of ui_ship_cust.cpp
// (this header's name is provisional, NAME 1). Notes at the end of ui_ship_cust.cpp.
#ifndef UI_SHIP_CUST_H  // NAME 1 [ui_ship_cust.h]: provisional header name for ui_ship_cust.cpp
#define UI_SHIP_CUST_H

#include <map>
#include "sclient.h"
#include "ui_shipcust.h"
#include "matrix3d.h"
#include "vector2.h"
#include "..\shared\money.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\packets\pkrecustomize.h"

class StarbaseViewClass;
class UIViewClass;
class ShipPIPClass;
class LayerClass;
class UIAvatrPullClass;
class FontSysEditGadget;
class TextureClass;
class GadgetClass;
class FlashingGadgetEvent;
class DecalLibraryClass;
class ShipCustomizationDesc;
class ShipRecustomizationCostClass;
class Vector3;

// What the window's gadget map holds for an id (0x18 bytes; 0x61ADA0 fills it): ui_shipcust.h's ShipCustGadgetStruct's
// layout, but its own type: the client's map templates of this file (0x618570, 0x61F760-0x620B30) use their own _Nil
// and _Nilrefs (0xBE5E28 / 0xBE5E24), apart from ui_shipcust.cpp's copies (0x622A60, 0x628A70-0x62A600)
struct StarbaseShipCustGadgetStruct	// NAME 1: neutral (D10)
{
	GadgetClass *Gadget;								// +0x00  // NAME 3 agree qwen+sonnet: as ui_shipcust.h's
	int Id;												// +0x04 (the key again)  // NAME 3 agree qwen+sonnet: as ui_shipcust.h's
	const char *Name;									// +0x08 the model's sub-object  // NAME 3 agree qwen+sonnet: as ui_shipcust.h's
	const char *Style;									// +0x0C its text's font style  // NAME 3 agree qwen+sonnet: as ui_shipcust.h's
	short Key;											// +0x10 its key  // NAME 3 agree qwen+sonnet: as ui_shipcust.h's
	short Group;										// +0x12 a radio group (0: the tabs)  // NAME 3 agree qwen+sonnet: as ui_shipcust.h's
	bool Selected;										// +0x14  // NAME 1: as ui_shipcust.h's
};

// The starbase's ship customisation window (the buy-ship pages 'fa_buy_ship01_ini' ..), as far as this file's
// functions so far use it. Its first base is the starbase windows' interface base (0xAC bytes, as
// ui_avatar_cust.cpp's StarbaseAvatarCreationInterface), its second the ship being edited (ui_shipcust.h's
// Unknown620D20Class, at +0xAC: these functions call its 0x6211D0 / 0x621390 with ecx = this + 0xAC).
class StarbaseShipCustomizeInterface : public MeshInterfaceClass, public Unknown620D20Class	// NAME 2 builder: the client's RTTI (0xB89BB0, among this file's strings: SignalBaseClass::MemberCallback<GadgetClass,StarbaseShipCustomizeInterface,...>, the FlashingGadgetEvent handler's)
{
public:
	StarbaseShipCustomizeInterface(UIViewClass *view, LayerClass &layer);	// 0x6181B0 ('BUY_SHIP01'; sbaseview.cpp's 0x69F8F0)  // NAME 5 thunk probable [view 1, layer 1]: as ui_avatar_cust.cpp's
	virtual ~StarbaseShipCustomizeInterface();			// 0x6186A0 (the deleting one 0x618540)
	virtual void One_Time();							// +0x54 0x618CA0 (after construction: the description from the avatar, the preview, the decal library, page 0)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Update_Render();							// 0x6193A0 (every frame, then MeshInterfaceClass's 0x5BB660)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x619470 (the events: the gadgets' ids)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	void Process_Frame_Input();								// 0x61A4D0 (the frame: held buttons, a tab change, leaving; G_ASSERT l.712: as ui_shipcust.cpp's 0x624270)  // NAME 2 builder; was Unknown_61A4D0: held buttons, a tab change, leaving
	protected: void Enable_Buttons(bool on); public:	// 0x61AC20 (the gadgets on or off, their texts dimmed: as ui_shipcust.cpp's 0x6249D0)	// NAME 5 thunk confirmed [on]; was Unknown_61AC20: Enable_Buttons 4 of 6 role slots land, chance 2.8e-9 (LX 2026-12-04)
	void Set_Style_Visible(const char *style, bool on);	// 0x61AD30 (a style shown or hidden: as 0x624AE0)  // NAME 2 builder [style 2, on 2]; was Unknown_61AD30
	void Add_Button(int id, const char *name, const char *style, short key, short group);	// 0x61ADA0 (a button of the model's sub-object into the map: as 0x624B50)  // NAME 2 builder [id 2, name 2, style 2, key 2, group 2]; was Unknown_61ADA0
	void Rebuild_Ship();								// 0x61AFC0 (the ship rebuilt and handed to the preview, then priced: as ui_shipcust.cpp's 0x624D70)  // NAME 2 builder; was Unknown_61AFC0
	void Clear_Buttons();								// 0x61AF50 (the map emptied: as 0x624D00)  // NAME 2 builder; was Unknown_61AF50
	void Apply_Part_Colors();								// 0x61B0F0 (the parts' colours onto the model, then 0x61F180)  // NAME 2 builder; was Unknown_61B0F0: as the sibling ShipCustomizeInterface's
	void Apply_Insignia();								// 0x61B130 (the insignia onto the model, then 0x61F180)  // NAME 2 builder; was Unknown_61B130: as the sibling's
	void Set_Color_Position(Vector2 uv);					// 0x61B510 (the colour's palette position: as 0x6251F0)  // NAME 2 builder [uv 2]; was Unknown_61B510
	void Place_Color_Pull();								// 0x61B580 (the pull to the colour's palette position: as ui_shipcust.cpp's 0x625260)  // NAME 2 builder; was Unknown_61B580
	void Create_Color_Pull();								// 0x61B760 (the colour palette and its pull: as ui_shipcust.cpp's 0x625440; G_ASSERT 'ColorSliderTexture' l.1108)  // NAME 2 builder; was Unknown_61B760
	void Show_Color_Pull(bool on);						// 0x61BA80 (the pull shown: as 0x625760)  // NAME 2 builder [on 2]; was Unknown_61BA80
	void Update_Color_Pull();								// 0x61B170  // NAME 2 builder; was Unknown_61B170: as the sibling's
	void Select_Button(int id);						// 0x61BAC0 (a button selected in its group: as ui_shipcust.cpp's 0x6257A0)  // NAME 2 builder [id 2]; was Unknown_61BAC0
	int Get_Selected_Button(short group);					// 0x61BC50 (the selected id of a group: as 0x625930)  // NAME 2 builder [group 2]; was Unknown_61BC50
	void Set_Page(int page);						// 0x61BD80 (a page's model, fonts and buttons: as ui_shipcust.cpp's 0x625A60)  // NAME 2 builder [page 2]; was Unknown_61BD80: as the sibling's
	void Unselect_Group(short group);					// 0x61BCE0 (a group's buttons unselected: as 0x6259C0)  // NAME 2 builder [group 2]; was Unknown_61BCE0
	protected: void Update_Button_States(); public:								// 0x61D260 (the page's buttons from the description: as ui_shipcust.cpp's 0x6277A0)	// NAME 5 thunk probable; was Unknown_61D260
	float *Get_Color_Position();							// 0x61D180 (the colour's palette position: as ui_shipcust.cpp's 0x627110)  // NAME 2 builder; was Unknown_61D180
	Vector3 *Get_Color();							// 0x61D1C0 (the colour: as 0x627160)  // NAME 2 builder; was Unknown_61D1C0
	bool *Get_Matte_Flag();								// 0x61D200 (the setting's matte flag: as 0x6271A0)  // NAME 2 builder; was Unknown_61D200
	ShipCustomizationMetal *Get_Metal();			// 0x61D230 (the setting's metal: as 0x6271D0)  // NAME 2 builder; was Unknown_61D230
	void Init_Decal_Gadgets();								// 0x61DAB0 (the insignia buttons: as ui_shipcust.cpp's 0x627FA0)  // NAME 2 builder; was Unknown_61DAB0: thunk hits only as a protected member (the sibling's access); access left as it is
	void Update_Decal_Textures();								// 0x61DBF0 (the insignia list's textures: as 0x6280E0)  // NAME 5 thunk probable; was Unknown_61DBF0
	void Rotate_Metal_Models();								// 0x61DF80 (the metal models: 'METAL00' ..)  // NAME 2 builder; was Unknown_61DF80
	int *Unknown_61E8B0();								// 0x61E8B0 (the client's 0x74C960 for its avatar)  // NAME 1 neutral: returns client->Unknown_74C960(AvatarID), element type unnamed
	void Update_Money_Texts(bool any);						// 0x61E8E0 (the credits and cost texts: as ui_avatar_cust.cpp's 0x551520)  // NAME 2 builder [any 2]; was Unknown_61E8E0
	void Ask_Confirmation();								// 0x61EF60 (the confirmation box: as ui_avatar_cust.cpp's 0x551900)  // NAME 2 builder; was Unknown_61EF60
	protected: void Process_Confirmation(); public:								// 0x61F0E0								// 0x61E8B0 (the client's 0x74C960 for its avatar)	// NAME 5 thunk probable; was Unknown_61F0E0
	void Update_Cost();								// 0x61F180 (after the model changes)  // NAME 2 builder; was Unknown_61F180
	void Send_Recustomize_Done();								// 0x61F690 (RECUSTOMIZE_SHIP_DONE with the description)  // NAME 2 builder; was Unknown_61F690
	void Send_Starbase_Request();								// 0x61F1D0 (STARBASE_REQUEST, action 11: as ui_avatar_cust.cpp's 0x551C80)  // NAME 2 builder; was Unknown_61F1D0: STARBASE_REQUEST action 11
	void Start_Recustomize(ShipCustomizationDesc *desc, ShipRecustomizationCostClass *cost, int hull, int wing, int profession, int engine);	// 0x61F250 (RECUSTOMIZE_SHIP_START 129: cpacket.cpp)  // NAME 2 builder [desc 2, cost 2, hull 2, wing 2, profession 2, engine 2]; was Unknown_61F250: RECUSTOMIZE_SHIP_START's handler opens the window on the ship's description, the cost table and the four variants
	void Play_Rollover_Sound(FlashingGadgetEvent *event, GadgetClass *gadget);	// 0x61E730 (FAIL_IFs '!event' l.2017, '!gadget' l.2020)  // NAME 2 builder [event 2, gadget 2]; was Unknown_61E730
	void Unknown_61E860(); void Unknown_61E880(const char *name); // NAME 1: neutral mesh wrappers (D10); name follows the called API. 0x61E860 / 0x61E880
	StarbaseViewClass *SBaseView;								// +0x230 (its Client's EnvironmentMapManager; not InterfaceMemberClass's View, +0x48)  // NAME 3 agree qwen+sonnet: neutral (D10)
	bool Unknown234;									// +0x234 (the constructor 0x6181B0 clears +0x234 .. +0x239)  // NAME 1 neutral: only cleared by the constructor, no reader found
	bool IsMessageBoxUp;									// +0x235  // NAME 2 builder; was Unknown235: buttons disabled, input refused while it is
	bool Unknown236;									// +0x236  // NAME 1 neutral: only cleared by the constructor, no reader found
	bool IsTabChangePending;									// +0x237  // NAME 2 builder; was Unknown237: set by a tab key, acted on in the frame
	bool Unknown238;									// +0x238  // NAME 1 neutral: only cleared by the constructor, no reader found
	bool IsLeaving;									// +0x239  // NAME 2 builder; was Unknown239: the frame closes the window
	int LeaveMode;										// +0x23C  // NAME 2 builder; was Unknown23C: 5: RECUSTOMIZE_SHIP_DONE first
	RefCountPtr<TextureClass> BlankDecalTexture;				// +0x240 (no insignia: 'BLACK.TGA', as ui_shipcust.cpp's +0x21C)  // NAME 2 builder; was Unknown240: BLACK.TGA, the list's no-insignia entry
	Matrix3D MetalModelTransforms[3];								// +0x244 (the metal models' frames: 0x61DF80; the constructor makes them identities)  // NAME 2 builder; was Unknown244: turned each frame
	RenderObjClass *MetalChromeModel;							// +0x2D4  // NAME 2 builder; was Unknown2D4: METAL00; the sibling's name
	RenderObjClass *MetalBronzeModel;							// +0x2D8  // NAME 2 builder; was Unknown2D8: METAL01
	RenderObjClass *MetalCopperModel;							// +0x2DC  // NAME 2 builder; was Unknown2DC: METAL02
	ShipPIPClass *ShipPreview;							// +0x2E0 the ship preview gadget (as ui_shipcust.cpp's +0x22C)	// NAME 3 agree qwen+sonnet; was Unknown2E0
	LayerClass *Layer;									// +0x2E4 (the buttons are made over it)  // NAME 3 agree qwen+sonnet: as ui_shipcust.h's
	int Page;											// +0x2E8 (1: the paint page, as ui_shipcust.cpp's +0x234)  // NAME 3 agree qwen+sonnet: as ui_shipcust.h's
	std::map<int, StarbaseShipCustGadgetStruct> Gadgets;		// +0x2EC (as ui_shipcust.cpp's +0x238)  // NAME 3 agree qwen+sonnet: as ui_shipcust.h's
	bool FontsLoaded;									// +0x2FC (the page's fonts loaded, as ui_shipcust.cpp's +0x248)	// NAME 3 agree qwen+sonnet; was Unknown2FC
	UIAvatrPullClass *ColorPull;						// +0x300 the colour palette and its pull (as ui_shipcust.cpp's +0x24C)  // NAME 2 builder; was Unknown300: as the sibling's pull
	RefCountPtr<TextureClass> ColorSliderTexture;		// +0x304  // NAME 5 assert: ui_ship_cust.cpp l.1108
	FontSysEditGadget *NameGadget;						// +0x308 (the ship's name: 'NAME_buy_ship04')  // NAME 3 agree qwen+sonnet: as ui_shipcust.h's
	int SelectedPart;										// +0x30C the part  // NAME 2 builder; was Unknown30C: as the sibling's
	int SelectedSetting;										// +0x310 the part's setting  // NAME 2 builder; was Unknown310: as the sibling's
	int FirstDecalShown;										// +0x314 the insignia list's first  // NAME 2 builder; was Unknown314
	int SelectedDecal;										// +0x318 the insignia  // NAME 2 builder; was Unknown318: 0 none, else Desc.Selected_Decal + 1
	char Unknown31C[0x320 - 0x31C];						// +0x31C  // NAME 1 neutral: padding
	MoneyType Money;								// +0x320 (the destructor's EH states 5 / 6: 0x4A7780)  // NAME 2 builder; was Unknown320: the avatar's AuxData "Money"
	MoneyType ChangeCost;								// +0x328  // NAME 2 builder; was Unknown328: priced against OriginalDesc
	DecalLibraryClass *DecalLibrary;				// +0x330 the decal library	// NAME 3 agree qwen+sonnet; was Unknown330
	bool IsShipReceived;									// +0x334  // NAME 2 builder; was Unknown334: set by Start_Recustomize; no input before it
	ShipRecustomizationCostClass RecustomizationCost;			// +0x338 (constructor 0x8499C0; 0x61F250 copies the packet's costs into it)	// NAME 3 agree qwen+sonnet; was Unknown338
	ShipCustomizationDesc OriginalDesc;						// +0x36C the ship before the changes (0x61F250; 0x61F180 prices the description against it)	// NAME 3 agree qwen+sonnet; was Unknown36C
};

#endif // UI_SHIP_CUST_H
