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
	Vector3 Unknown_765DF0(int index);					// 0x765DF0: colour index (0..23), else (1, 1, 1) (SpaceClientClass 0x750F70: the chat channel)  // NAME 1 [index]: neutral

	Vector3 Unknown00[24];	void Unknown_765540(); void Unknown_765BE0(); void Set_Color(int index, const Vector3 &color);	// +0x00  // NAME 3 agree qwen+sonnet [index 1 neutral, color 1 neutral]; was Unknown_765E40: what the constructor writes; 0x765540: the colours back into the options' 'Color_*' entries ('/setcolor', '/resetcolor' 0x747FA0); 0x765BE0: the default colours ('/resetcolor'); 0x765E40: colour 'index' (0..23) set, each part clamped to 0..1 ('/setcolor', 22 calls) / what it does with them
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
	virtual void Unknown_08();							// +0x08 0x7427A0 (empty)
	virtual void Process_Packets();						// +0x0C 0x7427C0 (S: 'SpaceClientClass::Process_Packets')
	virtual void Process_Messages();							// +0x10 0x7428F0: pumps the window's message queue (the base's name kept)  // NAME 5 thunk probable
	virtual int Do_Frame(bool focused);					// +0x14 0x742B60: ClientTaskClass::Sector, 0 .. 5
	virtual SpaceClientClass *As_Space_Client() { return(this); }		// +0x18 0x740AC0 (the base's returns 0)  // NAME 5: the FAIL_IF '!client->As_Space_Client()' (0xBA78A0)
	virtual unsigned Set_Avatar_ID(unsigned id);		// +0x24 0x745730: the base's
	virtual bool Handle_Command(const char *text);			// +0x34 0x74ABC0: the chat line's '/' commands ('/group', 'Unable to camp - insufficient marshmallows.'); true when it was one  // NAME 5 thunk probable [text 1]: the chat line
	bool Unknown_747510(const char *text);				// 0x747510 (0x74ABC0: '/group ...')  // NAME 1 [text]: the chat line
	bool Unknown_745FF0(const char *text);				// 0x745FF0 (0x74ABC0: '/chat ...')  // NAME 1 [text]: the chat line
	bool Unknown_747C70(const char *text);				// 0x747C70 (0x74ABC0: before the logoff commands)  // NAME 1 [text]: the chat line
	bool Unknown_747FA0(const char *text);				// 0x747FA0 (0x74ABC0: the first of five command groups after '/self tag')  // NAME 1 [text]: the chat line
	bool Unknown_749020(const char *text);				// 0x749020 (0x74ABC0)  // NAME 1 [text]: the chat line
	bool Unknown_749590(const char *text);				// 0x749590 (0x74ABC0)  // NAME 1 [text]: the chat line
	bool Unknown_749A70(const char *text);				// 0x749A70 (0x74ABC0)  // NAME 1 [text]: the chat line
	bool Unknown_749ED0(const char *text);				// 0x749ED0 (0x74ABC0)  // NAME 1 [text]: the chat line
	virtual void Set_Debug_Mode(bool on);				// +0x3C 0x743330: the base's, then 'Debug mode turned %s.'
	virtual void Add_Object(ClientObjectClass *object);	// +0x40 0x744B90: the base's, then the main view's
	virtual ClientObjectClass *Remove_Object(unsigned id);	// +0x44 0x744BD0: the base's, then the main view's
	virtual void Load_INIs();							// +0x5C 0x740F60: action.ini, cskill_*.ini, testeffects.ini, gutter_color.ini, cbasset.ini  // NAME 2: what it does
	virtual void Unload_INIs();							// +0x60 0x741B70: Load_INIs undone by its last user  // NAME 2: what it does
	virtual void Render();							// +0x64 0x744690: ClientTaskClass::Render, Wait_For_Redirect	// NAME 5 thunk probable; was Unknown_64

	void Print(int channel, const char *format, ...);	// 0x74DF70 (cdecl): a line in the chat panel  // NAME 2: what it does
	UIViewClass *Unknown_742530(UIViewClass *view);		// 0x742530 (Shutdown passes 0; 0x745F30 the view of the new view mode): CurrentView becomes it, the old one is returned  // NAME 1 [view]: what it gets
	void Unknown_7429B0(); void Unknown_743440(); bool Unknown_7472A0(const char *text); bool Unknown_747AF0(const std::string &reason, bool quit); void Unknown_745080();	// 0x7429B0 (Do_Frame, after the lost-dialog check; FAIL_IF '!CurrentView', l.749); no caller in the client, each: 0x743440 (the input queue's events to the dispatcher, the scripted movie view or 0x7436A0); 0x7472A0 ('/latency get|set ...' on the connection's slot +0x30); 0x747AF0 (LOGOFF_REQUEST sent with Unknown138C = 1, then 0x743290's switch when set_state); 0x745080 (settings.ini's Lights / GlobalZ and the two views' 0x6B4900 saved)  // NAME 1 [text, reason, quit]: the chat line; what 0x74ABC0 passes
	void Unknown_743380(KernelEventClass *event);		// 0x743380 (Do_Frame: the input queue's event without the +0x1278 source)  // NAME 1 [event]: what it gets
	bool Unknown_7436A0(KernelEventClass event);		// 0x7436A0 (Do_Frame: an event no dispatcher took; false: 0x744240)  // NAME 1 [event]: what it gets
	void Unknown_744240(KernelEventClass event);		// 0x744240 (Do_Frame: an event 0x7436A0 refused)  // NAME 1 [event]: what it gets
	void Unknown_74EDB0();								// 0x74EDB0 (Do_Frame, after 0x7429B0)
	void Unknown_751660();								// 0x751660 (Do_Frame, after 0x74EDB0)
	void Unknown_74F5C0();								// 0x74F5C0 (Do_Frame, after 0x751660)
	void Unknown_7451D0();								// 0x7451D0 (Init)
	void Unknown_745350();								// 0x745350 (Init)
	void Unknown_744C10();								// 0x744C10 (Init, after the camera mode)
	void Select_Self();								// 0x744D80 (Init's camera block as a function; 0x6B58A0 calls it)	// NAME 3 agree qwen+sonnet; was Unknown_744D80
	void Unknown_744E50(CameraModuleSignal *signal, CameraModuleClass *camera);	// 0x744E50: the camera manager's callback (Init registers it, Shutdown removes it; it calls 0x744C10)  // NAME 1 [signal, camera]: the callback's types (the client's RTTI 0xB9AC18)
	void Unknown_7518A0();								// 0x7518A0 (Init)
	void Unknown_7511A0(); void Unknown_750C20(int index);	// 0x7511A0 (the main view's 0x514010, on every view-mode change); 0x750C20 (no caller: plays testeffects.ini's record)  // NAME 1 [index]: the record's
	void Unknown_7555B0();								// 0x7555B0 (Shutdown)
	void Unknown_755600();								// 0x755600 (0x745750, before the +0x1394 values go)
	void Unknown_743290();								// 0x743290 (cpacket.cpp: LOGOFF_CONFIRMATION 186)
	void Unknown_74CA70();								// 0x74CA70 (0x69F8F0): +0x1374 = 3
	bool Unknown_74D730();								// 0x74D730 (camera_manager.cpp 0x799E40): an object's Relationship.IsAttacking is set
	void Unknown_74D950();								// 0x74D950 (CHANGE_BASE_ASSET 38, after 0x744B60, for the objects 0x6F5A40 picks)
	bool Is_In_Space();								// 0x744B60 (cpacket.cpp: REMOVE 7, GROUP 30)	// NAME 3 agree qwen+sonnet; was Unknown_744B60
	void Unknown_74C530(unsigned id);					// 0x74C530 (cpacket.cpp: REMOVE 7 passes its GameID)  // NAME 1 [id]: the packet's GameID
	bool Unknown_74B5E0();								// 0x74B5E0 (0x639630, 0x63A100): the task's Is_Focused
	void Unknown_74B600();								// 0x74B600 (cpacket.cpp: mode change 76, mode 0)
	void Unknown_74B640();								// 0x74B640 (cpacket.cpp: mode change 76, mode 1)
	void Unknown_74C3B0(int game_id, AvatarDescriptionClass &desc);	// 0x74C3B0 (cpacket.cpp: AVATAR_DESCRIPTION 97 passes its GameID and Desc)  // NAME 1 [game_id, desc]: the packet's fields
	void Unknown_745750();								// 0x745750 (cpacket.cpp: SERVER_HANDOFF 58)
	void Unknown_745AA0(float *turn, float *tilt, int *move_direction, bool fixed_speed);	// 0x745AA0 (no caller): postate's 0x717430 on the avatar's type-4 state  // NAME 2 [turn, tilt, move_direction, fixed_speed]: 0x717430's
	void Unknown_745B20(bool level, bool auto_level);	// 0x745B20: postate's 0x7179A0  // NAME 2 [level, auto_level]: 0x7179A0's
	void Unknown_745B90(float turn);					// 0x745B90 (ui_cpit.cpp 0x5806E0): turn, or level out below 0.0001  // NAME 2 [turn]: 0x717430's
	void Unknown_745C70(float tilt);					// 0x745C70 (0x5806E0): tilt, or auto-level below 0.0001  // NAME 2 [tilt]: 0x717430's
	void Unknown_745D50(float turn, float tilt);		// 0x745D50 (0x6B58A0)  // NAME 2 [turn, tilt]: 0x717430's
	void Unknown_745DD0();								// 0x745DD0 (no caller): level and auto-level
	void Unknown_745E40(int move_direction, bool fixed_speed);	// 0x745E40 (0x5806E0, 19 calls)  // NAME 2 [move_direction, fixed_speed]: 0x717430's
	void Unknown_745000(int base_asset);				// 0x745000 (cpacket.cpp: SERVER_PARAMETERS 66 passes its BackdropBaseAsset)  // NAME 1 [base_asset]: the packet's field
	void Unknown_750A70(unsigned sector);				// 0x750A70 (cpacket.cpp: SERVER_PARAMETERS 66 passes its SectorNum)  // NAME 1 [sector]: the packet's field
	void Unknown_74BB50(int type);						// 0x74BB50: 'Logging off to desktop.' (1), '... login screen.' (2), '... character selection.' (3) when Unknown138C is set, then LOGOFF_REQUEST on the connection  // NAME 1 [type]: what it selects
	void Unknown_74C690();								// 0x74C690: every Unknown1394 value's slot +0x38 and release, then the table cleared (as the destructor)
	bool Unknown_745490();								// 0x745490: the current camera mode saved into 'cam<character id>.ini' (angles in degrees)
	bool Is_In_Group();								// 0x74D570 (0x65CCD0, 0x7C44B0, 0x7C4940): the player is in a group (a GroupInfo member with a name)	// NAME 5 thunk probable; was Unknown_74D570
	bool Is_Group_Leader();								// 0x74D690 (CTA_RESPONSE's handler 0x73DAA0, 0x645510): the player leads its group (GroupInfo.IsGroupLeader)	// NAME 5 thunk probable; was Unknown_74D690
	bool Is_PVP_Attackable(ClientObjectClass *co);			// 0x74D780: co is another avatar, not skipped by 0x70BAC0, and both are in PvP (FAIL_IFs '!co', '!avatar', ll.4521 / 4524)	// NAME 5 thunk probable [co 1]; was Unknown_74D780
	bool Unknown_74D8B0(ClientObjectClass *co);			// 0x74D8B0: the debug object's or co's 0x6F5F60 (FAIL_IFs '!player_co', '!co', ll.4552 / 4553)  // NAME 1 [co]: the FAIL_IF's name
	bool Is_In_PVP() const;								// 0x74D870: the debug object's 0x6F5ED0 ('IsInPVP'; FAIL_IF '!co', l.4545)  // NAME 5 thunk probable
	void Unknown_74BC20(int arg);						// 0x74BC20: the 3-D movie view made and shown, view mode 3 (G_ASSERT '!Movie3DView', l.4090)  // NAME 1 [arg]: neutral
	void End_3D_Movie();								// 0x74BD10: the 3-D movie view ended, the view mode before it back (l.4104)  // NAME 5 thunk probable; was Unknown_74BD10
	void Unknown_74BD90(const char *filename);			// 0x74BD90: the scripted movie view made, view mode 6 (G_ASSERT '!ScriptedMovieView', l.4117)  // NAME 1 neutral [filename 2]: what the scripted movie view's constructor gets
	void Unknown_74BF00(int mode);						// 0x74BF00: the scripted movie view ended into view mode 'mode' (l.4127)  // NAME 1 [mode]: what it is
	void Unknown_744E70(bool arg);						// 0x744E70: the main view's target (FAIL_IF '!target', l.2110) as an ACTION 44 packet, else the chat panel's +0x138  // NAME 1 [arg]: neutral
	AvatarClass *Get_Avatar_Object(unsigned id);	// 0x74C7B0: Unknown1394's value of id, its 0x77E3F0 given EnvironmentMapManager  // NAME 5 thunk probable [id 2 builder]; was Unknown_74C7B0: chance 0.0024 (SL, run 2026-12-04; the name hits with an int id too); id: the table's key
	AvatarClass *Unknown_74C840(unsigned id);	// 0x74C840: as 0x74C7B0 through 0x77E610  // NAME 1 [id]: the table's key
	AvatarClass *Unknown_74C8D0(const char *name);	// 0x74C8D0: as 0x74C840 for the named object's GameID  // NAME 1 [name]: Find_Object's
	int *Unknown_74C960(unsigned id);					// 0x74C960: Unknown1394's value's +0xF8  // NAME 1 [id]: the table's key
	void Set_Current_Talk_Tree(const RefCountPtr<TalkTreeInterface> &tree);	// 0x74C9D0: Unknown1298 set, or reset to Unknown129C  // NAME 5 thunk probable [tree 1]: what it holds
	void Unknown_745F30(int type);						// 0x745F30 (cpacket.cpp: CLIENT_TYPE 60 passes 0, 1 or 5 for the packet's Type 0, 1 or 2)  // NAME 1 [type]: what the handler passes
	void Unknown_74B680(bool request, int starbase_id);	// 0x74B680 (cpacket.cpp: starbase tow 80 passes 0 and StarbaseID1; true sends STARBASE_REQUEST action 0, false enters the starbase view)  // NAME 1 [request, starbase_id]: what the flag does; what the handler passes
	void Unknown_74BA30(bool request, int starbase_id, int mode);	// 0x74BA30 (cpacket.cpp: STARBASE_SET 79 passes 0, StarbaseID and 0 / 1 / 5 by its exit mode; sbaseview.cpp passes true: STARBASE_REQUEST action 1)  // NAME 1 [request, starbase_id, mode]: what the flag does; what the handler passes
	void Unknown_750F70(const char *name, int channel);	// 0x750F70 (cpacket.cpp: CLIENT_CHAT_EVENT 165, the sender and 2..15 by the channel)  // NAME 1 [name, channel]: what the handler passes
	void Unknown_74D990(int chat_type, char *text, int a);	// 0x74D990 (cpacket.cpp: MESSAGE_STRING 29 passes 0 last)  // NAME 2 builder [chat_type 2 builder, text 1, a 1]: was color (what MESSAGE_STRING passes)
	void Unknown_74E710(const std::string &message, unsigned int id, int type);	// 0x74E710 (cpacket.cpp: CONFIRMED_ACTION_OFFER 190)  // NAME 1 neutral [message 2, id 2, type 2]: the packet's fields
	void Unknown_74EB00(int type, unsigned int id);				// 0x74EB00 (cpacket.cpp: the confirmed action's timeout 191)  // NAME 1 neutral [type 2, id 2]: the packet's fields
	void Unknown_751460(int points_total, int points_spent);	// 0x751460 (cpacket.cpp: the referral points 233)  // NAME 1 [points_total, points_spent]: the packet's fields
	void Unknown_750800();								// 0x750800 (the chat panel's 0x563280, its message button): yes to the oldest type 1 offer
	void Unknown_7517E0(int a, int b, int c, int d);		// 0x7517E0 (cpacket.cpp: GUILD_PLAYER_PERMISSIONS 210 passes its four fields)  // NAME 1 [a, b, c, d]: neutral
	void Unknown_751850(std::vector<RankNamesStruct> &ranks);	// 0x751850 (cpacket.cpp: GUILD_RANK_NAMES_SECTOR 211)  // NAME 1 [ranks]: the packet's field
	void Unknown_745160(); void Unknown_744560(int arg);	// 0x745160: the cockpit's 0x584A60 after clearing IsInitializing; 0x744560 (ui_cpit.cpp passes 11 when the hulk is let in, 12 when it goes)  // NAME 1 [arg]: neutral
	void Unknown_745050();								// 0x745050: 0x745000 again with the kept base asset (scriptedmovie.cpp's neighbourhood 0x8010A0)
	void Unknown_7456B0();								// 0x7456B0: the main view's debris mode and four resets
	void Unknown_74BFB0(); void Process_AI();			// 0x74BFB0 (0x744690, after the listener); 0x744260 (Do_Frame, after Process_Packets): every object's slot +0x20, the camera, the finished effects, the third list's records (S: 'SpaceClientClass::Process_AI')
	void Unknown_745EC0(FileClass *file, int indent);	// 0x745EC0: 'Client %x' and the main view's dump  // NAME 1 [file, indent]: Printf_Indented's
	ClientObjectClass *Unknown_74BF80();				// 0x74BF80: the object of Unknown1328, else NULL
	void Unknown_74C370(RefCountClass *object);			// 0x74C370: Unknown12B8's reference-counted setter (0x7EFA40 calls it)  // NAME 1 [object]: neutral
	void Unknown_74FA30();								// 0x74FA30 (0x750210)
	void Unknown_74FEC0();								// 0x74FEC0 (0x750210)
	void Unknown_750210();								// 0x750210: 0x74FA30, 0x74FEC0, then the chat panel's +0xE0
	void Unknown_750260(bool reset);					// 0x750260 (the main view's 0x50D520 passes 0 with the options' +0x05): the audio debug page  // NAME 2 [reset]: true sets every sample name to NONE
	void Update_Sector_Sound(float elevation);				// 0x750B30: SectorSound's Update 0x43C660  // NAME 2 builder [elevation 2]; was Unknown_750B30
	void Unknown_74E580(const char *text, const char *type, const char *value);	// 0x74E580 (the guild confirmations 0x73E720 / 0x73EEF0)  // NAME 1 [text, type, value]: what it does with them
	void Unknown_74DFF0(int color, const char *text, int message_type, int arg);	// 0x74DFF0 (cpacket.cpp: GUILD_MESSAGE 208 passes 8, the substituted text, MessageType, 0)  // NAME 1 [color, text, message_type, arg]: what the handler passes
	bool Is_Incapacitated();								// 0x750B60 (camera_manager.cpp 0x7992F0 / 0x7993E0): the avatar is incapacitated (its aux data IsIncapacitated)  // NAME 5 thunk probable; was Unknown_750B60: chance 0.0033 (SL, run 2026-12-04)
	AvatarDescriptionClass *Get_Avatar_Description();		// (inline: the avatar's description from Unknown1394, else NULL; 0x74BFB0 its music race)  // NAME 2 builder: what it returns
	bool IsInitializing;									// +0x1198 (true)	// NAME 3 agree qwen+sonnet; was Unknown1198
	std::string Unknown119C;							// +0x119C
	std::deque<unsigned int> Unknown11AC[2];						// +0x11AC (0x30 bytes each: the elements' constructor 0x740AE0, destructor 0x755A10; deque<unsigned int> by thunk order: its 12 named slots land in their near parts, deque<int> / <long> / <unsigned long> miss; 0x74E710 / 0x74EB00 push the id parameter itself, no int temporary)  // NAME 1 [Unknown11AC]: the confirmed actions' ids by type (0x74E710)
	std::deque<unsigned int> Unknown120C[2];						// +0x120C  // NAME 1 [Unknown120C]: the timed actions' ids by type (0x74EB00)
	int Unknown126C;									// +0x126C (-1)
	InputDispatcherClass *Unknown1270;					// +0x1270 Init: the input dispatcher (inpdsp.cpp)
	LoginUnknown18Class *Mouse;	LoginUnknown18Class *Get_Mouse() { return(Mouse); }	// +0x1274 Init: the software mouse (0x514FE0); the getter: ship_pip.cpp's 0x80D5E0 reads it through it  // NAME 2 builder [Mouse 2 builder: the software mouse, Get_Mouse 2 builder: what it returns]
	GadgetListManager *GadgetList;					// +0x1278 (0x742530: the current view's +0x2C; GadgetClass::Process_Input gets it)  // NAME 2 builder: the current view's gadget list manager (gadget_list_manager.cpp's class); was Unknown1278
	RefCountPtr<ChatPanelInterface> ChatPanel;			// +0x127C Init (the reference count at +0x3C)  // NAME 2 d24: its file's
	LineDisplayInterface *LineDisplay;					// +0x1280 Init  // NAME 2 d24: its file's
	PDAInterface *PDAWindow;					// +0x1284 Init  // NAME 2: what it is (the class took the name PDAInterface: thunk order)
	int Unknown1288;									// +0x1288
	BridgeInterface *Bridge;							// +0x128C Init  // NAME 1: what it is
	HotKeysInterface *HotKeys;							// +0x1290 Init  // NAME 2 d24: its file's
	VerbManagerClass *VerbManager;						// +0x1294 Init  // NAME 2 d24: its file's
	RefCountPtr<TalkTreeInterface> Unknown1298;		// +0x1298 Init: Unknown129C's object (the starbase view's 0x69F8F0: its +0x190)
	RefCountPtr<SpaceTalkTreeInterface> Unknown129C;		// +0x129C Init
	GalaxyMapClient *GalaxyMap;	GalaxyMapClient *Get_Galaxy_Map() { return(GalaxyMap); }	// +0x12A0 Init; the getter: galaxy_map_pip.cpp's 0x53F390 reads it through it  // NAME 2 builder [GalaxyMap 2 d24: its file's, Get_Galaxy_Map 2 builder: what it returns]
	ClientObjectClass *Get_Target();	TargetSelectClass *Targeting;	// 0x744FE0: the main view's slot +0x5C (targeting.cpp)  // NAME 2: what it returns; +0x12A4 Init  // NAME 2: the asserts'
	CameraManagerClass *CameraManager;					// +0x12A8 Init  // NAME 2 d24: its file's
	int Unknown12AC;									// +0x12AC (the constructor leaves it)
	DurationClass Unknown12B0;							// +0x12B0 Init: the base's CurrentTime, zero-extended: every client write stores the pair (the clock, then 0: 0x741771, 0x744D8A, 0x50AC98; the constructor's 0x7406D7 two zeros), nothing reads it
	// +0x12B4: Unknown12B0's high half
	RefCountClass *Unknown12B8;							// +0x12B8 (0x74C370: released, set, referenced)
	SClientUnknown12BCClass *Unknown12BC;				// +0x12BC (Shutdown deletes it)
	PlayerAuxDataClass *AuxData;							// +0x12C0 (0x7518A0's G_ASSERT '!AuxData' before its new; AUX_DATA 27 decodes into it)  // NAME 2 builder: the assert's name
	VectorClass<AuxDataClass *> PlayerVarAuxData;	// +0x12C4 vtable 0xB032BC (VectorClass<AuxDataClass *> by the thunk order: 7 of 8 slots), one entry (NULL; 0x7518A0 sets it to a new HullPreviewAuxDataClass)  // NAME 2 builder: 0x7518A0's assert '!PlayerVarAuxData[lp]'
	int Unknown12D4;									// +0x12D4
	CharacterTicketClass Ticket;									// +0x12D8 NAME 1: ClientTaskClass::Init copies the ticket here  // NAME 2 builder
	bool Unknown1320;	bool Get_Unknown1320() { return(Unknown1320); }	// +0x1320 (true); the getter: 0x6F5140's three inline copies in 0x6FCB70 and mainview 0x5137F0's argument slot read the flag through it  // NAME 1 neutral [Unknown1320 1 neutral, Get_Unknown1320 1 neutral]: placeholders kept: the flag turns WW3D's overbright modify on at a model's load (0x6F5140) and goes to Create_Land and the environment maps
	int Unknown1324;									// +0x1324
	int Unknown1328;									// +0x1328 (the constructor leaves it)
	MusicManagerClass *MusicManager;					// +0x132C Init  // NAME 2 d24: its file's
	SectorSoundClass *SectorSound;						// +0x1330: the sector's ambient sounds (0x750A70 makes it for SERVER_PARAMETERS' sector; Shutdown deletes it)  // NAME 2: what it holds
	DecalLibraryClass *Unknown1334;	EnvironmentMapManagerClass *Peek_Environment_Map_Manager() { return(EnvironmentMapManager); }	// +0x1334; the getter reads +0x1338 below (ui_avatar_cust.cpp's 0x54E690 / 0x54E7F0)  // NAME 1 neutral [Peek_Environment_Map_Manager 1]: neutral (D10)
	EnvironmentMapManagerClass *EnvironmentMapManager;	// +0x1338  // NAME 2 builder: option.cpp's and scriptedmovie.cpp's asserts 'sclient->EnvironmentMapManager'
	ProjDecalManagerClass *ProjDecalManager;			// +0x133C  // NAME 2 d24: its file's
	VectorClass<Vector3> Unknown1340;					// +0x1340 vtable 0xAE9B0C
	UIViewClass *CurrentView;								// +0x1350 (0x7429B0's FAIL_IF '!CurrentView')
	MainViewClass *MainView;							// +0x1354 Init  // NAME 2 d24: its file's
	UIViewClass *Unknown1358;								// +0x1358 Init (0x514CC0, 0x50 bytes)
	StarbaseViewClass *StarbaseView;						// +0x135C (0x744690 reads its camera +0x6C, 0x742530 its PTrade +0x1A4)	// NAME 3 agree qwen+sonnet; was Unknown135C
	Movie3DViewClass *Movie3DView;						// +0x1360 view mode 3 (the client's G_ASSERT names, ll.4090 / 4104)
	ScriptedMovieViewClass *ScriptedMovieView;			// +0x1364 view mode 6 (the client's G_ASSERT names, ll.4117 / 4127)
	LoadingViewClass *LoadingView;						// +0x1368 Init  // NAME 2 d24: its file's
	int Get_Mode() { return(ViewMode); }				// (inline: the main view's 0x514010 G_ASSERT 'Get_Client()->Get_Mode() == newmode')  // NAME 2 builder: the assert's
	int ViewMode;										// +0x136C (2; 3: the 3-D movie view, 6: the scripted movie view)  // NAME 2: what Do_Frame's asserts show
	int Unknown1370;									// +0x1370 (3)
	int Unknown1374;									// +0x1374 (3)
	int Unknown1378;									// +0x1378
	bool Unknown137C;									// +0x137C
	int Unknown1380;									// +0x1380
	ClientTaskClass *Task;								// +0x1384 the constructor's argument  // NAME 2: what it holds
	bool Unknown1388;									// +0x1388
	int Unknown138C;									// +0x138C (1 after '/camp')
	float Unknown1390;									// +0x1390 (the main view's Update adds it to the hours in debug mode)
	std::hash_map<unsigned, AvatarClass *> Unknown1394;	// +0x1394 keyed by game id (0x756820: the debug object's)
	int DockTargetID;									// +0x13AC	// NAME 3 agree qwen+sonnet; was Unknown13AC
	int Unknown13B0;									// +0x13B0
	int TractorTargetID;	int Get_Tractor_Target_ID() { return(TractorTargetID); }	// +0x13B4; the getter: read at camera_manager.cpp's 0x799E40 bit 15 lookup (its Get_Avatar / Unknown_24 vtable registers)	// (a one-member accessor, real code: lever 3, D246 2026-12-09, provisional; 0x799E40 needs it: Client->TractorTargetID read directly loses it)	// NAME 3 agree qwen+sonnet [TractorTargetID 3 agree, Get_Tractor_Target_ID 2 builder]; was Unknown13B4
	int LandTargetID;									// +0x13B8	// NAME 3 agree qwen+sonnet; was Unknown13B8
	int Unknown13BC;									// +0x13BC
	bool Unknown13C0;									// +0x13C0
	bool Unknown13C1;									// +0x13C1
	Render2DTextClass *Text;							// +0x13C4 Init: font_med10.tga's text  // NAME 2: what it holds
	RefCountPtr<Font3DInstanceClass> Font;				// +0x13C8 Init: font_med10.tga  // NAME 2: what it holds
	Unknown764FD0Class Unknown13CC;						// +0x13CC
	int Unknown14EC;									// +0x14EC
	bool Unknown14F0;									// +0x14F0
	int Unknown14F4;									// +0x14F4
};
#pragma pack(pop)

// The scripted movie view's link back to SpaceClientClass (vtable 0xB032F8, 8 bytes; 0x74BD90 makes it)
class SClientMovieCallbackClass	// NAME 1: neutral (D10)
{
public:
	SClientMovieCallbackClass(SpaceClientClass *client) { Client = client; }
	virtual SpaceClientClass *Get_Client() { return(Client); }	// +0x00 0x74BEA0  // NAME 2: what it returns
	virtual void Unknown_04(RefCountClass *object) { Client->Unknown_74C370(object); }	// +0x04 0x74BEC0: SpaceClientClass's 0x74C370  // NAME 1 [object]: neutral

	SpaceClientClass *Client;									// +0x04  // NAME 2: what it holds
};


#include "radar_system.h"	// RadarSystem (the main view's +0x80)
#include "pdaint.h"	// PDAInterface (SpaceClientClass +0x1284)

#endif
