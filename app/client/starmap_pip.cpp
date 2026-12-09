// Earth & Beyond client (reconstruction): the PDA's star map picture-in-picture (notes at the end)
#include <float.h>
#include <string.h>
#include <string>
#include "starmap_pip.h"
#include "radar_system.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "co_data.h"
#include "starmap_data.h"
#include "fontmanager.h"
#include "fontdatabase.h"
#include "option.h"
#include "local_interface_sort.h"
#include "intrface.h"
#include "starmap_pip_support.h"
#include "targeting.h"
#include "..\audio\soundlib.h"
#include "..\common\unknown_navlist.h"
#include "..\shared\g_assert.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\ww3d2\rendobj.h"
#include "..\..\ww3d2\scene.h"
#include "wwmath.h"
#include "..\..\ww3d2\camera.h"
#include "mouse_targeting.h"
#include "nav_list_builder.h"
#include "radar_system_data_cache.h"
#include "..\..\ww3d2\layer.h"
#include "..\shared\auxdata\permstr.h"
#include "..\shared\auth_product.h"
#include "..\shared\unknown_490900.h"	// Unknown_491550
static Vector3 CoordsColor(0.0f, 0.5f, 1.0f);		// 0xBE87A0 (0x7BF870): the avatar's or the map's position  // NAME 1: what 0x7C1C50 shows in it
static Vector3 PointerCoordsColor(0.1f, 1.0f, 0.1f);	// 0xBE87B0 (0x7BF8A0): the pointer's  // NAME 1: what 0x7C1C50 shows in it
static Vector3 TargetCoordsColor(1.0f, 0.1f, 0.1f);	// 0xBE8790 (0x7BF8D0): the target's  // NAME 1: what 0x7C1C50 shows in it
static Vector3 HoverCoordsColor(1.0f, 1.0f, 0.0f);	// 0xBE87C0 (0x7BF900): the hovered object's  // NAME 1: what 0x7C1C50 shows in it

// @0x7BF930
StarmapPIPClass::StarmapPIPClass(SpaceClientClass *client) :
	MapPIPClass(client, true),
	Unknown50(false),
	Unknown51(false),
	BaseScale(1.0f),
	ScaleMult(1.0f),
	CurMult(1.0f),
	Unknown60(0),
	Unknown68(0.0f, 0.0f, 0.0f),
	// (+0x70 is Unknown68.Z)
	MapMin(0.0f, 0.0f),
	MapMax(0.0f, 0.0f),
	MapRange_ws(0.0f, 0.0f),
	TargetPath(NULL),
	WarpPath(NULL),
	Unknown94(-1),
	Unknown98(-1),
	MouseTarget(NULL),
	TargetLabel(NULL),
	HoverLabel(NULL),
	ShowCoords(0),
	UnknownB8(1.0f),
	UnknownBC(1.0f),
	LabelMode(0)
{
	Unknown_BE67BC->Load("fc_radar.ini");
	TargetPath = new NavListLineDrawClass(Client, 0.75f, 1, Vector3(0.0f, 0.8f, 0.0f), 0.5f);
	WarpPath = new NavListLineDrawClass(Client, 0.75f, 2, Vector3(0.8f, 0.0f, 0.0f), 0.5f);
	TargetLabel = new Unknown_7C3220Class(Scene, false, 4);
	HoverLabel = new Unknown_7C3220Class(Scene, true, 4);
	XPos = Create_NEW(new FontSys("STARMAP_X_POS", 0, 0));
	YPos = Create_NEW(new FontSys("STARMAP_Y_POS", 0, 0));
	ZPos = Create_NEW(new FontSys("STARMAP_Z_POS", 0, 0));
	ShowCoords = OptionManagerClass::Instance->Get_Int("Starmap_ShowCoords");
	LabelMode = OptionManagerClass::Instance->Get_Int("Starmap_Label");
}

// @0x7BFF20
StarmapPIPClass::~StarmapPIPClass()
{
	OptionIntClass *option = OptionManagerClass::Instance->Find_Int("Starmap_ShowCoords");  // NAME 2 builder
	if (option) {
		option->Set_Value(ShowCoords);
	}
	option = OptionManagerClass::Instance->Find_Int("Starmap_Label");
	if (option) {
		option->Set_Value(LabelMode);
	}
	OptionManagerClass::Instance->Save_Options();
	Unknown_7C2280();
	delete TargetLabel;
	TargetLabel = NULL;
	delete HoverLabel;
	HoverLabel = NULL;
	delete TargetPath;
	TargetPath = NULL;
	delete WarpPath;
	WarpPath = NULL;
	Unknown_BE67BC->Unload("fc_radar.ini");
}

