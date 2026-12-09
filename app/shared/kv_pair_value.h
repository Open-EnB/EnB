#ifndef __KV_PAIR_VALUE_H  // NAME 2 builder [kv_pair_value.h]: inferred private conversion-header name
#define __KV_PAIR_VALUE_H

#include "kv_pair.h"
extern char Pair_Value_Buffer[0x1000];  // NAME 2 builder: the shared conversion buffer (0xBE3B60, opens kv_list.obj's .bss run before its PermStringInit 0xBE4B60); was Pair_Value_String's static buf
inline char *Pair_Value_String(const KVPairClass *pair)  // NAME 2: describes the shared conversion
{
	return pair->Get_Value(Pair_Value_Buffer, sizeof(Pair_Value_Buffer));
}


#endif
