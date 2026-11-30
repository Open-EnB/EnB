// Earth & Beyond client (reconstruction)
/*
**	Original location: e:\build\beta\G\app\Client\tasks\tsk_login.cpp (client 0x767240-0x76BC40)
**	LoginTaskClass (tsk_login.h), partly rebuilt. The asserts sit on the client's lines (D25).
*/
#define ENABLE_WWPROFILE
#include "tsk_login.h"
#include "..\unknown_authlogin.h"
#include "..\..\common\connect.h"
#include "..\..\packets\pk.h"
#include "..\..\packets\pkglobalticketrequest.h"
#include "..\..\packets\pkversionrequest.h"
#include "..\..\packets\pkglobalsetreferrer.h"
#include "..\..\shared\g_assert.h"
unsigned int Get_Milliseconds();	// 0x4A3B40 (delta_time.cpp; unknown_root.h's, not included: the client object has no permstr.h static)	// NAME 5 thunk probable; was Unknown_Get_Ticks
#include "ww3d.h"
#include "wwprofile.h"
#include "nstrdup.h"
#include "ini.h"
#include "argv.h"
#include "wwstring.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "..\..\shared\auth_product.h"
void Unknown_Debug_Print(const char *text);			// NAME 1 [Unknown_Debug_Print]: 0x509E30 (dbgmgr.cpp), the log line
class GlobalCreateCharacterPacketClass : public UnknownPacketBaseClass { public: GlobalCreateCharacterPacketClass(int galaxy, int slot, const char *name, const AvatarDescriptionClass *desc, const ShipCustDescClass *ship, unsigned char unknown); virtual ~GlobalCreateCharacterPacketClass(); char Unknown0C[0x2BC]; };	// opcode 114: a view of pkglobalcreatecharacter.h's class (including that header moves 0x76B520's scheduling: order-only)	// NAME 3 agree qwen+sonnet
class GlobalConnectPacketClass : public UnknownPacketBaseClass { public: GlobalConnectPacketClass(const char *ticket, const char *password); ~GlobalConnectPacketClass(); char Unknown0C[0x08]; };	// opcode 109: 0x863400, 0x863570  // NAME 3 agree qwen+sonnet [password 3 agree qwen+sonnet]: '123456'
void Message_Info(const char *sender, const char *category, const char *file, int line, const char *format, ...);	// NAME 5 [Message_Info]: the client's WWPROFILE("Message_Info") label (D198)
static char *AUTH_INI = "auth.ini";				// 0xB9B9D0 (0xB9B9CC before it: auth_product.h's AUTH_PRODUCT)  // NAME 1 [AUTH_PRODUCT, AUTH_INI]: their texts
static char *LOGIN_INI = "login.ini";				// 0xB9B9D4  // NAME 3 agree qwen+sonnet: its text
static char *LOGIN_DATA = "LOGIN_DATA";			// 0xB9B9D8  // NAME 3 agree qwen+sonnet: its text
static char *LOGIN_NAME = "Name";					// 0xB9B9DC  // NAME 3 agree qwen+sonnet: its text
static char *LOGIN_NAME_DEFAULT = "Click to enter name";	// 0xB9B9E0  // NAME 3 agree qwen+sonnet: its text
static char *LOGIN_PASSWORD_DEFAULT = "";			// 0xB9B9E4  // NAME 3 agree qwen+sonnet: Load_Login's second default
struct VersionStruct { int Major; int Minor; };	// NAME 3 agree qwen+sonnet [VersionStruct]; was Unknown_VersionStruct: the version 0x4456C0 returns (0xBDBE78)
VersionStruct *Unknown_4456C0();				// NAME 1 [Unknown_4456C0]: neutral (D10)
#include "..\time_mgr.h"

#include "..\splash.h"	// Splash (0x6A9B60, Render 0x6A9E40)
#include "..\mousetbl.h"								// Unknown_723150 (the destructor calls it), Unknown_7228C0 (the first LoginTaskClass(mode))
// 0xBB9654 is WW3D::ThumbnailEnabled (ww3d.cpp, initial true): WW3D::Set_Thumbnail_Enabled (Accept_Focus clears it)
#include "..\..\packets\pkglobalerror.h"	// opcode 117 (GlobalErrorPacketClass, rebuilt there; this file's view before)
#include "..\..\packets\pkglobalticket.h"	// opcode 111 (GLOBAL_TICKET)
// opcode 118 (GlobalLoginPacketClass): pkgloballogin.h, included by tsk_login.h
// opcode 119 (GlobalSetReferrerPacketClass): pkglobalsetreferrer.h, included above
class GlobalAvatarListPacketClass : public UnknownPacketBaseClass { public: GlobalAvatarListPacketClass(PacketClass *raw); virtual ~GlobalAvatarListPacketClass(); virtual bool Process_Packet(void *client); LoginCharacterClass *Characters; AvatarDescriptionClass *Avatars; std::list<LoginGalaxyClass> Galaxies; };	// opcode 112: 0x862D90, 0x20 bytes  // NAME 3 agree qwen+sonnet [Galaxies 3 agree qwen+sonnet]: copied to the task's
void Unknown_7E5F70();								// NAME 1 [Unknown_7E5F70]: neutral (D10); once, by the first LoginTaskClass(mode)
// Unknown_7228C0: mousetbl.h, included above
#include "..\..\audio\soundlib.h"
static bool Unknown_BE82D4 = false;				// NAME 1 [Unknown_BE82D4]: neutral (D10): set once Unknown_7E5F70 ran

