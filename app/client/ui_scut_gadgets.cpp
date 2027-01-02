// Earth & Beyond client (reconstruction): app\Client\ui_scut_gadgets.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include <list>
#include "sclient.h"
#include "rendobj.h"
#include "..\..\wwlib\ref_ptr.h"
#include "gadget.h"
#include "gd_scut_proxy.h"
#include "..\audio\soundlib.h"
#include "shared/auxdata/permstr.h"	// (its PermStringInitClass static 0xBE5E1C, initialised by 0x613680, atexit 0x6136B0)
#include "..\shared\g_assert.h"
#include "ini.h"
#include "co.h"
#include "ui_scut_gadgets.h"
#include "..\shared\auth_product.h"
#include "..\..\libs\wwonline\wlib\unknown_8b4560.h"

static const char *Shortcut_Ini_File = "shortcut.ini";	// 0xB88EA0  // NAME 3 agree qwen+sonnet; was ShortcutIni: what it holds
// @0x6136D0
ShortcutGadgetsInterface::ShortcutGadgetsInterface(const std::string &name, SpaceClientClass *sclient) : ShortcutBeenCreated(false)
{








































	FAIL_IF(!sclient) return;
	char id[24];
	Unknown_8B44E0(sclient->Ticket.Character_ID, id);
	Section = std::string(id) + "_" + name;
	Init_Name(sclient);
	Load(Restore);
}

// @0x613A20
ShortcutGadgetsInterface::~ShortcutGadgetsInterface()
{
}

// @0x613BA0
void ShortcutGadgetsInterface::Set_UI(const RefCountPtr<ShortcutInterface> &ui)
{
	if (ShortcutUI) {
		Delete_Shortcuts();
	}
	ShortcutUI = ui;
	if (ShortcutUI) {
		Init_Name(ShortcutUI->Client);
	}
}

// @0x613D70
void ShortcutGadgetsInterface::Clear_UI()
{
	if (ShortcutUI) {
		Init_Name(ShortcutUI->Client);
		Delete_Shortcuts();
		ShortcutUI = NULL;
	}
}

// @0x613F50
int ShortcutGadgetsInterface::Get_State()
{
	if (ShortcutUI && ShortcutUI->Is_Active()) {
		return (Restore.size() != 0) ? STATE_NOT_RESTORED : STATE_RESTORED;
	}
	return STATE_NO_UI;
}

// @0x613F80
bool ShortcutGadgetsInterface::Restore_Shortcuts()
{























	FAIL_IF(Get_State() != STATE_NOT_RESTORED) return(true);
	bool restored = Restore_Shortcut_List(Restore);	// NAME 2 builder: what it returns
	Restore.clear();
	return(restored);
}

// @0x614040
bool ShortcutGadgetsInterface::Restore_Shortcut_List(const std::list<ShortcutDataStruct> &list)
{
	bool restored = false;
	for (std::list<ShortcutDataStruct>::const_iterator it = list.begin(); it != list.end(); ++it) {
		RenderObjGadgetClass *gadget = Create_Gadget_From_Key((*it).Key.c_str());  // NAME 2 builder
		if (gadget) {
			bool added = ShortcutUI->Unknown_610D00(gadget, (*it).Bar, (*it).Group, (*it).Button);
			if (added) {
				ShortcutGadgets.push_back(gadget);
				restored = true;
			} else {







				G_ASSERT(added);
				GadgetClass::Destroy(gadget);
				gadget = NULL;
			}
		} else {

			G_ASSERT(!restored);
		}
	}
	return(restored);
}

// @0x614360
RenderObjGadgetClass *ShortcutGadgetsInterface::Create_Shortcut(int slot, UIScutProxyGadgetClass *button)
{












	FAIL_IF(!ShortcutUI) return(NULL);
	RenderObjGadgetClass *gadget = Create_Shortcut_Gadget(slot);
	if (!gadget) return(NULL);
	if (button) {
		button->Set_Shortcut(gadget);
	} else {
		if (!ShortcutUI->Unknown_610C70(gadget, Unknown_18()) && !ShortcutUI->Unknown_610B00(gadget)) {
			GadgetClass::Destroy(gadget);
			return(NULL);
		}
	}
	if (Get_State() == STATE_RESTORED) {
		SoundLibrary::Play_2D_Sound("shortcut_created_sn_1.wav", 2);
	}
	ShortcutGadgets.push_back(gadget);
	ShortcutBeenCreated = true;
	return(gadget);
}

// @0x614660
bool ShortcutGadgetsInterface::Delete_Shortcut(int scut)
{


























	FAIL_IF((unsigned)scut >= ShortcutGadgets.size()) return(false);
	RenderObjGadgetClass *scut_gadg = ShortcutGadgets[scut];

	FAIL_IF(!scut_gadg) return(false);
	std::vector<RenderObjGadgetClass *>::iterator it = ShortcutGadgets.begin();	// NAME 2 builder: the shortcut to erase
	std::advance(it, scut);
	ShortcutGadgets.erase(it);
	GadgetClass::Destroy(scut_gadg);
	return(true);
}




// @0x614730
void ShortcutGadgetsInterface::Delete_Shortcuts()
{
	Build(Restore);
	Save(Restore);
	int lp = ShortcutGadgets.size();	// NAME 2 builder: next index in reverse order
	while (lp--) {
		Delete_Shortcut(lp);
	}
}

