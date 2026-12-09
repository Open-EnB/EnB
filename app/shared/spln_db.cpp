// Earth & Beyond client (reconstruction): app\shared\spln_db.cpp. Notes at the end of the file.
#define LISTNODE_GENERICNODE_LATE	// listnode.h declares GenericNode(); its body follows the users (0x48A060)
#include "curve.h"
#include "hermitespline.h"
#include "catmullromspline.h"
#include "spln_db.h"
#include "chunkio.h"
#include "ffactory.h"
#include "crc.h"
#include "wwfile.h"
#include <windows.h>
#include <string.h>
#include <time.h>
#include "g_assert.h"
#include "spline.h"
// NAME 2: chunk 0x800 (version 0x100, entry count, 0, 0), read by Load_Header (0xBE34A8)
struct SplineFileHeaderStruct	// NAME 3 agree qwen+sonnet
{
	unsigned int	Version;
	unsigned int	Count;
	unsigned int	Reserved[2];
};

static SplineFileHeaderStruct _Header;
// NAME 2: an inline copy for the entry's strings (its inlining leaves VectorClass's constructor out of line, as the client's 0x489050)
static inline void Copy_String(char *&copy, const char *string)	// NAME 3 agree qwen+sonnet
{
	copy = new char[strlen(string) + 1];
	strcpy(copy, string);
}

// NAME 2: the 0x24 bytes before an entry's name (chunks 0x810 / 0x811)
struct SplineEntryHeaderStruct	// NAME 3 agree qwen+sonnet
{
	int						Type;
	unsigned int			NameLength;
	bool						Flag;
	SplineParamsStruct	Params;
	unsigned int			Reserved[2];
};

SplineDatabaseClass::SplineDatabaseClass(const char *database_filename) :
	ShowHidden(false),
	CurrentNode(NULL),
	HasSplines(false),
	MailslotHandle(INVALID_HANDLE_VALUE)
{
	if (database_filename != NULL) {
		Filename = new char[strlen(database_filename) + 1];
		strcpy(Filename, database_filename);
	} else {
		Filename = NULL;
	}
	KeyNames.Add(NULL);
}


SplineDatabaseClass::~SplineDatabaseClass(void)
{
	if (MailslotHandle != INVALID_HANDLE_VALUE) {
		CloseHandle(MailslotHandle);
	}
	if (Filename != NULL) {
		delete [] Filename;
	}
	Clear_Entries();
	Free_Key_Names();
}

bool SplineDatabaseClass::Open_Database(const char *database_filename)  // NAME 5 thunk probable [database_filename 2]
{
	clock();
	if (Filename != NULL) {
		delete [] Filename;
	}
	Filename = new char[strlen(database_filename) + 1];
	strcpy(Filename, database_filename);
	file_auto_ptr file(_TheFileFactory, Filename);
	if (!file->Open(FileClass::READ)) {
		return false;
	}
	Clear_Entries();
	Free_Key_Names();
	ChunkLoadClass cload(file);
	if (!Load_Chunks(cload)) {
		return false;
	}
	if (!Resolve()) {
		return false;
	}
	clock();
	return true;
}

// NOT EXACT: inline-budget (Save_Chunks inlined as the client, but GenericList::First_Valid called out of line in its entries loop)
// @0x484D00 DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.
bool SplineDatabaseClass::Save(const char *database_filename)
{
	if (!HasSplines) {
		return false;
	}
	if (Filename == NULL) {
		if (database_filename == NULL) {
			return false;
		}
		Filename = new char[strlen(database_filename) + 1];
		strcpy(Filename, database_filename);
	} else if (database_filename != NULL && stricmp(Filename, database_filename) != 0) {
		delete [] Filename;
		Filename = new char[strlen(database_filename) + 1];
		strcpy(Filename, database_filename);
	}
	file_auto_ptr file(_TheFileFactory, Filename);
	if (!file->Open(FileClass::WRITE)) {
		return false;
	}
	ChunkSaveClass csave(file);
	if (!Save_Chunks(csave)) {
		return false;
	}
	file->Close();
	return true;
}






















































































































































































































































void SplineDatabaseClass::Print(FileClass *file, unsigned int depth, const char *SplineName)
{
	G_ASSERT(SplineName);
	SplineEntryClass *entry = Find(SplineName);
	if (entry == NULL) {
		file->Printf_Indented(depth, "%s <not present>\n", SplineName);
	} else {
		file->Printf_Indented(depth, "%s %s\n", entry->Name, entry->Description);
	}
}


















bool SplineDatabaseClass::Get_Type(const char *spline_name, int *type)
{
	G_ASSERT(spline_name);
	SplineEntryClass *entry = Find(spline_name);
	if (entry == NULL) {
		return false;
	}
	*type = entry->Type;
	return true;
}
















bool SplineDatabaseClass::Get_Blend_Names(const char *spline_name, char **alpha_clr, char **beta_clr)
{
	G_ASSERT(spline_name);
	SplineEntryClass *entry = Find(spline_name);
	if (entry == NULL) {
		return false;
	}
	if (entry->Alpha != NULL) {
		*alpha_clr = entry->Alpha->Name;
	} else {
		SplineEntryClass *alpha = Find(entry->AlphaKey);
		if (alpha != NULL) {
			*alpha_clr = alpha->Name;
			entry->Alpha = alpha;
		} else {
			*alpha_clr = NULL;
		}
	}
	if (entry->Beta != NULL) {
		*beta_clr = entry->Beta->Name;
		return true;
	}
	SplineEntryClass *beta = Find(entry->BetaKey);
	if (beta != NULL) {
		*beta_clr = beta->Name;
		entry->Beta = beta;
		return true;
	}
	*beta_clr = NULL;
	return true;
}





















bool SplineDatabaseClass::Get_Curve(const char *spline_name, Curve1DClass **curve)
{
	G_ASSERT(spline_name);
	SplineEntryClass *entry = Find(spline_name);
	if (entry == NULL) {
		return false;
	}
	*curve = entry->Curve;
	return true;
}