// 0x767240
LoginTaskClass::LoginTaskClass() :
	InputDispatcher(NULL), CharacterView(NULL), Unknown0014(false), Mouse(NULL), Done(false), Unknown001D(false),
	Unknown0020(0), Step(14), Previous_Step(14), GlobalConnection(NULL), Connected(false), Ticket(0),
	Galaxy_Address(0), Selected(0), Username(NULL), Password(NULL), Unknown108C(0), Error(0),
	ReferralAvailable(false), ReferralPoints(0), Referrer_Result(0)
{
}

// 0x7675D0
LoginTaskClass::LoginTaskClass(int mode) :
	InputDispatcher(NULL), CharacterView(NULL), Unknown0014(false), Mouse(NULL), Done(false), Unknown001D(false),
	Unknown0020(0), Step(mode), Previous_Step(mode), GlobalConnection(NULL), Connected(false), Ticket(0),
	Galaxy_Address(0), Selected(0), Username(NULL), Password(NULL), Unknown108C(0), Error(0),
	ReferralAvailable(false), ReferralPoints(0), Referrer_Result(0)
{
	if (!Unknown_BE82D4) {
		Unknown_7E5F70();
		Unknown_BE82D4 = true;
	}
	Load_Login();
	EATicket[0] = 0;
	Unknown_7228C0();
	SoundLibrary::Flush_Playlist();
	Mouse = new LoginUnknown18Class(0);
	Mouse->Set_Cursor(1);
	Create_Character_View();
	InputDispatcher = new InputDispatcherClass;
}


void Unknown_42EDB0();								// NAME 1 [Unknown_42EDB0]: neutral (D10) (input.cpp's neighbourhood)
bool Unknown_42EA80(KernelEventClass *event);		// NAME 1 [Unknown_42EA80]: the input queue's next event (input.cpp)
void Unknown_42E8A0(KernelEventClass *event);		// NAME 1 [Unknown_42E8A0]: hands the event on (input.cpp)
#include "..\gadget.h"	// 0x65F780: GadgetClass::Process_Input over the view's gadgets
class GlobalDeleteCharacterPacketClass : public UnknownPacketBaseClass { public: GlobalDeleteCharacterPacketClass(int slot); ~GlobalDeleteCharacterPacketClass(); int Unknown0C; char Unknown10[4]; };	// opcode 113: 0x8647B0, 0x8648B0 (pkglobaldeletecharacter.h: the receiving side only)	// NAME 3 agree qwen+sonnet [slot 3 agree]
void Message_Warn(const char *sender, const char *category, const char *file, int line, const char *format, ...);	// NAME 5 [Message_Warn]: the client's WWPROFILE("Message_Warn") label (D198)
#include "..\..\shared\unknown_4a1590.h"















































// 0x767A20
LoginTaskClass::~LoginTaskClass()
{
	Delete_Character_View();
	Unknown_723150();
	delete Mouse;
	delete InputDispatcher;
	delete GlobalConnection;
	delete Username;
	delete Password;
}

// 0x767CE0
bool LoginTaskClass::Accept_Focus()
{
	Unknown_Debug_Print("LoginTask: accepting focus.");
	if (CharacterView) {
		Mouse->Set_Scene((void *)CharacterView->Unknown_3C());
	}
	WW3D::Set_Thumbnail_Enabled(false);
	Done = false;
	return true;
}

// 0x767D30
bool LoginTaskClass::Yield_Focus()
{
	if (Done) {
		Unknown_Debug_Print("LoginTask: yielding focus.");
		return true;
	}
	Unknown_Debug_Print("LoginTask: F* that! Not yielding focus.");
	return false;
}

// 0x767D70
int LoginTaskClass::Get_Run_Interval()
{
	if (Kernel && Kernel->Render_Enabled && Kernel->Device_Ok) {
		return 0;
	}
	return 500;
}

