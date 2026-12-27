// Initialisers of the inline limits InlLimitCount and InlLimitFuncId and of the user-tunable inline heuristics
// InlLoopDenomUsr to InlOneCallSizeAdj3Usr, all 0 at the start (InlInitUsrSetting in settings.cpp copies the latter).
// The functions have no public names, so they carry their addresses.
// The volatile member gives the original's `mov [mem], 0`; without it /O1 makes `and [mem], 0`.
#include "startup.h"

typedef AccessControlled<int, ValidateNoWorkerWrite> Setting;
typedef AccessControlled<unsigned int, ValidateNoWorkerWrite> Limit;

// @ 0x102571a0 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> InlLimitCount;

// @ 0x102571b0 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> InlLimitFuncId;

// @ 0x102571c0 exact
AccessControlled<int, ValidateNoWorkerWrite> InlLoopDenomUsr;

// @ 0x102571d0 exact
AccessControlled<int, ValidateNoWorkerWrite> InlMaxLoopSizeAllowedUsr;

// @ 0x102571e0 exact
AccessControlled<int, ValidateNoWorkerWrite> InlNewInnerLoopDenomUsr;

// @ 0x102571f0 exact
AccessControlled<int, ValidateNoWorkerWrite> InlNewInnerLoopNumerUsr;

// @ 0x10257200 exact
AccessControlled<int, ValidateNoWorkerWrite> InlNewLoopWeightingUsr;

// @ 0x10257210 exact
AccessControlled<int, ValidateNoWorkerWrite> InlNewOuterLoopDenomUsr;

// @ 0x10257220 exact
AccessControlled<int, ValidateNoWorkerWrite> InlNewOuterLoopNumerUsr;

// @ 0x10257230 exact
AccessControlled<int, ValidateNoWorkerWrite> InlNoBranchSizeAdjUsr;

// @ 0x10257240 exact
AccessControlled<int, ValidateNoWorkerWrite> InlNumLinesDbgLimitUsr;

// @ 0x10257250 exact
AccessControlled<int, ValidateNoWorkerWrite> InlOneCallSizeAdj1Usr;

// @ 0x10257260 exact
AccessControlled<int, ValidateNoWorkerWrite> InlOneCallSizeAdj2Usr;

// @ 0x10257270 exact
AccessControlled<int, ValidateNoWorkerWrite> InlOneCallSizeAdj3Usr;
