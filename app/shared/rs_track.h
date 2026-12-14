#if defined(_MSC_VER)
#pragma once
#endif

#ifndef RS_TRACK_H
#define RS_TRACK_H

#include "rendobj.h"
#include "sphere.h"
#include "aabox.h"
#include "listnode.h"
#include "proj_man.h"

class HAnimComboClass;
class HAnimComboDataClass;
class CullableClass;
class RenderStateTrackerClass;
class RenderStateListClass;

#include "rs.h"

class INIClass;
class Sound3DClass;
class Unknown45C430Class;

class RenderStateListClass	// NAME 2: the member RenderStateList of rs_track.cpp's assert
{
public:
	RenderStateListClass(INIClass &ini, const char *section, Unknown45C430Class *factory);	// 0x45BE40 (rs.ini's '<n>' entries: RST_ flags, then '<n>\STATE<i>' sections)  // NAME 1 [ini, section, factory]: neutral
	RenderStateListClass(const RenderStateListClass &source);	// 0x45C1B0	// NAME 5 thunk probable [source 1]: the copy constructor lands on the order (the pointer forms miss)
	RenderStateListClass();											// 0x45C270
	virtual ~RenderStateListClass();								// +0x00 0x45C310 (deleting 0x45C0B0)
	virtual void Unknown_04(float scale, const Vector3 &hsv);		// +0x04 0x45C990  // NAME 1 neutral [scale 2, hsv 2]: a placeholder kept; the parameters are what 0x45FFB0 passes
	// the INI readers (this unused; 0x45A2D0-0x45A6F0, inlined into their callers too)
	void Unknown_45A340(const char *filename);						// 0x45A340 (the asset manager loads it)  // NAME 3 agree qwen+sonnet [filename]: neutral
protected:
	int Get_ID(INIClass &ini, const char *section);		// 0x45A2D0 ('ID', -1)	// NAME 5 thunk probable [ini 1, section 1]; was Unknown_45A2D0
	int Get_File(INIClass &ini, const char *section, char buffer[]);	// 0x45A300 ('FILE')  // NAME 5 thunk confirmed [ini 1, section 1, buffer 2]; was Unknown_45A300: with Get_Object, Get_Bone and Get_Anim, protected and an array parameter (QAD)
	int Get_Object(INIClass &ini, const char *section, char buffer[]);	// 0x45A370 ('OBJECT')	// NAME 5 thunk confirmed [ini 1, section 1, buffer 2]; was Unknown_45A370
	int Get_Anim(INIClass &ini, const char *section, char anim[], char suffix[]);	// 0x45A3B0 ('ANIM', 'SUFFIX'; strlen(anim))  // NAME 5 thunk confirmed [ini 1, section 1, anim 1, suffix 1]; was Unknown_45A3B0: the keys
	int Get_Bone(INIClass &ini, const char *section, char buffer[]);	// 0x45A430 ('BONE')	// NAME 5 thunk confirmed [ini 1, section 1, buffer 2]; was Unknown_45A430
	int Get_Next(INIClass &ini, const char *section);		// 0x45A470 ('NEXT', -1)	// NAME 5 thunk probable; was Unknown_45A470
	int Get_Link(INIClass &ini, const char *section);		// 0x45A4A0 ('LINK', -1)	// NAME 5 thunk probable; was Unknown_45A4A0
	unsigned long Get_Message(INIClass &ini, const char *section);		// 0x45A4D0 ('MESSAGE', 0)	// NAME 5 thunk probable [ini 1, section 1]; was Unknown_45A4D0: protected, unsigned long (the makers take the message as unsigned long too)
	float Get_Duration(INIClass &ini, const char *section);		// 0x45A500 ('DURATION', 0)  // NAME 5 thunk probable [ini 1, section 1]: thunk order probable, binary.md 5.11
	unsigned int Get_Flags(INIClass &ini, const char *section);	// 0x45A530 (the RS_ flags)	// NAME 5 thunk probable; was Unknown_45A530
	char *Get_Init_String(INIClass &ini, const char *section);		// 0x45A6F0 ('INITSTR', allocated)	// NAME 3 agree qwen+sonnet; was Unknown_45A6F0
public:
	RenderStateClass *Peek_Render_State(int id);					// 0x45A720  // NAME 5 thunk probable [id 2]; was Unknown_45A720: the state of this list by its ID
	RenderStateClass *Get_Render_State(int id);						// 0x45A750  // NAME 5 thunk probable [id 2]; was Unknown_45A750: the state, cloned from the source list when this list has none
	const RenderStateClass *Get_Render_State(int id) const;			// 0x45A7E0 (rs_robj.cpp's NextRenderState and source state)  // NAME 5 thunk probable [id 2]: the const overload (same body as 0x45A750), a const state returned; the non-const forms miss
	void Unknown_45A870(RenderStateTrackerClass *owner, float seconds);		// 0x45A870	// NAME 1 neutral [owner 1, seconds 1]: neutral; WW3D's frame time in s
	void Pre_Render(RenderStateTrackerClass *owner, RenderInfoClass &rinfo);	// 0x45A8F0	// NAME 5 thunk confirmed [owner 2, rinfo 2]; was Unknown_45A8F0: every active state's Pre_Render
	void Post_Render(RenderStateTrackerClass *owner, RenderInfoClass &rinfo);	// 0x45A970	// NAME 5 thunk confirmed [owner 2, rinfo 2]; was Unknown_45A970: every active state's Post_Render
	void Unknown_45A9F0(RenderStateTrackerClass *owner);						// 0x45A9F0	// NAME 1 neutral [owner 1]: neutral
	void Notify_Callbacks(void *value, bool recursive);				// 0x45AA40  // NAME 5 thunk confirmed [value 2, recursive 2]: the client's anchored thunk 0x403265; was Unknown_45AA40
	// the state makers, one pair per rs.ini TYPE (0x45C430's dispatch)
	RenderStateClass *Add_Render_State_Render_Obj(int id, int link_id, unsigned int flags, char *name, int next_id, float duration);	// 0x45AA80 ('object': rs_robj.cpp's state)	// NAME 5 thunk confirmed [id 1, link_id 1, flags 1, name 1, next_id 1, duration 1]; was Unknown_45AA80: the overload of the INI maker's name, char *name
	RenderStateClass *Add_Render_State_Render_Obj(INIClass &ini, const char *section, int id);	// 0x45AB20 ('object')	// NAME 5 thunk confirmed [ini 1, section 1, id 1]; was Unknown_45AB20: the seven INI makers land together (Add_Render_State_<type>)
	RenderStateClass *Add_Render_State_HAnim(int id, int link_id, unsigned int flags, char *anim, char *suffix, int next_id, HAnimComboDataClass *combo);	// 0x45ACD0 ('anim': rs_hanim.h's state 0x4596A0)  // NAME 5 thunk confirmed [id 1, link_id 1, flags 1, anim 1, suffix 1, next_id 1, combo 1]; was Unknown_45ACD0: the keys
	RenderStateClass *Add_Render_State_HAnim(INIClass &ini, const char *section, int id);	// 0x45AD90 ('anim')	// NAME 5 thunk confirmed [ini 1, section 1, id 1]; was Unknown_45AD90
	RenderStateClass *Add_Render_State_Message(int id, int link_id, unsigned int flags, unsigned long message);	// 0x45B1E0 ('message': RenderStateMessageClass)  // NAME 5 thunk confirmed [id 1, link_id 1, flags 1, message 1]; was Unknown_45B1E0: the key
	RenderStateClass *Add_Render_State_Message(INIClass &ini, const char *section, int id);	// 0x45B280 ('message')	// NAME 5 thunk confirmed [ini 1, section 1, id 1]; was Unknown_45B280
	RenderStateClass *Add_Render_State_Link(int id, int link_id, unsigned int flags);	// 0x45B300 ('link': 0x45A090's state)	// NAME 5 thunk confirmed [id 1, link_id 1, flags 1]; was Unknown_45B300
	RenderStateClass *Add_Render_State_Link(INIClass &ini, const char *section, int id);	// 0x45B390 ('link')	// NAME 5 thunk confirmed [ini 1, section 1, id 1]; was Unknown_45B390
	RenderStateClass *Add_Render_State_Sound(int id, int link_id, unsigned int flags, unsigned long message, char *sound);	// 0x45B3E0 ('sound': 0x45F390's state)  // NAME 5 thunk confirmed [id 1, link_id 1, flags 1, message 1, sound 1]; was Unknown_45B3E0: the key
	RenderStateClass *Add_Render_State_Sound(INIClass &ini, const char *section, int id);	// 0x45B480 ('sound')	// NAME 5 thunk confirmed [ini 1, section 1, id 1]; was Unknown_45B480
	RenderStateClass *Create_Effect_Pass_State(const char *filename, int link_id, unsigned int flags, int id, int next_id);	// 0x45B550 ('effect_pass': reads the file's Effect_Pass_Description)  // NAME 3 agree qwen+sonnet [filename 3 agree]; was Unknown_45B550: the key
	RenderStateClass *Add_Render_State_Effect_Pass(INIClass &ini, const char *section, int id);	// 0x45B990 ('effect_pass')	// NAME 5 thunk confirmed [ini 1, section 1, id 1]; was Unknown_45B990
	RenderStateClass *Add_Render_State_Bone(int id, int link_id, unsigned int flags, char *name, int next_id, float duration, char *bone, unsigned long message);	// 0x45BAB0 ('bone': RenderStateBoneClass by name)	// NAME 5 thunk confirmed [id 1, link_id 1, flags 1, name 1, next_id 1, duration 1, bone 1, message 1]; was Unknown_45BAB0
	RenderStateClass *Add_Render_State_Bone(int id, int link_id, unsigned int flags, RenderObjClass *robj, int next_id, float duration, char *bone, unsigned long message);	// 0x45BB70 (no caller: by model)	// NAME 5 thunk confirmed [id 1, link_id 1, flags 1, robj 1, next_id 1, duration 1, bone 1, message 1]; was Unknown_45BB70
	RenderStateClass *Add_Render_State_Bone(INIClass &ini, const char *section, int id);	// 0x45BC30 ('bone')	// NAME 5 thunk confirmed [ini 1, section 1, id 1]; was Unknown_45BC30
	void Unknown_45C8B0();											// 0x45C8B0 (no caller: every state's Unknown_0C)  // NAME 1: neutral (D10)
	void Unknown_45C8E0(int id);									// 0x45C8E0 (no caller: one state's Unknown_0C)
	void Unknown_45C920();											// 0x45C920 (no caller: every state's Unknown_10)
	void Unknown_45C950(int id);									// 0x45C950 (no caller: one state's Unknown_10)