// KernelEventClass's Flags as Pre_Run reads them (bit fields: shr / test 1)
struct LoginFlagsStruct		// NAME 1 [LoginFlagsStruct]: neutral (D10)
{
	unsigned short Unknown00 : 12;
	unsigned short Unknown0C : 1;	// 0x1000: the screen shot key's modifier
	bool Is_Screenshot_Modifier() const { return Unknown0C; }	// NAME 3 agree qwen+sonnet; was Is_0C: neutral (D10)
};






























// The event's bit 12 through a bool accessor on a bit field (shr / test 1) and the +0x2C pointer in a local
// 0x767DA0
void LoginTaskClass::Pre_Run()
{
	if (Step < 16) {
		FAIL_IF(!CharacterView) return;
		Unknown_42EDB0();
		KernelEventClass event;
		void *unknown = CharacterView->Unknown2C; if (unknown) {
			event = GadgetClass::Process_Input((GadgetListManagerClass *)unknown);
		} else if (Unknown_42EA80(&event)) {
			Unknown_42E8A0(&event);
		}
		if (event.Key == 0x91 && ((const LoginFlagsStruct &)event.Flags).Is_Screenshot_Modifier()) {
			WW3D::Make_Screen_Shot("ScreenShot", 1.3f, 1);
		}
		if (!InputDispatcher->Process_Event(&event)) {
			CharacterView->Unknown04->Process_Event(&event);
		}
	}
}


















// 0x767EE0
void LoginTaskClass::Render()
{
	WW3D::Sync(Get_Milliseconds());
	if (Step < 16) {
		FAIL_IF(!CharacterView) return;
		CharacterView->Render(true);
	}
}




// NOT EXACT: register-only (the final Process_Packets call loads the vtable in edx, the client eax; attempts.py show 0x767F50)



// 0x767F50
void LoginTaskClass::Run()
{
	WWPROFILE("LoginTask::Run");
	Unknown_64();
	if (Unknown0014) {
		FAIL_IF(!CharacterView) return;
		CharacterView->Unknown_67A300();
		if (Step < 16) {
			CharacterView->Unknown_67A370(Step);
			Mouse->Set_Scene((void *)CharacterView->Unknown_3C());
		}
		Unknown0014 = false;
	}

	if (Connected && (GlobalConnection == NULL || !GlobalConnection->Is_Connected()) &&
		Step != 16 && Step != 15 && Step != 17 && Step != 9 && Step != 10 && Step != 11) {
		Show_Message("Lost connection to the global server.");
	}

	if (CharacterView && CharacterView->Unknown34 && CharacterView->Unknown34->Active) {
		CharacterView->Process();
		if (CharacterView->Unknown34->Is_HTML() && !Mouse->Unknown24) {
			Mouse->Unknown_5153B0();
		}
		if (CharacterView->Unknown34->Unknown_5890B0("OK") || CharacterView->Unknown34->Unknown_5890B0("OK_SMALL")) {
			CharacterView->Unknown34->Deactivate();
			if (Step == 15) {
				Step = 17;
			}
		}
		if (CharacterView->Unknown34->Unknown_5890B0("CANCEL")) {
			CharacterView->Unknown34->Deactivate();
			if (Step == 1) {
				Step = 17;
			}
		}
		if (CharacterView->Unknown34->Unknown_5890B0("HTML")) {
			CharacterView->Unknown34->Deactivate();
			if (Mouse->Unknown24) {
				Mouse->Unknown_515400();
			}
			if (Step == 15) {
				Step = 17;
			}
		}
	}

	switch (Step) {
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 9:
		case 10:
		case 11:
		case 13:






























			FAIL_IF(!CharacterView) return;
			CharacterView->Process();
			break;

		case 7:
			if (!Connected) {
				if (CharacterView) {
					CharacterView->Process();
				}
			} else if (Unknown_4C()) {
				Set_Step(1, false);
			} else {
				Set_Step(8, false);
			}
			break;

		case 8:
			if (!Unknown001D) {








				FAIL_IF(!CharacterView) return;
				CharacterView->Process();
			} else {
				Unknown001D = false;
				Set_Step(2, false);
			}
			break;

		case 16:
			Start_Game();
			break;

		case 17:
			Kill_Kernel();
			break;

		case 18:
			Unknown_76A370();
			break;
	}

	if (Mouse) {
		Mouse->Update();
	}
	Unknown_7CA2D0()->Unknown_7CB6F0(0);
	Process_Packets();
}


























// 0x7683A0
void LoginTaskClass::Process_Packets()
{
	if (GlobalConnection) {
		UnknownPacketBaseClass *packet;
		while ((packet = GlobalConnection->Receive()) != NULL) {
			packet->Process_Packet(this);
			delete packet;
		}
	}
}

