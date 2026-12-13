// Earth & Beyond client (reconstruction)
/*
**	Original location: e:\build\beta\G\app\client\cpacket.cpp (its asserts' __FILE__; client 0x7333B0-0x73F680)
**	The packets' handlers on the client side: VirtualPacketClass slot +0x08, Process_Packet(SpaceClientClass *). Notes at the end.
*/
#include <windows.h>
#include "shared\duration.h"
#include "sclient.h"
#include "eff_o.h"	// after sclient.h: co.h's vector<ColorizationRegionStruct> is completed before lego_identifier.h's vector<std::string> (operator= 0x73F770 before the copy constructor 0x73F950)
#include "fontmanager.h"	// FontSys: ui_line_display.h's text objects
#include "co_data.h"
#include "co_subtypes.h"
#include "..\packets\pk_player_object_relationship.h"
#include "..\packets\pk_sub_parts.h"
#include "..\packets\pkclickindicator.h"
#include "..\packets\pkclientavatar.h"
#include "..\packets\pkclientship.h"
#include "..\packets\pkconfirmedaction.h"
#include "..\packets\pkcreateattachment.h"
#include "..\packets\pkdialog.h"
#include "..\packets\pkgalaxymap.h"
#include "..\packets\pkgroup.h"
#include "..\packets\pkguildranknamesrequestclient.h"
#include "..\packets\pkhullupgrade.h"
#include "..\packets\pkincapacitancerequest.h"
#include "..\packets\pkinitrenderstate.h"
#include "..\packets\pkjoblist.h"
#include "..\shared\auth_product.h"
#include "..\packets\pk_classes.h"
#include "..\packets\pkmessageline.h"
#include "..\packets\pkloothulkpermission.h"
#include "..\packets\pkloungenpc.h"
#include "..\packets\pkmanufactureitemcatagorypacket.h"
#include "..\packets\pkmessagestring.h"
#include "..\packets\pkmessagetime.h"
#include "..\packets\pkmodechange.h"
#include "..\packets\pknavdelete.h"
#include "..\packets\pknotelist.h"
#include "..\packets\pkopeninterface.h"
#include "..\packets\pknamedecal.h"
#include "..\packets\pkpointeffect.h"
#include "..\packets\pkreferralpointsavailable.h"
#include "..\packets\pkremove.h"
#include "..\packets\pkserverhandoff.h"
#include "..\packets\pkserverparameters.h"
#include "..\packets\pksetclienttype.h"
#include "..\packets\pkrequesttarget.h"
#include "..\packets\pksetzband.h"
#include "..\packets\pksoundcommand.h"
#include "..\packets\pkunknown_877640.h"
#include "..\packets\pkspline.h"
#include "..\packets\pkstarbasetow.h"
#include "..\packets\pktalktreeaction.h"
#include "..\packets\pktriggeremote.h"
#include "..\packets\pkverbrequest.h"
#include "..\packets\pkwarpindex.h"
#include "..\packets\pkrequesttime.h"
#include "wwmath.h"
#include "shared/auxdata/aux_roots_player.h"
#include "shared/auxdata/linearbu.h"
#include "..\shared\spln_db.h"
#include "wwprofile.h"
#include "rendobj.h"
#include "light.h"
#include "nullrobj.h"
#include "influence.h"
#include "postate.h"
#include "..\packets\pkcreate.h"
#include "..\shared\g_assert.h"
#include <stdio.h>
#include <time.h>
#include <string>
#include <vector>
static std::string Unknown_BE7D58("critical_hit_1.wav");	// 0xBE7D58 (initialiser 0x733280, atexit 0x733340): ui_cpit.cpp's EMP sound text, nothing here reads it  // NAME 1: neutral (D10). rs_track.cpp's render object (Class_ID 0x10001): the render states the packets switch
#include "..\shared\rs_track.h"
#define RSTRACK_CLASSID	0x10001	// NAME 2: the class id the handlers test
#include "verbmanager.h"
#include "ui_line_display.h"
#include "avatar.h"
#include "..\packets\pklogoff.h"
static float Unknown_B95308 = 0.01f;	// 0xB95308: no code reads it (.data after the emote tables, no other copy in the client)  // NAME 1: neutral (D10)  // placement provisional (D137): a file static after the tables, no header of cpacket's alone
static float Unknown_B9530C = 0.01f;	// 0xB9530C: no code reads it  // NAME 1: neutral (D10)


#include "sound_manager.h"	// SoundManagerClass (the global 0xBE82A4): the sound packets' 0x75AE30 / 0x75B0D0 / 0x75B170 / 0x75B2B0










// the per-object records of navigation_data.cpp, the gutter data and the emote data (co_data.h's
// Get_Navigation_Data, Get_Gutter_Data, Get_Emote_Data); the gutter data's declared as far as the handlers call it
#include "navigation_data.h"




#include "gutter_data.h"	// GutterDataClass (Set_Click_Indicator 0x7B6040)




#include "emote_data.h"





#include "shiputils.h"	// shiputils.cpp's helpers (cdecl): Unknown_80E8C0 (DECAL 16), Unknown_80EFF0 (COLORIZATION 17), Update_Name_Decal (NAME_DECAL 178)





// co.h's +0xC8 Colorization: the object's colorization regions, which COLORIZATION 17 assigns
// (0x73F770, their vector's operator=)


// eff_o.cpp's effects, their factory (cdecl) and the ends the packets fill: eff_o.h, included first

#include "..\packets\pkstart.h"
#include "..\packets\pkgadget.h"

// 0x7333B0
bool LogoffConfirmationPacketClass::Process_Packet(void *instance)  // NAME 5 thunk confirmed [instance 2]: packet handler
{
	WWPROFILE("LogoffConfirmationPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;  // NAME 2 builder: client cast
	sclient->Unknown_743290();
	return(true);
}

// 0x733440 (placed here, out of address order, so that no assert line moves)
bool StartPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("StartPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	sclient->PlayerID = Get_Player_ID();
	sclient->Unknown_745160();
	sclient->LoadingView->Stop_Loading();
	sclient->Send_Packet(&RequestTimePacketClass());
	sclient->Send_Packet(&StartAckPacketClass(PlayerID));
	return(true);
}

#include "..\packets\pkstarbase_avatar_change.h"
#include "..\packets\pkrecustomize.h"
#include "sbaseview.h"		// the starbase view and the interfaces it holds (moved out of this file)
#include "ui_ship_cust.h"	// its +0x1A0, StarbaseShipCustomizeInterface
#include "ui_avatar_cust.h"	// its +0x19C, StarbaseAvatarCreationInterface


#include "..\shared\message.h"	// Message_Error 0x4BC260 (g_assert.h's reporter)
// SpaceClientClass +0x12C4's elements: the player-variable aux data roots (an UnknownSendRootClass, 0xADC bytes, made
// in 0x7518A0), declared as far as PLAYER_VAR_AUX_DATA 28 calls them
class SClientUnknown12C4Class : public UnknownSendRootClass  // NAME 1 neutral: D10
{
};
inline void Unknown_Set_Colorization(ClientObjectClass *object, const std::vector<ColorizationRegionStruct> &regions) { object->Colorization = regions; }  // NAME 1 [Unknown_Set_Colorization, object, regions]: sets colorization	// device (D302): inline-helper, holds 0x735ED0 0x73F770 (DV2 2026-12-09: the assignment in place inlines vector operator= 0x73F770, which the client calls out of line: 0x735ED0 res 143; one site, so no shape evidence; lever: a real ClientObjectClass setter if the client shows one)










// (the debug object named: the client loads its model straight into ecx)
// 0x733590
bool ClientAvatarPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ClientAvatarPacketClass::Process_Packet()");
	ClientClass *client = (ClientClass *)instance;
	client->Set_Avatar_ID(AvatarID);
	ClientObjectClass *object = client->Get_Avatar(); object->RenderObject->Set_LOD_Bias(1000000000.0f);
	return(true);
}

// 0x733660
bool ClientShipPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ClientShipPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	sclient->Set_Ship_ID(ShipID);
	return(true);
}

// 0x733700
bool CreatePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("CreatePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *obj;
	switch (Type) {
		case 24:
			obj = new ClientSurfaceObjectClass(sclient, Type, GameID);
			break;
		case 28:
			obj = new ClientTurretClass(sclient, GameID);
			break;
		default:
			obj = new ClientObjectClass(sclient, Type, GameID);
			break;
	}
	G_ASSERT(obj);

	// The object's model: a light for type 8, otherwise the base asset's model (co.cpp's 0x6F5140,
	// at the packet's scale and HSV shift). The packet's Type is CREATE's object type: 24 and 28
	// have their own classes, 10 also gets an influence record and an empty model (below), 2 a
	// low LOD bias.

	RenderObjClass *robj;
	if (Type != 8) {
		robj = ClientObjectClass::Unknown_6F5140(BaseAsset, sclient, Scale, HSV);
	} else {
		robj = new LightClass(LightClass::POINT);
	}
	G_ASSERT(robj);
	if (Type == 2) {
		robj->Set_LOD_Bias(0.1f);
	}
	obj->Set_Render_Object(robj, BaseAsset, Scale);
	obj->Unknown_04(BaseAsset);
	sclient->Add_Object(obj);
	if (Type == 10) {
		NebulaInfluenceClass *nebula = new NebulaInfluenceClass(sclient, --sclient->LocalIDCounter, robj);
		nebula->Unknown_10(GameID);
		sclient->Add_Unknown86C(nebula);
		RenderObjClass *null_obj = new Null3DObjClass("NULL");
		obj->Set_Render_Object(null_obj, -1, 1.0f);
		null_obj->Release_Ref();
	}
	robj->Release_Ref();
	return(true);
}





















// ui_talkt.cpp's talk tree interface TalkTreeInterface (SpaceClientClass +0x1298, the talk tree packets call its
// Unknown_90 / Unknown_64D230): sclient.h (the starbase view's +0x190 is one too). ui_talkt_space.cpp's
// derives from it.
//
//
//
//
//
//
//
#include "ui_talkt_space.h"	// SpaceTalkTreeInterface (ui_talkt_space.cpp's `: TalkTreeInterface`, 0x64F310)



#include "galaxy_map_client.h"	// GalaxyMapClient (SpaceClientClass +0x12A0): GALAXY_MAP 151's handlers












// co_player_relationship.cpp's handlers of the relationship packets (cdecl)
#include "co_player_relationship.h"	// co_player_relationship.cpp's handlers (cdecl): Unknown_70CC40 (137), Unknown_70CC90 (138), Unknown_70CD50 (139)
#include "..\audio\soundlib.h"
#include "camera_manager.h"
#include "..\audio\musicmanager.h"	// MusicManagerClass (SClient's MusicManager)
#include "ui_playeropt.h"
#include "ui_friends.h"
#include "ui_radio_list.h"
#include "ui_radio_admin.h"
#include "ui_guild.h"	// GuildInterface, the guild window (the chat panel's +0xE0): CLIENT_CHAT_EVENT 165 calls 0x81BF40 on 'guild'
#include "ui_group.h"		// UIGroupClass (CLIENT_CHAT_EVENT 165)
#include "..\packets\pkfindmember.h"
#include "..\packets\pkmessagechatstream.h"
#include "..\packets\pktrade.h"
#include "ui_groupopt.h"	// GroupOptionsInterface (ui_chat_panel.cpp's 0x569A00 opens it for 'Find / Leave'); ui_groupfind.h's FindMembersInterface (its 0x59A400 while it is active)

// 0x733A50
bool SubPartsPacket::Process_Packet(void *instance)
{
	WWPROFILE("SubPartsPacket::Process_Packet(void * instance)");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *object = sclient->Find_Object(GameID);
	if (object) {
		object->Unknown_6FEF70(this);
	}
	return(true);
}

// 0x733B10
bool AvatarDescPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("AvatarDescPacketClass::Process_Packet()");
	((ClientClass *)instance)->As_Space_Client()->Unknown_74C3B0(GameID, Desc);
	return(true);
}

// 0x733BB0
bool CreateAttachmentPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("CreateAttachmentPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *parent = sclient->Find_Object(Parent_ID);
	ClientObjectClass *child = sclient->Find_Object(Child_ID);
	if (parent && child) {
		parent->Attach_Child(child, Unknown18, 0);
	}
	return(true);
}

// 0x733C80
bool ConstantPositionalUpdatePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ConstantPositionalUpdatePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *object = sclient->Find_Object(GameID);
	if (object) {
		if (!object->PositionalState) {
			object->PositionalState = new ConstantPositionalStateClass(this);
		} else if (object->PositionalState->Get_Type() != PositionalStateClass::CONSTANT) {
			delete object->PositionalState;
			object->PositionalState = new ConstantPositionalStateClass(this);
		} else {
			ConstantPositionalStateClass *state = (ConstantPositionalStateClass *)object->PositionalState;
			state->Update(this);
		}
		object->Unknown_3C();
	}
	return(true);
}












static inline void Lag_Add(float &avg, int &count, int &window, float delta) { count++; avg = avg - avg / window + delta; }	// device (D302): inline-helper, holds 0x733DC0 0x734130 (written out: residue 12 / 17; DV5)	// NAME 1 neutral [avg 2, count 2, window 2, delta 2]: neutral (D10); the references keep VC6 from reusing +0x10CC's conversion and the count, as the client

