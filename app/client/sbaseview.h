// Earth & Beyond client (reconstruction)
/*
**	sbaseview.h: sbaseview.cpp's starbase view (SpaceClientClass +0x135C) and the interfaces it holds, declared as far as
**	cpacket.cpp's handlers call them (moved out of cpacket.cpp; this header's name is provisional, NAME 1). Notes
**	at the end.
*/
#if defined(_MSC_VER)
#pragma once
#endif
#ifndef SBASEVIEW_H  // NAME 1 [sbaseview]: provisional, the view's file (sbaseview.cpp, D24)
#define SBASEVIEW_H

#include "sclient_views.h"
#include "ui_line_display.h"
#include "ref_ptr.h"
#include "vector3.h"
#include "matrix3d.h"
#include "..\shared\unknown_490900.h"
#include <list>		// the starbase interface's lists
#include <hash_map.h>	// the +0xD4 table




class LoungeNPCPacketClass;
class AvatarDescriptionClass;



class LayerClass;
class AvatarClass;
class AvatarAmbientClass;	// NAME 1: neutral (D10)

class StarbaseViewClass;
class LightClass;
class FontSys;

// The starbase tables (sbase_info.h): the starbase LOUNGE_NPC describes, its rooms, their facilities (terminals) and NPCs
class StarbaseInfoClass;
class StarbaseRoomClass;

class StarbaseNPCClass;


// ui_starbase.cpp's symbol chat menu (the starbase interface's +0x1F8; described there, interim placement D137): here
// so that StarbaseInterface can hold it as RefCountPtr<StarbaseActionInterface>
struct UIStarbaseSymbolChatOptionStruct;
class DynamicWindowClass;
class GadgetClass;
class StarbaseActionInterface : public InterfaceMemberClass  // NAME 5 thunk confirmed; was UIStarbaseUnknown1F8Class: 7 of 10 slots land, chance 5.1e-14 over 1.29M (NS 2026-12-04)
{
public:
	StarbaseActionInterface(SpaceClientClass *sclient);		// 0x644F80  // NAME 5 thunk confirmed [sclient 2]
	virtual ~StarbaseActionInterface();				// +0x00 0x6452C0 (deleting 0x645290)  // NAME 5 thunk confirmed
	virtual void Activate();							// +0x58 0x645B20 (opened at the pointer, 'fontclick.wav')  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x645C50	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual bool Process_Input(int key);					// +0x68 0x645C80 (an option chosen: kept in +0x84)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	void Create_Options();								// 0x645510 (the four options made, those the player cannot use greyed)	// NAME 3 agree qwen+sonnet; was Unknown_645510
	void Remove_Options();								// 0x645A60 (the options removed)	// NAME 3 agree qwen+sonnet; was Unknown_645A60
	void Unknown_645CC0();								// 0x645CC0 (empty; no caller)	// NAME 1 neutral: empty, no caller
	void Rebuild_Options();								// 0x645CE0 (the options rebuilt unless open; the starbase interface's 0x63B630)	// NAME 3 agree qwen+sonnet; was Unknown_645CE0
	int Take_Chosen_Option();								// 0x645DC0 (the chosen option, cleared; the starbase interface's 0x63DFE0)	// NAME 2 builder: returns the chosen option and clears it; was Unknown_645DC0
	int ChosenOption;										// +0x84 (the chosen option: 0x645C80)	// NAME 2 builder; was Unknown84
	RefCountPtr<DynamicWindowClass> Window;				// +0x88 (SYMBOL_CHAT_WINDOW)
	RefCountPtr<DynamicWindowClass> Section;			// +0x8C (SYMBOL_CHAT_SECTION)
	GadgetClass *Gadget;								// +0x90 (a DynamicWindowGadgetClass over Window)
	std::vector<UIStarbaseSymbolChatOptionStruct *> Options;	// +0x94
};



// The starbase interface's +0xD4: SGI's hash_map (libs/sgistl) from an avatar id to its starbase avatar. The
// client's table functions are the SGI table's: the three-argument constructor 0x643C20 (byte for byte
// buff_database.cpp's 0x6778A0: the next prime of the file's own prime list 0xAF82CC, the buckets' reserve
// and insert), begin 0x643DF0, find 0x643E60, find_or_insert 0x644A20 (operator[]), resize 0x644C10, clear
// 0x644AE0, the const iterator's conversion 0x6439B0; the hash is the key itself (div by the bucket count)
class UIStarbaseUnknownCCClass;
typedef std::hash_map<unsigned int, UIStarbaseUnknownCCClass *> UIStarbaseUnknownD4Map;	// NAME 1 neutral: named by the +0xD4 member it types
// What the starbase interface's +0xCC and +0x13C point to (ui_starbase.cpp's class with the destructor 0x632E50: RefCountPtrs at +0x04, +0x0C, ...)
class UIStarbaseUnknownCCClass	// NAME 1: neutral (D10)
{
public:
	UIStarbaseUnknownCCClass();	// (inline in ui_starbase.cpp: 0x634140 inlines it, 0x38 bytes)
	~UIStarbaseUnknownCCClass();	// 0x632E50
	int AvatarID;					// +0x00	// NAME 2 builder; was Unknown00
	RefCountPtr<AvatarClass> Avatar;	// +0x04 (0x63BDB0 / 0x63C080 / 0x63D2F0)  // NAME 5 assert: 0x633180's FAIL_IF '!Avatar && !AmbientAvatar'
	bool Is_Busy();			// 0x633010 (no caller: +0x18's bits 1-5, or the avatar's path not empty)	// NAME 2 builder: 0x633010 tests for the 'Busy' state; was Unknown_633010
	void Update_Chat_Bubble();			// 0x633040 (no caller: +0x20 counted down by the frame time; at 0 the name tag's text back)	// NAME 2 builder: counts the bubble's time down and restores the name; was Unknown_633040
	void Show_Chat_Bubble(const Vector3 &color);	// 0x6330E0 (no caller: the name tag '.....' in the colour for 2 seconds)	// NAME 2 builder [Show_Chat_Bubble 2, color 1]: shows '.....' for 2 seconds; was Unknown_6330E0
	void Update_Name_Text();			// 0x633180 (the name tag's and +0x10's texts: 0x6366A0, 0x63CA50)	// NAME 2 builder: refreshes the name tag's and the guild's texts; was Unknown_633180
	RefCountPtr<AvatarAmbientClass> AmbientAvatar;	// +0x08 (0x63D2F0)  // NAME 5 assert: 0x633180's FAIL_IF '!Avatar && !AmbientAvatar'
	RefCountPtr<FontSys> NameTag;	// +0x0C (the destructor removes it; 0x634140: the view's 0x6A1880 makes it a NameText_SBASE)  // NAME 2 builder: 0x633180's FAIL_IF '!NameTag'
	RefCountPtr<FontSys> GuildText;	// +0x10 (the destructor removes it; 0x634140: a GuildText_SBASE)	// NAME 2 builder; was Unknown10
	GadgetClass *Gadget;			// +0x14 (the destructor's GadgetClass::Destroy)	// NAME 2 builder; was Unknown14
	int ActionFlags;					// +0x18 (0x6437A0 hands it to 0x63CA50 again)	// NAME 2 builder; was Unknown18
	int Unknown1C;					// +0x1C	// NAME 1 neutral: only initialised
	float ChatBubbleTime;				// +0x20 (0x6425D0: 2.0 when the chat-event colour is set)	// NAME 2 builder; was Unknown20
	std::string GuildName;			// +0x24 (the destructor's inlined _Tidy of +0x28; 0x634140: the player's guild text, or the NPC's 0x636520)	// NAME 2 builder; was Unknown24
	int GuildRank;					// +0x34 (-1; 0x634140: the player's ClientObjectClass 0x6FFF50)	// NAME 2 builder; was Unknown34
};
// What the starbase interface's +0xEC list points to (8 bytes: 0x63CF30 makes them)
struct UIStarbaseUnknownECStruct	// NAME 1: neutral (D10)
{
	UIStarbaseUnknownECStruct(int id) : ID(id), Time(0) {}	// (0x63CF30 inlines it)  // NAME 1 [id]: neutral
	int ID;							// +0x00 (an avatar id: 0x63E8F0, 0x63CF30)  // NAME 1: what it holds
	float Time;						// +0x04 (0x63E770 adds the frame's seconds; past 10 the entry goes)  // NAME 1: what it holds
};

