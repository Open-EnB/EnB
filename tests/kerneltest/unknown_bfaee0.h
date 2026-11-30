// Earth & Beyond client (reconstruction)
// The test programs' stand-in for the object at 0xBFAEE0 (WW3DAssetManager::TheInstance in the client): five empty
// virtual slots, the last one a hook. One definition for kerneltest, movietest and udpreplay (audit 2026-11-29,
// item #2); kerneltest prints its slot +0x10 (UNKNOWN_BFAEE0_PRINT_SLOT_10 defined before the include, to Out).
#ifndef UNKNOWN_BFAEE0_H
#define UNKNOWN_BFAEE0_H

class UnknownBFAEE0Class
{
public:
	virtual void Unknown_00() {}
	virtual void Unknown_04() {}
	virtual void Unknown_08() {}
	virtual void Unknown_0C() {}
#ifdef UNKNOWN_BFAEE0_PRINT_SLOT_10
	virtual void Unknown_10() { fprintf(Out, "BFAEE0 slot 0x10\n"); }
#else
	virtual void Unknown_10() {}
#endif
};

#endif // UNKNOWN_BFAEE0_H
