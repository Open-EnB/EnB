// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\tasks\tsk_movie.h (name assumed from tsk_movie.cpp)
**
**	The movie task (docs/kernel-map.md 3): plays a list of Bink movies through Renegade's BINKMovie
**	(client 0xA161B0-0xA162D0), one after the other, while it has the focus; a key after the first
**	3 s skips; it removes itself after the last. WinMain makes one for the intro (eb_sizzle.bik).
**	Vtable 0xB04280, 0x38 bytes.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef TSK_MOVIE_H  // NAME 2 d24 [tsk_movie.h]: header name assumed from the client's tsk_movie.cpp
#define TSK_MOVIE_H

#include <string>
#include <vector>
#include "..\..\kernel\kernel.h"

class MovieTaskClass : public KernelTaskClass		// NAME 3 agree qwen+sonnet: (2 d24) / after tsk_movie.cpp and LoginTaskClass (D24)
{
public:
	MovieTaskClass();									// 0x76BF40	// NAME 3 agree qwen+sonnet
	virtual ~MovieTaskClass();							// 0x76C030 (scalar deleting 0x76C000)
	virtual bool Accept_Focus();						// +0x28 0x76C140: starts the current movie
	virtual bool Yield_Focus();							// +0x2C 0x76C1C0: only after the last movie
	virtual void Run();									// +0x30 0x76C430: the next movie, or removes itself
	virtual int Get_Interval();							// +0x34 0x76C200	// NAME 5 thunk confirmed; was Get_Run_Interval
	virtual void Process_Input();  // NAME 2 builder: +0x38 0x76C4D0: the input (skip)
	virtual void Render();								// +0x3C 0x76C230
	virtual bool Should_Delete() { return true; }	// +0x44 0x76BFE0	// NAME 5 thunk confirmed; was Delete_On_Remove

	void Add_Movie(const char *movie_name, int volume);	// 0x76C2C0 (the assert '!movie_name')  // NAME 5 thunk probable [movie_name 5 assert, volume 2]
	void Handle_Input(KernelEventClass *event);			// 0x76C5A0 (inlined in Process_Input)  // NAME 2 [event 2] : what it does

	std::vector<std::string> Movies;					// +0x0C NAME 2: the Bink files, in order
	std::vector<int> Volumes;							// +0x1C  // NAME 2 builder: each movie's BinkSetVolume (WinMain: 0x8000)
	unsigned int Index;									// +0x2C NAME 2: the movie playing
	unsigned int Start_Time;							// +0x30 NAME 2: timeGetTime at its first frame
	bool Starting;										// +0x34 NAME 2: set when a movie starts, cleared at its first Render
};

#endif