class ClientObjectClass;	// the starbase interface's +0x190 (0x6418F0 news one of type 0x29; its game id through Get_Game_ID())










// ui_starbase.cpp's starbase interface (the starbase view's +0x60), declared as far as the starbase avatar packets call it
class StarbaseInterface : public MeshInterfaceClass  // NAME 5 thunk confirmed
{
public:
	StarbaseInterface(UIViewClass *view, LayerClass *layer, int index, const char *name);	// 0x6333E0 (0x224 bytes; the starbase view's 0x69D030: itself, its +0x80 layer, the index 0..3, 0x6A2120's name)  // NAME 1 [view, layer, index, name]: what 0x69D030 passes
	void Play_NPC_Chat(const char *text);	// 0x639030 (the starbase view's 0x69C8F0 passes its +0x190's 0x64CF90)	// NAME 2 builder [Play_NPC_Chat 2, text 2]: the talk tree's NPC text, played by the avatars; was Unknown_639030
	void Change_Avatar_Room(int avatar_id, int new_room);	// 0x63CF30 (STARBASE_AVATAR_ROOM_UPDATE 160)	// NAME 2 builder [Change_Avatar_Room 2, avatar_id 1, new_room 1]: the packet's fields; was Unknown_63CF30
	void Update_Starbase_Avatar(int avatar_id, float orient, Vector3 *position, int action);	// 0x63E5C0 (STARBASE_AVATAR_UPDATE 158)	// NAME 2 builder [Update_Starbase_Avatar 2, avatar_id 1, orient 1, position 1, action 1]: the packet's fields; was Unknown_63E5C0
	void Reload_Own_Avatar();	// 0x6435E0 (ui_avatar_cust.cpp 0x54EC30, once the new look is sent)	// NAME 2 builder: once the new look is sent; was Unknown_6435E0
	virtual ~StarbaseInterface();	// +0x00 0x633B50 (deleting 0x633A90)
	virtual void One_Time(); virtual void Activate(); virtual void Deactivate(); virtual void Update_Render();	// +0x54 0x634140, +0x58 0x6366A0, +0x5C 0x636D50, +0x60 0x638390 (the client's overrides, table 0xAF836C: declared so the constructor's table doesn't emit the base's inline defaults; not rebuilt)	// NAME 5 thunk confirmed [Deactivate, One_Time, Update_Render, Activate 2]; was Unknown_5C, Unknown_54, Unknown_60
	virtual bool Process_Input(int key); virtual void Install_Control_Keys(ControlKeysManager *manager); virtual void Remove_Control_Keys(ControlKeysManager *manager);	// +0x68 0x638500, +0x70 0x637130, +0x74 0x637A90 (the keys added and removed; FAIL_IF '!manager')	// NAME 3 agree qwen+sonnet [Remove_Control_Keys 5 thunk confirmed, key 1 neutral, manager 2 builder, manager 2 builder, Install_Control_Keys 3]; was Unknown_70: was Set_Control_Keys
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x638FF0 (not rebuilt)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	virtual void Suspend();	// +0x88	// NAME 2 builder: the view's interfaces go; was Unknown88
	virtual void Resume();	// +0x8C (0x69CDE0 calls it when the view's interfaces go)	// NAME 2 builder: the interface comes back; was Unknown8C
	// +0x84 the base's InterfaceMesh (both handlers test +0x7C Active; the starbase view's 0x69C8F0 hands +0x84 to its +0x1F4's 0x441A90)

