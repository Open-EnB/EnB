// Earth & Beyond client (reconstruction): app\Common\optdlg.cpp, the options dialog (WinMain's -MENU, 0x846C90:
// a tab control 0x3FB with one page per entry of the page table, each page a table of controls set from and saved
// to startup.arg). So far the folder browser's callback 0x846B80, 0x846CD0, 0x846D10, the dialog procedure 0x8472E0 and
// 0x847CD0, 0x846FC0 and the page procedures 0x847630, 0x8476C0, 0x847BB0, 0x847C40 (all exact). Notes at the end.
#include "wwlib/win.h"
#include <commctrl.h>
#include <shlobj.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "argv.h"
#include "ffactory.h"
#include "wwfile.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwlib\nstrdup.h"
#include "..\shared\g_assert.h"

// One control of an options page (0x50 bytes; a table ends with Type 3)
struct OptionChoiceStruct	// NAME 1: neutral (D10)
{
	const char *Display;								// +0x00 (the combo box's text; NULL ends the list)  // NAME 1: neutral
	const char *Value;									// +0x04 (the value written to startup.arg)  // NAME 1: neutral
};

struct OptionControlStruct	// NAME 1: neutral (D10)
{
	int Id;												// +0x00 (the dialog item)  // NAME 1: neutral
	char Name[0x44];									// +0x04 (the command-line option, '-LOGIN')  // NAME 1: neutral
	int Type;											// +0x48 (0 check box, 1 edit, 2 combo box, 3 end of table)  // NAME 1: neutral
	OptionChoiceStruct *Choices;						// +0x4C (the combo box's entries)  // NAME 1: neutral
};

// One page of the tab control (0x10 bytes)
struct OptionPageStruct	// NAME 1: neutral (D10)
{
	const char *Name;									// +0x00 (the tab's text)  // NAME 1: neutral
	int Id;												// +0x04 (the page's dialog template)  // NAME 1: neutral
	DLGPROC Proc;										// +0x08  // NAME 1: neutral
	HWND Window;										// +0x0C  // NAME 1: neutral
};

BOOL CALLBACK Account_Page_Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);	// NAME 3 agree qwen+sonnet [hDlg 2, uMsg 2, wParam 2, lParam 2]; was Unknown_847630: the Account page's procedure

static OptionPageStruct Option_Pages[] = {	// NAME 3 agree qwen+sonnet; was Unknown_BAF730: neutral (D10), the page table
	{ "Account", 111, Account_Page_Proc, NULL },
};

static const char *Unknown_BAF740 = "startup.arg";	// NAME 1 [Unknown_BAF740]: neutral (D10)

static OptionControlStruct Account_Page_Controls[] = {	// NAME 3 agree qwen+sonnet; was Unknown_BAF748: neutral (D10), the Account page's controls
	{ 1000, "-LOGIN", 1, NULL },
	{ 1001, "-PASSWORD", 1, NULL },
	{ -1, "", 3, NULL },
};

static char *Server_Choices[2 * 257];	// NAME 3 agree qwen+sonnet; was Unknown_BF35AC: neutral (D10), the servers from servers.ini (0x8476C0); a flat char *[] of 257 Display / Value pairs: the client's .bss slot is 4-aligned (0xBF35AC; VC6 aligns a struct array to 8) and Eula_Background_Brush follows at +0x808 (the 257th pair, the terminator, unreferenced), as WM_DESTROY frees it

static OptionControlStruct Server_Page_Controls[] = {	// NAME 3 agree qwen+sonnet; was Unknown_BAF838: neutral (D10), the server page's controls (0x8476C0)
	{ 1020, "-s", 0, NULL },
	{ 1021, "-c", 0, NULL },
	{ 1041, "-g", 0, NULL },
	{ 1027, "-TASK", 0, NULL },
	{ 1022, "-SERVER_ADDR", 2, (OptionChoiceStruct *)Server_Choices },
	{ 1044, "-GLOBAL_ADDR", 1, NULL },
	{ 1029, "-TEST_PATH", 1, NULL },
	{ 1036, "-ENABLE_MESSAGES", 0, NULL },
	{ 1037, "-NO_AUTHAUTH", 0, NULL },
	{ -1, "", 3, NULL },
};

