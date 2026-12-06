// Earth & Beyond client (reconstruction): app\Client\ui_jobs.cpp. Notes at the end of the file.
#include "..\shared\auxdata\aux_item.h"	// the item family's constructors (0x5A4A70 numbers them); <stdio.h> through aux_roots.h
#include <stdlib.h>
#include <string.h>
#include "ui_jobs.h"
#include "client.h"
#include "sbaseview.h"
#include "gadget.h"
#include "gd_uimesh.h"
#include "gd_slider.h"
#include "local_interface_sort.h"
#include "rendobj.h"
#include "control_keys_manager.h"
#include "..\packets\pkjoblist.h"
#include "..\packets\pkstarbasetow.h"
#include "..\shared\g_assert.h"
#include "..\audio\soundlib.h"
#include "fontmanager.h"	// FontSys, FontManagerClass (0xBE67C4) and fontdatabase.h's FontStringFilesClass (0xBE67BC)
#include "..\shared\auth_product.h"











#include "..\shared\ro_funcs.h"


// The control keys event slot +0x54 registers (0x10 bytes; as ui_avatr.cpp's)










enum
{
	UI_CLOSED = 0,										// (the destructor's G_ASSERT 'State == UI_CLOSED'; slot +0x5C sets it)  // NAME 2 builder: the assert's
	UI_OPEN = 1											// (slot +0x58 sets it)  // NAME 1: neutral (D10)
};

// The window's buttons (0xB8077C: slot +0x54's ids 1..10) and the names of its texts (0xB807A8)
static const char *Unknown_B8077C[] = { "not used", "exit", "exit_button", "button00", "button01", "button02", "name", "Level", "Sponsor", "Reward", "accept" };	// NAME 1: neutral (D10)
static const char *Text_Names[] = { "ITEM_NAME_JNEWS00", "" };	// NAME 3 agree qwen+sonnet; was Unknown_B807A8: neutral (D10)

// @0x5A1170
JobsInterface::JobsInterface(SpaceClientClass *client) :
	MeshInterfaceClass(new UIMeshClass("JNEWS00", true), client),
	ListSlider(NULL),
	FirstRow(0),
	Unknown0B8(0),
	State(UI_CLOSED),
	Unknown0C0(0),
	Unknown0C4(0),
	Unknown0C8(0),
	SelectedIndex(-1),
	SelectedJobId(0),
	CurrentCategory(-1),
	SortReversed(false)
{
	memset(Unknown0F8, 0, sizeof(Unknown0F8));
	memset(RowButtons, 0, sizeof(RowButtons));
	SortColumns[0] = 0;
	SortColumns[1] = 1;
	SortColumns[2] = 2;
	Unknown_BE67BC->Load("FA_JNEWS00.INI");
	TheFontManager->Add(InterfaceMesh->Peek_Mesh_Object());
	Unknown_5A3930(NULL, NULL, NULL);
}
















// @0x5A1540
JobsInterface::~JobsInterface()
{
	G_ASSERT(State == UI_CLOSED);
	if (ListSlider) {
		ListSlider->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
	}
	Unknown0B0 = NULL;
	TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
	Unknown_BE67BC->Unload("FA_JNEWS00.INI");
}

