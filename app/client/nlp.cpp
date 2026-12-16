// Earth & Beyond client (reconstruction): e:\build\beta\G\app\Client\nlp.cpp (the asserts' __FILE__)
// Notes at the end of the file.
#include "nlp.h"
#include "ini.h"
#include "nstrdup.h"
#include "random.h"
#include "..\shared\g_assert.h"
#include "..\shared\chat_edit_stream.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <ctype.h>
#include "..\main\unknown_4441e0.h"	// GlobalRandom


// 0xB9D668: the talk animations' levels (the first one above the value; 5 past the last)
static char Talk_Anim_Levels[5] = { 7, 15, 30, 45, 60 };	// NAME 3 agree qwen+sonnet; was Unknown_B9D668: neutral (D10)

// 0x78E190: the path of fname in dir, unless fname already holds dir
void Unknown_78E190(char *path, const char *dir, const char *fname, const char *ext)	// NAME 1: neutral (D10)
{
	const char *d = dir;
	if (dir != NULL) {
		char buffer[256];
		size_t len = strlen(dir);	// NAME 2 builder: directory length at 0x78E1BC
		char last = dir[len - 1];	// NAME 2 builder: trailing character at 0x78E1BD
		bool needs_sep = last != '\\';	// NAME 2 builder: the separator test at 0x78E1C2
		if (needs_sep) {
			strcpy(buffer, dir);
			strcat(buffer, "\\");
			d = buffer;
		}
		if (fname != NULL) {
			const char *found = strstr(fname, d);	// NAME 2 builder: the match returned at 0x78E222
			bool has_dir = found != NULL;	// NAME 2 builder: the test at 0x78E22A before omitting the directory
			if (has_dir) {
				_makepath(path, NULL, NULL, fname, ext);
				return;
			}
		}
	}
	_makepath(path, NULL, dir, fname, ext);
}


// 0x78E2C0
void Unknown_78E2C0(char *path, const char *fname)	// NAME 1: neutral (D10)
{
	_makepath(path, NULL, NULL, fname, NULL);
}

// 0x78E2F0
void Unknown_78E2F0(const char *format, ...)
{
	char buffer[2048];
	va_list va;
	va_start(va, format);
	vsprintf(buffer, format, va);
	va_end(va);
}

// 0x78E870
static int __cdecl Unknown_78E870(const void *a, const void *b)	// NAME 1: neutral (D10)
{
	return(_stricmp((const char *)a, (const char *)b));
}

// 0x78E330
// (The index loop is the constructor's own, &Count in ecx, 0x78E6F1, where 0x78E8F0 indexes through the entry; Find_Entry called directly, 0x78E3EA; the counting loop's entry and the filling loop's section at function scope: their own slots, frame 0x2E4)
NLPLexiconClass::NLPLexiconClass(const char *filename)
{
	Initialized = false;
	Phrases = NULL;
	PhraseCount = 0;
	char path[260]; char entry[64]; char section[64];
	Unknown_78E190(path, "nlp\\", filename, NULL);
	INIClass ini(path);
	int lexicons = 0;
	for (; true;) {
		char section[64];
		sprintf(section, "LEXICON-%d", lexicons);
		if (!ini.Section_Present(section)) {
			break;
		}
		for (int p = 0; true; p++) {

			sprintf(entry, "Phrase%d", p);
			if (ini.Find_Entry(section, entry) == NULL) {
				break;
			}
			PhraseCount++;
		}
		lexicons++;
	}
	Unknown_NLPPhraseStruct *phrase = new Unknown_NLPPhraseStruct[PhraseCount];
	Phrases = phrase;
	for (int l = 0; l < lexicons; l++) {

		char entry[64];
		char buffer[256];
		int p = 0; sprintf(section, "LEXICON-%d", l);
		for (; true; p++) {
			sprintf(entry, "Phrase%d", p);
			if (ini.Find_Entry(section, entry) == NULL) {
				break;
			}
			ini.Get_String(section, entry, "", buffer, 0xFF);
			strcpy(phrase->Phrase, buffer);
			ini.Get_String(section, "ContextBegin", "", buffer, 0xFF);
			strcpy(phrase->Context[0], buffer);
			ini.Get_String(section, "ContextMiddle", "", buffer, 0xFF);
			strcpy(phrase->Context[1], buffer);
			ini.Get_String(section, "ContextEnd", "", buffer, 0xFF);
			strcpy(phrase->Context[2], buffer);
			ini.Get_String(section, "ContextAlone", "", buffer, 0xFF);
			strcpy(phrase->Context[3], buffer);
			ini.Get_String(section, "ContextAlways", "", buffer, 0xFF);
			strcpy(phrase->Context[4], buffer);
			phrase++;
		}
	}
	qsort(Phrases, PhraseCount, sizeof(Unknown_NLPPhraseStruct), Unknown_78E870); memset(LetterIndex, 0, sizeof(LetterIndex)); Unknown_NLPPhraseStruct *ph = Phrases; for (int i = 0; i < PhraseCount; i++, ph++) { int c = tolower(ph->Phrase[0]); IndexStruct *index = &LetterIndex[c]; int n = index->Count; if (n == 0) { LetterIndex[c].First = i; } index->Count = n + 1; }
	Initialized = true;
	Unknown_78E2F0("------------------------------------------------------\n");
	Unknown_78E2F0("INITNLP: lexicon loaded:\n");
}

