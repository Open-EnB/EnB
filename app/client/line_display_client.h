// Earth & Beyond client (reconstruction): app\client\line_display_client.h, what InterfaceClass's +0x40 points to
// as the windows call it: ClientClass seen through its virtual table (client.h), declared as far as the 41 windows'
// copies called it. One definition, the union of their 7 forms (audit 2026-11-29, item #2): the slots +0x00 .. +0x44
// in order, +0x18 As_Space_Client (ui_line_display.cpp named it Unknown_18, returning its LineDisplaySClientClass),
// +0x28 Get_Avatar as client.h has it (pdaint.cpp declared it Unknown_28 returning int, ui_starbase.cpp void), +0x30
// Get_Player_Ship, and the avatar id at +0x112C. Merging it into client.h's ClientClass is item I8's (a shared header).
#ifndef LINE_DISPLAY_CLIENT_H  // NAME 1 [line_display_client.h]: named after its class, whose name is a placeholder
#define LINE_DISPLAY_CLIENT_H

class SpaceClientClass;
class ClientObjectClass;

class LineDisplayClientClass  // NAME 1: neutral (D10)
{
public:
	virtual void Unknown_00(); virtual void Unknown_04(); virtual void Unknown_08(); virtual void Unknown_0C();	// NAME 1 neutral [Unknown_04 1 neutral, Unknown_08 1 neutral, Unknown_0C 1 neutral]
	virtual void Unknown_10(); virtual void Unknown_14();	// NAME 1 neutral [Unknown_14 1 neutral]
	virtual SpaceClientClass *As_Space_Client();					// +0x18 (ClientClass::As_Space_Client; SpaceClientClass's returns itself)  // NAME 2 builder: ui_manu.cpp's FAIL_IF's
	virtual void Unknown_1C(); virtual void Unknown_20(); virtual void Unknown_24();	// NAME 1 neutral [Unknown_20 1 neutral, Unknown_24 1 neutral]
	virtual ClientObjectClass *Get_Avatar();			// +0x28 (client.h's; what the experience display shows)  // NAME 2: ClientClass's slot +0x28
	virtual void Unknown_2C();	// NAME 1 neutral
	virtual ClientObjectClass *Get_Player_Ship();				// +0x30 (client.h's)  // NAME 3 agree qwen+sonnet; was Get_Ship: ClientClass's slot +0x30
	virtual void Unknown_34(); virtual void Unknown_38(); virtual void Unknown_3C(); virtual void Unknown_40();	// NAME 1 neutral [Unknown_38 1 neutral, Unknown_3C 1 neutral, Unknown_40 1 neutral]
	virtual void Unknown_44(int arg);					// +0x44 (the starbase interface's destructor passes its +0x190's +0x90)  // NAME 1 [arg, Unknown_44 1 neutral]: neutral

	char Unknown04[0x112C - 0x04];						// +0x04	// NAME 1 neutral
	unsigned int AvatarID;								// +0x112C (0x54EC30; client.h's ClientClass::AvatarID)  // NAME 2 builder: client.h's
	unsigned int Get_Avatar_ID() { return(AvatarID); }	// client.h's  // NAME 2 builder: client.h's
};

#endif // LINE_DISPLAY_CLIENT_H