static OptionControlStruct Unknown_BAFB58[] = {	// NAME 1 [Unknown_BAFB58]: neutral (D10), the 0x847BB0 page's controls
	{ 1007, "-ORACLE", 0, NULL },
	{ 1039, "-SHUTDOWN_EMPTY", 0, NULL },
	{ 1027, "-STATS", 0, NULL },
	{ 1031, "-LOGS", 0, NULL },
	{ 1032, "-PROXY_ADDR", 1, NULL },
	{ 1033, "-PROXY_PORT", 1, NULL },
	{ -1, "", 3, NULL },
};

static OptionChoiceStruct Protocol_Choices[] = {	// NAME 3 agree qwen+sonnet; was Unknown_BAFD88: neutral (D10), -PROTOCOL's choices
	{ "", "" },
	{ "Memory", "MEMORY" },
	{ "TCP", "TCP" },
	{ "UDP", "UDP" },
	{ NULL, NULL },
};

static OptionControlStruct Unknown_BAFDB0[] = {	// NAME 1 [Unknown_BAFDB0]: neutral (D10), the 0x847C40 page's controls
	{ 1026, "-NOSTARTUPMOVIE", 0, NULL },
	{ 1012, "-NOPROJECTORS", 0, NULL },
	{ 1009, "-NOSHADOWS", 0, NULL },
	{ 1010, "-NOMUSIC", 0, NULL },
	{ 1008, "-NOAUDIO", 0, NULL },
	{ 1023, "-FASTSTART", 0, NULL },
	{ 1024, "-NOCLASSRESTRICTIONS", 0, NULL },
	{ 1027, "-SUPERCLIENT", 0, NULL },
	{ 1005, "-SECT", 1, NULL },
	{ 1013, "-PROTOCOL", 2, Protocol_Choices },
	{ -1, "", 3, NULL },
};

void Load_Control(OptionControlStruct *control, HWND dialog);	// NAME 3 agree qwen+sonnet [control 1 neutral, dialog 1 neutral]; was Unknown_846D10: neutral (D10), one control set from startup.arg's options / neutral

// @0x846B80
int CALLBACK Unknown_846B80(HWND hwnd, UINT uMsg, LPARAM lParam, LPARAM lpData)	// NAME 1 [Unknown_846B80]: neutral (D10), the folder browser's callback (BFFM_INITIALIZED selects the folder lpData names)
{
	if (uMsg == BFFM_INITIALIZED) {
		char path[256];										// NAME 1 [path]: neutral
		strcpy(path, (const char *)lpData);
		while (strlen(path) != 0 && !isgraph(path[strlen(path) - 1])) {
			path[strlen(path) - 1] = '\0';
		}
		if (strlen(path) != 0) {
			SendMessage(hwnd, BFFM_SETSELECTION, TRUE, (LPARAM)path);
		}
	}
	return 0;
}

BOOL CALLBACK Options_Dialog_Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);  // NAME 2 builder [Options_Dialog_Proc, hDlg, uMsg, wParam, lParam]: forward decl
// @0x846C90
bool Unknown_846C90()	// NAME 1 [Unknown_846C90]: the -MENU dialog; false ends the program
{
	InitCommonControls();
	if (DialogBoxParamA(ProgramInstance, MAKEINTRESOURCE(0x6A), NULL, Options_Dialog_Proc, 0) == 2) {
		return(false);
	}
	return(true);
}

// @0x846CD0
void Load_Page_Controls(OptionControlStruct *controls, HWND dialog)	// NAME 3 agree qwen+sonnet [controls 1 neutral, dialog 1 neutral]; was Unknown_846CD0: neutral (D10), a page's controls set (the page procedures inline it) / neutral
{
	for (int index = 0; ; index++) { OptionControlStruct *control = &controls[index];	// NAME 1 [index, control]: neutral
		if (control->Type == 3) return; Load_Control(control, dialog);
	}
}