// Get_Selected() in the first test and the last assignment: the client reads the index before the temporary and recomputes it for Is_Registered_Character (attempts.py show 0x7683F0)
// 0x7683F0
void LoginTaskClass::Unknown_50()
{
	AvatarFileClass unknown;
	if (Characters[Get_Selected()].ID == 0) {
		return;
	}
	if (Is_Registered_Character()) {
		GlobalConnection->Send_Packet(&GlobalDeleteCharacterPacketClass(Selected));
		unknown.Delete_Avatar(Selected);
	} else {
		unknown.Delete_Avatar(Selected);
		Unknown001D = true;
	}
	Characters[Selected] = LoginCharacterClass();
	AvatarDescs[Selected] = AvatarDescriptionClass();
	ShipDescs[Get_Selected()] = ShipCustDescClass();
}


// 0x7689E0
void LoginTaskClass::Unknown_48(AvatarDescriptionClass *a, ShipCustDescClass *b, int galaxy, bool c)
{
	if (GlobalConnection) {
		FAIL_IF(Galaxies.empty()) return;
		if (galaxy < 0) {
			galaxy = Galaxies.front().ID;
		}
		GlobalConnection->Send_Packet(&GlobalCreateCharacterPacketClass(galaxy, Selected, Username, a, b, c));
	}
}













// 0x768B00
bool LoginTaskClass::Unknown_4C()
{
	EATicket[0] = 0;
	Unknown_Log("LOGIN:INF", "Fetching EA.Com ticket.");
	if (!Fetch_EA_Ticket()) {
		Unknown_Log("LOGIN", "Failed to fetch EA.Com ticket.");
		return true;
	}
	Unknown_Log("LOGIN:INF", "EA.Com ticket fetched.");
	Message_Info("", "", __FILE__, __LINE__, "EA Ticket: %s", EATicket);
	if (GlobalConnection == NULL) {
		return true;
	}
	GlobalConnection->Send_Packet(&GlobalConnectPacketClass(EATicket, "123456"));
	Save_Login_Name();
	return false;
}


// 0x768CB0
void LoginTaskClass::Unknown_768CB0(LoginCharacterClass *characters, AvatarDescriptionClass *unknown)
{
	for (int i = 0; i < 5; i++) {
		if (characters[i].ID != 0) {
			Characters[i] = characters[i];
			AvatarDescs[i] = unknown[i];
		} else {
			AvatarFileClass creator;
			LoginNameDataClass name;
			creator.Load_Avatar(i, &Characters[i], &AvatarDescs[i], &ShipDescs[i], &name);
		}
	}
	Unknown001D = true;
}


































// 0x769110
void LoginTaskClass::Set_Galaxies(const std::list<LoginGalaxyClass> &galaxies)
{
	Galaxies = galaxies;
}



// 0x7692A0
void LoginTaskClass::Unknown_7692A0()
{
	if (GlobalConnection) {
		GlobalConnection->Send_Packet(&GlobalTicketRequestPacketClass(Selected));
		Unknown_Log("LOGIN:INF", "Avatar %d selected.  Ticket request sent.", Selected);
	}
}






// 0x769360
void LoginTaskClass::Quit()
{
	if (CharacterView && Unknown_7CA2D0()->Unknown24.length() == 0 && Unknown_5FADE0()) {
		CharacterView->Unknown1CC[1] = true;
		CharacterView->Unknown1CC[2] = true;
		CharacterView->Unknown1CC[3] = true;
		CharacterView->Unknown1CC[4] = true;
		Step = 0;
		Unknown0014 = true;
		return;
	}
	Step = 17;
}

// 0x7693E0
void LoginTaskClass::Unknown_7693E0()
{
	Step = 17;
}



// 0x769400
void LoginTaskClass::Unknown_5C()
{
	for (std::list<LoginGalaxyClass>::iterator it = Galaxies.begin(); it != Galaxies.end(); it++) {
		if (it->ID == Characters[Selected].Galaxy_ID) {
			Galaxy_Address = it->Address;
		}
	}
	if (Galaxy_Address == 0) {
		Show_Message("The galaxy this character resides on is currently unavailable.  Please try again later.", "OK");
	} else {
		Unknown_7692A0();
		Step = 16;
	}
}





// 0x7694D0
void LoginTaskClass::Set_Step(int step, bool force)
{
	if (Step < 16 || force) {
		Unknown0014 = true;
		Step = step;
	}
}

