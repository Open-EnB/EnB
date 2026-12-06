// Earth & Beyond client (reconstruction)
// The send side the client has no code for: the policy and the encode of a root the CREATE factory
// 0x6F6000 makes (AuxDataClass has no policy and no change table of its own; UnknownSendRootClass, the
// Player root's base, has both). Shared by tests/auxreplay and tests/auxspawn.
#ifndef AUX_ENCODER_H
#define AUX_ENCODER_H

#include "auxdata.h"
#include "encode.h"
#include "policy.h"
#include "unknown_changes.h"
#include "linearbu.h"

// Every field INCLUDE, always, but never a whole root: the captures never update a whole factory root, so
// the fields below it get a rule of their own (value 1, which the harness clock always passes); the compile
// then gives the root DESCEND.
class HarnessIncludeFieldsClass : public PolicyConditionalSetClass
{
public:
	HarnessIncludeFieldsClass() : PolicyConditionalSetClass(Create_NEW((PolicyConditionClass *)new AlwaysTrueConditionClass))
	{
		Add_Rule(AuxDataName("*.*"), INCLUDE, 1);
		Add_Rule(AuxDataName("*"), INCLUDE, -1);
	}
};

// UnknownSendRootClass::Encode_Changes (0x4A4660) for a root with its policy and change table
inline LinearBuffer *Encode_Changes(AuxDataClass *root, PolicyClass *policy, DeltaChangeTableClass *changes, unsigned int time)
{
	changes->Time = time;
	if (changes->Root->Dirty || changes->Delta->ChangeState != changes->Root->Stamp) {
		changes->Scan();
	}
	if (changes->Entries[root->Unknown7C].Changed > 0) {
		return root->Encode(policy, changes);
	}
	return 0;
}

#endif