// NOT EXACT 0x485440: inline-budget (the client calls HashListClass::Find out of line for _G only)
bool SplineDatabaseClass::Get_Color_Curves(const char *base_name, Curve1DClass **r, Curve1DClass **g, Curve1DClass **b)
{
	char *name = new char[strlen(base_name) + 3];
	if (name == NULL) {
		return false;
	}
	strcpy(name, base_name);
	strcat(name, "_R");
	char *suffix = &name[strlen(name) - 1];
	SplineEntryClass *entry = Find(name);
	if (entry != NULL) {
		*r = entry->Curve;
		*suffix = 'G';
		entry = Find(name);
		if (entry != NULL) {
			*g = entry->Curve;
			*suffix = 'B';
			entry = Find(name);
			if (entry != NULL) {
				*b = entry->Curve;
				delete [] name;
				return true;
			}
		}
	}
	delete [] name;
	return false;
}























































bool SplineDatabaseClass::Evaluate_Curve(const char *spline_name, LerpClass &values, int resolution)  // NAME 2 builder [spline_name 2, values 2, resolution 2]
{
	float value;
	SplineEntryClass *entry = Find(spline_name);
	if (entry == NULL) {
		return false;
	}
	if (entry->Curve == NULL) {
		return false;
	}
	G_ASSERT(resolution >= 0);
	values.Resize(resolution, 0);
	float t = 0.0f;
	float step = 1.0f / (float)resolution;
	for (int i = 0; i < resolution; i++) {
		entry->Curve->Evaluate(t, &value);
		values.Set(i, value);
		t += step;
	}
	return true;
}























bool SplineDatabaseClass::Evaluate_Color(const char *base_name, SplineColorArrayClass &colors, int resolution)
{
	Curve1DClass *r;
	Curve1DClass *g;
	Curve1DClass *b;
	if (!Get_Color_Curves(base_name, &r, &g, &b)) {
		return false;
	}
	G_ASSERT(resolution >= 0);
	colors.Red.Resize(resolution, 0);
	colors.Green.Resize(resolution, 0);
	colors.Blue.Resize(resolution, 0);
	float t = 0.0f;
	float step = 1.0f / (float)resolution;
	for (int i = 0; i < resolution; i++) {
		Vector3 color;
		r->Evaluate(t, &color.X);
		g->Evaluate(t, &color.Y);
		b->Evaluate(t, &color.Z);
		colors.Set(i, color);
		t += step;
	}
	return true;
}





















bool SplineDatabaseClass::Create_Linear(const char *spline_name, const char *description, Curve1DClass **curve, bool hidden)
{
	G_ASSERT(spline_name);
	if (strlen(spline_name) >= 0x80) {
		return false;
	}
	if (description != NULL && strlen(description) >= 0x80) {
		return false;
	}
	SplineEntryClass *entry = new SplineEntryClass(TYPE_LINEAR, spline_name, description, hidden, NULL, NULL);
	if (entry == NULL) {
		return false;
	}
	if (entry->Curve == NULL) {
		return false;
	}
	if (Entries.Add(entry, Get_Key(entry->Name)) == NULL) {
		delete entry;
		return false;
	}
	HasSplines = true;
	*curve = entry->Curve;
	return true;
}


























// @0x485C10 (the new HashNodeClass keeps its EH state: GenericNode's constructor is defined at the end of the file)
bool SplineDatabaseClass::Create_Hermite(const char *spline_name, const char *description, Curve1DClass **curve, bool hidden)
{
	G_ASSERT(spline_name);
	if (strlen(spline_name) >= 0x80) {
		return false;
	}
	if (description != NULL && strlen(description) >= 0x80) {
		return false;
	}
	SplineEntryClass *entry = new SplineEntryClass(TYPE_HERMITE, spline_name, description, hidden, NULL, NULL);
	if (entry == NULL) {
		return false;
	}
	if (entry->Curve == NULL) {
		return false;
	}
	if (Entries.Add(entry, Get_Key(entry->Name)) == NULL) {
		delete entry;
		return false;
	}
	HasSplines = true;
	*curve = entry->Curve;
	return true;
}













































bool SplineDatabaseClass::Create_Linear_Color(const char *base_name, const char *description, Curve1DClass **r, Curve1DClass **g, Curve1DClass **b)
{
	G_ASSERT(base_name);
	char *name = new char[strlen(base_name) + 3];
	if (name == NULL) {
		return false;
	}
	strcpy(name, base_name);
	strcat(name, "_R");
	char *suffix = &name[strlen(name) - 1];
	if (!Create_Linear(name, NULL, r, true)) {
		return false;
	}
	unsigned int red_key = Get_Key(name);
	*suffix = 'G';
	if (!Create_Linear(name, NULL, g, true)) {
		return false;
	}
	unsigned int green_key = Get_Key(name);
	*suffix = 'B';
	if (!Create_Linear(name, NULL, b, true)) {
		return false;
	}
	unsigned int blue_key = Get_Key(name);
	if (!Create_Color(base_name, description, red_key, green_key, blue_key)) {
		return false;
	}
	delete [] name;
	return true;
}




















bool SplineDatabaseClass::Create_Hermite_Color(const char *base_name, const char *description, Curve1DClass **r, Curve1DClass **g, Curve1DClass **b)
{
	G_ASSERT(base_name);
	char *name = new char[strlen(base_name) + 3];
	if (name == NULL) {
		return false;
	}
	strcpy(name, base_name);
	strcat(name, "_R");
	char *suffix = &name[strlen(name) - 1];
	if (!Create_Hermite(name, NULL, r, true)) {
		return false;
	}
	unsigned int red_key = Get_Key(name);
	*suffix = 'G';
	if (!Create_Hermite(name, NULL, g, true)) {
		return false;
	}
	unsigned int green_key = Get_Key(name);
	*suffix = 'B';
	if (!Create_Hermite(name, NULL, b, true)) {
		return false;
	}
	unsigned int blue_key = Get_Key(name);
	if (!Create_Color(base_name, description, red_key, green_key, blue_key)) {
		return false;
	}
	delete [] name;
	return true;
}

































// 0x486200: one dead KeyNames.Count() read right after the inlined Entries.Add site (D272) puts its nested Add(node) out of line, as the client calls it
bool SplineDatabaseClass::Create_Blend(const char *spline_name, const char *description, const char *alpha_clr, const char *beta_clr, Curve1DClass **curve)
{
	G_ASSERT(spline_name); G_ASSERT(alpha_clr); G_ASSERT(beta_clr);
	if (strlen(spline_name) >= 0x80) {
		return false;
	}
	if (description != NULL && strlen(spline_name) >= 0x80) {
		return false;
	}
	SplineEntryClass *entry = new SplineEntryClass(TYPE_BLEND, spline_name, description, false, alpha_clr, beta_clr);
	if (entry == NULL) {
		return false;
	}
	if (entry->Curve == NULL) {
		return false;
	}
	entry->Alpha = Find(alpha_clr);
	entry->Beta = Find(beta_clr);
	if (Entries.Add(entry, Get_Key(entry->Name)) == NULL) { KeyNames.Count();
		delete entry;
		return false;
	}
	HasSplines = true;
	*curve = entry->Curve;
	return true;
}











































