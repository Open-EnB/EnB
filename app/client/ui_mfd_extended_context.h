// Earth & Beyond client (reconstruction): app\client\ui_mfd_extended_context.h (the client's __FILE__ 0xB82458): the
// multi-function display's extended context, the ref-counted panel a monitored object adds to the display.
#ifndef UI_MFD_EXTENDED_CONTEXT_H
#define UI_MFD_EXTENDED_CONTEXT_H

#include "ui_mfd_extended_context_base.h"	// UIMFDExtendedContextClass (refcount.h, ref_ptr.h)

#include "..\shared\g_assert.h"
#include "..\shared\kv_encoder.h"	// delta.h, and <string>: the client's object ends with <string>'s initialiser (0x5BF6B0); which header gave it is not known

class MFDInterface;
class ClientObjectClass;

// UIMFDExtendedContextClass, the panel every extended context derives from, is in ui_mfd_extended_context_base.h:
// ui_mfd_extended_context_strings.cpp derives from it without this header (its client object has no _PermStringInit,
// so it never saw kv_encoder.h's delta.h / name.h / permstr.h, which the Watch below needs for DeltaContainer).













// The Watch is a template over the panel it makes: the harvestable object emits its members 0x5C0B70-0x5C0F10 among the instances behind its last function

// The panel kept while an object's 'HarvestableResources' has no contents yet (0x20 bytes, vtable 0xAF395C): it makes the
// real panel, ExtendedContext, once the field is set and drops it when it empties
template <class CONTEXT> class UIMFDExtendedContextWatchClass : public UIMFDExtendedContextClass	// NAME 3 agree qwen+sonnet: neutral (D10)
{
public:
	UIMFDExtendedContextWatchClass(const DeltaContainer *field, ClientObjectClass *self, ClientObjectClass *co, MFDInterface *owner) :	// NAME 2 builder [field 2, self 2, co 2, owner 2]
		UIMFDExtendedContextClass(owner),
		Self(self),
		CO(co),
		Field(field),
		ExtendedContext(NULL),
		Shown(false)
	{
	}


	// 0x5C0B70














	static RefCountPtr<UIMFDExtendedContextWatchClass<CONTEXT> > Create(const DeltaContainer *field, ClientObjectClass *self, ClientObjectClass *co, MFDInterface *owner)  // NAME 2 builder [Create, field 2, self 2, co 2, owner 2]: as declared
	{
		FAIL_IF(0 == co) {
			return(NULL);
		}
		return(Create_NEW(new UIMFDExtendedContextWatchClass<CONTEXT>(field, self, co, owner)));
	}

	virtual void Unknown_08()  // NAME 1 neutral [Unknown_08]: the base's slot
	{
		Update_Context();
		Shown = true;
		if (ExtendedContext != NULL) {
			ExtendedContext->Unknown_08();
		}
	}

	virtual void Unknown_0C()  // NAME 1 neutral [Unknown_0C]: the base's slot
	{
		Update_Context();
		Shown = false;
		if (ExtendedContext != NULL) {
			ExtendedContext->Unknown_0C();
		}
	}

	virtual void Unknown_10()  // NAME 1 neutral [Unknown_10]: the base's slot
	{
		Update_Context();
		if (ExtendedContext != NULL) {
			ExtendedContext->Unknown_10();
		}
	}











	void Update_Context()  // NAME 2 builder [Update_Context, owner]: what it does
	{
		if (Field->Is_Valid()) {
			if (ExtendedContext == NULL) {
				MFDInterface *owner = Owner; ExtendedContext = CONTEXT::Create(Self, CO, owner);  // NAME 2 builder [owner]







				G_ASSERT(ExtendedContext);
				if (Shown && ExtendedContext != NULL) {
					ExtendedContext->Unknown_08();
				}
			}
		} else if (ExtendedContext != NULL) {
			if (Shown) {
				ExtendedContext->Unknown_0C();
			}
			ExtendedContext = NULL;
		}
	}

	ClientObjectClass *Self;							// +0x0C  // NAME 1 [Self]: neutral (D10)
	ClientObjectClass *CO;								// +0x10  // NAME 2 [CO]: what it holds
	const DeltaContainer *Field;							// +0x14  // NAME 2 [Field]: what it holds
	RefCountPtr<UIMFDExtendedContextClass> ExtendedContext;	// +0x18  // NAME 5 [ExtendedContext]: the client's assert
	bool Shown;											// +0x1C  // NAME 2 [Shown]: what it holds
};

#endif
