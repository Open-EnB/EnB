// radar_system.cpp: the pass over the client's objects each frame, for the gutter and the starmap (0x7BC770-0x7BDE19); notes at the end
#include <string>
#include "radar_system.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "co_data.h"
#include "radar_data.h"
#include "gutter_data.h"
#include "starmap_data.h"
#include "gutter_radar.h"
#include "mouse_targeting.h"
#include "radar_system_data_cache.h"
#include "nav_list_builder.h"
#include "map_pip.h"
#include "starmap_pip.h"
#include "option.h"
#include "targeting.h"
#include "wwmath.h"
#include "rendobj.h"
#include "..\audio\soundlib.h"
#include "scene.h"
#include "..\common\unknown_navlist.h"
#include "..\shared\g_assert.h"
#include "..\shared\auxdata\auxdata.h"
#include "..\shared\auxdata\delta_template.h"
#include "aux_group_ship.h"	// the group family first (0x7BDE30 / 0x7BDEA0 number its types first)
// starmap_pip.cpp's window (what the PDA's 0x7C8DB0 returns): starmap_pip.h's StarmapPIPClass
#include "..\shared\auth_product.h"






template<class C> inline C *Unknown_Find_Valid(DeltaContainer *root, const AuxDataName &name) { C *t = Unknown_Find_Field<C>(root, name); if (t && t->Unknown70) return(t); return(NULL); }	// NAME 1: neutral (D10): as avatar_pip.cpp's

// @0x7BC770
RadarSystemClass::RadarSystemClass(SpaceClientClass *client) :
	Client(client),
	Hover(this),
	Target(this),
	WarpPath(NULL),
	TargetPath(NULL),
	ScanRange(0.0f),
	GutterCount(0),
	Unknown4C(false),
	ShowObjectNames(false)
{














	G_ASSERT(Client);
	WarpPath = new NavigationListBuilder(client);
	TargetPath = new NavigationListBuilder(client);
}

// @0x7BC930
RadarSystemClass::~RadarSystemClass()
{
	delete WarpPath;
	WarpPath = NULL;
	delete TargetPath;
	TargetPath = NULL;
	Client = NULL;
}

// @0x7BCA40
void RadarSystemClass::Clear_Paths(bool arg)
{
	WarpPath->Clear();
	TargetPath->Clear();
}