	RenderStateClass *Head;											// +0x04  // NAME 2: the list walk
	List<RenderStateClass *> ActiveStates;								// +0x08 (the active states 0x457E10 adds at the tail)  // NAME 3 agree qwen+sonnet; was Unknown08: neutral (D10)
	RenderStateClass *Current;										// +0x24  // NAME 2: Peek_Render_Object's state
	const RenderStateListClass *Source;							// +0x28  // NAME 2 builder: the list this one was copied from (the copy constructor takes it by const reference; the states are cloned from it on demand)
	unsigned char Flags;										// +0x2C (rs.ini's RST_ flags)  // NAME 3 agree qwen+sonnet; was Unknown2C: neutral (D10)
};

// the state maker rs.ini's lists are built with (vtable 0xAE7F30, the one object 0xBDC0A0)
class Unknown45C430Class	// NAME 1: neutral (D10)
{
public:
	virtual int Unknown_00(RenderStateListClass *list, INIClass &ini, const char *section, const char *type, int index);	// +0x00 0x45C430 (0 object, 1 message, 5 link, 2 bone, 6 effect_pass, 3 sound, 4 anim, -1)  // NAME 1 [list, ini, section, type, index]: neutral
};
extern Unknown45C430Class TheRenderStateFactory;							// 0xBDC0A0 (rs_list.cpp; its initialiser 0x45A2B0)	// NAME 3 agree qwen+sonnet; was Unknown_BDC0A0