// 0x78E8A0
NLPLexiconClass::~NLPLexiconClass()
{
	if (Initialized) {
		if (Phrases) {
			delete [] Phrases;
			Phrases = NULL;
		}
		PhraseCount = 0;
		memset(LetterIndex, 0, sizeof(LetterIndex));
		Initialized = false;
	}
}

// 0x78E8F0
void NLPLexiconClass::Unknown_78E8F0()
{
	qsort(Phrases, PhraseCount, sizeof(Unknown_NLPPhraseStruct), Unknown_78E870);
	memset(LetterIndex, 0, sizeof(LetterIndex));
	Unknown_NLPPhraseStruct *phrase = Phrases;
	for (int i = 0; i < PhraseCount; i++, phrase++) {
		IndexStruct *index = &LetterIndex[tolower(phrase->Phrase[0])];
		if (index->Count == 0) {
			index->First = i;
		}
		index->Count++;
	}
}

// 0x78E980
Unknown_NLPPhraseStruct *NLPLexiconClass::Find_Phrase(const char *text)
{
	if (!Initialized) {
		Unknown_78E2F0("NLPLexicon not initialized!\n");
		return(NULL);
	}
	if (text == NULL || *text == '\0') {
		Unknown_78E2F0("NLP error: null phrase!\n");
		return(NULL);
	}
	if (Phrases == NULL || PhraseCount == 0) {
		Unknown_78E2F0("Null or empty lexicon!\n");
		return(NULL);
	}
	int letter = (char)tolower(*text);
	if (letter >= 0 && letter < 256) {
		IndexStruct *index = &LetterIndex[letter];
		if (index->Count == 0) {
			return(NULL);
		}
		Unknown_NLPPhraseStruct *phrase = &Phrases[index->First + index->Count - 1];
		for (int i = 0; i < index->Count; i++, phrase--) {
			int len = strlen(phrase->Phrase);
			if (strnicmp(text, phrase->Phrase, len) == 0) {
				char next = text[len];
				tolower(next);	// the client drops the result
				if (next < 'a' || next > 'z') {
					Unknown_78E2F0("NLP: phrase found: phrase=%s!\n", phrase->Phrase);
					return(phrase);
				}
				Unknown_78E2F0("NLP: ignore half word comparison!\n");
			}
		}
	}
	return(NULL);
}

// 0x78EB50
NLPClass::NLPClass()
{
	Initialized = false;
	Unknown08 = -1;
	Personality = NULL;
	Lexicon = NULL;
}

// 0x78EB80
NLPClass::~NLPClass()
{
	Shutdown();
}

// 0x78EC00
bool NLPClass::Init(int personality, int nlp)  // NAME 5 thunk probable [personality 1 neutral, nlp 1 neutral]
{
	Shutdown();
	Personality = ThePersonalityManager->Get_Personality(personality);
	char name[64];
	sprintf(name, "lexicon%02d.ini", nlp);
	Lexicon = new NLPLexiconClass(name);
	Initialized = true;
	return(true);
}

// 0x78ECC0
void NLPClass::Shutdown()
{
	if (Lexicon) {
		delete Lexicon;
		Lexicon = NULL;
	}
	Initialized = false;
}

// 0x78ED30
const char *NLPClass::Unknown_78ED30(const char *text, const char *end)
{
	if (!Initialized) {
		Unknown_78E2F0("NLP not intialized!\n");
		return(NULL);
	}
	const char *p = text;
	if (*text == '\0') {
		return(NULL);
	}
	while (p < end) {
		char c = tolower(*p);
		if (c == '\0' || c == ' ' || c == '.' || c == '!' || c == '?' || c == ',') {
			break;
		}
		p++;
	}
	if (*p != '\0') {
		while (p < end) {
			if (*p == '\0') {
				break;
			}
			char c = tolower(*p);
			if (c != '\0' && c != ' ') {
				break;
			}
			p++;
		}
	}
	if (p != text && *p != '\0') {
		return(p);
	}
	return(NULL);
}




























































































