	int Room;	// +0xAC (158 moves an avatar only in this room; the constructor's index)  // NAME 2: what the handler compares with the packet's Room
	StarbaseViewClass *StarbaseView;	// +0xB0 (the starbase view: 0x640D80 reads its +0x1B4's +0x18, 0x640E90 / 0x640EC0 call its +0x70 scene)	// NAME 2 builder; was UnknownB0
	StarbaseRoomClass *RoomInfo;	// +0xB4 (0x640D80: its bytes +0x0A / +0x0B; the constructor's 0x698730 of the room's key)  // NAME 2: what it holds
	GadgetClass *ViewButton;	// +0xB8 (0x63A100 tests its +0x2C bits 2 and 4)	// NAME 2 builder; was UnknownB8
	RefCountPtr<RenderObjClass> ExtraBones;	// +0xBC (the constructor's '%sextra_%s' model, added to the mesh's model; 0x634140's wall terminals and ship_extents00)  // NAME 2 builder: 0x634140's G_ASSERT 'ExtraBones' (l.862)
	struct UnknownC0Struct { UnknownC0Struct() : A(-1), B(-1), C(-1), D(0), E(0) {} int A, B, C; UIStarbaseUnknownCCClass *D; int E; } UnknownC0;	// +0xC0 (-1, -1, -1, 0, 0: as a struct with its own constructor its stores follow the table's arguments, as the client's; five ints in the list come before them)  // NAME 1: neutral (D10)
	UIStarbaseUnknownD4Map UnknownD4;	// +0xD4 (100 buckets)  // NAME 1 neutral: the avatars by id; offset name kept (shared header)
	std::list<UIStarbaseUnknownECStruct *> LeavingAvatars;	// +0xEC (destructor 0x6439E0: plain elements; 0x63CF30 adds { id, 0 }, 0x63E770 ages them, 0x63E8F0 finds an id)	// NAME 2 builder [LeavingAvatars 2]: ids aged out and removed; was UnknownEC
	GadgetClass *FacilityGadgets[4];	// +0xF8 (0x641FA0: gadgets with a model at +0x30)	// NAME 2 builder; was UnknownF8
	RefCountPtr<RenderObjClass> FacilityModels[4];	// +0x108 (vector constructor 0x5464F0 / 0x4740B0)	// NAME 2 builder; was Unknown108
	GadgetClass *DoorGadgets[4];	// +0x118 (0x641FA0: gadgets with a model at +0x30)	// NAME 2 builder; was Unknown118
	RefCountPtr<RenderObjClass> DoorModels[4];	// +0x128	// NAME 2 builder; was Unknown128
	bool DoorOpen[4];	// +0x138	// NAME 2 builder; was Unknown138
	UIStarbaseUnknownCCClass *NPCSlots[14];	// +0x13C (the destructor deletes them)	// NAME 2 builder; was Unknown13C
	std::list<unsigned int> Unknown174;	// +0x174 (destructor 0x643A50: plain elements, another type than +0xEC's)  // NAME 1: neutral (D10): element type unknown
	GadgetClass *ExitGadget;	// +0x180 (the destructor's GadgetClass::Destroy)	// NAME 2 builder: the 'Exit Starbase' gadget; was Unknown180
	RefCountPtr<RenderObjClass> ShipModel, Unknown188;	// +0x184	// NAME 2 builder [ShipModel 2, Unknown188 1 neutral]: 0x188 is only set to NULL, no reader; was Unknown184
	bool RebuildShip;	// +0x18C (SpaceClientClass 0x74D950 sets the starbase view's +0x174's)	// NAME 2 builder; was Unknown18C
	ClientObjectClass *ShipObject;	// +0x190 (0x6418F0: a ClientObjectClass of type 0x29 for the ship model +0x184 on the 'ship' bone, its game id the dock effect's source; the destructor deletes it)	// NAME 2 builder; was Unknown190
	std::list<RefCountPtr<RenderObjClass> > AttachedModels, AnimatedModels;	// +0x194 (made with NULL: list(0), insert 0x644070; destructor 0x643AC0)	// NAME 2 builder [AttachedModels 2, AnimatedModels 2]; was Unknown194, Unknown1A0
	int ArrivalDelay;	// +0x1AC	// NAME 2 builder: frames until the arrival starts; was Unknown1AC
	bool BlackMarketOpen, IsCameraReturning, IsLeaving, IsAutoForward;	// +0x1B0	// NAME 2 builder [BlackMarketOpen 2, IsCameraReturning 2, IsLeaving 2, IsAutoForward 2]; was Unknown1B0, Unknown1B1, Unknown1B2, Unknown1B3
	float PositionSendTimer, SortTimer;	// +0x1B4 (-1, 0.5)	// NAME 2 builder [PositionSendTimer 2, SortTimer 2]; was Unknown1B4, Unknown1B8
	Matrix3D LastCameraTransform;	// +0x1BC (not set by the constructor): the camera transform 0x63E930 keeps (its translation read with fld at +0x1C8 / +0x1D8 / +0x1E8, the 12 words stored back)	// NAME 2 builder; was Unknown1BC
	Vector3 LastFreePosition;	// +0x1EC	// NAME 2 builder; was Unknown1EC
	RefCountPtr<StarbaseActionInterface> SymbolChatMenu;	// +0x1F8: the symbol chat menu 0x634140 news (0xA4 bytes, constructor 0x644F80; destructor 0x643BA0 releases it, its reference count at +0x38)	// NAME 2 builder [SymbolChatMenu 2]; was Unknown1F8
	bool AwaitingCamera, IsSuspended, Unknown1FE, Unknown1FF, IsArriving, IsDeparting;	// +0x1FC	// NAME 2 builder [AwaitingCamera 2, IsSuspended 2, Unknown1FE 1 neutral, Unknown1FF 1 neutral, IsArriving 2, IsDeparting 2]: 1FE and 1FF are only cleared and tested with the other busy flags; was Unknown1FC, Unknown1FD, Unknown200, Unknown201
	std::vector<LightClass *> Lights;	// +0x204 (0x640CC0 removes and releases them; 0x640DF0 hands a copy to the lights panel; destructor 0x643BE0)  // NAME 1: neutral
	bool MoveForwardHeld, MoveBackwardHeld, TurnLeftHeld, TurnRightHeld, TiltUpHeld, TiltDownHeld, IsMouseSteering, Unknown21B, HasLeftRoom;	// +0x214	// NAME 2 builder [MoveForwardHeld 2, MoveBackwardHeld 2, TurnLeftHeld 2, TurnRightHeld 2, TiltUpHeld 2, TiltDownHeld 2, IsMouseSteering 2, Unknown21B 1 neutral, HasLeftRoom 2]: 21B is only cleared, its reader shows no use; was Unknown214, Unknown215, Unknown216, Unknown217, Unknown218, Unknown219, Unknown21A, Unknown21C
	int TeleportEffectID;	// +0x220	// NAME 2 builder; was Unknown220
	void Move_To_Safe_Spot(); void Show_Avatar_Chat_Bubble(const char *name, const Vector3 &color);	// 0x640150 (SpaceClientClass 0x74ABC0: '/starbase reset'); 0x6425D0 (SpaceClientClass 0x750F70: the chat-event colour)	// NAME 2 builder [Move_To_Safe_Spot 2, Show_Avatar_Chat_Bubble 2, name 1, color 1]; was Unknown_640150, Unknown_6425D0
	void Recustomize_Avatar(int avatar_id, AvatarDescriptionClass *desc);	// 0x6437A0 (RECUSTOMIZE_AVATAR_UPDATE 133)	// NAME 2 builder [Recustomize_Avatar 2, avatar_id 2, desc 1]; was Unknown_6437A0
	void Set_Action_Flags(int state);	// 0x640110 (TRADE 31: 8 when a trade opens, 0 when it ends)	// NAME 2 builder [Set_Action_Flags 2, state 1]: neutral state; was Unknown_640110

