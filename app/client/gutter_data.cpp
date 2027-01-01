// gutter_data.cpp: a client object's gutter icon and its two labels (0x7B4F30-0x7B6AB0); notes at the end
#include "shared/auxdata/aux_decoration.h"	// T<bool>, T<float> numbered before <string>'s guard (CRT entry 639)
#include "shared/auxdata/permstr.h"	// PermStringInit: the client's CRT stretch opens with it
#include <string>
#include <string.h>
#include "gutter_data.h"
#include "co.h"
#include "co_data.h"
#include "radar_data.h"
#include "client.h"
#include "sclient.h"
#include "assetmgr.h"
#include "texture.h"
#include "camera.h"
#include "interface_scene.h"
#include "local_interface_sort.h"
#include "fontmanager.h"
#include "fontdatabase.h"
#include "user_click_indicator.h"
#include "tasks\tsk_login.h"
#include "matrix3d.h"
#include "wwmath.h"
#include "..\shared\g_assert.h"
#include "..\shared\ro_funcs.h"
#include "..\input\input.h"
const char *Get_Icon_Name(ClientObjectClass *co);		// 0x7B6A00
#include "..\shared\auth_product.h"
// @0x7B4F30
GutterDataClass::GutterDataClass(ClientObjectClass *co) :
	RadarIconDataClass(co, "gutter_icon"),
	NameLabel(NULL),
	GuildLabel(NULL),
	OnScreen(false),
	ClickIndicator(NULL)
{
	RefCountPtr<TextureClass> icon = Create_NEW(WW3DAssetManager::Get_Instance()->Get_Texture(Get_Icon_Name(co), MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));







































	FAIL_IF(!icon) return;
	Unknown_495FD0(Get_Icon_RObj().Peek(), icon.Peek(), 0);
}


// @0x7B50D0
void GutterDataClass::Update_Name(ClientObjectClass *co)  // NAME 5 thunk probable [co 1]
{
	FAIL_IF(!co) return;

	AuxDataClass *aux = co->AuxData;	// NAME 5 assert: FAIL_IF(!aux)
	FAIL_IF(!aux) return;

	std::string text("");
	std::string level("");
	if (co->Is_Ship() && !co->Is_PC()) {
		co->Get_Combat_Level(level);
	}
	if (!NameLabel) {
		co->Get_Display_Name(text);
		text += level;
		NameLabel = Create_NEW(new FontSys("RADAR_NAME", 0, text.c_str()));
	} else if (co->MaskTimer > 0.0f) {
		NameLabel->Change_Text("\"....................\"", 0);
		NameLabel->Unknown_6D8A80(true);
	} else if (co->Get_Changed_Display_Name(text)) {
		text += level;
		NameLabel->Change_Text(text.c_str(), 0);
		NameLabel->Unknown_6D8A80(false);
	} else if (strcmp(NameLabel->Unknown_6D87D0(), "\"....................\"") == 0) {
		co->Get_Display_Name(text);
		text += level;
		NameLabel->Change_Text(text.c_str(), 0);
		NameLabel->Unknown_6D8A80(false);
	}
}







// 0x7B54E0: one colour and the hide per branch: VC6 merges the two Set_Hidden tails (cross-jump) as the client, keeping its registers; text.empty() gives its sete / and eax, 0xff
// @0x7B54E0
void GutterDataClass::Update_Guild_Label(ClientObjectClass *co)
{

	FAIL_IF(!co) return;
	std::string text;
	if (!GuildLabel) {
		co->Get_Guild_Label(text);
		GuildLabel = Create_NEW(new FontSys("RADAR_NAME", 0, text.c_str()));
		Vector3 color;
		if (co->Get_Guild_Color(color)) {
			GuildLabel->Change_Color(color);
		}
		GuildLabel->Set_Hidden(text.empty());
	} else {
		if (!co->Is_Guild_Info_Changed() && !Peek_Client()->Unknown_7283F0()) {
			goto done;
		}
		co->Get_Guild_Label(text);
		GuildLabel->Change_Text(text.c_str(), 0);
		Vector3 color;
		if (co->Get_Guild_Color(color)) {
			GuildLabel->Change_Color(color);
		}
		GuildLabel->Set_Hidden(text.empty());
	}
done:;
}