bool SplineDatabaseClass::Delete_Spline(const char *spline_name)  // NAME 5 thunk probable [spline_name 2]
{
	G_ASSERT(spline_name);
	HashNodeClass<SplineEntryClass *> *node = Entries.Find(Get_Key(spline_name));
	if (node == NULL) {
		return false;
	}
	SplineEntryClass *entry = node->Get();
	if (entry->Type == TYPE_COLOR) {
		char name[128];
		strcpy(name, entry->Name);
		strcat(name, "_R");
		char *suffix = &name[strlen(name) - 1];
		Delete_Spline(name);
		*suffix = 'G';
		Delete_Spline(name);
		*suffix = 'B';
		Delete_Spline(name);
	}
	if (entry != NULL) {
		delete entry;
	}
	Entries.Remove(node);
	if (Entries.Num_Records() <= 0) {
		HasSplines = false;
	}
	return true;
}

int SplineDatabaseClass::Add_Key_Name(const char *name)
{
	if (name != NULL && strlen(name) != 0) {
		char *copy = new char[strlen(name) + 1];
		strcpy(copy, name);
		if (KeyNames.Add(copy)) {
			return KeyNames.Count() - 1;
		}
		return -1;
	}
	return 0;
}

int SplineDatabaseClass::Find_Key_Name(const char *name)
{
	if (name != NULL && strlen(name) != 0) {
		for (int i = 1; i < KeyNames.Count(); i++) {
			if (KeyNames[i] != NULL && stricmp(KeyNames[i], name) == 0) {
				return i;
			}
		}
		return -1;
	}
	return 0;
}

bool SplineDatabaseClass::Get_Key_Name(unsigned int index, char **name)
{
	if (index >= (unsigned int)KeyNames.Count()) {
		return false;
	}
	*name = KeyNames[index];
	return true;
}

bool SplineDatabaseClass::Remove_Key_Name(unsigned int index)
{
	if (index >= (unsigned int)KeyNames.Count()) {
		return false;
	}
	delete [] KeyNames[index];
	KeyNames[index] = NULL;
	return true;
}

char *SplineDatabaseClass::Get_First_Name(void)
{
	for (CurrentNode = Entries.First_Valid(); CurrentNode != NULL; CurrentNode = CurrentNode->Next_Valid()) {
		SplineEntryClass *entry = CurrentNode->Get();
		if (entry != NULL && (!entry->Hidden || ShowHidden == true)) {
			return entry->Name;
		}
	}
	return NULL;
}

char *SplineDatabaseClass::Get_Next_Name(void)
{
	if (CurrentNode != NULL) {
		for (CurrentNode = CurrentNode->Next_Valid(); CurrentNode != NULL; CurrentNode = CurrentNode->Next_Valid()) {
			SplineEntryClass *entry = CurrentNode->Get();
			if (entry != NULL && (!entry->Hidden || ShowHidden == true)) {
				return entry->Name;
			}
		}
	}
	return NULL;
}

bool SplineDatabaseClass::Check_Mailslot(void)
{
	if (HasSplines) {
		if (MailslotHandle == INVALID_HANDLE_VALUE) {
			MailslotHandle = CreateMailslotA("\\\\.\\mailslot\\G\\SplineDatabaseUpdate", 4, 0, NULL);
			if (MailslotHandle == INVALID_HANDLE_VALUE) {
				return false;
			}
		}
		DWORD count;
		if (GetMailslotInfo(MailslotHandle, NULL, NULL, &count, NULL)) {
			bool reload = count > 0;
			while (count > 0) {
				char buffer[4];
				DWORD read;
				ReadFile(MailslotHandle, buffer, 4, &read, NULL);
				count--;
			}
			if (reload) {
				return Refresh_Database();
			}
		}
	}
	return false;
}







































































































































SplineEntryClass *SplineDatabaseClass::Find(const char *spline_name, int unused)
{
	G_ASSERT(spline_name != NULL);
	return Find(Get_Key(spline_name), unused);




}

SplineEntryClass *SplineDatabaseClass::Find(unsigned int key, int unused)
{
	HashNodeClass<SplineEntryClass *> *node = Entries.Find(key);
	if (node == NULL) {
		return NULL;
	}
	return node->Get();
}

SplineEntryClass *SplineDatabaseClass::Find(Curve1DClass *curve, int unused)
{
	if (curve != NULL) {
		for (HashNodeClass<SplineEntryClass *> *node = Entries.First_Valid(); node != NULL; node = node->Next_Valid()) {
			SplineEntryClass *entry = node->Get();
			if (entry != NULL && entry->Curve == curve) {
				return entry;
			}
		}
	}
	return NULL;
}

Curve1DClass *SplineDatabaseClass::Get_Curve(unsigned int key)
{
	SplineEntryClass *entry = Find(key);
	if (entry == NULL) {
		return NULL;
	}
	return entry->Curve;
}

void SplineDatabaseClass::Get_Keys(unsigned int count, const char **names, unsigned int *keys)
{
	while (count--) {
		keys[count] = Get_Key(names[count]);
	}
}

void SplineDatabaseClass::Get_Entries(unsigned int count, const unsigned int *keys, SplineEntryClass **entries)
{
	while (count--) {
		entries[count] = Find(keys[count]);
	}
}






















































int SplineDatabaseClass::Get_Size(int count, SplineEntryClass **entry_array)
{
	int size = 2;
	while (count--) {
		G_ASSERT(entry_array[count]);
		size += entry_array[count]->Get_Packed_Size();
	}
	return size;
}













void SplineDatabaseClass::Pack(int count, SplineEntryClass **EntryArray, char *buffer)
{
	*(short *)buffer = (short)count;
	char *p = buffer + 2;
	for (int i = 0; i < count; i++) {
		G_ASSERT(EntryArray[i]);
		p = EntryArray[i]->Pack(p);
	}
}
