// @0x5A1760
void JobsInterface::One_Time()
{
	for (int id = 1; id < 11; id++) {
		RefCountPtr<RenderObjClass> robj = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(Unknown_B8077C[id]));
		if (robj) {
			Unknown_496AE0(robj.Peek(), 0);
			Unknown0F8[id] = new ButtonGadgetClass(robj.Peek(), GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
			Unknown64.Unknown_6870E0(Unknown0F8[id], id, View, 1, 0);
			Unknown_5BB4F0(Unknown0F8[id]);
		}
		if (id == 10) {
			RefCountPtr<FontSys> text = Create_Peek(TheFontManager->Get_Style("Accept_JNEWS00", InterfaceMesh->Peek_Object()));
			Unknown0F8[10]->Set_Font_Style(text.Peek());
		}
	}
	char name[64];
	for (int i = 0; i < 10; i++) {
		_snprintf(name, sizeof(name), "name%02d", i + 1);
		RowButtons[i] = new ButtonGadgetClass(InterfaceMesh, name, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(RowButtons[i], i + 12, View, 1, 0);
		Unknown_5BB4F0(RowButtons[i]);
		_snprintf(name, sizeof(name), "Type%02d_JNEWS00", i + 1);
		RowTexts[i].Type = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Object()));
		_snprintf(name, sizeof(name), "Level%02d_JNEWS00", i + 1);
		RowTexts[i].Level = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Object()));
		_snprintf(name, sizeof(name), "Sponsor%02d_JNEWS00", i + 1);
		RowTexts[i].Sponsor = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Object()));
		_snprintf(name, sizeof(name), "Reward%02d_JNEWS00", i + 1);
		RowTexts[i].Reward = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Object()));
	}
	Unknown0F8[1]->Enable(false);
	Unknown0F8[1]->Unknown_8C(true);
	ListSlider = new GadgetSlider(false);
	ListSlider->Attach(Create_Peek(InterfaceMesh->Peek_Mesh_Object()), 0, 0);
	Unknown64.Unknown_6870E0(ListSlider, 0x16, View, 1, 0);
	Unknown_5BB4F0(ListSlider);
	Unknown0B0 = Create_NEW(new UIInvRobjStripClass(Client->As_Space_Client(), InterfaceMesh->Peek_Object(), 1, "JNEWS00.C00", 0x12));
	Unknown0B0->One_Time();
	KeyList.Add(KernelEventClass(0x1B), (void *)2);
	RefCountPtr<RenderObjClass> tutorial = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("tutorial"));
	if (tutorial) {
		tutorial->Set_Hidden(true);
	}
	Initialize();
}

// @0x5A2010
void JobsInterface::Change_View(UIViewClass *view, bool arg)  // NAME 1 neutral
{
	MeshInterfaceClass::Change_View(view, arg);
	if (Unknown0B0) {
		Unknown0B0->Change_View(view, false);
	}
}

// (the player id through client.h's Get_Unknown1138(), the accessor 0x74EDB0 reads; BD3, was an inline helper of this file)

// @0x5A2050
void JobsInterface::Activate()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	if (State == UI_CLOSED) {
		InterfaceSortScopeClass scope(this);
		State = UI_OPEN;
		SelectedIndex = -1;
		SelectedJobId = 0;
		CurrentCategory = -1;
		SortReversed = false;
		Unknown_5A32B0();
		Unknown0B0->Change_View(View, true);
		if (sclient->StarbaseView) {
			sclient->StarbaseView->Unknown_69DC40();
		}
		MeshInterfaceClass::Activate();
		Update_Slots();
		Unknown_5A3890();
		sclient->Unknown_744560(0x1B);
		sclient->Send_Packet(&StarbaseReqPacketClass(sclient->Get_Unknown1138(), 6, 0));
		Unknown_5A3440(0);
	}
}

// @0x5A2480
void JobsInterface::Deactivate()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	if (State == UI_OPEN) {
		State = UI_CLOSED;
		if (sclient->StarbaseView) {
			sclient->StarbaseView->Unknown_69DC60();
		}
		sclient->Send_Packet(&StarbaseReqPacketClass(sclient->Get_Unknown1138(), 9, 0));
		Unknown0B0->Deactivate();
		MeshInterfaceClass::Deactivate();
		sclient->Unknown_744560(0x1C);
	}
}

// @0x5A2560
void JobsInterface::Update_Render()
{
	Update_List_Slider();
	MeshInterfaceClass::Update_Render();
}

// @0x5A25B0
bool JobsInterface::Process_Input(int key)
{
	if (!Unknown0C4) {
		switch (key) {
			case 2:
				SoundLibrary::Play_2D_Sound("INTERFACE_MenuSlide01C.wav", 2);
				(View->Unknown_30())->Unknown_69F440();
				return(true);
			case 3:
				Unknown_5A3440(0);
				return(true);
			case 4:
				Unknown_5A3440(1);
				return(true);
			case 5:
				Unknown_5A3440(2);
				return(true);
			case 6:
			case 7:
			case 8:
			case 9:
				Set_Sort_Column(key - 6);
				Unknown_5A2C50();
				return(true);
			case 12:
			case 13:
			case 14:
			case 15:
			case 16:
			case 17:
			case 18:
			case 19:
			case 20:
			case 21:
				Process_Selection(key - 12);
				return(true);
			case 10:
				Accept_Job();
				return(true);
		}
	}
	return(false);
}

































































































