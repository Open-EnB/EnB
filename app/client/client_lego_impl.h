// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\client_lego_impl.h (name assumed from
**	client_lego_impl.cpp, whose __FILE__ is 'e:\build\beta\G\app\Client\client_lego_impl.cpp')
**
**	A "lego" is one part of an assembled model (a ship's hull, its engines, its weapons...): a render
**	object hung on a bone ("knob") of its parent's render object, found by a LegoBoneNameClass
**	path. ClientLegoImplClass (0xA0 bytes, vtables 0xB02F1C / 0xB02F10) is the client's lego: its
**	children by bone name, the children it could not attach yet (orphans), its asset's bone map
**	(cbasset.ini's sections, one map per asset id, shared through _Global_Bone_Maps) and its
**	radius, the furthest child's reach. Declared as far as the rebuilt functions need.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __CLIENT_LEGO_IMPL_H  // NAME 2 d24 [client_lego_impl.h]: header name assumed from the client's client_lego_impl.cpp
#define __CLIENT_LEGO_IMPL_H

#include <string>
#include <vector>
#include <hash_map.h>
#include "..\shared\g_assert.h"
#include "..\..\wwlib\refcount.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\wwmath\matrix3d.h"
#include "..\..\ww3d2\rendobj.h"
#include "..\common\lego_identifier.h"


class LegoParentClass;
class LegoKnobClass;
class LegoBoneMapClass;

// A lego (the abstract base: vtable 0xB02F88, every slot but Delete_This pure).
class ClientLegoInterface : public RefCountClass  // NAME 5 thunk confirmed: 18 of 24 slots, chance 3.6e-56; was LegoClass
{
public:
	virtual ~ClientLegoInterface(void) = 0;									// +0x04
	virtual const LegoBoneNameClass &Get_Bone_Name(void) const = 0;	// +0x08  // NAME 5 thunk probable; was Get_Identifier
	virtual float Get_Scale(void) const = 0;						// +0x0C  // NAME 2: what it returns
	virtual void Set_Scale(float scale) = 0;						// +0x10  // NAME 2: what it does
	virtual float Get_Radius(void) const = 0;						// +0x14  // NAME 2: what it returns
	virtual void Unknown_18(bool unknown) = 0;						// +0x18: Attach passes the parent's +0x65  // NAME 1: neutral (D10)
	virtual void Process(void) = 0;								// +0x1C: recursive over the children  // NAME 5 thunk probable; was Unknown_1C
	virtual void Set_Render_Object(int asset_id, const RefCountPtr<RenderObjClass> &render_object) = 0;	// +0x20  // NAME 5 thunk probable [asset_id 2, render_object 2] ; was Init
	virtual RefCountPtr<RenderObjClass> Peek_Render_Object(void) const = 0;	// +0x24  // NAME 5 thunk probable; was Get_Render_Object
	virtual RefCountPtr<ClientLegoInterface> Find(const LegoBoneNameClass &id) const = 0;	// +0x28: a lego below this one, by its identifier  // NAME 2 [id 1] : what it does
	virtual Matrix3D Get_Lego_Transform(const LegoBoneNameClass &id) const = 0;	// +0x2C: the bone a lego below this one hangs on  // NAME 2 [id 1] : what it returns
	virtual void Add(const RefCountPtr<ClientLegoInterface> &lego) = 0;		// +0x30: hangs a lego below this one, or keeps it as an orphan  // NAME 2 [lego 2] : what it does
	virtual RefCountPtr<ClientLegoInterface> Remove(const LegoBoneNameClass &id) = 0;	// +0x34: takes a lego below this one off; its own children wait as orphans  // NAME 2 [id 1] : what it does
	virtual void Detach_All(std::vector<RefCountPtr<ClientLegoInterface> > &legos) = 0;	// +0x38  // NAME 2 [legos 2] : what it does
	virtual void Unknown_3C(const std::string &data) = 0;			// +0x3C: the attachment's data string (0x732DCA)  // NAME 1 neutral [data 2]: the only body is empty
	virtual void Set_Parent(LegoParentClass *parent) = 0;			// +0x40: the client's assert 'parent'  // NAME 2: what it does
	virtual void Clear_Parent(void) = 0;							// +0x44  // NAME 2: what it does
	virtual void On_Radius_Changed(void) = 0;							// +0x48	// NAME 5 thunk confirmed; was Notify_Parent: override of the slot the rows name (0x40F9E3, 0x4172A6)
	virtual const Matrix3D &Get_Transform(void) const = 0;			// +0x4C  // NAME 2: what it returns
};

// LegoSplitStruct (where one identifier sits relative to another): lego_identifier.h

// What a lego's parent is told (vtable 0xB02F7C, both slots pure).
class LegoParentClass  // NAME 1 [LegoParentClass]: neutral (D10), the client's 'Parent' member
{
public:
	virtual void On_Child_Transform_Changed(const LegoBoneNameClass &id) = 0;	// +0x00: Init tells the parent; re-controls the child's bone  // NAME 5 thunk probable [id 1]; was Child_Moved
	virtual void On_Child_Radius_Changed(const LegoBoneNameClass &id) = 0;	// +0x04: a child's radius changed  // NAME 5 thunk probable [id 1]; was Child_Changed
};

class ClientLegoImplClass : public ClientLegoInterface, public LegoParentClass  // NAME 2 d24 [ClientLegoImplClass]: by convention (D24) from the client's client_lego_impl.cpp
{
public:
	ClientLegoImplClass(const LegoBoneNameClass &id, int unknown);	// 0x729FC0  // NAME 1 [unknown, ClientLegoImplClass 2, id 1]: neutral (D10)
	virtual ~ClientLegoImplClass(void);								// 0x72A340

	static void Initialize(const std::string &filename);		// 0x729BF0  // NAME 5 thunk probable [filename 2] ; was Init_Bone_Maps
	static void Shutdown_Bone_Maps(void);							// 0x729D60  // NAME 2: what it does
	static RefCountPtr<LegoBoneMapClass> Get_Bone_Map(int asset_id);	// 0x72D3E0: one map per asset id, loaded once  // NAME 3 agree qwen+sonnet: what it returns
	static RefCountPtr<ClientLegoInterface> Create(const LegoBoneNameClass &id, int unknown, int asset_id, const RefCountPtr<RenderObjClass> &render_object);	// 0x729E00  // NAME 3 agree qwen+sonnet [id 1, unknown 1, asset_id 2, render_object 2] : what it does

	virtual const LegoBoneNameClass &Get_Bone_Name(void) const;  // NAME 5 thunk probable; was Get_Identifier
	virtual float Get_Scale(void) const;							// 0x72A5C0
	virtual void Set_Scale(float scale);							// 0x72A5E0
	virtual float Get_Radius(void) const;							// 0x72A6C0
	virtual void Unknown_18(bool unknown);							// 0x72A6E0
	virtual void Process(void);									// 0x72A700  // NAME 5 thunk probable; was Unknown_1C
	virtual void Set_Render_Object(int asset_id, const RefCountPtr<RenderObjClass> &render_object);	// 0x72A7C0  // NAME 5 thunk probable [asset_id 2, render_object 2] ; was Init
	virtual RefCountPtr<RenderObjClass> Peek_Render_Object(void) const;	// 0x72AB80  // NAME 5 thunk probable; was Get_Render_Object
	virtual RefCountPtr<ClientLegoInterface> Find(const LegoBoneNameClass &id) const;  // NAME 2 builder [id 1]: 0x72ABB0
	virtual Matrix3D Get_Lego_Transform(const LegoBoneNameClass &id) const;  // NAME 2 builder [id 1]: 0x72B000
	virtual void Add(const RefCountPtr<ClientLegoInterface> &lego);			// 0x72B7F0  // NAME 2 builder [lego 2]
	virtual RefCountPtr<ClientLegoInterface> Remove(const LegoBoneNameClass &id);  // NAME 2 builder [id 1]: 0x72C1D0
	virtual void Detach_All(std::vector<RefCountPtr<ClientLegoInterface> > &legos);	// 0x72C8B0  // NAME 2 builder [legos 2]
	virtual void Unknown_3C(const std::string &data);				// 0x72CBF0  // NAME 1 neutral [data 2]: empty
	virtual void Set_Parent(LegoParentClass *parent);				// 0x72CAE0
	virtual void Clear_Parent(void);								// 0x72CB50
	virtual void On_Radius_Changed(void);								// 0x72CB90	// NAME 5 thunk confirmed; was Notify_Parent
	virtual const Matrix3D &Get_Transform(void) const;				// 0x72CBD0

	protected: virtual void On_Child_Transform_Changed(const LegoBoneNameClass &id); public:  // NAME 5 thunk probable [id 1]; was Child_Moved
	protected: virtual void On_Child_Radius_Changed(const LegoBoneNameClass &id); public:  // NAME 5 thunk probable [id 1]; was Child_Changed

	void Attach_Child(const RefCountPtr<ClientLegoInterface> &child, const RefCountPtr<RenderObjClass> &render_object, const RefCountPtr<LegoKnobClass> &knob);	// 0x72D0E0  // NAME 3 agree qwen+sonnet [child 2, render_object 2, knob 2] ; was Attach: what it does
	void Detach_Child(const RefCountPtr<ClientLegoInterface> &child, const RefCountPtr<RenderObjClass> &render_object, const RefCountPtr<LegoKnobClass> &knob);	// 0x72D2A0  // NAME 3 agree qwen+sonnet [child 2, render_object 2, knob 2] ; was Detach: what it does
	void Update_Radius(void);										// 0x72CC10: the client's assert '!BoneMap'  // NAME 3 agree qwen+sonnet: what it does

	// (the two values are nested types, each before its map: the client emits the members of vector<RefCountPtr<ClientLegoInterface> >
	// (0x72ED10-0x72EF40) between the two maps')
	class ChildData  // NAME 5 thunk: 3 of 3 slots: a child lego and the knob it hangs on
	{
	public:
		ChildData(void) {}					// 0x72C040  // NAME 5 thunk
		RefCountPtr<ClientLegoInterface> Child;									// +0x00: the client's asserts '!child'  // NAME 2: what it holds
		RefCountPtr<LegoKnobClass> Knob;								// +0x04: the client's asserts '!knob'  // NAME 2: what it holds
	};
	std::hash_map<std::string, ChildData> Children;			// +0x0C: the client's asserts  // NAME 5 assert: the client's 'Children.empty() && Orphans.empty()'
	// The children of a lego that lost their knob, 0x18 bytes, vtable 0xB02FE8.
	class ChildOrphanData : public RefCountClass  // NAME 5 thunk: 5 of 5 slots; the client's 'child_orphan_data' local
	{
	public:
		std::vector<RefCountPtr<ClientLegoInterface> > Legos;						// +0x08  // NAME 3 agree qwen+sonnet: what it holds
	};
	std::hash_map<std::string, RefCountPtr<ChildOrphanData> > Orphans;	// +0x24: the client's asserts  // NAME 5 assert: the client's 'Children.empty() && Orphans.empty()'
	LegoBoneNameClass Identifier;									// +0x3C  // NAME 3 agree qwen+sonnet: what it holds
	int Unknown50;													// +0x50: the constructor's second argument  // NAME 1: neutral (D10)
	int AssetId;													// +0x54: -1 until Init  // NAME 3 agree qwen+sonnet: Init's asset_id (the client's assert 'asset_id < 0')
	RefCountPtr<LegoBoneMapClass> BoneMap;							// +0x58: the client's assert '!BoneMap'
	float Scale;													// +0x5C  // NAME 3 agree qwen+sonnet: what Set_Scale sets
	float Radius;													// +0x60  // NAME 2: what Update_Radius sets
	bool Unknown64;													// +0x64  // NAME 1: neutral (D10)
	bool Unknown65;													// +0x65  // NAME 1: neutral (D10)
	RefCountPtr<RenderObjClass> RenderObject;						// +0x68: the client's asserts '!RenderObject'
	Matrix3D Transform;												// +0x6C  // NAME 2: what Get_Transform returns
	LegoParentClass *Parent;										// +0x9C: the client's asserts 'Parent'

};

// A bone of an asset that a child lego can hang on (a "knob"): reference counted.
class LegoKnobClass : public RefCountClass  // NAME 1 [LegoKnobClass]: neutral (D10), the client's 'knob' locals
{
public:
	LegoKnobClass(std::string bone_name, int bone_index);			// 0x72DE40  // NAME 1 neutral [bone_name 2, bone_index 2]: a constructor, as its class
	virtual ~LegoKnobClass(void);									// 0x72E020: declared (the client's stores the vtable first)  // NAME 1 neutral: a destructor, as its class

	int Get_Bone_Index(void) const { return(BoneIndex); }		// (inline at its four readers)  // NAME 2 builder: what it returns

	std::string BoneName;											// +0x08: what Add_Sub_Object_To_Bone gets  // NAME 3 agree qwen+sonnet: what it holds
	int BoneIndex;													// +0x18: what Capture_Bone / Release_Bone get  // NAME 3 agree qwen+sonnet: what it holds
};

// One asset's knobs by bone name (cbasset.ini), 0x24 bytes, vtable 0xB02FF4.
class LegoBoneMapClass : public RefCountClass  // NAME 1 [LegoBoneMapClass]: neutral (D10), the client's 'BoneMap' member
{
public:
	typedef std::hash_map<std::string, RefCountPtr<LegoKnobClass> > KnobMapType;	// NAME 2 builder: Knobs and the iterator in Find_Knob

	LegoBoneMapClass(int asset_id);									// 0x72D5F0: cbasset.ini's BASE-n section and its Mount sections  // NAME 1 neutral [asset_id 2]: a constructor, as its class
	virtual ~LegoBoneMapClass(void);								// 0x72DC10  // NAME 1 neutral: a destructor, as its class
	protected: RefCountPtr<LegoKnobClass> Find_Knob(const std::string &bone_name); friend class ClientLegoImplClass; public:	// 0x72DDA0  // NAME 5 thunk probable [bone_name 2 builder]; was Get_Knob: protected (IAE), the client lego impl a friend

	KnobMapType Knobs;											// +0x08  // NAME 3 agree qwen+sonnet: what it holds
	float Radius;													// +0x20: the asset's own radius  // NAME 2: what it holds
};

#endif