// 0x733DC0
bool SimplePositionalUpdatePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("SimplePositionalUpdatePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!(Position.Is_Valid() && Orientation.Is_Valid() && Velocity.Is_Valid())) return(true);
	TimeStamp = (DurationClass(TimeStamp) - sclient->ServerTimeOffset).Get();
	float delta = (float)(int)(sclient->CurrentTime - TimeStamp);
	Lag_Add(sclient->LagAccumulator, sclient->Unknown10D0, sclient->Unknown10CC, delta);
	if (fabs(sclient->LagAccumulator / sclient->Unknown10CC) > 50.0 && sclient->Unknown10D0 > 64) {
		sclient->Unknown_728180();
	}
	ClientObjectClass *object = sclient->Find_Object(GameID);
	if (object) {
		if (!object->PositionalState) {
			object->PositionalState = new ItemPositionalStateClass(this);
		} else if (object->PositionalState->Get_Type() != PositionalStateClass::SIMPLE) {
			delete object->PositionalState;
			object->PositionalState = new ItemPositionalStateClass(this);
		} else {
			ItemPositionalStateClass *state = (ItemPositionalStateClass *)object->PositionalState;  // NAME 2 builder
			state->Update(this);
		}
	}
	return(true);
}


static inline PositionalStateClass *Positional_State(PositionalStateClass *state) { return(state); }	// NAME 1 neutral [state 2]: (D10) a codeless identity layer (0x5EB2F0's form) on 0x734130's first two state reads	// device (D302): inline-helper, holds 0x734130 (DV2 2026-12-09: without both layers res 5, one fewer Is_Valid_Float call out of line in the FAIL_IF chain; either one alone the same; != NULL tests and a nested test do not stand for it; the client's asserts read ->PositionalState directly, no accessor to try)
// 0x734130 exact: locals for the leaf calls' state (ebp), one return after the avatar chain, the null object returning early (its jump shares the avatar return copy) and two Positional_State layers (the Is_Valid chain's cut set)
// 0x734130
bool AdvancedPositionalUpdatePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("AdvancedPositionalUpdatePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!(Position.Is_Valid() && Orientation.Is_Valid() && WWMath::Is_Valid_Float(CurrentSpeed) && ImpartedVelocity.Is_Valid())) return(true);
	TimeStamp = (DurationClass(TimeStamp) - sclient->ServerTimeOffset).Get();
	float delta = (float)(int)(sclient->CurrentTime - TimeStamp);
	Lag_Add(sclient->LagAccumulator, sclient->Unknown10D0, sclient->Unknown10CC, delta);
	if (fabs(sclient->LagAccumulator / sclient->Unknown10CC) > 50.0 && sclient->Unknown10D0 > 64) {
		sclient->Unknown_728180();
	}
	ClientObjectClass *object = sclient->Find_Object(GameID);
	if (!object) return(true); { unsigned id = sclient->AvatarID;
		if (GameID == id) {
			static int requests;	// 0xBE7D6C  // NAME 1: what it counts
			if (++requests > 32) {
				sclient->Send_Packet(&RequestTimePacketClass());
				requests = 0;
			}
			if (object->PositionalState && Positional_State(object->PositionalState)->Get_Type() == PositionalStateClass::AVATAR) {
				AvatarPositionalStateClass *motion = (AvatarPositionalStateClass *)object->PositionalState; motion->Unknown_717290(this, sclient->CurrentTime);	// NAME 2 builder: the object's avatar state
			} else if (object->PositionalState && Positional_State(object->PositionalState)->Is_Client_Side()) {
				PositionalStateClass *state = object->PositionalState->Get_Old_State();	// NAME 2 builder: the state under a client-side one
				if (state && state->Get_Type() == PositionalStateClass::AVATAR) {
					((AvatarPositionalStateClass *)state)->Unknown_717290(this, sclient->CurrentTime);
				} else {
					delete state;
					object->PositionalState->Set_Old_State(new AvatarPositionalStateClass(sclient->CurrentTime, this));
				}
			} else {
				delete object->PositionalState;
				object->PositionalState = new AvatarPositionalStateClass(sclient->CurrentTime, this);
			} return(true);
		} else {
			if (object->PositionalState && object->PositionalState->Get_Type() == PositionalStateClass::SHIP) {
				ShipPositionalStateClass *ship = (ShipPositionalStateClass *)object->PositionalState; ship->Update(sclient->CurrentTime, this);	// NAME 2 builder: the object's ship state
			} else if (object->PositionalState && object->PositionalState->Is_Client_Side()) {
				PositionalStateClass *state = object->PositionalState->Get_Old_State();	// NAME 2 builder: the state under a client-side one
				if (state && state->Get_Type() == PositionalStateClass::SHIP) {
					((ShipPositionalStateClass *)state)->Update(sclient->CurrentTime, this);
				} else {
					delete state;
					object->PositionalState->Set_Old_State(new ShipPositionalStateClass(sclient->CurrentTime, this));
				}
			} else {
				delete object->PositionalState;
				object->PositionalState = new ShipPositionalStateClass(sclient->CurrentTime, this);
			}
		}
	}
	return(true);
}

// (the avatar branch returns at its end: the type-8 branch keeps its own Unknown_24 tail, as the client's)
// 0x734740: ADVANCED 62's state handling without its checks and clock drift
bool FormationPositionalUpdatePacketClass::Process_Packet(void *instance)  // NAME 2 builder [instance 2]: the other packets' slot
{
	SpaceClientClass *sclient = (SpaceClientClass *)instance;  // NAME 2 builder
	ClientObjectClass *object = sclient->Find_Object(GameID);  // NAME 2 builder
	if (object) {
		unsigned id = sclient->AvatarID;  // NAME 2 builder
		if (GameID == id) {
			static int requests;	// 0xBE7D70  // NAME 1: what it counts
			if (++requests > 32) {
				sclient->Send_Packet(&RequestTimePacketClass());
				requests = 0;
			}
			if (object->PositionalState && object->PositionalState->Get_Type() == PositionalStateClass::AVATAR) {
				((AvatarPositionalStateClass *)object->PositionalState)->Unknown_717400(this, sclient);
			} else if (object->PositionalState && object->PositionalState->Is_Client_Side()) {
				PositionalStateClass *state = object->PositionalState->Get_Old_State();	// NAME 2 builder: the state under a client-side one
				if (state && state->Get_Type() == PositionalStateClass::AVATAR) {
					((AvatarPositionalStateClass *)state)->Unknown_717400(this, sclient);
				} else {
					delete state;
					object->PositionalState->Set_Old_State(new AvatarPositionalStateClass(sclient, this));
				}
			} else {
				delete object->PositionalState;
				object->PositionalState = new AvatarPositionalStateClass(sclient, this);
			} return(true);
		} else {
			if (object->PositionalState && object->PositionalState->Get_Type() == PositionalStateClass::SHIP) {
				((ShipPositionalStateClass *)object->PositionalState)->Unknown_716220(sclient, this);
			} else if (object->PositionalState && object->PositionalState->Is_Client_Side()) {
				PositionalStateClass *state = object->PositionalState->Get_Old_State();	// NAME 2 builder: the state under a client-side one
				if (state && state->Get_Type() == PositionalStateClass::SHIP) {
					((ShipPositionalStateClass *)state)->Unknown_716220(sclient, this);
				} else {
					delete state;
					object->PositionalState->Set_Old_State(new ShipPositionalStateClass(sclient, this));
				}
			} else {
				delete object->PositionalState;
				object->PositionalState = new ShipPositionalStateClass(sclient, this);
			}
		}
	}
	return(true);
}
// (ClientClass +0x10C0 is a DurationClass: read as an __int64 the client's registers for its halves swap)
// 0x734A40
bool PlanetPositionalUpdatePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("PlanetPositionalUpdatePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	TimeStamp = (DurationClass((unsigned)TimeStamp) - sclient->ServerTimeOffset).Get();
	ClientObjectClass *object = sclient->Find_Object(GameID);
	if (object) {
		if (!object->PositionalState) {
			object->PositionalState = new PlanetPositionalStateClass(this, sclient);
		} else if (object->PositionalState->Get_Type() != PositionalStateClass::PLANET) {
			delete object->PositionalState;
			object->PositionalState = new PlanetPositionalStateClass(this, sclient);
		} else {
			PlanetPositionalStateClass *state = (PlanetPositionalStateClass *)object->PositionalState;
			state->Update(this);
		}
	}
	return(true);
}




















































// (ClientClass +0x10C0 is a DurationClass: read as an __int64 the client's registers for its halves swap)
// 0x734BF0
bool ComponentPositionalUpdatePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ComponentPositionalUpdatePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	TimeStamp = (DurationClass(TimeStamp) - sclient->ServerTimeOffset).Get();
	ClientObjectClass *obj = sclient->Find_Object(GameID);
	if (!obj) return(true);
	G_ASSERT(obj->Is_Component());
	if (!obj->Is_Component()) return(true);
	if (obj->PositionalState && obj->PositionalState->Get_Type() == PositionalStateClass::COMPONENT) {
		((ComponentPositionalStateClass *)obj->PositionalState)->Unknown_718080(this, sclient);
	} else {
		delete obj->PositionalState;
		obj->PositionalState = new ComponentPositionalStateClass(this, sclient);
	}

	return(true);
}








// (ClientClass +0x10C0 is a DurationClass: read as an __int64 the client's registers for its halves swap)
// 0x734DF0
bool ObjectEffectPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ObjectEffectPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	int time = (DurationClass(TimeStamp) - sclient->ServerTimeOffset).Get();
	int duration = Duration >= 0 ? Duration : -1;
	EffectClass *effect = Unknown_6E9490(EffectDescID, EffectID, duration, time, sclient, Scale, HSVShift, 1.0f, -1, 0);
	FAIL_IF(!effect) return(true);
	UnaryEffectClass *target = effect->As_Unary_Effect();
	if (target) {
		target->Set_Source_Object_ID(GameID);
	} else {

		Message_Error("A/V Effects", "", __FILE__, __LINE__, "A non-unary effect descriptor %d was given for an effect on an object", EffectDescID);
		G_ASSERT(0);
	}
	MainViewClass *view = sclient->MainView;
	sclient->Add_Effect(effect, view->Unknown_64(), view->Unknown_7C());
	return(true);
}







// 0x735000
bool PointEffectPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("PointEffectPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	int time = (DurationClass((unsigned)TimeStamp) - sclient->ServerTimeOffset).Get();
	int duration = Duration >= 0 ? Duration : -1;
	EffectClass *effect = Unknown_6E9490(EffectDescID, EffectID, duration, time, sclient, Scale, HSVShift, 1.0f, -1, 0);
	FAIL_IF(!effect) return(true);
	UnaryEffectClass *target = effect->As_Unary_Effect();
	if (target) {
		target->Set_Transform(Matrix3D(Location));
	} else {

		Message_Error("A/V Effects", "", __FILE__, __LINE__, "A non-unary effect descriptor %d was given for an effect on a point", EffectDescID);
		G_ASSERT(0);
	}
	MainViewClass *view = sclient->MainView;
	sclient->Add_Effect(effect, view->Unknown_64(), view->Unknown_7C());
	return(true);
}






// 0x735280
bool ObjectToObjectEffectPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ObjectToObjectEffectPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	int time = (DurationClass(TimeStamp) - sclient->ServerTimeOffset).Get();
	int duration = Duration >= 0 ? Duration : -1;
	EffectClass *effect = Unknown_6E9490(EffectDescID, EffectID, duration, time, sclient, Scale, HSVShift, Speedup, -1, 0);
	FAIL_IF(!effect) return(true);
	BinaryEffectClass *binary = effect->As_Binary_Effect();
	if (binary) {
		if (!SourceLego.Is_Empty()) {
			binary->Unknown_2C(SourceGameID, SourceLego);
		} else {
			binary->Set_Source_Object_ID(SourceGameID);
		}
		binary->Set_Target_Object_ID(TargetGameID);
		if (OutsideTargetRadius) {
			binary->Flags |= 0x2000;
		} else {
			binary->Flags &= ~0x2000;
		}
		binary->Unknown_6E82A0(Unknown36, Unknown34, TargetOffset);
	} else {

		Message_Error("A/V Effects", "", __FILE__, __LINE__, "A non-binary effect descriptor %d was given for an effect between two objects", EffectDescID);
		G_ASSERT(0);
	}
	MainViewClass *view = sclient->MainView;
	sclient->Add_Effect(effect, view->Unknown_64(), view->Unknown_7C());
	return(true);
}






// 0x735520
bool ObjectToEffectEffectPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ObjectToEffectEffectPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	int time = (DurationClass(TimeStamp) - sclient->ServerTimeOffset).Get();
	int duration = Duration >= 0 ? Duration : -1;
	EffectClass *effect = Unknown_6E9490(EffectDescID, EffectID, duration, time, sclient, Scale, HSVShift, Speedup, -1, 0);
	FAIL_IF(!effect) return(true);
	BinaryEffectClass *binary = effect->As_Binary_Effect();
	if (binary) {
		if (!SourceLego.Is_Empty()) {
			binary->Unknown_2C(SourceGameID, SourceLego);
		} else {
			binary->Set_Source_Object_ID(SourceGameID);
		}
		binary->Set_Target_Object_ID(0);
		EffectClass *target = sclient->Get_Effect(TargetGameID);
		Vector3 position = target->Unknown_08(Vector3(binary->SourcePosition));
		BinaryEffectClass *target_binary = target->As_Binary_Effect();
		if (Unknown34 != 0 && target_binary) {
			Vector3 other = target_binary->TargetPosition; position = position * 0.5f + other * 0.5f;
		}
		binary->Unknown_38(position);
	} else {











		Message_Error("A/V Effects", "", __FILE__, __LINE__, "A non-binary effect descriptor %d was given for an effect between an object and an effect", EffectDescID);
		G_ASSERT(0);
	}
	MainViewClass *view = sclient->MainView;
	sclient->Add_Effect(effect, view->Unknown_64(), view->Unknown_7C());
	return(true);
}








