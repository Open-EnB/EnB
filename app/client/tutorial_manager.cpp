// Earth & Beyond client (reconstruction): app\Client\tutorial_manager.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include "tutorial_manager.h"
#include "..\shared\g_assert.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwlib\wwstring.h"

#include "..\shared\message.h"
#include "wnd_file.h"















TutorialManagerClass *TutorialManagerClass::TheTutorialManager;

TutorialActionClass::TutorialActionClass(const char *speech, const char *text, bool skip_blend)	// NAME 2 builder [speech 2, text 2, skip_blend 2]
{
	Speech = nstrdup(speech);
	Text = nstrdup(text);
	SkipBlend = skip_blend;
}
TutorialActionClass::~TutorialActionClass()	// NAME 2 builder
{
	delete [] Speech;
	delete [] Text;
	Speech = 0;
	Text = 0;
}
TutorialInfoClass::TutorialInfoClass(const char *name)	// NAME 2 builder [name 2]
{
	Name = nstrdup(name);
}
TutorialInfoClass::~TutorialInfoClass()
{
	delete [] Name;
	Name = 0;
	for (std::vector<TutorialActionClass *>::iterator i = Lines.begin(); i != Lines.end(); ++i) {	// NAME 2 builder
		delete *i;
	}
	Lines.clear();
}
void TutorialInfoClass::Add_Line(const char *speech, const char *text, bool skip_blend)	// NAME 2 builder [speech 2, text 2, skip_blend 2]
{
	Lines.push_back(new TutorialActionClass(speech, text, skip_blend));
}
TutorialActionClass *TutorialInfoClass::Get_Line(int index)	// NAME 2 builder [index 2]
{
	if (index < (int)Lines.size()) {
		return Lines[index];
	}
	return 0;
}
























// 0x6AC600: the not-found report returns at once (the client destroys the ini there); one dead Completed.size() before the store spends the inline budget the client spends (_Buynode 0x6AE690 out of line, the key string's destructor inline)
TutorialManagerClass::TutorialManagerClass() : Steps(100), CurrentStep(0), CurrentLine(0), LastFinished(0)
{
	INIClass ini("tutorialdef.ini");
	if (!ini.Is_Loaded()) {
		Message_Error("Tutorial Manager", "", __FILE__, __LINE__, "tutorialdef.ini file not found");
		return;
	}




		int index = 0;
		while (true) {
			{
				char section[64];
				sprintf(section, "TUTORIAL-%d", index);
				if (ini.Find_Section(section) == 0) {
					break;
				}
				StringClass name;
				ini.Get_String(name, section, "Step", "");
				TutorialInfoClass *step = new TutorialInfoClass(name);	// NAME 2 builder
				if (Find(step->Name) != 0) {
					delete step;
					Message_Info("Tutorial Manager", "", __FILE__, __LINE__, "Duplicate tutorial step definition encountered");
				} else {
					int line = 0;
					while (true) {
						{
							char entry[64];
							sprintf(entry, "Speech%d", line);
							if (ini.Find_Entry(section, entry) == 0) {
								break;
							}
							StringClass speech;
							ini.Get_String(speech, section, entry, "");
							sprintf(entry, "Text%d", line);
							StringClass text;
							ini.Get_String(text, section, entry, "");
							bool skip_blend = ini.Get_Bool(section, "SkipBlend", false);
							step->Add_Line(speech, text, skip_blend);
						}
						line++;
					}
					Completed.size(); Steps[std::string(step->Name)] = step;	// device (D302): dead-read, holds 0x6AC600 (DV3 2026-12-09: without it residue 45; Steps[step->Name], a named key 45, insert(value_type) 64)
				}
			}
			index++;
		}
		Read_Completed_File(false);

}
// The hash_map iterator declared before the loop and assigned from begin() keeps it in registers as the client (0x5A7E80, 0x5A8100, 0x677410, 0x6ACD10) (one padding line below removed for Set_Tutorial's __LINE__)
TutorialManagerClass::~TutorialManagerClass()
{
	std::hash_map<std::string, TutorialInfoClass *>::iterator i;	// NAME 2 builder
	for (i = Steps.begin(); i != Steps.end(); ++i) {
		delete (*i).second;
	}
	Steps.clear();
	for (std::list<char *>::iterator j = Completed.begin(); j != Completed.end(); ++j) {
		delete [] *j;
	}
	Completed.clear();
	delete [] LastFinished;
	LastFinished = 0;
}

