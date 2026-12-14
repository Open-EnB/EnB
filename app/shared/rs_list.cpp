// Earth & Beyond client (reconstruction): app\shared\rs_list.cpp, client 0x45A2B0-0x45C9D9 and its template copies
// to 0x45D820 (__FILE__ e:\build\beta\G\app\shared\rs_list.cpp in its asserts, lines 198 / 215 / 226 / 625 / 656).
// The render state list: built from rs.ini's '<n>' sections (RST_ flags, then one state per '<n>\STATE<i>', made by TYPE through the state maker 0xBDC0A0). Notes at the end.
#include "ini.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include "assetmgr.h"
#include "rs_track.h"
#include "rs_hanim.h"
#include "shader.h"
#include "mapper.h"
#include "..\shared\g_assert.h"
#include "unknown_45a090.h"
#include "rs_sound.h"
#include "..\dbgmgr\dbgmgr.h"

Unknown45C430Class TheRenderStateFactory;

// 0x45A2D0
int RenderStateListClass::Get_ID(INIClass &ini, const char *section)
{
	return(ini.Get_Int(section, "ID", -1));
}

// 0x45A300
int RenderStateListClass::Get_File(INIClass &ini, const char *section, char buffer[])
{
	return(ini.Get_String(section, "FILE", "", buffer, MAX_PATH));
}

// 0x45A340
void RenderStateListClass::Unknown_45A340(const char *filename)
{
	WW3DAssetManager::Get_Instance()->Load_3D_Assets(filename);
}

// 0x45A370
int RenderStateListClass::Get_Object(INIClass &ini, const char *section, char buffer[])
{
	return(ini.Get_String(section, "OBJECT", "", buffer, MAX_PATH));
}

// 0x45A3B0
int RenderStateListClass::Get_Anim(INIClass &ini, const char *section, char anim[], char suffix[])
{
	ini.Get_String(section, "ANIM", "", anim, MAX_PATH);
	ini.Get_String(section, "SUFFIX", "", suffix, MAX_PATH);
	return(strlen(anim));
}

// 0x45A430
int RenderStateListClass::Get_Bone(INIClass &ini, const char *section, char buffer[])
{
	return(ini.Get_String(section, "BONE", "", buffer, MAX_PATH));
}

// 0x45A470
int RenderStateListClass::Get_Next(INIClass &ini, const char *section)
{
	return(ini.Get_Int(section, "NEXT", -1));
}

// 0x45A4A0
int RenderStateListClass::Get_Link(INIClass &ini, const char *section)
{
	return(ini.Get_Int(section, "LINK", -1));
}

// 0x45A4D0
unsigned long RenderStateListClass::Get_Message(INIClass &ini, const char *section)
{
	return(ini.Get_Int(section, "MESSAGE", 0));
}

// 0x45A500
float RenderStateListClass::Get_Duration(INIClass &ini, const char *section)
{
	return(ini.Get_Float(section, "DURATION", 0));
}

// 0x45A530
unsigned int RenderStateListClass::Get_Flags(INIClass &ini, const char *section)
{
	unsigned int flags = 0;
	if (ini.Get_Bool(section, "RS_DELETE", false)) flags |= 0x1;
	if (ini.Get_Bool(section, "RS_DEACTIVATE", false)) flags |= 0x2;
	if (ini.Get_Bool(section, "RS_STOP", false)) flags |= 0x4;
	if (ini.Get_Bool(section, "RS_ACTIVATE_NEXT", false)) flags |= 0x8;
	if (ini.Get_Bool(section, "RS_ENABLED", false)) flags |= 0x10;
	if (ini.Get_Bool(section, "RS_REMOVE_PROTOTYPE", false)) flags |= 0x800;
	if (ini.Get_Bool(section, "RS_PRECACHED", false)) flags |= 0x100;
	if (ini.Get_Bool(section, "RS_INSTANCE_DATA", false)) flags |= 0x400;
	if (ini.Get_Bool(section, "RS_ACTIVATE_NEXT_ONCE", false)) flags |= 0x20;
	if (ini.Get_Bool(section, "RS_STOP_ONCE", false)) flags |= 0x40;
	if (ini.Get_Bool(section, "RS_STATIONARY", false)) flags |= 0x4000;
	if (ini.Get_Bool(section, "RS_STARTS_ENABLED", false)) flags |= 0x10000;
	if (ini.Get_Bool(section, "RS_DONT_STOP_SOUND", false)) flags |= 0x20000;
	if (ini.Get_Bool(section, "RS_DONT_LOOP_SOUND", false)) flags |= 0x40000;
	return(flags);
}