// 0x735880
bool ObjectToObjectDurationLinkedEffectPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ObjectToObjectDurationLinkedEffectPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	int time = (DurationClass(TimeStamp) - sclient->ServerTimeOffset).Get();

	EffectClass *effect = Unknown_6E9490(EffectDescID, EffectID, 0, time, sclient, Scale, HSVShift, Speedup, DurationLinkedEffectDescID, 0);
	FAIL_IF(!effect) return(true);
	BinaryEffectClass *binary = effect->As_Binary_Effect();
	if (binary) {
		if (!SourceLego.Is_Empty()) {
			binary->Unknown_2C(SourceGameID, SourceLego);
		} else {
			binary->Set_Source_Object_ID(SourceGameID);
		}
		binary->Set_Target_Object_ID(TargetGameID);
		if (OutsideTargetRadius) {
			binary->Flags |= 0x2000;
		} else {
			binary->Flags &= ~0x2000;
		}
		binary->Unknown_6E82A0(Unknown36, Unknown34, TargetOffset);
	} else {

		Message_Error("A/V Effects", "", __FILE__, __LINE__, "A non-binary effect descriptor %d was given for a duration-linked effect between two objects", EffectDescID);
		G_ASSERT(0);
	}
	MainViewClass *view = sclient->MainView;
	sclient->Add_Effect(effect, view->Unknown_64(), view->Unknown_7C());
	return(true);
}







// 0x735B00
bool ObjectToPointEffectPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ObjectToPointEffectPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	int time = (DurationClass(TimeStamp) - sclient->ServerTimeOffset).Get();
	int duration = Duration >= 0 ? Duration : -1;
	EffectClass *effect = Unknown_6E9490(EffectDescID, EffectID, duration, time, sclient, Scale, HSVShift, Speedup, -1, 0);
	FAIL_IF(!effect) return(true);
	BinaryEffectClass *binary = effect->As_Binary_Effect();
	if (binary) {
		if (!SourceLego.Is_Empty()) {
			binary->Unknown_2C(SourceGameID, SourceLego);
		} else {
			binary->Set_Source_Object_ID(SourceGameID);
		}
		binary->Unknown_38(TargetPoint);
	} else {




		Message_Error("A/V Effects", "", __FILE__, __LINE__, "A non-binary effect descriptor %d was given for an effect between an object and a point", EffectDescID);
		G_ASSERT(0);
	}
	MainViewClass *view = sclient->MainView;
	sclient->Add_Effect(effect, view->Unknown_64(), view->Unknown_7C());
	return(true);
}

// 0x735D50
bool RemoveEffectPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("RemoveEffectPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	EffectClass *effect = sclient->Get_Effect(EffectID);
	if (effect) {
		effect->Unknown_6E6E30();
	}
	return(true);
}

// 0x735DF0
bool DecalPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("DecalPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *object = sclient->Find_Object(GameID);
	if (object) {
		RenderObjClass *model = object->Get_Render_Object();
		if (model) {
			Unknown_80E8C0(model, Decals, sclient->Unknown1334);
			model->Release_Ref();
		}
	}
	return(true);
}

// 0x735ED0
bool ColorizationPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ColorizationPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *object = sclient->Find_Object(GameID);
	if (object) {
		Unknown_Set_Colorization(object, Regions);
		RenderObjClass *model = object->Get_Render_Object();
		if (model) {
			Unknown_80EFF0(model, Regions, sclient->EnvironmentMapManager);
			model->Release_Ref();
		}
	}
	return(true);
}

// 0x735FC0
bool NameDecalPacketClass::Process_Packet(void *instance)  // NAME 5 [instance 2]: the WWPROFILE string
{
	WWPROFILE("NameDecalPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;  // NAME 2 builder
	ClientObjectClass *object = sclient->Find_Object(GameID);  // NAME 2 builder
	if (object) {
		object->Set_Decal_Name(Name);
		RenderObjClass *model = object->Get_Render_Object();  // NAME 2 builder
		if (model) {
			Update_Name_Decal(model, Name, ColorRGB);
			model->Release_Ref();
		}
	}
	return(true);
}

// 0x7362F0
bool RemovePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("RemovePacketClass::Process_Packet()");
	ClientClass *client = (ClientClass *)instance;
	if (!client->As_Space_Client()->Is_In_Space()) {
		client->As_Space_Client()->Unknown_74C530(GameID);
	}
	ClientObjectClass *object = client->Find_Object(GameID);
	client->Remove_Object(GameID);
	if (object) {
		object->Unknown_08();
		delete object;
	}
	return(true);
}

// 0x7363E0
bool SetTargetPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("SetTargetPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *target = sclient->Find_Object(TargetID);
	ClientObjectClass *object = sclient->Find_Object(Unknown10);
	if (Unknown10 != -1 && object && object->Is_Turret()) {
		((ClientTurretClass *)object)->Set_Target(TargetID);
	}
	return(true);
}

// (exact once ClientClass +0x10C0 is a DurationClass, P-EF1-1: before, the client's Size / duration loads came before the push of 0x400)
// 0x7364C0
bool AuxDataPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("AuxDataPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	if (GameID == 0) {
		DurationClass base(sclient->ServerTimeOffset);
		sclient->AuxData->Decode(LinearBuffer(Data, Size, 0x400, false), base);
		return(true);
	}
	ClientObjectClass *object = sclient->Find_Object(GameID);
	if (object) {
		object->AuxData->Decode(LinearBuffer(Data, Size, 0x400, false), DurationClass(sclient->ServerTimeOffset));
	}
	return(true);
}

// (exact once ClientClass +0x10C0 is a DurationClass, as AUX_DATA 27)
// 0x736650
bool AuxDataPlayerVarPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("AuxDataPlayerVarPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	sclient->PlayerVarAuxData[GameID]->Decode(LinearBuffer(Data, Size, 0x400, false), DurationClass(sclient->ServerTimeOffset));
	return(true);
}

// 0x736760
bool MessageStringPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("MessageStringPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	sclient->Unknown_74D990(Color, String, 0);
	return(true);
}

// 0x736800
bool MessageTimePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("MessageTimePacketClass::Process_Packet()");
	time_t now;
	char buffer[64];
	sprintf(buffer, "Server Time: %s", ctime(&Time));
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	sclient->Unknown_74D990(Color, buffer, 0);
	time(&now);
	sprintf(buffer, "Local Time: %s", ctime(&now));
	sclient->Unknown_74D990(Color, buffer, 0);
	return(true);
}

// 0x736930
bool GroupPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("GroupPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	UIViewClass *view;
	if (sclient->Is_In_Space()) {
		view = sclient->StarbaseView;
	} else {
		view = sclient->MainView;
	}
	if (!view) {
		return(true);
	}
	switch (Type) {
		case 1:
			view->Get_Unknown34()->Unknown_588A70("GROUP_INVITE", 0, String, 0x140, 0, 0);
			break;
	}
	return(true);
}

// 0x736A20
bool PriorityMessageLinePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("PriorityMessageLinePacketClass::Process_Packet()");
	LineDisplayInterface *display = ((SpaceClientClass *)instance)->LineDisplay;
	if (display) {
		display->Add_Line(Get_String(), Get_Time_MS(), Get_Ephemeral_Type(), Get_Display_Priority());
	}
	return(true);
}

// 0x736AE0
bool QueueMessageLinePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("QueueMessageLinePacketClass::Process_Packet()");
	LineDisplayInterface *display = ((SpaceClientClass *)instance)->LineDisplay;
	if (display) {
		display->Add_Line_7(Get_String(), Get_Time_MS(), Get_Ephemeral_Type());
	}
	return(true);
}

// 0x736BA0
bool PushMessageLinePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("PushMessageLinePacketClass::Process_Packet()");
	LineDisplayInterface *display = ((SpaceClientClass *)instance)->LineDisplay;
	if (display) {
		display->Add_Line_3(Get_String(), Get_Time_MS(), Get_Ephemeral_Type());
	}
	return(true);
}

// 0x736C60
bool SuperLinePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("SuperLinePacketClass::Process_Packet()");
	LineDisplayInterface *display = ((SpaceClientClass *)instance)->LineDisplay;
	if (display) {
		display->Show_Ephemeral(Get_String());
	}
	return(true);
}

// 0x736D00
bool ClearMessageLinePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ClearMessageLinePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	if (sclient->LineDisplay) {
		sclient->LineDisplay->Flush_Lines();
	}
	return(true);
}

// 0x736DA0
bool DialogPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("DialogPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	UIViewClass *view;
	if (sclient->Is_In_Space()) {
		view = sclient->StarbaseView;
	} else {
		view = sclient->MainView;
	}
	if (!view) {
		return(true);
	}
	switch (Type) {
		case 0:
			view->Get_Unknown34()->Unknown_588A70("OK", 0, String, 0x140, 1, 0);
			break;
		case 1:
			view->Get_Unknown34()->Unknown_588A70("YES_NO", 0, String, 0x140, 0, 0);
			break;
		case 2:
			view->Get_Unknown34()->Unknown_588A70("OK_CANCEL", 0, String, 0x140, 0, 0);
			break;
		default:
			view->Get_Unknown34()->Unknown_588A70("server_message", 0, String, 0x140, 1, 0);
			break;
	}
	return(true);
}

// The avatar description at +0xF8 of an avatar (MESSAGE_CHATSTREAM 95 reads its full name)
// (0x736F10 MessageChatstreamPacketClass::Process_Packet reads the avatar's description through the inline AvatarClass::Get_Desc
// and the player's avatar id through ClientClass::Get_Avatar_ID)
// 0x736F10
bool MessageChatstreamPacketClass::Process_Packet(void *instance)  // NAME 5 [instance 2]: the WWPROFILE string
{
	WWPROFILE("MessageChatstreamPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	AvatarClass *avatar = sclient->Unknown_74C840(ShipID);  // NAME 2 builder
	if (avatar) {
		avatar->Play_Chat_Stream(ChatString, Chatsize, true);
		if (Color == 3 || Color == 4) {
			if (sclient->Get_Avatar_ID() != ShipID && sclient->ChatPanel) {
				sclient->ChatPanel->Unknown_563910(ShipID, false);
			}
			if (sclient->Get_Avatar_ID() != ShipID && avatar->Get_Chat_Stream()->Has_Text()) {
				AvatarDescriptionClass &desc = *avatar->Get_Desc(); std::string name;	// NAME 2 builder [desc, name]: the avatar's description and its full name
				desc.Get_Full_Name(name);
				int len = Chatsize + name.size() + 16;  // NAME 2 builder
				char *text = new char[len];  // NAME 2 builder
				if (Color == 3) {
					_snprintf(text, len, "%s (private): ", name.c_str());
					if (sclient->ChatPanel) {
						sclient->ChatPanel->Unknown_565D80(name.c_str());
					}
				} else if (Color == 4) {
					_snprintf(text, len, "%s (group): ", name.c_str());
				}
				avatar->Get_Chat_Stream()->Get_Text(text);
				sclient->Unknown_74D990(Color, text, 0);
				delete [] text;
				SoundLibrary::Play_2D_Sound("private_message_beep", 2);
			}
		}
	}
	return(true);
}






















































































































// 0x7371B0
bool ItemBasePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ItemBasePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	HashNodeClass<ItemTemplateClass *> *inode = sclient->ItemTemplateList.Find(ItemTemplateID);
	if (!inode) { sclient->ItemTemplateList.Add(new ItemTemplateClass(ItemTemplateID, Category, Subcategory, Info, GameBasset, IconBaseAsset, ItemType, TechLevel, Cost, MaxStack, EffectUsage, Flags, Name, Description, Manufacturer), ItemTemplateID); } else {
		G_ASSERT(ItemType == inode->Get()->Get_Item_Type());
		G_ASSERT(Name == inode->Get()->Get_Name());
	}
	return(true);
}



// 0x737400
bool ChangeBaseAssetPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ChangeBaseAssetPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *object = sclient->Find_Object(GameID);
	if (object) {
		RenderObjClass *robj = ClientObjectClass::Unknown_6F5140(BaseAsset, sclient, Scale, HSVShift);	// NAME 1 neutral [robj 1]: a filler kept (the new model)
		object->Set_Render_Object(robj, BaseAsset, Scale);
		robj->Release_Ref();
		if (object->Unknown_6F5A40() && sclient->Is_In_Space()) {
			sclient->Unknown_74D950();
		}
	}
	return(true);
}

// 0x737520
bool SetZBandPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("SetZBandPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	sclient->ZBand.X = Min;
	sclient->ZBand.Y = Max;
	return(true);
}

// 0x737590
bool SetBBoxPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("SetBBoxPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	sclient->MinBounds.X = XMin[0];
	sclient->MinBounds.Y = XMin[1];
	sclient->MaxBounds.X = XMax[0];
	sclient->MaxBounds.Y = XMax[1];
	return(true);
}

// 0x737610
bool InitRenderStatePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("InitRenderStatePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *object = sclient->Find_Object(GameID);
	if (object && object->RenderObject->Class_ID() == RSTRACK_CLASSID) {
		RenderStateTrackerClass *track = (RenderStateTrackerClass *)object->RenderObject;	// NAME 2 builder
		track->Unknown_460880(RenderStateID, LinkID);
	}
	return(true);
}

// 0x7376F0
bool ActivateRenderStatePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ActivateRenderStatePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *object = sclient->Find_Object(GameID);
	if (object && object->RenderObject->Class_ID() == RSTRACK_CLASSID) {
		((RenderStateTrackerClass *)object->RenderObject)->Activate_Render_State(RenderStateID);
	}
	return(true);
}

