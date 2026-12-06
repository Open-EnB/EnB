// Earth & Beyond client (reconstruction)
/*
**	PROVISIONAL file name (no assert or __FILE__ names it): the two interfaces the login's data
**	objects implement (docs/kernel-map-step9.md 5), moved here from tsk_login.h (D90 9b):
**	the wire interface 0xAEB9EC (now pk.h's Unknown_PacketDataClass itself, included) and
**	the key/value visitor interface 0xAEADC8 (delta.h's DeltaInterfaceClass has the same table),
**	the KV encoder's typed adds are kv_encoder_base.h's (D104).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UNKNOWN_PACKETDATA_H  // NAME 1 [unknown_packetdata.h]: neutral file name (D10)
#define UNKNOWN_PACKETDATA_H

// The key/value headers (kv_encoder.h reaches permstr.h) are included by the .cpp files that define pairs
// (avatar_desc.cpp, shipcust_desc.cpp, unknown_login_data.cpp), not here: kerneltest's stand-ins and
// tsk_login.cpp include this header, and the KV headers pulled app.lib objects into kerneltest. The long /
// __int64 converters the character slot's pairs call are strconv_lib.h's.

// The wire interface 0xAEB9EC (three pure slots) is pk.h's Unknown_PacketDataClass (P-T5-2)
#include "..\packets\packet_data.h"

class Vector3;

// The KV encoder's typed adds and the visitor's slots are kv_encoder_base.h's KVEncoderBaseClass and
// delta.h's KVEncoderClass (D104; LoginKVVisitorClass until 2026-10-28)

// The one-slot interface vtable 0xAEADC8 is delta.h's DeltaInterfaceClass (P-T5-2)
#include "auxdata\unknown_aeadc8.h"

#endif