// NOT EXACT: shape (27 masked rows: loop 2 as if (node) do { } while (node) with the invalid-position path sharing the loop-end advance gives the client's allocation (gutter in ebx and no zero register, the !rdata advance apart and joining at the store); the client has a third copy of the advance on the invalid-position path (0x7BCD22, 10 rows, node kept in edi), keeps node in edi from its definition where ours has esi and reloads at the loop head, and tests edi at the loop condition; with the third advance written out (node = node->Next_Valid(); continue;) the zero register comes back in ebx (68 rows as do-while, 73 as while))
// @0x7BCA70
void RadarSystemClass::Unknown_7BCA70(GutterRadarClass *gutter, StarmapPIPClass *starmap, const RefCountPtr<RefCountClass> &scene)
{
	GutterCount = 0;
	if (!gutter && !starmap) {
		return;
	}
	ClientObjectClass *avatar = Client->Get_Avatar();







	FAIL_IF(!avatar) return;
	DeltaTemplateClass<int> *range = Unknown_Find_Valid<DeltaTemplateClass<int> >((DeltaContainer *)avatar->AuxData, "ScanRange");
	if (range) {
		ScanRange = (float)range->Value;
	} else {
		ScanRange = 0.0f;
	}
	RadarSystemDataCacheClass data_cache(avatar, 0.0f);	// NAME 3 agree qwen+sonnet; was entry
	Vector3 avatar_pos = avatar->Unknown_24();
	avatar->Get_Radius();
	MouseTargeting mouse_target(Target);
	bool on_starmap = (starmap && starmap->Is_Visible()) ? true : false;
	if (Unknown4C != on_starmap) {
		Unknown4C = on_starmap;
		Set_Hover(NULL);
	}
	if (gutter) {
		gutter->Set_Targets(Target, Hover, Unknown4C ? NULL : &mouse_target);
	}
	if (starmap) {
		starmap->Unknown_7C0440(Hover, Unknown4C ? &mouse_target : NULL);
	}
	HashNodeClass<ClientObjectClass *> *node = Client->ObjectList.First_Valid();
	if (ShowObjectNames && gutter && !Unknown4C) {
		while (node) {
			ClientObjectClass *co = node->Get_Record();
















			FAIL_IF(!co) continue;
			data_cache.Set_Object(co);
			bool hidden = !data_cache.Get_Is_Targetable(); if (hidden) {
				gutter->Update(&data_cache);
				GutterDataClass *gdata = data_cache.Get_Gutter_Data(false);
				if (gdata) {
					gdata->Remove_From_Scene();
				}
			}
			node = node->Next_Valid();
		}
		node = Client->ObjectList.First_Valid();
	}
	if (node) do {
		ClientObjectClass *co = node->Get_Record();











		FAIL_IF(!co) continue;
		data_cache.Set_Object(co);
		bool valid = data_cache.Get_Is_Targetable();
		if (co->Unknown_24().Is_Valid() && valid) {



			Unknown_7BDD50(data_cache, scene);
			bool show_gutter = (gutter && Should_Show_In_Gutter(data_cache));
			GutterDataClass *gdata = data_cache.Get_Gutter_Data(show_gutter);
			bool label = Should_Show_On_Starmap(data_cache);
			bool show_starmap = (starmap && label);
			StarmapDataClass *sdata = data_cache.Get_Starmap_Data(label);
			if (show_gutter || show_starmap) {
				RadarDataClass *rdata = data_cache.Get_Radar_Data(true);


























				FAIL_IF(!rdata) {
					node = node->Next_Valid();
					continue;
				}
				rdata->Update_Color();
			}
			if (show_gutter) {
				gutter->Update(&data_cache);
				GutterCount++;
			} else if (gdata) {
				gdata->Remove_From_Scene();
			}
			if (show_starmap) {
				starmap->Update_Object(&data_cache);
			} else if (sdata) {
				sdata->Remove_From_Scene();
			}
		}
		node = node->Next_Valid();
	} while (node);


	if (mouse_target.Get_Target() && (Client->Get_Avatar()->Get_Game_ID() == mouse_target.Get_Target()->Get_Game_ID())) {
		Set_Hover(NULL);
	} else {
		Set_Hover(mouse_target.Get_Target());
	}
	if (gutter) {
		gutter->Clear_Mouse_Target();
	}
	if (starmap) {
		starmap->Unknown_7C0910(Target, WarpPath, TargetPath);
	}
	if (ShowObjectNames) {
		ClientObjectClass *target = mouse_target.Get_Target();
		static ClientObjectClass *last;
		if (target && last != target) {
			last = target;
			std::string text;
			target->Get_Display_Name(text);
			text += ": RenderObjName: ";
			RenderObjClass *robj = target->RenderObject;
			if (robj) {
				if (robj->Get_Name()) {
					text += robj->Get_Name();
				} else if (robj->Get_Base_Model_Name()) {
					text += robj->Get_Base_Model_Name();
				} else text += "No Name";
			} else text += "No Render Object";

			Client->Unknown_74D990(0x17, (char *)text.c_str(), 0);
		}
	}
}

// @0x7BD4C0
ClientObjectClass *RadarSystemClass::Get_Next_Starmap_Object()
{
	HashNodeClass<ClientObjectClass *> *node;
	if (Target) {
		node = Client->ObjectList.Find(((ClientObjectClass *)Target)->Get_Game_ID())->Next_Valid();
	} else {
		node = Client->ObjectList.First_Valid();
	}
	while (node) {
		ClientObjectClass *co = node->Get_Record();
























		FAIL_IF(!co) return(NULL);
		StarmapDataClass *sdata = Get_Starmap_Data(co, false);
		if (sdata && sdata->Is_In_Scene()) {
			return(co);
		}
		node = node->Next_Valid();
	}
	return(NULL);
}

// @0x7BD5D0
ClientObjectClass *RadarSystemClass::Get_Previous_Starmap_Object()
{
	HashNodeClass<ClientObjectClass *> *node;
	if (Target) {
		node = Client->ObjectList.Find(((ClientObjectClass *)Target)->Get_Game_ID())->Prev_Valid();
	} else {
		node = Client->ObjectList.Last_Valid();
	}
	while (node) {
		ClientObjectClass *co = node->Get_Record();









		FAIL_IF(!co) return(NULL);
		StarmapDataClass *sdata = Get_Starmap_Data(co, false);
		if (sdata && sdata->Is_In_Scene()) {
			return(co);
		}
		node = node->Prev_Valid();
	}
	return(NULL);
}