// @0x486F60
void SplineDatabaseClass::Unpack(char *buffer)
{ char *cursor = buffer;
	unsigned short count = *(unsigned short *)cursor;
	cursor += 2;
	while (count--) {
		unsigned int key = *(unsigned int *)cursor;
		cursor += 4;
		if (key != 0) {
			SplineEntryClass *existing = Find(key);
			if (existing != NULL) {
				buffer = cursor; existing->Unpack(&buffer); cursor = buffer;
			} else {
				buffer = cursor; SplineEntryClass *entry = new SplineEntryClass(buffer); cursor = buffer;
				HashNodeClass<SplineEntryClass *> *node = Entries.Add(entry, key);

				if (node != NULL) { HasSplines = true; } else {
					G_ASSERT(false);
					if (entry != NULL) {
						delete entry;
					}
				}


			}
		}
	}
}


void SplineDatabaseClass::Clear_Entries(void)
{
	HashNodeClass<SplineEntryClass *> *next = Entries.First_Valid();
	while (next != NULL) {
		HashNodeClass<SplineEntryClass *> *node = next;
		next = node->Next_Valid();



		SplineEntryClass *entry = node->Get();
		if (entry != NULL) {
			delete entry;
		}
		Entries.Remove(node);
	}
	HasSplines = false;
}

void SplineDatabaseClass::Free_Key_Names(void)
{
	for (int i = KeyNames.Count() - 1; i > 0; i--) {
		if (KeyNames[i] != NULL) {
			delete [] KeyNames[i];
			KeyNames.Delete(i);
		}
	}
}

unsigned int SplineDatabaseClass::Get_Key(const char *name)
{
	return CRC::String(name);
}


































































// @0x487400 (as Create_Hermite: GenericNode's constructor defined at the end of the file)
bool SplineDatabaseClass::Create_Color(const char *name, const char *description, unsigned int red_key, unsigned int green_key, unsigned int blue_key)
{
	G_ASSERT(name);
	SplineEntryClass *entry = new SplineEntryClass(TYPE_COLOR, name, description, false, NULL, NULL);
	if (entry == NULL) {
		return false;
	}
	entry->RedKey = red_key;
	entry->GreenKey = green_key;
	entry->BlueKey = blue_key;
	if (Entries.Add(entry, Get_Key(entry->Name)) == NULL) {
		delete entry;
		return false;
	}
	HasSplines = true;
	return true;
}

// NOT EXACT 0x487660: inline-budget (HashListClass::Find out of line at some lookups)
bool SplineDatabaseClass::Resolve(void)
{
	HashNodeClass<SplineEntryClass *> *node = Entries.First_Valid();
	bool ok = true; while (node != NULL) {
		SplineEntryClass *entry = node->Get();
		if (entry->Type == TYPE_COLOR) {
			char name[128];
			strcpy(name, entry->Name);
			strcat(name, "_R");
			char *suffix = &name[strlen(name) - 1];
			SplineEntryClass *component = Find(name);
			if (component == NULL) {
				ok = false;
			} else {
				component->Hidden = true;
			}
			*suffix = 'G';
			component = Find(name);
			if (component == NULL) {
				ok = false;
			} else {
				component->Hidden = true;
			}
			*suffix = 'B';
			component = Find(name);
			if (component != NULL) {
				component->Hidden = true;
			} else {
				ok = false;
			}
		} else if (entry->Type == TYPE_BLEND) {
			HashNodeClass<SplineEntryClass *> *found = Entries.Find(entry->AlphaKey);
			if (found == NULL || found->Get() == NULL) {
				ok = false;
			}
			found = Entries.Find(entry->BetaKey);
			if (found == NULL || found->Get() == NULL) {
				ok = false;
			}
		} node = node->Next_Valid();
	}
	return ok;
}












































































bool SplineDatabaseClass::Refresh_Database(void)
{
	char *&database_filename = Filename;
	G_ASSERT(database_filename);
	clock();
	file_auto_ptr file(_TheFileFactory, database_filename);
	if (!file->Open(FileClass::READ)) {
		return false;
	}
	Free_Key_Names();
	ChunkLoadClass cload(file);
	if (!Load_Chunks(cload)) {
		return false;
	}
	if (!Resolve()) {
		return false;
	}
	clock();
	return true;
}

// the save and load helpers are file statics: no incremental-link thunk in client.exe or VIDTEST.EXE, whose 2002 copy keeps each out of line (0x41F0D0-0x4201F4)
static bool Save_Key_Names(ChunkSaveClass &csave, DynamicVectorClass<char *> &names);	// NAME 2 builder [csave 2, names 2]
static bool Save_Entry(ChunkSaveClass &csave, SplineEntryClass *entry);	// NAME 2 builder [csave 2, entry 2]
static bool Save_Curve(ChunkSaveClass &csave, SplineEntryClass *entry);	// NAME 2 builder [csave 2, entry 2]
static bool Save_Linear(ChunkSaveClass &csave, SplineEntryClass *entry);	// NAME 2 builder [csave 2, entry 2]
static bool Save_Hermite(ChunkSaveClass &csave, SplineEntryClass *entry);	// NAME 2 builder [csave 2, entry 2]
static bool Save_Color(ChunkSaveClass &csave, SplineEntryClass *entry);	// NAME 2 builder [csave 2, entry 2]
static bool Save_Blend(ChunkSaveClass &csave, SplineEntryClass *entry);	// NAME 2 builder [csave 2, entry 2]
static bool Load_Key_Names(ChunkLoadClass &cload, DynamicVectorClass<char *> &names);	// NAME 3 agree qwen+sonnet [cload 2, names 2]
static SplineEntryClass *Load_Entry(ChunkLoadClass &cload);	// NAME 3 agree qwen+sonnet [cload 2]
static bool Load_Curve(ChunkLoadClass &cload, SplineEntryClass *entry);	// NAME 2 builder [cload 2, entry 2]
static bool Load_Linear(ChunkLoadClass &cload, SplineEntryClass *entry);	// NAME 2 builder [cload 2, entry 2]
static bool Load_Hermite(ChunkLoadClass &cload, SplineEntryClass *entry);	// NAME 3 agree qwen+sonnet [cload 2, entry 2]
static bool Load_Color(ChunkLoadClass &cload, SplineEntryClass *entry);	// NAME 2 builder [cload 2, entry 2]
static bool Load_Blend(ChunkLoadClass &cload, SplineEntryClass *entry);	// NAME 2 builder [cload 2, entry 2]
static bool Read_String(ChunkLoadClass &cload, char **string);	// NAME 3 agree qwen+sonnet [cload 2, string 2]
static bool Write_String(ChunkSaveClass &csave, const char *string);	// NAME 2 builder [csave 2, string 2]

