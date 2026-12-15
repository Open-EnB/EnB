// Earth & Beyond client (reconstruction): app\client\html\tagset.h. Notes in tagset.cpp.
#ifndef TAGSET_H  // NAME 2 d24 [tagset.h]: TagSet's (thunk probable), the last of client\html in retail's object order, after htmlview (D289); was unknown_htmlattrib
#define TAGSET_H

#include "..\..\..\libs\wwonline\wlib\wstypes.h"
#include "..\..\..\libs\wwonline\wlib\wstring.h"
#include "..\..\..\libs\wwonline\wlib\arraylist.h"
#include "..\..\..\libs\wwonline\wlib\dictionary.h"

// A Dictionary of value stacks: each key keeps an ArrayList<Wstring> whose last entry is its current
// value. 0x38 bytes (the Dictionary alone); htmlview's view keeps two (+0x28, +0x60).
class TagSet  // NAME 5 thunk probable; was HtmlAttributeClass: 4 of 9 slots land, chance 7.4e-5 (FS 2026-12-04)
{
public:
	TagSet(void);  // 0x779260  // NAME 5 thunk probable
	~TagSet(void);  // 0x779320  // NAME 5 thunk probable

	void Add_All(TagSet &other);  // 0x779520  // NAME 2 builder [other 2]: every key of other, added here (no result, not an operator=)
	void Set(char *key, char *value, int length = -1);  // 0x779860  // NAME 2: the key's stack becomes value alone
	char *Get(char *key);  // 0x779B70  // NAME 2: the top of the key's stack, or NULL
	void Push(char *key, char *value, int length = -1);  // 0x779CA0  // NAME 2: value added on top of the key's stack
	bit8 Pop(char *key, char *value = NULL, int length = -1);  // 0x779F90  // NAME 2: removes the top (or the topmost equal to value)
	bool Remove(char *key);  // 0x77A300  // NAME 3 agree qwen+sonnet: the key and its whole stack
	void Clear(void);  // 0x77A5B0  // NAME 3 agree qwen+sonnet: Dictionary::clear

private:
	typedef ArrayList<Wstring> ValueList;	// NAME 2 builder: the stack of values for each tag
	Dictionary<Wstring, ValueList> Attributes;  // +0x00  // NAME 3 agree qwen+sonnet; was Values: the stacks by key
};

char *Get_Mime_Type(char *filename);  // 0x7791F0  // NAME 3 agree qwen+sonnet: 'image/gif' for a .gif, else 'text/html'

#endif