	void Load_Lights();	// 0x640810 (0x6366A0: the lights rebuilt from the model's D_LIGHTnn bones, else one default light)	// NAME 2 builder; was Unknown_640810
	void Remove_Lights();	// 0x640CC0 (no caller: the lights removed from their scene, released and cleared)	// NAME 2 builder; was Unknown_640CC0
	void Get_Light_Set(int *style, int *room, int *variant); void Close_Light_Editing();	// 0x640D80 (+0xB0's +0x1B4's +0x18, Room, 1..3 from +0xB4); 0x640F10 (empty: ret); the lights panel's 0x6466F0 / 0x6467B0	// NAME 2 builder [Get_Light_Set 2, style 2, room 2, variant 2, Close_Light_Editing 2]; was Unknown_640D80, Unknown_640F10
	std::vector<LightClass *> Get_Lights();	// 0x640DF0 (a copy of the vector at +0x204: the lights panel's 0x646A00)	// NAME 2 builder; was Unknown_640DF0
	void Set_Ambient_Color(const Vector3 &color); void Set_Fill_Intensity(float fill); void Select_Light(int index); void Set_Light_Range(int index, float range);	// 0x640E90 / 0x640EC0 (+0xB0's +0x70's 0x762940 / 0x762920); 0x640EF0 / 0x640F30 (empty: ret 4 / ret 8); the lights panel's 0x646F70 / 0x6474C0 pass them	// NAME 2 builder [Set_Ambient_Color 2, color 1, Set_Fill_Intensity 2, fill 1, Select_Light 2, index 1, Set_Light_Range 2, index 1, range 1]: the last two are empty; named after the light panel's callers; was Unknown_640E90, Unknown_640EC0, Unknown_640EF0, Unknown_640F30
	void Place_Own_Avatar(const Matrix3D &transform);	// 0x63BDB0	// NAME 2 builder [Place_Own_Avatar 2, transform 1]; was Unknown_63BDB0
	void Place_Own_Avatar_At_Bone(const char *name, bool snap_camera, bool offset);	// 0x63C080	// NAME 2 builder [Place_Own_Avatar_At_Bone 2, name 1, snap_camera 2, offset 2]; was Unknown_63C080
	void Face_NPC(int index);					// 0x63D2F0	// NAME 2 builder [Face_NPC 2, index 1]; was Unknown_63D2F0
	void Send_Avatar_Change();							// 0x63E2B0	// NAME 2 builder; was Unknown_63E2B0
	void Drop_To_Floor(AvatarClass *avatar);	// 0x640F50	// NAME 2 builder [Drop_To_Floor 2, avatar 1]; was Unknown_640F50
	void Clear_Mouse_Hover();	// 0x63B5A0 (the software mouse's cursor 2 unless the chat panel is busy; the text object hidden)	// NAME 2 builder; was Unknown_63B5A0
	bool Is_Avatar_Leaving(int id);	// 0x63E8F0 (an entry of +0xEC with this id)	// NAME 2 builder [Is_Avatar_Leaving 2, id 1]; was Unknown_63E8F0
	void Remove_Ship_Object();	// 0x641AB0 (+0x190 released, as the destructor)	// NAME 2 builder; was Unknown_641AB0
	void Remove_Avatar(unsigned int id);	// 0x63D060 ('(%s) Removing avatar %s from room %d': its entry deleted and erased)	// NAME 2 builder [Remove_Avatar 2, id 1]: its log's 'Removing avatar'; was Unknown_63D060
	void Move_Avatar(int id, Matrix3D transform, int flags);	// 0x63D1F0 (0x63E5C0: a known avatar's new goal and flags)	// NAME 2 builder [Move_Avatar 2, id 1, transform 1, flags 1]; was Unknown_63D1F0
	void Send_Room_Change(int new_room, int old_room);	// 0x63E4B0 (Starbase_Room_Change sent, '(%s) Changing room from %d to %d')	// NAME 2 builder [Send_Room_Change 2, new_room 1, old_room 1]; was Unknown_63E4B0
	void Add_Avatar(int id, const Matrix3D &transform, int flags);	// 0x63CA50 ('(%s) Adding avatar %s in room %d')	// NAME 2 builder [Add_Avatar 2, id 1, transform 1, flags 1]: its log's 'Adding avatar'; was Unknown_63CA50
	void Update_Movement();	// 0x63A100 (the avatar moved by the keys and the mouse, the cursor set; 'Starbase_Default_Run')	// NAME 2 builder; was Unknown_63A100
	void Update_Leaving_Avatars();	// 0x63E770 (the +0xEC entries aged; past 10 s without a path or an effect, the avatar removed)	// NAME 2 builder; was Unknown_63E770
	void Update_Timers();	// 0x63FF80 (0x638390's frame: the distances every 0.5 s, the position resent every 0.5 s while moving)	// NAME 2 builder; was Unknown_63FF80
	void Set_Gadget_Sort_Distance(GadgetClass *gadget);	// 0x63BB10 (no caller: a gadget's distance from the avatar, 1..999, as 0x641FA0 has it inline)	// NAME 2 builder [Set_Gadget_Sort_Distance 2, gadget 1]; was Unknown_63BB10
	void Update_Gadget_Sort_Orders();	// 0x641FA0 (the gadgets' distances from the avatar, 1..999; 0x63E2B0, 0x63FF80)	// NAME 2 builder; was Unknown_641FA0
	AvatarAmbientClass *Create_Ambient_Avatar(StarbaseNPCClass *npc);	// 0x642740 (0x634140: an NPC slot's starbase avatar)	// NAME 2 builder [Create_Ambient_Avatar 2, npc 1]; was Unknown_642740
	void Update_Ship_Model(); void Start_Arrival(); void Start_Teleport_Effect(); void Create_Ship_Object(); void Keep_Distance_From_NPCs();	// 0x640360 (the hangar's ship model and its gadget, rebuilt when +0x18C is set), 0x6415B0 (the arrival: the ship on 'ship', the room's '-in' or '-tele' animation), 0x6417D0 (the teleport effect 0x30E on +0x190), 0x6418F0 (+0x190 made for the ship), 0x641C00 (the avatar kept 5 units from the NPC avatars)	// NAME 2 builder [Update_Ship_Model 2, Start_Arrival 2, Start_Teleport_Effect 2, Create_Ship_Object 2, Keep_Distance_From_NPCs 2]; was Unknown_640360, Unknown_6415B0, Unknown_6417D0, Unknown_6418F0, Unknown_641C00
	void Update_Arrival_And_Departure(); void Update_Hover(); void Update_Name_Tags(); void Update_Symbol_Chat_Choice(); void Check_Door_Exit(); void Activate_Target(int type, int index); void Position_Name_Tags(UIStarbaseUnknownCCClass *savatar); bool Is_View_Blocked(const Vector3 &from, const Vector3 &to);	// 0x638390's frame (not rebuilt); 0x63B630 (0x638500: the keys 2..0xF, 0x11..0x14 and 100.. by their first key)	// NAME 2 builder [Update_Arrival_And_Departure 2, Update_Hover 2, Update_Name_Tags 2, Update_Symbol_Chat_Choice 2, Check_Door_Exit 2, Activate_Target 2, type 1, index 1, Position_Name_Tags 2, savatar 1, Is_View_Blocked 2, from 1, to 1]; was Unknown_6390A0, Unknown_639630, Unknown_63AC60, Unknown_63DFE0, Unknown_63FCB0, Unknown_63B630, Unknown_63F490, Unknown_63F0D0
	bool Is_Group_Member(UIStarbaseUnknownCCClass *savatar);	// 0x641EB0 (the avatar's id among the five GroupInfo members)	// NAME 2 builder [Is_Group_Member 2, savatar 1]; was Unknown_641EB0
	void Update_Avatars();	// 0x63AAF0 (0x638390's frame: the avatars' per-frame update, the own avatar's step kept clear of the model)	// NAME 2 builder: the avatars' per-frame update; was Unknown_63AAF0
	void Update_Camera();	// 0x63B310 (0x638390's frame: the camera after the own avatar)	// NAME 2 builder: the camera follows the own avatar; was Unknown_63B310
	bool Is_Within_Range(RenderObjClass *a, RenderObjClass *b, float radius);	// 0x63BA70 (no caller: two objects within 3 units, 0x831E90)	// NAME 2 builder [Is_Within_Range 2, a 1, b 1, radius 1]; was Unknown_63BA70
	void Resolve_Collision(RefCountPtr<AvatarClass> &avatar);	// 0x63BC30 (0x63AAF0: the step retried 10 times against the model, else back to +0x1EC)	// NAME 2 builder [Resolve_Collision 2, avatar 1]; was Unknown_63BC30
	void Add_Object_At_Bone(RenderObjClass *obj, const char *bone);	// 0x63C4B0 (no caller: obj added to the scene on the mesh's bone)	// NAME 2 builder [Add_Object_At_Bone 2, obj 1, bone 1]; was Unknown_63C4B0
	void Update_Doors();	// 0x63C590 (0x638390's frame: the four doors +0x118 opened or closed by an avatar within 3 units, '%sbar06.%sbar06-1' and the door sounds)	// NAME 2 builder; was Unknown_63C590
	void Remove_All_Avatars();	// 0x63C890 ('(%s) Clearing avatar %s from room %d': every entry of +0xD4 deleted, the table cleared)	// NAME 2 builder: its log's 'Clearing avatar'; was Unknown_63C890
	void Face_Facility(int facility);	// 0x63DCD0 (the own avatar turned to face facility's model +0x108)	// NAME 2 builder [Face_Facility 2, facility 2]: its FAIL_IF's; was Unknown_63DCD0
	UIStarbaseUnknownCCClass *Find_Avatar(unsigned int id);	// 0x63D280 (no caller: the entry of +0xD4 with this id)	// NAME 2 builder [Find_Avatar 2, id 1]; was Unknown_63D280
	Matrix3D Clip_Camera_Transform(const Matrix3D &tm);	// 0x63E930 (0x63B310: the camera transform pulled in against the model)	// NAME 2 builder [Clip_Camera_Transform 2, tm 1]; was Unknown_63E930
	void Stop_Movement(); void Restore_Movement_Keys();	// 0x641B00 (+0x214..+0x21A, +0x1B3 cleared), 0x641B70 (refilled by the view's 0x6A2430): as 0x63BDB0 / 0x63C080 have them	// NAME 2 builder [Stop_Movement 2, Restore_Movement_Keys 2]; was Unknown_641B00, Unknown_641B70
};