// @0x5A2730
void JobsInterface::Process_Selection(int row)	// NAME 5 thunk confirmed; was Select_Row
{
	int index = FirstRow + row;
	FAIL_IF(index >= (int)JobInfo.size()) return;
	FAIL_IF(index < 0) return;
	int job_id = JobInfo[index]->Unknown44;	// NAME 3 agree qwen+sonnet
	SelectedIndex = index;
	SelectedJobId = job_id;
	Update_Slots();
	Unknown_5A3240();
	Client->As_Space_Client()->Send_Packet(&StarbaseReqPacketClass(Client->As_Space_Client()->Get_Unknown1138(), 7, JobInfo[SelectedIndex]->Unknown44));
	Unknown0C4 = 2;
}








// @0x5A2900
void JobsInterface::Set_Description_Text(int index, bool show, const char *text)
{
	const char *name = Text_Names[index]; RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object()));
	FAIL_IF(!font) return;
	font->Change_Text(text, 0);
	font->Set_Hidden(!show);
}

// @0x5A2A30
void JobsInterface::Set_Sort_Column(int column)
{
	if (SortColumns[0] == column) {
		SortReversed = !SortReversed;
		return;
	}
	for (int i = 2; i > 0; i--) {
		SortColumns[i] = SortColumns[i - 1];
	}
	SortColumns[0] = column;
}

// @0x5A2AA0
int JobsInterface::Compare_Jobs(UIJobsInfoStruct *a, UIJobsInfoStruct *b, int column)
{
	int result = 0;
	switch (column) {
		case 0:
			result = strcoll(a->Unknown04.c_str(), b->Unknown04.c_str());
			break;
		case 1:
			{
				int a_len = strlen(a->Unknown14.c_str());
				int b_len = strlen(b->Unknown14.c_str());
				if (a_len > b_len) {
					result = 1;
				} else if (a_len < b_len) {
					result = -1;
				} else {
					result = strcoll(a->Unknown14.c_str(), b->Unknown14.c_str());
				}
			}
			break;
		case 2:
			result = strcoll(a->Unknown24.c_str(), b->Unknown24.c_str());
			break;
		case 3:
			{
				int a_reward = atoi(a->Unknown34.c_str());
				int b_reward = atoi(b->Unknown34.c_str());
				if (a_reward > b_reward) {
					result = 1;
				} else if (a_reward < b_reward) {
					result = -1;
				}
			}
			break;
	}
	if (SortReversed) {
		result = -result;
	}
	return(result);
}

// @0x5A2C50
void JobsInterface::Unknown_5A2C50()
{
	Clear_Job_Info();
	for (std::list<UIJobsInfoStruct *>::iterator it = Unknown0EC.begin(); it != Unknown0EC.end(); it++) {
		UIJobsInfoStruct *job = *it;
		if (CurrentCategory == job->Category) {
			std::vector<UIJobsInfoStruct *>::iterator pos;
			for (pos = JobInfo.begin(); pos != JobInfo.end(); pos++) {
				UIJobsInfoStruct *other = *pos;
				int result = Compare_Jobs(job, other, SortColumns[0]);
				if (result == 0) {
					result = Compare_Jobs(job, other, SortColumns[1]);
					if (result == 0) {
						result = Compare_Jobs(job, other, SortColumns[2]);
					}
				}
				if (result < 0) {
					break;
				}
			}
			UIJobsInfoStruct *copy = new UIJobsInfoStruct;
			copy->Unknown04 = job->Unknown04;
			copy->Unknown14 = job->Unknown14;
			copy->Unknown24 = job->Unknown24;
			copy->Unknown34 = job->Unknown34;
			copy->Unknown44 = job->Unknown44;
			JobInfo.insert(pos, copy);
		}
	}
	if (SelectedJobId > 0) {
		SelectedIndex = -1;
		int index = 0;
		for (std::vector<UIJobsInfoStruct *>::iterator v = JobInfo.begin(); v != JobInfo.end(); v++, index++) {
			if (SelectedJobId == (*v)->Unknown44) {
				SelectedIndex = index;
			}
		}
		if (SelectedIndex < 0) {
			SelectedJobId = 0;
		}
	}
	Update_Slots();
}

// @0x5A2FB0
void JobsInterface::Highlight_Row(int row)
{
	if (SelectedIndex == FirstRow + row) {
		RowTexts[row].Type->Set_Has_Focus(true);
		RowTexts[row].Level->Set_Has_Focus(true);
		RowTexts[row].Sponsor->Set_Has_Focus(true);
		RowTexts[row].Reward->Set_Has_Focus(true);
	} else {
		RowTexts[row].Type->Set_Has_Focus(false);
		RowTexts[row].Level->Set_Has_Focus(false);
		RowTexts[row].Sponsor->Set_Has_Focus(false);
		RowTexts[row].Reward->Set_Has_Focus(false);
	}
}

