// Earth & Beyond client (reconstruction): app\Client\ui_chat_window_split.cpp (__FILE__ 0xB7D9B0). Notes at the end of the file.
#define __INTRFACE_MEMBERS
#include "ui_chat_window_split.h"
#include "hanim.h"
#include "assetmgr.h"
#include "gd_resize.h"
#include "gadget.h"
#include "option.h"
#include "..\shared\g_assert.h"

extern unsigned int Unknown_BE5F34;		// 0xBE5F34 (gadget.cpp's: the event mask; 0x10 for slot +0x68's keys 0x65 / 0x66)  // NAME 1: neutral (D10)

void Unknown_496AE0(RenderObjClass *robj, bool make_geometry_unique);	// 0x496AE0 (ro_funcs.cpp, cdecl: effect.ini's ResetMappers)  // NAME 3 agree qwen+sonnet [robj, make_geometry_unique 1 neutral]: what the helpers pass
static const char *ModelNames[] = { "tsi05f", "tsi05d", "tsi05e" };	// 0xB7D938 (the kinds' models: slot +0x98's names, the animations '<model>.<model>-1' / '-2')  // NAME 3 agree qwen+sonnet; was Unknown_B7D938: neutral (D10)

// 0x571F00
ChatWindowSplitInterface::ChatWindowSplitInterface(SpaceClientClass *client, ChatHistoryClass *history, ChatGadgetClass *edit, int kind) :
	ChatWindowInterface(client, history, edit),
	Kind(kind),
	UnknownEC(NULL),
	IsHorizontal(kind == 2),
	OptionPrefix(NULL)
{
	switch (Kind) {
		case 0:
			OptionPrefix = "ChatWinSplit_None";
			break;
		case 1:
			OptionPrefix = "ChatWinSplit_Vert";
			break;
		case 2:
			OptionPrefix = "ChatWinSplit_Horz";
			break;
	}
}











































// 0x572040  // NOT EXACT: register-only (D11, residue 3): the second Remove_Anim_Combo_Data argument loads into eax after this; the client's into ecx, pushed before this is loaded
ChatWindowSplitInterface::~ChatWindowSplitInterface()
{
	std::string name; name = OptionPrefix;
	name += "Size";
	IntOptionStruct *option = OptionManagerClass::Instance->Find_Int(name.c_str());
	if (option) {
		option->Value = SizeHandle.Unknown08;
	} else {
		G_ASSERT(false);
	}

	name = OptionPrefix;
	name += "Split";
	option = OptionManagerClass::Instance->Find_Int(name.c_str());
	if (option) {
		option->Value = SplitHandle.Unknown08;
	} else {
		G_ASSERT(false);
	}
	if (UnknownEC) {
		HAnimComboDataClass *size = SizeHandle.AnimData;
		UnknownEC->Remove_Anim_Combo_Data(size);
		HAnimComboDataClass *split = SplitHandle.AnimData;
		UnknownEC->Remove_Anim_Combo_Data(split);
	}
	delete UnknownEC;
	UnknownEC = NULL;
	name.size(); name.size(); name.size(); name.size();
}