// ui_ptrade.cpp's player trade interface PlayerTradeInterface (the starbase view's +0x1A4): sclient.h (the main view's +0x1E4)

class StarbaseShipCustomizeInterface;	// ui_ship_cust.h: the starbase view's +0x1A0 (RECUSTOMIZE_SHIP_START 129: 0x61F250; the client's RTTI 0xB89BB0)
class StarbaseAvatarCreationInterface;	// ui_avatar_cust.h: the starbase view's +0x19C (RECUSTOMIZE_AVATAR_START 131: 0x551C40; 0x69F8F0 case 14: 0x54B7B0, 0x3D0 bytes; the client's RTTI 0xB7AC88)
class RefineryInterface;	// ui_refinery.h: the starbase view's +0x184 (0x69F8F0 case 5: 0x5EB810, 0xB08 bytes; 'TSM03A')
class AnalyzeDismantleInterface;	// ui_analyze.h: the starbase view's +0x188 (0x69F8F0 case 6: 0x5435D0, 0x11C bytes; 'FA_TSM02A.INI')
#include "ui_web.h"	// WebInterface: the starbase view's +0x198, the web window (0x69F8F0 case 9: 0x65A020, 0xB8 bytes; 'JWEB00')
class ManufacturingInterface;	// ui_manu.h: the starbase view's +0x18C (0x69F8F0 case 7: 0x5AFA00)

// ui_jobs.cpp's job board window JobsInterface (the view's +0x194; 0x1F8 bytes): ui_jobs.h. The view below (SpaceClientClass
// +0x135C; LOUNGE_NPC 82 calls its 0x6A0FD0) holds it
#include "ui_jobs.h"










// ScriptedMovieViewerSettingsStruct (the view's +0x68): unknown_490900.h
// ui_talkt.cpp's talk tree TalkTreeInterface (the view's +0x190): sclient.h
// the view's +0x1B4: sbase_info.h's StarbaseInfoClass (0x6A2120 tests its rooms' +0x0A / +0x0B; the view's destructor 0x69B0C0 deletes it)

class LightSceneClass;	// the +0x70 scene (unknown_761c80.h)

class HAnimClass;
class AudibleSoundClass;

// one of the starbase view's six animation channels (0x14 bytes at +0xF8; 0x69F480 / 0x69F710 / 0x69F850; the
// constructor 0x69AC20 and destructor 0x69AC50 are the view's vector constructor's)
struct SBaseViewChannelStruct	// NAME 1: neutral (D10)
{
	SBaseViewChannelStruct();	// 0x69AC20
	~SBaseViewChannelStruct();	// 0x69AC50

	RefCountPtr<HAnimClass> Anim;	// +0x00 (Get_Num_Frames, Get_Frame_Rate)  // NAME 2: what it holds
	RefCountPtr<RenderObjClass> Model;	// +0x04 (its Set_Animation)  // NAME 2: what it holds
	int Mode;	// +0x08: Set_Animation's mode; set until 0x69F710 starts the animation  // NAME 2: Set_Animation's argument
	float Frame;	// +0x0C  // NAME 2: what it holds
	bool Backward;	// +0x10: played from the last frame down  // NAME 2: what it does
};
#include "..\audio\starbasesound.h"	// StarbaseSoundManagerClass: the starbase view's +0x1F4 (0x4C bytes: the view is 0x240, SClient 0x74B680)
#include "ui_talkt.h"	// TalkTreeInterface: the starbase view's +0x190 (0x69F8F0); its RefCountPtr<AudibleSoundClass> after the channels' RefCountPtr<HAnimClass> (0x6A25B0, 0x6A25E0)