// @0x7C01C0
GadgetClass *StarmapPIPClass::Unknown_18()
{
	return(new StarmapGadgetClass(this));
}

// @0x7C0240
void StarmapPIPClass::Unknown_1C(bool modified)
{
	Set_Coords_Mode(ShowCoords + 1);
}

// @0x7C0260
void StarmapPIPClass::Unknown_20(bool modified)
{
	Unknown60 = Client->AvatarID;
	if (modified && Unknown50) {
		Set_Scale_Mult(0.5f);
	}
}



// @0x7C0330
void StarmapPIPClass::Unknown_24(bool modified)
{
	if (!Unknown50) {
		return;
	}
	switch (LabelMode) {
		case 0:
			LabelMode = 1;
			((SpaceClientClass *)Client->As_Space_Client())->Unknown_74D990(CHAT_TYPE_CONTEXT, "Starmap PIP will now display labels of your own ship and other group member ships only.", 0);
			break;
		case 1:
			LabelMode = 2;
			((SpaceClientClass *)Client->As_Space_Client())->Unknown_74D990(CHAT_TYPE_CONTEXT, "Starmap PIP will now display labels of all visible ships.", 0);
			break;
		case 2:
			LabelMode = 3;
			((SpaceClientClass *)Client->As_Space_Client())->Unknown_74D990(CHAT_TYPE_CONTEXT, "Starmap PIP will now display all visible labels in the sector.", 0);
			break;
		case 3:
			LabelMode = 0;
			((SpaceClientClass *)Client->As_Space_Client())->Unknown_74D990(CHAT_TYPE_CONTEXT, "Starmap PIP will now not display any labels.", 0);
			break;
	}
	OptionIntClass *option = OptionManagerClass::Instance->Find_Int("Starmap_Label");  // NAME 2 builder
	if (option) {
		option->Set_Value(LabelMode);
	}
	Update_Labels(true);
}




























































































































// NOT EXACT: order-only (residue 2): the else block's Unknown60 = 0 store sits after the saved fs load in the client;
// a named layer (the client re-takes its address) and Position through a reference (X read through the address)
// @0x7C0440
void StarmapPIPClass::Unknown_7C0440(ClientObjectClass *hover, MouseTargeting *mouse_target)
{
	FAIL_IF(MouseTarget) {
		MouseTarget = NULL;
	}
	if (!Unknown50 && !Unknown_7C1350()) {
		return;
	}
	if (Unknown51) {
		Unknown_7C1510(true);
	}
	if (!ViewportGadget->WrapPointer) {
		MouseTarget = mouse_target;
	}
	if (MouseTarget) {
		float size = Unknown_7BF630();
		LayerClass layer(Scene.Peek(), Camera.Peek()); const Vector2 &pos = ViewportGadget->Position;
		MouseTarget->Set(pos.X, pos.Y, size / ViewportSize.X, size / ViewportSize.Y, layer);
	}
	if (Unknown60) {
		ClientObjectClass *co = Client->Find_Object(Unknown60);
		if (co) {
			Vector3 pos = co->Unknown_24();
			Set_Center(pos.X, pos.Y);
		}
	} else {
		Unknown60 = 0;
	}
}













































// @0x7C0620
void StarmapPIPClass::Update_Object(RadarSystemDataCacheClass *entry)
{
	StarmapDataClass *sdata = entry->Get_Starmap_Data(true);


	FAIL_IF(!sdata) return;

	ClientObjectClass *co = sdata->Peek_Client_Object();
	FAIL_IF(!co) return;

	Vector3 pos = co->Unknown_24();
	float radius = co->Get_Radius();
	if (sdata->Update(entry, pos, Scene)) {
		Unknown_7C1280(pos, radius);
	}
	Vector3 map_pos(pos.X * CurMult, pos.Y * CurMult, 0.0f);
	Unknown_491550(&map_pos.X, &map_pos.Y);
	Vector2 position(map_pos.X - Unknown68.X, map_pos.Y - Unknown68.Y);
	Unknown_491550(&position.X, &position.Y);
	position.X = position.X / ViewportSize.X + 0.5f;
	position.Y = 0.5f - position.Y / ViewportSize.Y;
	float angle = co->Unknown_28(true).Get_Z_Rotation() - WWMATH_PI / 2.0f;
	sdata->Set_Icon_Position(map_pos, position, angle, CurMult, co->Is_Ship());
	if (MouseTarget && position.X >= 0.0f && position.X <= 1.0f && position.Y >= 0.0f && position.Y <= 1.0f) {
		MouseTarget->Test(sdata, Vector3(position.X, position.Y, -1.0f), radius * CurMult, MouseTarget->Get_Half_Size().X);
	}
}