// 0x5723B0
void ChatWindowSplitInterface::Unknown_54()
{
	if (!Load_Interface_Mesh(ModelNames[Kind], NULL)) return;
	ChatWindowInterface::Unknown_54();

	UnknownEC = new HAnimComboClass;
	SplitHandle.AnimData = new HAnimComboDataClass(true);
	SizeHandle.AnimData = new HAnimComboDataClass(true);

	std::string name(ModelNames[Kind]);
	name += '.';
	name += ModelNames[Kind];
	name += "-1";
	HAnimClass *anim = WW3DAssetManager::Get_Instance()->Get_HAnim(name.c_str());
	G_ASSERT(anim);
	SizeHandle.AnimData->Give_HAnim(anim);



	name[name.length() - 1] = '2';
	anim = WW3DAssetManager::Get_Instance()->Get_HAnim(name.c_str());
	G_ASSERT(anim);
	SplitHandle.AnimData->Give_HAnim(anim);

	RefCountPtr<RenderObjClass> robj;
	robj = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("GIZMO_HORIZ01"));
	Unknown_496AE0(robj.Peek(), 0);
	SizeHandle.Gadget = new ResizeGadget(robj);
	GadgetClass::Set_Tooltip(SizeHandle.Gadget, "UI_CHAT_WINDOW_SPLIT", "Resize");
	Unknown64.Unknown_6870E0(SizeHandle.Gadget, 0x65, View, 1, 1);

	if (Kind) {
		robj = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("GIZMO_HORIZ"));
		Unknown_496AE0(robj.Peek(), 0);
	} else {
		robj = NULL;
	}
	SplitHandle.Gadget = new ResizeGadget(robj);
	GadgetClass::Set_Tooltip(SplitHandle.Gadget, "UI_CHAT_WINDOW_SPLIT", OptionPrefix);
	Unknown64.Unknown_6870E0(SplitHandle.Gadget, 0x66, View, 1, 1);

	SizeHandle.AnimData->Build_Active_Pivot_Map();
	SplitHandle.AnimData->Build_Active_Pivot_Map();
	SizeHandle.Unknown10 = (SizeHandle.AnimData->Peek_HAnim()->Get_Num_Frames() > 360) ? 360 : SizeHandle.AnimData->Peek_HAnim()->Get_Num_Frames();
	SplitHandle.Unknown10 = SplitHandle.AnimData->Peek_HAnim()->Get_Num_Frames();
	Unknown_5732A0(0, 0);
	SizeHandle.Gadget->Unknown_66BDA0();
	SplitHandle.Gadget->Unknown_66BDA0();

	switch (Kind) {
		case 0:
			SizeHandle.Gadget->Set_Unknown78(0, SizeHandle.Unknown10 - 1);
			break;
		case 1:
			SizeHandle.Gadget->Set_Unknown78(0, SizeHandle.Unknown10 - 1);
			SplitHandle.Gadget->Set_Min(SplitHandle.Unknown10 * 0.1, 0);
			SplitHandle.Gadget->Set_Unknown78(SplitHandle.Unknown10 * 0.9, 0);
			SplitHandle.Unknown0C = SplitHandle.Unknown10 * 0.9;
			break;
		case 2:
			SizeHandle.Gadget->Set_Unknown78(0, SizeHandle.Unknown10 - 1);
			SplitHandle.Gadget->Set_Unknown78(0, SplitHandle.Unknown10 - 1);
			break;
	}

	std::string option;
	option = OptionPrefix;
	option += "Size";
	int size = OptionManagerClass::Instance->Get_Int(option.c_str());
	option = OptionPrefix;
	option += "Split";
	Unknown_5732A0(size, OptionManagerClass::Instance->Get_Int(option.c_str()));
	int kind = (Kind != 0) + 1; Create_Windows(kind);	// a named local: the closing RefCountPtr Release_Ref then loads the vtable into eax as the client
}



// 0x572DE0
void ChatWindowSplitInterface::Activate()
{
	ChatWindowInterface::Activate();
}

// 0x572E00
void ChatWindowSplitInterface::Deactivate()
{
	ChatWindowInterface::Deactivate();
}

// 0x572E20
void ChatWindowSplitInterface::Unknown_60()
{
	if (SizeHandle.Gadget->Unknown88) {
		Unknown_5732A0((int)SizeHandle.Gadget->Unknown68.Y, SplitHandle.Unknown08);
	}
	if (SplitHandle.Gadget->Unknown88) {
		switch (Kind) {
			case 1:
				Unknown_5732A0(SizeHandle.Unknown08, (int)SplitHandle.Gadget->Unknown68.X);
				break;
			case 2: {
				int split = (int)SplitHandle.Gadget->Unknown68.Y;
				Unknown_5732A0(SizeHandle.Unknown08 - SplitHandle.Unknown08 + split, split);
				break;
			}
		}
	}
	ChatWindowInterface::Unknown_60();
}

// 0x572EE0
bool ChatWindowSplitInterface::Process_Input(int key)
{
	unsigned int mask = Unknown_BE5F34;
	switch (key) {
		case 0x65:
			if (mask & 0x10) {
				std::string name; name = OptionPrefix;
				name += "Size";
				int def = OptionManagerClass::Instance->Get_Default_Int(name.c_str());
				if (SizeHandle.Unknown08 == def) {
					Unknown_5732A0(SizeHandle.Unknown0C, SplitHandle.Unknown08);
				} else {
					SizeHandle.Unknown0C = SizeHandle.Unknown08;
					Unknown_5732A0(def, SplitHandle.Unknown08);
				}
			}
			break;
		case 0x66:
			if (mask & 0x10) {
				std::string name; name.size(); name = OptionPrefix;
				name += "Split";
				int def = OptionManagerClass::Instance->Get_Default_Int(name.c_str());
				if (SplitHandle.Unknown08 == def) {
					Unknown_5732A0(SizeHandle.Unknown08, SplitHandle.Unknown0C);
				} else {
					SplitHandle.Unknown0C = SplitHandle.Unknown08;
					Unknown_5732A0(SizeHandle.Unknown08, def);
				}
			}
			break;
		default:
			return(ChatWindowInterface::Process_Input(key));
	}
	return(true);
}