// 0x846D10 has external linkage: out of line in the page procedures (0x8476C0), as the client calls it
// @0x846D10
void Load_Control(OptionControlStruct *control, HWND dialog)	// NAME 3 agree qwen+sonnet [control 1 neutral, dialog 1 neutral]: one control set from startup.arg's options
{
	ArgvClass argv(false, true);
	if (control->Type == 3) {
		return;
	}
	if (control->Type == 0) {
		if (argv.Find(control->Name)) {
			SendDlgItemMessage(dialog, control->Id, BM_SETCHECK, 1, 0);
		}
	} else if (control->Type == 1) {
		const char *value = argv.Find_Value(control->Name);	// NAME 1 [value]: neutral
		if (value != NULL) {
			char text[260];								// NAME 1 [text]: neutral
			strcpy(text, value);
			SendDlgItemMessage(dialog, control->Id, WM_SETTEXT, 0, (LPARAM)text);
		}
	} else if (control->Type == 2) {
		const char *value = argv.Find_Value(control->Name);	// NAME 1 [value]: neutral
		SendDlgItemMessage(dialog, control->Id, CB_RESETCONTENT, 0, 0);
		if (control->Choices != NULL) {
			bool found = false;							// NAME 1 [found]: neutral
			int i;
			for (i = 0; control->Choices[i].Display != NULL; i++) {
				SendDlgItemMessage(dialog, control->Id, CB_INSERTSTRING, (WPARAM)-1, (LPARAM)control->Choices[i].Display);
				if (value != NULL && stricmp(value, control->Choices[i].Value) == 0) {
					SendDlgItemMessage(dialog, control->Id, CB_SETCURSEL, i, 0);
					found = true;
				}
			}
			if (SendDlgItemMessage(dialog, control->Id, CB_GETCURSEL, 0, 0) == CB_ERR) {
				SendDlgItemMessage(dialog, control->Id, CB_SETCURSEL, 0, 0);
			}
			if ((GetWindowLong(GetDlgItem(dialog, control->Id), GWL_STYLE) & 0xF) == CBS_DROPDOWNLIST) {
				if (!found) {
					SendDlgItemMessage(dialog, control->Id, CB_SETCURSEL, i, 0);
				}
			} else if (!found && value != NULL) {
				int index = SendDlgItemMessage(dialog, control->Id, CB_INSERTSTRING, (WPARAM)-1, (LPARAM)value);	// NAME 1 [index]: neutral
				SendDlgItemMessage(dialog, control->Id, CB_SETCURSEL, index, 0);
			}
		}
	}
}


// @0x846FC0
// An index loop with a pointer to the entry: a pointer loop (control++) keeps case 2's Choices in edi, where the
// client keeps the dialog, copies the name (lea edi, [esi]) and reloads Choices; the 260-byte buffers in its order
void Save_Page_Controls(OptionControlStruct *controls, FILE *file, HWND dialog)	// NAME 3 agree qwen+sonnet [controls 1 neutral, file 1 neutral, dialog 1 neutral]; was Unknown_846FC0: neutral (D10), a page's controls into the options and the file / neutral
{
	ArgvClass argv(false, true);
	for (int index = 0; ; index++) { OptionControlStruct *control = &controls[index];	// NAME 1 [index, control]: neutral
		if (control->Name != NULL && strlen(control->Name) != 0) {
			argv.Remove_Value(control->Name);
		}
		if (control->Type == 3) {
			return;
		}
		if (control->Type == 0) {
			if (SendDlgItemMessage(dialog, control->Id, BM_GETCHECK, 0, 0)) {
				argv.Add_Value(control->Name);
				if (file != NULL) {
					fprintf(file, "%s\n", control->Name);
				}
			}
		} else if (control->Type == 1) {
			char text[_MAX_PATH];								// NAME 1 [text]: neutral
			text[0] = '\0';
			SendDlgItemMessage(dialog, control->Id, WM_GETTEXT, 256, (LPARAM)text);
			if (strlen(text) != 0) {
				argv.Add_Value(control->Name, text);
				if (file != NULL) {
					fprintf(file, "%s\n", control->Name);
					fprintf(file, "%s\n", text);
				}
			}
		} else if (control->Type == 2) {
			int selection = SendDlgItemMessage(dialog, control->Id, CB_GETCURSEL, 0, 0);	// NAME 1 [selection]: neutral
			int last = -1;								// NAME 1 [last]: neutral
			for (int i = 0; control->Choices[i].Display != NULL; i++) {
				last = i;
			}
			if (selection > last) {
				char text[_MAX_PATH];							// NAME 1 [text]: neutral
				SendDlgItemMessage(dialog, control->Id, CB_GETLBTEXT, selection, (LPARAM)text);
				argv.Add_Value(control->Name, text);
				fprintf(file, "%s\n", control->Name);
				fprintf(file, "%s\n", text);
			} else if (selection == CB_ERR) {
				char text[_MAX_PATH];							// NAME 1 [text]: neutral
				SendDlgItemMessage(dialog, control->Id, WM_GETTEXT, 256, (LPARAM)text);
				if (strlen(text) != 0) {
					argv.Add_Value(control->Name, text);
					fprintf(file, "%s\n", control->Name);
					fprintf(file, "%s\n", text);
				}
			} else {
				const char *value = control->Choices[selection].Value;	// NAME 1 [value]: neutral
				if (value != NULL && strlen(value) != 0) {
					argv.Add_Value(control->Name, value);
					if (file != NULL) {
						fprintf(file, "%s\n", control->Name);
						fprintf(file, "%s\n", control->Choices[selection].Value);
					}
				}
			}
		}
	}
}