// @0x7C0910
void StarmapPIPClass::Unknown_7C0910(ClientObjectClass *target, NavigationListBuilder *warp_path, NavigationListBuilder *target_path)
{
	if (Unknown94 != warp_path->Unknown1C) {
		Unknown94 = warp_path->Unknown1C;
		TargetPath->Set_Path(Client->Get_Avatar(), warp_path, Scene, false);
	}
	int index = warp_path->CurrentIndex;
	TargetPath->Update(index);
	if (Unknown98 != target_path->Unknown1C) {
		Unknown98 = target_path->Unknown1C;
		WarpPath->Set_Path(Client->Get_Avatar(), target_path, Scene, true);
	}
	WarpPath->Update(target_path->CurrentIndex);
	ClientObjectClass *hover = MouseTarget ? MouseTarget->Get_Target() : NULL;
	HoverLabel->Set_Object(hover);
	TargetLabel->Set_Object(target);
	Update_Labels(false);
	Unknown_7C1C50(target, hover);
	MouseTarget = NULL;
}

// @0x7C0AF0
bool StarmapPIPClass::Activate(bool on)  // NAME 2 builder
{
	if (on) {
		Unknown60 = Client->AvatarID;
	} else {
		Unknown_7C2280();
	}
	return(MapPIPClass::Activate(on));
}


// @0x7C0BC0
bool StarmapPIPClass::Unknown_04(const RefCountPtr<InterfaceMemberClass> &iface_ptr, const RefCountPtr<RenderObjClass> &vp, int arg)  // NAME 1 neutral [arg 1]
{
	if (!MapPIPClass::Unknown_04(iface_ptr, vp, arg)) {
		return(false);
	}
	XPos->Set_Sort_Level(Unknown48->Get_Sort_Level());
	YPos->Set_Sort_Level(Unknown48->Get_Sort_Level());
	ZPos->Set_Sort_Level(Unknown48->Get_Sort_Level());
	Set_Coords_Mode(ShowCoords);
	return(true);
}

// (the double compare is the client's fld X; fld Y; fcompp: a float compare gives fld X; fcomp Y)
// @0x7C0C80
bool StarmapPIPClass::Update_Viewport(const RefCountPtr<RenderObjClass> &vp)
{
	if (!MapPIPClass::Update_Viewport(vp)) {
		return(false);
	}
	Unknown68.Z = ((double)ViewportSize.X > ViewportSize.Y) ? ViewportSize.X : ViewportSize.Y;
	Unknown_7C1510(false);
	Vector3 position(Rect.Left, Rect.Bottom, 0.0f);
	XPos->Set_Position(position);
	YPos->Set_Position(position);
	ZPos->Set_Position(position);
	return(true);
}


// @0x7C0D40
bool StarmapPIPClass::Unknown_08()
{
	if (!MapPIPClass::Unknown_08()) {
		return(false);
	}
	Set_Coords_Mode(ShowCoords);
	return(true);
}


// @0x7C0D70
void StarmapPIPClass::Unknown_14()
{
	MapPIPClass::Unknown_14();
	Unknown50 = false;
	Unknown51 = false;
	if (ViewportGadget) {
		ViewportGadget->Enable(false);
	}
	Unknown48->Set_Hidden(true);
	Unknown4C->Set_Hidden(true);
	MapMin.Set(FLT_MAX, FLT_MAX);
	MapMax.Set(-FLT_MAX, -FLT_MAX);
	HoverLabel->Set_Object(NULL);
	TargetLabel->Set_Object(NULL);
	for (std::vector<Unknown_7C3220Class *>::iterator it = Labels.begin(); it != Labels.end(); it++) {
		delete *it;
	}
	Labels.clear();
}


// @0x7C0EA0
void StarmapPIPClass::Unknown_7C0EA0(bool on)
{
	if (on) {
		Unknown60 = Client->AvatarID;
		return;
	}
	Unknown60 = 0;
}






















































































































