// rs_robj.cpp's render-object state (vtable 0xAE8138, 0x44 bytes): a state that shows a model (made by name from
// the asset manager or handed in), and after Unknown34 seconds moves on to the state NextID names
// (interim, D137: rs_robj.cpp's header is not in the tree yet)
class RenderStateRenderObjClass : public RenderStateClass  // NAME 5 thunk confirmed
{
public:
	RenderStateRenderObjClass(const RenderStateListClass *list, int id, int link_id, unsigned int flags, char *name, int next_id, float duration);	// 0x45E5F0  // NAME 5 thunk probable [list 2, id 1, link_id 1, flags 1, name 1, next_id 1, duration 1]: lands on the order with char *name (the members they set)
	RenderStateRenderObjClass(const RenderStateListClass *list, int id, int link_id, unsigned int flags, RenderObjClass *robj, int next_id, float duration);	// 0x45E880  // NAME 5 thunk confirmed [robj 2]
	RenderStateRenderObjClass(const RenderStateListClass *list, const RenderStateRenderObjClass &source);	// 0x45E9F0  // NAME 5 thunk confirmed [source 2]
	virtual ~RenderStateRenderObjClass();									// 0x45EC00 (deleting 0x45E850)
	virtual RenderStateClass *Clone(const RenderStateListClass *list) const;	// +0x04 0x45EB70	// NAME 5 thunk confirmed [list 2]; was Unknown_04
	virtual void Release_Data();										// +0x0C 0x45EF10 (drops a model it can load again)	// NAME 5 thunk confirmed; was Unknown_0C: (D10)
	virtual bool Unknown_10();										// +0x10 0x45EF80 (loads the model)  // NAME 1: neutral (D10)
	virtual void Set_Render_State(RenderStateTrackerClass *owner);					// +0x14 0x45EE50	// NAME 5 thunk confirmed [owner 2]; was Unknown_14
	virtual void Reset_Render_State(RenderStateTrackerClass *owner);					// +0x18 0x45EED0	// NAME 5 thunk confirmed [owner 2]; was Unknown_18
	virtual RenderObjClass *Peek_Render_Object() const;					// +0x20 0x45EDC0  // NAME 5 thunk probable
	virtual void Set_User_Data(void *value, bool recursive);			// +0x24 0x45EC90	// NAME 5 thunk confirmed; was Unknown_24
	virtual void Unknown_30(RenderStateTrackerClass *owner, float seconds);	// +0x30 0x45ECD0	// NAME 1 neutral [owner 2, seconds 2]
	virtual void Unknown_40(float scale, const Vector3 &hsv);		// +0x40 0x45F280  // NAME 1 neutral [scale 2, hsv 2]: a placeholder kept (rs.h's slot)
	protected: RenderStateClass *Get_Next_Render_State(); public:						// 0x45ED70 (no caller; inlined into 0x45ECD0)  // NAME 5 thunk confirmed

	char *RenderObjName;											// +0x2C (nstrdup'd name)  // NAME 2: the asserts' text
	RenderObjClass *RenderObj;										// +0x30  // NAME 2: the asserts' text
	float Duration;												// +0x34 (seconds before the next state)  // NAME 3 agree qwen+sonnet; was Unknown34: neutral (D10)
	float ActiveTime;												// +0x38 (seconds active)  // NAME 3 agree qwen+sonnet; was Unknown38: neutral (D10)
	int NextID;														// +0x3C (the next state's id)  // NAME 1: after NextRenderState
	RenderStateClass *NextRenderState;								// +0x40  // NAME 2: the assert's text
};

