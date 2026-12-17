// Earth & Beyond client (reconstruction): app\common\effect_description.cpp
// Client 0x8320D0-0x834D30: an effect's texts and the values their tags show. Notes at the end of the file.
#include "effect_description.h"
#include <stdio.h>
#include <stdlib.h>
#include <sstream>
#include "..\packets\pk.h"
#include "..\shared\g_assert.h"

#include "..\shared\unknown_4fac20.h"

// 0x8320D0
EffectDescription::EffectDescription() :  // NAME 5 thunk confirmed
	Unknown00(""),
	Name(""),
	Description("")
{
}

// 0x832200
EffectDescription::EffectDescription(const std::string &unknown, const std::string &name, const std::string &description) :  // NAME 5 thunk confirmed [name 2, description 2]
	Unknown00(unknown),
	Name(name),
	Description(description)
{
}

// 0x832310
void EffectDescription::Push_Name_Value(float value)  // NAME 2 builder [value 2]
{
	NameValues.push_back(value);
}

// 0x832530
void EffectDescription::Push_Description_Value(float value)  // NAME 2 builder [value 2]
{
	DescriptionValues.push_back(value);
}

// 0x832750
void EffectDescription::Get_Name_Values(std::vector<float> &values) const  // NAME 2 builder [values 2]
{
	values = NameValues;
}

// 0x832930
void EffectDescription::Get_Description_Values(std::vector<float> &values) const  // NAME 2 builder [values 2]
{
	values = DescriptionValues;
}

// 0x832B10: the three strings, then each value list as its count and the values
int EffectDescription::Get_Size()
{
	int size = PacketClass::Get_Size(Unknown00);	// NAME 3 agree qwen+sonnet: neutral
	size += PacketClass::Get_Size(Name);
	size += PacketClass::Get_Size(Description);
	size += sizeof(int) + NameValues.size() * sizeof(float);
	size += sizeof(int) + DescriptionValues.size() * sizeof(float);
	return(size);
}

// 0x832B90
void EffectDescription::Write(PacketClass *raw)  // NAME 2 builder [raw 2]
{
	raw->Add_Data(Unknown00);
	raw->Add_Data(Name);
	raw->Add_Data(Description);
	int count = NameValues.size();
	raw->Add_Data(count);
	std::vector<float>::iterator it;	// NAME 1 [it, count, value, i]: neutral
	for (it = NameValues.begin(); it != NameValues.end(); ++it) {
		float value = *it;
		raw->Add_Data(value);
	}
	count = DescriptionValues.size();
	raw->Add_Data(count);
	for (it = DescriptionValues.begin(); it != DescriptionValues.end(); ++it) {
		float value = *it;
		raw->Add_Data(value);
	}
}

// 0x832CA0
void EffectDescription::Read(PacketClass *raw)  // NAME 2 builder [raw 2]
{
	raw->Get_Data(&Unknown00);
	raw->Get_Data(&Name);
	raw->Get_Data(&Description);
	NameValues.clear();
	DescriptionValues.clear();
	int count = 0;
	raw->Get_Data(&count);
	float value = 0;
	int i;
	for (i = 0; i < count; i++) {
		raw->Get_Data(&value);
		NameValues.push_back(value);
	}
	raw->Get_Data(&count);
	for (i = 0; i < count; i++) {
		raw->Get_Data(&value);
		DescriptionValues.push_back(value);
	}
}

// 0x832E00: a text and its values (no caller in the client)
struct Unknown832E00Struct  // NAME 1: neutral (D10)
{
	Unknown832E00Struct(const std::string &text);
	std::string Text;	// NAME 3 agree qwen+sonnet: what it holds
	std::vector<float> Values;	// NAME 3 agree qwen+sonnet: what it holds
};
Unknown832E00Struct::Unknown832E00Struct(const std::string &text) :
	Text(text)
{
}

// 0x832F20
void EffectDescription::Set_Name(const std::string &name)  // NAME 2 builder [name 2]
{
	Name = name;
}

