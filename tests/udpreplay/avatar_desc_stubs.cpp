// Earth & Beyond client (reconstruction)
// udpreplay: what app\shared\avatar_desc.cpp calls that the harness doesn't compile (AVATAR_DESCRIPTION 97's
// member brings avatar_desc.cpp in: udpreplay.py's CONN). Its key/value side and the defaults loader's
// report are not used by the packets; each stand-in does nothing.
#include <string>
#include "..\..\..\app\shared\kv_encoder_base.h"	// the typed adds (D104)
#include "..\..\..\app\shared\unknown_packetdata.h"

// (0x4BC260, E&B's message reporter for the defaults loader's missing-file message: udpreplay.cpp's,
// since clienttest links the real one from app.lib's message.obj)

// 0x4BE9D0: a name turned into another (kv_util.cpp's run)
std::string Unknown_4BE9D0(const char *name)
{
	return std::string(name);
}

// (the key/value encoder's typed adds are KVEncoderBaseClass::Add_Pointer, a member template in kv_encoder_base.h: no stand-in)