// rs.cpp's render-object state on a bone path (vtable 0xAE7D58, 0x4C bytes): its model goes onto the
// owner's bone path while it is active
class RenderStateBoneClass : public RenderStateRenderObjClass  // NAME 5 thunk confirmed
{
public:
	RenderStateBoneClass(const RenderStateListClass *list, int id, int link_id, unsigned int flags, char *name, int next_id, float duration, char *bone_path, unsigned long arg);	// 0x458710  // NAME 5 thunk probable [list 2, id 1, link_id 1, flags 1, name 1, next_id 1, duration 1, bone_path 1, arg 1]: lands on the order with char * strings and an unsigned long message (what 0x458B20 passes on)
	RenderStateBoneClass(const RenderStateListClass *list, int id, int link_id, unsigned int flags, RenderObjClass *robj, int next_id, float duration, char *bone_path, unsigned long arg);	// 0x4588A0	// NAME 5 thunk probable [list 2, id 1, link_id 1, flags 1, robj 1, next_id 1, duration 1, bone_path 1, arg 1]: lands on the order with char *bone_path (the last type is open at the tail: int, unsigned int and unsigned long all land; unsigned long as 0x458710)
	RenderStateBoneClass(const RenderStateListClass *list, const RenderStateBoneClass &source);	// 0x458810  // NAME 5 thunk probable [source 2]
	virtual ~RenderStateBoneClass();									// 0x458A60 (deleting 0x4587E0)
	virtual RenderStateClass *Clone(const RenderStateListClass *list) const;	// +0x04 0x458970	// NAME 5 thunk confirmed [list 2]; was Unknown_04
	virtual void Set_Render_State(RenderStateTrackerClass *owner);					// +0x14 0x458B20	// NAME 5 thunk confirmed [owner 2]; was Unknown_14
	virtual void Reset_Render_State(RenderStateTrackerClass *owner);					// +0x18 0x458B70	// NAME 5 thunk confirmed [owner 2]; was Unknown_18
	virtual void Unknown_1C(RenderStateTrackerClass *owner);					// +0x1C 0x458BC0	// NAME 1 neutral [owner 2]
	protected: void Set_Bone_Name(const char *bone_path); public:						// 0x458AE0  // NAME 5 thunk probable [bone_path 1]

	char *BonePath;												// +0x44 (the bone path RenderStateTrackerClass::Unknown_1D0 / Remove_Sub_Object take)  // NAME 3 agree qwen+sonnet; was Unknown44: neutral (D10)
	int Unknown48;													// +0x48 (Unknown_1D0's last argument)  // NAME 1: neutral (D10)
};

// The states rs_list.cpp makes from the other rs_*.cpp files, declared as far as rs_list.cpp uses them
// (interim, D137: their files are not in the tree yet)
class ShaderClass;
class TextureMapperClass;
class MaterialPassClass;
class RenderStateEffectPassClass : public RenderStateClass	// NAME 3 agree qwen+sonnet; was Unknown458C10Class: neutral (D10); rs.ini TYPE 'effect_pass' (rs_eff_p.cpp, 0x34 bytes; the client's debug text names it RenderStateEffectPassClass)
{
public:
	RenderStateEffectPassClass(const RenderStateListClass *list, int id, int link_id, unsigned int flags, bool two_sided, bool hidden, char *texture, bool a, bool b, ShaderClass shader);	// 0x458C10  // NAME 5 thunk probable [list 2, id 1, link_id 1, flags 1, two_sided 1, hidden 1, texture 1, a 1, b 1, shader 1]: lands on the order with the const list and char *texture (rs_list.cpp's keys)
	RenderStateEffectPassClass(const RenderStateListClass *list, const RenderStateEffectPassClass &source);	// 0x458DD0	// NAME 5 thunk probable [list 2, source 1]: lands on the order with the const list
	virtual ~RenderStateEffectPassClass();									// 0x458F10 (deleting 0x458DA0)
	virtual RenderStateClass *Clone(const RenderStateListClass *list) const;	// +0x04 0x458FA0	// NAME 5 thunk confirmed [list 2]; was Unknown_04
	virtual void Set_Render_State(RenderStateTrackerClass *owner);					// +0x14 0x459030	// NAME 5 thunk confirmed [owner 2]; was Unknown_14
	virtual void Reset_Render_State(RenderStateTrackerClass *owner);					// +0x18 0x459060	// NAME 5 thunk confirmed [owner 2]; was Unknown_18
	virtual void Pre_Render(RenderStateTrackerClass *owner, RenderInfoClass &rinfo);	// +0x28 0x459080  // NAME 5 thunk confirmed [owner 2, rinfo 2]; was Unknown_28: RenderStateClass's
	virtual void Post_Render(RenderStateTrackerClass *owner, RenderInfoClass &rinfo);	// +0x2C 0x4590F0  // NAME 5 thunk confirmed [owner 2, rinfo 2]; was Unknown_2C: RenderStateClass's
	void Set_Mapper(TextureMapperClass *mapper);	// 0x459120  // NAME 5 thunk probable [mapper 2]; was Unknown_459120: what rs_list.cpp hands it
	TextureMapperClass *Get_Mapper();	// 0x459170	// NAME 5 thunk probable; was Unknown_459170

	MaterialPassClass *MaterialPass;								// +0x2C
	bool TwoSided;													// +0x30
	bool Hidden;													// +0x31
};