// @0x487B20
bool SplineDatabaseClass::Save_Chunks(ChunkSaveClass &csave)
{
	if (!Save_File_Header(csave)) {
		return false;
	}
	if (!Save_Key_Names(csave, KeyNames)) {
		return false;
	}
	HashNodeClass<SplineEntryClass *> *node = Entries.First_Valid();	// NAME 2 builder
	while (node != NULL) {
		SplineEntryClass *entry = node->Get();
		if (entry == NULL || !Save_Entry(csave, entry)) {
			return false;
		}
		node = node->Next_Valid();
	}
	return true;
}

bool SplineDatabaseClass::Save_File_Header(ChunkSaveClass &csave)  // NAME 5 thunk probable [csave 2]
{
	SplineFileHeaderStruct header;
	header.Version = 0x100;
	header.Count = Entries.Num_Records();
	header.Reserved[0] = header.Reserved[1] = 0;
	if (!csave.Begin_Chunk(0x800)) {
		return false;
	}
	if (csave.Write(&header, sizeof(header)) < sizeof(header)) {
		return false;
	}
	if (csave.End_Chunk()) {
		return true;
	}
	return false;
}

static bool Save_Key_Names(ChunkSaveClass &csave, DynamicVectorClass<char *> &names)	// NAME 2 builder [csave 2, names 2]
{
	if (!csave.Begin_Chunk(0x808)) {
		return false;
	}
	unsigned int count = names.Count() - 1;	// NAME 2 builder
	if (csave.Write(&count, 4) < 4) {
		return false;
	}
	for (unsigned int i = 1; i < count + 1; i++) {	// NAME 2 builder
		if (!Write_String(csave, names[i])) {
			return false;
		}
	}
	if (csave.End_Chunk()) {
		return true;
	}
	return false;
}

// @0x487F00 DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.
static bool Save_Entry(ChunkSaveClass &csave, SplineEntryClass *entry)	// NAME 2 builder [csave 2, entry 2]
{
	SplineEntryHeaderStruct header;
	header.Type = entry->Type;
	header.NameLength = strlen(entry->Name) + 1;
	header.Flag = entry->FileFlag;
	header.Params = entry->Params;
	header.Reserved[0] = header.Reserved[1] = 0;
	if (!csave.Begin_Chunk(0x811)) {
		return false;
	}
	if (!csave.Write(&header, sizeof(header))) {
		return false;
	}
	if (!csave.Write(entry->Name, header.NameLength)) {
		return false;
	}
	if (!Write_String(csave, entry->Description)) {
		return false;
	}
	if (!Save_Curve(csave, entry)) {
		return false;
	}
	if (csave.End_Chunk()) {
		return true;
	}
	return false;
}

// @0x4881F0
static bool Save_Curve(ChunkSaveClass &csave, SplineEntryClass *entry)	// NAME 2 builder [csave 2, entry 2]
{
	switch (entry->Type) {
		case SplineDatabaseClass::TYPE_LINEAR:
			return Save_Linear(csave, entry);
		case SplineDatabaseClass::TYPE_HERMITE:
			return Save_Hermite(csave, entry);
		case SplineDatabaseClass::TYPE_COLOR:
			return Save_Color(csave, entry);
		case SplineDatabaseClass::TYPE_BLEND:
			return Save_Blend(csave, entry);
		case 0:
			return false;
	}
	return false;
}

static bool Save_Linear(ChunkSaveClass &csave, SplineEntryClass *entry)	// NAME 2 builder [csave 2, entry 2]
{
	Curve1DClass *curve = entry->Curve;	// NAME 2 builder
	bool looping = curve->Is_Looping();
	if (!csave.Write(&looping, 1)) {
		return false;
	}
	int count = curve->Key_Count();
	if (!csave.Write(&count, 4)) {
		return false;
	}
	float point;	// NAME 2 builder
	float t;	// NAME 2 builder
	unsigned int extra;
	for (int i = 0; i < count; i++) {
		curve->Get_Key(i, &point, &t, &extra);
		if (!csave.Write(&point, 4)) {
			return false;
		}
		if (!csave.Write(&t, 4)) {
			return false;
		}
		if (!csave.Write(&extra, 4)) {
			return false;
		}
	}
	return true;
}

// 0x4883A0
static bool Save_Hermite(ChunkSaveClass &csave, SplineEntryClass *entry)	// NAME 2 builder [csave 2, entry 2]
{
	HermiteSpline1DClass *curve = (HermiteSpline1DClass *)entry->Curve;
	bool looping = curve->Is_Looping();
	if (!csave.Write(&looping, 1)) {
		return false;
	}
	int count = curve->Key_Count();
	unsigned int extra;		// the loop's locals at function scope: the client's six slots (0x18), looping in the entry argument's
	float t;
	float point;
	float in_tan;
	float out_tan;
	if (!csave.Write(&count, 4)) {
		return false;
	}
	for (int i = 0; i < count; i++) {
		curve->Get_Key(i, &point, &t, &extra);
		if (!csave.Write(&point, 4)) {
			return false;
		}
		if (!csave.Write(&t, 4)) {
			return false;
		}
		if (!csave.Write(&extra, 4)) {
			return false;
		}
		curve->Get_Tangents(i, &in_tan, &out_tan);
		if (!csave.Write(&in_tan, 4)) {
			return false;
		}
		if (!csave.Write(&out_tan, 4)) {
			return false;
		}
	}
	return true;
}

static bool Save_Color(ChunkSaveClass &csave, SplineEntryClass *entry)	// NAME 2 builder [csave 2, entry 2]
{
	return true;
}

static bool Save_Blend(ChunkSaveClass &csave, SplineEntryClass *entry)	// NAME 2 builder [csave 2, entry 2]
{
	if (!Save_Hermite(csave, entry)) {
		return false;
	}
	if (!csave.Write(&entry->AlphaKey, 4)) {
		return false;
	}
	if (!csave.Write(&entry->BetaKey, 4)) {
		return false;
	}
	return true;
}