// 0x573220
void ChatWindowSplitInterface::Unknown_A8()
{
	ChatWindowInterface::Unknown_A8();
	if (IsHidden) {
		SizeHandle.Gadget->Enable(false);
		if (Kind) SplitHandle.Gadget->Enable(false);
	} else {
		SizeHandle.Gadget->Enable(true);
		if (Kind) SplitHandle.Gadget->Enable(true);
	}
}






















































// 0x5732A0
void ChatWindowSplitInterface::Unknown_5732A0(unsigned int size, unsigned int split)
{
	FAIL_IF(!UnknownEC) return;
	if (size >= SizeHandle.Unknown10) size = SizeHandle.Unknown10;
	if (IsHorizontal) {
		if (split >= size) split = size;
	} else {
		unsigned int max = SplitHandle.Unknown10;
		if (split < max) max = split;
		split = max;
	}
	if (SizeHandle.Unknown08 != size || SplitHandle.Unknown08 != split) {
		SizeHandle.Unknown08 = size;
		SplitHandle.Unknown08 = split;
		UnknownEC->Reset();
		SizeHandle.AnimData->Set_Frame((float)SizeHandle.Unknown08);
		UnknownEC->Append_Anim_Combo_Data(SizeHandle.AnimData);
		if (Kind) {
			SplitHandle.AnimData->Set_Frame((float)SplitHandle.Unknown08);
			UnknownEC->Append_Anim_Combo_Data(SplitHandle.AnimData);
		}
		InterfaceMesh->Set_Animation(UnknownEC);
		InterfaceMesh->Update_Sub_Object_Transforms();
		Unknown_A4();
	}
}



// 0x573430 (out of line for the destructor's unwinding; inline in 0x572040)
inline ChatWinSplitResizeStruct::~ChatWinSplitResizeStruct()
{
	delete AnimData;
	AnimData = NULL;
	GadgetClass::Destroy(Gadget);
	Gadget = NULL;
}

/*
**	Reconstruction notes (CW3, 2026-11-08)
**
**	The object is placed by its __FILE__ string 0xB7D9B0 (the destructor's G_ASSERT 'false' on lines 88 and 97) and
**	its position after ui_chat_window.cpp (0x56F420-0x571EDF). Rebuilt: the constructor 0x571F00, the destructor
**	0x572040 (the deleting one 0x572010 and the adjustor thunks 0x5734B0 / 0x5734C0 are the compiler's), the slots
**	+0x58 0x572DE0 and +0x5C 0x572E00 (jumps to the base's, too short for the matcher) and the resize handle's
**	destructor 0x573430; slot +0x60 0x572E20 (the two drags), slot +0xA8 0x573220 and 0x5732A0 (FAIL_IF
**	'!AnimCombo' l.331: the values clamped, the frames set; slot 0x90 of the mesh is Update_Sub_Object_Transforms).
**	Slot +0x68 0x572EE0 (the keys 0x65 / 0x66 with the event mask's 0x10 toggle the size / split between the
**	option's default and the last value; W1: the case strings default-constructed then assigned, case 0x65 first
**	for its EH state 0, and one dead size() in case 0x66 that sends its _Tidy out of line as the client's). The set-up 0x5723B0 (slot +0x54, G_ASSERT 'anim' ll.129 /
**	136; W1, 2026-11-08) is functional with a register-only residue: the kind's model by slot +0x98 with the names
**	0xB7D938, the base's set-up, the animations '<model>.<model>-1' / '-2' given to the size / split handles, the
**	resize gadgets on 'GIZMO_HORIZ01' and (split kinds) 'GIZMO_HORIZ' with their ranges, then the saved options.
**	Its forms: the anim string by its constructor (EH state after assign), the option string default-constructed
**	then assigned (EH state 9 before the inline assign), the frame clamp as a macro-style ternary (the call twice),
**	the ranges through inline setters on the gadget (gd_resize.h; Vector2::Set adds +0x78 to the pointer).
**	The destructor saves the two handles' values as the int options '<prefix>Size' and '<prefix>Split', the
**	prefix being +0x11C ('ChatWinSplit_None' / '_Vert' / '_Horz' by the kind).
*/