// @0x8472E0
BOOL CALLBACK Options_Dialog_Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)	// NAME 3 agree qwen+sonnet; was Unknown_8472E0: neutral (D10), the options dialog's procedure (0x846C90's DialogBoxParam)
{
	ArgvClass argv(false, true);
	switch (uMsg) {
		case WM_INITDIALOG:
		{
			argv.Load_File(Unknown_BAF740);
			for (unsigned i = 0; i < sizeof(Option_Pages) / sizeof(Option_Pages[0]); i++) {
				TCITEM item;							// NAME 1 [item]: neutral
				item.pszText = (char *)Option_Pages[i].Name;
				item.cchTextMax = strlen(Option_Pages[i].Name);
				item.mask = TCIF_TEXT;
				SendDlgItemMessage(hDlg, 0x3FB, TCM_INSERTITEM, i, (LPARAM)&item);
				HWND page = CreateDialogParam(ProgramInstance, MAKEINTRESOURCE(Option_Pages[i].Id), hDlg, Option_Pages[i].Proc, 0);	// NAME 1 [page]: neutral
				Option_Pages[i].Window = page;
				RECT dialog_rect;						// NAME 1 [dialog_rect]: neutral
				RECT tab_rect;							// NAME 1 [tab_rect]: neutral
				GetWindowRect(hDlg, &dialog_rect);
				GetWindowRect(GetDlgItem(hDlg, 0x3FB), &tab_rect);
				SetWindowPos(page, NULL, tab_rect.left - dialog_rect.left, tab_rect.top - dialog_rect.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
				if (i == 0) {
					ShowWindow(page, SW_SHOW);
				} else {
					ShowWindow(page, SW_HIDE);
				}
			}
			return TRUE;
		}

		case WM_ACTIVATE:
			return FALSE;

		case WM_NOTIFY:
		{
			NMHDR header = *(NMHDR *)lParam;			// NAME 1 [header]: neutral
			if (header.code == TCN_SELCHANGE) {
				int selection = TabCtrl_GetCurSel(GetDlgItem(hDlg, 0x3FB));	// NAME 1 [selection]: neutral
				for (unsigned i = 0; i < sizeof(Option_Pages) / sizeof(Option_Pages[0]); i++) {
					if (selection != (int)i) {
						ShowWindow(Option_Pages[i].Window, SW_HIDE);
					} else {
						ShowWindow(Option_Pages[i].Window, SW_SHOWNORMAL);
					}
				}
			}
			return TRUE;
		}

		case WM_COMMAND:
			if (LOWORD(wParam) == IDCANCEL) {
				EndDialog(hDlg, IDCANCEL);
			} else if (LOWORD(wParam) == IDOK) {
				file_auto_ptr file(_TheFileFactory, Unknown_BAF740);	// NAME 1 [file]: neutral
				FILE *fp = fopen(file->File_Name(), "w");	// NAME 1 [fp]: neutral
				if (fp != NULL) {
					fprintf(fp, "# This file is auto-generated by the options dialog\n");
					SendMessage(Option_Pages[0].Window, 0x7E8, 0, (LPARAM)fp);
					fclose(fp);
				}
				EndDialog(hDlg, IDOK);
			}
			break;
	}
	return FALSE;
}

// @0x847630
// The inlined 0x846CD0 loads the first Type into ecx and the table into eax before its first test only with the entry
// pointer taken before the test (0x846CD0's loop); an index test 'controls[i].Type != 3' compares memory there
BOOL CALLBACK Account_Page_Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)	// NAME 3 agree qwen+sonnet [hDlg 2, uMsg 2, wParam 2, lParam 2]: the prototype's tag (line 42)
{
	switch (uMsg) {
		case WM_INITDIALOG:
			{
			OptionControlStruct *controls = Account_Page_Controls;	// NAME 1 [controls]: neutral
			Load_Page_Controls(controls, hDlg);
			}
			return TRUE;

		case 0x7E8:
			Save_Page_Controls(Account_Page_Controls, (FILE *)lParam, hDlg);
			break;
	}
	return FALSE;
}





















































































































































