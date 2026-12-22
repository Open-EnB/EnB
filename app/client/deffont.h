// Earth & Beyond client (reconstruction): app\client\deffont.h (PROVISIONAL file name: the client names only
// deffont.cpp). deffont.cpp's built-in font, the font files of styles 1..4, fontpal.pcx's palette and remaps.
#ifndef DEFFONT_H
#define DEFFONT_H

class ConvertClass;
class PaletteClass;
class WWFontClass;

enum {
	STYLE_COUNT = 5,																// NAME 1 [STYLE_COUNT]: FontData's 5 entries (0x683940's loop)
	REMAP_COUNT = 27																// NAME 1 [REMAP_COUNT]: Remaps' 27 entries (0x683940's loop)
};

extern unsigned char DefaultFontData[0x16F2];	// NAME 3 agree qwen+sonnet
extern char const * FontNames[STYLE_COUNT];
extern void * FontData[STYLE_COUNT];
extern unsigned char * Remaps[REMAP_COUNT];
extern int RemapSizes[REMAP_COUNT];
extern ConvertClass * Converter;
extern PaletteClass RemapPalette;	// NAME 2 builder: order-fit (bssorder, 6 variables), fontpal.pcx's palette; was Palette
extern WWFontClass DefaultFont;
extern char Default_Palette[768];	// NAME 3 agree qwen+sonnet; was Unknown_B8F870

void Unknown_6832C0(void);															// NAME 1 [Unknown_6832C0]: deffont.cpp's start-up ('!FontData[style]')
void Unknown_683940(void);															// NAME 1 [Unknown_683940]: deffont.cpp's shut-down
void * Load_Alloc_Data(char const * filename);										// NAME 2 [Load_Alloc_Data]: Westwood's name for the whole-file load (wwlib's Load_Alloc_Data(FileClass &))
unsigned char * Unknown_683AC0(float val_norm, int type, unsigned char * remap);	// NAME 1 [Unknown_683AC0]: neutral (D10)
void Load_Default_Palette(void);	// NAME 5 thunk probable; was Unknown_684E00: loads fontpal.pcx into Default_Palette

#endif