// @0x7B57D0
GutterDataClass::~GutterDataClass()
{
	Set_Click_Indicator(false, NULL);
	Remove_From_Scene();
}

// @0x7B58F0
bool GutterDataClass::Add_To_Scene(const RefCountPtr<InterfaceSceneClass> &scene)	// NAME 5 thunk probable [scene 2] (gutter_data.h)
{
	bool added = RadarIconDataClass::Add_To_Scene(scene);
	if (added) {
		if (ClickIndicator) {
			LocalInterfaceSort sort(scene.Peek(), false);	// NAME 2 builder: the sort scope for the indicator's add
			ClickIndicator->Add_To_Scene(scene);
		}
		return(true);
	}
	return(false);
}

// @0x7B5A60
bool GutterDataClass::Remove_From_Scene()
{
	if (NameLabel && NameLabel->Peek_Scene()) {
		NameLabel->Remove();
	}
	if (GuildLabel && GuildLabel->Peek_Scene()) {
		GuildLabel->Remove();
	}
	if (ClickIndicator) {
		ClickIndicator->Remove_From_Scene();
	}
	return(RadarIconDataClass::Remove_From_Scene());
}

// @0x7B5AD0
RefCountPtr<RenderObjClass> GutterDataClass::Get_RObj() const
{
	ClientObjectClass *co = Peek_Client_Object();









































	FAIL_IF(!co) return(NULL);
	return(Create_Peek(co->RenderObject));
}

// @0x7B5B50
void GutterDataClass::Set_Sort_Group(int unused, int group)
{















	FAIL_IF(!Get_Icon_RObj()) return;

	int level = SortLevel;
	switch (group) {
		case 1:
			level -= 4;
			break;
		case 2:
			level -= 2;
			break;
	}
	Get_Icon_RObj()->Set_Sort_Level(level);
	if (NameLabel) {
		NameLabel->Set_Sort_Level(level - 1);
	}
	if (GuildLabel) {
		GuildLabel->Set_Sort_Level(level - 1);
	}
}

// @0x7B5BF0
float GutterDataClass::Update(const Vector3 &pos, float size, bool on_screen, const RefCountPtr<InterfaceSceneClass> &scene, float scale)
{
	Add_To_Scene(scene);
	Vector3 pt = pos;
	OnScreen = on_screen;
	if (on_screen) {
		size = ((size - 0.017677668f) > 0.017677668f) ? (size - 0.017677668f) : 0.017677668f;
		pt.X -= 0.5f;
		pt.Z = 0.0f;
		pt.Y -= 0.5f;
		pt.Normalize();
		if (size > 0.15f) {
			size = 0.15f;
		}
		if (size + pos.X > 0.9875f) {
			size = 0.9875f - pos.X;
		} else if (pos.X - size < 0.0125f) {
			size = pos.X - 0.0125f;
		}
		if (size + pos.Y > 0.9875f) {
			size = 0.9875f - pos.Y;
		} else if (pos.Y - size < 0.0125f) {
			size = pos.Y - 0.0125f;
		}
		pt.X *= size;
		pt.Y *= size;
		pt.X += pos.X;
		pt.Y += pos.Y;
	} else {
		size = 0.017677668f;
	}
	Position.Set(pt.X, pt.Y);
	pt.Z = 0.0f;
	pt.X = pt.X * 640.0f - 320.0f;
	pt.Y = (float)(pt.Y * -480.0f) + 240.0f;
	Get_Icon_RObj()->Set_Position(pt);
	Set_Icon_Scale(scale);
	Update_Labels();
	return(size);
}

// @0x7B5FF0
void GutterDataClass::Hide()
{
	if (NameLabel && NameLabel->Peek_Scene()) {
		NameLabel->Remove();
	}
	if (GuildLabel && GuildLabel->Peek_Scene()) {
		GuildLabel->Remove();
	}
	Remove_From_Scene();
}

