#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __MUSICCOMPONENT_H  // NAME 2: musiccomponent.cpp is the client's; header name assumed
#define __MUSICCOMPONENT_H

// One piece of music of a theme: music.ini's Component-NN of a [MusicTheme-NNN] section. 0xC bytes (made at
// MusicThemeClass::Add_Component 0x43C100).
class MusicComponentClass  // NAME 3 agree qwen+sonnet: (2 d24) / class-from-file (D24) for audio\musiccomponent.cpp
{
public:
	MusicComponentClass(const char *name, float fade_in, float fade_out);	// 0x4370C0 (G_ASSERT 'name', l.45; the times are seconds)  // NAME 3 agree qwen+sonnet [fade_in 2 builder, fade_out 2 builder]: the ini's FadeIn-NN, read twice
	~MusicComponentClass();					// 0x437140 (G_ASSERT 'ThemeName', l.67)

	const char *Get_Theme_Name() const { return(ThemeName); }	// NAME 2 builder: the member (inline at its two readers)
	float Get_Fade_In() const { return(FadeIn); }			// (a one-member accessor, real code: lever 3, D246 2026-12-09, provisional; 0x437C30 needs it)  // NAME 2 builder: the member
	float Get_Fade_Out() const { return(FadeOut); }			// NAME 2 builder: the member (inline)

	char *ThemeName;	// +0x00: nstrdup(name), the sound file's name (WWAudioClass::Create_Sound_Effect gets it)
	float FadeIn;		// +0x04: milliseconds  // NAME 2: the ini's FadeIn-NN
	float FadeOut;		// +0x08: milliseconds; the client reads FadeIn-NN for it as well  // NAME 2: the second time
};

#endif // __MUSICCOMPONENT_H
