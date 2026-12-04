// Earth & Beyond client (reconstruction)
// The kernel tests' way in: KernelClass::Run_One_Cycle and Process_Input are protected (retail's MAE / IAE names),
// so a derived class reaches them for kerneltest.cpp and taskstest.cpp (one definition, audit 2026-11-29, item #2).
#ifndef KERNEL_HARNESS_H
#define KERNEL_HARNESS_H

#include "kernel.h"

struct KernelHarness : public KernelClass {
	static bool Cycle(KernelClass *k) { return (k->*(&KernelHarness::Run_One_Cycle))(); }
	static bool Input(KernelClass *k) { return (k->*(&KernelHarness::Process_Input))(); }	static void Next(KernelClass *k) { (k->*(&KernelHarness::Change_Focus))(); }
};

#endif // KERNEL_HARNESS_H