// @0x5A3090
void JobsInterface::Update_Slots()
{
	for (int i = 0; i < 10; i++) {
		unsigned int index = FirstRow + i;
		if (index < JobInfo.size()) {
			RowTexts[i].Type->Change_Text(JobInfo[index]->Unknown04.c_str(), 0);
			RowTexts[i].Level->Change_Text(JobInfo[index]->Unknown14.c_str(), 0);
			RowTexts[i].Sponsor->Change_Text(JobInfo[index]->Unknown24.c_str(), 0);
			RowTexts[i].Reward->Change_Text(JobInfo[index]->Unknown34.c_str(), 0);
			RowButtons[i]->Enable(true);
		} else {
			RowTexts[i].Type->Change_Text("", 0);
			RowTexts[i].Level->Change_Text("", 0);
			RowTexts[i].Sponsor->Change_Text("", 0);
			RowTexts[i].Reward->Change_Text("", 0);
			RowButtons[i]->Enable(false);
		}
		Highlight_Row(i);
	}
}

// @0x5A3240
void JobsInterface::Unknown_5A3240()
{
	if (SelectedIndex >= 0) {
		Unknown0F8[10]->Enable(true);
	} else {
		Unknown0F8[10]->Enable(false);
	}
	Unknown0F8[2]->Enable(true);
	Unknown0F8[1]->Enable(false);
	Unknown0F8[1]->Unknown_8C(true);
}

// @0x5A32B0
void JobsInterface::Unknown_5A32B0()
{
	Setup_List_Slider(0);
	Unknown_5A3930(NULL, NULL, NULL);
	Unknown0F8[10]->Enable(false);
	Update_Slots();
	Unknown_5A3240();
}

// @0x5A3390
void JobsInterface::Setup_List_Slider(int count)	// NAME 5 thunk confirmed; was Set_Slider_Range
{
	ListSlider->Set_Range((float)count, 10.0f, true);
	Update_List_Slider();
}

// @0x5A3400
void JobsInterface::Update_List_Slider()	// NAME 5 thunk confirmed; was Update_Scroll_Position
{
	int top = (int)ListSlider->Get_Value();
	if (FirstRow != top) {
		FirstRow = top;
		Update_Slots();
	}
}

// @0x5A3440
void JobsInterface::Unknown_5A3440(int category)  // NAME 1 neutral
{
	if (CurrentCategory == category) {
		return;
	}
	Unknown_5A32B0();
	CurrentCategory = category;
	for (int i = 0; i < 3; i++) {
		int id = Get_Category_Button_ID(i);
		if (CurrentCategory == i) {
			Unknown0F8[id]->IsSelected = true;
			Unknown0F8[id]->Start_Flashing(false, NULL);
		} else {
			Unknown0F8[id]->IsSelected = false;
			Unknown0F8[id]->Stop_Flashing();
		}
	}
	RefCountPtr<FontSys> title = Create_Peek(TheFontManager->Get_Style("TITLE_JNEWS00", InterfaceMesh->Peek_Mesh_Object()));
	switch (CurrentCategory) {
		case 0:
			title->Change_Text("COMBAT JOBS", 0);
			break;
		case 1:
			title->Change_Text("TRADE JOBS", 0);
			break;
		case 2:
			title->Change_Text("EXPLORE JOBS", 0);
			break;
	}
	Unknown_5A3AF0();
}

// @0x5A36F0
void JobsInterface::Accept_Job()
{
	if (SelectedIndex >= 0 && SelectedIndex < (int)JobInfo.size()) {
		Client->As_Space_Client()->Send_Packet(&StarbaseReqPacketClass(Client->As_Space_Client()->Get_Unknown1138(), 8, JobInfo[SelectedIndex]->Unknown44));
		Unknown0C4 = 3;
	}
}

// @0x5A37D0
void JobsInterface::Clear_Job_Info()
{
	for (std::vector<UIJobsInfoStruct *>::iterator it = JobInfo.begin(); it != JobInfo.end(); it++) {
		delete *it;
	}
	JobInfo.clear();
}