class RenderStateScrollingEffectPassClass : public RenderStateEffectPassClass	// NAME 3 agree qwen+sonnet; was Unknown4591A0Class: neutral (D10); rs_eff_p.cpp
{
public:
	RenderStateScrollingEffectPassClass(RenderStateListClass *list, int id, int link_id, unsigned int flags, int next_id, bool two_sided, bool hidden, char *texture, int a, int b, ShaderClass shader, float cycle_time, float start_v, float end_v);	// 0x4591A0	// NAME 1 neutral [list 2, id 1, link_id 1, flags 1, next_id 1, two_sided 2, hidden 2, texture 2, a 1, b 1, shader 2, cycle_time 2, start_v 2, end_v 2]: the class name is a vote (the constructor misses the order under it); texture is char * as the base constructor takes it
	RenderStateScrollingEffectPassClass(RenderStateListClass *list, const RenderStateScrollingEffectPassClass &source);
	virtual ~RenderStateScrollingEffectPassClass();
	virtual void Reset_Render_State(RenderStateTrackerClass *owner);	// NAME 5 thunk confirmed [owner 2]; was Unknown_18
	virtual void Unknown_30(RenderStateTrackerClass *owner, float seconds);	// NAME 1 neutral [owner 2, seconds 2]
	virtual void Unknown_34(float seconds);
	virtual void Unknown_3C();
	virtual void Unknown_4C(float v) = 0;

	RenderStateClass *Get_Next_Render_State();	// NAME 3 agree qwen+sonnet; was Unknown_459630

	float CurrentTime;												// +0x34
	float TimeRate;													// +0x38
	float StartV;													// +0x3C
	float DeltaV;													// +0x40
	int NextID;														// +0x44
	RenderStateClass *NextRenderState;								// +0x48
};
extern char *EffectPassTypeNames[];									// 0xB70E40 ('Axial', 'Silhouette', 'Environment', 'Screen', NULL: EFFECT_PASS_TYPE's names)  // NAME 3 agree qwen+sonnet; was Unknown_B70E40: neutral (D10)

// rs_list.cpp's message state (vtable 0xAE8050, 0x30 bytes): activated, it hands its message to the owner
class RenderStateMessageClass : public RenderStateClass	// NAME 3 agree qwen+sonnet; was Unknown45D840Class: neutral (D10); rs.ini TYPE 'message'
{
public:
	RenderStateMessageClass(const RenderStateListClass *list, int id, int link_id, unsigned int flags, int message);	// 0x45D840  // NAME 1 [message]: the key
	RenderStateMessageClass(const RenderStateListClass *list, const RenderStateMessageClass &source);	// 0x45D8C0
	virtual ~RenderStateMessageClass();									// 0x45D990 (deleting 0x45D890)
	virtual RenderStateClass *Clone(const RenderStateListClass *list) const;	// +0x04 0x45D900	// NAME 5 thunk confirmed [list 2]; was Unknown_04: the override of RenderStateClass::Clone (its own slot misses: the class name is a vote, not the client's)
	virtual void Set_Render_State(RenderStateTrackerClass *owner);					// +0x14 0x45D9B0	// NAME 5 thunk confirmed [owner 2]; was Unknown_14
	// (the bodies are inline at the end of rs_list.cpp: emitted after its templates, the maker 0x45B1E0 calls the constructor)

	int Message;													// +0x2C  // NAME 3 agree qwen+sonnet: rs.ini's MESSAGE
};

#include "rs_proj_sup.h"

// rs_track.cpp's render object (0x100 bytes, Class_ID 0x10001): a render object that shows one render state's
// model at a time
class RenderStateTrackerClass : public RenderObjClass	// NAME 5 thunk confirmed; was RsTrackClass: 59 of the 63 named slots of the class land under this name (12.6 M class-name candidates, the next best 3 slots; 0.018 chance hits expected per name)
{
public:
	RenderStateTrackerClass(const RenderStateListClass &list);	// 0x45FDA0	// NAME 5 thunk confirmed [list 2]: both constructors land on the order with the list by const reference (the pointer forms miss)
	RenderStateTrackerClass(const RenderStateListClass &list, float scale, const Vector3 &hsv);	// 0x45FFB0 (list: ClientClass +0x18's 0x764030)  // NAME 5 thunk confirmed [list 2, scale 2, hsv 2]: the parameters are what 0x6F51D0 passes
	virtual ~RenderStateTrackerClass();										// 0x460CB0	// NAME 5 thunk confirmed: the class name