// The first tag in text replaced by value_text, false when text has none (an inline layer: Replace_Value and Fill_Values
// call string::replace 0x834650 out of line through it)
inline bool Replace_Tag(std::string &text, const std::string &tag, const std::string &value_text)  // NAME 3 agree qwen+sonnet: what it does
{
	int pos = text.find(tag);
	if (pos == std::string::npos) {
		return(false);
	}
	text.replace(pos, tag.length(), value_text);
	return(true);
}

static std::string Percent_Tag("%value");	// 0xBF32A8 (a value's tag: '%value', its printf format, '%')  // NAME 2 builder; was ValueTag (NAME 3, a vote): an order fit (bssorder: the client puts it between Replace_Value's guard 0xBF32A4 and Find_Value_Tag's 0xBF32B8, 7 entries; 2 of 176 names fit)





































// 0x8331E0: the first value tag of text replaced by value, false when text has none (no caller in the client)
bool Replace_Value(std::string &text, float value)  // NAME 3 agree qwen+sonnet: what it does
{
	int match_start = text.find(Percent_Tag);	// NAME 2 builder
	FAIL_IF(match_start == std::string::npos) return(false);



	int match_end = text.find('%', match_start + 1);
	FAIL_IF(match_end == std::string::npos) return(false);
	static int tag_length = Percent_Tag.length();	// NAME 2 builder
	std::string tag = text.substr(match_start, match_end - match_start + 1);
	std::string format_end = tag.substr(tag_length);	// NAME 3 agree qwen+sonnet
	std::string format = std::string("%") + format_end.substr(0, format_end.length() - 1);
	char buffer[32];
	sprintf(buffer, format.c_str(), value);
	std::string value_text = buffer;
	bool replaced = Replace_Tag(text, tag, value_text);	// NAME 3 agree qwen+sonnet: what it holds
	return(replaced);
}























// 0x833880 (match a pair: its implicit constructor inlined leaves the strings' 0x603BB0 out of line)
// Text's first value tag and its printf format ("%0.1f" when the tag has no end), empty strings when text has none;
// static, so the client emits it after Fill_Values, its caller
static std::pair<std::string, std::string> Find_Value_Tag(const std::string &text)  // NAME 3 agree qwen+sonnet: what it does
{
	static int tag_length = Percent_Tag.length();	// NAME 2 builder
	std::pair<std::string, std::string> match;	// NAME 3 agree qwen+sonnet: the tag and its format

	int match_start = text.find(Percent_Tag);	// NAME 2 builder
	if (match_start == std::string::npos) {
		return(match);
	}
	int match_end = text.find('%', match_start + 1);
	FAIL_IF(match_end == std::string::npos) {
		match.first.substr(match_start);
		match.second = "0.1f";
		return(match);
	}
	match.first = text.substr(match_start, match_end - match_start + 1);
	std::string format_end = match.first.substr(tag_length); match.second = std::string("%") + format_end.substr(0, format_end.length() - 1);	// NAME 3 agree qwen+sonnet: as Replace_Value's
	return(match);
}

















// 0x8335D0 (top-tested loop)
// Text with each value tag replaced by the next of values
std::string Fill_Values(const std::string &text, const std::vector<float> &values)  // NAME 3 agree qwen+sonnet [text 2, values 2]: what it does
{
	std::string result = text;
	std::vector<float>::const_iterator value_iterator = values.begin();
	for (; true;) {
		std::pair<std::string, std::string> match = Find_Value_Tag(result);	// NAME 3 agree qwen+sonnet
		if (match.first.empty()) {
			G_ASSERT(value_iterator == values.end());
			return(result);
		}

		char buffer[32];	// NAME 2 builder: sprintf's output at 0x83369B
		G_ASSERT(value_iterator != values.end());
		const std::pair<const char *, float> format_value(match.second.c_str(),	// NAME 2 builder: sprintf's format and value at 0x83368B and 0x83367E
			(value_iterator != values.end()) ? *value_iterator++ : 0.0f);	// device (D302): inline-layer, holds 0x8335D0 0x8342A0 0x8348B0 (the client keeps the value in st(0) from 0x83367E to the fstp at 0x83369F, as a plain sprintf argument would; that form and a float local lose all three, 2026-12-16)
		sprintf(buffer, format_value.first, format_value.second);
		std::string value_text = buffer;
		Replace_Tag(result, match.first, value_text);
	}
}