// 0x78EE00
int NLPClass::Unknown_78EE00(int value, bool sitting)
{
	if (Personality == NULL) {
		return(0);
	}
	int level = 5;
	for (int i = 0; i < 5; i++) {
		if (value < Talk_Anim_Levels[i]) {
			level = i + 1;
			break;
		}
	}
	char name[64];
	if (sitting) {
		sprintf(name, "sit_talk%d", level);
	} else if (GlobalRandom(0, 10) < 3) {
		sprintf(name, "talk%d", level);
	} else {
		sprintf(name, "idle_talk%d", level);
	}
	PersonalityClass::BAnimStruct *body_anim = Personality->Find_BAnim(name);
	G_ASSERT(body_anim);
	return(body_anim->AnimNumber);
}











// 0x78EEF0
int NLPClass::Unknown_78EEF0(const char *text, int len)
{
	if (Personality == NULL) {
		return(0);
	}
	char *copy = new char[len + 1];
	strncpy(copy, text, len);
	copy[len] = '\0';
	int delay = Personality->Get_Speech_Delay();
	int phonemes[256];
	int value = (ThePersonalityManager->PhonemeConverter.Get_Phonemes(copy, phonemes, 0xFF) + 3) * delay;
	delete [] copy;
	int level = 5;
	for (int i = 0; i < 5; i++) {
		if (value < Talk_Anim_Levels[i]) {
			level = i + 1;
			break;
		}
	}
	char name[64];
	if (GlobalRandom(0, 10) < 3) {
		_snprintf(name, sizeof(name), "talk%d", level);
	} else {
		_snprintf(name, sizeof(name), "idle_talk%d", level);
	}
	PersonalityClass::BAnimStruct *body_anim = Personality->Find_BAnim(name);
	G_ASSERT(body_anim);
	return(body_anim->AnimNumber);
}