// @0x7C0EE0
NavigationListClass *StarmapPIPClass::Unknown_7C0EE0()
{
	NavigationListClass *list;
	FAIL_IF(!WarpPath) return(NULL);
	FAIL_IF(!TargetPath) return(NULL);
	list = WarpPath->List;
	if (list && list->Get(-1)) {
		return(list);
	}
	list = TargetPath->List;
	if (list && list->Get(-1)) {
		return(list);
	}
	return(NULL);
}

















// @0x7C0FA0
bool StarmapPIPClass::Unknown_7C0FA0()
{
	if (Unknown50) {
		RadarSystemClass *radar = ((SpaceClientClass *)Client)->MainView->Radar;
		FAIL_IF(!radar) return(false);
		ClientObjectClass *hover = radar->Hover;
		if (hover && hover->Get_Game_ID() != Client->AvatarID) {
			TargetSelectClass *targeting = ((SpaceClientClass *)Client)->Targeting;





			FAIL_IF(!targeting) return(false);
			targeting->Select_Object(hover);
			SoundLibrary::Play_2D_Sound("TextClick01.wav", 2);
			return(true);
		}
	}
	return(false);
}












// @0x7C1060
bool StarmapPIPClass::Unknown_7C1060()
{
	if (!Unknown50) {
		return(false);
	}
	RadarSystemClass *radar = ((SpaceClientClass *)Client)->MainView->Radar;
	FAIL_IF(!radar) return(false);
	return((ClientObjectClass *)radar->Hover != NULL);
}














// @0x7C10D0
bool StarmapPIPClass::Unknown_7C10D0()
{
	RadarSystemClass *radar = ((SpaceClientClass *)Client)->MainView->Radar;
	FAIL_IF(!radar) return(false);
	ClientObjectClass *hover = radar->Hover;
	if (hover) {
		Unknown60 = hover->Get_Game_ID();
		return(true);
	}
	return(false);
}


// @0x7C1120
void StarmapPIPClass::Unknown_7C1120(float arg)
{
	if (Unknown50) {
		float mult = (ScaleMult + ScaleMult) * arg + ScaleMult;
		if (mult < 0.5f) {
			mult = 0.5f;
		}
		Set_Scale_Mult(mult);
	}
}

// @0x7C1200
Vector2 StarmapPIPClass::Screen_To_Map(const Vector2 &mouse)
{
	Vector2 pos((mouse.X - 0.5f) * ViewportSize.X, -((mouse.Y - 0.5f) * ViewportSize.Y));
	pos.X += Unknown68.X;
	pos.Y += Unknown68.Y;
	pos /= CurMult;
	return(pos);
}


// @0x7C1280
void StarmapPIPClass::Unknown_7C1280(const Vector3 &position, float radius)
{
	bool changed = false;
	if (position.X - radius < MapMin.X) {
		MapMin.X = position.X - radius;
		changed = true;
	}
	if (MapMax.X < position.X + radius) {
		MapMax.X = position.X + radius;
		changed = true;
	}
	if (position.Y - radius < MapMin.Y) {
		MapMin.Y = position.Y - radius;
		changed = true;
	}
	if (MapMax.Y < position.Y + radius) {
		MapMax.Y = position.Y + radius;
		changed = true;
	}
	if (changed) {
		MapRange_ws.Set(MapMax.X - MapMin.X, MapMax.Y - MapMin.Y);
		Unknown51 = true;
	}
}

// For the inline below:
// 0x7C0260, 0x7C1120, 0x7C1510 and 0x7C1A90 expand it (FAIL_IF on 1039).






























































// @0x7C1350
bool StarmapPIPClass::Unknown_7C1350()
{
	bool found = false;
	Unknown_14();
	ClientObjectClass *avatar = Client->Get_Avatar();
	HashNodeClass<ClientObjectClass *> *node = Client->ObjectList.First_Valid();
	while (node) {
		ClientObjectClass *co = node->Get_Record();
		FAIL_IF(!co) continue;
		if (co == avatar || Get_Navigation_Data(co, false)) {
			Unknown_7C1280(co->Unknown_24(), co->Get_Radius());
			found = true;
		}
		node = node->Next_Valid();
	}
	if (!found) {
		return(false);
	}
	Unknown50 = true;
	if (ViewportGadget) {
		ViewportGadget->Enable(true);
	}
	Unknown48->Set_Hidden(false);
	Unknown4C->Set_Hidden(false);
	Unknown_7C1510(false);
	if (!Unknown60) {
		if (ScaleMult == 1.0f) {
			Set_Center(MapRange_ws.X * 0.5f + MapMin.X, MapRange_ws.Y * 0.5f + MapMin.Y);
		} else if (avatar) {
			Vector3 pos = avatar->Unknown_24();
			Set_Center(pos.X, pos.Y);
		}
	}
	return(true);
}