// @0x5A3890
void JobsInterface::Unknown_5A3890()
{
	for (std::list<UIJobsInfoStruct *>::iterator it = Unknown0EC.begin(); it != Unknown0EC.end(); it++) {
		delete *it;
	}
	std::list<UIJobsInfoStruct *> &jobs = Unknown0EC; jobs.erase(jobs.begin(), jobs.end());
}

// @0x5A3930
void JobsInterface::Unknown_5A3930(const char *title, const char *detail, const char *item)  // NAME 1 neutral
{
	RefCountPtr<FontSys> title_text = Create_Peek(TheFontManager->Get_Style("JOB_TITLE_JNEWS00", InterfaceMesh->Peek_Object()));
	if (title && *title) {
		title_text->Change_Text(title, 0);
	} else {
		title_text->Change_Text(" ", 0);
	}
	ManagedFontClass *font = TheFontManager->Find(InterfaceMesh->Peek_Object());
	if (detail && *detail) {
		font->Unknown_6D0A70("WRAP_DETAIL_JNEWS00", detail);
	} else {
		font->Unknown_6D0A70("WRAP_DETAIL_JNEWS00", " ");
	}
	RefCountPtr<FontSys> item_text = Create_Peek(TheFontManager->Get_Style("ITEM_NAME_JNEWS00", InterfaceMesh->Peek_Object()));
	if (item && *item) {
		item_text->Change_Text(item, 0);
	} else {
		item_text->Change_Text(" ", 0);
	}
}

// @0x5A3AF0
void JobsInterface::Unknown_5A3AF0()
{
	if (CurrentCategory >= 0) {
		Unknown_5A2C50();
		Update_Slots();
		Setup_List_Slider(JobInfo.size());
		FirstRow = (int)ListSlider->Get_Value();
	}
}

// @0x5A3BC0
void JobsInterface::Unknown_5A3BC0(JobListPacketClass *packet)  // NAME 1 neutral
{
	for (std::vector<JobStruct *>::iterator it = packet->JobList.begin(); it != packet->JobList.end(); it++) {
		JobStruct *job = *it;
		UIJobsInfoStruct *info = new UIJobsInfoStruct;
		info->Category = job->Unknown04;
		info->Unknown04 = job->Title;
		char buffer[16];
		info->Unknown14 = itoa(job->Unknown0C, buffer, 10);
		info->Unknown24 = job->Unknown20;
		info->Unknown34 = job->Unknown30;
		info->Unknown44 = job->Unknown00;
		Unknown0EC.push_back(info);
	}
	Unknown_5A3AF0();
}

// @0x5A3F10
void JobsInterface::On_Job_Description(JobDescriptionPacketClass *packet)
{
	if (packet->StillAvail) {
		Unknown_5A3930(packet->Title, packet->Description, JobInfo[SelectedIndex]->Unknown34.c_str());
		Unknown0F8[10]->Enable(true);
		Unknown0C4 = 0;
	} else {
		Unknown_5A3930("Job no longer available", "Sorry, this job has either just been taken by another player or has been retracted by the sponsor", "");
		Unknown0C4 = 0;
	}
}


















































































































// Two codeless layers over 0x5A3AF0 for On_Job_Accept_Reply 0x5A3FB0 (budget devices, run 2026-12-02 N25): the client calls 0x5A3AF0 out of line after the job is removed and expands it at the end; the outer layer's dead size() reads cut the nested call
static inline void Refresh_Job_List(JobsInterface *self) { self->Unknown_5A3AF0(); }	// NAME 2 builder [self 2 builder]: a layer over 0x5A3AF0 (budget device)
static inline void Refresh_Job_List_After_Delete(JobsInterface *self) { Refresh_Job_List(self); self->Unknown0EC.size(); self->Unknown0EC.size(); self->Unknown0EC.size(); self->Unknown0EC.size(); }	// device (D302): inline-helper, holds 0x5A3FB0; device (D302): dead-read x4, holds 0x5A3FB0	// NAME 2 builder [self 2 builder]: four dead size() reads cut 0x5A3AF0 out of line (lever (d))
// (inline in 0x5A3FB0 and 0x5A4430: no copy of its own in the client)
inline void JobsInterface::Remove_Job(int job_id)
{
	for (std::list<UIJobsInfoStruct *>::iterator it = Unknown0EC.begin(); it != Unknown0EC.end(); ++it) {
		UIJobsInfoStruct *job = *it;
		if (job->Unknown44 == job_id) {
			if (SelectedJobId == job_id) {
				SelectedIndex = -1;
				SelectedJobId = 0;
			}
			delete job;
			{ std::list<UIJobsInfoStruct *>::iterator where = it; Unknown0EC.erase(where++); }	// NAME 2 builder
			break;
		}
	}
}

