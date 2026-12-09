// Earth & Beyond client (reconstruction): app\client\ui_buff.cpp, the buff display (the client's file per its
// asserts, 'e:\build\beta\G\app\Client\ui_buff.cpp'). Notes at the end of the file.
#include <stdio.h>
#include <string>
#include <vector>
#include "sclient.h"
#include "client.h"
#include "rendobj.h"
#include "assetmgr.h"
#include "gadget.h"
#include "gd_uimesh.h"
#include "..\shared\g_assert.h"
#include "..\shared\duration.h"
#include "..\audio\soundlib.h"
#include "buff_database.h"
#include "fontdatabase.h"
#include "ui_buff.h"
#include "..\shared\auxdata\permstr.h"	// (its PermStringInitClass static: 0xBE5B64, initialised by 0x561D80)
#include "..\shared\ro_funcs.h"
#include "gd_buffgadg.h"		// (gd_buffgadg.cpp's gadget and buff values)
#include "..\shared\auth_product.h"























// 0x5608D0
BuffInterface::BuffInterface(UIViewClass *view, LayerClass &layer) : MeshInterfaceClass(new UIMeshClass("TSI02A", 1), view, layer), IsShown(0)  // NAME 2 builder
{
	SortMode = 2;
	Unknown_BE67BC->Load("fc_buff.ini");
	for (int i = 0; i < MAX_BUFFS; i++) BuffTable[i] = NULL;
}

// 0x560A10
BuffInterface::~BuffInterface()
{
	Deactivate();
	for (int i = 0; i < MAX_BUFFS; i++) Remove_Buff(i);	// (inlined)
	Unknown_BE67BC->Unload("fc_buff.ini");
}

// 0x560B30
void BuffInterface::Activate()
{
	if (IsShown == 0) {
		MeshInterfaceClass::Activate();
		IsShown = 1;
	}
}

// 0x560B60
void BuffInterface::Deactivate()
{
	if (IsShown == 1) {
		MeshInterfaceClass::Deactivate();
		IsShown = 0;
	}
}

// 0x560B90
void BuffInterface::Update_Render()
{
	Update_Buffs();
	MeshInterfaceClass::Update_Render();
}

// 0x560BC0
void BuffInterface::Unknown_560BC0(const BuffDataClass &info, int slot)
{
	FAIL_IF(!BuffTable[slot]) return;

	FAIL_IF(!Client) return;

	BuffGadgetClass *buff_gadget = BuffTable[slot];
	FAIL_IF(!buff_gadget) return;

	BuffInfoClass *buffinfo = buff_gadget->BuffInfo;
	FAIL_IF(!buffinfo) return;
	if (buff_gadget->Update_Info(info, Client->Get_Time())) {
		bool good = buffinfo->IsGoodBuff;
		buff_gadget->Unknown_666440(good);
		Play_Buff_Sound(good);
	}
}






// 0x560D20
void BuffInterface::Add_Buff(const char *type, const BuffDataClass &info, int slot)
{


	FAIL_IF(BuffTable[slot]) return;
	FAIL_IF(!Client) return;

	// a buff that has run out is not shown
	DurationClass now((unsigned int)Client->CurrentTime);	// NAME 2 builder: built from ((unsigned int)Client->CurrentTime)
	bool permanent = info.IsPermanent;
	if (!permanent && info.RemovalTime < now) {
		return;
	}








	BuffInfoClass *buffinfo = BuffDatabaseClass::Instance->Find(type);
	FAIL_IF(!buffinfo) return;

	InterfaceMemberClass::Deactivate();

	const char *asset = buffinfo->Asset;
	RenderObjClass *buff_obj = WW3DAssetManager::Get_Instance()->Create_Render_Obj(asset);
	FAIL_IF(!buff_obj) {
	} else {
		Unknown_496AE0(buff_obj, false);
		char name[32];
		sprintf(name, "buff%02d", slot);
		InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone(buff_obj, name);
		BuffTable[slot] = new BuffGadgetClass(Client, buffinfo, info, buff_obj, 0, Layer);
		Unknown64.Unknown_6870E0(BuffTable[slot], slot, View, 1, 1);
		Unknown_5BB4F0(BuffTable[slot]);
		buff_obj->Release_Ref();
		BuffTable[slot]->Unknown_666440(buffinfo->IsGoodBuff);
		Play_Buff_Sound(buffinfo->IsGoodBuff);
	}
	InterfaceMemberClass::Activate();
}

