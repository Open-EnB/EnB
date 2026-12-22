// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\slot_data_render.h (name assumed from slot_data_render.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\Client\slot_data_render.cpp' at 0xB91684; the client holds no string of this header)
**
**	The base of what draws a slot's item: table 0xAFD810, constructor 0x6A7B60, destructor 0x6A80D0, 0x2C bytes (the
**	factory 0x6A90A0 makes its derived classes), with the one-line virtuals its table shares with the other derived classes.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef SLOT_DATA_RENDER_H
#define SLOT_DATA_RENDER_H

#include <string>
#include "always.h"
#include "refcount.h"
#include "..\..\wwlib\ref_ptr.h"

class RenderObjClass;
class SceneClass;
class TextureClass;
class Vector3;
class SlotDataClass;
class SkillRenderClass; class SlotDataInterface;
void Unknown_6A93E0(const char *value, std::string &string);	const char *Unknown_6A9660(const char *serial_string, std::string &string);	// 0x6A93E0 / 0x6A9660 (skill_render.cpp's too; above the class: as the header's last declaration, right before duration.h's template, VC6 fails C1001 at duration.h(25) in inv_render.cpp)  // NAME 1 neutral [Unknown_6A93E0 1 neutral, Unknown_6A9660 1 neutral, value 1 neutral, string 1 neutral, serial_string 1 neutral, string 1 neutral]: 0x6A93E0 appends '<value/>' to string, 0x6A9660 reads one such field back; six descriptive names missed the thunk order (D10)

class SlotDataRenderClass : public RefCountClass	// NAME 2 d24: class-from-file (D24) for app\Client\slot_data_render.cpp
{
public:
	protected: SlotDataRenderClass();													// 0x6A7B60  // NAME 5 thunk confirmed
	virtual ~SlotDataRenderClass();											// +0x04 0x6A80D0 (deleting 0x6A7BD0)  // NAME 5 thunk confirmed
	protected: virtual bool Init(SlotDataClass *sd, RenderObjClass *robj); friend SlotDataRenderClass *Unknown_6A90A0(int kind, SlotDataInterface *iface, RenderObjClass *robj);		// +0x08 0x6A7C00  // NAME 5 thunk confirmed [sd 2, robj 1]: 0x6A7310's FAIL_IF
	public: virtual void Unknown_0C(std::string &string);							// +0x0C 0x6A82F0 (appends its state)  // NAME 1 [string]: neutral
	virtual const char *Unknown_10(const char *state);						// +0x10 0x6A8430 (reads it back)  // NAME 2 builder [state]: its FAIL_IF
	virtual SlotDataRenderClass *Unknown_14() { return(this); }				// +0x14 0x68B410
	virtual void *Unknown_18() { return(0); }								// +0x18 0x68B430
	virtual void *Unknown_1C() { return(0); }								// +0x1C 0x68C0F0
	virtual SkillRenderClass *Unknown_20() { return(0); }					// +0x20 0x68B450 (SkillRenderClass: itself)
	virtual void *Unknown_24() { return(0); }								// +0x24 0x68B470
	virtual const char *Get_Tooltip_String(std::string *string);					// +0x28 0x6A8610  // NAME 5 thunk confirmed [string 2]; was Unknown_28: all five slots land
	virtual void Update_Render(bool force);									// +0x2C 0x6A87A0  // NAME 5 thunk [force 3 agree]: neutral / thunk order confirmed, binary.md 5.11
	virtual int Set_Sort_Level(int level);										// +0x30 0x6A89A0 (the sort level, one below)	// NAME 5 thunk confirmed [level 3 agree]; was Unknown_30
	virtual TextureClass *Unknown_34() { return(0); }						// +0x34 0x6A7BB0 (the slot's texture)
	virtual bool Unknown_38(Vector3 &color) { return(false); }				// +0x38 0x68B490  // NAME 3 agree qwen+sonnet [color]: neutral
	virtual void Unknown_3C() {}											// +0x3C 0x68B4B0
	virtual void Set_Slot(int slot);										// +0x40 0x6A8730  // NAME 5 thunk [slot 3 agree]: neutral / thunk order confirmed, binary.md 5.11
	virtual void Unknown_44(SlotDataRenderClass *render);					// +0x44 0x6A8760  // NAME 2 builder [render]: its FAIL_IF
	virtual const char *Unknown_48() { return("InvItem"); }					// +0x48 0x68B4D0 (the model's name)
	virtual const char *Unknown_4C();										// +0x4C 0x6A8980 (the empty slot's texture)