// @0x7B6040
bool GutterDataClass::Set_Click_Indicator(bool turn_on, UIViewClass *view)
{
	if (ClickIndicator) {
		delete ClickIndicator;
		ClickIndicator = NULL;
	}
	if (turn_on) {





























		FAIL_IF(!view) return(false);
		ClickIndicator = new UserClickIndicatorClass;
		if (!ClickIndicator->Initialize(view)) {
			Set_Click_Indicator(false, NULL);
			return(false);
		}
	}
	return(true);
}

// @0x7B6170
void GutterDataClass::Update_Indicator(const Vector3 &pos, float size)
{
	if (ClickIndicator) {
		SphereClass sphere;
		sphere.Center.Z = 0.0f;
		sphere.Center.X = pos.X * 640.0f - 320.0f;
		sphere.Center.Y = (float)(pos.Y * -480.0f) + 240.0f;
		sphere.Radius = size * 640.0f;
		ClickIndicator->Unknown_6B3F50(sphere);
	}
}

// @0x7B61F0
void GutterDataClass::Set_Icon_Scale(float scale)
{
	if ((scale >= 0.0f) && (scale <= 1.0f)) {
		Matrix3D m(true);
		RenderObjClass *icon = Get_Icon_RObj().Peek();
		m.Set_Translation(icon->Get_Transform().Get_Translation());
		if (0.1f > scale) {
			scale = 0.1f;
		}
		m.Scale(scale);
		Get_Icon_RObj()->Set_Transform(m);
	}
}

static inline int Pick_Justify(int old_justify, float pos, int low, int high)	// NAME 2 builder [Pick_Justify, old_justify, pos, low, high]: a label side with hysteresis (stays low up to 0.6, moves to high past 0.4); 0x7B63C0 has the test three times
{
	if (old_justify == low) return((pos > 0.6) ? high : low);
	return((pos > 0.4) ? high : low);
}

// @0x7B63C0
void GutterDataClass::Update_Labels()
{
	RadarDataClass *rdata = Get_Radar_Data(Peek_Client_Object(), false);
	if (!rdata) {
		return;
	}
	ClientObjectClass *rdata_co = rdata->Peek_Client_Object();


	FAIL_IF(!rdata_co) return;
	const Vector3 &color = Update_Icon_Color();	// NAME 2 builder [color]
	Update_Name(rdata_co);
	Update_Guild_Label(rdata_co);
	if ((rdata->State != 1) && (rdata->State != 2) && ((rdata_co->Type != OBJECT_TYPE_PC) || !OnScreen)) {
		if (NameLabel && NameLabel->Peek_Scene()) {
			NameLabel->Remove();
		}
		if (GuildLabel && GuildLabel->Peek_Scene()) {
			GuildLabel->Remove();
		}
		return;
	}
	if (rdata_co->MaskTimer > 0.0f) {
		Vector3 masked_color = rdata_co->MaskedColor;
		NameLabel->Change_Color(masked_color);
	} else {
		NameLabel->Change_Color(color);
	}
	if (rdata_co->Is_Rescue_Beacon_Active()) {
		NameLabel->Unknown_6D8A80(true);
	} else {
		NameLabel->Unknown_6D8A80(false);
	}
	Vector3 guild_color;
	if (!rdata_co->Get_Guild_Color(guild_color)) {
		GuildLabel->Change_Color(color);
	}
	if (!NameLabel->Peek_Scene()) {
		NameLabel->Add(Get_Icon_RObj()->Peek_Scene());
	}
	if (!GuildLabel->Peek_Scene()) {
		GuildLabel->Add(Get_Icon_RObj()->Peek_Scene());
	}
	RenderObjClass *cursor = NULL;
	LoginUnknown18Class *mouse = NULL;
	int old_vertical = NameLabel->Info.Justify[0];
	int old_horizontal = NameLabel->Info.Justify[1];
	if (rdata->State == 1) {
		SpaceClientClass *client = (SpaceClientClass *)Unknown_18();
		if (client) {
			mouse = client->Mouse;
			if (mouse) {
				cursor = mouse->CursorModel;
			}
		}
	}
	Vector3 label_pos = Get_Icon_RObj()->Get_Position();
	int horizontal;
	int vertical;
	float offset_x;
	float offset_y;
	if (cursor) {
		Get_Pointer_Position(&label_pos.X, &label_pos.Y);
		float mouse_height = mouse->Unknown20;
		label_pos.X -= mouse->HotSpotX * 0.5f; label_pos.Y += mouse_height * 0.5f;
		horizontal = Pick_Justify(old_horizontal, label_pos.X, 3, 4);
		vertical = 1;
		Vector3 extent = cursor->Get_Bounding_Box().Extent;
		offset_x = (horizontal == 4) ? -0.001f : extent.X;
		label_pos.X = label_pos.X * 640.0f - 320.0f;
		offset_y = 0.0f;
		float width = 0.0f;
		float height = 0.0f;
		label_pos.Y = (float)(label_pos.Y * -480.0f) + 240.0f;
		NameLabel->Unknown_6D5B10(width, height);
		float lines = 2.0f;
		if (GuildLabel->SoundEnabled) {
			lines = 3.0f;
		}
		float needed = lines * height;
		if (label_pos.Y - needed < -240.0f) {
			label_pos.Y = needed - 240.0f;
		}
	} else {
		horizontal = Pick_Justify(old_horizontal, Position.X, 3, 4);
		vertical = Pick_Justify(old_vertical, Position.Y, 1, 2);
		offset_x = -0.011f;
		if (horizontal != 4) {
			offset_x = 0.011f;
		}
		offset_y = (vertical == 1) ? -0.011f : 0.011f;
	}


	NameLabel->Set_Offset(offset_x * 640.0f, offset_y * 480.0f);
	NameLabel->Set_Justify(vertical, horizontal);
	NameLabel->Set_Position(label_pos);
	float name_width, name_height;
	GuildLabel->Unknown_6D5B10(name_width, name_height);
	label_pos.Y -= name_height;
	GuildLabel->Set_Offset(offset_x * 640.0f, offset_y * 480.0f);
	GuildLabel->Set_Justify(vertical, horizontal);
	GuildLabel->Set_Position(label_pos);
}