	virtual RenderObjClass *Clone(void) const;						// 0x4601D0	// NAME 5 thunk confirmed
	virtual const char *Get_Name(void) const;						// 0x4614E0	// NAME 5 thunk confirmed
	virtual const char *Get_Base_Model_Name(void) const;			// 0x461510	// NAME 5 thunk confirmed
	virtual int Get_Num_Polys(void) const;							// 0x4617D0	// NAME 5 thunk confirmed
	virtual void Render(RenderInfoClass &rinfo);					// 0x460FF0	// NAME 5 thunk confirmed [rinfo 2]
	virtual void On_Frame_Update(void);								// 0x461460	// NAME 5 thunk confirmed
	virtual void Validate_Transform(void) const;					// 0x460BF0	// NAME 5 thunk confirmed
	virtual void Set_Transform(const Matrix3D &m);					// 0x461580	// NAME 5 thunk confirmed [m 2]
	virtual void Set_Position(const Vector3 &v);					// 0x4615C0	// NAME 5 thunk confirmed [v 2]
	virtual void Notify_Added(SceneClass *scene);					// 0x461600	// NAME 5 thunk confirmed [scene 2]
	virtual void Notify_Removed(SceneClass *scene);					// 0x461650	// NAME 5 thunk confirmed [scene 2]
	virtual int Get_Num_Sub_Objects(void) const;					// 0x462090	// NAME 5 thunk confirmed
	virtual RenderObjClass *Get_Sub_Object(int index) const;		// 0x4620C0	// NAME 5 thunk probable [index 2]: RenderObjClass's virtual; two buckets outside the near part, inside the slot's window
	virtual int Add_Sub_Object(RenderObjClass *subobj);				// 0x462100	// NAME 5 thunk confirmed [subobj 2]
	virtual int Remove_Sub_Object(RenderObjClass *robj);			// 0x461EF0	// NAME 5 thunk confirmed [robj 2]
	virtual RenderObjClass *Get_Sub_Object_By_Name(const char *name) const;	// 0x461F30	// NAME 5 thunk confirmed [name 2]
	virtual int Get_Num_Sub_Objects_On_Bone(int boneindex) const;	// 0x461F70	// NAME 5 thunk confirmed [boneindex 2]
	virtual RenderObjClass *Get_Sub_Object_On_Bone(int index, int boneindex) const;	// 0x461FB0	// NAME 5 thunk confirmed [index 2, boneindex 2]
	virtual int Get_Sub_Object_Bone_Index(RenderObjClass *subobj) const;	// 0x461FF0	// NAME 5 thunk confirmed [subobj 2]
	virtual int Add_Sub_Object_To_Bone(RenderObjClass *subobj, int bone_index);	// 0x462140	// NAME 5 thunk confirmed [subobj 2, bone_index 2]
	virtual int Remove_Sub_Objects_From_Bone(const char *bname);	// 0x462030	// NAME 5 thunk confirmed [bname 2]
	protected: virtual void Update_Sub_Object_Transforms(void); public:	// 0x461A90	// NAME 5 thunk confirmed: lands on the order as protected (public in RenderObjClass)
	virtual void Set_Animation(HAnimClass *motion, float frame, int anim_mode = ANIM_MODE_MANUAL);	// 0x461540	// NAME 5 thunk confirmed [motion 2, frame 2, anim_mode 2]
	virtual int Get_Num_Bones(void);								// 0x462220	// NAME 5 thunk confirmed
	virtual const char *Get_Bone_Name(int bone_index);				// 0x462250	// NAME 5 thunk confirmed [bone_index 2]
	virtual int Get_Bone_Index(const char *bonename);				// 0x462290	// NAME 5 thunk confirmed [bonename 2]
	virtual const Matrix3D &Get_Bone_Transform(const char *bonename);	// 0x4622D0	// NAME 5 thunk confirmed [bonename 2]
	virtual const Matrix3D &Get_Bone_Transform(int boneindex);		// 0x462320	// NAME 5 thunk confirmed [boneindex 2]
	virtual void Capture_Bone(int bindex);							// 0x462370	// NAME 5 thunk confirmed [bindex 2]
	virtual void Release_Bone(int bindex);							// 0x4623B0	// NAME 5 thunk confirmed [bindex 2]
	virtual bool Is_Bone_Captured(int bindex) const;				// 0x4623F0	// NAME 5 thunk confirmed [bindex 2]
	virtual void Control_Bone(int bindex, const Matrix3D &objtm, bool world_space_translation = false);	// 0x462430	// NAME 5 thunk confirmed [bindex 2, objtm 2, world_space_translation 2]
	virtual bool Cast_Ray(RayCollisionTestClass &raytest);			// 0x461B00	// NAME 5 thunk confirmed [raytest 2]
	virtual bool Cast_AABox(AABoxCollisionTestClass &boxtest);		// 0x461B50	// NAME 5 thunk confirmed [boxtest 2]
	virtual bool Cast_OBBox(OBBoxCollisionTestClass &boxtest);		// 0x461BA0	// NAME 5 thunk confirmed [boxtest 2]
	virtual bool Intersect_AABox(AABoxIntersectionTestClass &boxtest);	// 0x461BF0	// NAME 5 thunk confirmed [boxtest 2]
	virtual bool Intersect_OBBox(OBBoxIntersectionTestClass &boxtest);	// 0x461C40	// NAME 5 thunk confirmed [boxtest 2]
	virtual bool Intersect(IntersectionClass *Intersection, IntersectionResultClass *Final_Result);	// 0x461C90	// NAME 5 thunk confirmed [Intersection 2, Final_Result 2]
	virtual bool Intersect_Sphere(IntersectionClass *Intersection, IntersectionResultClass *Final_Result);	// 0x461CE0	// NAME 5 thunk confirmed [Intersection 2, Final_Result 2]
	virtual bool Intersect_Sphere_Quick(IntersectionClass *Intersection, IntersectionResultClass *Final_Result);	// 0x461D20	// NAME 5 thunk probable [Intersection 2, Final_Result 2]: RenderObjClass's virtual; one bucket outside the near part, inside the slot's window
	virtual const SphereClass &Get_Bounding_Sphere(void) const;		// 0x4616A0	// NAME 5 thunk confirmed
	virtual void Get_Obj_Space_Bounding_Sphere(SphereClass &sphere) const;	// 0x461740	// NAME 5 thunk confirmed [sphere 2]
	virtual void Get_Obj_Space_Bounding_Box(AABoxClass &box) const;	// 0x461780	// NAME 5 thunk confirmed [box 2]
	virtual void Update_Obj_Space_Bounding_Volumes(void);			// 0x461800	// NAME 5 thunk confirmed
	virtual void Prepare_LOD(CameraClass &camera);					// 0x461090	// NAME 5 thunk confirmed [camera 2]
	virtual void Recalculate_Static_LOD_Factors(void);				// 0x4610E0	// NAME 5 thunk confirmed
	virtual void Increment_LOD(void);								// 0x461110	// NAME 5 thunk confirmed
	virtual void Decrement_LOD(void);								// 0x461140	// NAME 5 thunk confirmed
	virtual float Get_Cost(void) const;								// 0x461170	// NAME 5 thunk confirmed
	virtual float Get_Value(void) const;							// 0x4611B0	// NAME 5 thunk confirmed
	virtual float Get_Post_Increment_Value(void) const;				// 0x4611F0	// NAME 5 thunk confirmed
	virtual void Set_LOD_Level(int lod);							// 0x461230	// NAME 5 thunk confirmed [lod 2]
	virtual int Get_LOD_Level(void) const;							// 0x461270	// NAME 5 thunk confirmed
	virtual int Get_LOD_Count(void) const;							// 0x4612A0	// NAME 5 thunk confirmed
	virtual void Set_LOD_Bias(float bias);							// 0x4612D0	// NAME 5 thunk confirmed [bias 2]
	virtual int Calculate_Cost_Value_Arrays(float screen_area, float *values, float *costs) const;	// 0x461310	// NAME 5 thunk confirmed [screen_area 2, values 2, costs 2]
	virtual void Create_Decal(DecalGeneratorClass *generator);		// 0x461360	// NAME 5 thunk confirmed [generator 2]
	virtual void Delete_Decal(uint32 decal_id);						// 0x4613A0	// NAME 5 thunk confirmed [decal_id 2]
	virtual void Set_User_Data(void *value, bool recursive = false);	// 0x4614A0	// NAME 5 thunk confirmed [value 2, recursive 2]
	virtual void Scale(float scale);								// 0x4613E0	// NAME 5 thunk confirmed [scale 2]
	virtual void Scale(float scalex, float scaley, float scalez);	// 0x461420	// NAME 5 thunk confirmed [scalex 2, scaley 2, scalez 2]
	protected: virtual void Update_Cached_Bounding_Volumes(void) const; public:	// 0x461910	// NAME 5 thunk confirmed: lands on the order as protected (as in RenderObjClass)