// NOT EXACT: register-only (the client keeps 1 in ebx from before the jump table for every flag store and step 1, as Go_Back_Step; step 1 stored before the flag and step 5 without the step check as in the client; attempts.py show 0x769500)
// 0x769500
void LoginTaskClass::Go_Next_Step()
{
	if (Step < 16) {
		Previous_Step = Step;
		switch (Step) {
			case 0:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
				Step = 1; Unknown0014 = true;
				break;

			case 1:
				LoginTaskClass::Set_Step(2, false);
				break;

			case 2:
				if (Characters[Selected].ID == 0) {
					LoginTaskClass::Set_Step(3, false);
					break;
				}
				G_ASSERT(!Is_Registered_Character());
				LoginTaskClass::Set_Step(5, true);
				break;

			case 3:
				LoginTaskClass::Set_Step(4, false);
				break;

			case 4:
				LoginTaskClass::Set_Step(6, false);
				break;

			case 5:
				Unknown_5C();
				Unknown0014 = true;
				break;

			case 6:
				LoginTaskClass::Set_Step(5, false);
				break;

			default:













				G_ASSERT(!"Unknown state in LoginTaskClass::Go_Next_Step");
				Unknown0014 = true;
				break;
		}
	}
}

// NOT EXACT: register-only (0.46; the client keeps 1 in ebx for the flag and step 1; the cases' order and step 1's stores are the client's block layout; attempts.py show 0x769680)













// 0x769680
void LoginTaskClass::Go_Back_Step()
{
	if (Step < 16 && Step != 10 && Step != 11 && Step != 9) {
		Previous_Step = Step;
		switch (Step) {
			case 0:
				LoginTaskClass::Set_Step(17, false);
				break;

			case 1:
				LoginTaskClass::Set_Step(0, false);
				break;

			case 3:
				LoginTaskClass::Set_Step(2, false);
				break;

			case 4:
				LoginTaskClass::Set_Step(3, false);
				break;

			case 5:
				LoginTaskClass::Set_Step(6, false);
				break;

			case 6:
				LoginTaskClass::Set_Step(4, false);
				break;

			case 2:
			case 7:
			case 8:
				Step = 1; Unknown0014 = true;
				break;

			default:
				G_ASSERT(!"Unknown state in LoginTaskClass::Go_Back_Step");
				Unknown0014 = true;
				break;
		}
	}
}


























// 0x7697A0
void LoginTaskClass::Set_Username(const char *name)
{
	delete Username;
	Username = nstrdup(name);
}

// 0x7697E0
void LoginTaskClass::Set_Password(const char *password)
{
	delete Password;
	Password = nstrdup(password);
}

// 0x769820
void LoginTaskClass::Show_Message(const char *text)
{
	if (CharacterView) {
		CharacterView->Unknown34->Deactivate();
		CharacterView->Unknown34->Unknown_588A70("OK", 0, text, 320, 0, 0);
	}
	Step = 15;
}

// 0x769870
void LoginTaskClass::Show_Message(const char *text, const char *button)
{
	if (CharacterView) {
		CharacterView->Unknown34->Deactivate();
		if (text && strlen(text) > 0) {
			CharacterView->Get_Message_Box()->Unknown_588A70(button, 0, text, 320, 0, 0);
		}
	}
}


// 0x7698E0
bool LoginTaskClass::Unknown_64()
{
	if (Connected || Step == 16 || Step == 15 || Step == 17 || Step == 0) {
		return false;
	}

	const char *protocol = ArgvClass().Find_Value("-PROTOCOL");
	if (protocol && (stricmp(protocol, "UDP") == 0 || stricmp(protocol, "TCP") == 0)) {
		if (GlobalConnection == NULL) {
			GlobalConnection = Create_Connection("GlobalServer_Client", false);
			G_ASSERT(GlobalConnection);
			char text[128];
			sprintf(text, "Connecting to server...");
			Show_Message(text, "CANCEL");
		}
		if (!GlobalConnection->Is_Connected()) {
			if (GlobalConnection->Connect(false)) {
				if (!GlobalConnection->Is_Connected()) {
					Show_Message("Connection to the global server failed.");
					return false;
				}
				if (CharacterView) {
					CharacterView->Unknown34->Deactivate();
				}
				Connected = true;
				VersionStruct *version = Unknown_4456C0(); int minor = version->Minor; int major = version->Major;
				GlobalConnection->Send_Packet(&VersionRequestPacketClass(major, minor));
			}
			return true;
		}
		if (Connected) {
			return false;
		}









		G_ASSERT(0);
		if (CharacterView) {
			CharacterView->Unknown34->Deactivate();
		}
		Connected = true;
		return false;
	}

	if (GlobalConnection && GlobalConnection->Is_Dead()) {
		delete GlobalConnection;
		GlobalConnection = NULL;
	}
	if (GlobalConnection == NULL) {
		GlobalConnection = Create_Connection("GlobalServer_Client", true);







		G_ASSERT(GlobalConnection);
		if (GlobalConnection && GlobalConnection->Is_Connected()) {
			Connected = true;
			VersionStruct *version = Unknown_4456C0(); int minor = version->Minor; int major = version->Major;
			GlobalConnection->Send_Packet(&VersionRequestPacketClass(major, minor));
		} else {
			Show_Message("Couldn't connect to the server, try again later.");
			return false;
		}
	}
	return true;
}














