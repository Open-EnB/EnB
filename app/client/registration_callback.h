// Earth & Beyond client (reconstruction): app\client\registration_callback.h. PROVISIONAL file name (D137): the
// callback the registration requests report through, apart from unknown_7cef30.h: the download object
// (0x7E1E40-0x7E3160) includes it alone, since its destructor 0x7E1F10 has the member-unwind EH frame that
// <new>'s operator delete throw() (through <vector>) takes away.
#ifndef REGISTRATION_CALLBACK_H  // NAME 1 [registration_callback.h]: PROVISIONAL (D137)
#define REGISTRATION_CALLBACK_H

// The second base at +0x84 (table 0xAF7184 while constructing: destructor 0x5F00A0 / 0x5F0120, three empty slots
// 0x5F00C0 / 0x5F00E0 / 0x5F0100; the interface's table 0xAF6FF4 overrides them with 0x600000 / 0x5FB950 / 0x5FB9F0)
class RegistrationCallbackClass  // NAME 1 [RegistrationCallbackClass]: neutral (D10): the server's replies reach the screen through it
{
public:
	virtual ~RegistrationCallbackClass() {}	// NAME 2 builder: the class's destructor (0x5F00A0 / 0x5F0120)
	virtual void On_Complete() {}	// NAME 3 agree qwen+sonnet; was Unknown_5F00C0
	virtual void Unknown_5F00E0() {}	// NAME 1 neutral: slot 2, empty here (0x5F00E0); the download's middle notice, what it reports not shown
	virtual void On_Error() {}	// NAME 3 agree qwen+sonnet; was Unknown_5F0100
};

#endif // REGISTRATION_CALLBACK_H