// @0x7C1510
void StarmapPIPClass::Unknown_7C1510(bool arg)
{
	if (Unknown50) {
		FAIL_IF(MapRange_ws.X < WWMATH_EPSILON) return;
		FAIL_IF(MapRange_ws.Y < WWMATH_EPSILON) return;
		float old = BaseScale;
		Vector2 scale(ViewportSize.X / MapRange_ws.X, ViewportSize.Y / MapRange_ws.Y);
		Set_Base_Scale(min(scale.X, scale.Y));
		if (arg) {
			Unknown_7C1A90(old * ScaleMult / BaseScale);
		}




		Unknown51 = false;
	}
}



































// @0x7C1770
void StarmapPIPClass::Set_Center(float x, float y)
{
	if (Unknown50) {
		FAIL_IF(!Camera) return;
		x = WWMath::Clamp(x, MapMin.X, MapMax.X);
		y = WWMath::Clamp(y, MapMin.Y, MapMax.Y);
		Unknown68.X = x * CurMult;
		Unknown68.Y = y * CurMult;
		Vector3 pos = Unknown68;
		Unknown_491550(&pos.X, &pos.Y);
		Camera->Set_Position(pos);
		int left = (int)(pos.X - ViewportSize.X * 0.5f);
		int top = (int)(ViewportSize.Y * 0.5f + pos.Y);
		int right = (int)(ViewportSize.X * 0.5f + pos.X);
		int bottom = (int)(pos.Y - ViewportSize.Y * 0.5f);
		TargetLabel->Unknown_7C3A90(left, top, right, bottom);
		HoverLabel->Unknown_7C3A90(left, top, right, bottom);
		for (std::vector<Unknown_7C3220Class *>::iterator it = Labels.begin(); it != Labels.end(); it++) {
			(*it)->Unknown_7C3A90(left, top, right, bottom);
		}














		FAIL_IF(ScaleMult < WWMATH_EPSILON) return;
		Vector2 range = MapRange_ws * 3.0f;
		Vector2 min = MapRange_ws / ScaleMult;
		Vector2 diff = range - min;
		Vector2 t((x - MapMin.X) / MapRange_ws.X, (MapMax.Y - y) / MapRange_ws.Y);
		Unknown48->Set_Range(range.X, min.X, diff.X * t.X, true);
		Unknown4C->Set_Range(range.Y, min.Y, diff.Y * t.Y, false);
	}
}





















inline void StarmapPIPClass::Set_Scale_Mult(float mult)
{
	if (ScaleMult == mult) return;
	FAIL_IF(CurMult < WWMATH_EPSILON) {
		CurMult = 1.0f;
	}
	Vector2 scale(Unknown68.X / CurMult, Unknown68.Y / CurMult);
	ScaleMult = mult;
	CurMult = BaseScale * mult;
	Set_Center(scale.X, scale.Y);
}


// @0x7C1A90
void StarmapPIPClass::Unknown_7C1A90(float mult)
{
	if (Unknown50) {
		if (mult < 0.5f) {
			mult = 0.5f;
		}
		Set_Scale_Mult(mult);
	}
}







inline void StarmapPIPClass::Set_Base_Scale(float value)
{
	if (BaseScale == value) return;
	FAIL_IF(CurMult < WWMATH_EPSILON) {
		CurMult = 1.0f;
	}
	Vector2 scale(Unknown68.X / CurMult, Unknown68.Y / CurMult);
	BaseScale = value;
	CurMult = ScaleMult * value;
	Set_Center(scale.X, scale.Y);
}


// @0x7C1B70
void StarmapPIPClass::Unknown_7C1B70(float value)
{
	if (Unknown50) {
		Set_Base_Scale(value);
	}
}

// @0x7C1C30
void StarmapPIPClass::Unknown_7C1C30()
{
	CurMult = ScaleMult * BaseScale;
}



