// @0x7B6A00
const char *Get_Icon_Name(ClientObjectClass *co)
{









































































	FAIL_IF(!co) return("g_dead.tga");
	switch (co->Type) {
		case OBJECT_TYPE_NPC: return("g_npc.tga");
		case OBJECT_TYPE_PC: return("g_pc.tga");
		case OBJECT_TYPE_CAPITAL: return("g_cap.tga");
		case OBJECT_TYPE_PLANET: return("g_planet.tga");
		case OBJECT_TYPE_MISSILE: return("g_misile.tga");
		case OBJECT_TYPE_ITEM: return("g_item.tga");
		case OBJECT_TYPE_NEBULA: return("g_nebula.tga");
		case OBJECT_TYPE_RESOURCE:
		case OBJECT_TYPE_HARVESTABLE: return("g_resrce.tga");
		case OBJECT_TYPE_GATE: return("g_gate.tga");
		case OBJECT_TYPE_STARBASE: return("g_sbase.tga");
		case OBJECT_TYPE_HULK: return("g_dead.tga");
		case OBJECT_TYPE_MINE: return("g_mine.tga");
		case OBJECT_TYPE_DRONE: return("g_drone.tga");
		case OBJECT_TYPE_DECO: return("g_deco.tga");
		case OBJECT_TYPE_PLANET_STRUCTURE: return("g_build.tga");
		default:







			G_ASSERT(false);
			return("g_dead.tga");
	}
}

/*
**	Notes
**
**	The object: 0x7B4F30 (the constructor; __FILE__ 0xB9EC38, FAIL_IFs from line 76) to the <string> initialiser after
**	0x7B6A00. The hint's 0x7B5BF0 / 0x7B6170 are this class's Update and Update_Indicator (gutter_radar.cpp's 0x7B7040).
**	Get_Icon_Name's cases are in the client's body order (misile before item, resrce after nebula, build
**	last: the bodies 0x7B6A40..0x7B6A8E); the mapping is the jump table's (relocaudit.py, run 2026-11-21 PRESET).
*/
