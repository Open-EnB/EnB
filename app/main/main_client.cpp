// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\main\main_client.cpp (client 0x526DE0-0x5279BC)
**
**	WinMain: the start-up steps, the kernel's loop, the shut-down in reverse (docs/kernel-map.md 1).
**	The report 'Server initialized & ready to go' sits on the client's line 596 (D25). Notes before
**	WinMain.
*/
#ifdef MAIN_CPP	// main.cpp compiles this file inside its object (main.cpp's notes); alone it is empty


#include <windows.h>
#include <winsock.h>
#include <stdlib.h>
#include "..\..\wwlib\argv.h"
#include "..\..\wwlib\ffactory.h"
#include "..\..\wwlib\wwfile.h"
#include "..\..\wwlib\Except.h"
#include "..\..\wwlib\win.h"
#include "wwmemlog.h"
#include "wwmath.h"
#include "ww3d.h"
#include "assetmgr.h"
#include "dx8webbrowser.h"
#include "..\shared\g_assert.h"
#include "..\shared\combo_ffactory.h"
#include "..\kernel\kernel.h"
#include "..\common\udpconn.h"
#include "..\audio\soundlib.h"
#include "..\client\option.h"
#include "..\client\buff_database.h"
#include "..\client\tutorial_manager.h"
#include "..\client\tasks\tsk_movie.h"
#include "..\client\tasks\tsk_smovie.h"
#include "..\client\tasks\tsk_menu.h"
#include "..\client\tasks\tsk_login.h"
#include "..\client\ui_registration.h"

// dbgmgr.cpp's log (the step texts, D38)
#include "..\dbgmgr\dbgmgr.h"	// Unknown_Debug_Printf, Unknown_Debug_Begin_Step, Debug_End_Step, Unknown_509E70 (opens the log), Unknown_509EB0 (closes it)
#include "..\client\tasks\settings_store.h"



#include "..\shared\message.h"	// Message_Info (D198)

// ui_registration.h: Unknown_5FAD50, Unknown_5FADE0
// dialogs (optdlg.cpp's neighbours)
#include "..\common\unknown_847d20.h"					// NAME 1 [Unknown_847D20]: the text file in a dialog (EULA, ROC); false when declined  // NAME 1 [filename]: what WinMain passes
#include "..\common\optdlg.h"	// Unknown_846C90: the -MENU dialog; false ends the program

// main.cpp's (the object at 0x445330-0x445725, 'Main.cpp:' in its log texts): the exception hooks, the build texts, the
// window-message handlers
#include "main.h"	// main.cpp's: Unknown_445330 (Exception_Handler), Application_Exception_Callback, the WM_ACTIVATEAPP / WM_DESTROY / WM_CLOSE handlers
#include "version.h"	// Get_Build_Time / Get_Build_Date / Get_Build_Type (the string resources), StartupTickCount (GetTickCount at start-up)








// input.cpp, the window, the render state, display.cpp, deffont.cpp
#include "..\input\w32window.h"	// Create_Main_Window: the 'Earth & Beyond' window
#include "..\input\input.h"	// Unknown_42E4A0 (start-up), Unknown_42EE00 (key repeat), Unknown_42E7B0 (shut-down)


#include "..\input\winmsg.h"	// Unknown_42F940 / Remove_Message_Handler: the window-message handlers

#include "..\shared\rs.h"	// Unknown_4581E0 / Unknown_458250: the render state class's start-up and shut-down

#include "..\display\display.h"	// Unknown_442AC0 / Unknown_442FF0 (display.cpp's start-up / shut-down), Display_Window


#include "..\client\deffont.h"	// Load_Default_Palette, Default_Palette (WW3D::Init's), Unknown_6832C0 / Unknown_683940



#include "..\..\ww3d2\dx8wrapper.h"				// DX8Wrapper::Get_Current_Caps (0xC006A0 is DX8Wrapper::CurrentCaps; +0xDD
													// DX8Caps::SupportDXTC): WinMain's texture reduction

// WW3D2's flags E&B sets after WW3D::Init are WW3D's statics (ww3d.h): 0xBFAE4F IsScreenUVBiased (read by
// Render2DClass::Update_Bias 0x96FDF0), 0xBFAE50 AreStaticSortListsEnabled (SphereRenderObjClass::Render 0x90C4D0),
// 0xBFAE51 MungeSortOnLoad and 0xBFAE52 OverbrightModifyOnLoad (MeshModelClass::post_process 0x9BCC40); set through
// ww3d.h's inline setters, so ww3d2 reads what WinMain, charview.cpp, scriptedmovie.cpp and co.cpp write
// (keep this comment five lines long: WinMain's asserts carry __LINE__)

