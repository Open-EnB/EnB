#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UNKNOWN_45A090_H
#define UNKNOWN_45A090_H

#include "rs_track.h"

// The 'link' render state (vtable 0xAE7ED4, 0x2C bytes; rs.ini TYPE 'link'): it owns no data of its own;
// Unknown_08 re-points it at another state (the chain's LinkID) and carries its own enabled state over
// to that state, Peek_Render_Object answers with the linked state's model.
class RenderStateLinkClass : public RenderStateClass	// NAME 3 agree qwen+sonnet; was Unknown45A090Class: neutral (D10)
{
public:
	RenderStateLinkClass(const RenderStateListClass *list, int id, int link_id, unsigned int flags);	// 0x45A090	// NAME 5 thunk probable [list 2, id 1, link_id 1, flags 1]: lands on the order with the const list
	RenderStateLinkClass(const RenderStateListClass *list, const RenderStateLinkClass &source);	// 0x45A100	// NAME 5 thunk probable [list 2, source 1]: lands on the order with the const list
	virtual ~RenderStateLinkClass();									// 0x45A1B0 (deleting 0x45A0D0)
	virtual RenderStateClass *Clone(const RenderStateListClass *list) const;	// +0x04 0x45A130	// NAME 5 thunk confirmed [list 2]; was Unknown_04
	virtual void Set_Link(RenderStateTrackerClass *owner, int link_id);		// +0x08 0x45A1D0 (re-links to link_id)	// NAME 5 thunk probable [owner 2, link_id 2]; was Unknown_08
	virtual void Set_Render_State(RenderStateTrackerClass *owner);					// +0x14 0x45A290	// NAME 5 thunk confirmed [owner 2]; was Unknown_14
	virtual RenderObjClass *Peek_Render_Object() const;				// +0x20 0x45A270 (the linked state's model)  // NAME 5 thunk probable: RenderStateClass's +0x20 slot, overridden (client vtable 0xAE7ED4 +0x20 = 0x45A270)
};

#endif
