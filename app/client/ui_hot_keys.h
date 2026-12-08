// Earth & Beyond client (reconstruction): app\client\ui_hot_keys.h, the space client's hot keys window (the client's
// ui_hot_keys.cpp per its FAIL_IFs, 'e:\build\beta\G\app\Client\ui_hot_keys.cpp' at 0xB80268; this header's name is
// provisional, NAME 1, D137). Laid out from the constructor 0x59C6F0 and the tables (O15, 2026-11-13).
#ifndef UI_HOT_KEYS_H  // NAME 1 [ui_hot_keys.h]: provisional header name for ui_hot_keys.cpp
#define UI_HOT_KEYS_H

#include "intrface.h"

class SpaceClientClass;
class ControlKeysManager;

// The hot keys (0x84 bytes, tables 0xAF20D0 / 0xAF20C4 / 0xAF20B8; SpaceClientClass::Init news it): an interface window with no
// members of its own whose keys 0..17 ('Autofollow' .. 'Target Self') move, fire and target in the main view
class HotKeysInterface : public InterfaceMemberClass  // NAME 5 thunk confirmed; was HotKeysInterfaceClass: 7 of 8 slots land, chance 1.6e-17 (FS 2026-12-04)
{
public:
	HotKeysInterface(SpaceClientClass *client);					// 0x59C6F0  // NAME 5 thunk confirmed [client 2]
	virtual ~HotKeysInterface();							// 0x59C760 (deleting 0x59C730)  // NAME 5 thunk confirmed
	virtual bool Process_Input(int key);					// +0x68 0x59DB10 (FAIL_IFs '!Client' l.106, '!sclient' l.108, '!targeting' l.111)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Install_Control_Keys(ControlKeysManager *manager);	// +0x70 0x59C790 (the 18 keys added)  // NAME 3 agree qwen+sonnet [manager 3 agree]; was Unknown_70: InterfaceMemberClass's
	virtual void Remove_Control_Keys(ControlKeysManager *manager);	// +0x74 0x59D180 (the 18 keys removed)	// NAME 5 thunk confirmed [manager 3 agree]; was Set_Control_Keys: override of the slot the rows name (0x405862, 0x40816B, 0x40B0F5); override of the NAME 5 virtual
};

#endif
