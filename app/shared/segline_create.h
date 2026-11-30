// Earth & Beyond client (reconstruction): app\Shared\segline_create.h (no string names it; beside
// segline_create.cpp, whose __FILE__ the client has). The holder of a segmented line that co.cpp's Unknown_6F51D0
// and galaxy_map_robj.cpp's Unknown_7B3F00 fill from an INI section.
#ifndef SEGLINE_CREATE_H
#define SEGLINE_CREATE_H

#include "ref_ptr.h"
#include "segline.h"

class INIClass;
class Vector3;

// 4 bytes: a RefCountPtr<SegmentedLineClass> (0x4983A0's FAIL_IF '!Line'); co.cpp's FAIL_IF '!segline' tests it
class SegmentedLineCreatorClass	// NAME 3 agree qwen+sonnet; was Unknown4981E0Class: neutral (D10)
{
public:
	SegmentedLineCreatorClass(bool create);										// 0x4981E0  // NAME 3 agree qwen+sonnet [create]: neutral
	SegmentedLineCreatorClass(const RefCountPtr<SegmentedLineClass> &line);		// 0x4982F0
	~SegmentedLineCreatorClass();													// 0x498320
	void Set_Line(const RefCountPtr<SegmentedLineClass> &line);		// 0x498350 (no caller)  // NAME 3 agree qwen+sonnet; was Unknown_498350: neutral (D10)
	void Load_From_INI(INIClass *ini, const char *section, float scale, const Vector3 &hsv_shift);	// 0x4983A0  // NAME 3 agree qwen+sonnet [hsv_shift 1 neutral]; was Unknown_4983A0: EA's Recolor argument
	void Load_From_INI(INIClass *ini, const char *section, float scale, float *hsv) { Load_From_INI(ini, section, scale, *(Vector3 *)hsv); }	// co.cpp's form	// NAME 3 agree qwen+sonnet; was Unknown_4983A0

	bool operator!() const { return(!Line); }
	RefCountPtr<SegmentedLineClass> Line;									// +0x00  // NAME 2 builder [Line]: the FAIL_IF '!Line'
};

#endif