	int Get_Slot() { return(Unknown20); }									// (0x6A6EA0's register)  // NAME 3 agree qwen+sonnet: the accessor of Unknown20, the slot
	protected: void Set_Texture(TextureClass *texture); public:								// 0x6A89D0  // NAME 5 thunk [texture 3 agree]: neutral / thunk order probable, binary.md 5.11
	void Delete_Texture(TextureClass *texture);								// 0x6A8A40 (Unknown10's)  // NAME 5 thunk confirmed [texture 2]: the client's anchored thunk 0x409E3A; was Unknown_6A8A40
	protected: void Set_Mask(bool on); public:											// 0x6A8AB0 (Mask on or off the container; inv_render.cpp's)	// NAME 5 thunk probable [on 3 agree]; was Unknown_6A8AB0
	int Unknown_6A8B30();													// 0x6A8B30 (the sort level, or 8)
	void Add_To_Scene(SceneClass *scene);									// 0x6A8B60 (AddedToScene)  // NAME 5 thunk [scene 3 agree]: its FAIL_IF / thunk order probable, binary.md 5.11
	void Remove_From_Scene();													// 0x6A8C40 (off the scene)	// NAME 5 thunk probable; was Unknown_6A8C40
	void Set_Position(const Vector3 &position);							// 0x6A8CC0 (the container's position)  // NAME 5 thunk [position 3 agree]: RenderObjClass::Set_Position / thunk order probable, binary.md 5.11
	void Unknown_6A8D00(SlotDataRenderClass *icon);							// 0x6A8D00 (IsSubIcon on)  // NAME 2 builder [icon]: its FAIL_IF
	void Unknown_6A8DF0(SlotDataRenderClass *icon);							// 0x6A8DF0 (IsSubIcon off)  // NAME 2 builder [icon]: its FAIL_IF
	void Unknown_6A8EC0();													// 0x6A8EC0 (Unknown10 off the scene)
	protected: void Add_Sub_Object(RenderObjClass *robj); public:								// 0x6A8F00 (onto the container)	// NAME 5 thunk probable [robj 2]; was Unknown_6A8F00
	protected: void Remove_Sub_Object(RenderObjClass *robj); public:								// 0x6A8FE0 (off it)	// NAME 5 thunk probable [robj 2]; was Unknown_6A8FE0

	SlotDataClass *SlotData;												// +0x08  // NAME 5 assert: slot_data_render.cpp l.89
	RenderObjClass *Mesh;													// +0x0C  // NAME 5 assert: slot_data_render.cpp l.110
	RefCountPtr<RenderObjClass> Unknown10;									// +0x10 ('inv_blank01')
	RefCountPtr<RenderObjClass> Mask;										// +0x14 ('inv_blank01', 'icon_mask.tga')  // NAME 5 assert: slot_data_render.cpp l.291
	RenderObjClass *Container;												// +0x18  // NAME 5 assert: slot_data_render.cpp l.125
	int BoneIndex;															// +0x1C (the bone)	// NAME 3 agree qwen+sonnet; was Unknown1C
	int Unknown20;															// +0x20 (the slot; -1)
	TextureClass *Unknown24;												// +0x24 (the texture)
	bool AddedToScene : 1;													// +0x28 bit 0  // NAME 2 builder: 0x6A80D0's FAIL_IF
	bool IsSubIcon : 1;														// +0x28 bit 1  // NAME 2 builder: 0x6A8D00's assert
};

#endif
