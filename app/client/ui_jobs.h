// Earth & Beyond client (reconstruction): app\client\ui_jobs.h, the job board window (the client's ui_jobs.cpp per its
// asserts; this header's name is provisional, NAME 1). Laid out from the constructor 0x5A1170 and the destructor 0x5A1540
// (JB1, 2026-11-09).
#ifndef UI_JOBS_H  // NAME 1 [ui_jobs.h]: provisional header name for ui_jobs.cpp
#define UI_JOBS_H

#include "sclient_views.h"
#include "ui_inv.h"		// UIInvRobjStripClass, the strips of slots
#include "..\..\wwlib\ref_ptr.h"
#include <string>
#include <vector>
#include <list>

class GadgetSlider;				// gd_slider.h's slider (+0xAC)
class UIMeshBttnClass;		// gd_uimesh.h's buttons (+0xF8, +0x124)
class FontSys;					// fontmanager.h's text objects (+0x14C)
class JobListPacketClass;		// pkjoblist.h's packets
class JobDescriptionPacketClass;
class JobAcceptReplyPacketClass;

// One job as the window keeps it (0x48 bytes; made from a JOB_LIST 147 JobStruct by 0x5A3BC0, copied by 0x5A2C50)
class JobInfoClass  // NAME 5 thunk confirmed: contained-type search (IM8 ccs.py), 6 of 8 slots, 8e-12 expected false; was UIJobsInfoStruct
{ public:
	JobInfoClass() : Category(0), Unknown04(""), Unknown14(""), Unknown24(""), Unknown34(""), Unknown44(0) {}	// (inline: 0x5A2C50, 0x5A3BC0)  // NAME 2 builder
	~JobInfoClass() { Unknown04.erase(); Unknown24.erase(); Unknown34.erase(); }	// 0x5A2250 (out of line after slot +0x58, the first caller)  // NAME 2 builder

	int Category;										// +0x00: the category (JobStruct +0x04; 0 combat, 1 trade, 2 explore: what +0xD4 picks)	// NAME 3 agree qwen+sonnet; was Unknown00
	std::string Unknown04;								// +0x04: the first column's text (JobStruct +0x10)
	std::string Unknown14;								// +0x14: the level (JobStruct +0x0C as text)
	std::string Unknown24;								// +0x24: the sponsor (JobStruct +0x20)
	std::string Unknown34;								// +0x34: the reward (JobStruct +0x30)
	int Unknown44;										// +0x44: the job id (JobStruct +0x00)
};

// One row of the list (0x10 bytes, ten at +0x14C; constructor 0x5A1390 and destructor 0x5A13B0 out of line after the
// window's constructor, for its vector constructor)
struct UIJobsRowStruct	// NAME 1: neutral (D10)
{
	UIJobsRowStruct() {}	// 0x5A1390 (the client has it before the destructor; the implicit one comes behind)  // NAME 2 builder
	~UIJobsRowStruct() { Type = NULL; Level = NULL; Sponsor = NULL; Reward = NULL; }	// 0x5A13B0

	RefCountPtr<FontSys> Type;							// +0x00 'Type%02d_JNEWS00'  // NAME 2: its style's name
	RefCountPtr<FontSys> Level;							// +0x04 'Level%02d_JNEWS00'  // NAME 3 agree qwen+sonnet: its style's name
	RefCountPtr<FontSys> Sponsor;						// +0x08 'Sponsor%02d_JNEWS00'  // NAME 3 agree qwen+sonnet: its style's name
	RefCountPtr<FontSys> Reward;						// +0x0C 'Reward%02d_JNEWS00'  // NAME 3 agree qwen+sonnet: its style's name
};