// 0x833D00
std::string EffectDescription::Get_Name_Text() const
{
	return(Fill_Values(Name, NameValues));
}

// 0x833D40
std::string EffectDescription::Get_Description() const
{
	return(Fill_Values(Description, DescriptionValues));
}
static std::string NameDescriptionSeparator("^");	// 0xBF32D8 (between a summary's name and description values)  // NAME 3 agree qwen+sonnet: what it is
static std::string ValueSeparator(",");				// 0xBF32C0 (after each value of a summary)  // NAME 3 agree qwen+sonnet: what it is
// 0x833FE0: the name values, then the description values, each followed by ValueSeparator
std::string EffectDescription::Get_Summary() const
{
	std::stringstream summary;	// NAME 1 [summary, it, value, out]: neutral
	std::vector<float>::const_iterator it;
	for (it = NameValues.begin(); it != NameValues.end(); ++it) {
		float value = *it;
		std::ostream &out = summary << value;
		out << ValueSeparator.c_str();
	}
	summary << NameDescriptionSeparator.c_str();
	for (it = DescriptionValues.begin(); it != DescriptionValues.end(); ++it) {
		float value = *it;
		std::ostream &out = summary << value;
		out << ValueSeparator.c_str();
	}
	return(summary.rdbuf()->str());
}




// Each value from its string
inline void Set_Values(const std::vector<std::string> &strings, std::vector<float> &values)  // NAME 3 agree qwen+sonnet: what it does
{
	G_ASSERT(strings.size() == values.size());
	std::vector<float>::iterator value = values.begin();
	for (std::vector<std::string>::const_iterator it = strings.begin(); it != strings.end() && value != values.end(); ++it, ++value) {
		*value = atof(it->c_str());
	}
}







// 0x8342A0: the values from a Get_Summary string
void EffectDescription::Set_Summary(const std::string &summary)  // NAME 2 builder [summary 2]
{
	std::vector<std::string> name_and_description;
	Split_String(name_and_description, summary, NameDescriptionSeparator);
	FAIL_IF(name_and_description.size() != 2) return;
	const std::string &name_values = name_and_description[0];	// NAME 1 [name_values, description_values]: what they hold
	const std::string &description_values = name_and_description[1];
	std::vector<std::string> name_value_strings;
	std::vector<std::string> description_value_strings;
	Split_String(name_value_strings, name_values, ValueSeparator);
	Split_String(description_value_strings, description_values, ValueSeparator);




	G_ASSERT(name_value_strings.size() == NameValues.size());
	G_ASSERT(description_value_strings.size() == DescriptionValues.size());
	Set_Values(name_value_strings, NameValues);
	Set_Values(description_value_strings, DescriptionValues);
}

/*
**	Reconstruction notes
**
**	The object: EffectDescription in source order 0x8320D0-0x8342A0 with the statics' initialisers after their
**	definitions, then its template and <sstream> instances and <xlocale>'s guarded statics 0x834CB0. ItemEffectClass
**	(0x834D30 on) is another object, item_effect.cpp: it calls the constructor and Get_Size this object inlines.
**	The names NameValues, DescriptionValues, match_start, match_end, value_iterator, values, strings, name_and_description, name_value_strings, description_value_strings and summary_strings are
**	the asserts'. 0x832E00 (between Read and Set_Name, no caller and no reference in the client) is the constructor
**	of a text with its values, a struct this file defines; Find_Value_Tag 0x833880 builds its result in a pair local
**	(the client calls the strings' allocator constructor 0x603BB0 from the pair's inlined default constructor).
*/