// E&B's asset manager, 0x408C bytes (ENBAssetManager in the client's strings)
#include "..\shared\enbassetmgr.h"






// msgserv.cpp's message server task (0x48 bytes)
#include "..\shared\message\msgserv.h"









#include "..\client\sound_manager.h"	// SoundManagerClass (0x340 bytes)









// The font system's four objects: fontdatabase.h's FontDatabaseClass (0xBE67B8) and FontStringFilesClass (0xBE67BC),
#include "..\client\fontmanager.h"	// FontManager (0xBE67C4) over fontdatabase.h
#include "..\client\unknown_fontsound.h"	// Unknown_6BCFB0Class (0xBE67B4)





// The other managers WinMain makes
#include "..\client\personality.h"	// PersonalityManagerClass (0x790560, 0x790870), Unknown_790940, ThePersonalityManager


#include "..\client\starbase_lights.h"	// the starbase lights manager (starbase_lights.ini); 0x764480, 0x7644F0, 0x764510
// (starbase_lights.h: StarbaseLightsManagerClass, Unknown_764510 and TheStarbaseLightsManager;
// one line each before, kept for the line numbers below)
#include "..\client\splash.h"	// Splash (0x6A9B60, Render 0x6A9E40)
// 0xBE67BC: sclient.h declares it (FontStringFilesClass *, P-H12-3)


/*
**	Reconstruction notes (WinMain 0x526DE0, 0xBDD bytes, byte-exact with appfile.py match on 2026-11-01).
**
**	The order of the steps is the client's log (dbgmgr.cpp's Begin_Step / End_Step texts); every callee
**	is called as the client calls it, the ones not rebuilt yet declared above as far as WinMain uses them
**	(their NAME 1 tags give the evidence). The one client build links them all
**	from the tree's own definitions (no stand-in since 2026-11-21).
**
**	Forms (from the client's bytes):
**	* DisableExceptions: the flag is the inverse (`sete` on the value, then `je` past the hooks), so the
**	  local holds "enable" = value == 0, true when the key or the value is missing.
**	* The winsock step: if / else with the two End_Step texts (the client pushes one or the other before
**	  one call); `?:` gives two `mov eax, imm`.
**	* No EH frame although the ComboFileFactoryClass local and the file_auto_ptr have destructors: the
**	  file compiles to the client's bytes with the app flags (/GX) all the same.
**	* 0x7CA2D0 (the function-static settings store) is called once before DX8WebBrowser::Initialize, its
**	  value unused, and twice at the end around 0x7CB3D0 (tsk_game.h's SettingsStoreClass).
**	* The kernel's slot +0x00 (KernelClass::Cycle_Focus) right after `new KernelClass`; the WM_ACTIVATEAPP
**	  (0x1C), WM_DESTROY (2) and WM_CLOSE (0x10) handlers 0x445420, 0x4454A0, 0x4454C0 go to 0x42F940 and
**	  come off with 0x42FAC0.
**	* 0x919050 is WW3D::Enable_Sorting (it stores IsSortingEnabled 0xBB9644 and invalidates
**	  TheDX8MeshRenderer); 0x9CEA10 / 0x9CEA30 are Except.cpp's Register_Application_Exception_Callback
**	  and Set_Exit_On_Exception; 0xBC77DC / 0xBC77E0 / 0xBC77E4 are ffactory.cpp's _TheFileFactory,
**	  _TheSimpleFileFactory and _TheWritingFileFactory (the last used as a SimpleFileFactoryClass);
**	  0xC1E1B4 / 0xC1E1B8 are win.cpp's MainWindow and ProgramInstance; 0xBFAEE0 is
**	  WW3DAssetManager::TheInstance (Delete_This, twice).
**	* The font globals: fontdatabase.h's fontDatabase and sclient.h's Unknown_BE67BC have fontdatabase.h's
**	  types, FontDatabaseClass * and FontStringFilesClass * (P-H12-3, 2026-11-03). Since run 2026-11-29
**	  this file includes the font headers (fontmanager.h, unknown_fontsound.h): tsk_game.h no longer
**	  declares fontDatabase a second time.
**
*/





































































































































































