// 0x7377C0
bool ActivateNextRenderStateOncePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ActivateNextRenderStateOncePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *object = sclient->Find_Object(GameID);
	if (object && object->RenderObject->Class_ID() == RSTRACK_CLASSID) {
		((RenderStateTrackerClass *)object->RenderObject)->Activate_Next_Render_State(RenderStateID);
	}
	return(true);
}

// 0x737890
bool DeactivateRenderStatePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("DeactivateRenderStatePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *object = sclient->Find_Object(GameID);
	if (object && object->RenderObject->Class_ID() == RSTRACK_CLASSID) {
		((RenderStateTrackerClass *)object->RenderObject)->Deactivate_Render_State(RenderStateID);
	}
	return(true);
}












// (the debug flag is a named bool read after the zero stores: the form that gives the client its registers, edi for rtt and sclient, ebp:ebx for the correction; attempts.py show 0x737960)
// 0x737960 (placed after SPLINE 0x737C10 so that no assert line moves)
#include "postate.h"	// State_Blend_Time (postate.cpp)
bool SetClientTimePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("SetClientTimePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	__int64 client_sent = ClientSent;  // NAME 2 builder: the packet's ClientSent (+0xC) widened
	__int64 server_received = ServerReceived;
	__int64 client_received = ClientReceived;
	__int64 server_sent = ServerSent;
	__int64 client_total = client_received + client_sent; __int64 server_total = server_sent + server_received;
	__int64 client_time = client_received - client_sent; __int64 server_time = server_sent - server_received; DurationClass rtt(client_time - server_time); __int64 correction = (server_total - client_total) / 2;
	State_Blend_Time = rtt.Get();
	sclient->ServerTimeOffset = correction;
	sclient->Unknown10D0 = 0;
	sclient->LagAccumulator = 0;
	bool debug = sclient->DebugMode;  // NAME 2 builder: the client's DebugMode read into a local
	if (debug) {
		char buffer[256];
		sprintf(buffer, "rtt = %u  correction = %d", rtt.Get(), sclient->ServerTimeOffset.Get());
		sclient->Unknown_74D990(CHAT_TYPE_DEBUG, buffer, 0);
	}
	return(true);
}

// 0x737C10
bool SplinePacketClass::Process_Packet(void *instance)  // NAME 5 [instance 2]: the WWPROFILE string
{
	WWPROFILE("SplinePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;  // NAME 2 builder
	SplineDatabaseClass *splines = sclient->SplineDatabase;  // NAME 2 builder
	splines->Unpack(Block);
	return(true);
}













#include "unknown_log.h"	// Unknown_Log (0x7E5F90)


// (exact once ClientClass +0x10C0 is a DurationClass: its operator= stores the halves where the client does)
// 0x737CB0
bool ServerHandoffPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ServerHandoffPacketClass::Process_Packet()");
	Unknown_Log("HANDOFF:INF", "Received ServerHandoff packet to: %d", Ticket.Unknown18);
	SpaceClientClass *client = (SpaceClientClass *)instance;
	G_ASSERT(client);
	client->Unknown_745750();
	client->MainView->Unknown_513FC0();
	client->HeightMap = 0;
	client->LagAccumulator = 0;
	client->IsInitializing = true;
	client->ServerTimeOffset = 0;
	client->Unknown10D0 = 0;
	client->Unknown12D4 = 4;
	client->Ticket = Ticket;
	client->LoadingView->Unknown_691830(Source_Sector, Source_System, Name, System);
	return(true);
}













// 0x737E10
bool SetClientTypePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("SetClientTypePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	Unknown_Log("HANDOFF:INF", "Client type set to %d", Type);
	switch (Type) {
		case 0:
			sclient->Unknown_745F30(0);
			break;
		case 1:
			sclient->Unknown_745F30(1);
			break;
		case 2:
			sclient->Unknown_745F30(5);
			break;
		default:
			G_ASSERT(0);
			break;
	}
	return(true);
}

// 0x737F00
bool ServerParametersPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ServerParametersPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	sclient->ZBand.X = ZBandMin;
	sclient->ZBand.Y = ZBandMax;
	sclient->MinBounds.X = Min.X;
	sclient->MinBounds.Y = Min.Y;
	sclient->MaxBounds.X = Max.X;
	sclient->MaxBounds.Y = Max.Y;
	sclient->FogNear = FogNear;
	sclient->FogFar = FogFar;
	sclient->DebrisMode = DebrisMode;
	sclient->LightBackdrop = LightBackdrop;
	sclient->Unknown10F9 = FogBackdrop;
	sclient->SwapBackdrop = SwapBackdrop;
	sclient->BackdropFogNear = BackdropFogNear;
	sclient->BackdropFogFar = BackdropFogFar;
	sclient->MaxTilt = MaxTilt;
	sclient->AutoLevel = AutoLevel;
	sclient->ImpulseRate = ImpulseRate;
	sclient->DecayRates.X = DecayVelocity;
	sclient->DecayRates.Y = DecaySpin;
	sclient->Unknown_745000(BackdropBaseAsset);
	sclient->MainView->Unknown_513700(SectorNum);
	sclient->Unknown_750A70(SectorNum);
	switch (sclient->ViewMode) {
		case 1:
			sclient->MainView->Unknown_5137F0(SectorNum);
			sclient->HeightMap = sclient->MainView->Get_Unknown13C()->Get_Unknown90();
			break;
		case 5:
			sclient->MainView->Unknown_513B90(SectorNum);
			break;
	}
	return(true);
}

// 0x738100
bool ModeChangePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ModeChangePacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	switch (Mode) {
		case 0:
			sclient->Unknown_74B600();
			break;
		case 1:
			sclient->Unknown_74B640();
			break;
	}
	return(true);
}











// 0x7381C0
// The client's four calls of 0x74BA30 are VC6's tail duplication of the one call after the switch.
bool StarbaseSetPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("StarbaseSetPacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	switch (Action) {
		case 0:
			sclient->Unknown_74B680(0, StarbaseID);
			break;
		case 1:
		{
			int mode = 0;
			switch (ExitMode) {
				case 0:
					mode = 0;
					break;
				case 1:
					mode = 1;
					break;
				case 2:
					mode = 5;
					break;
				default:
					//
					// Unknown exit mode: leave the default.
					//
					G_ASSERT(!"Bad exit mode in StarbaseSetPacketClass::Process_Packet()");
					break;
			}
			sclient->Unknown_74BA30(0, StarbaseID, mode);
			break;
		}
	}
	return(true);
}

// 0x738330
bool StarbaseTowPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("StarbaseTowPacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	sclient->Unknown_74B680(0, StarbaseID1);
	return(true);
}

// 0x7383D0
bool SoundPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("SoundPacketClass::Process_Packet(void * instance)");
	if (Queue) {
		SoundManagerClass::Get_Instance()->Unknown_75AE30(SoundName, Channel);
	} else {
		SoundManagerClass::Get_Instance()->Unknown_75B0D0(SoundName, Channel);
	}
	return(true);
}

// 0x7384A0
bool SoundCommandPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("SoundCommandPacketClass::Process_Packet(void * instance)");
	switch (Command) {
		case 0:
			SoundManagerClass::Get_Instance()->Stop_Sound(Channel);
			break;
		case 1:
			SoundManagerClass::Get_Instance()->Stop_Sound(Channel);
			SoundManagerClass::Get_Instance()->Unknown_75B170(Channel);
			break;
		case 2:
			for (int channel = 0; channel < 16; channel++) {
				SoundManagerClass::Get_Instance()->Stop_Sound(channel);
				SoundManagerClass::Get_Instance()->Unknown_75B170(channel);
			}
			break;
	}
	return(true);
}

// 0x7385B0
bool LoungeNPCPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("LoungeNPCPacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	if (sclient->StarbaseView) {
		sclient->StarbaseView->Unknown_6A0FD0(this);
	}
	return(true);
}

// 0x738670
bool TalkTreePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("TalkTreePacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	if (sclient->Unknown1298) {
		sclient->Unknown1298->Process_Packet(this);
	}
	return(true);
}

// 0x738730
bool TalkTreeActionPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("TalkTreeActionPacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	if (sclient->Unknown1298) {
		sclient->Unknown1298->Unknown_64D230(Action);
	}
	return(true);
}












// 0x7387F0
bool VerbListPacketClass::Process_Packet(void *instance)  // NAME 5 [instance 2]: the WWPROFILE string
{
	WWPROFILE("VerbListPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	if (sclient->VerbManager) {
		sclient->VerbManager->On_Verb_List(GameID, &Verbs);
	}
	return(true);
}

// 0x7388B0
bool VerbUpdatePacketClass::Process_Packet(void *instance)  // NAME 5 [instance 2]: the WWPROFILE string
{
	WWPROFILE("VerbUpdatePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	if (sclient->VerbManager) {
		sclient->VerbManager->On_Verb_Update(GameID, &Adds, &Drops);
	}
	return(true);
}
















#include "vector2.h"

// CLIENT_DAMAGE 100's texts are fontmanager.h's FontSys (constructor 0x6D47C0: a string template's name, no object,
// the text)
// (blank lines keep the line numbers of the FAIL_IFs below)








#include "eff_robj.h"	// Unknown6EF4C0EffectClass (constructor 0x6EF4C0): the 0xF0-byte effect around each damage text
// (blank lines keep the line numbers of the FAIL_IFs below)



















// 0x738970
bool DamagePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("DamagePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *avatar = sclient->Get_Avatar();


	FAIL_IF(!avatar) return(true);
	unsigned avatar_id = avatar->GameID;
	int time = sclient->CurrentTime;
	MainViewClass *mainview = sclient->MainView;







	FAIL_IF(!mainview) return(true);
	int type = Type;
	int inflicted = Inflicted;
	int damage = (int)(Damage + 0.5f);
	int modifier = (int)Modifer;
	char text[64];
	if (modifier > 0) {
		_snprintf(text, sizeof(text), "%d (+%d)", damage, modifier);
	} else if (modifier < 0) {
		_snprintf(text, sizeof(text), "%d (%d)", damage, modifier);
	} else {
		_snprintf(text, sizeof(text), "%d", damage);
	}
	std::string header("VictimDamageNormal");
	switch (type) {
		case 0:
		case 1:
		case 3:
			if (inflicted == 3) {
				header = "VictimDamageCritical";
			}
			break;
		case 2:
			header = "VictimDamagePlasma";
			break;
		case 4:
			header = "VictimDamageEMP";
			break;
		case 5:
			header = "VictimDamageChemical";
			break;
	}
	FontSys *damage_text = new FontSys(header.c_str(), 0, text);
	FontSys *header_text = 0;
	if (inflicted == 3) {
		header_text = (Victim == avatar_id) ?
			new FontSys("PlayerCriticalDamageHeader", 0, "Critical!")
		:
			new FontSys("VictimCriticalDamageHeader", 0, "Critical!");

	} else if (type == 4) {
		if (Victim == avatar_id) {
			header_text = new FontSys("PlayerEMPHeader", 0, "EMP");
		} else {
			header_text = new FontSys("VictimEMPHeader", 0, "EMP");
		}
	}
	if (Victim == avatar_id) {
		if (sclient->MainView->Cpit) {
			bool emp = (type == 4); sclient->MainView->Cpit->Unknown_583DC0(damage_text, header_text, inflicted, emp);
		}
	} else if (Source == avatar_id) {
		if (damage_text) {
			damage_text->Unknown_6D8780(320.0f, 240.0f);
			int id = -(--sclient->LocalIDCounter);
			Unknown6EF4C0EffectClass *effect = new Unknown6EF4C0EffectClass(sclient, id, time, 2000, 0, damage_text, Vector2(0.0f, 0.1f), Vector3(0.0f, 0.0f, 0.0f));
			effect->Set_Source_Object_ID(Victim);
			damage_text->Release_Ref();
			sclient->Add_Effect((EffectClass *)effect, mainview->Unknown_48(), mainview->Unknown_7C());
		}
		if (header_text) {
			header_text->Unknown_6D8780(320.0f, 240.0f);
			int id = -(--sclient->LocalIDCounter);
			Unknown6EF4C0EffectClass *effect = new Unknown6EF4C0EffectClass(sclient, id, time, 2000, 0, header_text, Vector2(0.0f, 0.2f), Vector3(0.0f, 0.0f, 0.0f));
			effect->Set_Source_Object_ID(Victim);
			header_text->Release_Ref();
			sclient->Add_Effect((EffectClass *)effect, mainview->Unknown_48(), mainview->Unknown_7C());
		}
	}
	return(true);
}












// gadget.cpp's gadget, its slot +0x08's answer (gd_robj.h's RenderObjGadgetClass) and gadget_list_manager.cpp's list
// (SpaceClientClass +0x1278), as GADGET 103 calls them
#include "gadget.h"
#include "gd_robj.h"
#include "gadget_list_manager.h"






























// 0x739180
bool GadgetPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("GadgetPacketClass::Process_Packet()");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	GadgetClass *gadget = sclient->GadgetList->Find_Gadget(Name);	// NAME 2 builder
	FAIL_IF(!gadget) return(true);
	RenderObjGadgetClass *iface = gadget->As_RObjGadget();
	if ((Function & 1) && iface) iface->Unknown_8C(true);
	if ((Function & 2) && iface) iface->Unknown_8C(false);
	if (Function & 4) gadget->Enable(true);
	if (Function & 8) gadget->Enable(false);
	if ((Function & 0x10) && sclient->CurrentView) gadget->Start_Flashing(1, sclient->CurrentView->Unknown_1C());
	if ((Function & 0x20) && sclient->CurrentView) gadget->Stop_Flashing();
	return(true);
}


