class StarbaseViewClass : public UIClientViewClass  // NAME 5 thunk confirmed
{
public:
	StarbaseViewClass(ClientTaskClass *task, int arg);	// 0x69AD30 (table 0xAFD2FC; SpaceClientClass 0x74B680 passes its +0x1384 task and +0x1324)  // NAME 1 [task, arg]: what the base / +0x1F4 get
	virtual ~StarbaseViewClass();	// +0x00 0x69B0C0 (deleting 0x69B090)
	virtual void Init();	// +0x04 0x69B5E0 (Init: the scenes, cameras, layers, text object, interfaces and lights)  // NAME 5 thunk confirmed
	virtual int Render(bool on);	// +0x0C 0x69C5E0 (not rebuilt: the render, WW3D::Begin_Render with on)  // NAME 5 thunk confirmed [on 1]
	virtual void Shutdown();	// +0x10 0x69C0D0 (not rebuilt)  // NAME 5 thunk confirmed
	virtual void Process();	// +0x14 0x69C8F0 (not rebuilt: the frame, the base's 0x6B4860 first)  // NAME 5 thunk confirmed
	virtual StarbaseViewClass *Unknown_30() { return(this); }	// +0x30 0x69B050 (out of line after the constructor)  // NAME 1 neutral: returns this (what the slot is for is not shown)
	virtual SimpleSceneClass *Unknown_5C();	// +0x5C 0x69B070 (the view's own slot: the +0x70 scene)  // NAME 1 neutral: the views' +0x5C slot (the scene they render), placeholder shared by the hierarchy (charview, mv3dview, sclient, scriptedmovie); Get_Scene / Peek_Scene miss the thunk order
	virtual void On_Focus(bool arg);	// +0x18 0x69C5A0 (its byte: set, +0x54 = 0 and +0x58 = +0x50; else 0x69D030(-1))  // NAME 5 thunk confirmed [arg 1] ; was Unknown_18
	void Set_Room(int index);	// 0x69D030: starbase interface index (0..3: +0x174 / +0x178 / +0x180 / +0x17C) made once and activated as Starbase; -1 none	// NAME 2 builder [Set_Room 2, index 1]; was Unknown_69D030
	std::string Get_Room_Model_Name(int index);	// 0x6A2120: the name 0x69D030 hands the starbase interface (a tsd / bar model name, '3' or '2' added when that model exists)	// NAME 2 builder [Get_Room_Model_Name 2, index 1]; was Unknown_6A2120
	void Update_Camera_Move();	// 0x69ED80: the +0x6C camera moved from +0x84 towards +0xB4 (0x69C5E0 calls it when +0x1C4 is 0)	// NAME 2 builder: the camera towards its goal; was Unknown_69ED80
	static unsigned Fast_Allocated_Size(class FastAllocatorGeneral *allocator);	// inlined in 0x6A1180 (frameint.cpp's 0x53F200)  // NAME 2: as FastAllocatorGeneral::Get_Fast_Allocated_Size
	static unsigned Fast_Allocation_Count(class FastAllocatorGeneral *allocator);	// inlined in 0x6A1180 (frameint.cpp's 0x53F250)  // NAME 2: as FastAllocatorGeneral::Get_Fast_Allocation_Count
	void Render_Debug_Text();	// 0x6A1180: the frame rate and the client's debug pages, its text rendered (0x69C5E0 calls it before End_Render)	// NAME 2 builder: the debug pages; was Unknown_6A1180
	void Check_Group_Invite();	// 0x6A1B80: the GROUP_INVITE box's answer sent (0x69C8F0 calls it every frame; as ui_group.cpp's 0x597650)	// NAME 2 builder: the GROUP_INVITE answer; was Unknown_6A1B80
	void Play_Music(const char *name);	// 0x6A1000: the sound +0x1C0, looped	// NAME 5 thunk probable [name 1]; was Unknown_6A1000
	void Stop_Music();	// 0x6A1130: the sound +0x1C0 stopped	// NAME 5 thunk probable; was Unknown_6A1130
	void Reset_Sounds();	// 0x6A2480 (FAIL_IF 'Client == NULL', l.1667)	// NAME 2 builder; was Unknown_6A2480
	void Load_Starbase_Info(LoungeNPCPacketClass *packet);	// 0x6A0FD0 (LOUNGE_NPC 82)	// NAME 2 builder [Load_Starbase_Info 2, packet 1]; was Unknown_6A0FD0
	RefCountPtr<JobsInterface> Get_Jobs() { return(Jobs); }	// 0x73A300 (out of line after JOB_LIST 147, the first caller)  // NAME 2: what it returns
	RefCountPtr<MeshInterfaceClass> Get_Starbase() { return(Starbase); }	// 0x54EDA0 (out of line in another object)  // NAME 2: what it returns
	bool Is_Interface_Active();	// 0x69CBE0: the interface +0x64 active (false while +0x1B0 is set)	// NAME 2 builder; was Unknown_69CBE0
	bool Is_Window_Active();	// 0x69CC10: any of the interfaces +0x184..+0x1A0 active (not +0x190)	// NAME 2 builder; was Unknown_69CC10
	bool Is_Any_Interface_Active();	// 0x69CCD0: any of the view's interfaces +0x184..+0x1A4 active (+0x190: or its +0x160 set)	// NAME 2 builder; was Unknown_69CCD0
	void Close_Interfaces();	// 0x69CDE0: +0x1B0 cleared; with an interface at +0x64, it and +0x184..+0x1A0 released	// NAME 2 builder; was Unknown_69CDE0
	void Remove_View_Object(int type);	// 0x69D930: ViewRObjs[type] out of its scene and released	// NAME 2 builder [Remove_View_Object 2, type 1]; was Unknown_69D930
	void Load_View_Object(int type, const char *name);	// 0x69D9D0 (G_ASSERT 'ViewRObjs[type]', l.738): the asset manager's name into ViewRObjs[type]	// NAME 2 builder [Load_View_Object 2, type 1, name 1]; was Unknown_69D9D0
	void Release_View_Object(int type);	// 0x69DB50: ViewRObjs[type] released	// NAME 2 builder [Release_View_Object 2, type 1]; was Unknown_69DB50
	void Set_View_Object(int type, const RefCountPtr<RenderObjClass> &obj);	// 0x69DBA0: obj as ViewRObjs[type]	// NAME 2 builder [Set_View_Object 2, type 1, obj 1]; was Unknown_69DBA0
	void Show_Backdrop();	// 0x69DC40: 'FE_COMP1' as ViewRObjs[2]	// NAME 2 builder; was Unknown_69DC40
	void Hide_Backdrop();	// 0x69DC60: ViewRObjs[2] away	// NAME 2 builder; was Unknown_69DC60
	void Place_Avatar_At_Bone(RefCountPtr<AvatarClass> avatar, const char *bone, bool offset);	// 0x69DC80: the avatar (ui_starbase 0x63C080 passes it) at ViewRObjs[1]'s bone, kept in its +0x330; offset: its own turn at the bone's position plus +0x1E0	// NAME 2 builder [Place_Avatar_At_Bone 2, avatar 1, bone 1, offset 1]; was Unknown_69DC80
	void Place_Avatar(RefCountPtr<AvatarClass> avatar, const Matrix3D &tm, bool offset);	// 0x69DFC0: as 0x69DC80 at tm (ui_starbase 0x63BDB0)	// NAME 2 builder [Place_Avatar 2, avatar 1, tm 1, offset 1]; was Unknown_69DFC0
	void Request_Close();	// 0x69F440: +0x1B0 set	// NAME 2 builder; was Unknown_69F440
	void Request_Room(int room);	// 0x69F460	// NAME 2 builder [Request_Room 2, room 2]; was Unknown_69F460
	void Stop_Channel(int index);	// 0x69F480: channel index stopped and released	// NAME 2 builder [Stop_Channel 2, index 1]; was Unknown_69F480
	void Start_Animation(const RefCountPtr<RenderObjClass> &model, const char *name, int index, bool once, bool backward);	// 0x69F540: channel index started: name's animation on model (the mode 1 or 2; backward from the last frame)	// NAME 2 builder [Start_Animation 2, model 1, name 1, index 1, once 1, backward 1]; was Unknown_69F540
	void Update_Mouse_Text();	// 0x6A0EC0: the text object +0x1B8 follows the pointer (inlined in 0x69C5E0)	// NAME 2 builder; was Unknown_6A0EC0
	void Set_Camera_To_Bone(const char *bone);	// 0x69E260: with ViewRObjs[1], +0x84 = its bone transform turned -90 degrees about y and z, the +0x6C camera's	// NAME 2 builder [Set_Camera_To_Bone 2, bone 1]; was Unknown_69E260
	void Set_Camera_Transform(Matrix3D tm);	// 0x69E510: with ViewRObjs[1], +0x84 = tm turned -90 degrees about y and z, the +0x6C camera's transform; +0xE8 / +0x1BC cleared	// NAME 2 builder [Set_Camera_Transform 2, tm 1]; was Unknown_69E510
	void Load_Room_Sounds(int room, RenderObjClass *model, const char *name);	// 0x6A24C0 (0x634140: the room, the mesh's model and its name; +0x1F4's 0x441DD0 and 0x4420E0)	// NAME 2 builder [Load_Room_Sounds 2, room 1, model 1, name 1]; was Unknown_6A24C0
	void Load_Model_Sounds(int room, RenderObjClass *robj, const char *name);	// 0x6A2500 (0x634140: each '%s_%dmd' model, NULL at the end; 0x4420E0)	// NAME 2 builder [Load_Model_Sounds 2, room 1, robj 1, name 1]; was Unknown_6A2500
	void Create_Text(RefCountPtr<FontSys> &text, int kind);	// 0x6A1880: text made (kind 0 NameText_SBASE, 1 / 2 NPCText_SBASE, 3 GuildText_SBASE) and added to the +0x1C scene	// NAME 2 builder [Create_Text 2, text 1, kind 1]; was Unknown_6A1880
	void Move_Camera_To_Bone(const char *bone, int seconds, bool keep, float lift);	// 0x69E6E0: with ViewRObjs[1], the move target +0xB4 = the bone transform turned as 0x69E260 (keep: +0x84 with only its position), lift added to its z, over seconds from now (ui_starbase 0x638500 / 0x63B630)	// NAME 2 builder [Move_Camera_To_Bone 2, bone 1, seconds 1, keep 1, lift 1]; was Unknown_69E6E0
	void Rotate_Camera(int mode, float speed);	// 0x69EF00: the +0x6C camera turned by the frame time * speed * 3 (mode 0 / 1 about y either way, 2 / 3 its pitch +0x1BC up / down, clamped to 0.25), kept as +0x84	// NAME 2 builder [Rotate_Camera 2, mode 1, speed 1]; was Unknown_69EF00
	void Move_Camera(Matrix3D tm, int seconds, bool restart);	// 0x69EB20: with ViewRObjs[1], the move target +0xB4 = tm turned as 0x69E510, over seconds (+0xE4); restart: +0xE8 = 0, +0x1C4 = 3	// NAME 2 builder [Move_Camera 2, tm 1, seconds 1, restart 1]; was Unknown_69EB20
	void Update_Animations();	// 0x69F710: every channel one frame on	// NAME 2 builder; was Unknown_69F710
	bool Is_Animation_Done(int index);	// 0x69F850: channel index at its end	// NAME 2 builder [Is_Animation_Done 2, index 1]; was Unknown_69F850
	void Open_Interface(int type, int arg);	// 0x69F8F0: interface type (5..14) made once and shown as +0x64 (11: the talk tree, SpaceClientClass's too, and STARBASE_REQUEST action 4 with arg)	// NAME 2 builder [Open_Interface 2, type 1, arg 1]; was Unknown_69F8F0
	void Remove_Scene_Lights();	// 0x6A0540: +0x68's object, +0x1CC and +0x1D0 out of their scenes	// NAME 2 builder; was Unknown_6A0540
	void Load_Scene_Lights(const char *name);	// 0x6A0590: the lights loader (FAIL_IF '!RKey.Peek()' / '!RCamera.Peek()', l.1261 / 1262): the ambient light and the RKEY / RCAMERA lights of the INI name	// NAME 2 builder [Load_Scene_Lights 2, name 1]; was Unknown_6A0590
	void Update_Camera_Light();	// 0x6A1C90: RCamera turned along the +0x6C camera's view plus the offset +0x1D4 (the lights loader's RKey math)	// NAME 2 builder; was Unknown_6A1C90
	void Remove_Mouse_Text();	// 0x6A0E00: the text object +0x1B8 away	// NAME 2 builder; was Unknown_6A0E00
	void Hide_Mouse_Text();	// 0x6A0E50: the text object hidden	// NAME 2 builder; was Unknown_6A0E50
	void Set_Mouse_Text(const char *text);	// 0x6A0E80: the text object's text, shown	// NAME 5 thunk probable [text 1]; was Unknown_6A0E80
	void Set_Fog(const Vector3 &color, float start, float end);	// 0x6A20C0: the +0x70 scene's fog on	// NAME 2 builder [Set_Fog 2, color 2, start 2, end 2]: SceneClass's Set_Fog_Color / Set_Fog_Range; was Unknown_6A20C0
	void Clear_Fog();	// 0x6A2100: the +0x70 scene's fog off	// NAME 2 builder; was Unknown_6A2100
	void Save_Movement_Keys(bool forward, bool backward, bool left, bool right, bool auto_forward);	// 0x6A23E0: +0x1EC..+0x1F0	// NAME 2 builder [Save_Movement_Keys 2, forward 2, backward 2, left 2, right 2, auto_forward 2]; was Unknown_6A23E0
	void Get_Saved_Movement_Keys(bool *forward, bool *backward, bool *left, bool *right, bool *auto_forward);	// 0x6A2430: +0x1EC..+0x1F0 back	// NAME 2 builder [Get_Saved_Movement_Keys 2, forward 2, backward 2, left 2, right 2, auto_forward 2]; was Unknown_6A2430