// 0x769CE0
void LoginTaskClass::Close_Global_Connection()
{
	if (GlobalConnection) {
		GlobalConnection->Disconnect();
		delete GlobalConnection;
		GlobalConnection = NULL;
		Connected = false;
	}
}

// 0x769D20
void LoginTaskClass::Delete_Character_View()
{
	if (CharacterView) {
		CharacterView->Unknown_18(0);
		CharacterView->Shutdown();
		delete CharacterView;
		CharacterView = NULL;
	}
}

// 0x769D60
void LoginTaskClass::Create_Character_View()
{
	if (CharacterView == NULL) {
		CharacterView = new CharacterViewClass(this, Step);
		FAIL_IF(!CharacterView) return;
		CharacterView->Unknown_67A370(Step);
		Mouse->Set_Scene((void *)CharacterView->Unknown_3C());
	}
}

// 0x769E40
void LoginTaskClass::Kill_Kernel()
{
	Unknown_Debug_Print("LoginTask: killing kernel and exiting the game");
	Done = true;
	Kernel->Quit = true;
}


#include "tsk_game.h"	// ClientTaskClass (step 16)
// Remove_Task through Get_Kernel(): the client keeps the kernel local in ebx and spills the strings' length (attempts.py show 0x769E70)
// 0x769E70
void LoginTaskClass::Start_Game()
{
	if (Ticket.Character_ID != 0) {
		LoginTicketInfoClass info = Ticket_Info;
		TimeManagerClass::Get_Instance()->Set_Time(info.Create_Time);
		Unknown_Debug_Print("LoginTask: removing self.");
		KernelClass *kernel = Kernel;
		Done = true;
		WW3D::Set_Thumbnail_Enabled(true);
		std::string name(Username ? Username : "LoginName");
		std::string password(Password ? Password : "Password");	// NAME 3 agree qwen+sonnet
		ClientTaskClass *task = new ClientTaskClass(name, password);
		task->Init(kernel, &Ticket, info.Login_Key, Galaxy_Address);
		kernel->Add_Task(task);
		kernel->Set_Focus(task);
		Get_Kernel()->Remove_Task(this);
		Splash *unknown = new Splash(1);
		unknown->Render();
		delete unknown;
	}
}

























// Exact with three dead size() reads (D130, marked): the inline budget the client spent invisibly (assign and the name's ~string out of line); attempts.py show 0x76A370
// 0x76A370
void LoginTaskClass::Unknown_76A370()
{
	switch (Unknown108C) {
		case 1:
			Unknown_Debug_Print("LoginTask: Request Character List.");
			Unknown_4C();
			Unknown108C = 2;
			break;

		case 2:
			if (Unknown001D) {
				Unknown001D = false;
				Unknown_Debug_Print("LoginTask: Create new temporary character.");
				Selected = 4;
				if (Characters[Selected].ID == 0) {
					Unknown0020 = 0;
					Error = 0;
					AvatarDescriptionClass info;
					ShipCustDescClass look;
					std::string name("Fast");
					name += Username;
					for (std::string::iterator it = name.begin(); it != name.end(); it++) {
						if (!isalpha(*it)) {
							*it = 'X';
						}
					}
					info.Set_First_Name(name.c_str(), 1);
					Unknown_48(&info, &look, -1, 1); name.size();	// dead size() (D130; not the client's): spends VC6's inline budget with the two after the switch
				} else {
					Unknown_5C();
				}
				Unknown108C = 3;
			}
			break;

		case 3:
			if (Unknown0020 == 1) {
				Unknown_Debug_Print("LoginTask: New character approved. Shutting down login server.");
				Unknown_4C();
				Unknown_5C();
			} else if (Unknown0020 == 2) {
				Unknown_Debug_Print("LoginTask: Error creating temporary character.");
				Show_Message("Couldn't create character for fast start.");
			}
			break;
	} Galaxies.size(); Galaxies.size();	// dead size()s (D130; not the client's): with case 2's they put std::string's assign and ~string's _Tidy out of line as the client (each of the three needed)
}







