// 0x739330
bool ManufactureSetPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ManufactureSetPacketClass::Process_Packet(void * instance)");
	((ClientClass *)instance)->As_Space_Client()->Unknown1328 = ManufactureID;
	return(true);
}

// 0x7393D0
bool ClickIndicatorPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ClickIndicatorPacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	FAIL_IF(!sclient) return(true);
	ClientObjectClass *co = sclient->Find_Object(ObjID);

	FAIL_IF(!co) return(true);
	GutterDataClass *gdata = Get_Gutter_Data(co, true);

	FAIL_IF(!gdata) return(true);
	gdata->Set_Click_Indicator(TurnOn, (UIViewClass *)sclient->MainView);
	return(true);
}

// 0x739500
bool FindMemberPacketClass::Process_Packet(void *instance)  // NAME 5 [instance 2]: the WWPROFILE string
{
	WWPROFILE("FindMemberPacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();  // NAME 2 builder
	ChatPanelInterface *panel = sclient->ChatPanel.Peek();  // NAME 2 builder
	if (panel == NULL || panel->Get_UnknownF8() == NULL) return(true);
	GroupOptionsInterface *find = panel->Get_UnknownF8().Peek()->Unknown_90();	// NAME 2 builder: the group window found
	if (!find) return(true);
	if (find->GroupFindWindow && find->GroupFindWindow->Is_Active()) {
		find->GroupFindWindow->Unknown_59A400(this);
	}
	return(true);
}

// 0x7396C0
bool HullUpgradePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("HullUpgradePacketClass::Process_Packet(void * instance)");
	return(true);
}

// (each failed test returns at once: the client's shared failure exit sits before the call)
// 0x7396F0
bool LootHulkPermissionPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("LootHulkPermissionPacketClass::Process_Packet()");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	if (!sclient->MainView) return(true);
	CockpitInterface *cpit = sclient->MainView->Cpit;
	if (!cpit) return(true);
	ClientObjectClass *hulk = sclient->Find_Object(HulkGameID);
	if (!hulk) return(true);
	cpit->Unknown_581F90(hulk);
	return(true);




}


































// (each failed test returns at once: the client's shared failure exit sits before the UIType test)
// 0x7397D0
bool OpenInterfacePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("OpenInterfacePacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	if (!sclient->MainView) return(true);
	CockpitInterface *cpit = sclient->MainView->Cpit; if (!cpit) return(true);
	if (UIType) {
		G_ASSERT(false);
	} else cpit->Unknown_5820C0(UIChange == 0);
	return(true);


}

// 0x7398E0
bool PlayerObjectRelationshipPacket::Process_Packet(void *instance)
{
	WWPROFILE("PlayerObjectRelationshipPacket::Process_Packet(void * instance)");
	ClientClass *client = (ClientClass *)instance;
	FAIL_IF(!client) return(true);
	SpaceClientClass *sclient = client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)

	FAIL_IF(!sclient) return(true);
	Unknown_70CC40(sclient, this);
	return(true);
}


// 0x7399D0
bool PlayerObjectReactionUpdatePacket::Process_Packet(void *instance)
{
	WWPROFILE("PlayerObjectReactionUpdatePacket::Process_Packet(void * instance)");
	ClientClass *client = (ClientClass *)instance;
	FAIL_IF(!client) return(true);
	SpaceClientClass *sclient = client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)

	FAIL_IF(!sclient) return(true);
	Unknown_70CC90(sclient, this);
	return(true);
}


// 0x739AC0
bool PlayerObjectIsAttackingUpdatePacket::Process_Packet(void *instance)
{
	WWPROFILE("PlayerObjectIsAttackingUpdatePacket::Process_Packet(void * instance)");
	ClientClass *client = (ClientClass *)instance;
	FAIL_IF(!client) return(true);
	SpaceClientClass *sclient = client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)

	FAIL_IF(!sclient) return(true);
	Unknown_70CD50(sclient, this);
	return(true);
}


// 0x739BB0
bool IncapacitanceDetailsPacket::Process_Packet(void *instance)
{
	WWPROFILE("IncapacitanceDetailsPacket::Process_Packet(void * instance)");
	ClientClass *client = (ClientClass *)instance;
	FAIL_IF(!client) return(true);
	SpaceClientClass *sclient = client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)

	FAIL_IF(!sclient) return(true);
	sclient->CameraManager->Unknown_79B2B0(0x19);
	sclient->MainView->Cpit->On_Incapacitance_Details(this);
	return(true);
}




// 0x739CD0
bool IncapacitanceRescueConfirmationPacket::Process_Packet(void *instance)
{
	WWPROFILE("IncapacitanceRescueConfirmationPacket::Process_Packet(void * instance)");
	ClientClass *client = (ClientClass *)instance;
	FAIL_IF(!client) return(true);
	SpaceClientClass *sclient = client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)

	FAIL_IF(!sclient) return(true);
	sclient->Print(5, "%s", Unknown0C.c_str());
	return(true);
}

// 0x739DE0
bool TradePacketClass::Process_Packet(void *instance)  // NAME 5 [instance 2]: the WWPROFILE string
{
	WWPROFILE("TradePacketClass::Process_Packet(void * instance)");
	ClientClass *client = (ClientClass *)instance;  // NAME 2 builder
	SpaceClientClass *sclient = client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	StarbaseInterface *starbase = NULL;  // NAME 2 builder
	PlayerTradeInterface *trade = NULL;  // NAME 2 builder
	if (sclient->Is_In_Space() && sclient->StarbaseView) {
		trade = sclient->StarbaseView->PTrade.Peek();
		starbase = (StarbaseInterface *)sclient->StarbaseView->Get_Starbase().Peek();
	} else if (!sclient->Is_In_Space() && sclient->MainView) {
		trade = sclient->MainView->Unknown1E4;
	}
	if (!trade) return(true); {
		switch ((unsigned char)Type) {
			case 0: { int partner = PartnerID; client->TradePartnerID = partner; } trade->Activate(); if (starbase) starbase->Unknown_640110(8); break;  // NAME 2 builder
			case 1: trade->Deactivate(); client->TradePartnerID = 0; if (starbase) starbase->Unknown_640110(0); break;
			case 2: trade->Unknown_5E3130(); client->TradePartnerID = 0; if (starbase) starbase->Unknown_640110(0); break;
			case 3: trade->Unknown_5E2F70(true); break;
			case 4: trade->Unknown_5E2F70(false); break;
			case 5: trade->Unknown_5E3050(true); break;
			case 6: trade->Unknown_5E3050(false); break;
		}
	}
	return(true);
}

// 0x739FF0 (the GameID locals put the id in the dead 'this' register as the client does)
bool CameraControlPacketClass::Process_Packet(void *instance)  // NAME 5 [instance 2]: the WWPROFILE string
{
	WWPROFILE("CameraControlPacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();  // NAME 2 builder
	switch (Message) {
		case 0:
			sclient->CameraManager->Unknown_79B2B0(0x0C);
			{ int id = GameID; sclient->DockTargetID = id; }  // NAME 2 builder
			break;
		case 1:
			sclient->CameraManager->Unknown_79B2B0(0x0D);
			{ int id = GameID; sclient->Unknown13B0 = id; }  // NAME 2 builder
			break;
		case 2:
			sclient->CameraManager->Unknown_79B2B0(0);
			break;
		case 3:
			sclient->CameraManager->Unknown_79B2B0(0x0F);
			{ int id = GameID; sclient->TractorTargetID = id; }  // NAME 2 builder
			break;
		case 4:
			sclient->CameraManager->Unknown_79B2B0(6);
			{ int id = GameID; sclient->Unknown13BC = id; }  // NAME 2 builder
			sclient->Get_Ship()->Unknown_6FC950(true);
			sclient->Get_Ship()->Stop_Warp_Effects();
			break;
		case 5:
			sclient->CameraManager->Unknown_79B2B0(0x0A);
			{ int id = GameID; sclient->DockTargetID = id; }  // NAME 2 builder
			sclient->Get_Ship()->Unknown_6FC950(true);
			sclient->Get_Ship()->Stop_Warp_Effects();
			SoundLibrary::Play_2D_Sound("Docking_Init", 2);
			if (sclient->MusicManager) {
				sclient->MusicManager->Fade_Out();
			}
			break;
		case 6:
			sclient->CameraManager->Unknown_79B2B0(0x17);
			break;
		case 7:
			sclient->TractorTargetID = 0;
			sclient->CameraManager->Unknown_79B2B0(0x10);
			break;
		case 8:
			sclient->CameraManager->Unknown_79B2B0(0x19);
			break;
	}
	return(true);
}

// 0x73A210
bool JobListPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("JobListPacketClass::Process_Packet()");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	if (sclient->StarbaseView) {
		RefCountPtr<JobsInterface> jobs = sclient->StarbaseView->Get_Jobs();	// NAME 2 builder: what it holds
		if (jobs) {
			jobs->Unknown_5A3BC0(this);
		}
	}
	return(true);
}

// 0x73A330
bool JobDescriptionPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("JobDescriptionPacketClass::Process_Packet()");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	if (sclient->StarbaseView) {
		RefCountPtr<JobsInterface> jobs = sclient->StarbaseView->Get_Jobs();	// NAME 2 builder: what it holds
		if (jobs) {
			jobs->On_Job_Description(this);
		}
	}
	return(true);
}

// 0x73A420
bool JobDeletePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("JobDeletePacketClass::Process_Packet()");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	if (sclient->StarbaseView) {
		RefCountPtr<JobsInterface> jobs = sclient->StarbaseView->Get_Jobs();	// NAME 2 builder: what it holds
		if (jobs) {
			jobs->On_Job_Delete(JobID);
		}
	}
	return(true);
}

// 0x73A510
bool JobAcceptReplyPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("JobAcceptReplyPacketClass::Process_Packet()");
	SpaceClientClass *sclient = ((ClientClass *)instance)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass
	if (sclient->StarbaseView) {
		RefCountPtr<JobsInterface> jobs = sclient->StarbaseView->Get_Jobs();	// NAME 2 builder: what it holds
		if (jobs) {
			jobs->On_Job_Accept_Reply(this);
		}
	}
	return(true);
}

// The 8-byte string class NoteContent 184 splits the note's text with: wlib's Wstring (0x8B5D90 ..)
#include "..\..\libs\wwonline\wlib\wstring.h"






































// 0x73A600
bool NavigationPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("NavigationPacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *co = sclient->Find_Object(GameID);
	FAIL_IF(!co) return(true);
	NavigationDataClass *nav = Get_Navigation_Data(co, true);


	FAIL_IF(!nav) return(true);
	nav->Set_From_Packet(this);
	return(true);
}





// 0x73A710
bool NavDeletePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("NavDeletePacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *co = sclient->Find_Object(GameID);
	FAIL_IF(!co) return(true);
	Remove_Navigation_Data(co);
	return(true);
}






// 0x73A7F0
bool WarpIndexPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("WarpIndexPacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	MainViewClass *mainview = sclient->MainView;
	FAIL_IF(!mainview) return(true);
	RadarSystemClass *radar = mainview->Radar;

	FAIL_IF(!radar) return(true);
	radar->Unknown_7BD920(Index);
	return(true);
}




// 0x73A8E0
bool NotifyEmotePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("NotifyEmotePacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	ClientObjectClass *co = sclient->Find_Object(GameID);
	FAIL_IF(!co) return(true);
	EmoteDataClass *emote = Get_Emote_Data(co, true);


	FAIL_IF(!emote) return(true);
	emote->Queue_Emote(Emote);
	return(true);
}
// 0x73A9F0
bool StarbaseAvatarUpdatePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("StarbaseAvatarUpdatePacketClass::Process_Packet ()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	if (!sclient->StarbaseView) return(true);
	StarbaseInterface *starbase = (StarbaseInterface *)sclient->StarbaseView->Get_Starbase().Peek();	// NAME 2 builder: what it holds
	int room;  // NAME 2 builder: the starbase's room (a named result, D303 source)
	if (!starbase || (room = starbase->Room) != Room || !starbase->Active) return(true);
	starbase->Unknown_63E5C0(AvatarID, Orient, &Vector3(Unknown14, Unknown18, Unknown1C), ActionFlag);
	return(true);
}




// 0x73AB50
bool StarbaseAvatarRoomUpdatePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("StarbaseAvatarRoomUpdatePacketClass::Process_Packet ()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	if (!sclient->StarbaseView) return(true);
	StarbaseInterface *starbase = (StarbaseInterface *)sclient->StarbaseView->Get_Starbase().Peek();	// NAME 2 builder: what it holds
	if (!starbase || !starbase->Active) return(true);
	starbase->Unknown_63CF30(AvatarID, NewRoom);
	return(true);
}











// 0x73AC60
bool GalaxyMapPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("GalaxyMapPacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	GalaxyMapClient *map = sclient->GalaxyMap;
	FAIL_IF(!map) return(true);
	LinearBuffer buffer(Data, Size, 0x400, false);
	switch (Type) {
		case GALAXY_MAP_REMOVE_DATA:
			map->Remove_Data(buffer);
			break;
		case GALAXY_MAP_LOCATION:
			map->Unknown_7A4C50(sclient, buffer);
			break;
		case GALAXY_MAP_SYSTEM:
			map->Add_System(buffer);
			break;
		case GALAXY_MAP_SECTOR:
		case GALAXY_MAP_PLANET:
		case GALAXY_MAP_GAS_GIANT:
		case GALAXY_MAP_SECTOR_11:
			map->Add_Sector(buffer);
			break;
		case GALAXY_MAP_GATE:
			map->Add_Gate(buffer);
			break;
		case GALAXY_MAP_EXPLORED:
			map->Unknown_7A52F0(buffer);
			break;








		default:
			G_ASSERT(false);
			break;
	}
	return(true);
}