	int CurrentRoom;	// +0x50 (0x69F460 copies it to +0x58; -1 from the constructor)	// NAME 2 builder; was Unknown50
	int NextRoom;	// +0x54 (0x69F460's argument)	// NAME 2 builder; was Unknown54
	int LastRoom;	// +0x58	// NAME 2 builder; was Unknown58
	int CurrentInterfaceType;	// +0x5C	// NAME 2 builder; was Unknown5C
	RefCountPtr<MeshInterfaceClass> Starbase;	// +0x60 ui_starbase.cpp's interface (+0x64's ~RefCountPtr 0x6A2650, not +0x174's 0x6A2720)  // NAME 2 [Starbase]: what it holds
	RefCountPtr<MeshInterfaceClass> CurrentInterface;	// +0x64 (0x69CDE0: its slot +0x7C with NULL, 0, then released; ~RefCountPtr 0x6A2650, as Starbase's)	// NAME 2 builder; was Unknown64
	ScriptedMovieViewerSettingsStruct *LightSettings;	// +0x68 (0x6A0540 removes its +0x00's render object; the destructor leaves it)	// NAME 2 builder; was Unknown68
	RefCountPtr<CameraClass> RoomCamera;	// +0x6C (+0x70's camera: 0x69C5E0)	// NAME 2 builder; was Unknown6C
	RefCountPtr<LightSceneClass> RoomScene;	// +0x70 (ViewRObjs[1]'s scene; 0x6A20C0 / 0x6A2100: its fog)	// NAME 2 builder; was Unknown70
	RefCountPtr<CameraClass> BackdropCamera;	// +0x74 (+0x78's camera: 0x69C5E0)	// NAME 2 builder; was Unknown74
	RefCountPtr<SimpleSceneClass> BackdropScene;	// +0x78 (ViewRObjs[2]'s scene)	// NAME 2 builder; was Unknown78
	LayerClass *InterfaceLayer;	// +0x7C (0x69B5E0: a layer of the base's +0x1C scene and +0x20 camera; 0x69C0D0 deletes it)	// NAME 2 builder; was Unknown7C
	LayerClass &Get_Room_Layer() { return(*RoomLayer); }	// (inline: ui_starbase.cpp's 0x634140 NPC buttons and 0x63CA50's button take the layer through it)	// NAME 2 builder: the member it returns; was Get_Unknown80
	LayerClass *RoomLayer;	// +0x80 (0x69B5E0: a layer of +0x70 and +0x6C; 0x69C0D0 deletes it)	// NAME 2 builder; was Unknown80
	Matrix3D CameraStart;	// +0x84 (identity from the constructor)	// NAME 2 builder; was Unknown84
	Matrix3D CameraGoal;	// +0xB4 (identity from the constructor)	// NAME 2 builder; was UnknownB4
	float CameraMoveDuration;	// +0xE4: the +0x84 -> +0xB4 move's length in seconds (0x69ED80; 0 when none)	// NAME 2 builder; was UnknownE4
	float CameraMoveTime;	// +0xE8: its time so far (0x69ED80)	// NAME 2 builder; was UnknownE8
	RefCountPtr<RenderObjClass> ViewRObjs[3];	// +0xEC: by type, in the scenes +0x1C / +0x70 / +0x78 (0x69D930)  // NAME 2 builder: the assert's 'ViewRObjs[type]'
	SBaseViewChannelStruct Channels[6];	// +0xF8  // NAME 2: what it holds
	bool LeaveRequested;	// +0x170 (0x69C8F0: set, 0x69D030(-1) and cleared)	// NAME 2 builder; was Unknown170
	RefCountPtr<StarbaseInterface> HangarUI;	// +0x174	// NAME 2 builder; was Unknown174
	RefCountPtr<StarbaseInterface> MainDeckUI, LoungeUI, BazaarUI;	// +0x178 (0x69C8F0 picks +0x174..+0x180 by +0x50)	// NAME 2 builder [MainDeckUI 2, LoungeUI 2, BazaarUI 2]: the rooms by index; was Unknown178, Unknown17C, Unknown180
	RefCountPtr<RefineryInterface> Refinery; RefCountPtr<AnalyzeDismantleInterface> Analyze; RefCountPtr<ManufacturingInterface> Manufacturing;	// +0x184 (0x69CDE0 releases them; 0x69F8F0 makes them)  // NAME 2 builder [Refinery, Analyze, Manufacturing]: the refinery, analyze and manufacturing windows (their types, 0x69F8F0 cases 5 / 6 / 7); was Unknown184, Unknown188, Unknown18C
	RefCountPtr<TalkTreeInterface> TalkTree;	// +0x190 (0x69F8F0, case 11: 0x64B6E0 with the client and 1)	// NAME 2 builder; was Unknown190
	RefCountPtr<JobsInterface> Jobs; RefCountPtr<WebInterface> WebUI; RefCountPtr<StarbaseAvatarCreationInterface> AvatarUI; RefCountPtr<StarbaseShipCustomizeInterface> ShipUI;	// +0x194	// NAME 2 builder [Jobs 2, WebUI 2, AvatarUI 2, ShipUI 2]; was Unknown198
	RefCountPtr<PlayerTradeInterface> PTrade;	// +0x1A4 (TRADE 31 in a starbase)  // NAME 2 builder: its class's file (ui_ptrade.cpp)
	RefCountPtr<GroupInterface> GroupUI;	// +0x1A8 ui_group.cpp's interface (0x69C8F0: its slots +0x58 / +0x5C and 0x596770)	// NAME 2 builder; was Unknown1A8
	RefCountPtr<BuffInterface> BuffUI;	// +0x1AC (0x69B5E0: the main view's +0x1D4 class, 0x5608D0)	// NAME 2 builder; was Unknown1AC
	bool IsCloseRequested;	// +0x1B0 (0x69F440 sets it, 0x69CDE0 clears it)	// NAME 2 builder; was Unknown1B0
	StarbaseInfoClass *Info;	// +0x1B4 (LOUNGE_NPC 82: StarbaseInfoClass::Create_From_Packet of the packet; the destructor deletes it)  // NAME 2: what it holds
	RefCountPtr<FontSys> MouseText;	// +0x1B8: a text object (0x6A0E80 changes its text)	// NAME 2 builder; was Unknown1B8
	float CameraPitch;	// +0x1BC: the +0x6C camera's pitch about x (0x69EF00: -0.25 .. 0.25)	// NAME 2 builder; was Unknown1BC
	RefCountPtr<AudibleSoundClass> Music;	// +0x1C0: a 2-D sound (0x6A1000 plays it looped, 0x6A1130 stops it)	// NAME 2 builder; was Unknown1C0
	int CameraMoveDelay;	// +0x1C4 (0x69C5E0 counts it down)	// NAME 2 builder; was Unknown1C4
	float FrameRate;	// +0x1C8 (nine tenths the last, one tenth this frame's: 0x6A1180)  // NAME 2: 'Frame Rate = %4.0f' (as frameint.cpp's)
	RefCountPtr<LightClass> RKey;	// +0x1CC a light (0x69B5E0; 0x6A0540 removes it)  // NAME 5 assert: sbaseview.cpp l.1261
	RefCountPtr<LightClass> RCamera;	// +0x1D0 a light (0x69B5E0; 0x6A0540 removes it)  // NAME 5 assert: sbaseview.cpp l.1262
	Vector3 CameraLightOffset;	// +0x1D4 (six zero dwords: as two Vectors the constructor stores them before the +0x1F4 call, as the client)	// NAME 2 builder; was Unknown1D4
	Vector3 AvatarOffset;	// +0x1E0	// NAME 2 builder; was Unknown1E0
	bool SavedMoveForward; bool SavedMoveBackward; bool SavedTurnLeft; bool SavedTurnRight; bool SavedAutoForward;	// +0x1EC..+0x1F0 (0x6A23E0 / 0x6A2430)	// NAME 2 builder [SavedMoveForward 2, SavedMoveBackward 2, SavedTurnLeft 2, SavedTurnRight 2, SavedAutoForward 2]; was Unknown1EC, Unknown1ED, Unknown1EE, Unknown1EF, Unknown1F0
	StarbaseSoundManagerClass StarbaseSound;	// +0x1F4: the rooms' ambient sounds (0x6A2480 resets it)  // NAME 2: what it holds
};

/*
**	Reconstruction notes (sbaseview.h)
**
**	The classes were declared in cpacket.cpp (CP1 moved them here for sclient.cpp's 0x74D950, P-SC1-1). The view's
**	layout is known at +0x60 (the starbase interface, handed out by the inline Get_Starbase, out of line at
**	0x54EDA0), +0x194 (the jobs interface, Get_Jobs out of line at 0x73A300), +0x19C and +0x1A0 (the recustomize
**	interfaces); the rest is padding up to what the handlers read.
*/
#endif // SBASEVIEW_H
