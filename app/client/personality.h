// Earth & Beyond client (reconstruction)
/*
**	PROVISIONAL file name (no assert or __FILE__ names it, D10): the personality manager, its
**	entries and their data (personalities\PersonalityNN.ini), client 0x78F700-0x7912E0, right after
**	nlp.cpp. personality.cpp has the data and entries, unknown_personality_manager.cpp the
**	manager (interim split, D137: the client inlines neither file's functions into the other's).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PERSONALITY_H	// NAME 1: provisional (D10)
#define PERSONALITY_H

#include <string.h>
#include <vector>

// A personality's data (0x1030 bytes, vtable 0xB04A40), loaded from personalities\PersonalityNN.ini
class PersonalityClass  // NAME 5: thunk order B, binary.md 5.11
{
public:
	struct MoodStruct		// 8 bytes, destructor 0x78F970  // NAME 2: the INI section 'MOOD-%d'
	{
		~MoodStruct() { if (MoodName) delete [] MoodName; }
		char *MoodName;		// +0x00  // NAME 2: the INI key
		int MoodNumber;		// +0x04  // NAME 2: the INI key
	};
	struct BAnimStruct		// 8 bytes, destructor 0x78F990  // NAME 2: the INI section 'BANIM-%d'
	{
		~BAnimStruct() { if (Tag) delete [] Tag; }
		char *Tag;			// +0x00  // NAME 2: the INI key
		int AnimNumber;		// +0x04 (at most 255)  // NAME 2: the INI key
	};

	PersonalityClass();	// 0x78F700
	~PersonalityClass();							// 0x78F850
	virtual void Unknown_78F9F0();					// +0x00 0x78F9F0: frees the name, moods and body animations  // NAME 1: neutral (D10)
	virtual bool Load(const char *filename);		// +0x04 0x78FCB0  // NAME 2: what it does
	virtual int Get_Gender() { return(Gender); }				// +0x08 0x78F730  // NAME 2: what it returns
	virtual const char *Get_Name() const { return(Name); }			// +0x0C 0x78F750  // NAME 2: what it returns  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual const char *Get_Label() const { return(Text.Label); }			// +0x10 0x78F770  // NAME 2: what it returns  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual const char *Get_Description() { return(Text.Desc); }			// +0x14 0x78F790	// NAME 5 thunk probable; was Get_Desc
	virtual int Get_Speech_Delay() const { return(SpeechDelay); }	// +0x18 0x78F7B0  // NAME 2: what it returns  // NAME 5: thunk order confirmed, binary.md 5.11
	protected: virtual int Get_Blink_Delay() { return(BlinkDelay); } friend class AvatarClass; public:		// +0x1C 0x78F7D0  // NAME 2: what it returns  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual int Get_Fidget_Delay() const { return(FidgetDelay); }	// +0x20 0x78F7F0  // NAME 2: what it returns  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual int Get_Mood_Count() { return(4); }				// +0x24 0x78F810  // NAME 3 agree qwen+sonnet: what it returns
	virtual int Get_Mood_Number(const char *name);				// +0x28 0x78FBB0 (-1: none)  // NAME 2: what it returns
	virtual int Get_BAnim_Count() { return(BAnimCount); }		// +0x2C 0x78F830  // NAME 2: what it returns
	virtual BAnimStruct *Find_BAnim(const char *tag);			// +0x30 0x78FC20  // NAME 2: what it does
	void Unknown_7901C0();							// 0x7901C0: sort and index the body animations  // NAME 1: neutral (D10)

	char Unknown004[0x800];							// +0x004 (not used by these functions)  // NAME 1: neutral (D10)
	struct IndexEntryStruct { int First; int Count; };	// NAME 3 agree qwen+sonnet [IndexEntryStruct, First 2 builder, Count 2 builder]; was IndexStruct: what it holds
	IndexEntryStruct Index[256];	// +0x804 the body animations by tolower(first letter)  // NAME 2: what it holds
	char *Name;										// +0x1004 the file's name  // NAME 2: what it holds
	struct TextFields // NAME 1: neutral name for the destructible pair at +0x1008
	{
		char *Label; // +0x00  // NAME 2: the INI key
		char *Desc;  // +0x04  // NAME 2: the INI key
		~TextFields()
		{
			if (Label) delete [] Label;
			if (Desc) delete [] Desc;
		}
	} Text; // +0x1008  // NAME 1: neutral name for the label/description pair

	int Gender;										// +0x1010  // NAME 2: the INI key
	int FidgetDelay;								// +0x1014  // NAME 2: the INI key
	int SpeechDelay;								// +0x1018  // NAME 2: the INI key
	int BlinkDelay;									// +0x101C  // NAME 2: the INI key
	int Unknown1020;								// +0x1020  // NAME 1: neutral (D10)
	int BAnimCount;									// +0x1024  // NAME 2: what it holds
	MoodStruct *Moods;								// +0x1028 (4)  // NAME 3 agree qwen+sonnet: what it holds
	BAnimStruct *BAnims;							// +0x102C  // NAME 2: what it holds
};

// One personality file (0x188 bytes): its path, its data loaded on first use
class PersonalityEntry  // NAME 5 thunk probable; was PersonalityEntryClass: 2 of 3 slots land, chance 7.4e-5 (FS 2026-12-04)
{
public:
	PersonalityEntry(const char *filename);		// 0x790260  // NAME 5 thunk probable [filename 2]
	~PersonalityEntry();							// 0x790320  // NAME 5 thunk probable
	PersonalityClass *Get_Data();			// 0x790360: the data, loaded (Personality00.ini when the file fails)  // NAME 3 agree qwen+sonnet; was Unknown_790360: neutral (D10)

	char Filename[0x100];							// +0x000 (lower case)  // NAME 2: what it holds
	char Name[0x40];								// +0x100 the file's name  // NAME 2: what it holds
	char Description[0x44];							// +0x140 (0x790E20 returns it; nothing here writes it)  // NAME 3 agree qwen+sonnet; was Unknown140: neutral (D10)
	PersonalityClass *Data;						// +0x184  // NAME 2: what it holds
};

// The lip-sync phoneme converter (unknown_phoneme.cpp, 0x791310-0x792040), the manager's +0x10: text
// to mouth shape numbers (0-15), by letter groups (the table 0xB9DAB8) and rules per vowel
class Unknown_791310Class	// NAME 1: neutral (D10)
{
public:
	Unknown_791310Class();							// 0x791310: sorts and indexes the table 0xB9DAB8
	int Get_Phonemes(const char *text, int *phonemes, int max);	// 0x791400: the shapes, at most max (no repeats)  // NAME 3 agree qwen+sonnet; was Unknown_791400: neutral (D10)
	int Unknown_7917B0(const char *text, const char *original, int *shapes);	// 0x7917B0: a table group (its length; 0 none)  // NAME 1 neutral [original 3 agree]: neutral (D10); original is unused, pointer type inferred from client 0x791486
	int Convert_A(const char *text, char prev, int *shapes);	// 0x791880: 'a'  // NAME 3 agree qwen+sonnet; was Unknown_791880: neutral (D10)
	int Convert_E(const char *text, char prev, int *shapes);	// 0x791970: 'e'  // NAME 3 agree qwen+sonnet; was Unknown_791970: neutral (D10)
	int Convert_I(const char *text, char prev, int *shapes);	// 0x791B00: 'i'  // NAME 3 agree qwen+sonnet; was Unknown_791B00: neutral (D10)
	int Convert_O(const char *text, char prev, int *shapes);	// 0x791BF0: 'o'  // NAME 3 agree qwen+sonnet; was Unknown_791BF0: neutral (D10)
	int Convert_S(const char *text, char prev, int *shapes);	// 0x791E50: 's'  // NAME 3 agree qwen+sonnet; was Unknown_791E50: neutral (D10)
	int Convert_T(const char *text, char prev, int *shapes);	// 0x791F10: 't' (0x791400 has its own copy)  // NAME 3 agree qwen+sonnet; was Unknown_791F10: neutral (D10)
	int Convert_U(const char *text, char prev, int *shapes);	// 0x791F80: 'u'  // NAME 3 agree qwen+sonnet; was Unknown_791F80: neutral (D10)
};

// The personality manager (0x14 bytes, 0xBE856C; WinMain makes it): personalities\PersonalityNN.ini from 00
class PersonalityManagerClass	// NAME 3 agree qwen+sonnet; was Unknown_790560Class: neutral (D10)
{
public:
	PersonalityManagerClass();							// 0x790560
	~PersonalityManagerClass();							// 0x790870
	void Load_Personalities();							// 0x790960: loads the files again (appends)  // NAME 3 agree qwen+sonnet; was Unknown_790960: neutral (D10)
	void Unknown_790C70();							// 0x790C70: deletes them  // NAME 1: neutral (D10)
	PersonalityEntry *Get_Entry(int index);	// 0x790D00  // NAME 3 agree qwen+sonnet [index 2]; was Unknown_790D00: neutral (D10)
	PersonalityClass *Get_Personality(int index);	// 0x790D40: the data  // NAME 3 agree qwen+sonnet; was Unknown_790D40: neutral (D10)
	const char *Get_Personality_Name(int index);			// 0x790D90: the name  // NAME 3 agree qwen+sonnet; was Unknown_790D90: neutral (D10)
	PersonalityEntry *Unknown_790DE0(int index);	// 0x790DE0  // NAME 1 neutral [index 2]: neutral (D10)
	const char *Get_Personality_Description(int index);			// 0x790E20: +0x140  // NAME 3 agree qwen+sonnet; was Unknown_790E20: neutral (D10)
	int Find_Personality_Index(const char *filename);		// 0x790E70: the index by path (-1)  // NAME 3 agree qwen+sonnet; was Unknown_790E70: neutral (D10)
	bool Add_Personality(const char *filename);		// 0x790EE0: adds one  // NAME 3 agree qwen+sonnet; was Unknown_790EE0: neutral (D10)

	std::vector<PersonalityEntry *> Personalities;	// +0x00 (allocator, +0x04 first, +0x08 last, +0x0C end)  // NAME 2: what it holds
	Unknown_791310Class PhonemeConverter;					// +0x10  // NAME 3 agree qwen+sonnet; was Phonemes: what it does
};

void Unknown_790940(PersonalityManagerClass *manager);	// 0x790940: sets 0xBE856C  // NAME 1: neutral (D10)
extern PersonalityManagerClass *ThePersonalityManager;			// 0xBE856C  // NAME 3 agree qwen+sonnet; was Unknown_BE856C: neutral (D10)

#endif