// The job's removal written here (Remove_Job, then 0x5A3AF0 behind two layers) so the list's erase inlines with its own _P++ out of line (0x5A4A50), as the client
// @0x5A3FB0
void JobsInterface::On_Job_Accept_Reply(JobAcceptReplyPacketClass *packet)
{
	RefCountPtr<FontSys> jobtitle = Create_Peek(TheFontManager->Get_Style("JOB_TITLE_JNEWS00", InterfaceMesh->Peek_Object()));
	FAIL_IF(!jobtitle) return;
	Unknown0C4 = 0;
	char buffer[128];
	switch (packet->AcceptStatus) {
		case 0:
			if (CurrentCategory == 1) {
				_snprintf(buffer, sizeof(buffer), "%s mission will be added to your journal if you satisfy the cargo requirements of this mission.", jobtitle->Unknown_6D87D0());
				Unknown_5A3930("Acquiring Trade Job", buffer, "");
			} else {
				_snprintf(buffer, sizeof(buffer), "%s mission added to journal.", jobtitle->Unknown_6D87D0());
				Unknown_5A3930("Job Accepted", buffer, "");
			}
			break;
		case 1:
			_snprintf(buffer, sizeof(buffer), "The (%s) mission has either just been taken by another player or has been retracted by the sponsor.", jobtitle->Unknown_6D87D0());
			Unknown_5A3930("Job no longer available", buffer, "");
			break;
		case 2:
			Unknown_5A3930("Cannot Accept another mission", "You already have the maximum number of missions. Please complete them before requesting another job.", "");
			break;
		case 3:
			{
				int seconds = packet->SecondsRemaining;
				if (seconds > 60) {
					int minutes = seconds / 60;
					_snprintf(buffer, sizeof(buffer), "You have to wait another %d minute%s before your computer is ready to accept another mission.", minutes, (minutes > 1) ? "s" : "");
				} else {
					_snprintf(buffer, sizeof(buffer), "You have to wait another %d second%s before your computer is ready to accept another mission.", seconds, (seconds > 1) ? "s" : "");
				}
				Unknown_5A3930("Cannot Accept another mission now.", buffer, "");
			}
			break;
	}
	if (packet->AcceptStatus == 0 || packet->AcceptStatus == 1) {
		Remove_Job(SelectedJobId); Refresh_Job_List_After_Delete(this);









		SelectedIndex = -1;
		SelectedJobId = 0;
	}
	Unknown0F8[10]->Enable(false);
	Unknown_5A3AF0(); (void)(SelectedIndex + 1); (void)(SelectedIndex + 2); (void)(SelectedIndex + 3); (void)(SelectedIndex + 4); (void)(SelectedIndex + 5); (void)(SelectedIndex + 6); (void)(SelectedIndex + 7); (void)(SelectedIndex + 8); (void)(SelectedIndex + 9); (void)(SelectedIndex + 10); (void)(SelectedIndex + 11); (void)(SelectedIndex + 12); (void)(SelectedIndex + 13); (void)(SelectedIndex + 14); (void)(SelectedIndex + 15); (void)(SelectedIndex + 16); (void)(SelectedIndex + 17); (void)(SelectedIndex + 18);	// 18 dead sums at the end grow the pool so Remove_Job's erase inlines (its own _P++ stays out of line: 0x5A4A50)
}

// @0x5A4430
void JobsInterface::On_Job_Delete(int job_id)
{
	Remove_Job(job_id);
	Unknown_5A3AF0();
}



























// @0x5A45A0
int JobsInterface::Get_Category_Button_ID(int category)
{
	switch (category) {
		case 0:
			return(3);
		case 1:
			return(4);
		case 2:
			return(5);
	}
	G_ASSERT(0);
	return(3);
}

#include "..\shared\auxdata\permstr.h"	// (its PermStringInitClass static: 0xBE5C14, initialised by 0x5A4B00)

/*
** Reconstruction notes (JB1, 2026-11-09)
** The window's functions 0x5A1170-0x5A45A0 in the client's order, then the STL instances 0x5A45F0-0x5A4A50, the
** thunks 0x5A4AE0 / 0x5A4AF0 and the PermStringInit static 0x5A4B00.
*/
