// Earth & Beyond client (reconstruction): the music types' names and the navigation list, client
// 0x8462A0-0x846A3F. PROVISIONAL file name (D10, with unknown_navlist.h). Notes at the end of the file.
#include "unknown_navlist.h"
#include "..\packets\pk.h"
#include <string.h>

static const char *MusicTypeNames[] = { "", "MusicWander", "MusicPlanet", "MusicCombat", "MusicAmbient" };	// 0xBAF63C (the client's order, AU1 byte audit)  // NAME 3 agree qwen+sonnet: what it holds

bool Music_Type_From_Name(const char *name, int *type)
{
	for (int i = 0; i < 5; i++) {
		if (stricmp(name, MusicTypeNames[i]) == 0) {
			*type = i + 1;
			return(true);
		}
	}
	return(false);
}

char *Music_Type_Name(char *buffer, int len, int type)
{
	strncpy(buffer, MusicTypeNames[type], len);
	return(buffer);
}

NavigationListClass::NavigationListClass() :
	CurrentIndex(0)
{
}

NavigationListClass::NavigationListClass(const NavigationListClass &src) :
	List(src.List),
	CurrentIndex(src.CurrentIndex)
{
}

NavigationListClass::NavigationListClass(PacketClass *raw) :
	CurrentIndex(0)
{
	unsigned short count;
	raw->Get_Data(&count, sizeof(count));
	for (int i = 0; i < count; i++) {
		int id;  // NAME 2 builder
		raw->Get_Data(&id, sizeof(id));
		List.push_back(id);
	}
}

NavigationListClass::~NavigationListClass()
{
}

void NavigationListClass::Encode(PacketClass *raw)  // NAME 5 thunk probable [raw 1]
{
	int count = List.size();
	raw->Add_Data(&count, sizeof(short));
	for (std::vector<int>::iterator it = List.begin(); it != List.end(); ++it) {  // NAME 2 builder
		int id = *it;  // NAME 2 builder
		raw->Add_Data(&id, sizeof(id));
	}
}

int NavigationListClass::Get_Data_Size()
{
	return(List.size() * sizeof(int) + sizeof(short));
}

int NavigationListClass::Get_Current()
{
	if ((unsigned int)CurrentIndex >= List.size()) {
		return(-1);
	}
	return(List[CurrentIndex]);
}

bool NavigationListClass::Is_Last()
{
	return(CurrentIndex == (int)List.size() - 1);
}

void NavigationListClass::Clear()
{
	List.clear();
	CurrentIndex = 0;
}

bool NavigationListClass::Set_Current(unsigned int index)
{
	if (index >= List.size()) {
		CurrentIndex = -1;
		return(false);
	}
	CurrentIndex = index;
	return(true);
}

bool NavigationListClass::Next()
{
	if (CurrentIndex >= 0) {
		unsigned int next = CurrentIndex + 1;
		if (next >= List.size()) {
			CurrentIndex = -1;
		} else {
			CurrentIndex = next;
			return(true);
		}
	}
	return(false);
}

bool NavigationListClass::Contains(int id, bool from_current)  // NAME 2 builder [id 2, from_current 2]
{
	std::vector<int>::iterator it = List.begin();  // NAME 2 builder
	if (from_current) {
		if ((unsigned int)CurrentIndex >= List.size()) {
			return(false);
		}
		it = List.begin() + CurrentIndex;
	}
	for (; it != List.end(); ++it) {
		if (*it == id) {
			return(true);
		}
	}
	return(false);
}

int NavigationListClass::Get(int index)  // NAME 2 builder [index 2]
{
	if (index < 0) {
		index += List.size();
		if (index < 0) {
			return(0);
		}
	} else if (index >= (int)List.size()) {
		return(0);
	}
	return(List[index]);
}


/*
**	Reconstruction notes (unknown_navlist.cpp)
**
**	* Client 0x8462A0-0x846A3F: manufacturing_defs.cpp's object ends at 0x846270 (the guarded static
**	  every <string> includer has, 0xC416FC, atexit 0x42B320), this one at 0x846A20. No assert or
**	  __FILE__ names it: the file name is provisional (D10).
**	* The music types' table 0xBAF63C ("", MusicAmbient, MusicCombat, MusicPlanet, MusicWander) and its
**	  two lookups have no caller in the client.
**	* NavigationListClass: +0x04 a std::vector<int> (its allocator byte at +0x04 is copied
**	  from an uninitialised temporary, as VC6's vector constructor does), +0x14 the cursor. WARP 155
**	  (pkwarpindex.cpp) sends one: a 2-byte count, then 4 bytes per id.
*/