// 0x76A7B0
bool LoginTaskClass::Fetch_EA_Ticket()
{
	kcom::IComponentFactoryClass *authFactory = AuthLoginLib_GetComponentFactory();

	G_ASSERT(authFactory);
	kcom::Result kr;
	IAuthLoginClass *iauth = (IAuthLoginClass *)authFactory->Create(0x67, &kr);
	G_ASSERT(iauth && kcom::ResultSucceeded(kr));

	INIClass ini(AUTH_INI);
	G_ASSERT(ini.Is_Loaded());
	StringClass base;
	StringClass url;
	StringClass lkey_url;
	ini.Get_String(base, "General", "AAIBase", "AuthLogin");
	ini.Get_String(url, "General", "AAIUrl", "play.net-7.org");
	ini.Get_String(lkey_url, "General", "LKeyUrl", "");
	Unknown_7CA2D0()->Set_LKey_URL(lkey_url);
	AuthLoginResponseClass response(iauth->Login(Username, Password, AUTH_PRODUCT, base, url, 5));
	bool ok = true;
	if (!response.Success) {










		Message_Warn("", "", __FILE__, __LINE__, "EATicket failure: %s %d", response.Get_Error_Text(), response.Code);
		int code = response.Code;
		if (Unknown_5FADE0() && code == 0x89) {
			Show_Message("Unfortunately, your 5-day demo period has ended.\n\nHowever, your demo characters are waiting for you to resume your experience among the stars.\n\nSimply purchase the retail version of Earth & Beyond, then select \"Register Account\" from the \"Account Management\" menu of this Demo version.\nTHERE IS NO NEED TO INSTALL FROM THE RETAIL VERSION.\n\nInput your EA.com account name from the demo, and the new Registration Code from the back of your Earth & Beyond Retail CD jewelcase.  Upon log-in, all of your demo characters will be waiting for you, so get back in the galaxy now!", "OK_SMALL");
		} else {
			Show_Message(response.Get_Message(), "OK_SMALL");
		}
		ok = false;
	} else {










		Safe_Strncpy(EATicket, sizeof(EATicket), response.Get_Ticket());
		G_ASSERT(sizeof(EATicket) > strlen(response.Get_Ticket()) + 1);
	}
	authFactory->Release();
	iauth->Release();
	return ok;
}

































// 0x76AD30
void LoginTaskClass::Save_Login_Name()
{
	INIClass ini(LOGIN_INI);
	ini.Put_String(LOGIN_DATA, LOGIN_NAME, Username);
	ini.Save(LOGIN_INI);
}

// 0x76ADD0
void LoginTaskClass::Load_Login()
{
	INIClass ini(LOGIN_INI);
	if (ini.Is_Loaded()) {
		StringClass name;
		ini.Get_String(name, LOGIN_DATA, LOGIN_NAME, LOGIN_NAME_DEFAULT);
		Set_Username(name);
		Set_Password(LOGIN_PASSWORD_DEFAULT);
	} else {
		Set_Username(LOGIN_NAME_DEFAULT);
		Set_Password(LOGIN_PASSWORD_DEFAULT);
	}
	const char *login = ArgvClass().Find_Value("-LOGIN");
	if (login) {
		Set_Username(login);
	}
	const char *password = ArgvClass().Find_Value("-PASSWORD");	// NAME 3 agree qwen+sonnet
	if (password) {
		Set_Password(password);
	}
}

// The view's handler test as a ternary (+0x1B4 straight into ecx) and the error code read before the +0x20 store
// 0x76B000
void LoginTaskClass::Handle_Global_Error(GlobalErrorPacketClass *packet)
{
	if (CharacterView && (CharacterView->CurrentInterface ? CharacterView->CurrentInterface->Unknown_78(packet) : false)) {
		return;
	}
	int error = packet->Error; Unknown0020 = 2;
	Error = error;
	Unknown_Debug_Print(packet->Message.c_str());
	if ((packet->Error < 8 || packet->Error > 13) && packet->Error != 17 && packet->Error != 3 && packet->Error != 5) {
		Show_Message(packet->Message.c_str());
		return;
	}
	Show_Message(packet->Message.c_str(), "OK");
	if (Step >= 7 && Step <= 8) {
		Set_Step(1, false);
	}
}

// 0x76B170
void LoginTaskClass::Handle_Global_Login(GlobalLoginPacketClass *packet)
{
	Ticket_Info = packet->Ticket_Info;
	ReferralAvailable = packet->Is_Referral_Available();
	ReferralPoints = packet->Get_Referral_Points();
	if (Unknown_5FADE0()) {
		ReferralAvailable = false;
	}
}

// 0x76B2F0
void LoginTaskClass::Handle_Referrer_Response(GlobalSetReferrerResponsePacketClass *packet)
{
	Referrer_Result = packet->Result;
	if (Referrer_Result == 1 || Referrer_Result == 2) {
		ReferralAvailable = false;
	}
}

