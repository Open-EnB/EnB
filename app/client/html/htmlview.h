// Earth & Beyond client (reconstruction): app\client\html\htmlview.h. Notes at the end of htmlview.cpp.
#ifndef HTMLVIEW_H
#define HTMLVIEW_H

#include "..\..\..\wwlib\dsurface.h"
#include "tagset.h"
#include "image\gifload.h"

// 0x210 bytes; the view's Links (0x770860 builds one on its stack and looks them up by Name). Its destructor
// 0x770430 is called out of line by Clear.
class HtmlBlockClass;
struct HtmlItemStruct;

struct HtmlLinkStruct  // NAME 1: element of the view's +0x14 list
{
	ArrayList<char> Data;  // +0x000  // NAME 2: Add_Data appends to it and keeps it NUL-terminated
	char Name[257];  // +0x00C  // NAME 2: 0x770860 compares it with its first argument
	char MimeType[257];  // +0x10D  // NAME 3 agree qwen+sonnet: 0x770860's second argument copied in (0x76E9D0 passes Get_Mime_Type's result; Parse compares it with "image/gif") (257: the copy in 0x7789F0 moves 0x40 dwords and a byte)
	~HtmlLinkStruct(void) {}  // NAME 2 builder: the struct's; 0x770430, user-declared: the client emits it between Clear 0x7702A0 and Open 0x770460; the implicit one comes after Add_Data
};

class HTMLViewer  // NAME 5 thunk confirmed
{
public:
	enum HitType {	// NAME 2 builder: values written through Hit_Test's type argument
		HIT_NORMAL = 1,	// NAME 2 builder: no link at the point (0x77736F and 0x7773B7)
		HIT_LINK = 2	// NAME 2 builder: Anchor.HREF found (0x7773A3)
	};

	HTMLViewer(void);  // 0x76FFD0
	~HTMLViewer(void);  // 0x7701D0

	bool Clear(void);  // 0x7702A0  // NAME 2: Links and Blocks emptied (the blocks deleted)
	bool Open(char *url);  // 0x770460  // NAME 2: Clear, url kept, handed to the loader
	bool Set_Loader(HtmlLoaderClass *loader);  // 0x770640
	bool Update(void);  // 0x770660  // NAME 3 agree qwen+sonnet: polls the loader; returns and clears Dirty
	bool Set_Surface(DSurface *surface);  // 0x770690  // NAME 3 agree qwen+sonnet: Surf = surface, then Layout
	bool Clear_Links(void);  // 0x7706B0
	bool Clear_Blocks(void);  // 0x770720
	bool Add_Data(char *name, char *mimetype, char *data, int length, bool render);  // 0x770860  // NAME 2: appends to the link named name (made with mimetype if missing; 0x76E9D0 passes Get_Mime_Type's result); render: Layout and Render
	void Layout(void);  // 0x770C70  // NAME 3 agree qwen+sonnet: one block the surface's size for Url's link, then Parse
	int Parse(HtmlLinkStruct *link, HtmlBlockClass *block, int offset);  // 0x7710D0  // NAME 2: lays link's data out from offset into block (a cell recursively); returns the characters it used (to its </td>)
	bool Add_Text(HtmlBlockClass *block, char *cptr_in, int maxlength, int maxwidth, int unknown);  // 0x7759E0  // NAME 3 agree qwen+sonnet: lays text out in lines of items (asserts 'maxlength > 0', 'cptr_in')
	bool Render(int scrollx, int scrolly, int x, int y, int width, int height);  // 0x7761E0  // NAME 2: draws every block clipped to the rectangle
	bool Draw_Block(HtmlBlockClass *block, int x, int y, int width, int height);  // 0x776390  // NAME 3 agree qwen+sonnet: the background (BackgroundPointer image tiles or BackgroundColorref) and the visible items
	bool Draw_Item(HtmlBlockClass *block, HtmlItemStruct *item, int offx, int offy, int clipx, int clipy, int clipw, int cliph);  // 0x7767A0  // NAME 3 agree qwen+sonnet: by its Type: Text (wrapped TextOut), HR / Table / Cell (bevels), LI (a filled box), Image
	char *Click(int x, int y, int unknown);  // 0x776FC0  // NAME 2: opens the 'Anchor.HREF' of the item under x, y
	char *Hit_Test(int x, int y, int *type, int *index);  // 0x7772C0  // NAME 3 agree qwen+sonnet: the item under x, y: its index, its href (type 2) or none (1)
	private: bool Find_Link_By_Name(char *name, HtmlLinkStruct **link); public:  // 0x777420  // NAME 5 thunk probable [name 2, link 2] ; was Find_Link
	bool Find_Image(char *name, ImageLoader **image);  // NAME 2 builder [name 2, image 2]: 0x7774F0
	int Get_Unknown13C(void);  // 0x7775B0
	int Get_Unknown138(void);  // 0x7775D0
	char *Get_Title(void);  // 0x7775F0  // NAME 3 agree qwen+sonnet: the first block's 'Title' attribute, else ""