// 0x560FA0
void BuffInterface::Remove_Buff(int slot)
{
	if (BuffTable[slot]) {
		InterfaceMemberClass::Deactivate();
		RenderObjClass *robj = BuffTable[slot]->Peek_Render_Obj();
		InterfaceMesh->Peek_Object()->Remove_Sub_Object(robj);
		Unknown64.Remove_Gadget(BuffTable[slot]);
		GadgetClass::Destroy(BuffTable[slot]);
		BuffTable[slot] = NULL;
		InterfaceMemberClass::Activate();
	}
}











#include <string.h>
#include "..\shared\auxdata\auxdata.h"
#include "..\shared\auxdata\delta_string.h"
#include "..\shared\auxdata\aux_buff.h"				// (after auxdata.h, as ui_cpit.cpp)
#include "co.h"
#include "tooltip.h"
#include "..\input\input.h"

enum { MAX_BUFF_ELEMENTS = 5 };	// NAME 2 builder: the assert's (the ship's BuffArray.N.Elements count)
template<class C> inline const C *Find_Changed_Aux_Field(ClientObjectClass *object, const AuxDataName &name) { return(Find_Changed<C>(object->AuxData, name)); }	// one template level over auxdata.h's changed find. Evidence: the client's two id initialisers 0x561D00 / 0x561D30 are separate functions, which this file compiles only with an even number of template levels over the Cast (the changed find called direct, three: one merged initialiser, both pairs lost; the find direct, two: 0x561030 res 26; the changed find by string, four: res 2); 0x561030 then calls the find 0x561C40 out of line as the client. What the level is in the client is not attested  // device (D302): inline-helper, holds 0x561030 0x561D00 0x561D30  // NAME 2 builder [object 2, name 2]; was Unknown_Find_Aux_Field under Find_Aux
// 0x5615C0: the ship's DeltaBuffContainer to a BuffDataClass (static: called directly)
// (the removal time a named local, its own slot as the client's; the fields through Get_Value(), the elements through Get_Item(i) and Get_Size(): their inline calls spend the budget three dead Items.size() reads on the empty path stood for)
static void Unknown_5615C0(BuffDataClass &info, DeltaBuffContainer *buff)	// NAME 1 [Unknown_5615C0, info, buff]: neutral (D10)
{
	info.Set_Scrub_Type_Name(std::string(buff->ScrubTypeName.Get()));
	info.Set_Is_Permanent(buff->IsPermanent.Get_Value());
	DurationClass removal_time(buff->BuffRemovalTime.Get_Value()); info.Set_Buff_Removal_Time(removal_time);	// NAME 1 [removal_time]: neutral (D10)
	unsigned int buff_element_count = buff->Elements.Get_Size();	// NAME 2 builder
	G_ASSERT(buff_element_count == MAX_BUFF_ELEMENTS);
	for (unsigned int i = 0; i < buff_element_count; i++) {
		DeltaBuffElementContainer *element = buff->Elements.Get_Item(i);  // NAME 2 builder
		std::string source_entity(element->SourceEntity.Get());
		std::string source_object(element->SourceObject.Get());
		int magnitude = element->Magnitude.Get_Value();	// NAME 2 builder: the element's Magnitude field


		G_ASSERT(source_object.empty() == (magnitude == 0));
		if (source_object.empty()) { continue; }
		BuffElementStruct element_info(source_entity, source_object, magnitude, element->ExpirationTime.Get_Value(), element->IsActive.Get_Value());	// NAME 1 [element_info]: neutral (D10)
		info.Add_Element(element_info);
	}
	info.Sort_Elements();
}