bool SplineDatabaseClass::Load_Chunks(ChunkLoadClass &cload)
{
	SplineFileHeaderStruct *header = Load_Header(cload);
	if (header == NULL) {
		return false;
	}
	if (header->Version != 0x100) {
		return false;
	}
	if (!Load_Key_Names(cload, KeyNames)) {
		return false;
	}
	for (unsigned int index = 0; index < header->Count; index++) {
		SplineEntryClass *entry = Load_Entry(cload);
		if (entry == NULL) {
			return false;
		}
		unsigned int key = Get_Key(entry->Name);
		HashNodeClass<SplineEntryClass *> *node = Entries.Find(key);
		SplineEntryClass *existing;
		if (node != NULL && (existing = node->Get()) != NULL) {
			if (existing->Curve != NULL && entry->Curve != NULL) {
				*existing->Curve = *entry->Curve;
				if (existing->Type == TYPE_HERMITE) {
					((CatmullRomSpline1DClass *)existing->Curve)->Update_Tangents();
				}
			}
			delete entry;
		} else if (Entries.Add(entry, key) == NULL) {
			delete entry;
			return false;
		}
	}
	if (Entries.Num_Records() > 0) {
		HasSplines = true;
	}
	return true;
}

SplineFileHeaderStruct *SplineDatabaseClass::Load_Header(ChunkLoadClass &cload)
{
	if (!cload.Open_Chunk()) {
		return NULL;
	}
	if (cload.Cur_Chunk_ID() != 0x800) {
		return NULL;
	}
	if (cload.Read(&_Header, sizeof(_Header)) < sizeof(_Header)) {
		return NULL;
	}
	if (!cload.Close_Chunk()) {
		return NULL;
	}
	return &_Header;
}

static bool Load_Key_Names(ChunkLoadClass &cload, DynamicVectorClass<char *> &names)	// NAME 3 agree qwen+sonnet [cload 2, names 2]
{
	if (!cload.Open_Chunk()) {
		return false;
	}
	if (cload.Cur_Chunk_ID() != 0x808) {
		return false;
	}
	unsigned int count;	// NAME 2 builder
	if (cload.Read(&count, 4) < 4) {
		return false;
	}
	char *name = NULL;	// NAME 2 builder
	names.Resize(count + 1);
	for (unsigned int i = 0; i < count; i++) {	// NAME 2 builder
		if (!Read_String(cload, &name)) {
			return false;
		}
		names.Add(name);
		name = NULL;
	}
	if (!cload.Close_Chunk()) {
		return false;
	}
	return true;
}

// @0x488870
static SplineEntryClass *Load_Entry(ChunkLoadClass &cload)	// NAME 3 agree qwen+sonnet [cload 2]
{
	if (!cload.Open_Chunk()) {
		return NULL;
	}
	if (cload.Cur_Chunk_ID() != 0x810 && cload.Cur_Chunk_ID() != 0x811) {
		return NULL;
	}
	SplineEntryHeaderStruct header;
	if (cload.Read(&header, sizeof(header)) < sizeof(header)) {
		return NULL;
	}
	if (header.NameLength > 0x80) {
		return NULL;
	}
	char name[128];
	if (cload.Read(name, header.NameLength) < header.NameLength) {
		return NULL;
	}
	char *description = NULL;
	if (cload.Cur_Chunk_ID() == 0x811) {
		if (!Read_String(cload, &description)) {
			return NULL;
		}
	}
	SplineEntryClass *entry = new SplineEntryClass(header.Type, name, description, false, NULL, NULL);
	if (entry == NULL) {
		return NULL;
	}
	entry->FileFlag = header.Flag;
	entry->Params = header.Params;
	if (description != NULL) {
		delete [] description;
		description = NULL;
	}
	if (!Load_Curve(cload, entry)) {
		return NULL;
	}
	return cload.Close_Chunk() ? entry : NULL;
}

static bool Load_Curve(ChunkLoadClass &cload, SplineEntryClass *entry)	// NAME 2 builder [cload 2, entry 2]
{
	switch (entry->Type) {
		case SplineDatabaseClass::TYPE_LINEAR:
			return Load_Linear(cload, entry);
		case SplineDatabaseClass::TYPE_HERMITE:
			return Load_Hermite(cload, entry);
		case SplineDatabaseClass::TYPE_COLOR:
			return Load_Color(cload, entry);
		case SplineDatabaseClass::TYPE_BLEND:
			return Load_Blend(cload, entry);
		case 0:
			return false;
	}
	return false;
}

static bool Load_Linear(ChunkLoadClass &cload, SplineEntryClass *entry)	// NAME 2 builder [cload 2, entry 2]
{
	Curve1DClass *curve = entry->Curve;	// NAME 2 builder
	bool looping;	// NAME 2 builder
	if (cload.Read(&looping, 1) < 1) {
		return false;
	}
	curve->Set_Looping(looping);
	int count;	// NAME 2 builder
	if (cload.Read(&count, 4) < 4) {
		return false;
	}
	for (int i = 0; i < count; i++) {	// NAME 2 builder
		float point;	// NAME 2 builder
		float t;	// NAME 2 builder
		unsigned int extra;	// NAME 2 builder
		if (cload.Read(&point, 4) < 4) {
			return false;
		}
		if (cload.Read(&t, 4) < 4) {
			return false;
		}
		if (cload.Read(&extra, 4) < 4) {
			return false;
		}
		curve->Add_Key(point, t, extra);
	}
	return true;
}

static bool Load_Hermite(ChunkLoadClass &cload, SplineEntryClass *entry)	// NAME 3 agree qwen+sonnet [cload 2, entry 2]
{
	HermiteSpline1DClass *curve = (HermiteSpline1DClass *)entry->Curve;
	bool looping;
	if (cload.Read(&looping, 1) < 1) {
		return false;
	}
	curve->Set_Looping(looping);
	int count;
	if (cload.Read(&count, 4) < 4) {
		return false;
	}
	for (int i = 0; i < count; i++) {
		float point;
		float t;
		unsigned int extra;
		if (cload.Read(&point, 4) < 4) {
			return false;
		}
		if (cload.Read(&t, 4) < 4) {
			return false;
		}
		if (cload.Read(&extra, 4) < 4) {
			return false;
		}
		curve->Add_Key(point, t, extra);
		float in_tan;
		float out_tan;
		if (cload.Read(&in_tan, 4) < 4) {
			return false;
		}
		if (cload.Read(&out_tan, 4) < 4) {
			return false;
		}
		curve->Set_Tangents(i, in_tan, out_tan);
	}
	return true;
}