	void Draw_Bevel(int x, int y, int width, int height, int clipx, int clipy, int clipw, int cliph, int thickness, bool raised);  // 0x777630
	private: void Render_Line(int x1, int y1, int x2, int y2, int clipx, int clipy, int clipw, int cliph, int color, int alpha); public:  // 0x7777C0  // NAME 5 thunk probable [x1 1, y1 1, x2 1, y2 1, clipx 2, clipy 2, clipw 2, cliph 2, color 2, alpha 2] ; was Draw_Line
	void Draw_Line_32(int x1, int y1, int x2, int y2, int clipx, int clipy, int clipw, int cliph, int color, int alpha);  // 0x7778E0
	private: void Render_Line_24(int x1, int y1, int x2, int y2, int clipx, int clipy, int clipw, int cliph, int color, int alpha); public:  // 0x777EC0  // NAME 5 thunk probable [x1 1, y1 1, x2 1, y2 1, clipx 2, clipy 2, clipw 2, cliph 2, color 2, alpha 2] ; was Draw_Line_24
	void Draw_Line_16(int x1, int y1, int x2, int y2, int clipx, int clipy, int clipw, int cliph, int color, int alpha);  // 0x777EE0

	DSurface *Surf;  // +0x000  // NAME 2: Set_Surface; Lock / Stride / Get_Width / Get_Height, GetDC (HV1's UnknownHtmlDrawClass)
	HtmlLoaderClass *Loader;  // +0x004  // NAME 3 agree qwen+sonnet: Set_Loader
	typedef ArrayList<HtmlBlockClass *> BlockList;	// NAME 2 builder: Blocks and Parse's rowcells
	BlockList Blocks;  // +0x008  // NAME 3 agree qwen+sonnet: owned (Clear deletes them)
	ArrayList<HtmlLinkStruct> Links;  // +0x014  // NAME 1
	ArrayList<ImageLoader *> Images;  // +0x020  // NAME 3 agree qwen+sonnet: Find_Image
	bit8 Dirty;  // +0x02C  // NAME 2: Update returns and clears it (a byte tested, not a bool)
	char Url[259];  // +0x02D  // NAME 2: Open's strcpy; 259 bytes up to +0x130
	int ScrollX;  // +0x130  // NAME 3 agree qwen+sonnet: Render's first argument (also given to the first block's Set_X); zeroed by Clear
	int ScrollY;  // +0x134  // NAME 3 agree qwen+sonnet: Render's second argument; zeroed by Clear
	int Unknown138;  // +0x138  // set to 1000 by 0x776390
	int Unknown13C;  // +0x13C  // set to 4000 by 0x776390
};

#include "unknown_htmlblock.h"	// HtmlBlockClass: behind the viewer, whose lists the client instantiates before the block's ArrayList<HtmlItemStruct *> (0x778CF0, 0x779120)

#endif
