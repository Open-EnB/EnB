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
	NavLineClass(int sort, const Vector3 &start, const Vector3 &end, float width, const Vector3 &color, float opacity) :	// NAME 2 builder [sort 2, start 2, end 2, width 2, color 2, opacity 2]: 0x7B9B44 passes both points to the base, 0x7B9B5D stores Sort
		Unknown_466920Class(start, end, width, color.X, color.Y, color.Z, opacity)
	{
		SortLevel = sort;
	}
};

// @0x7B99C0
void NavListLineDrawClass::Set_Path(ClientObjectClass *avatar, NavigationListBuilder *path, const RefCountPtr<SceneClass> &scene, bool arg)
{
	Clear();
	Avatar = avatar;
	if (avatar) {
		Scene = scene;
		*List = *path;
		List->Set_Current(0);
		unsigned int count = List->List.size();	// NAME 2 builder: one line per path entry
		if (0 < count) {
			Unknown20 = 0.0f;
			CurLine = arg ? count : 0;
			while (count--) {
				RefCountPtr<Unknown_466920Class> line = Create_NEW(	// NAME 2 builder: new path segment
					(Unknown_466920Class *)new NavLineClass(Sort, Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, NAV_LINE_Z),
						Width, Color, Opacity));
				Lines.push_back(line);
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
**	Exact: 0x7B97F0, 0x7B98E0, 0x7B99C0, 0x7B9C80, 0x7B9CB0, 0x7B9CD0, 0x7B9DC0.
**	Set_Path and Update both expand Clear. In Set_Path the two Vector3 arguments leave Clear's Scene reset
**	as a call (0x7B9A20). The client tests the size at 0x7B9A94 and the countdown at 0x7B9AB3.
**	Set_Path and Update both read the line's height 0.05 from memory (0xB062E8).
*/