// @0x8476C0
// Ends with the inlined 0x846CD0 over its own table (0x847630's form); 0x846D10 stays out of line only inside the
// '#pragma auto_inline(off)' around it (without it this inlines 0x846D10: len 1510 against the client's 1002)
BOOL CALLBACK Server_Page_Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)	// NAME 3 agree qwen+sonnet; was Unknown_8476C0: neutral (D10), the server page's procedure (servers.ini's list for -SERVER_ADDR)
{
	switch (uMsg) {
		case WM_INITDIALOG:
		{
			INIClass ini;
			ini.Load("servers.ini");
			G_ASSERT(ini.Is_Loaded());
			char entry[260];									// NAME 1 [entry]: neutral
			char value[260];									// NAME 1 [value]: neutral
			signed char count = 0;								// NAME 1 [count]: neutral
			int i = 0;
			sprintf(entry, "Server%d", i);
			while (ini.Get_String("Servers", entry, "", value, 256)) {
				count++;
				i++;
				sprintf(entry, "Server%d", i);
			}
			int server_count = count;




			G_ASSERT(server_count < 256);
			memset(Server_Choices, 0, (server_count + 1) * sizeof(OptionChoiceStruct));
			for (i = 0; i < server_count; i++) {
				sprintf(entry, "Server%d", i);
				if (ini.Get_String("Servers", entry, "", value, 256)) {
					char *name = strtok(value, ",");			// NAME 1 [name]: neutral
					char *address = strtok(NULL, ",");			// NAME 1 [address]: neutral
					if (name != NULL && address != NULL) {
						sprintf(entry, "%s   %s", name, address);
						((OptionChoiceStruct *)Server_Choices)[i].Display = nstrdup(entry);
						((OptionChoiceStruct *)Server_Choices)[i].Value = nstrdup(address);
					}
				}
			}
			}
			{
			OptionControlStruct *controls = Server_Page_Controls;	// NAME 1 [controls]: neutral
			Load_Page_Controls(controls, hDlg);
			}
			return TRUE;

		case WM_DESTROY:
		{
			char **list = Server_Choices;			// NAME 1 [list]: neutral
			for (int i = 0; list[i] != NULL; i++) {
				delete list[i];
				list[i] = NULL;
			}
			break;
		}

		case WM_COMMAND:
			if (LOWORD(wParam) == 0x406) {
				char path[256];									// NAME 1 [path]: neutral
				memset(path, 0, sizeof(path));
				SendDlgItemMessage(hDlg, 0x405, WM_GETTEXT, 255, (LPARAM)path);
				BROWSEINFO browse_info;								// NAME 3 agree qwen+sonnet; was info: neutral
				memset(&browse_info, 0, sizeof(browse_info));
				browse_info.hwndOwner = hDlg;
				browse_info.pszDisplayName = path;
				browse_info.lpszTitle = "Select the directory with your test files:";
				browse_info.ulFlags = BIF_EDITBOX;
				browse_info.lpfn = Unknown_846B80;
				browse_info.lParam = (LPARAM)path;
				LPITEMIDLIST pidl = SHBrowseForFolder(&browse_info);	// NAME 1 [pidl]: neutral
				if (pidl != NULL) {
					SHGetPathFromIDList(pidl, path);
					LPMALLOC shell_malloc = NULL;				// NAME 1 [shell_malloc]: neutral
					if (SUCCEEDED(SHGetMalloc(&shell_malloc))) {
						shell_malloc->Free(pidl);
						shell_malloc->Release();
					}
					if (strlen(path) != 0) {
						if (path[strlen(path) - 1] == '\\') {
							path[strlen(path) - 1] = '\0';
						}
						SendDlgItemMessage(hDlg, 0x405, WM_SETTEXT, 0, (LPARAM)path);
					}
				}
			}
			break;

		case 0x7E8:
			Save_Page_Controls(Server_Page_Controls, (FILE *)lParam, hDlg);
			break;
	}
	return FALSE;
}