// 0x73AE40
bool NoteListPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("NoteListPacketClass::Process_Packet(void * instance)");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	for (std::list<NoteListEntryStruct>::iterator it = Notes.begin(); it != Notes.end(); it++) {
		char buffer[128];
		_snprintf(buffer, sizeof(buffer), "%3d : %s : %s", it->Unknown00, it->Unknown08, ctime((time_t *)&it->Unknown04));
		buffer[strlen(buffer) - 1] = 0;
		sclient->Unknown_74D990(CHAT_TYPE_TIP, buffer, 0);
	}
	sclient->Unknown_74D990(CHAT_TYPE_TIP, "Usage: /mail read X or /mail delete X", 0);
	return(true);
}

// 0x73AF80
bool NoteContentPacketClass::Process_Packet(void *instance)  // NAME 5 [instance 2]: the WWPROFILE string
{
	WWPROFILE("NoteContentPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;  // NAME 2 builder
	char sent[128];  // NAME 2 builder
	sclient->Print(6, "From: %s", Unknown10);
	_snprintf(sent, sizeof(sent), "Sent: %s", ctime((time_t *)&Unknown0C));
	sent[strlen(sent) - 1] = 0;
	sclient->Unknown_74D990(CHAT_TYPE_TIP, sent, 0);
	Wstring line;  // NAME 2 builder
	Wstring text(Unknown54);  // NAME 2 builder
	int pos = text.getToken(0, "\r\n", line);  // NAME 2 builder
	while (pos != -1) {
		sclient->Unknown_74D990(CHAT_TYPE_TIP, line.get(), 0);
		pos = text.getToken(pos, "\r\n", line);
	}
	return(true);
}

// The chat panel (ui_chat_panel.h) and its windows, as far as CLIENT_CHAT_LIST 164 / CLIENT_CHAT_EVENT 165 call them: the
// ignore list (+0xD8), the friends (+0xDC), the channel list (+0xE4) and the channel admin (+0xE8)







































static inline int Get_Unknown0C_Of(ClientChatEventPacketClass *p) { return p->Unknown0C; }  // NAME 1 neutral [Get_Unknown0C_Of, p]: file-local inline accessor for ClientChatEventPacketClass::Unknown0C (header form hdr_real_lg matches equally; kept file-local to avoid co.cpp/sclient.cpp pad shifts)  // device (D302): inline-helper, holds 0x73F680 0x73B150
static inline char *Get_Unknown74_Of(ClientChatEventPacketClass *p) { return p->Unknown74; }  // NAME 1 neutral [Get_Unknown74_Of, p]: file-local inline accessor for ClientChatEventPacketClass::Unknown74  // device (D302): inline-helper, holds 0x73F680 0x73B150
static inline int Get_Unknown78_Of(ClientChatEventPacketClass *p) { return p->Unknown78; }  // NAME 1 neutral [Get_Unknown78_Of, p]: file-local inline accessor for ClientChatEventPacketClass::Unknown78  // device (D302): inline-helper, holds 0x73F680 0x73B150
static inline GuildInterface *Get_Guild_Of(ChatPanelInterface *p) { return p->UnknownE0; }  // NAME 1 neutral [Get_Guild_Of, p]: file-local inline accessor for ChatPanelInterface::UnknownE0  // device (D302): inline-helper, holds 0x73F680 0x73B150
static inline int Get_State_Of(RadioListInterface *r) { return r->State; }  // NAME 1 neutral [Get_State_Of, r]: file-local inline accessor for RadioListInterface::State  // device (D302): inline-helper, holds 0x73F680 0x73B150
static inline ChatPanelInterface *Get_Chat_Panel_Of(SpaceClientClass *s) { return s->ChatPanel.Peek(); }  // NAME 1 neutral [Get_Chat_Panel_Of, s]: file-local inline accessor for SpaceClientClass::ChatPanel  // device (D302): inline-helper, holds 0x73F680 0x73B150

// The chat panel's +0xF8 window FIND_MEMBER 83 reaches through slot +0x90: ui_groupopt.cpp's (0x59AE90 returns it), whose GroupFindWindow is ui_groupfind.cpp's list




// A group member's status line ('<S>' then the member index 0 / 1, the name up to '`', the status after it) handed to the group window; true when the message was one (the client calls the name's range constructor 0x73F680 out of line: this layer, written in place, inlines it)
static inline bool Group_Status(SpaceClientClass *sclient, const char *message) { int index; if (message[0] == '<' && message[1] == 'S' && message[2] == '>' && message[3] && (index = message[3] - '0') >= 0 && index <= 1) { const char *end = strchr(message + 4, '`'); if (end) { std::string name(message + 4, end); if (sclient->MainView->Group) { sclient->MainView->Group->Unknown_597080(end + 1, name.c_str(), index); } return(true); } } return(false); }	// NAME 2 builder [Group_Status, sclient, message, index, end, name]: what it handles, the client, the chat text, the member index (0 / 1), the name's end ('`'), the member's name	// device (D302): inline-helper, holds 0x73F680 0x73B150 (DV2 2026-12-09: written in place the full verify loses the range constructor 0x73F680 outright, cpacket's out-of-line copy, and 0x73B150 goes from res 134 to 175, frame 0x568 against the client's 0x558; one site, no out-of-line copy)

// NOT EXACT: register-only (explain.py prints stale relocation name Play_Chat_Stream vs Unknown_784B80; actual diff is masked residue 7, regs 2, raw 21, 1606/1606 instructions, 5384/5383 bytes, 28/28 jump table, unwind maps agree, 21/21 snprintf / 0 callgraph rows: 173/177 regions byte-exact; only case 8 else if (e4) r91..r94 spills e4 to eax + stack reload and puts Get_Unknown14() in edi instead of e4 in edi / Get_Unknown14() in ebp, swapping panel/e4 frame slots +0x38/+0x3c; goto guild puts the spill in case 8, if(0)/for-break flips it to case 7, dup_guild fixes both but tail-merges into case 7 and overspends case 27 _Tidy; all five fake c_str() reads removed, d8/dc/e4/e8 moved before channel, case 4 Unknown_74D990+Unknown_750F70 written in both branches restoring the 21st snprintf, six file-local inline accessors match the header-method form hdr_real_lg without shifting co.cpp/sclient.cpp pads; attempts.py show 0x73B150)
// 0x73B150
bool ClientChatEventPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ClientChatEventPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!sclient) return(true);
	if (Get_Unknown0C_Of(this) == 3 && !strnicmp(Unknown44.c_str(), "group", 5)) {
		if (Group_Status(sclient, Unknown54.c_str())) {
			return(true);
		}
	}









	ChatPanelInterface *panel = Get_Chat_Panel_Of(sclient);  // NAME 2 builder [panel]: sclient->ChatPanel
	if (!panel) return(true);


	PlayerOptionsInterface *d8 = panel->UnknownD8; FriendsInterface *dc = panel->UnknownDC;  // NAME 2 builder [d8, dc]: the panel members they copy (+0xD8, +0xDC)
	RadioListInterface *e4 = panel->UnknownE4; RadioAdminInterface *e8 = panel->UnknownE8;  // NAME 2 builder [e4, e8]: the panel members they copy (+0xE4, +0xE8)
	std::string channel(Unknown44);
	unsigned pos = channel.find('`');
	if (pos != std::string::npos) channel.resize(pos);
	const char *from = Unknown24.c_str();  // NAME 2 builder [from]: the sender (Unknown24)
	const char *name = Unknown14.c_str();
	const char *target = Unknown34.c_str();
	const char *chan = channel.c_str();
	const char *text = Unknown54.c_str();
	char buffer[1024];
	buffer[0] = 0;
	switch (Unknown0C) {
		case 1:
			_snprintf(buffer, sizeof(buffer), "%s logged in.", from);
			sclient->Unknown_74D990(CHAT_TYPE_CONTEXT, buffer, 0);
			return(true);
		case 2:
			_snprintf(buffer, sizeof(buffer), "%s logged out.", from);
			sclient->Unknown_74D990(CHAT_TYPE_CONTEXT, buffer, 0);
			return(true);
		case 11:
			_snprintf(buffer, sizeof(buffer), "%s removed channel %s.", from, chan);
			break;
		case 3:
			if (!strnicmp(chan, "Sector", 6)) {
				sclient->Unknown_74D990(CHAT_TYPE_BROADCAST, (char *)text, 0);
				sclient->Unknown_750F70(name, 2);
			} else if (!strnicmp(chan, "Group", 5)) {
				_snprintf(buffer, sizeof(buffer), "[%s] %s: %s", chan, from, text);
				sclient->Unknown_74D990(CHAT_TYPE_GROUP, buffer, 0);
				sclient->Unknown_750F70(name, 4);
			} else if (!strnicmp(chan, "Guild", 5)) {
				_snprintf(buffer, sizeof(buffer), "[%s] %s: %s", chan, from, text);
				sclient->Unknown_74D990(CHAT_TYPE_GUILD, buffer, 0);
				sclient->Unknown_750F70(name, 8);
			} else {
				_snprintf(buffer, sizeof(buffer), "[%s] %s: %s", chan, from, text);
				if (!stricmp(chan, "General")) {
					sclient->Unknown_750F70(name, 9);
				} else if (!stricmp(chan, "Out of Context")) {
					sclient->Unknown_750F70(name, 10);
				} else if (!stricmp(chan, "Market")) {
					sclient->Unknown_750F70(name, 12);
				} else if (!stricmp(chan, "New Players")) {
					sclient->Unknown_750F70(name, 11);
				} else if (atoi(chan) > 0) {
					sclient->Unknown_750F70(name, 13);
				} else if (!stricmp(chan, "Terran") || !stricmp(chan, "Jenquai") || !stricmp(chan, "Progen")) {
					sclient->Unknown_750F70(name, 14);
				} else {
					sclient->Unknown_750F70(name, 15);
				}
				break;
			}
			return(true);
		case 5:
			sclient->Unknown_74D990(CHAT_TYPE_LOCAL, (char *)text, 0);
			sclient->Unknown_750F70(name, 7);
			return(true);
		case 4:
			if (name) {
				AvatarClass *avatar;
				ClientObjectClass *object;
				unsigned id;
				if (Get_Unknown78_Of(this) && (object = sclient->Find_Object(name)) != NULL && (avatar = sclient->Unknown_74C840(id = object->Get_Game_ID())) != NULL) {
					avatar->Play_Chat_Stream(Get_Unknown74_Of(this), Get_Unknown78_Of(this), true);
					if (sclient->Get_Avatar_ID() == id) return(true);
					if (Get_Chat_Panel_Of(sclient)) {
						Get_Chat_Panel_Of(sclient)->Unknown_563910(id, false);
					}
					if (sclient->Get_Avatar_ID() == id) return(true);
					if (!avatar->Get_Chat_Stream()->Has_Text()) return(true);
					_snprintf(buffer, sizeof(buffer), "%s (private): %s", from, text); sclient->Unknown_74D990(CHAT_TYPE_TELL, buffer, 0); sclient->Unknown_750F70(name, 3);
				} else {
					panel->Unknown_565D80(Unknown14.c_str());
					_snprintf(buffer, sizeof(buffer), "%s (private): %s", from, text); sclient->Unknown_74D990(CHAT_TYPE_TELL, buffer, 0);
					sclient->Unknown_750F70(name, 3);
				}

				SoundLibrary::Play_2D_Sound("private_message_beep", 2);
				if (Get_Chat_Panel_Of(sclient)) {
					Get_Chat_Panel_Of(sclient)->Unknown_565D80(name);
				}
			}
			return(true);
		case 6:
			_snprintf(buffer, sizeof(buffer), "[system] %s: %s", from, text);
			break;
		case 7:
			if (!strnicmp(chan, "Sector", 6)) return(true);
			panel->Unknown_5679A0(7, std::string(chan), std::string(name), Unknown10 != 0);
			if (e8) {
				e8->Add_Member(Get_Unknown14());
			} else if (e4) {
				e4->Unknown_5E8FF0(1, Get_Unknown14());
			}
			goto guild;
		case 8:
			if (!strnicmp(chan, "Sector", 6)) return(true);
			panel->Unknown_5679A0(8, std::string(chan), std::string(name), Unknown10 != 0);
			if (e8) {
				e8->Remove_Player(Get_Unknown14());
			} else if (e4) {
				e4->Unknown_5E9160(1, Get_Unknown14());
			}
		guild:
			if (!stricmp(chan, "guild")) {
				if (sclient->Is_Guilded() && Get_Chat_Panel_Of(sclient)) {
					GuildInterface *guild = Get_Guild_Of(Get_Chat_Panel_Of(sclient)); if (guild && guild->Active) guild->Request_Member_List();  // NAME 2 builder [guild]: the chat panel's guild window (+0xE0)
				}
			}
			return(true);






		case 19:
			if (d8) {
				d8->Unknown_5DA780(Get_Unknown54());
			}
			_snprintf(buffer, sizeof(buffer), "%s is now ignoring %s.", from, text);
			sclient->Unknown_74D990(CHAT_TYPE_CONTEXT, buffer, 0);
			return(true);
		case 20:
			if (d8) {
				d8->Remove_Player(Get_Unknown54());
			}
			_snprintf(buffer, sizeof(buffer), "%s is no longer ignoring %s.", from, text);
			sclient->Unknown_74D990(CHAT_TYPE_CONTEXT, buffer, 0);
			return(true);
		case 21:
			if (dc) {
				dc->Add_Friend(Get_Unknown54(), Get_Unknown64());
			}
			_snprintf(buffer, sizeof(buffer), "%s is now friends with %s.", from, text);
			sclient->Unknown_74D990(CHAT_TYPE_CONTEXT, buffer, 0);
			return(true);
		case 22:
			if (dc) {
				dc->Remove_Player(Get_Unknown54());
			}
			_snprintf(buffer, sizeof(buffer), "%s is no longer friends with %s.", from, text);
			sclient->Unknown_74D990(CHAT_TYPE_CONTEXT, buffer, 0);
			return(true);
		case 27:
			_snprintf(buffer, sizeof(buffer), "%s has been gagged by GM %s.", text, name);
			sclient->Unknown_74D990(CHAT_TYPE_CONTEXT, buffer, 0);
			return(true);
		case 28:
			_snprintf(buffer, sizeof(buffer), "GM %s has removed the gag on %s.", name, text);
			sclient->Unknown_74D990(CHAT_TYPE_CONTEXT, buffer, 0);
			return(true);
		case 12:
			_snprintf(buffer, sizeof(buffer), "[%s] %s invited %s.", chan, from, text);
			break;
		case 13:
			_snprintf(buffer, sizeof(buffer), "[%s] %s uninvited %s.", chan, from, text);
			break;
		case 16:
			if (e4 && Get_State_Of(e4) == 1) {
				e4->Unknown_5E9160(1, Get_Unknown54());
			}
			if (e8) {
				e8->Remove_Player(Get_Unknown54());
			}
			_snprintf(buffer, sizeof(buffer), "[%s] %s banned %s.", chan, from, text);
			break;
		case 17:
			_snprintf(buffer, sizeof(buffer), "[%s] %s unbanned %s.", chan, from, text);
			break;
		case 18:
			if (e4 && Get_State_Of(e4) == 1) {
				e4->Unknown_5E9160(1, Get_Unknown54());
			}
			if (e8) {
				e8->Remove_Player(Get_Unknown54());
			}
			_snprintf(buffer, sizeof(buffer), "[%s] %s kicked %s.", chan, from, target);
			break;
		case 14:
			_snprintf(buffer, sizeof(buffer), "[%s] %s gagged %s.", chan, from, text);
			break;
		case 15:
			_snprintf(buffer, sizeof(buffer), "[%s] %s ungagged %s.", chan, from, text);
			break;
		case 23:
			panel->Unknown_5679A0(23, std::string(chan), std::string(target), Unknown10 != 0);
			if (*from) {
				_snprintf(buffer, sizeof(buffer), "[%s] %s added %s to the channel owner list.", chan, from, target);
			} else {
				_snprintf(buffer, sizeof(buffer), "[%s] The system has added %s to the channel owner list.", chan, target);
			}
			break;
		case 24:
			panel->Unknown_5679A0(24, std::string(chan), std::string(target), Unknown10 != 0);
			if (*from) {
				_snprintf(buffer, sizeof(buffer), "[%s] %s removed %s from the channel owner list.", chan, from, target);
			} else {
				_snprintf(buffer, sizeof(buffer), "[%s] The system has removed %s from the channel owner list.", chan, target);
			}
			break;
		case 9:
			panel->Unknown_5679A0(9, std::string(chan), std::string(""), Unknown10 != 0);
			_snprintf(buffer, sizeof(buffer), "[%s] New Channel Created.", chan);
			if (sclient->LineDisplay) {
				char line[128];
				_snprintf(line, sizeof(line), "You have joined channel %s", chan);
				sclient->LineDisplay->Add_Line_7(line, 3000, "MessageLine");
			}
			break;
		case 25:
			_snprintf(buffer, sizeof(buffer), "Only members of your Friends List may see if you are online.");
			sclient->Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, buffer, 0);
			return(true);
		case 26:
			_snprintf(buffer, sizeof(buffer), "All players may see you on their Friends List.");
			sclient->Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, buffer, 0);
			return(true);
		default:
			return(true);
	}
	if (buffer[0]) {
		if (!stricmp(chan, "General")) {
			sclient->Unknown_74D990(CHAT_TYPE_GENERAL_CHANNEL, buffer, 0);
		} else if (!stricmp(chan, "Out of Context")) {
			sclient->Unknown_74D990(CHAT_TYPE_OOC_CHANNEL, buffer, 0);
		} else if (!stricmp(chan, "Market")) {
			sclient->Unknown_74D990(CHAT_TYPE_MARKET_CHANNEL, buffer, 0);
		} else if (!stricmp(chan, "New Players")) {
			sclient->Unknown_74D990(CHAT_TYPE_NEWBIE_CHANNEL, buffer, 0);
		} else if (atoi(chan) > 0) {
			sclient->Unknown_74D990(CHAT_TYPE_PRIVATE_CHANNEL, buffer, 0);
		} else if (!stricmp(chan, "Terran") || !stricmp(chan, "Jenquai") || !stricmp(chan, "Progen")) {
			sclient->Unknown_74D990(CHAT_TYPE_RACE_CHANNEL, buffer, 0);
		} else {
			sclient->Unknown_74D990(CHAT_TYPE_CLASS_CHANNEL, buffer, 0);
		}
	}
	return(true);
}

