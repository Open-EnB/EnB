// Earth & Beyond client (reconstruction), debug lines sent to the chat panel.
// PLACEMENT: provisional (D137): the client gives no header name.
#ifndef CHAT_DEBUG_H  // NAME 2 builder [chat_debug.h]: debug text on chat channel 23
#define CHAT_DEBUG_H

#include "sclient.h"

// The key handler and the chat list send type 23, the text and zero to 0x74D990.
// The shared helper is inferred from VC6's inline budgets. No name or standalone
// copy is known. Direct calls change the string assignments in 0x7436A0 and the
// vector copies in 0x73CC90 when both radio windows use the checked panel.
// The /chat help and Handle_Command keep direct calls to preserve their string operations.
inline void Print_Debug(SpaceClientClass *client, char *text)  // NAME 2 builder [client 2, text 2]: the unformatted debug lines
{
	client->Unknown_74D990(CHAT_TYPE_DEBUG, text, 0);
}

#endif