// 0x45A6F0
char *RenderStateListClass::Get_Init_String(INIClass &ini, const char *section)
{
	return(ini.Get_Alloc_String(section, "INITSTR", NULL));
}

// 0x45A720
RenderStateClass *RenderStateListClass::Peek_Render_State(int id)
{
	for (RenderStateClass *state = Head; state != NULL; state = state->Next) {
		if (state->ID == id) {
			return(state);
		}
	}
	return(NULL);
}

// 0x45A750
RenderStateClass *RenderStateListClass::Get_Render_State(int id)
{
	if (id != -1) {
		RenderStateClass *state = Peek_Render_State(id);	// NAME 2 builder
		if (state != NULL) {
			return(state);
		}
		if (Source != NULL) {
			for (RenderStateClass *source = Source->Head; source != NULL; source = source->Next) {
				if (source->ID == id) {
					source->Unknown_10();
					state = source->Clone(this);
					state->Add_To_List(this);
					return(state);
				}
			}
		}
	}
	return(NULL);
}

// 0x45A7E0
const RenderStateClass *RenderStateListClass::Get_Render_State(int id) const
{
	if (id != -1) {
		RenderStateClass *state = ((RenderStateListClass *)this)->Peek_Render_State(id);	// NAME 2 builder
		if (state != NULL) {
			return(state);
		}
		if (Source != NULL) {
			for (RenderStateClass *source = Source->Head; source != NULL; source = source->Next) {
				if (source->ID == id) {
					source->Unknown_10();
					state = source->Clone(this);
					state->Add_To_List((RenderStateListClass *)this);
					return(state);
				}
			}
		}
	}
	return(NULL);
}






























// 0x45A870
void RenderStateListClass::Unknown_45A870(RenderStateTrackerClass *owner, float seconds)
{
	for (RenderStateClass *state = ActiveStates.First_Valid(); state != NULL; state = state->Next_Valid()) {
		G_ASSERT(state->Is_Enabled());
		state->Unknown_30(owner, seconds);
	}
}









// 0x45A8F0
void RenderStateListClass::Pre_Render(RenderStateTrackerClass *owner, RenderInfoClass &rinfo)
{
	for (RenderStateClass *state = ActiveStates.First_Valid(); state != NULL; state = state->Next_Valid()) {
		G_ASSERT(state->Is_Enabled());
		state->Pre_Render(owner, rinfo);
	}
}



// 0x45A970
void RenderStateListClass::Post_Render(RenderStateTrackerClass *owner, RenderInfoClass &rinfo)
{
	for (RenderStateClass *state = ActiveStates.First_Valid(); state != NULL; state = state->Next_Valid()) {
		G_ASSERT(state->Is_Enabled());
		state->Post_Render(owner, rinfo);
	}
}

// 0x45A9F0
void RenderStateListClass::Unknown_45A9F0(RenderStateTrackerClass *owner)
{
	for (RenderStateClass *state = ActiveStates.First_Valid(); state != NULL; state = state->Next_Valid()) {
		state->Unknown_38(owner);
	}
}

// 0x45AA40
void RenderStateListClass::Notify_Callbacks(void *value, bool recursive)  // NAME 5 thunk confirmed [value 2, recursive 2]
{
	for (RenderStateClass *state = Head; state != NULL; state = state->Next) {
		state->Set_User_Data(value, recursive);
	}
}

// 0x45AA80
RenderStateClass *RenderStateListClass::Add_Render_State_Render_Obj(int id, int link_id, unsigned int flags, char *name, int next_id, float duration)
{
	RenderStateClass *state = new RenderStateRenderObjClass(this, id, link_id, flags, name, next_id, duration);
	state->Add_To_List(this);
	return(state);
}

// 0x45AB20