// 0x73CC30 (out of line: defined after their caller)
const std::string &ClientChatEventPacketClass::Get_Unknown14()
{
	return(Unknown14);
}

// 0x73CC50 (byte-identical, D99: too short for the matcher; proven once its caller 0x73B150 is exact)
const std::string &ClientChatEventPacketClass::Get_Unknown54()
{
	return(Unknown54);
}

// 0x73CC70 (byte-identical, D99: too short for the matcher; proven once its caller 0x73B150 is exact)
const std::string &ClientChatEventPacketClass::Get_Unknown64()
{
	return(Unknown64);
}







































































// The cases and the default reach the one exit (0x73D01A) by goto, only the FAIL_IF and !panel returns are returns (their own tails as the client's); the 8 size() reads are dead: VC6's inline budget (the client calls _Ucopy out of line in each case's vector copy)
// 0x73CC90
bool ClientChatListPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ClientChatListPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!sclient) return(true);
	ChatPanelInterface *panel = sclient->ChatPanel.Peek();
	if (!panel) return(true); Unknown20.size(); Unknown20.size(); Unknown20.size(); Unknown20.size(); Unknown20.size(); Unknown20.size(); Unknown20.size(); Unknown20.size();	// device (D302): dead-read x8, holds 0x73CC90 (DV2 2026-12-09: without them res 43, frame 0xC against 8, vector copy constructor 0x73F950 / _Ucopy 0x47E480 inlined at other cases than the client's; empty() in the names test and a by-value names copy do not stand for them)
	switch (Unknown0C) {
		case 0: {
			FriendsInterface *friends = panel->UnknownDC; if (friends) { friends->Unknown_5913E0(Unknown20, Unknown30); goto done; } }  // NAME 2 builder
			break;
		case 1: {
			PlayerOptionsInterface *d8 = panel->UnknownD8; if (d8) { d8->Unknown_5DA600(Unknown20); goto done; } }
			break;
		case 3: {
			RadioListInterface *e4 = panel->UnknownE4; if (e4 && e4->State == 0) { e4->Set_Channel_List(0, Unknown20); goto done; } }  // NAME 2 builder
			break;
		case 2: {
			RadioListInterface *e4 = panel->UnknownE4; RadioAdminInterface *e8 = panel->UnknownE8; if (e4 && e4->State == 1) { e4->Set_Channel_List(1, Unknown20); goto done; }  // NAME 2 builder [e8 2]
			if (e8) { e8->Set_Member_List(Unknown20); goto done; } }
			break;
		default:
			goto done;
	}
	switch (Unknown0C) {
		case 0: sclient->Unknown_74D990(CHAT_TYPE_DEBUG, "Friends:", 0); break;
		case 1: sclient->Unknown_74D990(CHAT_TYPE_DEBUG, "Ignored:", 0); break;
		case 2: sclient->Print(0x17, "Members of channel %s:", Unknown10.c_str()); break;
		case 3: sclient->Unknown_74D990(CHAT_TYPE_DEBUG, "Active channels:", 0); break;
		case 4: sclient->Unknown_74D990(CHAT_TYPE_DEBUG, "Current channels:", 0); break;
	}
	{ std::vector<std::string> &names = Unknown20; if (names.size() != 0) {
		for (std::vector<std::string>::iterator it = names.begin(); it != names.end(); it++) {
			sclient->Unknown_74D990(CHAT_TYPE_DEBUG, (char *)it->c_str(), 0);
		}
	} else {
		sclient->Unknown_74D990(CHAT_TYPE_DEBUG, "<none>", 0);
	} }
done:	return(true);
}















































// chat_defs.cpp (app\common): the text of a chat error code into a buffer (Value_To_String 0x830AA0)
#include "..\common\chat_defs.h"

// 0x73D170
bool ClientChatErrorPacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ClientChatErrorPacketClass::Process_Packet()");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!sclient) return(true);
	ChatPanelInterface *panel = sclient->ChatPanel.Peek();
	if (!panel) return(true);
	const char *name = Unknown14.c_str();
	const char *channel = Unknown24.c_str();
	const char *other = Unknown34.c_str();
	char buffer[256];
	char error[256];
	buffer[0] = 0;
	_snprintf(buffer, sizeof(buffer), "");
	if (Unknown0C) {
		Value_To_String(error, sizeof(error), (ChatErrorType)Unknown0C);
		switch (Unknown10) {
			case 2:
				if (!stricmp(error, "is_gagged")) {
					_snprintf(buffer, sizeof(buffer), "Chat disabled. You have been gagged by a GM");
				} else {
					_snprintf(buffer, sizeof(buffer), "Could not speak locally. (%s)", error);
				}
				break;
			case 0:
				if (!stricmp(error, "is_gagged")) {
					_snprintf(buffer, sizeof(buffer), "Chat disabled. You have been gagged by a GM");
				} else {
					_snprintf(buffer, sizeof(buffer), "Could not speak on %s. (%s)", channel, error);
				}
				break;
			case 1:
				if (Unknown0C == 4) {
					_snprintf(buffer, sizeof(buffer), "%s is not online at this time.", name);
				} else {
					_snprintf(buffer, sizeof(buffer), "Could not broadcast to %s. (%s)", name, error);
				}
				break;
			case 3: _snprintf(buffer, sizeof(buffer), "Could not broadcast to all. (%s)", error); break;
			case 4: _snprintf(buffer, sizeof(buffer), "Could not insert channel %s. (%s)", channel, error); break;
			case 5: _snprintf(buffer, sizeof(buffer), "Could not remove channel %s. (%s)", channel, error); break;
			case 6:
				if (Unknown0C == 12) {
					panel->On_Chat_Error(Unknown0C);
				} else if (Unknown0C == 13) {
					panel->On_Chat_Error(Unknown0C);
				} else if (Unknown0C == 10) {
					panel->On_Chat_Error(Unknown0C);
					_snprintf(buffer, sizeof(buffer), "You have been banned from entering channel: %s", channel);
				} else if (strnicmp(channel, "Sector", 6)) {
					panel->On_Chat_Error(2);
					_snprintf(buffer, sizeof(buffer), "Could not enter channel %s. (%s)", channel, error);
				}
				break;
			case 7: _snprintf(buffer, sizeof(buffer), "Could not exit channel %s. (%s)", channel, error); break;
			case 10:
				if (Unknown0C == 7) {
					_snprintf(buffer, sizeof(buffer), "%s is already on your ignore list.", name);
				} else if (Unknown0C == 17) {
					_snprintf(buffer, sizeof(buffer), "You cannot ignore yourself.", name);
				} else {
					_snprintf(buffer, sizeof(buffer), "Could not add %s to your ignore list. (%s)", name, error);
				}
				break;
			case 11: _snprintf(buffer, sizeof(buffer), "Could not remove %s from your ignore list. (%s)", name, error); break;
			case 8:
				if (Unknown0C == 7) {
					_snprintf(buffer, sizeof(buffer), "%s is already on your friend list.", name);
				} else if (Unknown0C == 17) {
					_snprintf(buffer, sizeof(buffer), "You cannot add yourself to the friend list.", name);
				} else {
					_snprintf(buffer, sizeof(buffer), "Could not add %s to your friend list. (%s)", name, error);
				}
				break;
			case 9: _snprintf(buffer, sizeof(buffer), "Could not remove %s from your friend list. (%s)", name, error); break;
			case 12: _snprintf(buffer, sizeof(buffer), "Could not invite %s to %s. (%s)", name, channel, error); break;
			case 13: _snprintf(buffer, sizeof(buffer), "Could not invite %s to %s. (%s)", name, channel, error); break;
			case 14: _snprintf(buffer, sizeof(buffer), "Could not ban %s from %s. (%s)", other, channel, error); break;
			case 15: _snprintf(buffer, sizeof(buffer), "Could not unban %s from %s. (%s)", other, channel, error); break;
			case 16:
				if (!stricmp(error, "already")) {
					_snprintf(buffer, sizeof(buffer), "That person is already gagged on %s.", channel);
				} else {
					_snprintf(buffer, sizeof(buffer), "Could not gag %s on %s. (%s)", name, channel, error);
				}
				break;
			case 17: _snprintf(buffer, sizeof(buffer), "That person is not gagged on %s", channel); break;
			case 31: _snprintf(buffer, sizeof(buffer), "You do not have permission to GM Gag"); break;
			case 32: _snprintf(buffer, sizeof(buffer), "You do not have permission to GM Ungag"); break;
			case 20: _snprintf(buffer, sizeof(buffer), "Could not kick %s from %s. (%s)", name, channel, error); break;
			case 18: _snprintf(buffer, sizeof(buffer), "Could not add %s as owner of channel %s. (%s)", name, channel, error); break;
			case 19: _snprintf(buffer, sizeof(buffer), "Could not remove %s as owner of channel %s. (%s)", name, channel, error); break;
			case 21: _snprintf(buffer, sizeof(buffer), "Could not set access on channel %s. (%s)", channel, error); break;
			case 22: _snprintf(buffer, sizeof(buffer), "Could not set password on channel %s. (%s)", channel, error); break;
			default: _snprintf(buffer, sizeof(buffer), "ERROR: error handling unknown request %d (%s)", Unknown10, error); break;
		}
		if (buffer[0]) {
			sclient->Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, buffer, 0);
		}
	} else {
		switch (Unknown10) {
			case 3: _snprintf(buffer, sizeof(buffer), "Message sent to all users."); break;
			case 5: _snprintf(buffer, sizeof(buffer), "Removed channel %s.", channel); break;
			case 21: _snprintf(buffer, sizeof(buffer), "Set channel %s access to %s.", channel, other); break;
			case 22:
				_snprintf(buffer, sizeof(buffer), "A password has been set for channel %s.", channel);
				SoundLibrary::Play_2D_Sound("success_1.wav", 2);
				break;
			case 20: _snprintf(buffer, sizeof(buffer), "Kicked %s from channel %s.", name, channel); break;
		}
		if (buffer[0]) {
			sclient->Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, buffer, 0);
		}
	}
	return(true);
}





































































