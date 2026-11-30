// Earth & Beyond client (reconstruction): the render state list table, 0x763E00-0x764480 (PROVISIONAL file, D137)
#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UNKNOWN_763E00_H
#define UNKNOWN_763E00_H

#include "vector.h"

class RenderStateListClass;

// The 0x10-byte object at ClientClass +0x18 (constructor 0x763E00, destructor 0x763E30): rs.ini's render state
// lists by RSLID. Its one member is a VectorClass (whose vtable 0xB03EC8 the constructor stores): not derived, as
// ClientClass's destructor 0x726C60 calls 0x763E30 directly before operator delete.
class RSLRegistryClass	// NAME 2 d24: ClientClass +0x18 holds it, named RSLRegistry by mclient.cpp's G_ASSERT 'RSLRegistry' (l.83); class name by D24 (P-M1b-1)
{
public:
	RSLRegistryClass();								// 0x763E00
	~RSLRegistryClass();								// 0x763E30
	void Unknown_763E70(const char *ini_name);			// 0x763E70: SpaceClientClass::Init passes 'rs.ini'  // NAME 3 agree qwen+sonnet [ini_name]: neutral
	void Shutdown();								// 0x763FF0 (SpaceClientClass::Shutdown, before the delete: deletes every list)  // NAME 5: thunk order probable, binary.md 5.11
	void *Unknown_764030(int rslid);					// 0x764030 (co.cpp's model loader: the render state list of a base asset's RSLID)  // NAME 3 agree qwen+sonnet [rslid]: the INI key it is read from
	RenderStateListClass *Unknown_764060(const char *name);	// 0x764060 (0x5B8330: a one-state 'object' list for name.W3D, added at the end)  // NAME 3 agree qwen+sonnet [name]: neutral

	VectorClass<RenderStateListClass *> Lists;			// +0x00  // NAME 3 agree qwen+sonnet: neutral (D10)
};

#endif