// @0x847BB0
// As 0x847630 over its own table
BOOL CALLBACK Unknown_847BB0(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)	// NAME 1 [Unknown_847BB0]: neutral (D10), the -ORACLE / -PROXY_ADDR page's procedure (in no page table)
{
	switch (uMsg) {
		case WM_INITDIALOG:
			{
			OptionControlStruct *controls = Unknown_BAFB58;	// NAME 1 [controls]: neutral
			Load_Page_Controls(controls, hDlg);
			}
			return TRUE;

		case 0x7E8:
			Save_Page_Controls(Unknown_BAFB58, (FILE *)lParam, hDlg);
			break;
	}
	return FALSE;
}

// @0x847C40
// As 0x847630 over its own table
BOOL CALLBACK Unknown_847C40(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)	// NAME 1 [Unknown_847C40]: neutral (D10), the -NOSTARTUPMOVIE / -PROTOCOL page's procedure (in no page table)
{
	switch (uMsg) {
		case WM_INITDIALOG:
			{
			OptionControlStruct *controls = Unknown_BAFDB0;	// NAME 1 [controls]: neutral
			Load_Page_Controls(controls, hDlg);
			}
			return TRUE;

		case 0x7E8:
			Save_Page_Controls(Unknown_BAFDB0, (FILE *)lParam, hDlg);
			break;
	}
	return FALSE;
}

// @0x847CD0
OptionControlStruct *Unknown_847CD0(int id, OptionControlStruct *controls)	// NAME 1 [Unknown_847CD0]: neutral (D10), a page's control by its dialog item (NULL past the table's end)  // NAME 1 [id, controls]: neutral
{
	int i = 0;
	while (true) {
		if (controls[i].Id == -1 || controls[i].Type == 3) {
			return NULL;
		}
		if (controls[i].Id == id) {
			return &controls[i];
		}
		i++;
	}
}

// The EULA / ROC dialog (0x847D20, 0x847FE0): this object's (its .bss holds Eula_Background_Brush, see the notes)
#include <string>
#include "unknown_847d20.h"

static HBRUSH Eula_Background_Brush = NULL;		// NAME 3 agree qwen+sonnet; was Unknown_BF3DB4: background brush for the EULA / ROC static text (0xBF3DB4)

BOOL CALLBACK Eula_Dialog_Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);		// NAME 3 agree qwen+sonnet [hDlg 2, uMsg 2, wParam 2, lParam 2]; was Unknown_847FE0: dialog procedure for the EULA / ROC dialog (0x847FE0)

// @0x847D20
bool Unknown_847D20(const char *filename)		// NAME 1 [Unknown_847D20]: the text file in a dialog (EULA, ROC); false when declined  // NAME 1 [filename]: what WinMain passes
{
	std::string text;  // NAME 2 builder: the file's whole text
	InitCommonControls();
	FILE *fp = fopen(filename, "r");  // NAME 2 builder
	if (fp) {
		char buf[260];  // NAME 2 builder: one line of the file
		while (fgets(buf, 255, fp)) {
			int len = strlen(buf);  // NAME 2 builder
			for (int i = 1; i <= len; i++) {  // NAME 2 builder: counts back from the line's end
				if (buf[len - i] == '\r' || buf[len - i] == '\n') {
					buf[len - i] = '\0';
				} else {
					break;
				}
			}
			strcat(buf, "\r\n");
			text += buf;
		}
		fclose(fp);
	}
	if (DialogBoxParamA(ProgramInstance, MAKEINTRESOURCE(0x70), NULL, Eula_Dialog_Proc, (LPARAM)text.c_str()) == 2) {
		return false;
	}
	return true;
}

// @0x847FE0