// 0x73DAA0
bool CTAResponsePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("CTAResponsePacketClass::Process_Packet");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!sclient) return(true);
	if (sclient->Is_In_Space()) {
		return(true);
	}

	FAIL_IF(!sclient->MainView) return(true);
	GroupInterface *group_interface = sclient->MainView->Group;

	FAIL_IF(!group_interface) return(true);
	switch (RequestType) {
		case 13:
			break;
		case 14:
			sclient->Unknown13C0 = false;
			if (!sclient->Is_Group_Leader()) {
				group_interface->Unknown_5981B0();
			}
			break;
		case 15:
			sclient->Unknown13C0 = true;
			if (!sclient->Is_Group_Leader()) {
				group_interface->Unknown_598200(true);
			}
			break;
		case 17:
			group_interface->Unknown_5982A0(AvatarID);
			break;
		default:













			G_ASSERT(false);
			break;
	}
	return(true);
}
// 0x73DC60
bool ConfirmedActionOfferPacket::Process_Packet(void *instance)
{
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!sclient) return(true);
	sclient->Unknown_74E710(Message, ID, Type);
	return(true);
}

// 0x73DCB0
bool ConfirmedActionTimeoutPacket::Process_Packet(void *instance)
{
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!sclient) return(true);
	sclient->Unknown_74EB00(Type, ID);
	return(true);
}


// 0x73DD00
bool GuildSimpleSectorClientPacket::Process_Packet(void *instance)
{
	WWPROFILE("GuildSimpleSectorClientPacket::Process_Packet");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!sclient) return(true);
	std::string text;
	switch (Type) {
		case 0:
			text = "Are you sure you want to create a guild named '";
			text += OptionalParam;
			text += "'?";
			sclient->Unknown_74E580(text.c_str(), "GUILD_LEADER_CONFIRM", OptionalParam.c_str());
			break;
		case 1:
			text = "Are you sure you want to promote ";
			text += OptionalParam;
			text += "?";
			sclient->Unknown_74E580(text.c_str(), "GUILD_PROMOTE_CONFIRM", OptionalParam.c_str());
			break;
		case 3:
			text = "Are you sure you want ";
			text += OptionalParam;
			text += " to become the guild leader?";
			sclient->Unknown_74E580(text.c_str(), "GUILD_NEWLEADER_CONFIRM", OptionalParam.c_str());
			break;
		case 5:
			text = "Are you sure you want to demote ";
			text += OptionalParam;
			text += "?";
			sclient->Unknown_74E580(text.c_str(), "GUILD_DEMOTE_CONFIRM", OptionalParam.c_str());
			break;
		case 7:
			text = "Are you sure you want to remove ";
			text += OptionalParam;
			text += " from the guild?";
			sclient->Unknown_74E580(text.c_str(), "GUILD_REMOVE_CONFIRM", OptionalParam.c_str());
			break;
		case 9:
			text = "Are you sure you want to leave the guild?";
			sclient->Unknown_74E580(text.c_str(), "GUILD_LEAVE_CONFIRM", OptionalParam.c_str());
			break;
		case 11:
			text = "Are you sure you want to disband your whole guild?";
			sclient->Unknown_74E580(text.c_str(), "GUILD_DISBAND_CONFIRM", OptionalParam.c_str());
			break;
		case 13:
			text = "Are you sure you want to disband '";
			text += OptionalParam;
			text += "'?";
			sclient->Unknown_74E580(text.c_str(), "GUILD_GM_DISBAND_CONFIRM", OptionalParam.c_str());
			break;
		case 16:
			text = "Are you sure you want to remove '";
			text += OptionalParam;
			text += "' from their guild?";
			sclient->Unknown_74E580(text.c_str(), "GUILD_GM_REMOVE_CONFIRM", OptionalParam.c_str());
			break;
		case 18:
			text = "Are you sure you want to promote '";
			text += OptionalParam;
			text += "' within their guild?";
			sclient->Unknown_74E580(text.c_str(), "GUILD_GM_PROMOTE_CONFIRM", OptionalParam.c_str());
			break;
		case 20:
			text = "Are you sure you want to demote '";
			text += OptionalParam;
			text += "' within their guild?";
			sclient->Unknown_74E580(text.c_str(), "GUILD_GM_DEMOTE_CONFIRM", OptionalParam.c_str());
			break;
		default:














			G_ASSERT(0);
			break;
	}
	return(true);
}



// 0x73E720
bool GuildRecruitConfirmSectorPacket::Process_Packet(void *instance)
{
	WWPROFILE("GuildRecruitConfirmSectorPacket::Process_Packet");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!sclient) return(true);
	std::string text = InviterName;
	text += " is inviting you to join ";
	text += GuildName;
	text += ". Do you accept?";
	sclient->Unknown_74E580(text.c_str(), "GUILD_RECRUIT_CONFIRM", InviterName.c_str());
	return(true);
}
#include "..\shared\symbol_substitution.h"
#include "..\common\guild_strings.h"	// Get_Guild_Message_Text / Get_Guild_Message_Sound (0x83D900 / 0x83D970): a guild message's text and sound, by type

// 0x73E9E0
bool GuildMessageSectorPacket::Process_Packet(void *instance)
{
	WWPROFILE("GuildMessageSectorPacket::Process_Packet");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!sclient) return(true);
	SymbolTableClass symbols;
	symbols.Add_Symbol("OtherName", OtherName);
	symbols.Add_Symbol("GuildName", GuildName);
	std::string text(Get_Guild_Message_Text(MessageType));
	Substitute_Symbols(text, symbols);
	sclient->Unknown_74DFF0(8, text.c_str(), MessageType, 0);
	if (Get_Guild_Message_Sound(MessageType)) {
		SoundLibrary::Play_2D_Sound(Get_Guild_Message_Sound(MessageType), 2);
	}
	return(true);
}








// 0x73ED40
bool GuildPlayerPermissionsPacket::Process_Packet(void *instance)
{
	WWPROFILE("GuildPlayerPermissionsPacket::Process_Packet");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!sclient) return(true);
	sclient->Unknown_7517E0(Unknown0C, Unknown10, Unknown14, Unknown18);
	return(true);
}



// 0x73EE20
bool GuildRankNamesSectorPacket::Process_Packet(void *instance)
{
	WWPROFILE("GuildRankNamesSectorPacket::Process_Packet");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!sclient) return(true);
	sclient->Unknown_751850(Ranks);
	return(true);
}

#include "..\packets\pkgmviewmissionlog.h"
#include "..\packets\pkgmeditplayerinventory.h"
// the GM tools' interfaces the GM packets make (InterfaceMemberClass objects; their files unknown), declared as far as the handlers call them
#include "ui_gm_view_missions.h"	// the GM tools' mission log window (GM_VIEW_MISSION_LOG 235 makes it)
#include "ui_gm_edit_inv.h"	// the GM tools' player inventory window (GM_EDIT_PLAYER_INVENTORY 234 makes it)
// 0x73EEF0
bool GuildGMRenameConfirmSectorPacket::Process_Packet(void *instance)
{	WWPROFILE("GuildGMRenameConfirmSectorPacket::Process_Packet"); SpaceClientClass *sclient = (SpaceClientClass *)instance;	// (one line: the FAIL_IF sits on the client's line 3357)
	FAIL_IF(!sclient) return(true);
	std::string text("Are you sure you want to rename '");
	text += OldGuildName;
	text += "' to '";
	text += NewGuildName;
	text += "'?";
	sclient->Unknown_74E580(text.c_str(), "GUILD_GM_RENAME_CONFIRM", "");
	return(true);
}



// 0x73F1F0
bool GMViewMissionLogPacketClass::Process_Packet(void *instance)
{
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(sclient == 0) return(true);
	GMViewMissionsInterfaceClass *ui = new GMViewMissionsInterfaceClass(sclient);  // NAME 2 builder [ui 2]
	ui->One_Time();
	if (sclient->Is_In_Space()) ui->Change_View(sclient->StarbaseView, 1); else ui->Change_View(sclient->MainView, 1);
	ui->Set_Mission_List(Unknown0C, &Strings);
	return(true);
}









// 0x73F2E0
bool GMEditPlayerInventoryPacketClass::Process_Packet(void *instance)
{
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(sclient == 0) return(true);
	GMEditInvInterfaceClass *ui = new GMEditInvInterfaceClass(sclient);  // NAME 2 builder [ui 2]
	ui->One_Time();
	if (sclient->Is_In_Space()) ui->Change_View(sclient->StarbaseView, 1); else ui->Change_View(sclient->MainView, 1);
	ui->Set_Inventory(Unknown0C, &Strings);
	return(true);
}







// 0x73F3D0
bool ReferralPointsAvailablePacketClass::Process_Packet(void *instance)
{
	WWPROFILE("ReferralPointsAvailablePacketClass::Process_Packet");
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!sclient) return(true);
	sclient->Unknown_751460(PointsTotal, PointsSpent);
	return(true);
}

// 0x73F4B0
bool RecustomizeShipStartPacketClass::Process_Packet(void *instance)
{
	SpaceClientClass *sclient = (SpaceClientClass *)instance;

	FAIL_IF(!sclient) return(true);
	StarbaseShipCustomizeInterface *ship_ui = sclient->StarbaseView->ShipUI.Peek();	// NAME 2 builder: what it holds

	FAIL_IF(!ship_ui) return(true);
	ship_ui->Start_Recustomize(&Desc, &Cost, Unknown1A4, Unknown1A8, Unknown1AC, Unknown1B0);
	return(true);
}

// 0x73F570
bool RecustomizeAvatarStartPacketClass::Process_Packet(void *instance)
{
	SpaceClientClass *sclient = (SpaceClientClass *)instance;

	FAIL_IF(!sclient) return(true);
	StarbaseAvatarCreationInterface *avatar_ui = sclient->StarbaseView->AvatarUI.Peek();	// NAME 2 builder: what it holds

	FAIL_IF(!avatar_ui) return(true);
	avatar_ui->Set_Recustomization_Cost(Cost);
	return(true);
}

// 0x73F5F0
bool RecustomizeAvatarUpdatePacketClass::Process_Packet(void *instance)
{
	SpaceClientClass *sclient = (SpaceClientClass *)instance;
	FAIL_IF(!sclient) return(true);
	StarbaseInterface *starbase = (StarbaseInterface *)sclient->StarbaseView->Get_Starbase().Peek();	// NAME 2 builder: what it holds
	starbase->Unknown_6437A0(Unknown118, &Desc);
	return(true);
}

/*
**	Reconstruction notes
**
**	cpacket.cpp holds the client side of the packets: each class's VirtualPacketClass slot +0x08 override,
**	Process_Packet(void *), which SpaceClientClass::Process_Packets 0x7427C0 calls with the SpaceClientClass (a true
**	return deletes the packet). The client's handlers are 0x7333B0-0x73F680 (99 classes, 109
**	functions with the helpers); the classes are declared in app\packets (their own headers or
**	pk_classes.h), the bodies are here with this file's __FILE__. The profile labels (WWPROFILE) are the
**	client's strings. Rebuilt so far (D90 9d): the handlers that set a field on SpaceClientClass or call one of its
**	methods, or reach another file's object through it (the views, the line display, the jobs, talk tree
**	and cockpit interfaces, co_data.cpp's per-object records); the rest stay unbuilt (udpreplay's
**	pk_ctor_stubs.cpp stands in for them). Other files' classes are declared here only as far as the
**	handlers call them. Where the client loads a packet field or a member chain into registers before
**	the pushes, the source reads it through an inline accessor (the line display's fields, the views'
**	+0x34, the main view's +0x13C).
**	Some handlers reach SpaceClientClass through ClientClass slot +0x18 (SpaceClientClass's returns this).
**	The profile names of VerbUpdate / VerbList (0x7388B0, 0x7387F0: '...::Process_Packet()') and GalaxyMap
**	(0x73AC60: '...::Process_Packet(void * instance)') are the client's strings (relocaudit.py, run 2026-11-21 PRESET).
*/