// @0x7C1C50
void StarmapPIPClass::Unknown_7C1C50(ClientObjectClass *target, ClientObjectClass *hover)
{
	if (!Unknown50) {
		return;
	}
	if (!ShowCoords) {
		return;
	}
	Vector3 pos;
	const Vector3 *color;
	bool inside = Is_Visible();
	bool show = true;
	if (inside && hover) {
		pos = hover->Unknown_24();
		color = &HoverCoordsColor;
	} else if (inside && target && MouseTarget && MouseTarget->Get_Self_Priority()) {
		pos = target->Unknown_24();
		color = &TargetCoordsColor;
	} else if (inside && ShowCoords == 2) {
		Vector2 p = Screen_To_Map(ViewportGadget->Position);
		pos.X = p.X;
		pos.Y = p.Y;
		pos.Z = 0.0f;
		color = &PointerCoordsColor;
	} else {
		ClientObjectClass *co;
		if (Unknown60 && (co = Client->Find_Object(Unknown60)) != NULL) {
			pos = co->Unknown_24();
		} else if (ShowCoords == 2) {
			FAIL_IF(CurMult < WWMATH_EPSILON) {
				CurMult = 1.0f;
			}
			pos.Set(Unknown68.X / CurMult, Unknown68.Y / CurMult, 0.0f);
		} else {
			show = false;
		}
		color = &CoordsColor;
	}
	if (show) {
		XPos->Set_Text(0, "X: %5.2f", pos.X * 0.001f);
		YPos->Set_Text(0, "Y: %5.2f", pos.Y * 0.001f);
		ZPos->Set_Text(0, "Z: %5.2f", pos.Z * 0.001f);
		XPos->Change_Color(*color);
		YPos->Change_Color(*color);
		ZPos->Change_Color(*color);
	} else {
		XPos->Change_Text("", 0);
		YPos->Change_Text("", 0);
		ZPos->Change_Text("", 0);
	}
}


// (the scene through InterfaceMemberClass's inline Peek_Scene() at all three Adds: a plain Interface->Scene turns the later vtable loads' eax / edx)
// @0x7C2060
void StarmapPIPClass::Set_Coords_Mode(int mode)
{
	ShowCoords = mode;
	if (!Interface) {
		if (XPos->Peek_Scene()) {
			XPos->Remove();
		}
		if (YPos->Peek_Scene()) {
			YPos->Remove();
		}
		if (ZPos->Peek_Scene()) {
			ZPos->Remove();
		}
	} else if (mode > 0 && mode <= 2) {
		LocalInterfaceSort sort(Interface.Peek());
		if (!XPos->Peek_Scene()) {
			XPos->Add(Interface->Peek_Scene());
		}
		if (!YPos->Peek_Scene()) {
			YPos->Add(Interface->Peek_Scene());
		}
		if (!ZPos->Peek_Scene()) {
			ZPos->Add(Interface->Peek_Scene());
		}
	} else {
		if (XPos->Peek_Scene()) {
			XPos->Remove();
		}
		if (YPos->Peek_Scene()) {
			YPos->Remove();
		}
		if (ZPos->Peek_Scene()) {
			ZPos->Remove();
		}
		ShowCoords = 0;
	}
}

// The labels deleted for 0x7C2850 (both its copies): the client calls ??_G 0x7C2D00 and erase 0x7C2DF0 there and inlines
// clear(), where the dtor's 7C2280 copy inlines ??_G and calls clear 0x7C2DA0: the delete sits one layer deeper here.
static void Delete_Label(Unknown_7C3220Class *label)
{
	delete label;
}

static void Delete_Labels(StarmapPIPClass *pip)	// device (D302): inline-helper, holds 0x7C2850 0x7C2D00 0x42D050 (written out at both sites in 0x7C2850, DV1)	// NAME 2 builder [pip 2]: deletes the view's labels and clears the list
{
	for (std::vector<Unknown_7C3220Class *>::iterator it = pip->Labels.begin(); it != pip->Labels.end(); it++) {
		Delete_Label(*it);
	}
	pip->Labels.clear();
}

// @0x7C2280
void StarmapPIPClass::Unknown_7C2280()
{
	for (std::vector<Unknown_7C3220Class *>::iterator it = Labels.begin(); it != Labels.end(); it++) {
		delete *it;
	}
	Labels.clear();
}

// @0x7C2340
void StarmapPIPClass::Add_Label(unsigned id, std::string name, int type)
{
	ClientObjectClass *co = ((SpaceClientClass *)Client->As_Space_Client())->Find_Object(id);
	if (!co) {
		return;
	}
	Unknown_7C3220Class *label = new Unknown_7C3220Class(Scene, false, type);
	Vector3 pos = Unknown68;
	Unknown_491550(&pos.X, &pos.Y);
	label->Unknown_7C3A90((int)(pos.X - ViewportSize.X * 0.5f), (int)(ViewportSize.Y * 0.5f + pos.Y),
		(int)(ViewportSize.X * 0.5f + pos.X), (int)(pos.Y - ViewportSize.Y * 0.5f));
	label->Set_Name(name);
	label->Set_Object(co);
	Labels.push_back(label);
}