	virtual void Unknown_1C4(int arg) {}							// +0x1C4 0x4633A0  // NAME 1 [arg]: neutral
	virtual int Class_ID(void) const { return(0x10001); }			// 0x4633C0  // NAME 5 thunk confirmed
	RenderStateTrackerClass(const RenderStateTrackerClass &src) : RenderObjClass(src), RenderStateList(src.RenderStateList) {}	// in class, never called: the client emits the deleting destructor 0x4633E0 right after Class_ID, among the .pch's lagged header inlines, where an in-class constructor puts it  // NAME 2 builder [src 2]: the copy constructor  // PLACEMENT: provisional (D137): uncalled copy constructor by emission order alone
	virtual bool Update_Animation();										// +0x1C8 0x460E80 (On_Frame_Update: the animation step)  // NAME 3 agree qwen+sonnet; was Unknown_1C8: neutral (D10)
	virtual void Set_Current_State(RenderStateClass *state, RenderObjClass *robj);	// +0x1CC 0x460940 (the state switch)  // NAME 3 agree qwen+sonnet [state 1 neutral, robj 1 neutral]; was Unknown_1CC: neutral
	virtual bool Unknown_1D0(RenderStateClass *state, const char *bone_path, RenderObjClass *robj, int arg2);	// +0x1D0 0x4609C0 (adds robj on a bone path; ret 0x10)  // NAME 1 neutral [state 2, bone_path 2, robj 2, arg2 1]: unknown_458710.cpp passes the bone state, this (state was int arg)
	virtual void Unknown_1D4(RenderStateClass *state, int message, Sound3DClass *sound);	// +0x1D4 0x462070  // NAME 1 neutral [state 2, message 2, sound 2]: what rs_sound.cpp passes (this, Message, Sound; were int a, b, c)
	virtual void Unknown_1D8(RenderStateClass *state, int message);		// +0x1D8 0x460BA0  // NAME 1 neutral [state 2, message 2]: what unknown_45d840.cpp passes (this, Message; were int a, b)