// 0x78F050: the text into the stream's blocks: punctuation ends a phrase (1, its talk animation),
// '/name' is a body animation (2) or a mood (0, *mood set), a lexicon phrase gets its context's gesture
// '/' tests gesture first, then mood when gesture is NULL; both arms continue so VC6 cross-jumps gesture into mood's tail
void NLPClass::Unknown_78F050(const char *text, int len, NLPLexiconClass *lexicon, int *mood, ChatEditStream *stream)  // NAME 2 builder [text 2, len 2, lexicon 2, mood 2, stream 2]
{
	if (text == NULL) {
		Unknown_78E2F0("NLP error: null input!\n");
		return;
	}
	if (len >= (int)strlen(text)) {
		len = strlen(text);
	}
	if (Initialized && Lexicon != NULL) {
		int count = 0;	// NAME 2 builder
		const char *end = text + len;	// NAME 2 builder
		const char *start = text;	// NAME 2 builder
		const char *p = text;	// NAME 2 builder
		if (len > 0) {
			do {
				char c = *p;	// NAME 2 builder
				if (c != '.' && c != '!' && c != '?' && c != ',') {
					if (c == '/') {
						const char *space = strchr(p, ' ');	// NAME 2 builder
						int cmdlen = space ? (space - p) + 1 : strlen(p);	// NAME 2 builder
						int n = cmdlen - 1;	// NAME 1 neutral: filler, the command name length copied (cmdlen - 1, at most 0x3F)
						if (n >= 0x3F) {
							n = 0x3F;
						}
						char name[64];	// NAME 2 builder
						strncpy(name, p + 1, n);
						name[n] = '\0';
						if (name[n - 1] == ' ') {
							name[n - 1] = '\0';
						}
						PersonalityClass::BAnimStruct *gesture = Personality->Find_BAnim(name);	// NAME 2 builder
						int number = -1;	// NAME 2 builder
						if (gesture == NULL) {
							number = Personality->Get_Mood(name);
						}
						if (gesture != NULL) {
							for (int i = 0; i < count; i++) {	// NAME 2 builder
								if (start[i] != '\0' && start[i] != ' ') {
									unsigned char animation = (unsigned char)Unknown_78EEF0(start, count); stream->Add_Block(1, animation, start, count);	// NAME 2 builder
									break;
								}
							}
							Unknown_78E2F0("NLP: Manual Gesture for action %s is ( %s ) \n", name, gesture->Tag);
							Unknown_78E2F0("------------------------------------------------------\n");
							stream->Add_Block(2, (unsigned char)gesture->AnimNumber, NULL, 0);
							p += cmdlen; count = 0; start = p;
							continue;
						}
						if (number >= 0) {
							for (int i = 0; i < count; i++) {	// NAME 2 builder
								if (start[i] != '\0' && start[i] != ' ') {
									unsigned char animation = (unsigned char)Unknown_78EEF0(start, count); stream->Add_Block(1, animation, start, count);	// NAME 2 builder
									break;
								}
							}
							*mood = number;
							Unknown_78E2F0("NLP: Changing Mood to ( %d ) \n", number);
							Unknown_78E2F0("------------------------------------------------------\n");
							stream->Add_Block(0, (unsigned char)*mood, NULL, 0);
							p += cmdlen; count = 0; start = p;
							continue;
						}
						p += cmdlen; count += cmdlen;
					} else {
						Unknown_NLPPhraseStruct *phrase = lexicon->Find_Phrase(p);	// NAME 2 builder
						if (phrase != NULL) {
							int n = strlen(phrase->Phrase);	// NAME 1 neutral: filler, the found phrase length
							int context;	// NAME 2 builder
							if (p == text) {
								context = Unknown_78ED30(p + n, end) ? 0 : 3;
							} else {
								context = Unknown_78ED30(p + n, end) ? 1 : 2;
							}
							const char *tag = phrase->Context[context];	// NAME 2 builder
							if (_stricmp(tag, "none") == 0 || Personality->Find_BAnim(tag) == NULL) {
								Unknown_78E2F0("NLP: No Gesture for phrase in the context or Personality's body anim is missing.\n");
								const char *next = Unknown_78ED30(p, end);	// NAME 2 builder
								int m = next ? next - p : strlen(p);	// NAME 1 neutral: filler, the length to the next word
								if (m != 0) {
									count += m;
									p += m;
								}
							} else {
								p += n;
								PersonalityClass::BAnimStruct *gesture = Personality->Find_BAnim(tag);	// NAME 2 builder
								int total = count + n;	// NAME 2 builder
								if (total != 0) {
									stream->Add_Block(1, (unsigned char)gesture->AnimNumber, start, total);
								}
								start = p;
								count = 0;
							}
							Unknown_78E2F0("------------------------------------------------------\n");
						} else {
							const char *next = Unknown_78ED30(p, end);	// NAME 2 builder
							int n = next ? next - p : strlen(p);	// NAME 1 neutral: filler, the length to the next word
							if (n != 0) {
								count += n;
								p += n;
							}
						}
					}
				} else {
					char *phrase = new char[count + 2];	// NAME 2 builder
					strncpy(phrase, start, count);
					phrase[count] = '\0';
					strncat(phrase, p, 1);
					if (count != 0) {
						unsigned char animation = (unsigned char)Unknown_78EEF0(start, count);	// NAME 2 builder
						count++;
						stream->Add_Block(1, animation, phrase, count);
					} else {
						stream->Add_Block(1, 0, phrase, 1);
					}
					delete [] phrase;
					p++;
					start = p;
					count = 0;
				}
			} while (p - text < len);
			if (count != 0) {
				unsigned char animation = (unsigned char)Unknown_78EEF0(start, count); stream->Add_Block(1, animation, start, count);	// NAME 2 builder
			}
		}
	} else {
		stream->Add_Block(1, 0, text, len);
		if (!Initialized) {
			Unknown_78E2F0("NLP error: not initialized!\n");
		}
		if (Lexicon == NULL) {
			Unknown_78E2F0("NLP error: null lexicon!\n");
		}
	}
}












































































































// 0x78F640
int NLPClass::Unknown_78F640(const char *tag)
{
	PersonalityClass::BAnimStruct *body_anim = Personality->Find_BAnim(tag);
	FAIL_IF(!body_anim) {
		return(0);
	}
	return(body_anim->AnimNumber);
}

// 0x78F690
void NLPClass::Parse_Text(const char *text, int len, int *mood, ChatEditStream *stream)  // NAME 2 builder [text 2, len 2, mood 2, stream 2]
{
	Unknown_78E2F0("Parsing Text '%s'\n", text);
	Unknown_78E2F0("------------------------------------------------------\n");
	Unknown_78F050(text, len, Lexicon, mood, stream);
}

/*
**	Reconstruction notes
**
**	The client's nlp.cpp: 0x78E190 to 0x78F690 (the asserts on lines 413, 454 and 708), its data
**	0xB9D668 and strings 0xB9D670-0xB9D9C0. The personality code from 0x78F700 is another file's
**	(personality.cpp): 0x78EC00 calls 0x790D40 (20 instructions) where the same compiler
**	inlines it when both share a file.
*/