// ui_jobs.cpp's job board window (0x1F8 bytes, tables 0xAF27E4 / 0xAF27D8 / 0xAF27CC; made by 0x69F8F0, sbaseview.cpp,
// case 8: the starbase view's +0x194)
class JobsInterface : public MeshInterfaceClass  // NAME 5 thunk confirmed; was UIJobsClass: 9 of 22 slots land, chance 2.6e-18 (FS 2026-12-04)
{
public:
	JobsInterface(SpaceClientClass *client);						// 0x5A1170 (the starbase view's 0x69F8F0, case 8)  // NAME 3 agree qwen+sonnet [client 3 agree]: what 0x69F8F0 passes
	virtual ~JobsInterface();								// 0x5A1540 (G_ASSERT 'State == UI_CLOSED', l.98; deleting 0x5A1510)  // NAME 5 thunk confirmed
	virtual void One_Time();							// 0x5A1760  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x5A2050  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x5A2480	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x5A2560  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x5A25B0  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// 0x5A2010  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	protected: void Process_Selection(int row); public:						// 0x5A2730: row picked (FAIL_IFs l.358 / l.359), its description asked for	// NAME 5 thunk confirmed [row 3]; was Select_Row (Unknown_5A2730): Process_Selection 5 of 11 role slots land, chance 6.6e-11 (LX 2026-12-04)
	void Set_Description_Text(int index, bool show, const char *text);	// 0x5A2900 (FAIL_IF '!font', l.380; no caller)  // NAME 3 agree qwen+sonnet [index 1 neutral, show 1 neutral, text 1 neutral]; was Unknown_5A2900: as ui_manu.cpp's 0x5B1AF0
	void Set_Sort_Column(int column);					// 0x5A2A30: the sort column picked (again: the order turned round)  // NAME 3 agree qwen+sonnet [column 3 agree]; was Unknown_5A2A30: neutral
	int Compare_Jobs(JobInfoClass *a, JobInfoClass *b, int column);	// 0x5A2AA0: a against b on column  // NAME 3 agree qwen+sonnet [a 1 neutral, b 1 neutral, column 3 agree]; was Unknown_5A2AA0: neutral
	void Unknown_5A2C50();								// 0x5A2C50: the jobs of the category, sorted, into JobInfo  // NAME 1 neutral
	void Highlight_Row(int row);						// 0x5A2FB0: the row's texts highlighted when it is the pick  // NAME 3 agree qwen+sonnet [row 3 agree]; was Unknown_5A2FB0: neutral
	protected: void Update_Slots(); public:								// 0x5A3090: the rows refilled	// NAME 5 thunk confirmed; was Refresh_Rows (Unknown_5A3090): Update_Slots family, 4/4 Refresh_Rows 8.3e-7 over 10,594 candidates, 5/5 with CommandsInterface 1.1e-4 over 766k (MH 2026-12-04); protected
	void Unknown_5A3240();								// 0x5A3240: the buttons by the pick  // NAME 1 neutral
	void Unknown_5A32B0();								// 0x5A32B0: the slider to the top, the texts and the rows emptied  // NAME 1 neutral
	protected: void Setup_List_Slider(int count); public:						// 0x5A3390: the slider over count rows	// NAME 5 thunk confirmed [count 3]; was Set_Slider_Range: Setup_List_Slider 8 of 10 role slots land, chance 1.1e-18; hash-tied with Refresh_Scroller_Limit: the code pairs it with Update_List_Slider (LX 2026-12-04)
	protected: void Update_List_Slider(); public:								// 0x5A3400: the first row from the slider (the rows refilled when it moved)	// NAME 5 thunk confirmed; was Update_Scroll_Position (Unknown_5A3400): Update_List_Slider 7 of 9 role slots land, chance 1.2e-16 (LX 2026-12-04)
	void Unknown_5A3440(int category);					// 0x5A3440: a category picked ('COMBAT JOBS' / 'TRADE JOBS' / 'EXPLORE JOBS')  // NAME 3 agree qwen+sonnet [category]: neutral
	private: void Accept_Job(); public:								// 0x5A36F0: the pick accepted (StarbaseReqPacketClass 8)	// NAME 5 thunk probable; was Unknown_5A36F0: private (access Q>A 16 hits / 0.69 expected, 0.0026; MH sigpass 2026-12-04)
	void Clear_Job_Info();								// 0x5A37D0: JobInfo emptied	// NAME 3 agree qwen+sonnet; was Unknown_5A37D0
	void Unknown_5A3890();								// 0x5A3890: the job list emptied  // NAME 1 neutral
	void Unknown_5A3930(const char *title, const char *detail, const char *item);	// 0x5A3930: the description's texts  // NAME 1 [title, detail, item]: neutral
	void Unknown_5A3AF0();								// 0x5A3AF0: the list rebuilt for the category  // NAME 1 neutral
	void Unknown_5A3BC0(JobListPacketClass *packet);	// 0x5A3BC0 (JOB_LIST 147)  // NAME 3 agree qwen+sonnet [packet]: the handler's packet
	void On_Job_Description(JobDescriptionPacketClass *packet);	// 0x5A3F10 (JOB_DESCRIPTION 148)  // NAME 3 agree qwen+sonnet [packet 3 agree]; was Unknown_5A3F10: the handler's packet
	void On_Job_Accept_Reply(JobAcceptReplyPacketClass *packet);	// 0x5A3FB0 (JOB_ACCEPT_REPLY 150; FAIL_IF '!jobtitle', l.826)  // NAME 3 agree qwen+sonnet [packet 3 agree]; was Unknown_5A3FB0: the handler's packet
	void Clear_Selection() { SelectedIndex = -1; SelectedJobId = 0; }	// (inline in 0x5A2050 / 0x5A4430: resets the selection)  // NAME 2 builder: resets SelectedIndex and SelectedJobId
	void On_Job_Delete(int job_id);					// 0x5A4430 (JOB_DELETE 149)  // NAME 3 agree qwen+sonnet [job_id 3 agree]; was Unknown_5A4430: the packet's JobID
	static int Get_Category_Button_ID(int category);			// 0x5A45A0 (cdecl; G_ASSERT(0), l.921): the category's button  // NAME 3 agree qwen+sonnet [category 3 agree]; was Unknown_5A45A0: neutral