// 0x561030: the ship's BuffArray to the slots (a new buff made, a changed one updated, an emptied one taken off), then
// each gadget's state, and the mesh's 'frame' hidden without buffs (slot +0x60)
static inline void Add_New_Buff(BuffInterface *ui, DeltaBuffContainer *buff, const char *type, int slot) { BuffDataClass info; Unknown_5615C0(info, buff); ui->Add_Buff(type, info, slot); }	// device (D302): inline-helper, holds 0x561030 (written out in the else branch: res 104, the second ~vector inline and the first loop's registers off; F3 d4)  // NAME 1 neutral [ui 2, buff 2, type 2, slot 2, info 2]: neutral (D10)
void BuffInterface::Update_Buffs()
{
	ClientObjectClass *avatar = Client->Get_Avatar();	// NAME 2 builder: holds Client->Get_Avatar()
	if (avatar && avatar->AuxData) {
		float x, y;
		Unknown_42ECF0(&x, &y);
		const DeltaBuffsClass *buffs = Find_Changed_Aux_Field<DeltaBuffsClass>(avatar, "BuffArray");	// NAME 2 builder: the ship's 'BuffArray', when changed



		bool shown = false;
		if (buffs) {
			for (int slot = 0; slot < MAX_BUFFS; slot++) {
				DeltaBuffContainer *buff = (DeltaBuffContainer *)buffs->Items[slot];	// NAME 2 builder
				if (buff->Is_Changed()) {
					const char *type = buff->BuffType.Get();
					if (strcmp(type, "") == 0) {
						Remove_Buff(slot);
					} else if (BuffTable[slot] && BuffTable[slot]->BuffInfo && strcmp(BuffTable[slot]->BuffInfo->Get_Type(), type) == 0) {
						BuffDataClass info;
						Unknown_5615C0(info, buff);
						Unknown_560BC0(info, slot);
					} else {
						Remove_Buff(slot);
						Add_New_Buff(this, buff, type, slot);


					}
				}
			}
		}
		for (int i = 0; i < MAX_BUFFS; i++) {
			if (BuffTable[i]) {
				if (BuffTable[i]->Unknown_666470()) {
					Remove_Buff(i);
				} else if (!BuffTable[i]->IsHovered && BuffTable[i]->Unknown64) {
					View->ToolTip->Play_Hover_Sound();
					BuffTable[i]->Unknown_6664E0(true);
				} else if (BuffTable[i]->IsHovered && !BuffTable[i]->Is_Over(x, y)) {
					BuffTable[i]->Unknown_6664E0(false);
				}
				if (BuffTable[i]) {
					BuffTable[i]->On_Frame_Update();
					BuffTable[i]->Clear_Button_Flags();
				}
				shown = true;
			}
		}
		RefCountPtr<RenderObjClass> frame = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("frame"));
		if (frame) {
			frame->Set_Hidden(!shown);
		}
	}
}

// 0x561B40
void BuffInterface::Play_Buff_Sound(bool good)
{
	if (good) {
		SoundLibrary::Play_2D_Sound("click1c.wav", 2);
	} else {
		SoundLibrary::Play_2D_Sound("cost.wav", 2);
	}
}

/*
**	Notes (BUFF, 2026-11-04)
**
**	The client's object 0x5608D0-0x561DC0 (ui_buff.obj: its __FILE__ 'e:\build\beta\G\app\Client\ui_buff.cpp' at 0xB7C18C),
**	linked after ui_bio's 0x5608BF and before ui_chat_panel.cpp's constructor 0x561DD0. 0x561030 is exact
**	(the ledger); its static helper 0x5615C0 is exact (D9, 2026-11-28: see attempts.csv); the static is defined first (its asserts are on lines 197 / 205, and defined
**	after 0x561030 the BuffDataClass destructor 0x561A60 does not match). The COMDATs they bring: the destructors
**	0x561A60 / 0x5619D0 and the vector's _Destroy 0x561BD0 match; auxdata.h's find 0x561C40 and ~vector 0x561B80 are
**	inlined in ours. After the slots: the adjustor thunks 0x561D60 (-4) / 0x561D70 (-0x38) of the deleting
**	destructor 0x5609E0, the STL locale ids 0x561CB0 / 0x561D00 and the PermStringInit static's initialiser
**	0x561D80 / atexit 0x561DB0 (0xBE5B64).
**
**	Forms the client needs: 0x560BC0 passes IsGoodBuff through a local (the client stores it and reloads it as the
**	argument); 0x560D20 reads IsPermanent into a local after the clock and the asset name into one before
**	Create_Render_Obj; 0x560FA0 takes the gadget's model before Peek_Object; 0x561B40 is a member (ret 4, no this).
*/
