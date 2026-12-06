// Earth & Beyond client (reconstruction): app\shared\lookup_table.cpp. Notes at the end of the file.
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include "..\shared\g_assert.h"
#include "lookup_table.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwlib\inisup.h"

#include "unknown_4fac20.h"

static RefCountPtr<LookupTableSetClass> _LookupTables;	// 0xBE566C (file-static: its release has the client's register form)

// The self-test's samples (TestFloor, TestCeiling, TestClosest and TestInterpolated in the ini)
static float Test_Indices[9] = { -1.0f, 0.0f, 1.0f, 2.0f, 10.0f, 11.0f, 17.0f, 23.0f, 40.0f };	// 0xB75240  // NAME 3 agree qwen+sonnet; was sample_indices: what it holds
static float floor_output[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 10.0f, 10.0f, 10.0f, 20.0f, 30.0f };		// 0xB75264
static float ceiling_output[9] = { 0.0f, 0.0f, 10.0f, 10.0f, 10.0f, 20.0f, 20.0f, 30.0f, 30.0f };	// 0xB75288
static float closest_output[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 10.0f, 10.0f, 20.0f, 20.0f, 30.0f };	// 0xB752AC
static float interpolated_output[9] = { 0.0f, 0.0f, 1.0f, 2.0f, 10.0f, 11.0f, 17.0f, 23.0f, 30.0f };	// 0xB752D0
// Not the client's source (its sgistl form is unknown: P-L21-1, attempts row 0x71DCE0): the hashtable constructor flat gives the client's out-of-line hash_map() 0x4EE810 (reserve's size() inlined: the B form)
namespace std {
template<> inline hashtable<pair<std::string const, RefCountPtr<LookupTableClass> >, std::string, hash<std::string >, select1st<pair<std::string const, RefCountPtr<LookupTableClass> > >, equal_to<std::string >, allocator<RefCountPtr<LookupTableClass> > >::hashtable(size_type __n, const hasher &__hf, const key_equal &__eql) : _M_hash(__hf), _M_equals(__eql), _M_get_key(select1st<pair<std::string const, RefCountPtr<LookupTableClass> > >()), _M_buckets(), _M_num_elements(0) { const size_type __n_buckets = next_size(__n); _M_buckets.reserve(__n_buckets); _M_buckets.insert(_M_buckets.end(), __n_buckets, (_Node *)0); _M_num_elements = 0; }
}











void LookupTableManagerClass::Init(const std::string &filename)
{
	_LookupTables = LookupTableSetClass::Load(filename);
	FAIL_IF(!_LookupTables) return;

	RefCountPtr<LookupTableClass> floor = Get_Table("TestFloor");
	RefCountPtr<LookupTableClass> ceiling = Get_Table("TestCeiling");
	RefCountPtr<LookupTableClass> closest = Get_Table("TestClosest");
	RefCountPtr<LookupTableClass> interpolate = Get_Table("TestInterpolated");










	for (int sample_index = 0; sample_index < 9; sample_index++) {
		float index = Test_Indices[sample_index];
		G_ASSERT(floor->Lookup(index) == floor_output[sample_index]);
		G_ASSERT(ceiling->Lookup(index) == ceiling_output[sample_index]);
		G_ASSERT(closest->Lookup(index) == closest_output[sample_index]);
		G_ASSERT(interpolate->Lookup(index) == interpolated_output[sample_index]);
	}
}

void LookupTableManagerClass::Shutdown()
{
	_LookupTables = 0;
}





float LookupTableManagerClass::Lookup(const std::string &name, float index)
{
	FAIL_IF(!_LookupTables) return 0;
	return _LookupTables->Lookup(name, index);
}


RefCountPtr<LookupTableClass> LookupTableManagerClass::Get_Table(const std::string &name)
{
	FAIL_IF(!_LookupTables) return 0;
	return _LookupTables->Get(name);
}


RefCountPtr<LookupTableSetClass> LookupTableSetClass::Load(const std::string &filename)
{
	INIClass ini;
	FAIL_IF(!ini.Load(filename.c_str())) return 0;

	RefCountPtr<LookupTableSetClass> tables = Create_NEW(new LookupTableSetClass);
	for (INISection *section = ini.Get_Section_List().First_Valid(); section != 0; section = section->Next_Valid()) {

		INIEntry *type_entry = section->Find_Entry("Type");
		FAIL_IF(!type_entry) continue;

		FAIL_IF(!type_entry->Entry) continue;

		RefCountPtr<LookupTableClass> table = LookupTableClass::Create(type_entry->Value, section);
		FAIL_IF(!table) continue;

		tables->Tables[std::string(section->Section)] = table;
	}
	return tables;
}

