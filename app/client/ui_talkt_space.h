// Earth & Beyond client (reconstruction): app\client\ui_talkt_space.cpp's talk tree in space (0x184 bytes, table
// 0xAF8CA0 / 0xAF8C94 / 0xAF8C88): TalkTreeInterface with an avatar picture-in-picture; SpaceClientClass's +0x129C.
#ifndef UI_TALKT_SPACE_H
#define UI_TALKT_SPACE_H

#include "sclient.h"
#include "ui_talkt.h"
class AvatarPIPClass;

class SpaceTalkTreeInterface : public TalkTreeInterface  // NAME 5 thunk confirmed
{
public:
	SpaceTalkTreeInterface(SpaceClientClass *client);				// 0x64F310
	~SpaceTalkTreeInterface();							// 0x64F390 (slot 0x64F360)
	virtual void One_Time();							// +0x54 0x64F430  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Deactivate();							// +0x5C 0x64F4F0	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// +0x60 0x64F600  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual void Process_Packet(TalkTreePacketClass *packet);	// +0x90 0x64F520  // NAME 5 thunk [packet 3 agree]: the base's / thunk order probable, binary.md 5.11

	private: void Update_Avatar(); public:								// 0x64F630 (0x64F600, while Active)	// NAME 5 thunk probable; was Unknown_64F630

	AvatarPIPClass *AvatarPIP;							// +0x180  // NAME 3 agree qwen+sonnet: the FAIL_IF's 'AvatarPIP' (0x64F430, l.102)
};

#endif