BOOL CALLBACK Eula_Dialog_Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)	// NAME 3 agree qwen+sonnet [hDlg 2, uMsg 2, wParam 2, lParam 2]: the prototype's tag (line 11)
{
	switch (uMsg) {
	case WM_DESTROY:
		if (Eula_Background_Brush) {
			DeleteObject(Eula_Background_Brush);
			Eula_Background_Brush = NULL;
		}
		return FALSE;

	case WM_ACTIVATE:
		return FALSE;

	case WM_INITDIALOG:
		SendDlgItemMessageA(hDlg, 1037, WM_SETTEXT, 0, lParam);
		return TRUE;

	case WM_CTLCOLORSTATIC:
		if (!Eula_Background_Brush) {
			Eula_Background_Brush = CreateSolidBrush(RGB(255, 255, 255));
		}
		SetTextColor((HDC)wParam, RGB(0, 0, 0));
		SetBkColor((HDC)wParam, RGB(255, 255, 255));
		return (BOOL)Eula_Background_Brush;

	case WM_COMMAND:
		if (LOWORD(wParam) == 2) {
			EndDialog(hDlg, 2);
			return FALSE;
		}
		if (LOWORD(wParam) == 1) {
			EndDialog(hDlg, 1);
		}
		return FALSE;
	}

	return FALSE;
}

/*
**	Reconstruction notes (optdlg.cpp)
**	* The file: the client's assert strings name e:\build\beta\G\app\Common\optdlg.cpp (0x8476C0's 'ini.Is_Loaded()'
**	  line 498 and 'server_count < 256' line 514); its functions run from the folder browser's callback 0x846B80
**	  and WinMain's -MENU dialog 0x846C90 to the pages 0x847BB0 / 0x847C40 and 0x847CD0. 0x846C90 is at the end of the file
**	  (a test run never shows it: the d3d8shot proxy answers its dialog, D69); 0x846CD0 (a page's controls set, 0x846D10 over the table) is inlined
**	  by the page procedures (0x847630). 0x8476C0's asserts keep lines 498 / 514 (the blank lines above it).
**	* 0x846D10 sits inside '#pragma auto_inline(off)': without it the large 0x8476C0 inlines it into the inlined
**	  0x846CD0 (len 1510 against the client's 1002; budgetdev's free set had dropped it once). 0x846CD0 and 0x846FC0 take
**	  '&controls[index]' into a pointer in an index loop: a pointer loop or an index test moves registers / the first test.
**	* 0x8476C0, 0x847BB0 and 0x847C40 are in no page table (only 0x847630's 'Account' page is): they are kept
**	  extern so the compiler keeps them. 0x8476C0's WM_DESTROY frees servers.ini's list as a flat char *[]
**	  (plain operator delete); its server count is a signed char widened once (movsx) for the assert.
**	* Data: the page table 0xBAF730 ({ "Account", 111, 0x847630, NULL }), the file name 0xBAF740, the Account page's
**	  controls 0xBAF748 (-LOGIN 1000, -PASSWORD 1001); 0xBAF838 (0x8476C0's, -SERVER_ADDR's choices the
**	  servers.ini list 0xBF35AC), 0xBAFB58 (0x847BB0's), -PROTOCOL's choices 0xBAFD88 and 0xBAFDB0 (0x847C40's).
**	* 0x8472E0: the pages are loops over the one-entry page table; WM_INITDIALOG's loop survives (i in ebx) only with
**	  ShowWindow's two calls written as if / else (the ternary folds the loop away), and WM_NOTIFY's folded loop
**	  compares the selection with the index (cmp eax, ebx) only as 'selection != i'. The TCITEM's text before its mask.
**	* 0x847CD0's loop is top-tested (jmp back, the NULL return last) only as 'while (true)'; 'for (;;)', a goto
**	  or a condition in the loop head rotate it.
**	* 0x7E8 is the private message that makes a page write its controls (0x8472E0's IDOK, lParam the open file).
**	* The EULA / ROC dialog 0x847D20 / 0x847FE0 is this object's, not a file of its own (coordinator call C15,
**	  run 2026-12-13): Eula_Background_Brush 0xBF3DB4 lies inside this object's .bss slot, after the servers.ini list
**	  0xBF35AC (0x800 bytes) at +0x808, and the slot (up4(S + S/5) with S 0x80C) ends 0xBF3F54, pal_mgr's 8-aligned
**	  .bss following at 0xBF3F58. Its code follows 0x847CD0, its <string> ctype guard (0x848100) closes the object.
**	  Written after the asserts' lines (498 / 514), which keep their numbers.
*/