// @0x7C25B0
void Unknown_7C3220Class::Set_Name(std::string name)
{
	Name = name;
}

#include "..\shared\auxdata\auxdata.h"
#include "..\shared\auxdata\aux_group.h"					// DeltaGroupContainer (0x7C2850)
// The set GroupInfo field: a layer of its own (with the find in Is_Group_Member itself, Is_Group_Member's id and member locals stop its expansion in 0x7C2850, whose Find_Set_Field 0x7C30E0 is out of line); Is_Group_Member's Get_Game_ID() and Get_Value() send Cast out of line in 0x7C2760, as the client's.

static const DeltaGroupContainer *Get_Group_Info(AuxDataClass *aux) { return(Find_Valid<DeltaGroupContainer>(aux, "GroupInfo")); }	// device (D302): inline-helper, holds 0x7C2850 0x7C2760 0x7C30E0 (one codeless level over the set find; GM 2026-12-04: without it and the member through Get_Item 0x7C2850 holds and 0x7C2760 inlines its safe_cast, res 5; one more statement in Is_Group_Member and 0x7C2850 stops inlining it; the same level as the space client's inline member with the NULL test: 0x7C2760 exact, 0x7C2850 res 49; not a house form of the find: target_find 0x7C43A0 loses under it)	// NAME 3 agree qwen+sonnet [aux 2]; was Find_Group: describes what it does
// @0x7C2760
bool StarmapPIPClass::Is_Group_Member(ClientObjectClass *co)
{
	if (co->Unknown_6F5A40()) {
		AuxDataClass *aux = (AuxDataClass *)((SpaceClientClass *)Client->As_Space_Client())->AuxData;	// NAME 2 builder: the space client's AuxData, the player root
		if (aux) {
			const DeltaGroupContainer *group = Get_Group_Info(aux);  // NAME 2 builder
			if (group) {
				unsigned id = co->Get_Game_ID(); for (int i = 0; i < 5; i++) {	// NAME 2 builder [id, i]: the object's game id, the member slot
					DeltaGroupMember *member = group->Members.Get_Item(i); if (id == member->GameID.Get_Value()) {	// NAME 2 builder: the group member in slot i
						return(true);
					}
				}
			}
		}
	}
	return(false);
}

// Is_Group_Member is expanded here (its AuxDataName and Find_Set_Field 0x7C30E0 out of line through Get_Group_Info, the bool in
// the dead force slot); its id and member locals give the client's registers in the expanded loop (the Items base
// in edi, the element in ecx). attempts.py show 0x7C2850
// @0x7C2850
void StarmapPIPClass::Update_Labels(bool force)
{
	if (!LabelMode) {
		Delete_Labels(this);
		return;
	}
	if (!Client->Get_Objects_Changed() && Labels.size() && !force) {
		for (std::vector<Unknown_7C3220Class *>::iterator it = Labels.begin(); it != Labels.end(); it++) {
			Unknown_7C3220Class *label = *it; unsigned id = label->ObjectID; ClientObjectClass *co = ((SpaceClientClass *)Client->As_Space_Client())->Find_Object(id);
			if (co) {
				label->Set_Object(co);
			}
		}
		return;
	}
	Delete_Labels(this);
	HashNodeClass<ClientObjectClass *> *node = Client->ObjectList.First_Valid();
	while (node) {
		ClientObjectClass *co = node->Get_Record();
		node = node->Next_Valid();
		StarmapDataClass *sdata = Get_Starmap_Data(co, false);
		if (!sdata || sdata->IsUnknownIcon) {
			continue;
		}
		bool flag = false;
		bool grouped = Is_Group_Member(co);	// NAME 2 builder: the object is in the avatar's group
		bool player = co->Unknown_6F5A40();
		bool avatar = Client->Get_Avatar_ID() == co->Get_Game_ID();
		std::string name("");
		co->Get_Display_Name(name);
		if (player && co->Is_Rescue_Beacon_Active()) { flag = true; }
		if (!name.length()) { continue; }
		if (LabelMode == 1 && !grouped && !avatar) { continue; }
		if (LabelMode == 2 && !player) { continue; }
		if (flag) {
			Add_Label(co->Get_Game_ID(), name, 3);
		} else if (grouped) {
			Add_Label(co->Get_Game_ID(), name, 0);
		} else if (player) {
			Add_Label(co->Get_Game_ID(), name, 1);
		} else {
			Add_Label(co->Get_Game_ID(), name, 2);
		}
	}
}

