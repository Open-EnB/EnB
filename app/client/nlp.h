// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\nlp.h (D24: by convention from nlp.cpp's __FILE__)
**
**	The avatar's natural-language processor (NLPClass, its lexicon).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef NLP_H	// NAME 2 d24: by convention from nlp.cpp
#define NLP_H

#include <string.h>
#include "personality.h"

class ChatEditStream;

void Unknown_78E2F0(const char *format, ...);	// 0x78E2F0: the NLP's debug text (formatted, then dropped)  // NAME 1: neutral (D10)

// One lexicon phrase (0x120 bytes, 0x78E330 news them): the phrase and its section's gesture tags by
// the phrase's place in the text
struct Unknown_NLPPhraseStruct	// NAME 1: neutral (D10)
{
	Unknown_NLPPhraseStruct() { memset(Phrase, 0, sizeof(Phrase)); memset(Context, 0, sizeof(Context)); }
	char Phrase[0x80];			// +0x00 'Phrase%d'  // NAME 3 agree qwen+sonnet: the INI key
	char Context[5][0x20];		// +0x80 'ContextBegin', 'ContextMiddle', 'ContextEnd', 'ContextAlone', 'ContextAlways'  // NAME 2: the INI keys
};

// nlp\lexiconNN.ini's phrases, sorted, indexed by first letter (0x80C bytes)
class NLPLexiconClass	// NAME 2: the client's text 'NLPLexicon not initialized!'
{
public:
	NLPLexiconClass(const char *filename);			// 0x78E330
	~NLPLexiconClass();								// 0x78E8A0
	void Unknown_78E8F0();							// 0x78E8F0: sort and index  // NAME 1: neutral (D10)
	Unknown_NLPPhraseStruct *Find_Phrase(const char *text);	// 0x78E980: the phrase text starts with  // NAME 3 agree qwen+sonnet; was Unknown_78E980: neutral (D10)

	bool Initialized;								// +0x00  // NAME 2: 'NLPLexicon not initialized!'
	Unknown_NLPPhraseStruct *Phrases;				// +0x04  // NAME 3 agree qwen+sonnet: what it holds
	int PhraseCount;								// +0x08  // NAME 3 agree qwen+sonnet: what it holds
	struct IndexStruct { int First; int Count; };	// NAME 2: what it holds
	IndexStruct LetterIndex[256];	// +0x0C by tolower(first letter)  // NAME 3 agree qwen+sonnet; was Index: what it holds
};

// nlp.cpp's class (0x14 bytes, vtable 0xB04A2C): the avatar's (+0xF4)
class NLPClass	// NAME 3 agree qwen+sonnet; was PlayerNLPClass: the client's assert 'PlayerNLP != 0'
{
public:
	NLPClass();								// 0x78EB50 (out of line: avatar.cpp's 0x77B870 / 0x781680 call it)
	~NLPClass();								// 0x78EB80 (out of line: avatar.cpp's 0x77C080 calls it)
	virtual bool Init(int personality, int nlp);	// +0x00 0x78EC00: the personality's data, nlp\lexicon%02d.ini  // NAME 5 thunk probable [personality 1 neutral, nlp 1 neutral]; was Unknown_78EC00: neutral (D10)
	virtual void Parse_Text(const char *text, int len, int *mood, ChatEditStream *stream);	// +0x04 0x78F690: parses text into the stream  // NAME 3 agree qwen+sonnet [text 2, len 2, mood 2, stream 2]; was Unknown_78F690: neutral (D10)
	virtual void Shutdown();					// +0x08 0x78ECC0: deletes the lexicon  // NAME 3 agree qwen+sonnet; was Unknown_78ECC0: neutral (D10)
	virtual const char *Unknown_78ED30(const char *text, const char *end);	// +0x0C 0x78ED30: the next word (NULL: none)  // NAME 1: neutral (D10)
	int Unknown_78EE00(int value, bool sitting);	// 0x78EE00: a talk animation's number  // NAME 1: neutral (D10)
	int Unknown_78EEF0(const char *text, int len);	// 0x78EEF0: the talk animation for a phrase  // NAME 1: neutral (D10)
	void Unknown_78F050(const char *text, int len, NLPLexiconClass *lexicon, int *mood, ChatEditStream *stream);	// 0x78F050  // NAME 1 neutral [text 2, len 2, lexicon 2, mood 2, stream 2]: neutral (D10)
	int Unknown_78F640(const char *tag);			// 0x78F640: the body animation number by tag  // NAME 1: neutral (D10)

	bool Initialized;								// +0x04  // NAME 2: 'NLP not intialized!'
	int Unknown08;									// +0x08 (-1)  // NAME 1: neutral (D10)
	PersonalityClass *Personality;				// +0x0C  // NAME 3 agree qwen+sonnet: 'Personality's body anim is missing'
	NLPLexiconClass *Lexicon;						// +0x10  // NAME 3 agree qwen+sonnet: 'NLP error: null lexicon!'
};

#endif
