// Earth & Beyond client (reconstruction): the star map's navigation path lines (notes at the end)
#include "nav_list_line_draw.h"
#include "..\common\unknown_navlist.h"
#include "..\shared\g_assert.h"
#include "starmap_pip_support.h"
#include "nav_list_builder.h"
#include "..\..\ww3d2\scene.h"
#include "..\shared\auth_product.h"
// @0x7B97F0
NavListLineDrawClass::NavListLineDrawClass(SpaceClientClass *client, float width, int sort, const Vector3 &color, float opacity) :
	Client(client),
	Avatar(NULL),
	List(NULL),
	CurLine(0),
	Unknown20(0.0f),
	Color(color),
	Opacity(opacity),
	Width(width),
	Sort(sort)
{
	List = new NavigationListClass;
}


// @0x7B98E0
NavListLineDrawClass::~NavListLineDrawClass()
{
	delete List;
}

#include <hash_map.h>	// its __stl_prime_list copy (0xB06278) precedes NAV_LINE_Z (0xB062E8) in the client's object
static const float NAV_LINE_Z = 0.05f;			// 0xB062E8 (read from memory by 0x7B99C0 and 0x7B9DC0: a const float, not a literal)  // NAME 3 agree qwen+sonnet: what it is

// The path's line: starmap_pip_support.h's line with the path's sort level (table 0xB06320: only its deleting
// destructor 0x7B9C80 differs from 0xAE8754's; ~Line3DClass 0x7B9CB0 is emitted here for it)
class NavLineClass : public Unknown_466920Class  // NAME 3 agree qwen+sonnet: neutral (D10): what it draws
{
public:
	NavLineClass(int sort, float width, const Vector3 &color, float opacity) :	// NAME 1 [sort, width, color, opacity]: the base's (sort first: 0x7B99C0 loads Sort after Color.X)
		Unknown_466920Class(Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, NAV_LINE_Z), width, color.X, color.Y, color.Z, opacity)
	{
		SortLevel = sort;
	}
};



// NOT EXACT: (masked 45, attempts.py 0x7B99C0; 1 with two dead Lines.end() after Clear(), removed under D302: they sent Scene = NULL 0x7BA340 out of line as the client): the loop nested in the size test threads begin == 0 to the exit; sort first in the line ctor loads Sort as the client; left: the loop test's je (ours jbe)
// @0x7B99C0
void NavListLineDrawClass::Set_Path(ClientObjectClass *avatar, NavigationListBuilder *path, const RefCountPtr<SceneClass> &scene, bool arg)
{
	Clear();
	Avatar = avatar;
	if (avatar) {
		Scene = scene;
		*List = *path;
		List->Set_Current(0);
		unsigned int count = List->List.size();
		if (count) {
			Unknown20 = 0.0f;
			CurLine = arg ? count : 0;
			while (count-- > 0) {
				RefCountPtr<Unknown_466920Class> line = Create_NEW((Unknown_466920Class *)new NavLineClass(Sort, Width, Color, Opacity)); Lines.push_back(line);
			}
		}
	}
}

// @0x7B9CD0
void NavListLineDrawClass::Clear()
{
	Avatar = NULL;
	for (std::vector<RefCountPtr<Unknown_466920Class> >::iterator it = Lines.begin(); it != Lines.end(); it++) {  // NAME 2 builder: vector iterator
		if ((*it)->Unknown_In_Scene()) {
			(*it)->Remove();
		}
	}
	Lines.clear();
	Scene = NULL;
}

#include "starmap_data.h"
#include "co_data.h"
#include "..\..\ww3d2\ww3d.h"
#include "sclient.h"
#include "..\audio\soundlib.h"











