// @0x7C2D30
void StarmapPIPClass::Clear_Paths()
{
	TargetPath->Clear();
	WarpPath->Clear();
}

// 0x7C2DA0 (the labels' vector clear) .. 0x7C30E0 are not rebuilt yet.


/*
**	Reconstruction notes
**
**	The object's boundaries in the client: __FILE__ 0xB9F4D8 ('e:\build\beta\G\app\client\starmap_pip.cpp'),
**	asserts on lines 283-1157 from 0x7C0260 to 0x7C1C50. The constructor 0x7BF930 sets the table 0xB06C8C
**	(slots 0x7BFEF0, 0x7C0BC0, 0x7C0D40, 0x7C0AF0, 0x7C0C80, 0x7C0D70, 0x7C01C0, 0x7C0240, 0x7C0260, 0x7C0330)
**	and its literals ('STARMAP_X_POS' 0xB9F4A8 .. 'Starmap_ShowCoords' 0xB9F470) sit just before the file's
**	first FAIL_IF strings (0xB9F4B8, 0xB9F4D8); the label class's 'RADAR_*' literals (0xB9F704-0xB9F734) follow
**	the slots' messages (0xB9F50C-0xB9F5D8). 'Starmap_Label' 0xB9F31C is pooled with an earlier object's.
**	<string>'s initialiser 0x7C3180 ends the object (CRT entry 667); permstr.h's static 0x7C31D0 (entry 668) opens
**	starmap_pip_support.cpp's, so the label class 0x7C3220-0x7C3A90 is there (PS, run 2026-11-18).
**
**	The FAIL_IFs on 1039 and 1069 sit in inlines the client expands (1039: 0x7C0260, 0x7C1120, 0x7C1510, 0x7C1A90;
**	1069: 0x7C1510, 0x7C1B70): Set_Scale_Mult and Set_Base_Scale here, defined where their lines put them, after
**	their first callers (VC6 inlines them from the later definition). 0x7C2280 (no caller) is the labels' delete
**	that 0x7C0AF0 and the destructor expand; 0x7C0D70 has the loop written out (that form is the exact one there).
**	+0x84 is a Vector2: as two ints the constructor's 'or ecx,-1' moved one store earlier.
**
**	The object starts at 0x7BF820: permstr.h's PermStringInit static (0xBE87BC), then the four colours of
**	0x7C1C50's coordinates (0x7BF870-0x7BF900, in their definition order). 0x7C1C50 calls 0x7C1200 inline and keeps
**	the tail after the fallback only in the if (show) {} else {} form.
**
**	Exact: 0x7BF870, 0x7BF8A0, 0x7BF8D0, 0x7BF900, 0x7BF930, 0x7BFF20, 0x7C01C0, 0x7C0240, 0x7C0330, 0x7C0620, 0x7C0910,
**	0x7C0AF0, 0x7C0BC0, 0x7C0D40, 0x7C0D70, 0x7C0EA0, 0x7C0EE0, 0x7C0FA0, 0x7C1060, 0x7C10D0, 0x7C1120, 0x7C1200, 0x7C1280,
**	0x7C1350, 0x7C1510, 0x7C1770, 0x7C1A90, 0x7C1B70, 0x7C1C30, 0x7C1C50, 0x7C2280, 0x7C2340, 0x7C25B0, 0x7C2D30, 0x7C3220, 0x7C3720,
**	0x7C3830, 0x7C3A90. Not exact (D64, functional; attempts.csv): 0x7C0260 now exact (MapPIPClass's slot +0x20 took an
**	int, the client tests a byte), 0x7C0440 (the else block's store order), 0x7C0C80 now exact (its max is a
**	double compare, O5), 0x7C2060 now exact (the scene through InterfaceMemberClass's Peek_Scene(), FX3); 0x7C2850 exact (Get_Group_Info, Is_Group_Member's locals); 0x7C2760 exact (Find_Set_Field's instance spelled out with four dead reads). 0x7C1770 exact with t.Y * diff.Y written diff.Y * t.Y
**	(the operand order picks the slots; +0x68..+0x70 is one Vector3, copied whole). Not rebuilt: 0x7C2DA0-0x7C30E0 (template instances; the POC and
**	clienttest get them from generated stubs).
*/