LookupTableSetClass::LookupTableSetClass()
{
}


LookupTableSetClass::~LookupTableSetClass()
{
	Tables.clear();
}


float LookupTableSetClass::Lookup(const std::string &name, float index)
{
	std::hash_map<std::string, RefCountPtr<LookupTableClass> >::iterator find = Tables.find(name.c_str());
	FAIL_IF(find == Tables.end()) return 0;
	return (*find).second->Lookup(index);
}





RefCountPtr<LookupTableClass> LookupTableSetClass::Get(const std::string &name)
{
	std::hash_map<std::string, RefCountPtr<LookupTableClass> >::iterator find = Tables.find(name.c_str());
	FAIL_IF(find == Tables.end()) return 0;
	return (*find).second;
}




// Type=continuous: Values=v0,v1,...; Lookup(i) is Values[(int)i] (vtable 0xAEC788, 0x18 bytes)
class ContinuousLookupTable : public LookupTableClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	static RefCountPtr<LookupTableClass> Create(const std::string &values)	// 0x4ED660  // NAME 2 [values 2]: what it does
	{
		std::vector<std::string> strings;  // NAME 2 builder
		Split_String(strings, values, std::string(","));
		FAIL_IF(strings.empty()) return 0;
		RefCountPtr<ContinuousLookupTable> table = Create_NEW(new ContinuousLookupTable);  // NAME 2 builder
		std::vector<float> &vals = table->Values;  // NAME 2 builder
		vals.resize(strings.size());
		int index = 0;  // NAME 2 builder
		std::vector<std::string>::iterator it = strings.begin();  // NAME 2 builder
		while (it != strings.end()) {
			float value = (float)atof((*it).c_str());  // NAME 2 builder
			vals[index++] = value;
			++it;
		}
		return table;
	}








	virtual float Lookup(float index) const	// 0x4ED9A0  // NAME 5 [index 2]: thunk order confirmed, binary.md 5.11
	{
		FAIL_IF(index < 0) return Values[0];
		if (index >= (int)Values.size()) {
			return Values.back();
		}
		return Values[(int)index];
	}

	virtual ~ContinuousLookupTable() {}	// 0x4EDA70  // NAME 2 builder

	std::vector<float> Values;	// +0x08  // NAME 3 agree qwen+sonnet: the ini key
};

// One index=value entry of a sampled table. The empty default constructor makes it a non-POD: std::sort's
// _Median (0x4EFCD0) returns it through memory (lea ecx, slot; one copy), not in edx:eax
struct LookupSampleStruct  // NAME 2: what it holds (8 bytes)
{
	LookupSampleStruct() {}  // NAME 2 builder
	float Index;																						// +0x00  // NAME 3 agree qwen+sonnet: what it holds
	float Value;																						// +0x04  // NAME 3 agree qwen+sonnet: what it holds
};

static bool Compare_Samples(const LookupSampleStruct &a, const LookupSampleStruct &b)	// NAME 3 agree qwen+sonnet [a 2, b 2]: what it does
{
	return a.Index < b.Index;
}










// The sampled tables' base: the section's index=value entries sorted by index, duplicates removed
// (vtable 0xAEC7B8, its Lookup a pure virtual; 0x18 bytes)
class SampledLookupTableClass : public LookupTableClass  // NAME 2: what it holds
{
public:
	// Exact with the atof result in a float local stored into the sample just before push_back: the client stores it after pushing push_back's arguments (night 2026-11-28 lever 3)
	SampledLookupTableClass(INISection *section)	// 0x4EDBE0  // NAME 2 builder [section 2]
	{
		for (INIEntry *entry = section->EntryList.First_Valid(); entry != 0; entry = entry->Next_Valid()) {  // NAME 2 builder
			if (stricmp(entry->Entry, "Type") != 0) {
				LookupSampleStruct sample;  // NAME 2 builder
				sample.Index = (float)atoi(entry->Entry);
				float value = (float)atof(entry->Value);  // NAME 2 builder
				sample.Value = value; Samples.push_back(sample);
			}
		}
		std::sort(Samples.begin(), Samples.end(), Compare_Samples);
		std::vector<LookupSampleStruct>::iterator it = Samples.begin();  // NAME 2 builder
		while (it != Samples.end()) {
			float previous_index = (*it).Index;  // NAME 2 builder
			float previous_value = (*it).Value;  // NAME 2 builder
			++it;
			while (it != Samples.end() && (*it).Index == previous_index) {
				float current_value = (*it).Value;  // NAME 2 builder
				G_ASSERT(current_value == previous_value);
				Samples.erase(it);
			}
		}
	}

