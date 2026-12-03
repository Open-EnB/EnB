// Earth & Beyond client (reconstruction): the aux-data root's object (AuxDataClass).
// Notes at the end of the file.
// NAME 2 d24 [auxdata.cpp]: source name assumed from the client's auxdata.h and its class; the object 0x4A3B40-0x4A4780 has no assert and no __FILE__; AuxDataClass by the thunk order (binary.md 5.11: ??0AuxDataClass@@QAE@HPBD@Z bucket 6310 in slot 0x40A44D's window 6310-6315, ??_G 14896 in 14889-14901, ??_E 3 in 1-7), the file by the class and by its place right before bitset.cpp, the first of shared/auxdata's objects in the link
#include <windows.h>
#include <mmsystem.h>

#pragma comment(lib, "winmm.lib")
#include "unknown_root_time.h"
static bool TicksFirst = true;			// 0xB72FF8
static DWORD TicksStart;				// 0xBE3A6C

unsigned int Get_Milliseconds()
{
	if (TicksFirst) {
		TicksStart = timeGetTime();
		TicksFirst = false;
		return 0;
	}
	return timeGetTime() - TicksStart;
}

#include "auxdata.h"	// (after the clock: permstr.h's static, 0x4A3B80, follows 0x4A3B40)
#include "encode.h"
#include "linearbu.h"
#include "policy.h"
#include "unknown_changes.h"

AuxDataClass::AuxDataClass(int unknown, const char *name) : DeltaContainer(name), Unknown9C(unknown)	// NAME 5 thunk A [unknown 1, name 2]
{
}

// (the destructor 0x4A3D30 is inline in auxdata.h)



LinearBuffer *AuxDataClass::Encode(PolicyClass *policy, DeltaChangeTableClass *changes)	// NAME 2 builder [policy 2, changes 2]
{
	UpdateCollectorClass collector(policy, changes);
	Accept(collector);
	if (collector.Updated.Count == 0 && collector.Defaulted.Count == 0 && collector.Cleared.Count == 0) {
		return 0;
	}
	LinearBuffer *buf = new LinearBuffer(0x400, 0x400);
	DeltaListSetClass set(&collector.Updated, &collector.Defaulted, &collector.Cleared);
	int count = Unknown98;
	RecordTableClass records(count, &collector.Updated, &collector.Defaulted, &collector.Cleared);
	int updated = set.Lists[0]->Count;
	int defaulted = set.Lists[1]->Count;
	int cleared = set.Lists[2]->Count;
	if (4 * (updated + defaulted + cleared) + 12 <= records.Get_Total_Size()) {
		char encoding = 0;
		if (buf->Write(&encoding, 1) != 1 || !set.Write(buf)) {
			delete buf;
			return 0;
		}
	} else {
		char encoding = 1;
		if (buf->Write(&encoding, 1) != 1 || !records.Write_All(buf)) {
			delete buf;
			return 0;
		}
	}
	return buf;
}

bool DeltaContainer::Decode(LinearBuffer &buf, const DurationClass &base)
{
	char encoding;
	buf.Read(&encoding, 1);
	DeltaCodecClass *codec;
	if (encoding == 0) {
		codec = &TheRecordCodec;
	} else {
		codec = Get_Tree_Codec();
	}
	return codec->Decode(this, buf, base);
}

UnknownSendRootClass::UnknownSendRootClass(int unknown, const char *) : AuxDataClass(unknown, "Hull"), Policy(0), Changes(0)	// NAME 1 neutral [unknown 1]: the class's placeholder name
{
}

// The send root's policy (Unknown_48): a rule set enabled always, with one rule, "*" INCLUDE.
// vtable 0xAEACA8: a rule set with a condition of its own
class PolicyConditionalSetClass : public PolicyRuleSetClass  // NAME 2: describes what it does
{
public:
	PolicyConditionalSetClass(const RefCountPtr<PolicyConditionClass> &condition) : Condition(condition) {}	// NAME 2 builder [condition 2]
	virtual RefCountPtr<PolicyConditionClass> Get_Condition(int, int) { return Condition; }	// 0x4A4320  // NAME 2 builder: the base's slot name (policy.h)

	RefCountPtr<PolicyConditionClass> Condition;		// +0x18  // NAME 3 agree qwen+sonnet: describes what it does
};

// vtable 0xAEACC0: a condition that is always true
class AlwaysTrueConditionClass : public PolicyConditionClass  // NAME 3 agree qwen+sonnet; was PolicyAlwaysClass: describes what it does
{
public:
	virtual void Attach(PolicyStateClass *, int) {}					// 0x4A42D0
	virtual bool Evaluate(int, int) { return true; }					// 0x4A4400  // NAME 2 builder: the base's slot name (policy.h)
};

// The always-true condition, made through one inline layer: Unknown_48 calls PolicyConditionClass's // device (D302): inline-layer, holds 0x4A4520 0x4A4540 0x4A4570 0x4A40B0
// constructor 0x4A4520 out of line (the budget drops that deepest expansion), as the client does
inline PolicyConditionClass *Create_Always_True_Condition() { return new AlwaysTrueConditionClass; }  // device (D302): inline-helper, holds 0x4A4520 0x4A4540 0x4A4570 0x4A40B0	// NAME 3 agree qwen+sonnet; was New_Always: describes what it does

