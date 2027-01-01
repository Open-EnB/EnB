// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\sclient.h (name assumed from SpaceClientClass::Process_Packets)
**
**	SpaceClientClass, the game's client object (0x14F8 bytes, constructor 0x7405E0, destructor 0x740BB0, vtable
**	0xB03240: the base's 23 slots and three): the client base ClientClass (client.h, client.cpp) at +0x00,
**	the client's options SpaceClientOptionsClass (soptions.h, vtable 0xB0323C) at +0x1150. The layout is the
**	constructor's, the destructor's and Init's (docs/kernel-map-step9.md 2.2, D90 9d); the members'
**	classes are named after the file of their constructor where it is known (D24), declared as far as
**	sclient.cpp uses them. cpacket.cpp's handlers are the packets' Process_Packet(SpaceClientClass *) (VirtualPacketClass
**	slot +0x08), called by Process_Packets.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef SCLIENT_H  // NAME 2 d24 [sclient.h]: header name assumed from the class
#define SCLIENT_H

#include "sclient_views.h"
#include "..\common\color_common.h"	// ChatTypeEnum (0x74D990)
// The 0x120 bytes at SpaceClientClass +0x13CC: 24 colours set to (1, 1, 1) by the out-of-line constructor 0x764FD0
// (between proj_decal_manager.cpp and tsk_game.cpp; file unknown)
class Unknown764FD0Class	// NAME 1: neutral (D10)
{
public:
	Unknown764FD0Class();								// 0x764FD0
	void Load_From_Options();								// 0x765010 (SpaceClientClass::Init)	// NAME 3 agree qwen+sonnet; was Unknown_765010
	Vector3 Get_Color(int index);					// 0x765DF0: colour index (0..23), else (1, 1, 1) (SpaceClientClass 0x750F70: the chat channel)	// NAME 2 builder [Get_Color 2, index 1]; was Unknown_765DF0

	Vector3 Unknown00[24];	void Save_To_Options(); void Reset_To_Defaults(); void Set_Color(int index, const Vector3 &color);	// +0x00	// NAME 3 agree qwen+sonnet [Save_To_Options 2 builder, Reset_To_Defaults 2 builder, Set_Color 3 agree, index 1 neutral, color 1 neutral]; was Unknown_765E40, Unknown_765540, Unknown_765BE0
};

#pragma pack(push, 4)		// as ClientClass (client.h)
class CameraModuleClass; class CameraModuleSignal;	// the client's RTTI (the camera manager's callback, 0xB9AC18)
class SpaceClientClass : public ClientClass, public SpaceClientOptionsClass  // NAME 5 thunk confirmed
{
public:
	SpaceClientClass(ClientTaskClass *task);						// 0x7405E0  // NAME 1 [task]: ClientTaskClass::Init passes this
	~SpaceClientClass();											// 0x740BB0
	virtual void Init();								// +0x00 0x741180: ClientTaskClass::Init calls it once Kernel is set
	virtual void Shutdown();							// +0x04 0x741BB0: ClientTaskClass::Shutdown
	virtual void Unknown_08();							// +0x08 0x7427A0 (empty)	// NAME 1 neutral: an empty virtual, no caller that names it
	virtual void Process_Packets();						// +0x0C 0x7427C0 (S: 'SpaceClientClass::Process_Packets')
	virtual void Process_Messages();							// +0x10 0x7428F0: pumps the window's message queue (the base's name kept)  // NAME 5 thunk probable
	virtual int Do_Frame(bool focused);					// +0x14 0x742B60: ClientTaskClass::Sector, 0 .. 5
	virtual SpaceClientClass *As_Space_Client() { return(this); }		// +0x18 0x740AC0 (the base's returns 0)  // NAME 5: the FAIL_IF '!client->As_Space_Client()' (0xBA78A0)
	virtual int Set_Avatar_ID(int id);		// +0x24 0x745730: the base's
	virtual bool Handle_Command(const char *text);			// +0x34 0x74ABC0: the chat line's '/' commands ('/group', 'Unable to camp - insufficient marshmallows.'); true when it was one  // NAME 5 thunk probable [text 1]: the chat line
	bool Handle_Group_Command(const char *text);				// 0x747510 (0x74ABC0: '/group ...')	// NAME 2 builder [Handle_Group_Command 2, text 1]; was Unknown_747510
	bool Handle_Chat_Command(const char *text);				// 0x745FF0 (0x74ABC0: '/chat ...')	// NAME 2 builder [Handle_Chat_Command 2, text 1]; was Unknown_745FF0
	bool Handle_Emote_Command(const char *text);				// 0x747C70 (0x74ABC0: before the logoff commands)	// NAME 2 builder [Handle_Emote_Command 2, text 1]; was Unknown_747C70
	bool Handle_Color_Command(const char *text);				// 0x747FA0 (0x74ABC0: the first of five command groups after '/self tag')	// NAME 2 builder [Handle_Color_Command 2, text 1]; was Unknown_747FA0
	bool Handle_HUD_Command(const char *text);				// 0x749020 (0x74ABC0)	// NAME 2 builder [Handle_HUD_Command 2, text 1]; was Unknown_749020
	bool Handle_Tell_Command(const char *text);				// 0x749590 (0x74ABC0)	// NAME 2 builder [Handle_Tell_Command 2, text 1]; was Unknown_749590
	bool Handle_Reply_Command(const char *text);				// 0x749A70 (0x74ABC0)	// NAME 2 builder [Handle_Reply_Command 2, text 1]; was Unknown_749A70
	bool Handle_Channel_Command(const char *text);				// 0x749ED0 (0x74ABC0)	// NAME 2 builder [Handle_Channel_Command 2, text 1]; was Unknown_749ED0
	virtual void Set_Debug_Mode(bool on);				// +0x3C 0x743330: the base's, then 'Debug mode turned %s.'
	virtual void Add_Object(ClientObjectClass *object);	// +0x40 0x744B90: the base's, then the main view's
	virtual ClientObjectClass *Remove_Object(unsigned id);	// +0x44 0x744BD0: the base's, then the main view's
	virtual void Load_INIs();							// +0x5C 0x740F60: action.ini, cskill_*.ini, testeffects.ini, gutter_color.ini, cbasset.ini  // NAME 2: what it does
	virtual void Unload_INIs();							// +0x60 0x741B70: Load_INIs undone by its last user  // NAME 2: what it does
	virtual void Render();							// +0x64 0x744690: ClientTaskClass::Render, Wait_For_Redirect	// NAME 5 thunk probable; was Unknown_64