static bool Load_Color(ChunkLoadClass &cload, SplineEntryClass *entry)	// NAME 2 builder [cload 2, entry 2]
{
	char name[128];	// NAME 2 builder
	strcpy(name, entry->Name);
	strcat(name, "_R");
	char *suffix = &name[strlen(name) - 1];	// NAME 2 builder
	entry->RedKey = SplineDatabaseClass::Get_Key(name);
	*suffix = 'G';
	entry->GreenKey = SplineDatabaseClass::Get_Key(name);
	*suffix = 'B';
	entry->BlueKey = SplineDatabaseClass::Get_Key(name);
	return true;
}

static bool Load_Blend(ChunkLoadClass &cload, SplineEntryClass *entry)	// NAME 2 builder [cload 2, entry 2]
{
	if (!Load_Hermite(cload, entry)) {
		return false;
	}
	if (cload.Cur_Chunk_ID() == 0x811) {
		if (cload.Read(&entry->AlphaKey, 4) < 4) {
			return false;
		}
		if (cload.Read(&entry->BetaKey, 4) < 4) {
			return false;
		}
	} else if (cload.Cur_Chunk_ID() == 0x810) {
		char *name = NULL;	// NAME 2 builder
		if (!Read_String(cload, &name)) {
			return false;
		}
		entry->AlphaKey = SplineDatabaseClass::Get_Key(name);
		delete [] name;
		name = NULL;
		if (!Read_String(cload, &name)) {
			return false;
		}
		entry->BetaKey = SplineDatabaseClass::Get_Key(name);
		delete [] name;
	}
	return true;
}

static bool Read_String(ChunkLoadClass &cload, char **string)	// NAME 3 agree qwen+sonnet [cload 2, string 2]
{
	unsigned int length;
	if (cload.Read(&length, 4) < 4) {
		return false;
	}
	if (length == 0) {
		*string = NULL;
		return true;
	}
	if (*string == NULL) {
		*string = new char[length];
		if (*string == NULL) {
			return false;
		}
	}
	if (cload.Read(*string, length) >= length) {
		return true;
	}
	return false;
}

static bool Write_String(ChunkSaveClass &csave, const char *string)	// NAME 2 builder [csave 2, string 2]
{
	unsigned int length = 0;
	if (string != NULL && strlen(string) != 0) {
		length = strlen(string) + 1;
		if (csave.Write(&length, 4) < 4) {
			return false;
		}
		if (csave.Write(string, length) < length) {
			return false;
		}
		return true;
	}
	if (csave.Write(&length, 4) < 4) {
		return false;
	}
	return true;
}





















































































































































































































































































































































































































































































































































































































SplineEntryClass::SplineEntryClass(int type, const char *name, const char *description, bool flag,
	const char *alpha_clr, const char *beta_clr) :
	Alpha(NULL),
	Beta(NULL),
	AlphaKey(0),
	BetaKey(0),
	Red(NULL),
	Green(NULL),
	Blue(NULL),
	RedKey(0),
	GreenKey(0),
	BlueKey(0)
{
	G_ASSERT(name != NULL);
	FileFlag = false;
	Hidden = flag;
	switch (type) {
		case SplineDatabaseClass::TYPE_LINEAR:
			Curve = new LinearCurve1DClass;
			break;
		case SplineDatabaseClass::TYPE_HERMITE:
			Curve = new CatmullRomSpline1DClass;
			break;
		case SplineDatabaseClass::TYPE_COLOR:
			Curve = NULL;
			break;
		case SplineDatabaseClass::TYPE_BLEND:
			Curve = new CatmullRomSpline1DClass;
			if (alpha_clr != NULL) {
				AlphaKey = CRC::String(alpha_clr);
			}
			if (beta_clr != NULL) {
				BetaKey = CRC::String(beta_clr);
			}
			break;

































		case 0:
			G_ASSERT(false);
			break;




		default:
			G_ASSERT(false);
			break;
	}
	Type = type;
	Copy_String(Name, name);
	if (description != NULL) {
		Copy_String(Description, description);
	} else {
		Description = NULL;
	}
}

SplineEntryClass::SplineEntryClass(char *&buffer)	// a reference: retail's ??0SplineEntryClass@@QAE@AAPAD@Z (thunk order, IM3 / N1)
{
	Alpha = Beta = NULL;
	AlphaKey = BetaKey = 0;
	Red = Green = Blue = NULL;
	RedKey = GreenKey = BlueKey = 0;
	Hidden = false;
	FileFlag = false;
	Curve = NULL;
	Copy_String(Name, "<no name>");
	Description = new char[strlen("<no description>") + 1];
	strcpy(Name, "<no description>");
	Type = -1;
	Params.Value[3] = Params.Value[1] = Params.Value[0] = Params.Value[2] = 0;
	Unpack(&buffer);
}

SplineEntryClass::~SplineEntryClass(void)
{
	if (Name != NULL) {
		delete [] Name;
	}
	if (Description != NULL) {
		delete [] Description;
	}
	if (Curve != NULL) {
		delete Curve;
	}
}















































int SplineEntryClass::Get_Packed_Size(void)
{
	int size = 5;
	switch (Type) {
		case SplineDatabaseClass::TYPE_LINEAR:
		case SplineDatabaseClass::TYPE_HERMITE:
			size += 5 + Curve->Key_Count() * 8;
			break;
		case SplineDatabaseClass::TYPE_COLOR:
		case SplineDatabaseClass::TYPE_BLEND:
			size += 12;
			break;
		default:
			G_ASSERT(false);
			break;
	}
	return size;
}

























































char *SplineEntryClass::Pack(char *buffer)
{
	char *p = buffer;
	*(unsigned int *)p = CRC::String(Name);
	int size = 5;
	p += sizeof(unsigned int);
	const char &type = (const char &)Type;
	*p = type;
	p += sizeof(char);
	switch (Type) {
		case SplineDatabaseClass::TYPE_LINEAR:
		case SplineDatabaseClass::TYPE_HERMITE:
		{
			*p = Curve->Is_Looping();
			p++;
			int count = Curve->Key_Count();
			*(int *)p = count;
			p += 4;
			size += 5;
			for (int i = 0; i < count; i++) {
				float point;
				float t;
				Curve->Get_Key(i, &point, &t, NULL);
				*(float *)p = point;
				p += 4;
				*(float *)p = t;
				p += 4;
				size += 8;
			}
			break;
		}
		case SplineDatabaseClass::TYPE_COLOR:
			*(unsigned int *)p = RedKey;
			p += 4;
			*(unsigned int *)p = GreenKey;
			p += 4;
			*(unsigned int *)p = BlueKey;
			p += 4;
			size += 12;
			break;
		case SplineDatabaseClass::TYPE_BLEND: {
			float value;
			Curve->Get_Key(0, &value, NULL, NULL);
			*(float *)p = value;
			p += 4;
			*(unsigned int *)p = AlphaKey;
			p += 4;
			*(unsigned int *)p = BetaKey;
			p += 4;
			size += 12;
			break;
		}
		default:
			G_ASSERT(false);
			break;
	}
	return buffer + size;
}