// vtable 0xAEAC9C: every field INCLUDE, always
class IncludeAllRuleSetClass : public PolicyConditionalSetClass  // NAME 3 agree qwen+sonnet; was PolicyIncludeAllClass: describes what it does
{
public:
	IncludeAllRuleSetClass() : PolicyConditionalSetClass(Create_NEW(Create_Always_True_Condition()))
	{
		AuxDataName name("*");
		Add_Rule(name, INCLUDE, -1);
	}
};

void UnknownSendRootClass::Initialize()
{
	DeltaContainer::Initialize();
	IncludeAllRuleSetClass *rule_set = new IncludeAllRuleSetClass;
	Policy = new PolicyClass;
	Policy->Add(rule_set);
	PolicyState = Policy->Create_State(0, 0);
	Policy->Bind(PolicyState, this);
	Changes = new DeltaChangeTableClass(this);
}

UnknownSendRootClass::~UnknownSendRootClass()
{
	delete Policy;
	delete PolicyState;
	delete Changes;
}

LinearBuffer *UnknownSendRootClass::Encode_Changes(unsigned int time)
{
	Changes->Time = time;
	if (Changes->Root->Dirty || Changes->Delta->ChangeState != Changes->Root->Stamp) {
		Changes->Scan();
	}
	if (Changes->Entries[Unknown7C].Changed > 0) {
		return Encode(Policy, Changes);
	}
	return 0;
}

// 0x4B0860: in another object (0x4AF.../0x4B0..., not attributed either); here until it has a file
void DeltaVisitorClass::Visit_Children(DeltaContainer *delta)
{
	int count = delta->Children.size();
	for (int i = 0; i < count; i++) {
		delta->Children[i]->Accept(*this);
	}
}

/*
**	Reconstruction notes
**
**	client.exe 0x4A3B40-0x4A4780 (no assert, no __FILE__: the file name follows the class's, see the head;
**	it was unknown_root.cpp until run 2026-12-03-day, AX). Rebuilt here:
**	* Get_Milliseconds 0x4A3B40, the aux-data clock (TicksFirst 0xB72FF8, TicksStart 0xBE3A6C).
**	* AuxDataClass (vtable 0xAEAB88, size 0xA0): constructor 0x4A3BD0 (int, name: the int at
**	  +0x9C), destructor 0x4A3D30 (deleting 0x4A3D00). The 10 roots of the CREATE factory 0x6F6000
**	  and the Player root 0x752510 derive from it (app/client/aux_roots.h and the headers it includes).
**	* DeltaContainer::Decode 0x4A3FA0: the encoding byte picks the record form (0) or the tree
**	  form (encode.cpp). The packet entry 0x7364C0 calls it on the root.
**	* DeltaVisitorClass::Visit_Children 0x4B0860 (another object, unattributed).
**	The same object also has DeltaItem's inline virtuals 0x4A3C50-0x4A3CB0 and DeltaContainer's
**	vtable 0xAEABE4 and deleting destructor 0x4A3CD0 (emitted here first: compiler-generated).
**	* UnknownSendRootClass::Initialize 0x4A40B0: the always-true condition comes through one inline
**	  layer (Create_Always_True_Condition), so its PolicyConditionClass constructor 0x4A4520 stays out of line as in the
**	  client (and with it the class's deleting destructor 0x4A4540); the rule's name is a named local
**	  (the client builds it before pushing Add_Rule's other arguments).
**
**	Not rebuilt:
**	* (0x4A3990-0x4A3B10, the Matrix3D and __int64 conversions, are strconv_lib.cpp's, which
**	  ends there: this object starts at the clock 0x4A3B40.)
**	* 0x4A3D50, the root's encode (the update collector 0x4A8AF0 / 0x4A8B40, RecordTableClass or
**	  DeltaListSetClass, whichever is smaller: Get_Total_Size < 4 * (ids) + 12 gives the tree form),
**	  needs the collector (encode.cpp's 0x4A8990-0x4A8FC0, not rebuilt).
**	* A second root class, vtable 0xAEAC40, size 0xAC: constructor 0x4A3FF0 (name at 0xB72FFC),
**	  its Unknown_48 0x4A40B0 (makes the collector +0xA0, a policy object +0xA4 and the change
**	  table +0xA8, 0x4AB910), destructor 0x4A4590, 0x4A4660 (the encode driver), and the ref-counted
**	  helpers 0x4A42D0-0x4A4780 (vtables 0xAEAC9C-0xAEACD4).
**	* The clock is defined before the includes (PS, run 2026-11-18): permstr.h's PermStringInit static (0x4A3B80,
**	  atexit 0x4A3BB0; CRT entry 49, the object's only one) follows the clock 0x4A3B40 in the client, so the header
**	  that brings it (auxdata.h through delta.h and name.h) comes after it.
*/
