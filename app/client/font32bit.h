// Earth & Beyond client (reconstruction): app\client\font32bit.h (D24: paired with the client's font32bit.cpp).
// Font32Bit: a wwlib FontClass over a 4-bit-alpha SurfaceClass font image, Renegade's Font3DDataClass tables
// (font3d.cpp) with the spacing and the screen scale; fontdatabase.cpp's fonts (font32Ptr).
#ifndef FONT32BIT_H
#define FONT32BIT_H

#include "..\..\wwlib\font.h"
#include "..\..\wwlib\refcount.h"
#include "..\..\wwlib\ref_ptr.h"

class SurfaceClass;

class Font32Bit : public FontClass, public RefCountClass  // NAME 5 thunk confirmed
{
	public:
		Font32Bit(void);															// 0x6BBD50, no caller
		Font32Bit(const char * font_name, int spacing, float scale);				// 0x6BBAC0
		// the implicit destructor: 0x6BBCC0 (deleting 0x6BBC90)

		virtual int Char_Pixel_Width(char c) const;									// 0x6BCC40
		virtual int String_Pixel_Width(char const * str) const;					// 0x6BCBB0  // NAME 5 thunk confirmed [str 5 assert]: FAIL_IF(!str)
		virtual int Get_Width(void) const { return(CharWidthTable['H']); }			// 0x6BBC20
		virtual int Get_Height(void) const { return(CharHeight); }					// 0x6BBC40
		virtual Point2D Print(char const * string, ::Surface & surface, Rect const & cliprect, Point2D const & point, ConvertClass const & converter, unsigned char const * remap = NULL) const;	// 0x6BCC70 (does nothing)
		virtual int Set_XSpacing(int x);											// 0x6BCED0
		virtual int Set_YSpacing(int y);											// 0x6BCF00

		virtual int Get_Line_Spacing(void) const { return(CharHeight + YSpacing); }	// 0x6BBC60  // NAME 2 [Get_Line_Spacing]: the height plus YSpacing
		virtual float Get_Text_Width(const char * text, float screen_width);		// 0x6BCCE0  // NAME 2: String_Pixel_Width scaled to the screen width
		virtual float Get_Char_Width(char c, float screen_width);					// 0x6BCD20  // NAME 3 agree qwen+sonnet: Char_Pixel_Width, scaled
		virtual float Get_Char_Height(float screen_height);							// 0x6BCD60  // NAME 2 [Get_Char_Height]: Get_Height scaled to the screen height (not Get_Height: VC6 groups the overload next to it)
		virtual float Get_Line_Height(float screen_height);						// 0x6BCDA0  // NAME 2: Get_Line_Spacing, scaled

		SurfaceClass * Peek_Surface(void);														// 0x6BC930 (out of line, no caller in the client)  // NAME 2 [Peek_Surface]: Westwood's Peek_ style
		void Print_String(char const * str, SurfaceClass * dest);				// 0x6BC950 (FontSys 0x6D8DC0)  // NAME 5 thunk probable [str 1, dest 2] ; was Print_To_Surface
		void Update_Resolution(void);												// 0x6BCDE0, inlined into Load_Font_Image  // NAME 5 thunk confirmed: ?Update_Resolution@Font32Bit@@QAEXXZ on the order (public); was Update_Screen_Resolution (ScreenWidth / ScreenHeight from WW3D)

	friend class FontSys; protected:	// (FontSys stores XSpacing itself: Change_Text 0x6CDBC0's written-out print sites)
		private: void Minimize_Font_Image(SurfaceClass * surface); protected:								// 0x6BBE20, no caller (font3d.cpp's name, NAME 4)  // NAME 5 thunk confirmed [surface 2]
		private: void Make_Proportional(SurfaceClass * surface); protected:							// 0x6BC120  // NAME 5 thunk probable [surface 2]: font3d.cpp's name
		private: bool Load_Font_Image(const char * filename); protected:								// 0x6BC3A0 (font3d.cpp's name, NAME 4)  // NAME 5 thunk confirmed [filename 2]

		RefCountPtr<SurfaceClass> FontSurface;											// +0x0C  // NAME 3 agree qwen+sonnet; was Surface: the font image
		float UOffsetTable[256];													// +0x10 (font3d.cpp's names)
		float VOffsetTable[256];													// +0x410
		float UWidthTable[256];														// +0x810
		float VHeight;																// +0xC10
		float Scale;																// +0xC14  // NAME 3 agree qwen+sonnet: Scale%d
		float ScreenWidth;															// +0xC18  // NAME 3 agree qwen+sonnet: 640 until Update_Resolution
		float ScreenHeight;															// +0xC1C  // NAME 3 agree qwen+sonnet: 480 until Update_Resolution
		unsigned char CharWidthTable[256];											// +0xC20
		unsigned char CharHeight;													// +0xD20
		int YSpacing;																// +0xD24  // NAME 3 agree qwen+sonnet: Set_YSpacing's
		public: int XSpacing;																// +0xD28 (public: FontSys's print sites store it from MinXSpacing, 0x6CDBC0)  // NAME 3 agree qwen+sonnet: Set_XSpacing's
		int MinXSpacing;																// +0xD2C  // NAME 3 agree qwen+sonnet; was MinSpacing: Spacing%d, Set_XSpacing's lower bound
};

#endif