void TutorialManagerClass::Set_Instance(TutorialManagerClass *manager)
{
	TheTutorialManager = manager;
}
























void TutorialManagerClass::Set_Tutorial(const char *name)  // NAME 5 thunk probable [name 2]
{
	std::hash_map<std::string, TutorialInfoClass *>::const_iterator i = Steps.find(std::string(name));	// NAME 2 builder
	if (i == Steps.end()) {
		Message_Error("Tutorial Manager", "", __FILE__, __LINE__, "Tutorial step %s not found!", name);
		CurrentStep = 0;
	} else {
		CurrentStep = (*i).second;
	}
	CurrentLine = 0;
}

void TutorialManagerClass::Stop_Tutorial()
{
	CurrentStep = 0;
	CurrentLine = 0;
}

void TutorialManagerClass::Set_Completed(const char *name)
{
	Completed.push_back(nstrdup(name));
}

bool TutorialManagerClass::Is_Completed(const char *name)
{
	for (std::list<char *>::iterator i = Completed.begin(); i != Completed.end(); ++i) {
		if (strcmp(*i, name) == 0) {
			return true;
		}
	}
	return false;
}

bool TutorialManagerClass::Was_Just_Finished(const char *name)
{
	if (LastFinished != 0 && name != 0 && strcmp(name, LastFinished) == 0) {
		delete [] LastFinished;
		LastFinished = 0;
		return true;
	}
	return false;
}

TutorialInfoClass *TutorialManagerClass::Find(const char *name)	// NAME 2 builder [name 2]
{
	std::hash_map<std::string, TutorialInfoClass *>::iterator i = Steps.find(name);	// NAME 2 builder
	if (i == Steps.end()) return 0;
	return (*i).second;
}

TutorialActionClass *TutorialManagerClass::Get_Next_Line()
{
	if (CurrentStep == 0) {
		return 0;
	}
	TutorialActionClass *line = CurrentStep->Get_Line(CurrentLine);  // NAME 2 builder
	if (line != 0) {
		CurrentLine++;
	} else {
		delete [] LastFinished;
		LastFinished = nstrdup(CurrentStep->Name);
		CurrentStep = 0;
		CurrentLine = 0;
	}
	return line;
}
static char Completed_Text[] = "Introductory Tutorial Completed";	// client .data 0xB91A24 (a plain array: it precedes the object's literals)  // NAME 2 builder: what it is
void TutorialManagerClass::Write_Completed_File()
{
	if (!Full_Path_File_Exists("tutorial.dat")) {
		StandardFileClass file;
		file.Open("tutorial.dat", 1);
		file.Write(Completed_Text, sizeof(Completed_Text));
		file.Close();
	}
}
// 0x6AD4B0
static inline void Add_Completed_Name(std::list<char *> &list, char *name)
{
	list.push_back(name);
}
bool TutorialManagerClass::Read_Completed_File(bool ignore)
{
	if (Full_Path_File_Exists("tutorial.dat")) {
		if (!ignore) {
			Add_Completed_Name(Completed, nstrdup("Welcome"));
			Add_Completed_Name(Completed, nstrdup("WelcomeReg"));
			Add_Completed_Name(Completed, nstrdup("ClassSelectionIntro"));
			Add_Completed_Name(Completed, nstrdup("ClassSelectionIntro"));
			Add_Completed_Name(Completed, nstrdup("AvatarCreationIntro"));
			Add_Completed_Name(Completed, nstrdup("AvatarCreationHead"));
			Add_Completed_Name(Completed, nstrdup("AvatarCreationBody"));
			Add_Completed_Name(Completed, nstrdup("ShipCreationGeometry"));
			Add_Completed_Name(Completed, nstrdup("ShipCreationColor"));
			Add_Completed_Name(Completed, nstrdup("ShipCreationDecal"));
			Add_Completed_Name(Completed, nstrdup("ShipCreationName"));
			Add_Completed_Name(Completed, nstrdup("ChooseShard"));
		}
		return true;
	}
	return false;
}











































