void SplineEntryClass::Unpack(char **buffer)
{
	unsigned char *p = (unsigned char *)*buffer;
	int type = *p++;
	if (Type != -1 && Type != type) {
		G_ASSERT(false);
		return;
	}
	if (Curve != NULL) {
		delete Curve;
	}
	Type = type;
	switch (type) {
		case SplineDatabaseClass::TYPE_LINEAR:
		{
			Curve = new LinearCurve1DClass;
			if (Curve == NULL) {









				G_ASSERT(false);
			}
			Curve->Set_Looping(*(bool *)p);
			p++;
			int count = *(int *)p;
			p += 4;
			while (count--) {
				float point = *(float *)p;
				p += 4;
				float t = *(float *)p;
				p += 4;
				Curve->Add_Key(point, t, 0);
			}
			break;
		}
		case SplineDatabaseClass::TYPE_HERMITE:
		{
			Curve = new CatmullRomSpline1DClass;
			if (Curve == NULL) {















				G_ASSERT(false);
			}
			Curve->Set_Looping(*(bool *)p);
			p++;
			int count = *(int *)p;
			p += 4;
			while (count--) {
				float point = *(float *)p;
				p += 4;
				float t = *(float *)p;
				p += 4;
				Curve->Add_Key(point, t, 0);
			}
			break;
		}
		case SplineDatabaseClass::TYPE_COLOR:
			RedKey = *(unsigned int *)p;
			p += 4;
			GreenKey = *(unsigned int *)p;
			p += 4;
			BlueKey = *(unsigned int *)p;
			p += 4;
			break;
		case SplineDatabaseClass::TYPE_BLEND:
		{
			Curve = new CatmullRomSpline1DClass;
			if (Curve == NULL) {

























				G_ASSERT(false);
				return;
			}
			float value = *(float *)p;
			p += 4;
			Curve->Add_Key(value, 0.5f, 0);
			AlphaKey = *(unsigned int *)p;
			p += 4;
			BetaKey = *(unsigned int *)p;
			p += 4;
			break;
		}
		default:







			G_ASSERT(false);
			break;
	}
	*buffer = (char *)p;
}
// @0x489BC0
void SplineEntryClass::Print(FileClass *file, unsigned int depth)
{
	file->Printf_Indented(depth, "%s %s\n", Name, Description);
}

// GenericNode::GenericNode (listnode.h, defined late: the client's copy 0x48A060 follows every user)
inline GenericNode::GenericNode(void) : NextNode(0), PrevNode(0) {}

/*
**	Reconstruction notes
**
**	client.exe 0x4845F0-0x489590 (spln_db.cpp, 44 asserts: spline_name, base_name, alpha_clr,
**	beta_clr, resolution, database_filename, EntryArray[i], ...), the file's code in the client's
**	order; the asserts sit on the client's lines (D25). VIDTEST.EXE's 2002 copy is 0x41C660-0x420F50.
**	The entries live in wwlib's HashListClass (512 hash values) keyed by CRC::String of the name
**	(0x9D4840, Get_Key 0x4873E0); the find helper (0x486BB0, line 1223) and HashListClass::Find are
**	inlined in most callers.
**
**	  0x4845F0 SplineDatabaseClass             0x4867B0-0x486970 the key names
**	  0x484810 ~SplineDatabaseClass            0x4869C0 / 0x486A40 Get_First_Name / Get_Next_Name
**	  0x484AB0 Open_Database                            0x486AD0 Update (the mailslot)
**	  0x485110 Get_Type (400)                  0x486BB0 Find (1223), 0x486C40 / 0x486C90 Find
**	  0x485380 Get_Curve (478)                 0x486CE0 Get_Curve, 0x486D30 Get_Keys, 0x486D80 Get_Entries
**	  0x485440 Get_Color_Curves (NE)           0x487190 Clear_Entries, 0x487360 Free_Key_Names
**	  0x487660 Resolve (NE)                    0x4873E0 Get_Key, 0x487900 Refresh_Database (1662)
**	  0x488500 Load_Chunks                     0x4887F0 Load_Header, 0x488870 Load_Entry
**	  0x488DC0 Load_Hermite                    0x488F20 Read_String
**	  0x489050 SplineEntryClass (2795)         0x489590 ~SplineEntryClass
**
**	  0x485020 Print (372), 0x4851D0 Get_Blend_Names (426), 0x485990 / 0x485C10 Create_Linear /
**	  Create_Hermite (662, 713), 0x485E80 / 0x486040 Create_Linear_Color / Create_Hermite_Color (782,
**	  832), 0x487400 Create_Color (1523).
**
**	  The save side: Save 0x484D00, Save_Chunks 0x487B20, Save_File_Header 0x487E70. The helpers are file
**	  statics (no thunk); VIDTEST.EXE keeps out of line those the client inlines without a copy:
**	  Save_Key_Names 0x41F0D0, Save_Linear 0x41F320, Save_Color 0x41F590, Save_Blend 0x41F5B0,
**	  Load_Key_Names 0x41F830, Load_Curve 0x41FC20, Load_Linear 0x41FCB0, Load_Color 0x41FF00, Load_Blend 0x41FFE0.
**
**	  Create_Blend 0x486200 (896), Delete_Spline 0x4864F0 (965); the packing code: Get_Size 0x486E10
**	  (1333) and 0x4895E0 (2959), Pack 0x486EF0 (1356) and 0x489660 (3074), Unpack 0x486F60 (1409) and
**	  0x489830 (3099-3226), the entry's second constructor 0x489480.
**
**	The evaluation helpers on spline.h's arrays: Evaluate_Curve 0x485620 (581, Find inlined) and
**	Evaluate_Color 0x485790 (623); spline.h holds only the two array classes they use.
*/