	virtual ~SampledLookupTableClass() {}	// 0x4EDE90  // NAME 2 builder

protected:
	void Find_Samples(float index, LookupSampleStruct &lower, LookupSampleStruct &upper) const	// inline  // NAME 2 [index 2, lower 2, upper 2]: what it does
	{
		if (Samples.size() == 0) {
			LookupSampleStruct zero;  // NAME 2 builder
			zero.Index = 0;
			zero.Value = 0;
			lower = upper = zero;
			return;
		}
		std::vector<LookupSampleStruct>::const_iterator prev = Samples.begin();  // NAME 2 builder
		if ((*prev).Index > index) {
			lower = upper = *prev;
			return;
		}
		std::vector<LookupSampleStruct>::const_iterator next = prev + 1;  // NAME 2 builder
		while (next != Samples.end() && (*next).Index <= index) {
			prev = next;
			++next;
		}
		lower = *prev;
		if (next == Samples.end()) {
			upper = *prev;
		} else if ((*prev).Index == index) {
			upper = *prev;
		} else {
			upper = *next;
		}
	}

	std::vector<LookupSampleStruct> Samples;	// +0x08  // NAME 3 agree qwen+sonnet: what it holds
};

// Type=floor: the sample at or below the index (vtable 0xAEC7A8)
class FloorLookupTable : public SampledLookupTableClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	FloorLookupTable(INISection *section) : SampledLookupTableClass(section) {}  // NAME 2 builder [section 2]

	static RefCountPtr<LookupTableClass> Create(INISection &section)	// 0x4EDB00  // NAME 5 [section 2]: thunk order confirmed, binary.md 5.11
	{
		RefCountPtr<FloorLookupTable> table = Create_NEW(new FloorLookupTable(&section));  // NAME 2 builder
		return table;
	}

	virtual float Lookup(float index) const	// 0x4EDED0  // NAME 5 [index 2]: thunk order confirmed, binary.md 5.11
	{
		LookupSampleStruct lower;  // NAME 2 builder
		LookupSampleStruct upper;  // NAME 2 builder
		Find_Samples(index, lower, upper);
		return lower.Value;
	}
};

// Type=ceiling: the sample at or above the index (vtable 0xAEC7C8)
class CeilingLookupTable : public SampledLookupTableClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	CeilingLookupTable(INISection *section) : SampledLookupTableClass(section) {}  // NAME 2 builder [section 2]

	static RefCountPtr<LookupTableClass> Create(INISection &section)	// 0x4EE020  // NAME 5 [section 2]: thunk order confirmed, binary.md 5.11
	{
		RefCountPtr<CeilingLookupTable> table = Create_NEW(new CeilingLookupTable(&section));  // NAME 2 builder
		return table;
	}

	virtual float Lookup(float index) const	// 0x4EE100  // NAME 5 [index 2]: thunk order confirmed, binary.md 5.11
	{
		LookupSampleStruct lower;  // NAME 2 builder
		LookupSampleStruct upper;  // NAME 2 builder
		Find_Samples(index, lower, upper);
		return upper.Value;
	}
};

// Type=closest: the sample nearest to the index (vtable 0xAEC7D8)
class ClosestValueLookupTable : public SampledLookupTableClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	ClosestValueLookupTable(INISection *section) : SampledLookupTableClass(section) {}  // NAME 2 builder [section 2]

	static RefCountPtr<LookupTableClass> Create(INISection &section)	// 0x4EE2A0  // NAME 5 thunk probable [section 2]: what it does
	{
		RefCountPtr<ClosestValueLookupTable> table = Create_NEW(new ClosestValueLookupTable(&section));	// NAME 2: what it holds
		return table;
	}

	virtual float Lookup(float index) const	// 0x4EE380  // NAME 5 [index 2]: thunk order confirmed, binary.md 5.11
	{
		LookupSampleStruct lower;  // NAME 2 builder
		LookupSampleStruct upper;  // NAME 2 builder
		Find_Samples(index, lower, upper);
		if (index - lower.Index > upper.Index - index) {
			return upper.Value;
		}
		return lower.Value;
	}
};

