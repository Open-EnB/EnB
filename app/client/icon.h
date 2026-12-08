#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __ICON_H  // NAME 2 builder [icon.h]; was unknown_685e80.h: by convention from its class IconClass (thunk order) and its place in retail's object order (between fontsys_cursor and intrlist)
#define __ICON_H

class INIClass;
class TextureClass;

// An INI section's tooltip, user data and texture: the base of acticon.cpp's ActionIconClass (action.ini's
// 'Action%04d' sections, read by 0x6766E0). Table 0xAFC788 (one slot: the deleting destructor 0x685F40), 0x14 bytes.
class IconClass  // NAME 5 thunk confirmed; was Unknown_685E80Class: 5 of 5 slots land, chance 6.6e-10 (FS 2026-12-04)
{
public:
	IconClass(int id, INIClass &ini, const char *section);	// 0x685E80  // NAME 5 thunk confirmed [id 2, ini 2, section 2]
	virtual ~IconClass();						// 0x685F90 (deleting 0x685F40)  // NAME 5 thunk confirmed

	TextureClass *Get_Texture();						// 0x685FD0 (no caller: Add_Ref'd)  // NAME 2: WW3D's Get_ / Peek_ convention for what it does
	TextureClass *Peek_Texture();						// 0x685FF0 (no caller)  // NAME 2: WW3D's Get_ / Peek_ convention for what it does

	char *ToolTip;										// +0x04 ('ToolTip', Get_Alloc_String; free'd)  // NAME 3 agree qwen+sonnet: the INI entry
	int UserData;										// +0x08 ('UserData')  // NAME 3 agree qwen+sonnet: the INI entry
	TextureClass *Texture;								// +0x0C ('Texture', the asset manager's, one mip level)  // NAME 3 agree qwen+sonnet: the INI entry
	int Id;												// +0x10 (the constructor's first argument)  // NAME 1: 0x6766E0 passes the section's number
};

#endif