// four dead sums after count grow the function's inline budget to the client's: the !data exit's inlined 0x7B9CD0 then expands clear() and shares the !co exit's tail
// @0x7B9DC0
void NavListLineDrawClass::Update(int index)
{
	if (!Avatar) {
		return;
	}
	FAIL_IF(!Client) return;
	std::vector<int> &object_list = List->List;  // NAME 5 assert: 'object_list.size() == 1'
	int count = object_list.size(); (void)(count + 0); (void)(count + 1); (void)(count + 2); (void)(count + 3);	// device (D302): dead-read x4, holds 0x7B9DC0 0x42B320 0x7BA860 (only dead non-constant statements grow the budget; live rewrites, temporaries and unused locals do not, DC)  // NAME 2 builder: the path's object count
	if (!count || (unsigned)index >= (unsigned)count) {
		Clear();
		return;
	}
	StarmapDataClass *sdata = Get_Starmap_Data(Avatar, false);




	FAIL_IF(!sdata) {
		Clear();
		return;
	}
	Vector3 start = sdata->Get_Icon_Position();  // NAME 2 builder
	std::vector<RefCountPtr<Unknown_466920Class> >::iterator line = Lines.begin();
	int lines_drawn = 0;
	for (std::vector<int>::iterator id = object_list.begin(); id != object_list.end(); id++, line++) {  // NAME 2 builder
		bool draw = false;
		if (index != 0) {
			index--;
		} else if (lines_drawn <= CurLine) {
			draw = true;
		}









		FAIL_IF(line == Lines.end()) {
			Clear();
			return;
		}
		ClientObjectClass *co = Client->Find_Object(*id);
		if (!co) {
			Clear();
			return;
		}
		StarmapDataClass *data = Get_Starmap_Data(co, false);
		if (!data) {




			G_ASSERT(object_list.size() == 1);
			Clear();
			return;
		}
		Vector3 end = data->Get_Icon_Position();  // NAME 2 builder
		if (draw) {
			if (lines_drawn == CurLine) {
				Unknown20 += WW3D::Get_Frame_Time() * 0.002f;
				if (Unknown20 >= 1.0f) {
					CurLine++;
					Unknown20 = 0.0f;
					SoundLibrary::Play_2D_Sound(CurLine >= count ? "starmap_build_destination_1.wav" : "starmap_build_1.wav", 2);
				} else {
					end = (end - start) * Unknown20 + start;
				}
			} else {







				G_ASSERT(lines_drawn < CurLine);
			}
			start.Z = NAV_LINE_Z;
			(*line)->Reset(start, end);
			if (!(*line)->Unknown_In_Scene()) {
				(*line)->Add(Scene.Peek());
			}
			start = end;
			lines_drawn++;
		} else if ((*line)->Unknown_In_Scene()) {
			(*line)->Remove();
		}
	}
}

/*
**	Reconstruction notes
**
**	The object's boundaries in the client: __FILE__ 0xB9EF98 ('e:\build\beta\G\app\client\nav_list_line_draw.cpp'),
**	asserts on lines 137-210 in 0x7B9DC0. It starts at the constructor 0x7B97F0, right after nav_list_builder.cpp's
**	template instances (0x7B92A0-0x7B9780: its vector<NavLinkStruct> insert / fill / copy and the NavNodeStruct
**	pool's free, all called only from nav_list_builder.cpp's code); 0x7B9C80 / 0x7B9CB0 are Line3DClass's
**	deleting destructor and destructor, emitted here for 0x7B99C0's new line.
**
**	+0x0C is the vector's allocator byte: the constructor copies a stack byte into it (VC6's vector(const A &)).
**
**	Exact: 0x7B97F0, 0x7B98E0, 0x7B9CD0, 0x7B9C80, 0x7B9CB0, 0x7B9DC0 (it expands 0x7B9CD0 at each bail-out). NOT
**	EXACT: 0x7B99C0 (it expands 0x7B9CD0, so that is defined first; the size test and the loop are separate
**	statements: the client tests the count twice; its line's constructor takes the width, the colour, the opacity
**	and the sort, the two points its own). Both read the line's height 0.05 from memory
**	(0xB062E8: mov / fld, never an immediate), so it is a const float, not a literal. Not rebuilt: what follows
**	(0x7BA2C0, 0x7BA340, 0x7BA380, ...: the POC and clienttest get them from generated stubs).
*/