RenderStateClass *RenderStateListClass::Add_Render_State_Render_Obj(INIClass &ini, const char *section, int id)
{
	char name[MAX_PATH];
	if (Get_Object(ini, section, name) > 0) {
		unsigned int flags = Get_Flags(ini, section);
		char file[MAX_PATH];
		char *filename = Get_File(ini, section, file) ? file : NULL;	// NAME 2 builder: the FILE key, NULL when absent
		if (flags & 0x100) {
			Unknown_45A340(filename);
		}
		int next_id = Get_Next(ini, section);
		int link_id = Get_Link(ini, section);
		char *initstr = Get_Init_String(ini, section);
		float duration = ini.Get_Float(section, "DURATION", 0);
		RenderStateClass *state = Add_Render_State_Render_Obj(id, link_id, flags, name, next_id, duration);	// NAME 2 builder
		if (filename != NULL) {
			state->Set_Source_Filename(filename);
		}
		if (initstr != NULL) {
			state->Unknown_458540(initstr);
			free(initstr);
		}
		return(state);
	}
	return(NULL);
}

// 0x45ACD0
RenderStateClass *RenderStateListClass::Add_Render_State_HAnim(int id, int link_id, unsigned int flags, char *anim, char *suffix, int next_id, HAnimComboDataClass *combo)
{
	RenderStateClass *state = new RenderStateHAnimClass(this, id, link_id, flags, anim, suffix, next_id, combo);
	state->Add_To_List(this);
	return(state);
}

// 0x45AD90
RenderStateClass *RenderStateListClass::Add_Render_State_HAnim(INIClass &ini, const char *section, int id)
{
	char file[MAX_PATH];
	int len = Get_File(ini, section, file);	// NAME 2 builder: the FILE key's length
	NamedPivotMapClass *map = NULL;
	if (len) {
		Unknown_45A340(file);
	}
	char anim[MAX_PATH];
	char suffix[MAX_PATH];
	Get_Anim(ini, section, anim, suffix);
	int next_id = Get_Next(ini, section);
	int link_id = Get_Link(ini, section);
	unsigned int flags = Get_Flags(ini, section);
	HAnimComboDataClass combo(false);
	HAnimComboDataClass *data;
	char name[MAX_PATH];
	sprintf(name, "%s\\PIVOTMAP0", section);
	if (ini.Is_Present(name)) {
		data = &combo;
		map = new NamedPivotMapClass;
		int index = 0;
		while (ini.Is_Present(name)) {
			char bone[MAX_PATH];
			if (Get_Bone(ini, name, bone) > 0) {
				map->Add(bone, ini.Get_Float(name, "WEIGHT", 0));
			}
			index++;
			sprintf(name, "%s\\PIVOTMAP%d", section, index);
		}
	} else {
		data = NULL;
	}
	return(Add_Render_State_HAnim(id, link_id, flags, anim, suffix, next_id, data));
}

// 0x45B1E0
RenderStateClass *RenderStateListClass::Add_Render_State_Message(int id, int link_id, unsigned int flags, unsigned long message)
{
	RenderStateClass *state = new RenderStateMessageClass(this, id, link_id, flags, message);
	state->Add_To_List(this);
	return(state);
}

// 0x45B280
RenderStateClass *RenderStateListClass::Add_Render_State_Message(INIClass &ini, const char *section, int id)
{
	unsigned long message = Get_Message(ini, section);	// NAME 2 builder: the MESSAGE key
	unsigned int flags = Get_Flags(ini, section);
	int link_id = Get_Link(ini, section);
	return(Add_Render_State_Message(id, link_id, flags, message));
}

// 0x45B300
RenderStateClass *RenderStateListClass::Add_Render_State_Link(int id, int link_id, unsigned int flags)
{
	RenderStateClass *state = new RenderStateLinkClass(this, id, link_id, flags);
	state->Add_To_List(this);
	return(state);
}

// 0x45B390
RenderStateClass *RenderStateListClass::Add_Render_State_Link(INIClass &ini, const char *section, int id)
{
	unsigned int flags = Get_Flags(ini, section);
	int link_id = Get_Link(ini, section);
	return(Add_Render_State_Link(id, link_id, flags));
}

// 0x45B3E0
RenderStateClass *RenderStateListClass::Add_Render_State_Sound(int id, int link_id, unsigned int flags, unsigned long message, char *sound)
{
	RenderStateClass *state = new RenderStateSoundClass(this, id, link_id, flags, sound, message);
	state->Add_To_List(this);
	return(state);
}

// 0x45B480
RenderStateClass *RenderStateListClass::Add_Render_State_Sound(INIClass &ini, const char *section, int id)
{
	unsigned long message = Get_Message(ini, section);	// NAME 2 builder: the MESSAGE key
	int link_id = Get_Link(ini, section);
	unsigned int flags = Get_Flags(ini, section);
	char sound[MAX_PATH];
	if (ini.Get_String(section, "SOUND", "", sound, MAX_PATH) > 0) {
		return(Add_Render_State_Sound(id, link_id, flags, message, sound));
	}
	return(Add_Render_State_Sound(id, link_id, flags, message, NULL));
}












































































































































































