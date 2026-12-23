// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\dynamic_window_icon.h (name assumed from
**	dynamic_window_icon.cpp, whose __FILE__ is 0xB76BA0; the client holds no string of this header)
**
**	IconDynamicWindow: a dynamic window element showing one texture as a centred quad of a given size
**	(table 0xAED4FC: RenderObjectDynamicWindow's slots, its own destructor; 0x54 bytes; constructor
**	0x519E60, destructor 0x519F20). The item examination window makes its close button and its title's icon
**	with it.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef DYNAMIC_WINDOW_ICON_H  // NAME 2 d24 [dynamic_window_icon.h]: header name assumed from the client's dynamic_window_icon.cpp
#define DYNAMIC_WINDOW_ICON_H

#include "dynamic_window_render_object.h"
#include <string>

class TextureClass;

class IconDynamicWindow : public RenderObjectDynamicWindow  // NAME 5 thunk confirmed: 6 of 12 slots, chance 2.4e-15; was DynamicWindowIconClass
{
public:
	IconDynamicWindow(const RefCountPtr<RenderObjClass> &render_object, const Vector2 &size, unsigned int flags);	// 0x519E60  // NAME 3 agree qwen+sonnet [render_object 2 builder, size 2 builder, flags 1 neutral]: Create's FAIL_IF names / the base's
	virtual ~IconDynamicWindow();																// +0x04 0x519F20 (deleting 0x519EF0)  // NAME 2 builder

	static RefCountPtr<IconDynamicWindow> Create(const std::string &texture_name, const Vector2 &size, unsigned int flags);	// 0x519A20 (FAIL_IF 'texture_name.empty()', 'size.X <= 0 || size.Y <= 0', '!render_object')  // NAME 1 [Create, flags, texture_name 2, size 2]: as DynamicWindowTextClass's
	static RefCountPtr<IconDynamicWindow> Create(const RefCountPtr<TextureClass> &texture, const Vector2 &size, unsigned int flags);	// 0x519C40 (FAIL_IF '!texture')  // NAME 2 builder [texture 2, size 2]
	void Set_Texture(const std::string &texture_name);												// 0x519F40 (the base's Set_Render_Object)  // NAME 3 agree qwen+sonnet: what it does
	void Set_Texture(const RefCountPtr<TextureClass> &texture);									// 0x519FE0 (the base's Replace_Render_Object; the item examination title's icon)  // NAME 3 agree qwen+sonnet: what it does

	static RefCountPtr<RenderObjClass> Create_Render_Object(const std::string &texture_name, const Vector2 &size);	// 0x51A080 (the texture through the asset manager)  // NAME 3 agree qwen+sonnet: as ToggleButtonDynamicWindow's
	static RefCountPtr<RenderObjClass> Create_Render_Object(const RefCountPtr<TextureClass> &texture, const Vector2 &size);	// 0x51A190 (FAIL_IF '!texture': a two-triangle quad of size)  // NAME 3 agree qwen+sonnet: as ToggleButtonDynamicWindow's

protected:
	Vector2 IconSize;																			// +0x4C (Set_Texture's quad size)  // NAME 3 agree qwen+sonnet: what it sizes
};

#endif