// @0x7BD6E0
void RadarSystemClass::Set_Target(ClientObjectClass *target)
{
	if (target == Target) {
		return;
	}
	WarpPath->Clear();
	if (Target) {
		RadarDataClass *rdata = Get_Radar_Data(Target, false);
		if (rdata) {
			rdata->Unknown_7BB8C0(0);
		}
	}
	Target = target;
	if (target) {
		RadarDataClass *rdata = Get_Radar_Data(Target, true);














		FAIL_IF(!rdata) {
			Target = NULL;
			return;
		}
		if ((ClientObjectClass *)Target == (ClientObjectClass *)Hover) {
			Set_Hover(NULL);
		}
		rdata->Unknown_7BB8C0(2);
		GutterDataClass *gdata = Get_Gutter_Data(Target, false);
		if (gdata) {
			gdata->Set_Click_Indicator(false, NULL);
		}
		if (!TargetPath->Contains(((ClientObjectClass *)Target)->Get_Game_ID(), true)) {
			int mode = Client->Get_Mode();
			if (mode == 1) {
				if (!WarpPath->Unknown_7B7C80(Client->Get_Avatar(), Target)) {
					SoundLibrary::Play_2D_Sound("starmap_path_statement_1.wav", 2);
				}
			} else if (!WarpPath->Build_Path(ScanRange, Client->Get_Avatar(), Target)) {
				SoundLibrary::Play_2D_Sound("starmap_path_statement_1.wav", 2);
			}
		}
	}
}

// @0x7BD860
void RadarSystemClass::Set_Hover(ClientObjectClass *hover)
{
	if (hover == Hover) {
		return;
	}
	if (Hover) {
		RadarDataClass *rdata = Get_Radar_Data(Hover, false);
		if (rdata) {
			rdata->Unknown_7BB8C0(0);
		}
	}
	Hover = hover;
	if (hover) {
		RadarDataClass *rdata = Get_Radar_Data(Hover, true);













		FAIL_IF(!rdata) {
			Hover = NULL;
			return;
		}
		rdata->Unknown_7BB8C0(1);
	}
}

// @0x7BD920
void RadarSystemClass::Unknown_7BD920(int index)
{
	SoundLibrary::Play_2D_Sound("starmap_pass_buoy_1.wav", 2);
	if (!TargetPath->Set_Current(index)) {
		TargetPath->Clear();
	}
}

// @0x7BD960
const NavigationListClass &RadarSystemClass::Get_Target_Path()
{
	return(*TargetPath);
}

// @0x7BD980
bool RadarSystemClass::Unknown_7BD980()
{
	TargetSelectClass *targeting = Client->Targeting;
	if (targeting) {
		if (targeting->Unknown10) {
			return(false);
		}
	} else {







		G_ASSERT(targeting);
	}
	TargetPath->Build_Path(ScanRange, Client->Get_Avatar(), Target);
	*WarpPath = *TargetPath;
	return(true);
}

// @0x7BDBF0
bool RadarSystemClass::Should_Show_In_Gutter(RadarSystemDataCacheClass &data_cache)
{
	if (Unknown4C && ((ClientObjectClass *)Hover == data_cache.ClientObject)) {
		return(true);
	}
	if (data_cache.ClientObject == (ClientObjectClass *)Target) {
		return(true);
	}
	if (!OptionManagerClass::Instance->Get_Bool("Show_Self_Name") && data_cache.IsPlayer) {
		return(false);
	}
	return(data_cache.Is_In_Range());
}

// @0x7BDC70
bool RadarSystemClass::Should_Show_On_Starmap(RadarSystemDataCacheClass &data_cache)
{
	ClientObjectClass *co = data_cache.ClientObject;
















	FAIL_IF(!co) return(false);
	if (data_cache.IsPlayer) {
		return(true);
	}
	if (data_cache.Get_Navigation_Data()) {
		return(true);
	}
	if (co->Unknown_6F5A40()) {
		RadarDataClass *rdata = data_cache.Get_Radar_Data(true);






		FAIL_IF(!rdata) return(false);
		int label = OptionManagerClass::Instance->Get_Int("Starmap_Label");
		if (label != 0) {
			if (label == 1) {
				return(rdata->Unknown78);
			}
			return(true);
		}
	}
	return(false);
}

// @0x7BDD50
void RadarSystemClass::Unknown_7BDD50(RadarSystemDataCacheClass &data_cache, const RefCountPtr<RefCountClass> &scene)
{
	if (data_cache.Get_Navigation_Data()) {




		ClientObjectClass *co = data_cache.ClientObject;
		FAIL_IF(!co) return;
		RenderObjClass *robj = co->RenderObject;
		if (robj) {
			if (data_cache.Is_In_Range()) {
				if (!robj->Peek_Scene()) {
					robj->Add((SceneClass *)scene.Peek());
				}
			} else if (robj->Peek_Scene()) {
				robj->Remove();
			}
		}
	}
}

// @0x7BDDF0
void RadarSystemWatchClass::Unknown_Watch_0C()
{
	ClientObjectClass *object = Object;
	if (Owner->Target == object) {
		Owner->Set_Target(NULL);
	}
	if (Owner->Hover == object) {
		Owner->Set_Hover(NULL);
	}
}

/*
**	Notes
**
**	The object: 0x7BC770 (the constructor; the client's __FILE__ 0xB9F270, G_ASSERT 'Client' at line 64) to 0x7BDE19,
**	before radar_system_data_cache.cpp's 0x7BDFC0.
*/