// 0x45B550
// The pass type switch's 'case 0: break; case 1: break;' are separate labels (the client's sub eax, 0 / je / dec eax / je)
RenderStateClass *RenderStateListClass::Create_Effect_Pass_State(const char *filename, int link_id, unsigned int flags, int id, int next_id)
{
	INIClass ini;
	ini.Load(filename);
	int type = ini.Get_List_Index("Effect_Pass_Description", "EFFECT_PASS_TYPE", 0, EffectPassTypeNames);
	char texture[MAX_PATH];
	ini.Get_String("Effect_Pass_Description", "TEXTURE", "", texture, MAX_PATH);
	ShaderClass shader;
	switch (ini.Get_Int("Effect_Pass_Description", "SHADER", 0)) {
		case 1:
			shader = ShaderClass::_PresetAdditiveSpriteShader;
			break;
		case 2:
			shader = ShaderClass::_PresetAlphaSpriteShader;
			break;
		case 3:
			shader = ShaderClass::_PresetATestSpriteShader;
			break;
		case 4:
			shader = ShaderClass::_PresetATestBlendSpriteShader;
			break;
		case 5:
			shader = ShaderClass::_PresetScreenSpriteShader;
			break;
		case 6:
			shader = ShaderClass::_PresetMultiplicativeSpriteShader;
			break;
		case 0:
			shader = ShaderClass::_PresetOpaqueSolidShader;
			break;
		default:
			shader = ShaderClass::_PresetOpaqueSolidShader;
			break;
	}
	bool two_sided = ini.Get_Bool("Effect_Pass_Description", "TWO_SIDED", false);
	bool hidden = ini.Get_Bool("Effect_Pass_Description", "HIDDEN", false);
	if (two_sided && !hidden) {
		Unknown_Debug_Print("RenderStateEffectPassClass::Two-sided is set, and hidden is not.");
	}
	switch (type) {
		case 2:
		{
			RenderStateEffectPassClass *pass = new RenderStateEffectPassClass(this, id, link_id, flags, two_sided, hidden, texture, 1, 1, shader);
			TextureMapperClass *mapper = new EnvironmentMapperClass(0);
			pass->Set_Mapper(mapper);
			mapper->Release_Ref();
			return(pass);
		}
		case 3:
		{
			RenderStateEffectPassClass *pass = new RenderStateEffectPassClass(this, id, link_id, flags, two_sided, hidden, texture, 1, 1, shader);
			TextureMapperClass *mapper = NULL;
			pass->Set_Mapper(mapper);
			mapper->Release_Ref();
			return(pass);
		}
		default:
		{
			if (type != 0) {
				type = 1;
			}
			float cycle_time = ini.Get_Float("Effect_Pass_Description", "CYCLE_TIME", 0);
			float start_v = ini.Get_Float("Effect_Pass_Description", "START_V_COORD", 0);
			float end_v = ini.Get_Float("Effect_Pass_Description", "END_V_COORD", 1.0f);
			switch (type) {
				case 0: break;
				case 1:
					break;
				default:
					G_ASSERT(0);
					break;
			}
			return(NULL);
		}
	}
}










// 0x45B990
RenderStateClass *RenderStateListClass::Add_Render_State_Effect_Pass(INIClass &ini, const char *section, int id)
{
	int link_id = Get_Link(ini, section);
	unsigned int flags = Get_Flags(ini, section);
	int next_id = Get_Next(ini, section);
	char file[MAX_PATH];
	if (Get_File(ini, section, file) && file != NULL) {
		RenderStateClass *state = Create_Effect_Pass_State(file, link_id, flags, id, next_id);
		if (state != NULL) {
			state->Add_To_List(this);
		}
		return(state);
	} else {
		G_ASSERT(0);
		return(NULL);
	}
}
// 0x45BAB0
RenderStateClass *RenderStateListClass::Add_Render_State_Bone(int id, int link_id, unsigned int flags, char *name, int next_id, float duration, char *bone, unsigned long message)
{
	RenderStateClass *state = new RenderStateBoneClass(this, id, link_id, flags, name, next_id, duration, bone, message);
	state->Add_To_List(this);
	return(state);
}

