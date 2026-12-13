// Earth & Beyond client (reconstruction): network.ini's holder (connect.cpp's; no client file of its own known). PLACEMENT: provisional (D137): an interim holder class; a client header or class name for Network_INI would place it
#ifndef NETWORK_INI_H
#define NETWORK_INI_H

class INIClass;

// network.ini, loaded on first use (Get_Network_INI 0x821B40, the INI 0xBE8EA8). A class static: the client's
// atexit stub 0x820F60 is guarded (a file static's is not) and the assert reads the name unqualified.
// connect.h includes it: every file that calls Get_Network_INI (connect.cpp, dbgconn.cpp, tsk_game.cpp) does
class NetworkINIClass	// NAME 1: describes what it is (interim holder, D137)
{
	public:
		static INIClass &Get_Network_INI();	// 0x821B40
		static INIClass Network_INI;			// 0xBE8EA8
};

#endif