// 0x429D00
bool Exceptions_Enabled()	// NAME 2 builder; was Unknown_429D00
{
	HKEY key;	// NAME 2 builder
	DWORD type, value, size;	// NAME 2 builder [type, value, size]
	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, "SOFTWARE\\Westwood Studios\\Earth and Beyond", 0, KEY_READ, &key) == ERROR_SUCCESS) {
		value = 0; type = REG_DWORD; size = sizeof(value);
		LONG result = RegQueryValueEx(key, "DisableExceptions", NULL, &type, (LPBYTE)&value, &size);	// NAME 2 builder
		RegCloseKey(key);
		if (result == ERROR_SUCCESS && type == REG_DWORD) return value == 0;
	}
	return true;
}

// 0x526DE0
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)	// NAME 1 [hInstance, hPrevInstance, lpCmdLine, nCmdShow]: Win32's
{
	ArgvClass::Init(lpCmdLine, "@");
	ArgvClass argv(false, true);
	bool purchase = argv.Find("-PURCHASE") != NULL;	// NAME 3 agree qwen+sonnet: its text
	WWMemoryLogClass::Init();

	SetLastError(0);
	CreateMutex(NULL, TRUE, "enb_mutex_lock");
	if (GetLastError() == ERROR_ALREADY_EXISTS) {
		MessageBox(NULL, "Earth & Beyond is already running.", "Error:", MB_OK);
		exit(-1);
	}

	if (Unknown_5FADE0() && !Unknown_847D20("..\\data\\client\\text\\demoEULA.txt")) {
		return 0;
	}
	if (!purchase && !Unknown_847D20("..\\data\\client\\text\\roc.txt")) {
		return 0;
	}

	Register_Thread_ID(GetCurrentThreadId(), "Main Thread", true);

	bool enable_exceptions = true;					// NAME 3 agree qwen+sonnet: the value's name, inverted
	HKEY key;
	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, "SOFTWARE\\Westwood Studios\\Earth and Beyond", 0, KEY_READ, &key) == ERROR_SUCCESS) {
		DWORD type = REG_DWORD;
		DWORD value = 0;
		DWORD size = sizeof(value);
		LONG result = RegQueryValueEx(key, "DisableExceptions", NULL, &type, (LPBYTE)&value, &size);
		RegCloseKey(key);
		if (result == ERROR_SUCCESS && type == REG_DWORD) {
			enable_exceptions = value == 0;
		}
	}
	if (enable_exceptions) {
		Register_Application_Exception_Callback(Application_Exception_Callback);
		Set_Exit_On_Exception(true);
		SetUnhandledExceptionFilter((LPTOP_LEVEL_EXCEPTION_FILTER)Unknown_445330);
	}

	CoInitialize(NULL);

	_TheSimpleFileFactory->Set_Sub_Directory(".\\;..\\data\\client\\art\\;..\\data\\client\\avatar\\;..\\data\\client\\Font\\;..\\data\\client\\htmldocs\\;..\\data\\client\\ini\\;..\\data\\client\\movie\\;..\\data\\client\\sound\\;..\\data\\client\\sound\\talktree\\eng\\;..\\data\\common\\;..\\data\\common\\heightfields\\;..\\data\\client\\;..\\data\\client\\output\\;");
	ComboFileFactoryClass file_factory("..\\data\\client\\mixfiles\\");	// NAME 3 agree qwen+sonnet: what it is
	_TheFileFactory = &file_factory;
	((SimpleFileFactoryClass *)_TheWritingFileFactory)->Set_Sub_Directory("..\\data\\client\\output\\;");

	WWMath::Init();
	StartupTickCount = GetTickCount();
	Unknown_509E70();
	Unknown_Debug_Printf("Build: %s %s %s\n", Get_Build_Type(), Get_Build_Date(), Get_Build_Time());

	Unknown_Debug_Begin_Step("initializing the asset manager");
	AssetManager = new ENBAssetManager;
	if (AssetManager == NULL) {
		MessageBox(MainWindow, "Unable to initialize the asset manager", "WW3D Error", MB_OK);
		exit(0);
	}
	Debug_End_Step("ok");

	Load_Default_Palette();
	if (argv.Find("-MENU") && !Unknown_846C90()) {
		WW3DAssetManager::Delete_This();
		Unknown_509EB0();
		ArgvClass::Free();
		WWMath::Shutdown();
		CoUninitialize();
		return -1;
	}

	MainWindow = Create_Main_Window(hInstance, 640, 480, 0);
	Unknown_Debug_Begin_Step("initializing WW3D");
	if (WW3D::Init(MainWindow, Default_Palette, false) != WW3D_ERROR_OK) {
		MessageBox(MainWindow, "Unable to initialize WW3D", "WW3D Error", MB_OK);
		exit(0);
	}
	Debug_End_Step("ok");
	WW3D::Enable_Static_Sort_Lists(true);
	WW3D::Enable_Sorting(false);
	WW3D::Enable_Munge_Sort_On_Load(true);
	WW3D::Enable_Overbright_Modify_On_Load(false);
	const char *test_path = argv.Find_Value("-TEST_PATH");	// NAME 3 agree qwen+sonnet: its text
	if (test_path != NULL) {
		_TheSimpleFileFactory->Prepend_Sub_Directory(test_path);
	}
	WW3D::Set_Screen_UV_Bias(true);
	ProgramInstance = hInstance;

	MessageServerClass *message_server = NULL;				// NAME 3 agree qwen+sonnet: its step text
	if (argv.Find("-ENABLE_MESSAGES")) {
		Unknown_Debug_Begin_Step("starting message server");
		message_server = new MessageServerClass;
		message_server->Initialize();
		message_server->Run();
		Debug_End_Step("ok");
	}

	Unknown_Debug_Begin_Step("initializing input handler");
	Unknown_42E4A0(MainWindow);
	Unknown_42EE00(0);
	Debug_End_Step("ok");

	Unknown_Debug_Begin_Step("starting winsock services");
	WSADATA wsa_data;								// NAME 3 agree qwen+sonnet: its type
	if (WSAStartup(0x101, &wsa_data) != 0) {
		Debug_End_Step("failed");
	} else {
		Debug_End_Step("ok");
	}

	Unknown_Debug_Begin_Step("initializing render state class");
	Unknown_4581E0();
	Debug_End_Step("ok");

	Unknown_Debug_Begin_Step("initializing display handler");
	Unknown_442AC0(MainWindow);
	Debug_End_Step("ok");

	bool reduction = false;							// NAME 3 agree qwen+sonnet: what it gives
	if (DX8Wrapper::Get_Current_Caps() != NULL) {
		reduction = DX8Wrapper::Get_Current_Caps()->Support_DXTC();
	}
	WW3D::Enable_Large_Texture_Extra_Reduction(!reduction);

	if (Display_Window != 0) {
		Splash *splash;				// NAME 3 agree qwen+sonnet: 0x6A9E40's 'Splash::Render'
		if (Unknown_5FADE0() || !Unknown_5FAD50()) {
			splash = new Splash(2);
		} else {
			splash = new Splash(0);
		}
		splash->Render();
		delete splash;
		Sleep(4000);

		Unknown_Debug_Begin_Step("initializing options manager");
		OptionManagerClass::Set_Instance(new OptionManagerClass);
		Debug_End_Step("ok");
		Unknown_6832C0();

		Unknown_Debug_Begin_Step("initializing sound library");
		SoundLibrary::Init();
		Debug_End_Step("ok");

		Unknown_Debug_Begin_Step("initializing sound manager");
		TheSoundManager = new SoundManagerClass;
		Debug_End_Step("ok");

		KernelClass *kernel = new KernelClass;		// NAME 3 agree qwen+sonnet: its class
		kernel->Cycle_Focus();
		kernel->Render_Enabled = true;
		Unknown_42F940(WM_ACTIVATEAPP, Unknown_445420);
		Unknown_42F940(WM_DESTROY, Unknown_4454A0);
		Unknown_42F940(WM_CLOSE, On_Close);

		if (!purchase) {
			MovieTaskClass *movie = new MovieTaskClass;	// NAME 3 agree qwen+sonnet: its class
			movie->Add_Movie("..//data//client//mixfiles//eb_sizzle.bik", 0x8000);
			kernel->Add_Task(movie);
			kernel->Set_Focus(movie);
			if (argv.Find("-ENABLE_MESSAGES")) {
				Unknown_Debug_Begin_Step("adding message server to kernel");
				kernel->Add_Task(message_server);
				message_server->Run();
				Debug_End_Step("ok");
			}
		}

		Unknown_Debug_Begin_Step("starting up font system");
		fontDatabase = new FontDatabaseClass;
		TheFontManager = new FontManager;
		TheFontSoundManager = new Unknown_6BCFB0Class;
		Unknown_BE67BC = new FontStringFilesClass;
		if (!purchase) {
			file_auto_ptr script(_TheFileFactory, "moviescript1.txt");	// NAME 3 agree qwen+sonnet: its text
			if (script->Is_Available()) {
				ScriptedMovieTaskClass *scripted = new ScriptedMovieTaskClass("moviescript", 1);	// NAME 3 agree qwen+sonnet: its class
				scripted->Initialize(kernel);
				kernel->Add_Task(scripted);
			}
		}
		Debug_End_Step("ok");

		Unknown_Debug_Begin_Step("starting up Personality manager system");
		Unknown_790940(new PersonalityManagerClass);
		Debug_End_Step("ok");

		Unknown_Debug_Begin_Step("starting up Buff Database system");
		BuffDatabaseClass::Set_Instance(new BuffDatabaseClass);
		Debug_End_Step("ok");

		Unknown_Debug_Begin_Step("starting up Tutorial Manager system");
		TutorialManagerClass::Set_Instance(new TutorialManagerClass);
		Debug_End_Step("ok");

		Unknown_Debug_Begin_Step("initializing starbase lights manager");
		Unknown_764510(new StarbaseLightsManagerClass);
		Debug_End_Step("ok");

		Get_Settings_Instance();
		DX8WebBrowser::Initialize();

		if (!purchase) {
			Unknown_Debug_Begin_Step("starting menu task");
			kernel->Add_Task(new MainMenuTaskClass);
			Debug_End_Step("ok");
		} else {
			LoginTaskClass *login = new LoginTaskClass(7);	// NAME 3 agree qwen+sonnet: its class
			login->Set_Step(0, false);
			kernel->Add_Task(login);
			kernel->Set_Focus(login);
		}

		Message_Info("", "", __FILE__, __LINE__, "Server initialized & ready to go");
		kernel->Run();

		Unknown_Debug_Begin_Step("shutting down kernel");
		kernel->Shutdown();
		delete kernel;
		Remove_Message_Handler(WM_ACTIVATEAPP, Unknown_445420);
		Remove_Message_Handler(WM_DESTROY, Unknown_4454A0);
		Remove_Message_Handler(WM_CLOSE, On_Close);
		Debug_End_Step("ok");

		Unknown_Debug_Begin_Step("shutting down starbase lights manager");
		delete TheStarbaseLightsManager;
		Debug_End_Step("ok");

		Unknown_Debug_Begin_Step("shutting down tutorial manager system");
		delete TutorialManagerClass::TheTutorialManager;
		Debug_End_Step("ok");

		Unknown_Debug_Begin_Step("shutting down buff database system");
		delete BuffDatabaseClass::Instance;
		Debug_End_Step("ok");

		Unknown_Debug_Begin_Step("shutting down Personality manager system");
		delete ThePersonalityManager;
		Debug_End_Step("ok");

		Unknown_Debug_Begin_Step("shutting down font system");
		delete TheFontSoundManager;
		delete Unknown_BE67BC;
		delete TheFontManager;
		delete fontDatabase;
		Debug_End_Step("ok");

		Unknown_Debug_Begin_Step("shutting down sound manager");
		delete TheSoundManager;
		Debug_End_Step("ok");

		Unknown_Debug_Begin_Step("shutting down sound library");
		SoundLibrary::Shutdown();
		Debug_End_Step("ok");
		Unknown_683940();

		Unknown_Debug_Begin_Step("shutting down options manager");
		delete OptionManagerClass::Instance;
		Debug_End_Step("ok");
	}

	Unknown_Debug_Begin_Step("freeing assets");
	AssetManager->Free_Assets();
	Debug_End_Step("ok");

	Unknown_Debug_Begin_Step("shutting down the asset manager");
	WW3DAssetManager::Delete_This();
	Debug_End_Step("ok");

	Get_Settings_Instance()->Unknown_7CB3D0();
	Get_Settings_Instance();
	DX8WebBrowser::Shutdown();

	Unknown_Debug_Begin_Step("shutting down display handler");
	Unknown_442FF0();
	Debug_End_Step("ok");

	Unknown_Debug_Begin_Step("shutting down render state class");
	Unknown_458250();
	Debug_End_Step("ok");

	Unknown_Debug_Begin_Step("uninitializing input handler");
	Unknown_42E7B0();
	Debug_End_Step("ok");

	Unknown_Debug_Begin_Step("shutting down winsock services");
	WSACleanup();
	Debug_End_Step("ok");

	WWMath::Shutdown();
	Unknown_509EB0();
	Unregister_Thread_ID(GetCurrentThreadId(), "Main Thread");
	ArgvClass::Free();
	CordMgrTask::Shutdown_Instance();
	CoUninitialize();
	return 0;
}
#endif	// MAIN_CPP

/*
**	Compiled by main.cpp (#define MAIN_CPP, #include "main_client.cpp"): the client's main.obj holds WinMain's
**	full-link slot (main.cpp's notes). Alone, this file compiles to an empty object.
*/