// @0x614840
void ShortcutGadgetsInterface::Clean()
{
	int size = ShortcutGadgets.size();
	for (int lp = 0; lp < size; lp++) {
		RenderObjGadgetClass *scut_gadg = ShortcutGadgets[lp];






































		FAIL_IF(!scut_gadg) continue;
		if (!scut_gadg->Is_On_Shortcut_Bar() && LeftStuckOn != scut_gadg && RightStuckOn != scut_gadg) {
			if (Delete_Shortcut(lp)) {
				lp--;
				size--;
			}
		}
	}
}

// @0x614980
void ShortcutGadgetsInterface::Load(std::list<ShortcutDataStruct> &list)
{
	INIClass ini(Shortcut_Ini_File);
	const char *section = Section.c_str();
	ShortcutBeenCreated = ini.Get_Bool(section, "ShortcutBeenCreated", false);
	int num = ini.Get_Int(section, "Num", 0);
	for (int lp = 0; lp < num; lp++) {
		char entry[100];
		sprintf(entry, "%d_Bar", lp);
		int bar = ini.Get_Int(section, entry, -1);









		FAIL_IF(bar < 0) continue;
		sprintf(entry, "%d_Group", lp);
		int group = ini.Get_Int(section, entry, -1);

		FAIL_IF(group < 0) continue;
		sprintf(entry, "%d_Button", lp);
		int button = ini.Get_Int(section, entry, -1);

		FAIL_IF(button < 0) continue;
		sprintf(entry, "%d_Key", lp);
		char key[64];
		ini.Get_String(section, entry, "", key, 64);
		list.push_back(ShortcutDataStruct(std::string(key), bar, group, button));
	}
}

// @0x614D90
void ShortcutGadgetsInterface::Save(const std::list<ShortcutDataStruct> &list)
{
	INIClass ini(Shortcut_Ini_File);
	const char *section = Section.c_str();
	ini.Clear(section);
	if (Name.length()) {
		ini.Put_String(section, "Name", Name.c_str());
	}
	char entry[100];
	int count = 0;
	for (std::list<ShortcutDataStruct>::const_iterator it = list.begin(); it != list.end(); ++it) {
		sprintf(entry, "%d_Bar", count);
		ini.Put_Int(section, entry, (*it).Bar);
		sprintf(entry, "%d_Group", count);
		ini.Put_Int(section, entry, (*it).Group);
		sprintf(entry, "%d_Button", count);
		ini.Put_Int(section, entry, (*it).Button);
		sprintf(entry, "%d_Key", count);
		ini.Put_String(section, entry, (*it).Key.c_str());
		count++;
	}
	ini.Put_Int(section, "Num", count);
	ini.Put_Bool(section, "ShortcutBeenCreated", ShortcutBeenCreated);
	ini.Save(Shortcut_Ini_File);
}

// @0x614FB0
void ShortcutGadgetsInterface::Build(std::list<ShortcutDataStruct> &list)
{
	Clean();
	list.clear();
	int button = 0;
	int group = 0;
	int bar = 0;
	for (std::vector<RenderObjGadgetClass *>::iterator it = ShortcutGadgets.begin(); it != ShortcutGadgets.end(); ++it) {
		RenderObjGadgetClass *gadget = *it;





















		FAIL_IF(!gadget) continue;
		bool found = ShortcutUI->Find_Shortcut(gadget, &bar, &group, &button);

		FAIL_IF(!found) continue;
		std::string key;
		if (Unknown_10(gadget, key)) {
			list.push_back(ShortcutDataStruct(key, bar, group, button));
		}
	}
}

// @0x6152C0
void ShortcutGadgetsInterface::Save_Current()
{
	std::list<ShortcutDataStruct> list;
	Build(list);
	Save(list);
}

// @0x6153B0
void ShortcutGadgetsInterface::Init_Name(ClientClass *client)
{
	if (Name.length() == 0) {



		FAIL_IF(!client) return;
		ClientObjectClass *avatar = client->Get_Avatar();
		if (avatar) {
			avatar->Get_Display_Name(Name);
		} else {
			Name = "";
		}
	}
}


/*
**	Reconstruction notes. The client's __FILE__ 0xB88EBC names the file; the asserts' lines (65, 135, 160, 166, 187, 235, 238, 304,
**	334, 338, 342, 408, 411, 434) and the object's edges place it: it opens with the PermStringInit static's initialiser 0x613680
**	(after ui_scut.cpp's adjustor thunks 0x613660 / 0x613670) and its .data with the 'shortcut.ini' pointer 0xB88EA0; its template
**	instances run to 0x6159F0, called only from here (0x614040, 0x614360, 0x613A20, 0x614980, 0x614FB0), ui_shard.cpp following.
**	Client 0x6136D0-0x6153B0, plus the instances: RefCountPtr's destructor 0x6154F0, the vector's 0x615530 / size 0x615570 / _Destroy
**	0x615620, the list's destructor 0x6155A0, erase range 0x615640, _Buynode 0x6156C0, erase 0x615700, iterator++ 0x615750, the
**	vector's _Ucopy 0x615770, _Ufill 0x6157B0, std::copy 0x6157F0, std::_Construct 0x615830 (ShortcutDataStruct) and 0x6159F0 (a pointer).
**	Set_UI calls Delete_Shortcut at 0x614660. Clear_UI inlines that loop body and calls std::copy at 0x6157F0.
**	Both inline Delete_Shortcuts, whose own body at 0x614730 also inlines the copy.
**	0x614360 against the 2002 build (0x5E7990), 2027-01-01: with that body's plain test of Restore.size() in place of
**	Get_State(), push_back inlines the vector's second size() as it does there (inlinetrace.py).
*/
