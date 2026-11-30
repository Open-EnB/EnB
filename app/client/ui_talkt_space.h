// Earth & Beyond client (reconstruction): app\client\ui_talkt_space.cpp's talk tree in space (0x184 bytes, table
// 0xAF8CA0 / 0xAF8C94 / 0xAF8C88): TalkTreeInterface with an avatar picture-in-picture; SpaceClientClass's +0x129C.
#ifndef UI_TALKT_SPACE_H
#define UI_TALKT_SPACE_H

#include "sclient.h"

class AvatarPipClass;

class SpaceTalkTreeInterface : public TalkTreeInterface  // NAME 5: thunk order A, binary.md 5.11
{
public:
	SpaceTalkTreeInterface(SpaceClientClass *client);				// 0x64F310
	~SpaceTalkTreeInterface();							// 0x64F390 (slot 0x64F360)
	virtual void Unknown_54();							// +0x54 0x64F430
	virtual void Deactivate();							// +0x5C 0x64F4F0	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Unknown_60();							// +0x60 0x64F600
	virtual void Process_Packet(TalkTreePacketClass *packet);	// +0x90 0x64F520  // NAME 5 thunk [packet 3 agree]: the base's / thunk order probable, binary.md 5.11

	void Update_Avatar();								// 0x64F630 (0x64F600, while Active)	// NAME 5 thunk probable; was Unknown_64F630

	AvatarPipClass *AvatarPIP;							// +0x180  // NAME 3 agree qwen+sonnet: the FAIL_IF's 'AvatarPIP' (0x64F430, l.102)
};

#endif