	void Set_Render_Object(RenderObjClass *robj);						// 0x460260 (the shown model)  // NAME 3 agree qwen+sonnet [robj 1 neutral]; was Unknown_460260: neutral
	RenderObjClass *Clone_Render_Object();								// 0x460410  // NAME 3 agree qwen+sonnet; was Unknown_460410: neutral (D10)
	void Activate_Render_State(RenderStateClass *State, int depth);	// 0x460440 (activates a state and its links)  // NAME 5 thunk probable [State 5 assert, depth 2]; was Activate_State_Chain (Unknown_460440): the overload of Activate_Render_State(int)
	void Activate_Render_State(int render_state_id);						// 0x4604D0 (ACTIVATE_RENDER_STATE 48)	// NAME 5 thunk probable [render_state_id 2]; was Unknown_4604D0: the voted name lands on the order under the class name RenderStateTrackerClass
	void Unknown_4605A0(int render_state_id, float seconds);		// 0x4605A0 (the state's Unknown_44: rs_hanim.cpp fades out over seconds)	// NAME 1 neutral [render_state_id 2, seconds 1]: neutral
	void Unknown_4605E0(int render_state_id, float seconds);		// 0x4605E0 (activates it, then its Unknown_48: fades in)	// NAME 1 neutral [render_state_id 2, seconds 1]: neutral
	void Deactivate_Render_State(RenderStateClass *State, int depth);	// 0x460710 (deactivates a state chain)  // NAME 5 thunk probable [State 5 assert, depth 2]; was Unknown_460710: the overload of Deactivate_Render_State(int)
	void Deactivate_Render_State(int render_state_id);						// 0x460780 (DEACTIVATE_RENDER_STATE 50)	// NAME 5 thunk probable [render_state_id 2]; was Unknown_460780: the voted name lands on the order under the class name RenderStateTrackerClass
	bool Is_Render_State_Activated(int render_state_id);	// 0x460810  // NAME 5 thunk probable [render_state_id 2]; was Unknown_460810
	void Activate_Next_Render_State(int render_state_id);						// 0x460850 (ACTIVATE_NEXT_RENDER_STATE 49)	// NAME 3 agree qwen+sonnet [render_state_id 2]; was Unknown_460850
	void Unknown_460880(int render_state_id, int link_id);			// 0x460880 (INIT_RENDER_STATE 47)	// NAME 1 neutral [render_state_id 2, link_id 2]
	void Unknown_460BC0();											// 0x460BC0  // NAME 1: neutral (D10)
	int Remove_Sub_Object(RenderObjClass *obj, const char *bone_path);	// 0x461D60 (removes obj from a bone path)  // NAME 5 thunk probable [obj 2, bone_path 2]; was Unknown_461D60: the overload of the RenderObjClass virtual (the last type is open at the tail: char * lands too)
	void Add_Anim_Combo_Data(HAnimComboDataClass *data);					// 0x462180  // NAME 3 agree qwen+sonnet [data 3 agree]; was Unknown_462180: neutral
	void Create_Projection_Source(ProjectionDefClass *def, ProjectionManagerClass *manager);	// 0x462470: the projector caster  // NAME 3 agree qwen+sonnet [def 2 builder, manager 2 builder]; was Unknown_462470: the caster's
	void Unknown_462530(int a);										// 0x462530	// NAME 1 neutral [a 1]: neutral
	void Remove_Projection_Source();											// 0x462610  // NAME 3 agree qwen+sonnet; was Unknown_462610: neutral (D10)
	void Remove_Projection_Target();											// 0x462650  // NAME 3 agree qwen+sonnet; was Unknown_462650: neutral (D10)
	void Create_Culling_Object();											// 0x462690  // NAME 3 agree qwen+sonnet; was Unknown_462690: neutral (D10)
	void Remove_Culling_Object(); // 0x462760  // NAME 2 builder
	RenderObjClass *Peek_Render_Object() const
	{
		if (!RenderStateList.Current) return NULL;
		return RenderStateList.Current->Peek_Render_Object();
	}

	unsigned char Flags;										// +0x8C  // NAME 3 agree qwen+sonnet; was Unknown8C: neutral (D10)
	RenderStateListClass RenderStateList;							// +0x90 (the assert's)
	bool StateChanged;													// +0xC0  // NAME 3 agree qwen+sonnet; was UnknownC0: neutral (D10)
	HAnimComboClass *AnimCombo;										// +0xC4  // NAME 3 agree qwen+sonnet; was UnknownC4: neutral (D10)
	ProjectionCasterClass *UnknownC8;									// +0xC8  // NAME 1: neutral (D10)
	Unknown45DC80Class *ProjectionTarget;									// +0xCC  // NAME 3 agree qwen+sonnet; was UnknownCC: neutral (D10)
	CullableClass *CullingObject;									// +0xD0 (the assert's) // NAME 5 assert: CullingObject != 0 at0x462530
	bool TransformDirty;													// +0xD4  // NAME 3 agree qwen+sonnet; was UnknownD4: neutral (D10)
	SphereClass ObjSpaceBoundingSphere;											// +0xD8 (object space)  // NAME 3 agree qwen+sonnet; was UnknownD8: neutral (D10)
	AABoxClass ObjSpaceBoundingBox;											// +0xE8 (object space)  // NAME 3 agree qwen+sonnet; was UnknownE8: neutral (D10)
};

#include "cullsys.h"

// 0x462690's CullingObject (vtable 0xAE871C: RefCountClass's Delete_This, the deleting destructor 0x463410). Declared
// here, after RenderStateTrackerClass: the client emits its deleting destructor and destructor (0x463410, 0x463440) among
// this header's precompiled inline bodies, after the tracker's (0x4633A0, 0x4633C0); declared in rs_track.cpp they follow their first user 0x462690
class Unknown462690Class : public CullableClass	// NAME 1: neutral (D10)
{
public:
	Unknown462690Class(RenderStateTrackerClass *owner) : Owner(owner), Flags(0) {}	// NAME 1 neutral [owner 2]: the class is a placeholder
	RenderStateTrackerClass *Owner;			// +0x28  // NAME 3 agree qwen+sonnet: neutral (D10)
	int Flags;					// +0x2C  // NAME 3 agree qwen+sonnet; was Unknown2C: neutral (D10)
};

#endif