// 0x76B330
void LoginTaskClass::Send_Referrer(const char *name)
{
	Referrer_Result = 0;
	GlobalConnection->Send_Packet(&GlobalSetReferrerPacketClass(name));
}























// 0x76B4A0
bool GlobalErrorPacketClass::Process_Packet(void *client)
{
	LoginTaskClass *task = (LoginTaskClass *)client;
	G_ASSERT(task);
	Unknown_Log("LOGIN:WRN", "GlobalErrorPacketClass recv: %d : %d : %s", Unknown0C, Error, Message.c_str());
	task->Handle_Global_Error(this);
	return true;
}








// 0x76B520
bool GlobalAvatarListPacketClass::Process_Packet(void *client)
{
	LoginTaskClass *task = (LoginTaskClass *)client;
	G_ASSERT(task);
	task->Unknown0020 = 1;
	Unknown_Log("LOGIN:INF", "Got the avatar list packet.");
	task->Set_Galaxies(Galaxies);
	task->Unknown_768CB0(Characters, Avatars);
	return true;
}









// 0x76B730
bool GlobalTicketPacketClass::Process_Packet(void *client)
{
	LoginTaskClass *task = (LoginTaskClass *)client;
	G_ASSERT(task);
	Unknown_Log("LOGIN:INF", "Got the global ticket: %d", Status);
	if (Status >= 1000) {
		switch (Status) {
			case 1000:
				Unknown_Debug_Print("Error: AvatarSelectionTask-User not authorized");
				task->Show_Message("Error: You have not been authorized to play this character.");
				break;

			case 1002:
				Unknown_Debug_Print("Error: AvatarSelectionTask-Shard is full");
				task->Show_Message("Error: This galaxy is full, please select another character.", "OK");
				task->Set_Step(2, true);
				break;
		}
	} else {
		task->Ticket = Ticket;
	}
	return true;
}






// 0x76B8A0
bool VersionResponsePacketClass::Process_Packet(void *client)
{
	LoginTaskClass *task = (LoginTaskClass *)client;
	FAIL_IF(!task) return true;
	switch (Status) {
		case 0:
			return true;

		case 1:
			Unknown_Debug_Print("Error: AvatarSelectionTask-Version too old");
			task->Show_Message("Error: Your client is out of date. Please run the patch utility.");
			break;

		case 2:
			Unknown_Debug_Print("Error: AvatarSelectionTask-Version too new");
			task->Show_Message("Error: Your client requires a more recent version of the server.");
			break;

		default:


			G_ASSERT(!"Unhandled status in version response packet");
			return true;
	}
	return true;
}



// 0x76B9C0
bool GlobalLoginPacketClass::Process_Packet(void *client)
{
	LoginTaskClass *task = (LoginTaskClass *)client;
	G_ASSERT(task);
	Unknown_Log("LOGIN:INF", "GlobalLoginPacketClass recv");
	task->Handle_Global_Login(this);
	return true;
}





// 0x76BB70
bool GlobalSetReferrerResponsePacketClass::Process_Packet(void *client)
{
	LoginTaskClass *task = (LoginTaskClass *)client;
	G_ASSERT(task);
	Unknown_Log("LOGIN:INF", "GlobalSetReferrerResponsePacketClass recv");
	task->Handle_Referrer_Response(this);
	return true;
}

/*
**	Reconstruction notes (client.exe 0x767240-0x76BC40; vtable 0xB040D4, slots in tsk_login.h).
**	Not rebuilt yet: the two constructors 0x767240 / 0x7675D0 (they inline Create_Character_View,
**	line 947) and so the vtable's inline slots, Pre_Run 0x767DA0, 0x7683F0, 0x768CB0, 0x769110 (the
**	galaxy list's operator=), step 16 0x769E70 (Start_Game: a register-only near miss, stashed in
**	docs/attempts/769E70), 0x76A370, the EA.Com ticket 0x76A7B0 (kcom's authFactory / iauth), 0x76AC60,
**	and the avatar list's handler 0x76B520. Near misses in the tree: attempts.py list --lib app.
**	Go_Next_Step / Go_Back_Step inline Set_Step (called through the class: it is virtual), Unknown_5C
**	inlines Show_Message(text, button), GlobalSetReferrerResponsePacketClass::Process_Packet Handle_Referrer_Response,
**	GlobalLoginPacketClass::Process_Packet Handle_Global_Login. The packet classes declared at the top
**	(opcodes 111, 117, 118, 119) are views with the fields these handlers read; pk_classes.h declares
**	them without fields (they belong there once app/packets decodes them).
*/