	GadgetSlider *ListSlider;							// +0x0AC (the list's slider)	// NAME 3 agree qwen+sonnet; was Unknown0AC
	RefCountPtr<RObjInventoryInterface> Unknown0B0;  // NAME 1 neutral: +0x0B0 'JNEWS00.C00'
	int FirstRow;										// +0x0B4 the first row shown	// NAME 3 agree qwen+sonnet; was Unknown0B4
	int Unknown0B8;										// +0x0B8
	int State;											// +0x0BC (UI_CLOSED when shut)  // NAME 5 assert: ui_jobs.cpp l.98
	int Unknown0C0;										// +0x0C0
	int Unknown0C4;										// +0x0C4: a request pending (2 a description, 3 an accept; slot +0x68 waits)
	int Unknown0C8;										// +0x0C8
	int SelectedIndex;										// +0x0CC the pick in JobInfo (-1 for none)	// NAME 3 agree qwen+sonnet; was Unknown0CC
	int SelectedJobId;										// +0x0D0 the pick's job id (0 for none)	// NAME 3 agree qwen+sonnet; was Unknown0D0
	int CurrentCategory;										// +0x0D4 the category shown (-1 for none)	// NAME 3 agree qwen+sonnet; was Unknown0D4
	bool SortReversed;									// +0x0D8 the order turned round	// NAME 3 agree qwen+sonnet; was Unknown0D8
	std::vector<JobInfoClass *> JobInfo;			// +0x0DC the category's jobs, sorted  // NAME 2 builder: the FAIL_IF's
	std::list<JobInfoClass *> Unknown0EC;			// +0x0EC every job (JOB_LIST 147 adds, JOB_DELETE 149 takes out)  // NAME 1 neutral: the placeholder kept (IM8 renamed only its type)
	UIMeshBttnClass *Unknown0F8[11];  // NAME 1 neutral: +0x0F8 slot +0x54's buttons 1..10 ('exit', 'exit_button', 'button00'..'button02', 'name', 'Level', 'Sponsor', 'Reward', 'accept')
	UIMeshBttnClass *RowButtons[10];					// +0x124 the rows' buttons ('name%02d')	// NAME 3 agree qwen+sonnet; was Unknown124
	UIJobsRowStruct RowTexts[10];						// +0x14C the rows' texts	// NAME 3 agree qwen+sonnet; was Unknown14C
	int SortColumns[3];									// +0x1EC the sort columns, first the main one	// NAME 3 agree qwen+sonnet; was Unknown1EC
};

#endif // UI_JOBS_H