// Type=interpolated: linear between the samples around the index (vtable 0xAEC7E8)
class InterpolatedLookupTableClass : public SampledLookupTableClass  // NAME 3 agree qwen+sonnet: the ini's type name
{
public:
	InterpolatedLookupTableClass(INISection *section) : SampledLookupTableClass(section) {}  // NAME 2 builder [section 2]

	static RefCountPtr<LookupTableClass> Create(INISection *section)	// 0x4EE550  // NAME 2 [section 2]: what it does
	{
		RefCountPtr<InterpolatedLookupTableClass> table = Create_NEW(new InterpolatedLookupTableClass(section));  // NAME 2 builder
		return table;
	}

	virtual float Lookup(float index) const	// 0x4EE630  // NAME 2 builder [index 2]
	{
		LookupSampleStruct lower;  // NAME 2 builder
		LookupSampleStruct upper;  // NAME 2 builder
		Find_Samples(index, lower, upper);
		if (lower.Index == upper.Index) {
			return lower.Value;
		}
		return ((index - lower.Index) / (upper.Index - lower.Index)) * (upper.Value - lower.Value) + lower.Value;
	}
};

















































RefCountPtr<LookupTableClass> LookupTableClass::Create(const std::string &type, INISection *section)
{
	if (stricmp(type.c_str(), "continuous") == 0) {
		INIEntry *value_strings_entry = section->Find_Entry("Values");
		FAIL_IF(!value_strings_entry) return 0;
		return ContinuousLookupTable::Create(std::string(value_strings_entry->Value));
	} else if (stricmp(type.c_str(), "floor") == 0) {
		return FloorLookupTable::Create(*section);
	} else if (stricmp(type.c_str(), "ceiling") == 0) {
		return CeilingLookupTable::Create(*section);
	} else if (stricmp(type.c_str(), "closest") == 0) {
		return ClosestValueLookupTable::Create(*section);
	} else if (stricmp(type.c_str(), "interpolated") == 0) {
		return InterpolatedLookupTableClass::Create(section);
	}










	G_ASSERT(0);
	return 0;
}


/*
**	Reconstruction notes
**
**	client.exe 0x4EC1F0-0x4F0080 (ini_manager.cpp's object ends with its _Construct 0x4EC040; money.cpp
**	follows): _LookupTables's initializer 0x4EC1F0 and destructor 0x4EC220 (a file-static RefCountPtr:
**	as a class static or an extern global its release compiles to the shorter form, file-static gives the
**	client's), Init 0x4EC260 with its self-test (the four Test* tables of the ini against the arrays
**	0xB75240-0xB752F0), Shutdown 0x4EC6B0, the two lookups 0x4EC710 / 0x4EC760, Load 0x4EC7D0, the set's
**	constructor 0x4ECC10 (inlined into Load, which calls the table's constructor 0x4EE810 out of line),
**	destructor 0x4ECE50 (exact since 51782f6's member destroy in libs/sgistl), Lookup 0x4ED0B0 (find inlined) and Get 0x4ED220 (find 0x4EEC20 called), the
**	factory 0x4ED390 (line 412), the continuous table 0x4ED660-0x4EDAD0, the sampled tables
**	0x4EDB00-0x4EE7D0 (the sort's comparison 0x4EDE30 sits inside the base constructor's window), then
**	the instances: RefCountPtr (Create_NEW 0x4EE9F0 / 0x4EEA50 / 0x4EEAE0, the destructors), vector<float>,
**	vector<LookupSampleStruct> (insert 0x4EF160), std::sort (0x4EFCD0, 0x4EFEE0, 0x4EFF50) and the SGI
**	table (bkt_num_key 0x4EF450 with the string hash 0x42DB00, find_or_insert 0x4EF8A0, resize
**	0x4EFA00). The asserts sit on the client's lines 38, 56-59, 74, 81, 89, 95, 97, 100, 121, 132, 147,
**	170, 229, 412 and 433 (D25). Init, Shutdown and the static Lookup have no caller in the client.
**	The five table classes are this file's own, their functions written in class: the client emits all of them behind
**	the factory 0x4ED390, their first caller, though their asserts (147-229) stand above its 412.
**	Forms: each Create through a named RefCountPtr of the derived class (Create_NEW's friend for the
**	base class would be found otherwise, and the client converts after); the sampled lookups share an
**	inline Find_Samples (the lower and upper samples, zero ones for an empty table: Floor, Ceiling,
**	Closest and Interpolated are its dead-code-eliminated copies); Closest compares
**	`index - lower.Index > upper.Index - index` (the client evaluates the lower distance first).
*/