	void Print(int channel, const char *format, ...);	// 0x74DF70 (cdecl): a line in the chat panel  // NAME 2: what it does
	UIViewClass *Set_Current_View(UIViewClass *view);		// 0x742530 (Shutdown passes 0; 0x745F30 the view of the new view mode): CurrentView becomes it, the old one is returned	// NAME 2 builder [Set_Current_View 2, view 1]; was Unknown_742530
	void Check_Reset_Ship_Dialog(); void Process_Input_Events(); bool Handle_Latency_Command(const char *text); bool Request_Logoff_With_Reason(const std::string &reason, bool quit); void Save_Light_Settings();	// 0x7429B0 (Do_Frame, after the lost-dialog check; FAIL_IF '!CurrentView', l.749); no caller in the client, each: 0x743440 (the input queue's events to the dispatcher, the scripted movie view or 0x7436A0); 0x7472A0 ('/latency get|set ...' on the connection's slot +0x30); 0x747AF0 (LOGOFF_REQUEST sent with LogoffType = 1, then 0x743290's switch when set_state); 0x745080 (settings.ini's Lights / GlobalZ and the two views' 0x6B4900 saved)	// NAME 2 builder [Check_Reset_Ship_Dialog 2, Process_Input_Events 2, Handle_Latency_Command 2, text 1, Request_Logoff_With_Reason 2, reason 1, quit 1, Save_Light_Settings 2]; was Unknown_7429B0, Unknown_743440, Unknown_7472A0, Unknown_747AF0, Unknown_745080
	void Dispatch_Event(KernelEventClass *event);		// 0x743380 (Do_Frame: the input queue's event without the +0x1278 source)	// NAME 2 builder [Dispatch_Event 2, event 1]; was Unknown_743380
	bool On_Key_Event(KernelEventClass event);		// 0x7436A0 (Do_Frame: an event no dispatcher took; false: 0x744240)	// NAME 2 builder [On_Key_Event 2, event 1]: order-fit, provisional; the keys no dispatcher took; was Unknown_7436A0
	void Handle_Unused_Event(KernelEventClass event);		// 0x744240 (Do_Frame: an event 0x7436A0 refused)	// NAME 2 builder [Handle_Unused_Event 2, event 1]: empty; gets what 0x7436A0 refuses; was Unknown_744240
	void Check_Guild_Dialogs();								// 0x74EDB0 (Do_Frame, after 0x7429B0)	// NAME 2 builder: the GUILD_*_CONFIRM boxes' answers; was Unknown_74EDB0
	void Check_Referral_Points_Dialog();								// 0x751660 (Do_Frame, after 0x74EDB0)	// NAME 2 builder: the SPEND_BUDDY_POINTS box; was Unknown_751660
	void Check_Confirmed_Action_Dialog();								// 0x74F5C0 (Do_Frame, after 0x751660)	// NAME 2 builder: the CONFIRMED_ACTION_DIALOG box; was Unknown_74F5C0
	void Load_Color_Palette();								// 0x7451D0 (Init)	// NAME 2 builder: colors.ini's entries; was Unknown_7451D0
	void Load_Camera_Modes();								// 0x745350 (Init)	// NAME 2 builder: cam<id>.ini's modes; was Unknown_745350
	void Update_Bridge_Scene();								// 0x744C10 (Init, after the camera mode)	// NAME 2 builder; was Unknown_744C10
	void Select_Self();								// 0x744D80 (Init's camera block as a function; 0x6B58A0 calls it)	// NAME 3 agree qwen+sonnet; was Unknown_744D80
	void On_Camera_Changed(CameraModuleSignal *signal, CameraModuleClass *camera);	// 0x744E50: the camera manager's callback (Init registers it, Shutdown removes it; it calls 0x744C10)	// NAME 2 builder [On_Camera_Changed 2, signal 1, camera 1]: the camera manager's callback; was Unknown_744E50
	void Create_Aux_Data();								// 0x7518A0 (Init)	// NAME 2 builder; was Unknown_7518A0
	void Reload_Avatars(); void Play_Test_Effect(int index);	// 0x7511A0 (the main view's 0x514010, on every view-mode change); 0x750C20 (no caller: plays testeffects.ini's record)	// NAME 2 builder [Reload_Avatars 2, Play_Test_Effect 2, index 1]; was Unknown_7511A0, Unknown_750C20
	void Delete_Aux_Data();								// 0x7555B0 (Shutdown)	// NAME 2 builder; was Unknown_7555B0
	void Reset_Aux_Data();								// 0x755600 (0x745750, before the +0x1394 values go)	// NAME 2 builder: the two data trees copied from empty ones; was Unknown_755600
	void Finish_Logoff();								// 0x743290 (cpacket.cpp: LOGOFF_CONFIRMATION 186)	// NAME 2 builder: LOGOFF_CONFIRMATION; was Unknown_743290
	void Suppress_Drawing();								// 0x74CA70 (0x69F8F0): +0x1374 = 3	// NAME 2 builder: no drawing for three frames; was Unknown_74CA70
	bool Is_Under_Attack();								// 0x74D730 (camera_manager.cpp 0x799E40): an object's Relationship.IsAttacking is set	// NAME 2 builder: any object's Relationship.IsAttacking; was Unknown_74D730
	void Request_Ship_Rebuild();								// 0x74D950 (CHANGE_BASE_ASSET 38, after 0x744B60, for the objects 0x6F5A40 picks)	// NAME 2 builder: the hangar's ship model rebuilt; was Unknown_74D950
	bool Is_In_Space();								// 0x744B60 (cpacket.cpp: REMOVE 7, GROUP 30)	// NAME 3 agree qwen+sonnet; was Unknown_744B60
	void Remove_Avatar(unsigned id);					// 0x74C530 (cpacket.cpp: REMOVE 7 passes its GameID)	// NAME 2 builder [Remove_Avatar 2, id 1]; was Unknown_74C530
	bool Has_Focus();								// 0x74B5E0 (0x639630, 0x63A100): the task's Is_Focused	// NAME 2 builder; was Unknown_74B5E0
	void Show_HUD();								// 0x74B600 (cpacket.cpp: mode change 76, mode 0)	// NAME 2 builder; was Unknown_74B600
	void Hide_HUD();								// 0x74B640 (cpacket.cpp: mode change 76, mode 1)	// NAME 2 builder; was Unknown_74B640
	void Add_Avatar(int game_id, AvatarDescriptionClass &desc);	// 0x74C3B0 (cpacket.cpp: AVATAR_DESCRIPTION 97 passes its GameID and Desc)	// NAME 2 builder [Add_Avatar 2, game_id 1, desc 1]; was Unknown_74C3B0
	void Reset_For_Handoff();								// 0x745750 (cpacket.cpp: SERVER_HANDOFF 58)	// NAME 2 builder: SERVER_HANDOFF; was Unknown_745750
	void Set_Flight_Controls(float *turn, float *tilt, int *move_direction, bool fixed_speed);	// 0x745AA0 (no caller): postate's 0x717430 on the avatar's type-4 state	// NAME 2 builder [Set_Flight_Controls 2, turn 2, tilt 2, move_direction 2, fixed_speed 2]: 0x717430's; was Unknown_745AA0
	void Set_Level_Flight(bool level, bool auto_level);	// 0x745B20: postate's 0x7179A0	// NAME 2 builder [Set_Level_Flight 2, level 2, auto_level 2]: 0x7179A0's; was Unknown_745B20
	void Set_Turn(float turn);					// 0x745B90 (ui_cpit.cpp 0x5806E0): turn, or level out below 0.0001	// NAME 2 builder [Set_Turn 2, turn 2]: 0x717430's; was Unknown_745B90
	void Set_Tilt(float tilt);					// 0x745C70 (0x5806E0): tilt, or auto-level below 0.0001	// NAME 2 builder [Set_Tilt 2, tilt 2]: 0x717430's; was Unknown_745C70
	void Set_Turn_And_Tilt(float turn, float tilt);		// 0x745D50 (0x6B58A0)	// NAME 2 builder [Set_Turn_And_Tilt 2, turn 2, tilt 2]: 0x717430's; was Unknown_745D50
	void Level_Out();								// 0x745DD0 (no caller): level and auto-level	// NAME 2 builder; was Unknown_745DD0
	void Set_Move_Direction(int move_direction, bool fixed_speed);	// 0x745E40 (0x5806E0, 19 calls)	// NAME 2 builder [Set_Move_Direction 2, move_direction 2, fixed_speed 2]: 0x717430's; was Unknown_745E40
	void Set_Backdrop_Base_Asset(int base_asset);				// 0x745000 (cpacket.cpp: SERVER_PARAMETERS 66 passes its BackdropBaseAsset)	// NAME 2 builder [Set_Backdrop_Base_Asset 2, base_asset 1]; was Unknown_745000
	void Set_Sector(unsigned sector);				// 0x750A70 (cpacket.cpp: SERVER_PARAMETERS 66 passes its SectorNum)	// NAME 2 builder [Set_Sector 2, sector 1]; was Unknown_750A70
	void Request_Logoff(int type);						// 0x74BB50: 'Logging off to desktop.' (1), '... login screen.' (2), '... character selection.' (3) when LogoffType is set, then LOGOFF_REQUEST on the connection	// NAME 2 builder [Request_Logoff 2, type 1]; was Unknown_74BB50
	void Delete_Avatars();								// 0x74C690: every Unknown1394 value's slot +0x38 and release, then the table cleared (as the destructor)	// NAME 2 builder; was Unknown_74C690
	bool Save_Camera_Mode();								// 0x745490: the current camera mode saved into 'cam<character id>.ini' (angles in degrees)	// NAME 2 builder; was Unknown_745490
	bool Is_In_Group();								// 0x74D570 (0x65CCD0, 0x7C44B0, 0x7C4940): the player is in a group (a GroupInfo member with a name)	// NAME 5 thunk probable; was Unknown_74D570
	bool Is_Group_Leader();								// 0x74D690 (CTA_RESPONSE's handler 0x73DAA0, 0x645510): the player leads its group (GroupInfo.IsGroupLeader)	// NAME 5 thunk probable; was Unknown_74D690
	bool Is_PVP_Attackable(ClientObjectClass *co);			// 0x74D780: co is another avatar, not skipped by 0x70BAC0, and both are in PvP (FAIL_IFs '!co', '!avatar', ll.4521 / 4524)	// NAME 5 thunk probable [co 1]; was Unknown_74D780
	bool Is_PVP_Changed(ClientObjectClass *co);			// 0x74D8B0: the debug object's or co's 0x6F5F60 (FAIL_IFs '!player_co', '!co', ll.4552 / 4553)	// NAME 2 builder [Is_PVP_Changed 2, co 1]: whether either object's IsInPVP changed; was Unknown_74D8B0
	bool Is_In_PVP() const;								// 0x74D870: the debug object's 0x6F5ED0 ('IsInPVP'; FAIL_IF '!co', l.4545)  // NAME 5 thunk probable
	void Play_3D_Movie(int arg);						// 0x74BC20: the 3-D movie view made and shown, view mode 3 (G_ASSERT '!Movie3DView', l.4090)	// NAME 5 thunk probable [arg 1]; was Unknown_74BC20
	void End_3D_Movie();								// 0x74BD10: the 3-D movie view ended, the view mode before it back (l.4104)  // NAME 5 thunk probable; was Unknown_74BD10
	void Start_Scripted_Movie(const char *filename);			// 0x74BD90: the scripted movie view made, view mode 6 (G_ASSERT '!ScriptedMovieView', l.4117)	// NAME 2 builder [Start_Scripted_Movie 2, filename 2]; was Unknown_74BD90
	void End_Scripted_Movie(int mode);						// 0x74BF00: the scripted movie view ended into view mode 'mode' (l.4127)	// NAME 2 builder [End_Scripted_Movie 2, mode 1]; was Unknown_74BF00
	void Unknown_744E70(bool arg);						// 0x744E70: the main view's target (FAIL_IF '!target', l.2110) as an ACTION 44 packet, else the chat panel's +0x138	// NAME 1 neutral [arg 1]: what the action and the chat panel's call are for is not shown
	AvatarClass *Get_Avatar_Object(unsigned id);	// 0x74C7B0: Unknown1394's value of id, its 0x77E3F0 given EnvironmentMapManager  // NAME 5 thunk probable [id 2 builder]; was Unknown_74C7B0: chance 0.0024 (SL, run 2026-12-04; the name hits with an int id too); id: the table's key
	AvatarClass *Get_Loaded_Avatar_Object(unsigned id);	// 0x74C840: as 0x74C7B0 through 0x77E610	// NAME 2 builder [Get_Loaded_Avatar_Object 2, id 1]; was Unknown_74C840
	AvatarClass *Get_Avatar_Object_By_Name(const char *name);	// 0x74C8D0: as 0x74C840 for the named object's GameID	// NAME 2 builder [Get_Avatar_Object_By_Name 2, name 1]; was Unknown_74C8D0
	int *Get_Avatar_Desc_Data(unsigned id);					// 0x74C960: Unknown1394's value's +0xF8	// NAME 2 builder [Get_Avatar_Desc_Data 2, id 1]: the avatar's Desc as ints; was Unknown_74C960
	void Set_Current_Talk_Tree(const RefCountPtr<TalkTreeInterface> &tree);	// 0x74C9D0: CurrentTalkTree set, or reset to SpaceTalkTree  // NAME 5 thunk probable [tree 1]: what it holds
	void Set_View_Mode(int type);						// 0x745F30 (cpacket.cpp: CLIENT_TYPE 60 passes 0, 1 or 5 for the packet's Type 0, 1 or 2)	// NAME 2 builder [Set_View_Mode 2, type 1]; was Unknown_745F30
	void Enter_Starbase(bool request, int starbase_id);	// 0x74B680 (cpacket.cpp: starbase tow 80 passes 0 and StarbaseID1; true sends STARBASE_REQUEST action 0, false enters the starbase view)	// NAME 2 builder [Enter_Starbase 2, request 1, starbase_id 1]; was Unknown_74B680
	void Leave_Starbase(bool request, int starbase_id, int mode);	// 0x74BA30 (cpacket.cpp: STARBASE_SET 79 passes 0, StarbaseID and 0 / 1 / 5 by its exit mode; sbaseview.cpp passes true: STARBASE_REQUEST action 1)	// NAME 2 builder [Leave_Starbase 2, request 1, starbase_id 1, mode 1]; was Unknown_74BA30
	void Show_Chat_Event(const char *name, int channel);	// 0x750F70 (cpacket.cpp: CLIENT_CHAT_EVENT 165, the sender and 2..15 by the channel)	// NAME 2 builder [Show_Chat_Event 2, name 1, channel 1]: the sender's chat colour flash; was Unknown_750F70
	void Show_Message(int chat_type, char *text, int a);	// 0x74D990 (cpacket.cpp: MESSAGE_STRING 29 passes 0 last)	// NAME 2 builder [Show_Message 2, chat_type 2, text 1, a 1]; was Unknown_74D990
	void Offer_Confirmed_Action(const std::string &message, unsigned int id, int type);	// 0x74E710 (cpacket.cpp: CONFIRMED_ACTION_OFFER 190)	// NAME 2 builder [Offer_Confirmed_Action 2, message 2, id 2, type 2]; was Unknown_74E710
	void Expire_Confirmed_Action(int type, unsigned int id);				// 0x74EB00 (cpacket.cpp: the confirmed action's timeout 191)	// NAME 2 builder [Expire_Confirmed_Action 2, type 2, id 2]; was Unknown_74EB00
	void Show_Referral_Points(int points_total, int points_spent);	// 0x751460 (cpacket.cpp: the referral points 233)	// NAME 2 builder [Show_Referral_Points 2, points_total 1, points_spent 1]; was Unknown_751460
	void Accept_Offered_Action();								// 0x750800 (the chat panel's 0x563280, its message button): yes to the oldest type 1 offer	// NAME 2 builder: the oldest offer behind the message button accepted; was Unknown_750800
	void Set_Guild_Rank_Rights(int a, int b, int c, int d);		// 0x7517E0 (cpacket.cpp: GUILD_PLAYER_PERMISSIONS 210 passes its four fields)	// NAME 2 builder [Set_Guild_Rank_Rights 2, a 1, b 1, c 1, d 1]; was Unknown_7517E0
	void Set_Guild_Rank_Names(std::vector<RankNamesStruct> &ranks);	// 0x751850 (cpacket.cpp: GUILD_RANK_NAMES_SECTOR 211)	// NAME 2 builder [Set_Guild_Rank_Names 2, ranks 1]; was Unknown_751850
	void Finish_Initializing(); void Send_UI_Trigger(int arg);	// 0x745160: the cockpit's 0x584A60 after clearing IsInitializing; 0x744560 (ui_cpit.cpp passes 11 when the hulk is let in, 12 when it goes)	// NAME 2 builder [Finish_Initializing 2, Send_UI_Trigger 2, arg 1]; was Unknown_745160, Unknown_744560
	void Reload_Environment_Maps();								// 0x745050: 0x745000 again with the kept base asset (scriptedmovie.cpp's neighbourhood 0x8010A0)	// NAME 2 builder; was Unknown_745050
	void Reset_Main_View_Effects();								// 0x7456B0: the main view's debris mode and four resets	// NAME 2 builder; was Unknown_7456B0
	void Update_Music(); void Process_AI();			// 0x74BFB0 (0x744690, after the listener); 0x744260 (Do_Frame, after Process_Packets): every object's slot +0x20, the camera, the finished effects, the third list's records (S: 'SpaceClientClass::Process_AI')	// NAME 2 builder [Update_Music 2]; was Unknown_74BFB0
	void Dump(FileClass *file, int indent);	// 0x745EC0: 'Client %x' and the main view's dump	// NAME 2 builder [Dump 2, file 1, indent 1]; was Unknown_745EC0
	ClientObjectClass *Get_Manufacturing_Object();				// 0x74BF80: the object of ManufactureID, else NULL	// NAME 2 builder: the object named by ManufactureID; was Unknown_74BF80
	void Set_Override_Camera(RefCountClass *object);			// 0x74C370: OverrideCamera's reference-counted setter (0x7EFA40 calls it)	// NAME 2 builder [Set_Override_Camera 2, object 1]; was Unknown_74C370
	void Expire_Confirmed_Dialog();								// 0x74FA30 (0x750210)	// NAME 2 builder; was Unknown_74FA30
	void Expire_Message_Button();								// 0x74FEC0 (0x750210)	// NAME 2 builder; was Unknown_74FEC0
	void Update_Expired_Actions();								// 0x750210: 0x74FA30, 0x74FEC0, then the chat panel's +0xE0	// NAME 2 builder; was Unknown_750210
	void Render_Audio_Info(bool reset);					// 0x750260 (the main view's 0x50D520 passes 0 with the options' +0x05): the audio debug page	// NAME 2 builder [Render_Audio_Info 2, reset 2]: order-fit, provisional; true sets every sample name to NONE; was Unknown_750260
	void Update_Sector_Sound(float elevation);				// 0x750B30: SectorSound's Update 0x43C660  // NAME 2 builder [elevation 2]; was Unknown_750B30
	void Show_Guild_Confirmation(const char *text, const char *type, const char *value);	// 0x74E580 (the guild confirmations 0x73E720 / 0x73EEF0)	// NAME 2 builder [Show_Guild_Confirmation 2, text 1, type 1, value 1]; was Unknown_74E580
	void Show_Guild_Message(int color, const char *text, int message_type, int arg);	// 0x74DFF0 (cpacket.cpp: GUILD_MESSAGE 208 passes 8, the substituted text, MessageType, 0)	// NAME 2 builder [Show_Guild_Message 2, color 1, text 1, message_type 1, arg 1]; was Unknown_74DFF0
	bool Is_Incapacitated();								// 0x750B60 (camera_manager.cpp 0x7992F0 / 0x7993E0): the avatar is incapacitated (its aux data IsIncapacitated)  // NAME 5 thunk probable; was Unknown_750B60: chance 0.0033 (SL, run 2026-12-04)
	AvatarDescriptionClass *Get_Avatar_Description();		// (inline: the avatar's description from Unknown1394, else NULL; 0x74BFB0 its music race)  // NAME 2 builder: what it returns
	bool IsInitializing;									// +0x1198 (true)	// NAME 3 agree qwen+sonnet; was Unknown1198
	std::string PendingGuildName;							// +0x119C	// NAME 2 builder: the name the guild confirmation boxes are about; was Unknown119C
	std::deque<unsigned int> Unknown11AC[2];						// +0x11AC (0x30 bytes each: the elements' constructor 0x740AE0, destructor 0x755A10; deque<unsigned int> by thunk order: its 12 named slots land in their near parts, deque<int> / <long> / <unsigned long> miss; 0x74E710 / 0x74EB00 push the id parameter itself, no int temporary)  // NAME 1 [Unknown11AC]: the confirmed actions' ids by type (0x74E710)
	std::deque<unsigned int> Unknown120C[2];						// +0x120C  // NAME 1 [Unknown120C]: the timed actions' ids by type (0x74EB00)
	int BackdropBaseAsset;									// +0x126C (-1)	// NAME 2 builder; was Unknown126C
	InputDispatcherClass *InputDispatcher;					// +0x1270 Init: the input dispatcher (inpdsp.cpp)	// NAME 2 builder; was Unknown1270
	LoginUnknown18Class *Mouse;	LoginUnknown18Class *Get_Mouse() { return(Mouse); }	// +0x1274 Init: the software mouse (0x514FE0); the getter: ship_pip.cpp's 0x80D5E0 reads it through it  // NAME 2 builder [Mouse 2 builder: the software mouse, Get_Mouse 2 builder: what it returns]
	GadgetListManager *GadgetList;					// +0x1278 (0x742530: the current view's +0x2C; GadgetClass::Process_Input gets it)  // NAME 2 builder: the current view's gadget list manager (gadget_list_manager.cpp's class); was Unknown1278
	RefCountPtr<ChatPanelInterface> ChatPanel;			// +0x127C Init (the reference count at +0x3C)  // NAME 2 d24: its file's
	LineDisplayInterface *LineDisplay;					// +0x1280 Init  // NAME 2 d24: its file's
	PDAInterface *PDAWindow;					// +0x1284 Init  // NAME 2: what it is (the class took the name PDAInterface: thunk order)
	int Unknown1288;									// +0x1288	// NAME 1 neutral: only initialised
	BridgeInterface *Bridge;							// +0x128C Init  // NAME 1: what it is
	HotKeysInterface *HotKeys;							// +0x1290 Init  // NAME 2 d24: its file's
	VerbManagerClass *VerbManager;						// +0x1294 Init  // NAME 2 d24: its file's
	RefCountPtr<TalkTreeInterface> CurrentTalkTree;		// +0x1298 Init: SpaceTalkTree's object (the starbase view's 0x69F8F0: its +0x190)	// NAME 2 builder; was Unknown1298
	RefCountPtr<SpaceTalkTreeInterface> SpaceTalkTree;		// +0x129C Init	// NAME 2 builder; was Unknown129C
	GalaxyMapClient *GalaxyMap;	GalaxyMapClient *Get_Galaxy_Map() { return(GalaxyMap); }	// +0x12A0 Init; the getter: galaxy_map_pip.cpp's 0x53F390 reads it through it  // NAME 2 builder [GalaxyMap 2 d24: its file's, Get_Galaxy_Map 2 builder: what it returns]
	ClientObjectClass *Get_Target();	TargetSelectClass *Targeting;	// 0x744FE0: the main view's slot +0x5C (targeting.cpp)  // NAME 2: what it returns; +0x12A4 Init  // NAME 2: the asserts'
	CameraManagerClass *CameraManager;					// +0x12A8 Init  // NAME 2 d24: its file's
	int Unknown12AC;									// +0x12AC (the constructor leaves it)	// NAME 1 neutral: never set or read
	DurationClass Unknown12B0;							// +0x12B0 Init: the base's CurrentTime, zero-extended: every client write stores the pair (the clock, then 0: 0x741771, 0x744D8A, 0x50AC98; the constructor's 0x7406D7 two zeros), nothing reads it	// NAME 1 neutral: written with the clock, never read
	// +0x12B4: Unknown12B0's high half
	RefCountClass *OverrideCamera;							// +0x12B8 (0x74C370: released, set, referenced)	// NAME 2 builder: drawn through instead of the view's camera; was Unknown12B8
	SClientUnknown12BCClass *Unknown12BC;				// +0x12BC (Shutdown deletes it)	// NAME 1 neutral: a task Do_Frame deletes when done, never set
	PlayerAuxDataClass *AuxData;							// +0x12C0 (0x7518A0's G_ASSERT '!AuxData' before its new; AUX_DATA 27 decodes into it)  // NAME 2 builder: the assert's name
	VectorClass<AuxDataClass *> PlayerVarAuxData;	// +0x12C4 vtable 0xB032BC (VectorClass<AuxDataClass *> by the thunk order: 7 of 8 slots), one entry (NULL; 0x7518A0 sets it to a new HullPreviewAuxDataClass)  // NAME 2 builder: 0x7518A0's assert '!PlayerVarAuxData[lp]'
	int ExitCode;									// +0x12D4	// NAME 2 builder: what Do_Frame returns; was Unknown12D4
	CharacterTicketClass Ticket;									// +0x12D8 NAME 1: ClientTaskClass::Init copies the ticket here  // NAME 2 builder
	bool Unknown1320;	bool Get_Unknown1320() { return(Unknown1320); }	// +0x1320 (true); the getter: 0x6F5140's three inline copies in 0x6FCB70 and mainview 0x5137F0's argument slot read the flag through it  // NAME 1 neutral [Unknown1320 1 neutral, Get_Unknown1320 1 neutral]: placeholders kept: the flag turns WW3D's overbright modify on at a model's load (0x6F5140) and goes to Create_Land and the environment maps
	int StarbaseID;									// +0x1324	// NAME 2 builder; was Unknown1324
	int ManufactureID;									// +0x1328 (the constructor leaves it)	// NAME 2 builder: ManufactureSet's ManufactureID; was Unknown1328
	MusicManagerClass *MusicManager;					// +0x132C Init  // NAME 2 d24: its file's
	SectorSoundClass *SectorSound;						// +0x1330: the sector's ambient sounds (0x750A70 makes it for SERVER_PARAMETERS' sector; Shutdown deletes it)  // NAME 2: what it holds
	DecalLibraryClass *DecalLibrary;	EnvironmentMapManagerClass *Peek_Environment_Map_Manager() { return(EnvironmentMapManager); }	// +0x1334; the getter reads +0x1338 below (ui_avatar_cust.cpp's 0x54E690 / 0x54E7F0)	// NAME 2 builder [DecalLibrary 2, Peek_Environment_Map_Manager 2]; was Unknown1334
	EnvironmentMapManagerClass *EnvironmentMapManager;	// +0x1338  // NAME 2 builder: option.cpp's and scriptedmovie.cpp's asserts 'sclient->EnvironmentMapManager'
	ProjDecalManagerClass *ProjDecalManager;			// +0x133C  // NAME 2 d24: its file's
	VectorClass<Vector3> ColorPalette;					// +0x1340 vtable 0xAE9B0C	// NAME 2 builder: colors.ini's 'Color%02d' entries; was Unknown1340
	UIViewClass *CurrentView;								// +0x1350 (0x7429B0's FAIL_IF '!CurrentView')
	MainViewClass *MainView;							// +0x1354 Init  // NAME 2 d24: its file's
	UIViewClass *MenuView;								// +0x1358 Init (0x514CC0, 0x50 bytes)	// NAME 2 builder; was Unknown1358
	StarbaseViewClass *StarbaseView;						// +0x135C (0x744690 reads its camera +0x6C, 0x742530 its PTrade +0x1A4)	// NAME 3 agree qwen+sonnet; was Unknown135C
	Movie3DViewClass *Movie3DView;						// +0x1360 view mode 3 (the client's G_ASSERT names, ll.4090 / 4104)
	ScriptedMovieViewClass *ScriptedMovieView;			// +0x1364 view mode 6 (the client's G_ASSERT names, ll.4117 / 4127)
	LoadingViewClass *LoadingView;						// +0x1368 Init  // NAME 2 d24: its file's
	int Get_Mode() { return(ViewMode); }				// (inline: the main view's 0x514010 G_ASSERT 'Get_Client()->Get_Mode() == newmode')  // NAME 2 builder: the assert's
	int ViewMode;										// +0x136C (2; 3: the 3-D movie view, 6: the scripted movie view)  // NAME 2: what Do_Frame's asserts show
	int PreviousViewMode;									// +0x1370 (3)	// NAME 2 builder; was Unknown1370
	int SkipDrawFrames;									// +0x1374 (3)	// NAME 2 builder: frames left without drawing; was Unknown1374
	int IsResetShipPending;									// +0x1378	// NAME 2 builder; was Unknown1378
	bool Unknown137C;									// +0x137C	// NAME 1 neutral: read when the HUD mode changes, only set false
	int IsHUDHidden;									// +0x1380	// NAME 2 builder; was Unknown1380
	ClientTaskClass *Task;								// +0x1384 the constructor's argument  // NAME 2: what it holds
	bool IsConnectionLost;									// +0x1388	// NAME 2 builder; was Unknown1388
	int LogoffType;									// +0x138C (1 after '/camp')	// NAME 2 builder; was Unknown138C
	float DebugHourOffset;									// +0x1390 (the main view's Update adds it to the hours in debug mode)	// NAME 2 builder; was Unknown1390
	std::hash_map<unsigned, AvatarClass *> Unknown1394;	// +0x1394 keyed by game id (0x756820: the debug object's)
	int DockTargetID;									// +0x13AC	// NAME 3 agree qwen+sonnet; was Unknown13AC
	int Unknown13B0;									// +0x13B0	// NAME 1 neutral: the camera control message 1's object, no reader
	int TractorTargetID;	int Get_Tractor_Target_ID() { return(TractorTargetID); }	// +0x13B4. camctrl_tractor.cpp uses the getter, camera_manager.cpp reads the ID directly.	// NAME 3 agree qwen+sonnet [TractorTargetID 3 agree, Get_Tractor_Target_ID 2 builder]; was Unknown13B4
	int LandTargetID;									// +0x13B8	// NAME 3 agree qwen+sonnet; was Unknown13B8
	int StargateID;									// +0x13BC	// NAME 2 builder: the stargate camera's object; was Unknown13BC
	bool IsFormationActive;									// +0x13C0  // NAME 2 builder: set and cleared with the group's formation (GroupInterface::Set_Formation_Active); was Unknown13C0
	bool IsRescueArrival;									// +0x13C1	// NAME 2 builder: set when a rescue is asked for, plays the teleport arrival; was Unknown13C1
	Render2DTextClass *Text;							// +0x13C4 Init: font_med10.tga's text  // NAME 2: what it holds
	RefCountPtr<Font3DInstanceClass> Font;				// +0x13C8 Init: font_med10.tga  // NAME 2: what it holds
	Unknown764FD0Class ChatColors;						// +0x13CC	// NAME 2 builder; was Unknown13CC
	int DebugPage;									// +0x14EC	// NAME 2 builder: 1 frame rate, 2 audio, 3 profile, 4 memory; was Unknown14EC
	bool IsChatStatusPending;									// +0x14F0	// NAME 2 builder: a chat status request is due; was Unknown14F0
	int UnspentReferralPoints;									// +0x14F4	// NAME 2 builder; was Unknown14F4
};
#pragma pack(pop)

// The scripted movie view's link back to SpaceClientClass (vtable 0xB032F8, 8 bytes; 0x74BD90 makes it)
class SClientMovieCallbackClass	// NAME 1: neutral (D10)
{
public:
	SClientMovieCallbackClass(SpaceClientClass *client) { Client = client; }
	virtual SpaceClientClass *Get_Client() { return(Client); }	// +0x00 0x74BEA0  // NAME 2: what it returns
	virtual void Unknown_04(RefCountClass *object) { Client->Set_Override_Camera(object); }	// +0x04 0x74BEC0: SpaceClientClass's 0x74C370	// NAME 1 neutral [object 1]: the slot of scriptedmovie.h's ScriptedMovieInterfaceClass::Unknown_04, to be named with it (mclient.cpp overrides it too)

	SpaceClientClass *Client;									// +0x04  // NAME 2: what it holds
};


#include "radar_system.h"	// RadarSystem (the main view's +0x80)
#include "pdaint.h"	// PDAInterface (SpaceClientClass +0x1284)

#endif