// 0x6AD7B0: the destructor's loop form (iterator declared before it) and the step stored under an implicit key string
void TutorialManagerClass::Reload()
{
	Stop_Tutorial();
	std::hash_map<std::string, TutorialInfoClass *>::iterator i;	// NAME 2 builder
	for (i = Steps.begin(); i != Steps.end(); ++i) {
		delete (*i).second;
	}
	Steps.clear();
	for (std::list<char *>::iterator j = Completed.begin(); j != Completed.end(); ++j) {
		delete [] *j;
	}
	Completed.clear();
	if (LastFinished != 0) {
		delete [] LastFinished;
		LastFinished = 0;
	}
	INIClass ini("tutorialdef.ini");
	if (!ini.Is_Loaded()) {
		Message_Error("Tutorial Manager", "", __FILE__, __LINE__, "tutorialdef.ini file not found");
	} else {





		int index = 0;
		while (true) {
			{
				char section[64];
				sprintf(section, "TUTORIAL-%d", index);
				if (ini.Find_Section(section) == 0) {
					break;
				}
				StringClass name;
				ini.Get_String(name, section, "Step", "");
				TutorialInfoClass *step = new TutorialInfoClass(name);	// NAME 2 builder
				if (Find(step->Name) != 0) {
					delete step;
					Message_Info("Tutorial Manager", "", __FILE__, __LINE__, "Duplicate tutorial step definition encountered");
				} else {
					int line = 0;
					while (true) {
						{
							char entry[64];
							sprintf(entry, "Speech%d", line);
							if (ini.Find_Entry(section, entry) == 0) {
								break;
							}
							StringClass speech;
							ini.Get_String(speech, section, entry, "");
							sprintf(entry, "Text%d", line);
							StringClass text;
							ini.Get_String(text, section, entry, "");
							bool skip_blend = ini.Get_Bool(section, "SkipBlend", false);
							step->Add_Line(speech, text, skip_blend);
						}
						line++;
					}
					Steps[step->Name] = step;
				}
			}
			index++;
		}
	}
}

/*
**	Reconstruction notes
**
**	client.exe 0x6AC280-0x6AD7B0 (then the table's and the list's instances to about 0x6AEE60):
**	TutorialActionClass's ctor/dtor 0x6AC180 / 0x6AC1C0, TutorialInfoClass's ctor 0x6AC200,
**	destructor 0x6AC280, Add_Line 0x6AC340 and Get_Line 0x6AC5C0 (both without a
**	caller, inlined where used), the manager's constructor 0x6AC600 (the table built as Steps(100)), the
**	destructor 0x6ACD10, Set_Instance 0x6ACF30 (0xBE66C8), Set_Tutorial 0x6ACF50, Stop_Tutorial 0x6AD080,
**	Set_Completed 0x6AD0A0, Is_Completed 0x6AD120, Was_Just_Finished 0x6AD1A0, Find 0x6AD230 (no caller;
**	identical bytes to buff_database.cpp's 0x677660), Get_Next_Line 0x6AD350, Write_Completed_File 0x6AD3E0
**	and Read_Completed_File 0x6AD4B0 (tutorial.dat through wnd_file.cpp's StandardFileClass), Reload
**	0x6AD7B0 (no caller). The loaders read sections TUTORIAL-0, TUTORIAL-1, ... until one is missing, and
**	in each the entries Speech0/Text0, Speech1/Text1, ... until a Speech%d is missing; the reports sit on
**	the client's lines 94 / 114 (constructor), 190 (Set_Tutorial) and 382 / 402 (Reload) (D25). Forms as
**	in buff_database.cpp: the indices outside their loops, incremented after an inner block; the
**	duplicate test first. Callers: 0x526DE0 (new, Set_Instance, delete), 0x783B50 / 0x784C90 (Set_Tutorial,
**	Get_Next_Line, Stop_Tutorial), 31 callers each of Set_Completed and Is_Completed.
*/