// 0x45BB70
RenderStateClass *RenderStateListClass::Add_Render_State_Bone(int id, int link_id, unsigned int flags, RenderObjClass *robj, int next_id, float duration, char *bone, unsigned long message)
{
	RenderStateClass *state = new RenderStateBoneClass(this, id, link_id, flags, robj, next_id, duration, bone, message);
	state->Add_To_List(this);
	return(state);
}

// 0x45BC30
RenderStateClass *RenderStateListClass::Add_Render_State_Bone(INIClass &ini, const char *section, int id)
{
	char name[MAX_PATH];
	char bone[MAX_PATH];
	char *bone_path = Get_Bone(ini, section, bone) > 0 ? bone : NULL;	// NAME 2 builder: the BONE key, NULL when absent
	int link_id = Get_Link(ini, section);
	unsigned int flags = Get_Flags(ini, section);
	int name_len = Get_Object(ini, section, name);	// NAME 2 builder: the OBJECT key's length
	unsigned long message = Get_Message(ini, section);	// NAME 2 builder: the MESSAGE key
	int next_id = Get_Next(ini, section);
	float duration = ini.Get_Float(section, "DURATION", 0);
	char *initstr = Get_Init_String(ini, section);
	char file[MAX_PATH];
	Get_File(ini, section, file);
	char *filename;
	char *object;
	if (name_len > 0) {
		Get_File(ini, section, file);
		filename = file;
		if (flags & 0x8) {
			Unknown_45A340(file);
		}
		object = name;
	} else {
		filename = NULL;
		object = NULL;
	}
	RenderStateClass *state = Add_Render_State_Bone(id, link_id, flags, object, next_id, duration, bone_path, message);	// NAME 2 builder
	state->Set_Source_Filename(filename);
	if (initstr != NULL) {
		state->Unknown_458540(initstr);
		free(initstr);
	}
	return(state);
}

// 0x45BE40
RenderStateListClass::RenderStateListClass(INIClass &ini, const char *section, Unknown45C430Class *factory) :
	Head(NULL),
	Current(NULL),
	Source(NULL),
	Flags(0)
{
	if (ini.Get_Bool(section, "RST_USE_CULLING", false)) Flags |= 0x08;
	if (ini.Get_Bool(section, "RST_HINT_STATIONARY", false)) Flags |= 0x10;
	if (ini.Get_Bool(section, "RST_SHADOW_SOURCE", false)) Flags |= 0x28;
	if (ini.Get_Bool(section, "RST_PROJECTION_TARGET", false)) Flags |= 0x48;
	if (ini.Get_Bool(section, "RST_SIMPLE_SHADOW", false)) Flags |= 0xA8;
	char type[MAX_PATH];
	char name[MAX_PATH];
	int index = 0;
	while (true) {
		sprintf(name, "%s\\STATE%d", section, index);
		if (!ini.Is_Present(name)) {
			break;
		}
		if (ini.Get_String(name, "TYPE", "", type, MAX_PATH)) {
			for (char *c = type; *c != '\0'; c++) {
				*c = (char)tolower(*c);
			}
			factory->Unknown_00(this, ini, name, type, index);
		}
		index++;
	}
}

// 0x45C1B0
RenderStateListClass::RenderStateListClass(const RenderStateListClass &source) :
	Head(NULL),
	Current(NULL),
	Source(&source),
	Flags(source.Flags)
{
}

// 0x45C270
RenderStateListClass::RenderStateListClass() :
	Head(NULL),
	Current(NULL),
	Flags(0)
{
}

// 0x45C310
RenderStateListClass::~RenderStateListClass()
{
	if (Head != NULL) {
		delete Head;
	}
}

// 0x45C430
int Unknown45C430Class::Unknown_00(RenderStateListClass *list, INIClass &ini, const char *section, const char *type, int index)
{
	int id = ini.Get_Int(section, "ID", index);
	if (strcmp(type, "object") == 0) {
		list->Add_Render_State_Render_Obj(ini, section, id);
		return(0);
	}
	if (strcmp(type, "message") == 0) {
		list->Add_Render_State_Message(ini, section, id);
		return(1);
	}
	if (strcmp(type, "link") == 0) {
		list->Add_Render_State_Link(ini, section, id);
		return(5);
	}
	if (strcmp(type, "bone") == 0) {
		list->Add_Render_State_Bone(ini, section, id);
		return(2);
	}
	if (strcmp(type, "effect_pass") == 0) {
		list->Add_Render_State_Effect_Pass(ini, section, id);
		return(6);
	}
	if (strcmp(type, "sound") == 0) {
		list->Add_Render_State_Sound(ini, section, id);
		return(3);
	}
	if (strcmp(type, "anim") == 0) {
		list->Add_Render_State_HAnim(ini, section, id);
		return(4);
	}
	return(-1);
}

// 0x45C8B0
void RenderStateListClass::Unknown_45C8B0()
{
	for (RenderStateClass *state = Head; state != NULL; state = state->Next) {
		state->Release_Data();
	}
}

// 0x45C8E0
void RenderStateListClass::Unknown_45C8E0(int id)
{
	RenderStateClass *state = Peek_Render_State(id);	// NAME 2 builder
	if (state != NULL) {
		state->Release_Data();
	}
}

// 0x45C920
void RenderStateListClass::Unknown_45C920()
{
	for (RenderStateClass *state = Head; state != NULL; state = state->Next) {
		state->Unknown_10();
	}
}

// 0x45C950
void RenderStateListClass::Unknown_45C950(int id)
{
	RenderStateClass *state = Peek_Render_State(id);	// NAME 2 builder
	if (state != NULL) {
		state->Unknown_10();
	}
}

// 0x45C990
void RenderStateListClass::Unknown_04(float scale, const Vector3 &hsv)
{
	if (Source != NULL) {
		for (RenderStateClass *source = Source->Head; source != NULL; source = source->Next) {
			source->Unknown_10();
			RenderStateClass *state = source->Clone(this);	// NAME 2 builder: the source state's copy in this list
			state->Unknown_40(scale, hsv);
			state->Add_To_List(this);
		}
	}
}

/*
** Reconstruction notes (RS1, 2026-11-07)
**
** Extent: the global maker's initialiser 0x45A2B0 (it stores vtable 0xAE7F30 into 0xBDC0A0) opens the object; the
** literals start at 'ID' 0xB70F94 (0x45A2D0's), so 0x45A2D0-0x45A6F0 are this file's INI readers, not rs_hanim.cpp's.
** 0x45C8B0-0x45C950 have no callers (incremental link, no /OPT:REF). The message state 0x45D840-0x45D9C6 is a
** separate object (unknown_45d840.cpp): the maker 0x45B1E0 calls its constructor through a thunk.
**
** The readers are RenderStateListClass members whose this goes unused (thiscall, ret 8 / 0xC: 0x45B280 passes
** ecx); /Ob2 inlines them into the makers too. The client's 'state->Is_Enabled()' (lines 198 / 215 / 226) names
** RenderStateClass's flag 4 accessor. The rs.ini constructor's section test is INIClass::Is_Present (setne / cmp):
** Find_Section and Section_Present give a plain test. The anim maker 0x45AD90 makes a NamedPivotMapClass from the
** '<section>\PIVOTMAP<n>' sections and never hands it to the combo (the client's code: no Set_Pivot_Map call). The
** effect pass maker reads CYCLE_TIME / START_V_COORD / END_V_COORD and drops them for the types other than
** Environment (2) and Screen (3), and releases its NULL mapper for Screen (the client reads address 4 there).
**
** Exact since (once functional, D64): 0x45AB20 (the float DURATION's store was scheduled before the next push in the
** client), 0x45AD90 (register allocation: the client keeps 0 in ebp from the start, one more local),
** 0x45B550 (the SHADER switch: the client's jump table starts at 0 with case 0 on the default's code; ours
** subtracts 1).
** * Include order (IM1, IM3): ini.h and assetmgr.h ahead of rs_track.h puts the header inlines' out-of-line copies
**   (NamedPivotMapClass's ??_G 0x45B130, RenderStateListClass's ??_G 0x45C0B0) at the unit's level in the exact build.
** * ini.h first, ahead of the C headers (IM4): the /YX creator's lag then puts GenericList's ??_G 0x45CA00 and
**   destructor 0x45CA30 behind Unknown_04 0x45C990, the last own function, as the client has them. RefCountClass's
**   Delete_This 0x45CC10 / ??_G 0x45CC30 still come ahead of the first template round (the client: behind
**   ID<WeightInfoStruct> 0x45CBE0): about 20 pad equivalents more between ini.h and assetmgr.h would place them.
*/
